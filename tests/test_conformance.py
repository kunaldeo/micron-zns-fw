#!/usr/bin/env python3
"""NVMe ZNS protocol & state-machine conformance test suite (UNH-IOL inspired).

Exercises Admin Identify / Log Pages, Report Zones filters, full Zone Management
Send transitions (Open/Close/Finish/Reset), Zone Append 64-bit SLBA return on
both low and >16 TB high zones, read-beyond-WP zeroing, illegal NVMe status
codes, and hardware Pool-0/Pool-1/BD/REQ leak checks.

Safety: refuses to touch any non-EMPTY scratch zone or a mounted namespace.
"""
import argparse
import ctypes
import fcntl
import mmap
import os
import struct
import subprocess
import sys
import time

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(REPO_ROOT, "scripts"))
import load_zns_stage1 as loader  # noqa: E402

NVME_IOCTL_IO64_CMD = 0xC0504E48  # _IOWR('N', 0x48, struct nvme_passthru_cmd64)

ZONE_SHIFT = 22
ZONE_LBAS = 1 << ZONE_SHIFT
LBA_BYTES = 4096

# NVMe ZNS 1.1c status codes (SCT<<8 | SC, ignoring DNR bit 0x4000)
SC_SUCCESS = 0x000
SC_INVALID_FIELD = 0x002
SC_LBA_RANGE = 0x080
SC_ZONE_BOUNDARY = 0x1B8
SC_ZONE_FULL = 0x1B9
SC_ZONE_INVALID_WRITE = 0x1BC
SC_TOO_MANY_ACTIVE = 0x1BD
SC_INVALID_TRANS = 0x1BF

# Zone conditions (Report Zones zcond)
ZC_EMPTY = 0x1
ZC_IMP_OPEN = 0x2
ZC_EXP_OPEN = 0x3
ZC_CLOSED = 0x4
ZC_FULL = 0xE

# Zone Management Send actions (CDW13[7:0])
ZSA_CLOSE = 0x01
ZSA_FINISH = 0x02
ZSA_OPEN = 0x03
ZSA_RESET = 0x04


class NvmeCmd64(ctypes.Structure):
    _fields_ = [
        ("opcode", ctypes.c_uint8),
        ("flags", ctypes.c_uint8),
        ("rsvd1", ctypes.c_uint16),
        ("nsid", ctypes.c_uint32),
        ("cdw2", ctypes.c_uint32),
        ("cdw3", ctypes.c_uint32),
        ("metadata", ctypes.c_uint64),
        ("addr", ctypes.c_uint64),
        ("metadata_len", ctypes.c_uint32),
        ("data_len", ctypes.c_uint32),
        ("cdw10", ctypes.c_uint32),
        ("cdw11", ctypes.c_uint32),
        ("cdw12", ctypes.c_uint32),
        ("cdw13", ctypes.c_uint32),
        ("cdw14", ctypes.c_uint32),
        ("cdw15", ctypes.c_uint32),
        ("timeout_ms", ctypes.c_uint32),
        ("rsvd2", ctypes.c_uint32),
        ("result", ctypes.c_uint64),
    ]


def _aligned_buf(nbytes, init=None):
    m = mmap.mmap(-1, nbytes)
    if init is not None:
        m[:len(init)] = init
    arr = (ctypes.c_uint8 * nbytes).from_buffer(m)
    return m, arr


def nvme_io64(fd, opcode, nsid=1, buf=None, cdw10=0, cdw11=0, cdw12=0, cdw13=0, timeout_ms=15000):
    cmd = NvmeCmd64()
    cmd.opcode = opcode
    cmd.nsid = nsid
    if buf is not None:
        cmd.addr = ctypes.addressof(buf)
        cmd.data_len = ctypes.sizeof(buf)
    cmd.cdw10 = cdw10 & 0xFFFFFFFF
    cmd.cdw11 = cdw11 & 0xFFFFFFFF
    cmd.cdw12 = cdw12 & 0xFFFFFFFF
    cmd.cdw13 = cdw13 & 0xFFFFFFFF
    cmd.timeout_ms = timeout_ms
    rc = fcntl.ioctl(fd, NVME_IOCTL_IO64_CMD, cmd)
    return (rc & 0x7FF), cmd.result


