#!/usr/bin/env python3
"""Tiered NVMe ZNS firmware qualification runner.

Tiers:
  fast  (~20 s)  Daily dev / post-edit check: ZNS conformance, HS1 BD-fence
                 regression (clip64 QD=1), mixed unaligned + fsync, 64-bit
                 Zone Append + FUA, concurrent R/W + 5 Hz admin storm, pool
                 leak & dmesg error assertions.
  full  (~3 min) Pre-release qualification: everything in `fast`, PLUS full
                 16 GiB (65,536 SWLs -> ZS_FULL, wl=0..682) mixed & aligned
                 zone closes, non-contiguous factory-bad-block zone verify,
                 and >16 TB high-zone mixed+append verify.
  spor  (~35 s)  Unclean host-S3 PCIe slot power-cut test via rtcwake (not a
                 physical hardware power-rail pull; requires --confirm-s3).
  soak  (manual) Long-running opt-in stress: read-disturb hammer, multi-zone
                 P/E cycling, or cold retention write/verify manifests.
"""
import argparse
import json
import os
import struct
import subprocess
import sys
import threading
import time

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(REPO_ROOT, "scripts"))
import load_zns_stage1 as loader  # noqa: E402
from test_conformance import (  # noqa: E402
    ZC_EMPTY,
    ZSA_RESET,
    check_not_mounted,
    pool_snapshot,
    report_zones,
    run_conformance,
    zone_mgmt_send,
)


def find_empty_zone(ns_fd, start_z, end_z):
    for z in range(start_z, end_z):
        sc, _, ds = report_zones(ns_fd, z, 1)
        if sc == 0 and ds and ds[0]["cond"] == ZC_EMPTY:
            return z
    raise RuntimeError(f"No EMPTY scratch zone found in [{start_z}, {end_z})")


def find_empty_badblk_zone(ctrl_fd, ns_fd, start_z=10):
    """Find an EMPTY zone whose ZMAP has non-contiguous substituted sblks."""
    for z in range(start_z, loader.ZNS_NUM_ZONES):
        zmap = struct.unpack("<384H", loader.mem_read(ctrl_fd, loader.ZONE_BLK_MAP + z * 384 * 2, 384 * 2))
        has_sub = any(len({zmap[d * 4 + p] >> 2 for p in range(4)}) > 1 for d in range(96))
        if not has_sub:
            continue
        sc, _, ds = report_zones(ns_fd, z, 1)
        if sc == 0 and ds and ds[0]["cond"] == ZC_EMPTY:
            return z
    return None


def hs1_err_snapshot(ctrl_fd):
    for _ in range(4):
        try:
            hr = struct.unpack("<16I", loader.mem_read(ctrl_fd, 0x4220E000, 64))
            lg = struct.unpack("<12I", loader.mem_read(ctrl_fd, 0x4220E6D0, 48))
            return (hr[0], hr[1], hr[8], hr[10], lg[8], lg[10])  # magic, ctrl, ops, err, cp_ops, cp_err
        except AssertionError:
            time.sleep(0.1)
    raise RuntimeError("Failed reading HS1 telemetry")


def dmesg_err_count(ns_name):
    out = subprocess.check_output(["dmesg"], text=True, errors="ignore")
    cnt = 0
    for line in out.splitlines():
        if ns_name in line and ("Unrecovered Read Error" in line or "Write Fault" in line or "timeout" in line):
            cnt += 1
        elif "IO_PAGE_FAULT" in line:
            cnt += 1
    return cnt


def reset_zone(ns_dev, z):
    subprocess.run(["blkzone", "reset", "-o", str(z * 0x2000000), "-c", "1", ns_dev], check=True)


def run_qual(qual_bin, ns_dev, z, mode, swls, qd=16, fsync_every=0, salt=0xA5A55A5A13579BDF, extra=None):
    cmd = [
        qual_bin, "--dev", ns_dev, "--zone", str(z),
        "--mode", mode, "--swls", str(swls), "--qd", str(qd),
        "--salt", hex(salt),
    ]
    if fsync_every:
        cmd += ["--fsync-every", str(fsync_every)]
    if extra:
        cmd += extra
    subprocess.run(cmd, check=True)


