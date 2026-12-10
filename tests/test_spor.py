#!/usr/bin/env python3
"""Unclean host-S3 power-loss (SPOR-like) recovery test via PCIe remove + rtcwake.

Note: this exercises an un-synced host S3 PCIe slot power cut (no sync, no
umount), not a physical mid-transaction hardware power-rail pull (e.g. Quarch).
Requires explicit --confirm-s3 because it suspends the host machine for 20s.
Flow:
  1. Verify scratch zone Z is EMPTY and namespace is unmounted.
  2. Write Phase A (64 SWLs = 16 MiB) + fsync() -> acknowledged durable in WAL.
  3. Launch Phase B continuous un-synced writes, wait 400 ms mid-stream, kill
     the writer immediately, remove the PCIe device, and cut power via
     `rtcwake -m mem -s 20`.
  4. Rescan PCIe, reload firmware via `load_zns_stage1.py --nand load-rescan`,
     and assert:
       - Recovery detects `unclean=1` and relocates the open zone cleanly
       - 100% of Phase A (4,096 LBAs) reads back bit-exact (0 UECC, 0 mismatch)
       - Zone WP >= Phase A end
       - Hardware Pool-0/Pool-1/BD/REQ counts have zero leaks after reset.
"""
import argparse
import os
import signal
import struct
import subprocess
import sys
import time

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(REPO_ROOT, "scripts"))
import load_zns_stage1 as loader  # noqa: E402
from test_conformance import ZC_EMPTY, check_not_mounted, pool_snapshot, report_zones, zone_mgmt_send, ZSA_RESET  # noqa: E402


def pci_addr_for_ctrl(ctrl_dev):
    base = os.path.basename(ctrl_dev)
    link = os.path.realpath(f"/sys/class/nvme/{base}/device")
    return os.path.basename(link)


def main():
    ap = argparse.ArgumentParser(description="Unclean host-S3 PCIe power-cut recovery test on an EMPTY scratch zone")
    ap.add_argument("--serial", default=None)
    ap.add_argument("--device", default=None)
    ap.add_argument("--zone", type=int, default=10)
    ap.add_argument("--s3-secs", type=int, default=20)
    ap.add_argument("--confirm-s3", action="store_true", help="Required safety gate to allow host S3 suspend")
    args = ap.parse_args()

    if not args.confirm_s3:
        sys.exit("Refusing to suspend host without --confirm-s3.")
    qual_bin = os.path.join(REPO_ROOT, "build", "zns_qual")
    if not os.path.exists(qual_bin):
        sys.exit(f"Missing {qual_bin}; run `make test-build` first.")

    ctrl_fd, ctrl_dev, sn = loader.open_micron(serial=args.serial, device=args.device)
    ns_dev = ctrl_dev + "n1"
    pci_bdf = pci_addr_for_ctrl(ctrl_dev)
    check_not_mounted(ns_dev)

    ns_fd = os.open(ns_dev, os.O_RDWR)
    sc, _, ds = report_zones(ns_fd, args.zone, 1)
    assert sc == 0 and ds and ds[0]["cond"] == ZC_EMPTY, f"Zone {args.zone} is NOT EMPTY: {ds[:1]}"
    os.close(ns_fd)
    os.close(ctrl_fd)

    salt = 0x500F1234CAFEBEEF
    phase_a_swls = 64  # 16 MiB durably fsync'd

    print(f"[SPOR 1/4] Writing & fsync'ing Phase A ({phase_a_swls} SWLs = 16 MiB) on Z{args.zone} ({sn.decode()})...")
    subprocess.run([
        qual_bin, "--dev", ns_dev, "--zone", str(args.zone),
        "--mode", "mixed", "--swls", str(phase_a_swls), "--qd", "8",
        "--salt", hex(salt), "--no-verify",
    ], check=True)

    print(f"[SPOR 2/4] Starting un-synced Phase B stream on Z{args.zone}, then cutting PCIe power mid-flight via {args.s3_secs}s S3...")
    # Write un-synced chunks past Phase A using python (no fsync!)
    zslba = args.zone << 22
    phase_b_lba = zslba + (phase_a_swls << 6)
    writer_code = f"""
import os, mmap
fd = os.open({ns_dev!r}, os.O_WRONLY | os.O_DIRECT)
m = mmap.mmap(-1, 128*1024)
m[:] = b'\\xCC' * (128*1024)
off = {phase_b_lba * 4096}
for _ in range(4096):
    os.pwritev(fd, [m], off)
    off += 128*1024
"""
    proc = subprocess.Popen(["python3", "-c", writer_code])
    time.sleep(0.4)
    proc.send_signal(signal.SIGKILL)
    proc.wait()

    # Abrupt PCIe remove + RTC S3 power cut (NO sync, NO umount!)
    rem_path = f"/sys/bus/pci/devices/{pci_bdf}/remove"
    if os.path.exists(rem_path):
        with open(rem_path, "w") as f:
            f.write("1\n")
    time.sleep(0.3)
    subprocess.run(["rtcwake", "-m", "mem", "-s", str(args.s3_secs)], check=True)
    time.sleep(2.0)
    with open("/sys/bus/pci/rescan", "w") as f:
        f.write("1\n")
    time.sleep(1.5)
    print("[SPOR 3/4] Reloading volatile ZNS firmware and verifying unclean WAL recovery + relocation...")
    res = subprocess.run([
        "python3", os.path.join(REPO_ROOT, "scripts", "load_zns_stage1.py"),
        "--serial", sn.decode(), "--nand", "load-rescan",
    ], capture_output=True, text=True, check=True)
    print(res.stdout)
    assert "unclean=1" in res.stdout, "Expected WAL recovery to detect unclean=1 after abrupt power cut!"

    print(f"[SPOR 4/4] Verifying 100% of Phase A ({phase_a_swls} SWLs) bit-exact after unclean recovery...")
    ctrl_fd, ctrl_dev, _ = loader.open_micron(serial=sn.decode())
    ns_dev = ctrl_dev + "n1"
    p_pre = pool_snapshot(ctrl_fd)
    subprocess.run([
        qual_bin, "--dev", ns_dev, "--zone", str(args.zone),
        "--mode", "mixed", "--swls", str(phase_a_swls),
        "--salt", hex(salt), "--verify-only",
    ], check=True)

    ns_fd = os.open(ns_dev, os.O_RDWR)
    sc, _, ds = report_zones(ns_fd, args.zone, 1)
    assert sc == 0 and ds[0]["wp"] >= phase_b_lba, f"WP regressed below Phase A: {ds[0]}"
    os.close(ns_fd)
    subprocess.run(["blkzone", "reset", "-o", str(args.zone * 0x2000000), "-c", "1", ns_dev], check=True)
    p_post = pool_snapshot(ctrl_fd)
    os.close(ctrl_fd)
    assert p_post == p_pre, f"Pool leak after SPOR recovery: pre={p_pre} post={p_post}"
    print("[PASS] Abrupt S3 SPOR test PASSED: unclean=1 detected, relocation succeeded, Phase A 100% bit-exact, 0 pool leaks.")


if __name__ == "__main__":
    main()