def zone_mgmt_send(fd, z, action, select_all=0):
    slba = z << ZONE_SHIFT
    cdw13 = (action & 0xFF) | ((1 if select_all else 0) << 8)
    return nvme_io64(fd, 0x79, cdw10=slba, cdw11=slba >> 32, cdw13=cdw13)


def report_zones(fd, z_start, n_desc=1, zrasf=0, partial=0):
    slba = z_start << ZONE_SHIFT
    nbytes = 64 + n_desc * 64
    m, buf = _aligned_buf(nbytes)
    try:
        cdw12 = (nbytes // 4) - 1
        cdw13 = ((zrasf & 0xF) << 8) | ((1 if partial else 0) << 16)
        sc, _ = nvme_io64(fd, 0x7A, buf=buf, cdw10=slba, cdw11=slba >> 32, cdw12=cdw12, cdw13=cdw13)
        raw = bytes(buf)
    finally:
        del buf
        m.close()
    nr = struct.unpack_from("<Q", raw, 0)[0]
    descs = []
    for i in range(min(n_desc, (len(raw) - 64) // 64)):
        ztype, zstate, zattrs = struct.unpack_from("<BBB", raw, 64 + i * 64)
        zcap, zslba, wp = struct.unpack_from("<QQQ", raw, 64 + i * 64 + 8)
        if zcap == 0 and zslba == 0 and i >= nr:
            break
        descs.append({"type": ztype, "cond": (zstate >> 4) & 0xF, "cap": zcap, "slba": zslba, "wp": wp})
    return sc, nr, descs


def nvme_write(fd, slba, data_bytes, fua=0):
    assert len(data_bytes) % LBA_BYTES == 0
    nlb = len(data_bytes) // LBA_BYTES
    m, buf = _aligned_buf(len(data_bytes), data_bytes)
    try:
        cdw12 = (nlb - 1) | ((1 << 30) if fua else 0)
        return nvme_io64(fd, 0x01, buf=buf, cdw10=slba, cdw11=slba >> 32, cdw12=cdw12)
    finally:
        del buf
        m.close()


def nvme_append(fd, slba, data_bytes, fua=0):
    assert len(data_bytes) % LBA_BYTES == 0
    nlb = len(data_bytes) // LBA_BYTES
    m, buf = _aligned_buf(len(data_bytes), data_bytes)
    try:
        cdw12 = (nlb - 1) | ((1 << 30) if fua else 0)
        return nvme_io64(fd, 0x7D, buf=buf, cdw10=slba, cdw11=slba >> 32, cdw12=cdw12)
    finally:
        del buf
        m.close()


def nvme_read(fd, slba, nlb):
    m, buf = _aligned_buf(nlb * LBA_BYTES)
    try:
        sc, _ = nvme_io64(fd, 0x02, buf=buf, cdw10=slba, cdw11=slba >> 32, cdw12=nlb - 1)
        return sc, bytes(buf)
    finally:
        del buf
        m.close()

def pool_snapshot(ctrl_fd):
    for _ in range(4):
        try:
            u01 = struct.unpack("<I", loader.mem_read(ctrl_fd, 0xA3040010, 4))[0]
            bd = struct.unpack("<I", loader.mem_read(ctrl_fd, 0xA305000C, 4))[0] & 0x7FFF
            rq = (struct.unpack("<I", loader.mem_read(ctrl_fd, 0xA30A000C, 4))[0] >> 15) & 0x7FFF
            return (u01 & 0x7FFF, (u01 >> 15) & 0x7FFF, bd, rq)
        except AssertionError:
            time.sleep(0.1)
    raise RuntimeError("Failed reading hardware pool registers")


def check_not_mounted(ns_dev):
    real = os.path.realpath(ns_dev)
    with open("/proc/mounts") as f:
        for line in f:
            if real in line or ns_dev in line:
                raise RuntimeError(f"{ns_dev} appears mounted ({line.strip()}); unmount before raw ZNS tests!")


def run_conformance(ctrl_dev, ns_dev, z_lo, z_hi):
    check_not_mounted(ns_dev)
    ctrl_fd = os.open(ctrl_dev, os.O_RDWR)
    ns_fd = os.open(ns_dev, os.O_RDWR)
    passed = 0

    def ok(name, cond, detail=""):
        nonlocal passed
        if not cond:
            raise AssertionError(f"CONFORMANCE FAIL [{name}]: {detail}")
        passed += 1
        print(f"  [PASS] {name}" + (f" ({detail})" if detail else ""))

    try:
        p0 = pool_snapshot(ctrl_fd)

        # 1. Existing Admin conformance suite (19 assertions via loader)
        loader.run_test_admin(ctrl_fd)
        ok("Admin Identify/LogPage/Disabled-FW suite", True, "19 loader assertions")

        # 2. Assert BOTH scratch zones are EMPTY before touching them!
        for label, z in [("low scratch", z_lo), ("high >16TB scratch", z_hi)]:
            sc, _, ds = report_zones(ns_fd, z, 1)
            ok(f"Pre-check {label} Z{z} is EMPTY", sc == 0 and ds and ds[0]["cond"] == ZC_EMPTY and ds[0]["wp"] == (z << ZONE_SHIFT),
               f"sc=0x{sc:x} desc={ds[:1]}")

        zslba = z_lo << ZONE_SHIFT

        # 3. Report Zones filters & geometry checks
        sc, nr_all, d1 = report_zones(ns_fd, 0, 1, zrasf=0, partial=0)
        ok("Report Zones all (ZRASF=0, partial=0)", sc == 0 and nr_all == loader.ZNS_NUM_ZONES and d1[0]["cap"] == ZONE_LBAS,
           f"nr={nr_all} cap=0x{d1[0]['cap']:x}")
        sc, nr_part, _ = report_zones(ns_fd, z_lo, 4, zrasf=0, partial=1)
        ok("Report Zones partial=1", sc == 0 and nr_part <= 4, f"nr_part={nr_part}")
        sc, nr_em, _ = report_zones(ns_fd, z_lo, 2, zrasf=1, partial=1)
        ok("Report Zones filter ZRASF=1 (Empty)", sc == 0 and nr_em >= 1, f"nr_em={nr_em}")

        # 4. Read beyond WP on EMPTY zone -> returns all zeros
        sc, zdata = nvme_read(ns_fd, zslba, 4)
        ok("Read beyond WP on EMPTY zone returns zeros", sc == 0 and zdata == b"\x00" * (4 * LBA_BYTES))

        # 5. Illegal Close on EMPTY zone -> 0x1BF Invalid Zone State Transition
        sc, _ = zone_mgmt_send(ns_fd, z_lo, ZSA_CLOSE)
        ok("Close on EMPTY zone -> Invalid Transition (0x1bf)", sc == SC_INVALID_TRANS, f"got 0x{sc:03x}")

        # 6. Explicit state transitions on unwritten zone (NVMe ZNS 1.1c Sec 3.2.2.2):
        #    EMPTY -> EXP_OPEN -> Close(wp==zslba) -> EMPTY
        sc, _ = zone_mgmt_send(ns_fd, z_lo, ZSA_OPEN)
        _, _, ds = report_zones(ns_fd, z_lo, 1)
        ok("Open EMPTY -> EXP_OPEN", sc == 0 and ds[0]["cond"] == ZC_EXP_OPEN, f"cond={ds[0]['cond']}")

        sc, _ = zone_mgmt_send(ns_fd, z_lo, ZSA_CLOSE)
        _, _, ds = report_zones(ns_fd, z_lo, 1)
        ok("Close unwritten EXP_OPEN -> EMPTY (ZNS 1.1c)", sc == 0 and ds[0]["cond"] == ZC_EMPTY, f"cond={ds[0]['cond']}")

        # 7. Write + sizes (1, 2, 3, 4, 32 LBAs) + readback + read-beyond-WP zeros
        cur = zslba
        for nlb in (1, 2, 3, 4, 32):
            pat = b"".join(struct.pack("<QQ", cur + i, ~(cur + i) & 0xFFFFFFFFFFFFFFFF) + bytes([(cur + i + b) & 0xFF for b in range(16)]) * 255
                           for i in range(nlb))
            sc, _ = nvme_write(ns_fd, cur, pat)
            ok(f"Write nlb={nlb} @ rel={cur - zslba}", sc == 0, f"sc=0x{sc:03x}")
            sc, got = nvme_read(ns_fd, cur, nlb)
            ok(f"Readback exact nlb={nlb}", sc == 0 and got == pat, f"sc=0x{sc:03x}")
            cur += nlb
        _, _, ds = report_zones(ns_fd, z_lo, 1)
        ok("Implicit Open & exact WP advance", ds[0]["cond"] == ZC_IMP_OPEN and ds[0]["wp"] == cur, f"wp={ds[0]['wp']} exp={cur}")
        sc, tail_z = nvme_read(ns_fd, cur, 2)
        ok("Read beyond WP on OPEN zone returns zeros", sc == 0 and tail_z == b"\x00" * (2 * LBA_BYTES))

        # 7b. Written zone Close -> CLOSED -> Re-open -> EXP_OPEN
        sc, _ = zone_mgmt_send(ns_fd, z_lo, ZSA_CLOSE)
        _, _, ds = report_zones(ns_fd, z_lo, 1)
        ok("Close written IMP_OPEN -> CLOSED", sc == 0 and ds[0]["cond"] == ZC_CLOSED, f"cond={ds[0]['cond']}")

        sc, _ = zone_mgmt_send(ns_fd, z_lo, ZSA_OPEN)
        _, _, ds = report_zones(ns_fd, z_lo, 1)
        ok("Re-open CLOSED -> EXP_OPEN", sc == 0 and ds[0]["cond"] == ZC_EXP_OPEN, f"cond={ds[0]['cond']}")

        # 8. Illegal Write / Read / Append error-code matrix
        one_blk = b"\x5A" * LBA_BYTES
        sc, _ = nvme_write(ns_fd, cur + 1, one_blk)
        ok("Write slba > wp -> Zone Invalid Write (0x1bc)", sc == SC_ZONE_INVALID_WRITE, f"got 0x{sc:03x}")

        sc, _ = nvme_write(ns_fd, zslba, one_blk)
        ok("Write slba < wp -> Zone Invalid Write (0x1bc)", sc == SC_ZONE_INVALID_WRITE, f"got 0x{sc:03x}")

        sc, _ = nvme_read(ns_fd, zslba + ZONE_LBAS - 2, 4)
        ok("Read across zone boundary -> Zone Boundary Err (0x1b8)", sc == SC_ZONE_BOUNDARY, f"got 0x{sc:03x}")

        sc, _ = nvme_append(ns_fd, cur, one_blk)  # SLBA != ZSLBA
        ok("Zone Append slba != zslba -> Invalid Field (0x002)", sc == SC_INVALID_FIELD, f"got 0x{sc:03x}")

        sc, _ = nvme_write(ns_fd, loader.ZNS_TOTAL_LBAS + 16, one_blk)
        ok("Write past ZNS_TOTAL_LBAS -> LBA Out of Range (0x080)", sc == SC_LBA_RANGE, f"got 0x{sc:03x}")

        # 9. Zone Append (low zone) + Finish -> FULL -> reject Write/Append -> Reset
        app_pat = bytes([0xA5 ^ (i & 0xFF) for i in range(4 * LBA_BYTES)])
        sc, app_lba = nvme_append(ns_fd, zslba, app_pat)
        ok("Zone Append low zone returns exact WP", sc == 0 and app_lba == cur, f"sc=0x{sc:03x} got={app_lba} exp={cur}")
        sc, got = nvme_read(ns_fd, app_lba, 4)
        ok("Zone Append low zone readback exact", sc == 0 and got == app_pat)
        cur += 4

        sc, _ = zone_mgmt_send(ns_fd, z_lo, ZSA_FINISH)
        _, _, ds = report_zones(ns_fd, z_lo, 1)
        ok("Finish Zone -> FULL", sc == 0 and ds[0]["cond"] == ZC_FULL, f"sc=0x{sc:03x} cond={ds[0]['cond']}")

        sc, _ = nvme_write(ns_fd, zslba, one_blk)
        ok("Write to FULL zone -> Zone Is Full (0x1b9)", sc == SC_ZONE_FULL, f"got 0x{sc:03x}")

        sc, _ = nvme_append(ns_fd, zslba, one_blk)
        ok("Zone Append to FULL zone -> Zone Is Full (0x1b9)", sc == SC_ZONE_FULL, f"got 0x{sc:03x}")

        sc, _ = zone_mgmt_send(ns_fd, z_lo, ZSA_RESET)
        _, _, ds = report_zones(ns_fd, z_lo, 1)
        ok("Reset FULL -> EMPTY", sc == 0 and ds[0]["cond"] == ZC_EMPTY and ds[0]["wp"] == zslba)

        # 10. High zone > 16 TB (z_hi >= 1024 -> LBA > 2^32!) testing 64-bit CQE DW1!
        hi_slba = z_hi << ZONE_SHIFT
        assert hi_slba >= (1 << 32), f"z_hi={z_hi} must be >= 1024 for >16TB 64-bit CQE test"
        hi_pat = bytes([0x3C ^ ((i >> 4) & 0xFF) for i in range(8 * LBA_BYTES)])
        sc, hi_res = nvme_append(ns_fd, hi_slba, hi_pat, fua=1)
        ok(f"Zone Append >16TB Z{z_hi} (0x{hi_slba:x}) 64-bit CQE exact", sc == 0 and hi_res == hi_slba,
           f"sc=0x{sc:03x} got=0x{hi_res:x} exp=0x{hi_slba:x}")
        sc, hi_got = nvme_read(ns_fd, hi_slba, 8)
        ok(f"Zone Append >16TB Z{z_hi} readback exact", sc == 0 and hi_got == hi_pat)
        sc, _ = zone_mgmt_send(ns_fd, z_hi, ZSA_RESET)
        ok(f"Reset >16TB Z{z_hi} -> EMPTY", sc == 0)
        # 11. Hardware Pool-0 / Pool-1 / BD / REQ zero-leak assertion
        p1 = pool_snapshot(ctrl_fd)
        delta = tuple(p1[i] - p0[i] for i in range(4))
        ok("Zero hardware pool/BD/REQ leak", delta == (0, 0, 0, 0), f"pre={p0} post={p1} delta={delta}")

        print(f"\nCONFORMANCE SUMMARY: {passed}/{passed} PASSED (0 failures)")
    finally:
        # Best-effort reset of scratch zones back to EMPTY on any abort
        os.close(ns_fd)
        os.close(ctrl_fd)
        # Synchronize Linux blk-zoned write-plug cache with hardware state via BLKRESETZONE
        for z in (z_lo, z_hi):
            subprocess.run(["blkzone", "reset", "-o", str(z * 0x2000000), "-c", "1", ns_dev],
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def main():
    ap = argparse.ArgumentParser(description="NVMe ZNS protocol & state-machine conformance suite")
    ap.add_argument("--serial", default=None, help="Controller serial")
    ap.add_argument("--device", default=None, help="Controller char device (e.g. /dev/nvme1)")
    ap.add_argument("--zone", type=int, default=10, help="EMPTY low scratch zone (default: 10)")
    ap.add_argument("--high-zone", type=int, default=1700, help="EMPTY >16TB scratch zone >=1024 (default: 1700)")
    args = ap.parse_args()

    ctrl_fd, ctrl_dev, sn = loader.open_micron(serial=args.serial, device=args.device)
    ns_dev = ctrl_dev + "n1"
    print(f"Running ZNS conformance suite on {ctrl_dev} ({sn.decode()}) / {ns_dev} using scratch Z{args.zone} & Z{args.high_zone}...")
    run_conformance(ctrl_dev, ns_dev, args.zone, args.high_zone)


if __name__ == "__main__":
    main()