def admin_storm_worker(ctrl_dev, ns_dev, stop_ev, stats):
    while not stop_ev.is_set():
        for cmd in (["nvme", "id-ctrl", ctrl_dev], ["blkzone", "report", "-c", "8", ns_dev]):
            r = subprocess.run(cmd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            if r.returncode == 0:
                stats["ok"] += 1
            else:
                stats["err"] += 1
        stop_ev.wait(0.2)


def main():
    ap = argparse.ArgumentParser(description="Tiered Micron G0ZZ0008 ZNS firmware qualification runner")
    ap.add_argument("--tier", choices=("fast", "full", "spor", "soak"), default="fast")
    ap.add_argument("--serial", default=None)
    ap.add_argument("--device", default=None)
    ap.add_argument("--zone", type=int, default=None, help="Explicit EMPTY low scratch zone (default: auto >=10)")
    ap.add_argument("--high-zone", type=int, default=None, help="Explicit EMPTY >16TB scratch zone (default: auto >=1700)")
    ap.add_argument("--confirm-s3", action="store_true", help="Required for --tier spor")
    ap.add_argument("--soak-loops", type=int, default=3, help="Number of P/E loops in --tier soak")
    ap.add_argument("--disturb-iters", type=int, default=50000, help="Read-disturb iterations in --tier soak")
    ap.add_argument("--retention-write", default=None, metavar="MANIFEST.json", help="Write retention test pattern and save manifest")
    ap.add_argument("--retention-verify", default=None, metavar="MANIFEST.json", help="Verify a previously saved retention manifest")
    args = ap.parse_args()

    qual_bin = os.path.join(REPO_ROOT, "build", "zns_qual")
    if not os.path.exists(qual_bin):
        subprocess.run(["make", "-C", REPO_ROOT, "test-build"], check=True)

    ctrl_fd, ctrl_dev, sn = loader.open_micron(serial=args.serial, device=args.device)
    ns_dev = ctrl_dev + "n1"
    ns_name = os.path.basename(ns_dev)
    check_not_mounted(ns_dev)

    if args.tier == "spor":
        os.close(ctrl_fd)
        cmd = [sys.executable, os.path.join(REPO_ROOT, "tests", "test_spor.py"), "--serial", sn.decode()]
        if args.zone is not None:
            cmd += ["--zone", str(args.zone)]
        if args.confirm_s3:
            cmd.append("--confirm-s3")
        subprocess.run(cmd, check=True)
        return

    ns_fd = os.open(ns_dev, os.O_RDWR)
    if args.retention_verify:
        os.close(ns_fd)
        os.close(ctrl_fd)
        meta = json.load(open(args.retention_verify))
        age_h = (time.time() - meta["ts"]) / 3600.0
        print(f"Verifying cold retention manifest ({age_h:.1f} h old): Z{meta['zone']} {meta['swls']} SWLs...")
        run_qual(qual_bin, ns_dev, meta["zone"], "aligned", meta["swls"], salt=int(meta["salt"], 16), extra=["--verify-only"])
        print("[PASS] Retention check bit-exact!")
        return

    z_lo = args.zone if args.zone is not None else find_empty_zone(ns_fd, 10, 1000)
    z_hi = args.high_zone if args.high_zone is not None else find_empty_zone(ns_fd, 1700, loader.ZNS_NUM_ZONES)
    if args.retention_write:
        os.close(ns_fd)
        os.close(ctrl_fd)
        salt = int(time.time()) ^ 0x9E3779B97F4A7C15
        swls = 4096  # 1 GiB (closed Fined prefix + open Foggy tail)
        run_qual(qual_bin, ns_dev, z_lo, "aligned", swls, qd=16, salt=salt, extra=["--no-verify"])
        meta = {"serial": sn.decode(), "zone": z_lo, "swls": swls, "salt": hex(salt), "ts": time.time()}
        with open(args.retention_write, "w") as f:
            json.dump(meta, f, indent=2)
        print(f"Saved retention manifest to {args.retention_write} (leave Z{z_lo} untouched and verify later with --retention-verify).")
        return

    os.close(ns_fd)

    p0 = pool_snapshot(ctrl_fd)
    h0 = hs1_err_snapshot(ctrl_fd)
    dm0 = dmesg_err_count(ns_name)
    print(f"=== Micron ZNS Qualification ({args.tier.upper()}) on {ctrl_dev} ({sn.decode()}) | scratch Z{z_lo}, Z{z_hi} ===")
    print(f"Baseline: pool={p0} HS1(magic=0x{h0[0]:x}, ctrl={h0[1]}, ops={h0[2]}, err={h0[3]}, cp_err={h0[5]}) dmesg_errs={dm0}")
    assert h0[0] == 0x48533152 and h0[1] == 1, "HS1 AutoPRP is not ACTIVE!"

    t_start = time.monotonic()

    # Step 1: Protocol & ZNS state-machine conformance
    print("\n--- [1] ZNS Protocol & State-Machine Conformance ---")
    run_conformance(ctrl_dev, ns_dev, z_lo, z_hi)

    # Step 2: Fast data-integrity + concurrent admin storm
    print("\n--- [2] Data-Integrity, Boundary, Append & Concurrent R/W + Admin Storm ---")
    stop_ev = threading.Event()
    astats = {"ok": 0, "err": 0}
    ath = threading.Thread(target=admin_storm_worker, args=(ctrl_dev, ns_dev, stop_ev, astats), daemon=True)
    ath.start()
    try:
        reset_zone(ns_dev, z_lo)
        run_qual(qual_bin, ns_dev, z_lo, "clip64", 2048, qd=1, salt=0x1111222233334444)
        reset_zone(ns_dev, z_lo)

        run_qual(qual_bin, ns_dev, z_lo, "mixed", 4096, qd=16, fsync_every=4096, salt=0x2222333344445555)
        reset_zone(ns_dev, z_lo)

        run_qual(qual_bin, ns_dev, z_lo, "append", 512, salt=0x3333444455556666)
        reset_zone(ns_dev, z_lo)

        run_qual(qual_bin, ns_dev, z_lo, "rwmix", 2048, qd=16, salt=0x4444555566667777)
        reset_zone(ns_dev, z_lo)

        if args.tier == "full":
            print("\n--- [3] FULL Tier: 16 GiB Full-Zone Closes (wl=0..682), Substituted Bad-Block Zone & >16 TB Zone ---")
            # Full 65,536-SWL mixed unaligned close
            run_qual(qual_bin, ns_dev, z_lo, "mixed", 65536, qd=16, salt=0x5555666677778888)
            reset_zone(ns_dev, z_lo)

            # Full 65,536-SWL aligned 128 KiB close
            run_qual(qual_bin, ns_dev, z_lo, "aligned", 65536, qd=16, salt=0x6666777788889999)
            reset_zone(ns_dev, z_lo)

            # Non-contiguous factory-bad-block substituted zone
            ns_fd = os.open(ns_dev, os.O_RDWR)
            z_bad = find_empty_badblk_zone(ctrl_fd, ns_fd, start_z=10)
            os.close(ns_fd)
            if z_bad is not None:
                print(f"Testing ZMAP substituted non-contiguous sblk zone Z{z_bad}...")
                run_qual(qual_bin, ns_dev, z_bad, "mixed", 2048, qd=16, salt=0x777788889999AAAA)
                reset_zone(ns_dev, z_bad)
            else:
                print("  [SKIP] No empty zone with non-contiguous sblks found.")

            # >16 TB high zone mixed + append
            run_qual(qual_bin, ns_dev, z_hi, "mixed", 2048, qd=16, salt=0x88889999AAAABBBB)
            reset_zone(ns_dev, z_hi)
            run_qual(qual_bin, ns_dev, z_hi, "append", 512, salt=0x9999AAAABBBBCCCC)
            reset_zone(ns_dev, z_hi)

        if args.tier == "soak":
            print(f"\n--- [3] SOAK Tier: Read-Disturb ({args.disturb_iters}x) + {args.soak_loops}x P/E Cycles ---")
            run_qual(qual_bin, ns_dev, z_lo, "disturb", 960, salt=0xAAAA1111BBBB2222, extra=["--iters", str(args.disturb_iters)])
            reset_zone(ns_dev, z_lo)
            for cyc in range(args.soak_loops):
                print(f"  Soak P/E cycle {cyc + 1}/{args.soak_loops} on Z{z_lo}...")
                run_qual(qual_bin, ns_dev, z_lo, "mixed", 8192, qd=16, fsync_every=4096, salt=0xC0000000 + cyc)
                reset_zone(ns_dev, z_lo)
    finally:
        stop_ev.set()
        ath.join(timeout=5)
        reset_zone(ns_dev, z_lo)
        reset_zone(ns_dev, z_hi)

    p1 = pool_snapshot(ctrl_fd)
    h1 = hs1_err_snapshot(ctrl_fd)
    dm1 = dmesg_err_count(ns_name)
    os.close(ctrl_fd)

    p_delta = tuple(p1[i] - p0[i] for i in range(4))
    dt = time.monotonic() - t_start
    print(f"\n=== QUALIFICATION RESULT ({args.tier.upper()}, {dt:.1f}s) ===")
    print(f"  Admin storm : ok={astats['ok']} err={astats['err']}")
    print(f"  HS1 AutoPRP : +ops={h1[2] - h0[2]} +cp_ops={h1[4] - h0[4]} err={h1[3]} cp_err={h1[5]}")
    print(f"  HW pools    : pre={p0} post={p1} delta={p_delta}")
    print(f"  dmesg errors: +{dm1 - dm0}")

    assert astats["err"] == 0, f"Concurrent admin storm errors: {astats}"
    assert h1[3] == h0[3] and h1[5] == h0[5], f"HS1 errors increased: {h0} -> {h1}"
    assert p_delta == (0, 0, 0, 0), f"HW pool leak detected: delta={p_delta}"
    assert dm1 == dm0, f"New kernel dmesg errors detected: +{dm1 - dm0}"
    print(f"ALL {args.tier.upper()} QUALIFICATION CHECKS PASSED!")


if __name__ == "__main__":
    main()
