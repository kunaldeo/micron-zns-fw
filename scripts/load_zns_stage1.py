#!/usr/bin/env python3
"""
Host loader and control utility for micron-zns volatile ARC HS38 firmware on Micron
ZNS NVMe SSDs running factory/engineering firmware G0ZZ0008 (Tomcat2 controller).

100% volatile: stages ARC HS38 code in HS0 DRAM (0x21100000), enables ZNS NS1 in SRAM/DCCM,
installs HS0 runtime hooks, and wires native Linux ZNS I/O to N48R SLC NAND IPC.
Nothing is written to boot NOR or firmware NAND slots; a cold power cycle restores stock G0ZZ0008.

Usage:
  sudo python3 scripts/load_zns_stage1.py load-rescan [--serial <SN>] [--device /dev/nvmeX]
  sudo python3 scripts/load_zns_stage1.py nand-on     [--serial <SN>] [--force]
  sudo python3 scripts/load_zns_stage1.py status      [--serial <SN>]
  sudo python3 scripts/load_zns_stage1.py dry-on | dry-off | poll-rings | test-admin
"""
import argparse
import ctypes
import fcntl
import glob
import os
import shutil
import struct
import subprocess
import sys
import time
import zlib

NVME_IOCTL_ADMIN_CMD = 0xC0484E41
EXPECTED_FW_REV = "G0ZZ0008"

CODE_BASE       = 0x21100000
CODE_ARENA_SIZE = 0x10000           # 64 KiB total [0x21100000..0x21110000), safely below stock 0x21111b58
HS0_ARENA_SIZE  = 0xD000            # 52 KiB HS0 [0x21100000..0x2110D000)
HS3_CODE_BASE   = 0x2110D000
HS3_ARENA_SIZE  = 0xF00             # 3.75 KiB HS3 [0x2110D000..0x2110DF00)
EM1_CODE_BASE   = 0x2110DF00
EM1_ARENA_SIZE  = 0x100             # 256 B EM1 early Pool-1 release [0x2110DF00..0x2110E000)
HS2_CODE_BASE   = 0x2110E000
HS2_ARENA_SIZE  = 0x3000            # 12 KiB HS2 [0x2110E000..0x21111000), strictly below HS1 (0x21111100)
HS3_TBL_RD      = 0x20f9b4fc
HS2_TBL_WR      = 0x20ec834c
STOCK_HS3_RD    = struct.pack("<I", 0x20f9a190)
STOCK_HS2_WR    = struct.pack("<I", 0x20ec58a0)
HS1_CODE_BASE   = 0x21111100
HS1_ARENA_SIZE  = 0xA00             # 2.5 KiB HS1 [0x21111100..0x21111B00), strictly below stock 0x21111b5c
HS1_TBL_IDRM    = 0x20e99e2c
STOCK_HS1_IDRM  = struct.pack("<I", 0x20e92818)
HS1_RING_ADDR   = 0x4220E000
HS1_RING_MAGIC  = 0x48533152
MAILBOX_ADDR    = 0x42200000
IO_LOG_ADDR     = 0x42201000
ZONE_TABLE_ADDR = 0x42390000
ZONE_BLK_MAP    = 0x42410000
ZONE_ERASED_MASK = 0x42208000
SMART_PERSIST_ADDR = 0x4220C000
WAL_CFG_ADDR     = 0x42206800
AUX_CMD_ADDR     = 0x42206C00
WAL_FLUSHED_LBA  = 0x42241000
ZMAP_HDR_ADDR    = 0x42270000
ZMAP_SPARE_ADDR  = 0x42274000
ZMAP_BAD_BMP_ADDR = 0x42278000
AUX_SLC_BUF      = 0x42280000
FOGGY_RING_BASE  = 0x50000000
WAL_CFG_MAGIC    = 0x57414C31
WAL_REC_MAGIC    = 0x5A57414C
ZMAP_MAGIC       = 0x5A4D4150
ZMAP_SPARE_MAGIC = 0x5A535052
SMART_MAGIC      = 0x534D5254
AUX_CMD_MAGIC    = 0x41555831
WAL_TYPE_DELTA   = 1
WAL_TYPE_CKPT    = 2
WAL_TYPE_EXT     = 3
WAL_TYPE_INTENT  = 4
WAL_BANK_BLKS_CH = 6
WAL_BANK_SLOTS   = 33792            # 8 ch x 6 blks x 704 SLC pages = 528 MiB/bank (> 16 open zones!)
WAL_BANK_ERASED_ALL = (1 << 48) - 1
WAL_CKPT_PAGES   = 2
ZMAP_VERSION     = 2
ZMAP_BMAP_BYTES  = 1373184          # 1,788 x 384 x 2 B = exact same 84 pages!
ZMAP_BAD_BMP_BASE = 2744            # 2744..3255 inclusive = 512 bits/die x 256 dies = 16 KiB
AUX_ST_PENDING   = 1
AUX_ST_RUNNING   = 2
AUX_ST_DONE      = 3
AUX_ST_ERR       = 4
AUX_OP_SAVE_ZMAP   = 2
AUX_OP_LOAD_ZMAP   = 3
AUX_OP_RECOVER_WAL = 4
AUX_OP_RELOC_ZONE  = 5
AUX_OP_ERASE_BLKS  = 6
AUX_OP_COMMIT_CKPT = 7

JT_8007_0050    = 0x80014ad8
CNS6_PREVAL     = 0x80015444
ADMIN_JT_GETLOG = 0x800154a8
ADMIN_JT_FW_CMT = 0x800154e0
ADMIN_JT_FW_DL  = 0x800154e4
ADMIN_DEF_HNDL  = 0x20df6bac
ADMIN_DESC_0x10 = 0x20e62518
ADMIN_DESC_0x11 = 0x20e62524
DCCM_ZSZE_ADDR  = 0x8001ae54

POST_CQE_ADDR   = 0x20dfb480
CQE_DW0_ADDR    = 0x20dfb4c2
CQE_DW1_ADDR    = 0x20df3020
Q2_LOOKUP_ADDR  = 0x20df6c18
IPC294_ADDR     = 0x20df02e8
LOG_PREVAL_ADDR = 0x20e01d10
IDNS_NOWS_ADDR  = 0x20e269be
FE_HIF_13_ADDR  = 0x20fbe4b4
FE_HIF_15_ADDR  = 0x20fbe4cc

# Exact stock G0ZZ0008 bytes verified against HS0_high_20dc7000.bin and HS0 DCCM
STOCK_POST_CQE   = bytes.fromhex("d01c48b3041c8633")
STOCK_CQE_DW0    = bytes.fromhex("0a002100ed70")
STOCK_CQE_DW1    = bytes.fromhex("0c70403e3e104038")
STOCK_Q2_LOOKUP  = bytes.fromhex("c340e5204018")
STOCK_LOG_PREVAL = bytes.fromhex("49680041")
STOCK_IDNS_NOWS  = bytes.fromhex("481fc511")
STOCK_IPC294     = bytes.fromhex("001e00708142c814e07ee078e078e0780041c3400180d8e72020800f01001c7f")
STOCK_GETLOG_JT  = struct.pack("<I", 0x20df6a62)

ZNS_BASE_BLK      = 100
ZNS_NUM_ZONES     = 1788            # 1,788 x 16.00 GiB = 30.72 TB (30,717,606,100,992 B, 27.94 TiB)
ZNS_ZONE_LBAS     = 0x400000        # 4,194,304 x 4 KiB = 16.00 GiB zones (96-die wide 4-plane QLC)
ZNS_ZONE_DIES     = 96              # 96 dies/zone (12 tiers x 8 ch, grp=(12*z+tier)&31)
ZNS_PLANES        = 4               # 4 independent planes/die per super-WL (256 KiB/super-WL)
ZNS_SB_BLKS       = 32              # 32 physical blocks per 8-die erase tier
ZNS_BLKS_PER_DIE  = 1               # 1 virtual 4-plane superblock/die (384 blks = 16,896 MiB -> 16,384 MiB!)
ZNS_BLKS_PER_ZONE = ZNS_ZONE_DIES * ZNS_PLANES
ZNS_TOTAL_LBAS    = ZNS_NUM_ZONES * ZNS_ZONE_LBAS  # 0x1bf000000 = 30.72 TB
ONFI_BLOCKS_LUN   = 3268            # MT29FB16T08GALAAD6JC ONFI blocks_per_lun
TOTAL_DIES        = 256             # 8 ch x 8 CE x 4 LUN

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def default_artifact(ext):
    for rel in (
        os.path.join("build", f"zns_stage1.{ext}"),
        os.path.join("firmware", f"zns_stage1.{ext}"),
        f"zns_stage1.{ext}",
    ):
        p = os.path.join(REPO_ROOT, rel)
        if os.path.isfile(p):
            return p
    return os.path.join(REPO_ROOT, "build", f"zns_stage1.{ext}")


def load_elf_symbols(elf_path):
    """Parse ELF32 little-endian .symtab/.strtab directly in pure Python (no arc-elf32-nm needed at runtime)."""
    data = open(elf_path, "rb").read()
    assert data[:4] == b"\x7fELF" and data[4] == 1 and data[5] == 1, f"Not an ELF32-LE file: {elf_path}"
    e_shoff, e_shentsize, e_shnum = struct.unpack_from("<I10xHH", data, 32)
    shdrs = [struct.unpack_from("<10I", data, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    syms = {}
    for sh in shdrs:
        if sh[1] != 2:  # SHT_SYMTAB
            continue
        sym_off, sym_sz, str_idx, entsz = sh[4], sh[5], sh[6], sh[9] or 16
        str_off, str_sz = shdrs[str_idx][4], shdrs[str_idx][5]
        strtab = data[str_off : str_off + str_sz]
        for off in range(sym_off, sym_off + sym_sz, entsz):
            st_name, st_value, _, st_info, _, st_shndx = struct.unpack_from("<IIIBBH", data, off)
            if st_name and st_shndx != 0:
                end = strtab.find(b"\x00", st_name)
                name = strtab[st_name : end if end != -1 else len(strtab)].decode("ascii", "ignore")
                if name:
                    syms[name] = st_value
    return syms


def resolve_elf_symbol(elf_path, sym_name):
    syms = load_elf_symbols(elf_path)
    if sym_name not in syms:
        raise RuntimeError(f"Symbol {sym_name} not found in {elf_path}")
    return syms[sym_name]


class Cmd(ctypes.Structure):
    _fields_ = [
        ("opcode", ctypes.c_uint8), ("flags", ctypes.c_uint8), ("rsvd1", ctypes.c_uint16),
        ("nsid", ctypes.c_uint32), ("cdw2", ctypes.c_uint32), ("cdw3", ctypes.c_uint32),
        ("metadata", ctypes.c_uint64), ("addr", ctypes.c_uint64),
        ("metadata_len", ctypes.c_uint32), ("data_len", ctypes.c_uint32),
        ("cdw10", ctypes.c_uint32), ("cdw11", ctypes.c_uint32),
        ("cdw12", ctypes.c_uint32), ("cdw13", ctypes.c_uint32),
        ("cdw14", ctypes.c_uint32), ("cdw15", ctypes.c_uint32),
        ("timeout_ms", ctypes.c_uint32), ("result", ctypes.c_uint32),
    ]


def admin(fd, op, nsid, buf, cdw10, cdw11=0, cdw12=0, cdw13=0, timeout_ms=5000):
    addr = ctypes.addressof(buf) if buf is not None else 0
    dlen = len(buf) if buf is not None else 0
    c = Cmd(opcode=op, nsid=nsid, addr=addr, data_len=dlen,
            cdw10=cdw10, cdw11=cdw11, cdw12=cdw12, cdw13=cdw13, timeout_ms=timeout_ms)
    return fcntl.ioctl(fd, NVME_IOCTL_ADMIN_CMD, c), c.result


def vs_xfer(fd, cls, code, payload=b"", c2len=4096):
    pkt = struct.pack("<BBHHHI", 0, 0, cls, code, 0, len(payload)) + payload
    c1len = max(4096, ((len(pkt) + 4095) // 4096) * 4096)
    b1 = (ctypes.c_ubyte * c1len)()
    ctypes.memmove(b1, pkt, len(pkt))
    rc, _ = admin(fd, 0xC1, 0, b1, (c1len // 4) - 1)
    if rc != 0:
        return rc, None, b""
    b2 = (ctypes.c_ubyte * c2len)()
    for attempt in range(500):
        ctypes.memset(b2, 0, c2len)
        rc, _ = admin(fd, 0xC2, 0, b2, (c2len // 4) - 1)
        if rc != 0:
            return rc, None, b""
        resp = bytes(b2)
        st, plen = struct.unpack_from("<HI", resp, 6)
        if st != 0xFFFE:
            return 0, st, resp[:min(c2len, 12 + plen)]
        if attempt >= 4:
            time.sleep(0.002)
    return -1, 0xFFFE, b""

def mem_read(fd, addr, size):
    if size == 0:
        return b""
    aligned_start = addr & ~3
    aligned_end = (addr + size + 3) & ~3
    total = aligned_end - aligned_start
    out = bytearray()
    while len(out) < total:
        chunk = min(4096, total - len(out))
        rc, st, raw = vs_xfer(fd, 0x8007, 0x003A, struct.pack("<II", aligned_start + len(out), chunk), 8192)
        assert rc == 0 and st == 0, (hex(aligned_start + len(out)), hex(st))
        out.extend(raw[44:44 + chunk])
    off = addr - aligned_start
    return bytes(out[off:off + size])


def mem_write(fd, addr, data):
    if not data:
        return
    aligned_start = addr & ~3
    aligned_end = (addr + len(data) + 3) & ~3
    if aligned_start != addr or aligned_end != addr + len(data):
        buf = bytearray(mem_read(fd, aligned_start, aligned_end - aligned_start))
        off = addr - aligned_start
        buf[off:off + len(data)] = data
        addr = aligned_start
        data = bytes(buf)
    pos = 0
    while pos < len(data):
        chunk = data[pos:pos + 2048]
        rc, st, _ = vs_xfer(fd, 0x8007, 0x003B, struct.pack("<II", addr + pos, len(chunk)) + chunk, 4096)
        assert rc == 0 and st == 0, (hex(addr + pos), hex(st) if st is not None else None)
        pos += len(chunk)
def flush_dcache(fd):
    # Evict HS0 L1 D-cache using 512 KiB of read-only cached firmware text in [0x20e00000..0x20e80000)
    # plus a second pass so set-0x080 (_init_hw_ns1_entry @ 0x21100080) is 100% guaranteed evicted to DRAM.
    for off in range(0, 768 * 1024, 4096):
        mem_read(fd, 0x20e00000 + off, 4096)
    for k in range(32):
        mem_read(fd, 0x20e00080 + k * 4096, 64)

def _sysfs_str(path):
    try:
        return open(path).read().strip()
    except OSError:
        return ""


def open_micron(serial=None, device=None):
    serial = serial or os.environ.get("MICRON_SERIAL")
    matches = []
    for d in sorted(glob.glob("/sys/class/nvme/nvme*")):
        ctrl = os.path.basename(d)
        dev = f"/dev/{ctrl}"
        sn = _sysfs_str(os.path.join(d, "serial"))
        fw = _sysfs_str(os.path.join(d, "firmware_rev"))
        st = _sysfs_str(os.path.join(d, "state"))
        if device and dev != device:
            continue
        if serial and sn != serial:
            continue
        if not device and not serial and fw != EXPECTED_FW_REV:
            continue
        matches.append((dev, sn.encode(), fw, st))
    if not matches:
        raise RuntimeError(
            f"No matching Micron {EXPECTED_FW_REV} controller found "
            f"(serial={serial!r}, device={device!r}). Check `nvme list` and /sys/class/nvme/*/state."
        )
    if len(matches) > 1:
        desc = ", ".join(f"{dev} (SN={sn.decode()} FW={fw} state={st})" for dev, sn, fw, st in matches)
        raise RuntimeError(f"Multiple matching controllers found: {desc}. Pass --serial or --device.")
    dev, sn, fw, st = matches[0]
    if fw != EXPECTED_FW_REV:
        raise RuntimeError(f"Refusing to run on {dev} ({sn.decode()}): firmware_rev={fw!r} != {EXPECTED_FW_REV!r}")
    if st != "live":
        raise RuntimeError(f"Controller {dev} ({sn.decode()}) is in state={st!r} (cold power cycle required).")
    fd = os.open(dev, os.O_RDWR)
    idbuf = (ctypes.c_ubyte * 4096)()
    rc, _ = admin(fd, 6, 0, idbuf, 1)
    id_sn = bytes(idbuf)[4:24].strip()
    id_fw = bytes(idbuf)[64:72].strip().decode("ascii", "ignore")
    assert rc == 0 and id_sn == sn and id_fw == EXPECTED_FW_REV, (dev, id_sn, id_fw)
    return fd, dev, sn


def read_mailbox(fd):
    return struct.unpack("<50I", mem_read(fd, MAILBOX_ADDR, 200))

def read_zone_table(fd, count=ZNS_NUM_ZONES):
    raw = mem_read(fd, ZONE_TABLE_ADDR, count * 40)
    zones = []
    for z in range(count):
        wp, wend, mask, wbuf_wl, fine_end, foggy_end, state, buf_idx, _pad = struct.unpack_from("<QQQIIIBBH", raw, z * 40)
        zones.append((wp, state, mask, wbuf_wl))
    return zones
def zone_die_to_tuple(z, die_in_grp):
    tier = die_in_grp >> 3
    grp  = (z * 12 + tier) & 31
    ch   = die_in_grp & 7
    ce   = grp & 7
    lun  = (grp >> 3) & 3
    return ch, ce, lun


def populate_good_block_map(fd, force=False):
    """Query GET_DEFECT_LIST (0x0004/0x000C) across ALL 256 dies (8 ch x 8 CE x 4 LUN)
    and write the 14,305 x 48 bad-block-free QLC block map (1.31 MiB) to ZONE_BLK_MAP."""
    mb = read_mailbox(fd)
    if mb[0] == 0x5A4E5333 and mb[37] != 0:
        raise RuntimeError("Refusing to rewrite ZONE_BLK_MAP while controller I/O is active (busy != 0).")
    if not force and mb[0] == 0x5A4E5333:
        if mb[24] != 0:
            raise RuntimeError(
                f"Refusing to rebuild ZONE_BLK_MAP after writes occurred (write_cnt={mb[24]}). "
                f"Pass --force only if you intend to discard existing zone data."
            )
        zones = read_zone_table(fd, min(ZNS_NUM_ZONES, 256))
        dirty = [z for z, (wp, st, mask, _) in enumerate(zones)
                 if wp != z * ZNS_ZONE_LBAS or mask != 0]
        if dirty:
            raise RuntimeError(
                f"Refusing to switch/rebuild NAND block map with non-empty zones {dirty[:8]}... "
                f"(prevents WP/backing mismatch). Reset zones first or pass --force."
            )

    print(f"Scanning GET_DEFECT_LIST across all {TOTAL_DIES} N48R dies (8 ch x 8 CE x 4 LUN)...")
    t0 = time.monotonic()
    bad_by_tuple = {}
    total_bad = 0
    min_good = 999999
    for ch in range(8):
        for ce in range(8):
            for lun in range(4):
                rc, st, raw = vs_xfer(fd, 0x0004, 0x000C, struct.pack("<HHHH", ch, ce, lun, 0), 16384)
                assert rc == 0 and st == 0, (ch, ce, lun, rc, hex(st))
                payload = raw[44:]
                assert len(payload) >= 4, f"Short GET_DEFECT_LIST payload on ({ch},{ce},{lun}): {len(payload)} B"
                cnt = struct.unpack_from("<I", payload, 0)[0]
                need = 4 + cnt * 8
                assert len(payload) >= need, (
                    f"Truncated GET_DEFECT_LIST on ({ch},{ce},{lun}): cnt={cnt} needs {need} B, got {len(payload)} B"
                )
                bad = set()
                for i in range(cnt):
                    dw1, _dw2 = struct.unpack_from("<II", payload, 4 + i * 8)
                    bad.add((dw1 >> 11) & 0xFFF)
                bad_by_tuple[(ch, ce, lun)] = bad
                total_bad += len(bad)
                good_cnt = sum(1 for b in range(ZNS_BASE_BLK, ONFI_BLOCKS_LUN) if b not in bad)
                if good_cnt < min_good:
                    min_good = good_cnt

    # Also exclude Micron factory/firmware-reserved blocks (VS 0x0004/0x0015 GET_FIRMWARE_RESERVED_BLOCK_LIST)
    rc_fw, st_fw, raw_fw = vs_xfer(fd, 0x0004, 0x0015, b"", 16384)
    fw_res_cnt = 0
    if rc_fw == 0 and st_fw == 0 and len(raw_fw) >= 48:
        rcnt = struct.unpack_from("<I", raw_fw, 44)[0]
        for i in range(min(rcnt, (len(raw_fw) - 48) // 4)):
            b0, b1, blk = struct.unpack_from("<BBH", raw_fw, 48 + i * 4)
            tup = (b0 & 7, (b0 >> 3) & 7, b1)
            if tup in bad_by_tuple:
                bad_by_tuple[tup].add(blk)
                fw_res_cnt += 1
        min_good = min(
            sum(1 for b in range(ZNS_BASE_BLK, ONFI_BLOCKS_LUN) if b not in bad)
            for bad in bad_by_tuple.values()
        )
    print(f"Excluded {fw_res_cnt} firmware-reserved blocks (VS 0x0004/0x0015; min_good={min_good}/die).")
    # Independent per-plane cursors: pl in 0..3 allocates strictly from {100+pl, 104+pl, 108+pl, ...}
    cursor = {(ch, ce, lun, pl): ZNS_BASE_BLK + pl
              for (ch, ce, lun) in bad_by_tuple for pl in range(ZNS_PLANES)}
    bmap = bytearray(ZNS_NUM_ZONES * ZNS_BLKS_PER_ZONE * 2)
    skipped = 0
    for z in range(ZNS_NUM_ZONES):
        base_idx = z * ZNS_BLKS_PER_ZONE
        for die_in_grp in range(ZNS_ZONE_DIES):
            ch, ce, lun = zone_die_to_tuple(z, die_in_grp)
            bad = bad_by_tuple[(ch, ce, lun)]
            for pl in range(ZNS_PLANES):
                cand = cursor[(ch, ce, lun, pl)]
                while cand in bad:
                    cand += ZNS_PLANES
                    skipped += 1
                assert cand < ONFI_BLOCKS_LUN and (cand & 3) == pl, (
                    f"4-plane block overflow on ({ch},{ce},{lun}) pl={pl} z={z} die={die_in_grp}: {cand}"
                )
                struct.pack_into("<H", bmap, (base_idx + die_in_grp * ZNS_PLANES + pl) * 2, cand)
                cursor[(ch, ce, lun, pl)] = cand + ZNS_PLANES

    dt_scan = time.monotonic() - t0
    print(
        f"Scanned {TOTAL_DIES} dies in {dt_scan:.1f}s (min_good={min_good}/die, {total_bad} defects, skipped {skipped}); "
        f"uploading {len(bmap):,} B ZONE_BLK_MAP @ 0x{ZONE_BLK_MAP:08x}..."
    )
    t1 = time.monotonic()
    bmap_bytes = bytes(bmap)
    mem_write(fd, ZONE_BLK_MAP, bmap_bytes)
    dt_up = time.monotonic() - t1
    print(
        f"Loaded bad-block-free 4-plane {ZNS_NUM_ZONES}x{ZNS_BLKS_PER_ZONE} QLC zone map ({ZNS_NUM_ZONES * 16 / 1024:.2f} TiB / "
        f"{ZNS_NUM_ZONES * 17179869184 / 1e12:.2f} TB) in {dt_up:.1f}s!"
    )
    # Deterministically allocate disjoint CE1/LUN0 SLC blocks from top 3255 downward:
    #   [0]     = ZMAP Copy A (8 blks, 1/ch)
    #   [1]     = ZMAP Copy B (8 blks, 1/ch)
    #   [2..7]  = WAL Bank 0  (48 blks, 6/ch = 528 MiB)
    #   [8..13] = WAL Bank 1  (48 blks, 6/ch = 528 MiB)
    used_by_die = {(ch, ce, lun): set() for ch in range(8) for ce in range(8) for lun in range(4)}
    max_used_plane = {(ch, ce, lun, pl): ZNS_BASE_BLK + pl
                      for ch in range(8) for ce in range(8) for lun in range(4) for pl in range(4)}
    for z in range(ZNS_NUM_ZONES):
        base_idx = z * ZNS_BLKS_PER_ZONE
        for die_in_grp in range(ZNS_ZONE_DIES):
            ch, ce, lun = zone_die_to_tuple(z, die_in_grp)
            u = used_by_die[(ch, ce, lun)]
            for pl in range(ZNS_PLANES):
                blk = struct.unpack_from("<H", bmap_bytes, (base_idx + die_in_grp * ZNS_PLANES + pl) * 2)[0]
                u.add(blk)
                if blk > max_used_plane[(ch, ce, lun, pl)]:
                    max_used_plane[(ch, ce, lun, pl)] = blk

    zmap_blks = [[0] * 8 for _ in range(2)]
    bank_blks = [[[0] * WAL_BANK_BLKS_CH for _ in range(8)] for _ in range(2)]
    ce1_reserved_min = [3256] * 8
    for ch in range(8):
        bad = bad_by_tuple[(ch, 1, 0)]
        u = used_by_die[(ch, 1, 0)]
        max_u = max(u)
        cands = [b for b in range(3255, max_u, -1) if b not in bad and b not in u]
        assert len(cands) >= 14, f"Insufficient CE1/LUN0 SLC metadata/WAL blocks on ch={ch}: {len(cands)}"
        zmap_blks[0][ch] = cands[0]
        zmap_blks[1][ch] = cands[1]
        bank_blks[0][ch] = cands[2:8]
        bank_blks[1][ch] = cands[8:14]
        ce1_reserved_min[ch] = min(cands[0:14])

    # Build per-(die, plane) spare pool & 16 KiB O(1) bad-block bitmap over [2744..3255] (unlimited capacity!)
    spare_top = [[0] * 4 for _ in range(256)]
    spare_min = [[0] * 4 for _ in range(256)]
    spare_rem = [0] * 256
    bad_bmp = bytearray(16384)
    retired_cnt = 0
    for ch in range(8):
        for ce in range(8):
            for lun in range(4):
                die_id = (ch << 5) | (ce << 2) | lun
                bad = bad_by_tuple[(ch, ce, lun)]
                ceil_blk = (ce1_reserved_min[ch] - 1) if (ce == 1 and lun == 0) else 3255
                rem_d = 0
                for pl in range(4):
                    smin = max_used_plane[(ch, ce, lun, pl)]
                    assert smin >= ZMAP_BAD_BMP_BASE, f"smin {smin} < ZMAP_BAD_BMP_BASE on die {die_id} pl={pl}"
                    stop = ceil_blk - ((ceil_blk - pl) & 3)
                    spare_min[die_id][pl] = smin
                    spare_top[die_id][pl] = stop
                    b = stop
                    while b > smin + 4:
                        if b in bad:
                            off = b - ZMAP_BAD_BMP_BASE
                            bad_bmp[(die_id << 6) + (off >> 3)] |= (1 << (off & 7))
                            retired_cnt += 1
                        else:
                            rem_d += 1
                        b -= 4
                spare_rem[die_id] = rem_d
    init_min_spare = min(spare_rem)

    bmap_crc = zlib.crc32(bmap_bytes) & 0xFFFFFFFF
    return bmap_crc, bank_blks, zmap_blks, spare_top, spare_min, spare_rem, bytes(bad_bmp), retired_cnt, init_min_spare

def pack_wal_cfg(bmap_crc, bank_blks, zmap_blks, active_bank=0, next_slot=0, next_seq=1,
                 last_mf_slot=0xFFFFFFFF, intent_armed=0, bank_erased=(0, 0), commits_ok=0, rollovers_ok=0):
    hdr = struct.pack(
        "<IIIIQIIQQIIII",
        WAL_CFG_MAGIC, bmap_crc, active_bank, next_slot, next_seq,
        last_mf_slot, intent_armed, bank_erased[0], bank_erased[1],
        commits_ok, rollovers_ok, 0, 0,
    )
    blks = bytearray()
    for b in range(2):
        for ch in range(8):
            blks += struct.pack("<6H", *bank_blks[b][ch])
    for c in range(2):
        blks += struct.pack("<8H", *zmap_blks[c])
    return hdr + bytes(blks)


def read_wal_cfg_summary(fd):
    raw = mem_read(fd, WAL_CFG_ADDR, 64)
    return struct.unpack("<IIIIQIIQQIIII", raw)


def pack_zmap_spare(init_min_spare, cur_min_spare, spare_top, spare_min, spare_rem, bad_bmp, retired_cnt):
    bmp_crc = zlib.crc32(bad_bmp) & 0xFFFFFFFF
    buf = bytearray(16384)
    struct.pack_into("<6I", buf, 0, ZMAP_SPARE_MAGIC, 1, init_min_spare, cur_min_spare, retired_cnt, bmp_crc)
    off = 24
    for d in range(256):
        struct.pack_into("<4H", buf, off, *spare_top[d])
        off += 8
    for d in range(256):
        struct.pack_into("<4H", buf, off, *spare_min[d])
        off += 8
    struct.pack_into("<256H", buf, off, *spare_rem)
    crc = zlib.crc32(buf[:16380]) & 0xFFFFFFFF
    struct.pack_into("<I", buf, 16380, crc)
    return bytes(buf), crc

def pack_smart_persist(init_min_spare, cur_min_spare, power_cycles=1, unsafe_shutdowns=0):
    return struct.pack(
        "<4I9Q",
        SMART_MAGIC, init_min_spare, cur_min_spare, 0,
        power_cycles, unsafe_shutdowns, 0, 0, 0, 0, 0, 0, 0,
    )


def pack_zmap_hdr(gen, bmap_crc, spare_crc, copy_idx, sn, bank_blks, zmap_blks, smart_bytes):
    buf = bytearray(16384)
    sn_pad = (sn[:24] if isinstance(sn, bytes) else sn.encode("ascii")[:24]).ljust(24, b"\x00")
    struct.pack_into(
        "<IIQIIIIII", buf, 0,
        ZMAP_MAGIC, ZMAP_VERSION, gen, bmap_crc, spare_crc, ZMAP_BMAP_BYTES, 85, copy_idx, 0,
    )
    buf[40:64] = sn_pad
    off = 64
    for b in range(2):
        for ch in range(8):
            struct.pack_into("<6H", buf, off, *bank_blks[b][ch])
            off += 12
    for c in range(2):
        struct.pack_into("<8H", buf, off, *zmap_blks[c])
        off += 16
    buf[off : off + len(smart_bytes)] = smart_bytes
    return bytes(buf)


def run_aux_cmd(fd, elf_path, op, arg0=0, arg1=0, timeout_s=180.0):
    """Submit an asynchronous FE_FeTask AUX operation (ZMAP/WAL/RELOC/ERASE) using zero READ_DIRECT calls."""
    prev_ep = struct.unpack("<I", mem_read(fd, AUX_CMD_ADDR + 48, 4))[0]
    epoch = (prev_ep + 1) & 0xFFFFFFFF
    if epoch == 0:
        epoch = 1
    hdr = struct.pack(
        "<10IQ3I",
        AUX_CMD_MAGIC, op, AUX_ST_PENDING, arg0, arg1,
        0, 0, 0, 0, 0, 0, epoch, 0, 0,
    )
    mem_write(fd, AUX_CMD_ADDR, hdr)
    kick_entry = resolve_elf_symbol(elf_path, "_aux_kick_entry")
    orig_jt = struct.unpack("<I", mem_read(fd, JT_8007_0050, 4))[0]
    try:
        mem_write(fd, JT_8007_0050, struct.pack("<I", kick_entry))
        rc, st, _ = vs_xfer(fd, 0x8007, 0x0050, b"", 4096)
        assert rc == 0 and st == 0, f"_aux_kick_entry failed: rc={rc} st={st!r}"
    finally:
        mem_write(fd, JT_8007_0050, struct.pack("<I", orig_jt))

    t0 = time.monotonic()
    last_log = t0
    while True:
        raw = mem_read(fd, AUX_CMD_ADDR, 128)
        _, _, state, _, _, status, res0, res1, res2, res3, res_seq, ep, prog, dcnt = struct.unpack_from("<10IQ3I", raw, 0)
        if ep == epoch and state in (AUX_ST_DONE, AUX_ST_ERR):
            dz = list(struct.unpack_from(f"<{min(dcnt, 16)}I", raw, 60)) if dcnt else []
            return state, status, res0, res1, res2, res3, res_seq, dz
        now = time.monotonic()
        if now - last_log >= 2.0:
            print(f"    [AUX op={op} arg0={arg0}] t={now-t0:.1f}s state={state} prog={prog}", flush=True)
            last_log = now
        if now - t0 > timeout_s:
            raise TimeoutError(f"AUX op={op} arg0={arg0} timed out after {timeout_s}s (state={state}, prog={prog})")
        time.sleep(0.05)

def provision_fresh_zmap_and_wal(fd, elf_path, sn, fresh_wal=False):
    """Build fresh 256-die ZONE_BLK_MAP + spare pool, persist mirrored ZMAP v1 (Copy A & B), and commit clean WAL CKPT."""
    t0 = time.monotonic()
    bmap_crc, bank_blks, zmap_blks, spare_top, spare_min, spare_rem, bad_bmp, retired_cnt, init_min_spare = (
        populate_good_block_map(fd, force=True)
    )
    spare_bytes, spare_crc = pack_zmap_spare(
        init_min_spare, init_min_spare, spare_top, spare_min, spare_rem, bad_bmp, retired_cnt
    )
    smart_bytes = pack_smart_persist(init_min_spare, init_min_spare, power_cycles=1, unsafe_shutdowns=0)
    zhdr_bytes  = pack_zmap_hdr(1, bmap_crc, spare_crc, 0, sn, bank_blks, zmap_blks, smart_bytes)
    wcfg_bytes  = pack_wal_cfg(bmap_crc, bank_blks, zmap_blks, active_bank=0, next_slot=0, next_seq=1)

    mem_write(fd, ZMAP_SPARE_ADDR, spare_bytes)
    mem_write(fd, ZMAP_BAD_BMP_ADDR, bad_bmp)
    mem_write(fd, ZMAP_HDR_ADDR, zhdr_bytes)
    mem_write(fd, SMART_PERSIST_ADDR, smart_bytes)
    mem_write(fd, WAL_CFG_ADDR, wcfg_bytes)
    flush_dcache(fd)

    # Persist BOTH ZMAP mirrors (Copy A = 0, Copy B = 1) via fast 8-channel HS2 SLC engine
    for ci in (0, 1):
        st_s, err_s, rcrc, _, _, _, rgen, _ = run_aux_cmd(fd, elf_path, AUX_OP_SAVE_ZMAP, arg0=ci)
        assert st_s == AUX_ST_DONE and err_s == 0, f"AUX_OP_SAVE_ZMAP copy={ci} failed: st={st_s} err=0x{err_s:x}"

    # Invalidate slot-0 blocks on both WAL banks so stale records can never shadow a fresh format
    er_items = struct.pack("<HHHH", 0, 1, 0, bank_blks[0][0][0]) + struct.pack("<HHHH", 0, 1, 0, bank_blks[1][0][0])
    mem_write(fd, AUX_SLC_BUF, er_items)
    st_e, err_e, *_ = run_aux_cmd(fd, elf_path, AUX_OP_ERASE_BLKS, arg0=2)
    assert st_e == AUX_ST_DONE and err_e == 0, f"AUX_OP_ERASE_BLKS (WAL invalidate) failed: err=0x{err_e:x}"

    # Commit clean initial WAL checkpoint (seq=1) on Bank 0 so next_seq=2 & OPEN_INTENT arms on first write
    mem_write(fd, MAILBOX_ADDR + 25 * 4, struct.pack("<I", 1))
    st_c, err_c, *_ = run_aux_cmd(fd, elf_path, AUX_OP_COMMIT_CKPT)
    assert st_c == AUX_ST_DONE and err_c == 0, f"Initial AUX_OP_COMMIT_CKPT failed: err=0x{err_c:x}"

    print(
        f"[PROVISION] Saved mirrored ZMAP v{ZMAP_VERSION} (gen=1, bmap_crc=0x{bmap_crc:08x}, min_spare={init_min_spare}/die, "
        f"retired_init={retired_cnt}) + clean 2x528 MiB WAL CKPT in {time.monotonic() - t0:.2f}s!"
    )

def fast_recover_zmap_and_wal(fd, elf_path, sn, fresh_wal=False):
    """Fast (~0.3s) in-firmware ZMAP + 528 MiB SLC WAL recovery + automatic unclean-crash zone relocation."""
    # Keep host NVMe I/O gated until recovery + any unclean-crash relocation finishes!
    mem_write(fd, MAILBOX_ADDR + 48 * 4, struct.pack("<I", 0))
    mem_write(fd, MAILBOX_ADDR + 25 * 4, struct.pack("<I", 1))
    flush_dcache(fd)

    if fresh_wal:
        provision_fresh_zmap_and_wal(fd, elf_path, sn, fresh_wal=True)
        mem_write(fd, MAILBOX_ADDR + 48 * 4, struct.pack("<I", 1))
        flush_dcache(fd)
        return False

    t0 = time.monotonic()
    st_z, err_z, bmap_crc, copy_idx, cur_spare, _, zgen, _ = run_aux_cmd(fd, elf_path, AUX_OP_LOAD_ZMAP)
    if st_z == AUX_ST_ERR and err_z == 0xFF03:
        print(f"[ZMAP] No persisted ZMAP found on CE1/LUN0 ({time.monotonic() - t0:.2f}s); provisioning fresh ZMAP + WAL...")
        provision_fresh_zmap_and_wal(fd, elf_path, sn, fresh_wal=True)
        mem_write(fd, MAILBOX_ADDR + 48 * 4, struct.pack("<I", 1))
        flush_dcache(fd)
        return False
    if st_z != AUX_ST_DONE or err_z != 0:
        raise RuntimeError(
            f"FAIL CLOSED: Persisted ZMAP load failed (state={st_z}, err=0x{err_z:04x}). "
            f"Pass --fresh-wal ONLY if you intend to wipe and re-provision the drive."
        )

    # Validate drive serial guard embedded in ZMAP header
    zh_raw = mem_read(fd, ZMAP_HDR_ADDR, 64)
    zh_sn = zh_raw[40:64].rstrip(b"\x00")
    if zh_sn and zh_sn != sn:
        raise RuntimeError(f"FAIL CLOSED: ZMAP serial {zh_sn!r} != live controller serial {sn!r}!")
    dt_zmap = time.monotonic() - t0
    print(
        f"[ZMAP LOAD] Copy {copy_idx} gen={zgen} bmap_crc=0x{bmap_crc:08x} "
        f"min_spare={cur_spare}/die loaded from CE1 SLC in {dt_zmap*1000:.0f} ms!"
    )

    t1 = time.monotonic()
    st_w, err_w, wb, non_empty, rec_pages, unclean, wseq, dirty_z = run_aux_cmd(fd, elf_path, AUX_OP_RECOVER_WAL)
    if st_w == AUX_ST_ERR and err_w == 0xFF03:
        print("[WAL] Both WAL banks cleanly blank; committing initial clean checkpoint (seq=1)...")
        st_c, err_c, *_ = run_aux_cmd(fd, elf_path, AUX_OP_COMMIT_CKPT)
        assert st_c == AUX_ST_DONE and err_c == 0, f"Initial AUX_OP_COMMIT_CKPT failed: err=0x{err_c:x}"
        mem_write(fd, MAILBOX_ADDR + 48 * 4, struct.pack("<I", 1))
        flush_dcache(fd)
        return False
    if st_w != AUX_ST_DONE or err_w != 0:
        raise RuntimeError(
            f"FAIL CLOSED: SLC WAL recovery failed (state={st_w}, err=0x{err_w:04x}). "
            f"Controller I/O remains gated; pass --fresh-wal ONLY to wipe."
        )
    dt_wal = time.monotonic() - t1
    print(
        f"[WAL RECOVER] Bank {wb}, seq={wseq}, unclean={unclean}: restored {non_empty} non-empty zones "
        f"({rec_pages * 16 / 1024:.2f} MiB un-Fined FOGGY_BUF, {len(dirty_z)} open) in {dt_wal*1000:.0f} ms!"
    )

    # Unclean power-cut protection: relocate every dirty open zone onto fresh clean spare blocks!
    if unclean and dirty_z:
        t2 = time.monotonic()
        print(f"[CRASH RECOVERY] Unclean shutdown detected (OPEN_INTENT active)! Relocating {len(dirty_z)} open zone(s) {dirty_z}...")
        for z in dirty_z:
            tz = time.monotonic()
            st_r, err_r, new_crc, r_fine, r_foggy, _, _, _ = run_aux_cmd(fd, elf_path, AUX_OP_RELOC_ZONE, arg0=z, timeout_s=300.0)
            if st_r != AUX_ST_DONE or err_r != 0:
                raise RuntimeError(f"FAIL CLOSED: Unclean-crash relocation of zone {z} failed: state={st_r} err=0x{err_r:04x}")
            print(
                f"    Relocated zone {z} onto fresh spare blocks (fine={r_fine}, foggy={r_foggy}, "
                f"new bmap_crc=0x{new_crc:08x}) in {time.monotonic() - tz:.2f}s!"
            )
        # Atomically persist updated mirrored ZMAP (gen+1, standby mirror first, then primary) + clean WAL CKPT!
        new_gen = zgen + 1
        mem_write(fd, ZMAP_HDR_ADDR + 8, struct.pack("<Q", new_gen))
        for ci in (1 - copy_idx, copy_idx):
            st_s, err_s, *_ = run_aux_cmd(fd, elf_path, AUX_OP_SAVE_ZMAP, arg0=ci)
            if st_s != AUX_ST_DONE or err_s != 0:
                raise RuntimeError(f"FAIL CLOSED: Post-relocation ZMAP save copy={ci} failed: err=0x{err_s:04x}")
        st_c, err_c, *_ = run_aux_cmd(fd, elf_path, AUX_OP_COMMIT_CKPT)
        if st_c != AUX_ST_DONE or err_c != 0:
            raise RuntimeError(f"FAIL CLOSED: Post-relocation clean WAL checkpoint failed: err=0x{err_c:04x}")
        print(f"[CRASH RECOVERY] Relocated {len(dirty_z)} zone(s) + persisted ZMAP gen={new_gen} + clean CKPT in {time.monotonic() - t2:.2f}s!")

    # Open host NVMe I/O gate!
    mem_write(fd, MAILBOX_ADDR + 48 * 4, struct.pack("<I", 1))
    flush_dcache(fd)
    return True

def dump_mailbox(fd):
    mb = read_mailbox(fd)
    print(f"Mailbox magic=0x{mb[0]:08x} init_done={mb[1]} nand_mode={mb[25]} recovery_ready={mb[48]} dry_run={mb[33]}")
    print(f"  HIF 0xa13205b4..c4 = {[hex(x) for x in mb[6:11]]}")
    print(f"  HW NS1 before      = {[hex(x) for x in mb[11:15]]}")
    print(f"  HW NS1 after       = {[hex(x) for x in mb[15:19]]}")
    print(
        f"  IO counters: total={mb[19]} report_zones={mb[20]} zone_mgmt={mb[21]} "
        f"read={mb[22]} write={mb[23]} other={mb[24]} last_op=0x{mb[26]:02x}"
    )
    print(
        f"  NAND IPC   : rd={mb[27]} wr={mb[28]} er={mb[29]} last_st=0x{mb[30]:04x} "
        f"err_cnt={mb[38]} first_err=0x{mb[39]:04x} "
        f"(op={mb[34]} rd_off={mb[35]} wr_off={mb[36]} busy={mb[37]})"
    )
    print(
        f"  Perf/Tune  : dma_win={mb[41]*4}KiB ({mb[41]}pg) copy_mode={mb[42]} fast_pipe={mb[47]} "
        f"prof_ops={mb[46]} ticks(copy={mb[43]} nand={mb[44]} dma={mb[45]})"
    )
    print(f"  Last SQE   : w9=0x{mb[31]:08x} prp1_lo=0x{mb[32]:08x}")
    cnt = min(mb[19], 16)
    if cnt:
        raw_log = mem_read(fd, IO_LOG_ADDR, cnt * 32)
        print(f"  First {cnt} intercepted NVMe I/O commands:")
        for i in range(cnt):
            seq, slot, dw0, nsid, c10, c11, c12, c13 = struct.unpack_from("<8I", raw_log, i * 32)
            qtag = "Q2" if (slot & 0x8000) else "Q1"
            print(
                f"    [{seq:2d}] {qtag} slot={slot&0x7fff:3d} op=0x{dw0&0xff:02x} nsid={nsid} "
                f"cdw10=0x{c10:08x} cdw11=0x{c11:08x} cdw12=0x{c12:08x} cdw13=0x{c13:08x}"
            )


def detect_patched_hooks(fd):
    checks = [
        ("POST_CQE",   POST_CQE_ADDR,   STOCK_POST_CQE),
        ("CQE_DW0",    CQE_DW0_ADDR,    STOCK_CQE_DW0),
        ("CQE_DW1",    CQE_DW1_ADDR,    STOCK_CQE_DW1),
        ("Q2_LOOKUP",  Q2_LOOKUP_ADDR,  STOCK_Q2_LOOKUP),
        ("IPC294",     IPC294_ADDR,     STOCK_IPC294),
        ("LOG_PREVAL", LOG_PREVAL_ADDR, STOCK_LOG_PREVAL),
        ("IDNS_NOWS",  IDNS_NOWS_ADDR,  STOCK_IDNS_NOWS),
        ("GETLOG_JT",  ADMIN_JT_GETLOG, STOCK_GETLOG_JT),
        ("HS3_RD_TBL", HS3_TBL_RD,      STOCK_HS3_RD),
        ("HS2_WR_TBL", HS2_TBL_WR,      STOCK_HS2_WR),
        ("HS1_IDRM",   HS1_TBL_IDRM,    STOCK_HS1_IDRM),
    ]
    patched = []
    for name, addr, stock in checks:
        cur = mem_read(fd, addr, len(stock))
        if cur != stock:
            patched.append(name)
    return patched


def restore_stock_hooks_for_reload(fd):
    """Invoke the currently-loaded firmware's CPU-0 _unhook_entry (stored in mb[40]) so HS0
    restores all 6 stock hooks AND executes DC_FLSH + IC_IVIC before CODE_BASE is overwritten."""
    mb = read_mailbox(fd)
    if mb[0] == 0x5A4E5333 and (mb[34] != 0 or mb[37] != 0):
        raise RuntimeError(
            f"Refusing --force-reload while I/O or NAND IPC is active (op={mb[34]}, busy={mb[37]})."
        )
    # Disable EM1 early Pool-1 release first so 0x2110DD00 is a 100% passthrough during reload
    mem_write(fd, 0x4221AFE0, struct.pack("<I", 0))
    unhook_addr = mb[40] if mb[0] == 0x5A4E5333 else 0
    if not (CODE_BASE <= unhook_addr < CODE_BASE + CODE_ARENA_SIZE):
        raise RuntimeError(
            "Loaded firmware lacks CPU-0 _unhook_entry (cannot invalidate HS0 L1 I-cache from host). "
            "Perform a cold power cycle before loading."
        )
    print(f"    Invoking CPU-0 _unhook_entry (0x{unhook_addr:08x}) to restore hooks + invalidate HS0 I-cache...")
    orig_jt = struct.unpack("<I", mem_read(fd, JT_8007_0050, 4))[0]
    try:
        mem_write(fd, JT_8007_0050, struct.pack("<I", unhook_addr))
        rc, st, _ = vs_xfer(fd, 0x8007, 0x0050, b"", 4096)
        assert rc == 0 and st == 0, f"_unhook_entry failed: rc={rc} st={st!r}"
    finally:
        mem_write(fd, JT_8007_0050, struct.pack("<I", orig_jt))
    time.sleep(0.05)  # Allow async HS3/HS2 0xFE self-unhook + cache invalidation IPCs to complete
    still_patched = detect_patched_hooks(fd)
    assert not still_patched, f"Hooks still patched after _unhook_entry: {still_patched}"
def pack_arc_jump(target_addr):
    return struct.pack("<HHHH", 0x2020, 0x0f80, (target_addr >> 16) & 0xFFFF, target_addr & 0xFFFF)

def verify_all_hooks(fd, syms, sn):
    expected_bytes = [
        ("POST_CQE",   POST_CQE_ADDR,   pack_arc_jump(CODE_BASE)),
        ("CQE_DW0",    CQE_DW0_ADDR,    struct.pack("<HHH", 0x78e0, 0x78e0, 0x78e0)),
        ("CQE_DW1",    CQE_DW1_ADDR,    pack_arc_jump(syms["_post_cqe_dw1_hook"])),
        ("Q2_LOOKUP",  Q2_LOOKUP_ADDR,  struct.pack("<HHH", 0x40c3, (syms["zns_q2_io_handler"] >> 16) & 0xFFFF,
                                                    syms["zns_q2_io_handler"] & 0xFFFF)),
        ("IPC294_SET", IPC294_ADDR,     pack_arc_jump(syms.get("_ipc294_set_msg_tramp", syms["zns_ipc294_set_msg"]))),
        ("IPC294_SIG", IPC294_ADDR + 16, pack_arc_jump(syms["zns_ipc294_signal"])),
        ("LOG_PREVAL", LOG_PREVAL_ADDR, struct.pack("<HH", 0x710c, 0x7ee0)),
        ("IDNS_NOWS",  IDNS_NOWS_ADDR,  bytes.fromhex("481fc517")),
        ("GETLOG_JT",  ADMIN_JT_GETLOG, struct.pack("<I", syms["_get_log_page_lookup"])),
        ("FW_CMT_JT",  ADMIN_JT_FW_CMT, struct.pack("<I", ADMIN_DEF_HNDL)),
        ("FW_DL_JT",   ADMIN_JT_FW_DL,  struct.pack("<I", ADMIN_DEF_HNDL)),
        ("DCCM_ZSZE",  DCCM_ZSZE_ADDR,  struct.pack("<I", ZNS_ZONE_LBAS)),
        ("FE_HIF_13",  FE_HIF_13_ADDR,  struct.pack("<I", 0x80056079)),
        ("FE_HIF_15",  FE_HIF_15_ADDR,  struct.pack("<III", 0x80151e7d, 0, 0x60ff)),
        ("HS3_RD_TBL", HS3_TBL_RD,      struct.pack("<I", HS3_CODE_BASE)),
        ("HS2_WR_TBL", HS2_TBL_WR,      struct.pack("<I", HS2_CODE_BASE)),
    ]
    for name, addr, exp in expected_bytes:
        got = mem_read(fd, addr, len(exp))
        assert got == exp, f"Hook verification failed for {name} @ 0x{addr:08x}: {got.hex()} != {exp.hex()}"

    d10 = struct.unpack("<H", mem_read(fd, ADMIN_DESC_0x10, 2))[0]
    d11 = struct.unpack("<H", mem_read(fd, ADMIN_DESC_0x11, 2))[0]
    assert (d10 & 0x8000) == 0 and (d11 & 0x8000) == 0, (
        f"Admin FW Commit/Download still enabled: desc10=0x{d10:04x} desc11=0x{d11:04x}"
    )

    mb = read_mailbox(fd)
    assert mb[0] == 0x5A4E5333 and mb[1] == 1, f"Mailbox init failed: magic=0x{mb[0]:08x} init_done={mb[1]}"
    assert mb[40] == syms["_unhook_entry"], f"unhook_entry mismatch: 0x{mb[40]:08x} != 0x{syms['_unhook_entry']:08x}"

    idbuf = (ctypes.c_ubyte * 4096)()
    rc, _ = admin(fd, 6, 0, idbuf, 1)
    assert rc == 0 and bytes(idbuf)[4:24].strip() == sn, f"Post-load Identify failed: rc=0x{rc:x}"


def run_test_admin(fd):
    id_cases = [
        ("CNS=0x06 CSI=0 NSID=0 (non_mdts_limits)", 0, 0x06, 0x00000000),
        ("CNS=0x02 NSID=0 (active ns list)",        0, 0x02, 0x00000000),
        ("CNS=0x03 NSID=1 (ns descriptors)",        1, 0x03, 0x00000000),
        ("CNS=0x08 NSID=1 (cs-indep id-ns)",        1, 0x08, 0x00000000),
        ("CNS=0x00 NSID=1 (id-ns)",                 1, 0x00, 0x00000000),
        ("CNS=0x05 CSI=0 NSID=1 (id-ns-nvm)",       1, 0x05, 0x00000000),
        ("CNS=0x06 CSI=2 NSID=0 (zns id-ctrl)",     0, 0x06, 0x02000000),
        ("CNS=0x05 CSI=2 NSID=1 (zns id-ns)",       1, 0x05, 0x02000000),
    ]
    buf = (ctypes.c_ubyte * 4096)()
    for label, nsid, c10, c11 in id_cases:
        ctypes.memset(buf, 0, 4096)
        rc, res = admin(fd, 0x06, nsid, buf, c10, c11, timeout_ms=3000)
        head16 = bytes(buf)[:16]
        print(f"  [PASS] {label}: rc=0x{rc:x} res=0x{res:x} head16={head16.hex()}")
        assert rc == 0, f"Identify failed for {label}: rc=0x{rc:x}"
        if c10 == 0x02:
            assert struct.unpack_from("<I", head16, 0)[0] == 1, "Active NS list missing NSID 1"
        if c10 == 0x00:
            assert struct.unpack_from("<Q", head16, 0)[0] == ZNS_TOTAL_LBAS, "Identify NSZE mismatch"

    # Log pages 0x01..0x06 succeed; unknown/deferred LIDs 0x07/0x0D/0xC0 cleanly return 0x4109
    for lid, dwords in ((0x01, 128), (0x02, 128), (0x03, 128), (0x04, 1024), (0x05, 1024), (0x06, 141)):
        ctypes.memset(buf, 0, 4096)
        rc, _ = admin(fd, 0x02, 0xFFFFFFFF, buf, lid | ((dwords - 1) << 16), 0, timeout_ms=3000)
        assert rc == 0, f"Get Log Page LID 0x{lid:02x} failed: rc=0x{rc:x}"
        print(f"  [PASS] Get Log Page LID=0x{lid:02x} ({dwords*4} B): rc=0x0")
    for lid in (0x07, 0x0D, 0xC0):
        ctypes.memset(buf, 0, 4096)
        rc, _ = admin(fd, 0x02, 0xFFFFFFFF, buf, lid | (127 << 16), 0, timeout_ms=3000)
        assert (rc & 0x7FF) == 0x109, f"Expected Invalid Log Page (0x109) for LID 0x{lid:02x}, got 0x{rc:x}"
        print(f"  [PASS] Get Log Page LID=0x{lid:02x} rejected cleanly: rc=0x{rc:x}")

    # Disabled Admin 0x10 (FW Commit) & 0x11 (FW Download) must reject with Invalid Opcode (0x4001)
    for op, name in ((0x10, "FW Commit"), (0x11, "FW Download")):
        rc, _ = admin(fd, op, 0, buf if op == 0x11 else None, 0, 0, timeout_ms=3000)
        assert (rc & 0x7FF) == 0x001, f"Admin 0x{op:02x} ({name}) not disabled: rc=0x{rc:x}"
        print(f"  [PASS] Admin 0x{op:02x} ({name}) disabled: rc=0x{rc:x}")


def print_smart_status(fd):
    buf = (ctypes.c_ubyte * 512)()
    rc, _ = admin(fd, 0x02, 0xFFFFFFFF, buf, 0x02 | (127 << 16), 0, timeout_ms=3000)
    assert rc == 0, f"Get Log Page LID 0x02 (SMART) failed: rc=0x{rc:x}"
    b = bytes(buf)
    crit = b[0]
    comp_k = struct.unpack_from("<H", b, 1)[0]
    avail_sp = b[3]
    sp_thresh = b[4]
    pct_used = b[5]
    du_rd = int.from_bytes(b[32:48], "little")
    du_wr = int.from_bytes(b[48:64], "little")
    h_rd = int.from_bytes(b[64:80], "little")
    h_wr = int.from_bytes(b[80:96], "little")
    busy_m = int.from_bytes(b[96:112], "little")
    pcyc = int.from_bytes(b[112:128], "little")
    poh = int.from_bytes(b[128:144], "little")
    unsafe = int.from_bytes(b[144:160], "little")
    merr = int.from_bytes(b[160:176], "little")
    warn_m, crit_m, t1_k, t2_k = struct.unpack_from("<IIHH", b, 192)
    tmt1_c, tmt2_c, tmt1_s, tmt2_s = struct.unpack_from("<IIII", b, 216)
    th_extra = ""
    try:
        th = struct.unpack("<IiiiiiiIIIIIIIIIIiIII", mem_read(fd, 0x4220C100, 84))
        if th[0] == 0x5448524D:
            lvl_s = ("OK", "TMT1", "TMT2", "CRIT")[min(th[7], 3)]
            th_extra = (
                f" | peak(ASIC={th[5]}C PCB={th[6]}C) thr={lvl_s} up={th[16]}s busy={th[19]}s "
                f"adc_ok={th[8]} to={th[9]} hctm=({tmt1_c}/{tmt1_s}s,{tmt2_c}/{tmt2_s}s) w/c={warn_m}m/{crit_m}m"
            )
    except Exception:
        pass
    print(
        f"  NVMe SMART : crit=0x{crit:02x} temp={comp_k-273}C (ASIC={t1_k-273}C PCB={t2_k-273}C) "
        f"spare={avail_sp}% (thresh={sp_thresh}%) used={pct_used}% "
        f"rd={du_rd*512000/1e9:.3f}GB ({h_rd} cmds) wr={du_wr*512000/1e9:.3f}GB ({h_wr} cmds) "
        f"pcyc={pcyc} poh={poh}h busy={busy_m}m unsafe={unsafe} media_err={merr}{th_extra}"
    )

EM1_P5_RECLAIM_ADDR = 0x20faa914
# Combined 1-shot EM1 bootstrap stub (reclaims 1,088 dormant Pool-5 SRAM buffers once on cold boot
# AND installs/updates EM1 DCCM entry 6 [0x80002bdc] -> [0x4221AFE4] across all 8 channels).
EM1_P5_RECLAIM_STUB = bytes.fromhex(
    "0a21800f00801a2600118000422040014c200082240106000a21800f2142e4af"
    "001102084c220080240001000a23800f0080dc2b00130400001b800040288500"
    "0025850f2142c0af001d20010a21800f00802442001102008c22c38fbc000200"
    "0a23800f00800040001302008c22c38fa80002004a224000001980004a22c000"
    "001b80004a2400000a25800f04a300000a21800f008044400a23800f00800442"
    "0a26800f0000ffff001102000c22808f000000101000060000198001001da000"
    "40244400402101010c21c080dc07c5ff0a21800f0080803f0a23800f0080e03f"
    "001102000c22808f000000101000060000198001001da0004024440040210101"
    "0c21c080dc07c5ff0a22800f35500000052484000d0000000a24800f3550eeee"
    "0a21800f2142400b4028820000218100001920016f223f102020800f0000b86a"
)

def reclaim_em1_pool5_and_expand_pool1(fd, elf_path):
    """Volatile 1-shot EM1 Pool-5 SRAM reclaim (+1,088 HW buffers) + all-8-channel early Pool-1
    release hook installation (0x80002bdc -> 0x2110DD00), then expands Pool-1 from 1,376 to 2,560."""
    u45 = struct.unpack("<I", mem_read(fd, 0xa3040044, 4))[0]
    p5_before = (u45 >> 16) & 0x1FFF
    orig = mem_read(fd, EM1_P5_RECLAIM_ADDR, len(EM1_P5_RECLAIM_STUB))
    if orig[:4] == b"\xec\x1c\x48\xb3" and p5_before > 256:
        try:
            mem_write(fd, 0x42210b40, b"\x00" * 32)
            mem_write(fd, 0x4221afc0, b"\x00" * 32)
            mem_write(fd, 0x4221afe0, struct.pack("<IIII", 0, EM1_CODE_BASE, 0, 0))
            mem_write(fd, EM1_P5_RECLAIM_ADDR, EM1_P5_RECLAIM_STUB)
            flush_dcache(fd)
            run_aux_cmd(fd, elf_path, 8, 0, 0, timeout_s=5.0)
            time.sleep(0.05)
            ch_res = struct.unpack("<8I", mem_read(fd, 0x42210b40, 32))
            em1_acks = struct.unpack("<8I", mem_read(fd, 0x4221afc0, 32))
        finally:
            mem_write(fd, EM1_P5_RECLAIM_ADDR, orig)
            flush_dcache(fd)
        u45_after = struct.unpack("<I", mem_read(fd, 0xa3040044, 4))[0]
        p5_after = (u45_after >> 16) & 0x1FFF
        reclaimed = max(0, p5_before - p5_after)
        if all((a == 0x5708 or (CODE_BASE <= a < CODE_BASE + CODE_ARENA_SIZE)) for a in em1_acks) or (p5_after <= 256 and all(a == 0 for a in em1_acks)):
            mem_write(fd, 0x4221afe0, struct.pack("<I", 3))
            em1_str = f"reclaimed={reclaimed} P5 bufs, early_p1+req02=ON (8ch -> 0x{EM1_CODE_BASE:08x})"
        else:
            mem_write(fd, 0x4221afe0, struct.pack("<I", 0))
            em1_str = f"reclaimed={reclaimed} P5 bufs, early_p1=OFF (acks={[hex(a) for a in em1_acks]})"
        print(f"     EM1 bootstrap: {em1_str}")
    elif p5_before <= 256:
        p5_after = p5_before
        mem_write(fd, 0x4221afe0, struct.pack("<II", 3, EM1_CODE_BASE))
        print(f"     EM1 bootstrap: already reclaimed (P5={p5_before}), early_p1+req02=ON (8ch -> 0x{EM1_CODE_BASE:08x})")
    else:
        p5_after = p5_before
        print(f"[4c] Skipping EM1 bootstrap (unexpected prologue @ 0x{EM1_P5_RECLAIM_ADDR:08x}: {orig[:4].hex()})")
    if p5_after <= 256:
        cur = struct.unpack("<I", mem_read(fd, 0xa304000c, 4))[0]
        mem_write(fd, 0xa304000c, struct.pack("<I", (cur & ~0x3FFFFFFF) | (2688 << 15) | 2304))
        print("     Expanded HW buffer pool limits -> Pool-0=2304 (read, 6.0+ GB/s), Pool-1=2688 (write, 256-die QLC)!")

def enable_fast_nfc_no07e0(fd):
    """Optional volatile Table-A NFC patch removing redundant 07/E0 status poll before 06/E0 data-out (4x QLC read speedup)."""
    idx_addr, pair_addr = 0xa20830ac, 0xa2084a00
    stock_idx = struct.pack("<2I", 0x093e053c, 0x07450742)
    patch_idx = struct.pack("<2I", 0x073e053c, 0x07450542)
    stock_p40 = struct.pack("<10I", 0xc078ae41, 0x0c00e007, 0x50b8ae01, 0x0400e006, 0x00002000, 0x0c400000, 0xc078ae41, 0x0c00e007, 0x50b8ae01, 0x0400e006)
    patch_p40 = struct.pack("<10I", 0x50b8ae01, 0x0400e006, 0x50b8ae01, 0x0400e006, 0x00002000, 0x0c400000, 0x50b8ae01, 0x0400e006, 0x50b8ae01, 0x0400e006)
    cur_idx = mem_read(fd, idx_addr, 8)
    cur_p40 = mem_read(fd, pair_addr, 40)
    assert cur_idx in (stock_idx, patch_idx) and cur_p40 in (stock_p40, patch_p40), f"Unexpected NFC Table A: {cur_idx.hex()}"
    if cur_p40 != patch_p40:
        mem_write(fd, pair_addr, patch_p40)
    if cur_idx != patch_idx:
        mem_write(fd, idx_addr, patch_idx)
    print("     Enabled volatile NO-07E0 Table-A NFC optimization (6.0+ GB/s 8-ch QLC reads)!")
def main():
    ap = argparse.ArgumentParser(description="Load and control volatile ZNS firmware on Micron G0ZZ0008 SSDs.")
    ap.add_argument(
        "mode",
        nargs="?",
        default="load",
        choices=["load", "load-rescan", "ensure", "nand-on", "status", "smart", "dry-on", "dry-off", "poll-rings", "test-admin"],
        help="Operation mode (default: load)",
    )
    ap.add_argument("--serial", help="Target NVMe controller serial (or set MICRON_SERIAL)")
    ap.add_argument("--device", help="Target NVMe controller char device (e.g. /dev/nvmeX)")
    ap.add_argument("--bin", dest="bin_path", default=default_artifact("bin"), help="Path to zns_stage1.bin")
    ap.add_argument("--elf", dest="elf_path", default=default_artifact("elf"), help="Path to zns_stage1.elf")
    ap.add_argument(
        "--force-reload",
        action="store_true",
        help="Allow overwriting an already-patched controller after restoring stock hooks (unmounted & idle ONLY)",
    )
    ap.add_argument(
        "--force",
        action="store_true",
        help="Allow nand-on / defect-map rebuild even if zone write pointers are non-empty",
    )
    ap.add_argument(
        "--nand",
        action="store_true",
        help="With load/load-rescan: load persisted ZMAP + recover SLC WAL + enable nand_mode=1 BEFORE ns-rescan",
    )
    ap.add_argument(
        "--fresh-wal",
        action="store_true",
        help="Wipe and re-provision ZMAP + SLC WAL (DESTRUCTIVE: erases persisted zone mapping & WAL)",
    )
    ap.add_argument(
        "--fast-nfc",
        action="store_true",
        default=True,
        help="Apply volatile Table-A NO-07E0 NFC read optimization (default ON; ~5.4-6.4 GB/s reads)",
    )
    ap.add_argument(
        "--no-fast-nfc",
        dest="fast_nfc",
        action="store_false",
        help="Disable volatile Table-A NO-07E0 NFC read optimization",
    )
    args = ap.parse_args()

    if args.mode == "ensure":
        args.nand = True

    fd, dev, sn = open_micron(serial=args.serial, device=args.device)
    ctrl = os.path.basename(dev)
    need_rescan = False
    try:
        if args.mode == "status":
            dump_mailbox(fd)
            wm, wcrc, wb, wslot, wseq, wmf, wia, wbe0, wbe1, wcok, wrok, werr, _ = read_wal_cfg_summary(fd)
            if wm == WAL_CFG_MAGIC:
                print(
                    f"  SLC WAL    : bank={wb} next_slot={wslot}/{WAL_BANK_SLOTS} next_seq={wseq} "
                    f"intent={wia} commits={wcok} rollovers={wrok} bmap_crc=0x{wcrc:08x} "
                    f"erased=(0x{wbe0:012x},0x{wbe1:012x}) last_err=0x{werr:04x}"
                )
            print_smart_status(fd)
            return
        if args.mode == "smart":
            print_smart_status(fd)
            return
        if args.mode == "nand-on":
            fast_recover_zmap_and_wal(fd, args.elf_path, sn, fresh_wal=args.fresh_wal)
            print("Enabled nand_mode=1 + recovery_ready=1 (live N48R QLC NAND + mirrored ZMAP + 2x528 MiB SLC WAL)!")
            dump_mailbox(fd)
            return
        if args.mode == "ensure":
            patched = detect_patched_hooks(fd)
            mb = read_mailbox(fd)
            if patched and mb[0] == 0x5A4E5333 and mb[1] == 1 and mb[25] == 1 and mb[48] == 1:
                ns_cands = sorted(glob.glob(f"/sys/class/nvme/{ctrl}/nvme*n*"))
                if ns_cands:
                    print(f"[ENSURE] {dev} ({sn.decode()}) already live & recovered ({ns_cands[0]}); skipping reload.")
                    return
                print(f"[ENSURE] {dev} ({sn.decode()}) live & recovered; attaching namespace via ns-rescan only...")
                subprocess.run(["nvme", "ns-rescan", dev], check=True)
                return
            if patched and not args.force_reload:
                raise RuntimeError(
                    f"[ENSURE] {dev} ({sn.decode()}) has partial hooks ({patched}) with recovery_ready={mb[48]}; "
                    f"cold power cycle or manual --force-reload required."
                )
            need_rescan = True
        if args.mode == "dry-on":
            mem_write(fd, MAILBOX_ADDR + 33 * 4, struct.pack("<I", 1))
            flush_dcache(fd)
            print("Enabled dry_run=1 (intercepted I/O logs SQE & returns 0x4001/0x4006 without DMA)!")
            return
        if args.mode == "dry-off":
            mem_write(fd, MAILBOX_ADDR + 33 * 4, struct.pack("<I", 0))
            flush_dcache(fd)
            print("Disabled dry_run=0 (live DMA enabled)!")
            return
        if args.mode == "test-admin":
            run_test_admin(fd)
            return
        if args.mode == "poll-rings":
            poll_entry = resolve_elf_symbol(args.elf_path, "_poll_rings_entry")
            orig_jt = struct.unpack("<I", mem_read(fd, JT_8007_0050, 4))[0]
            try:
                mem_write(fd, JT_8007_0050, struct.pack("<I", poll_entry))
                rc, st, _ = vs_xfer(fd, 0x8007, 0x0050, b"", 4096)
                assert rc == 0 and st == 0, (rc, hex(st) if st is not None else None)
            finally:
                mem_write(fd, JT_8007_0050, struct.pack("<I", orig_jt))
            dump_mailbox(fd)
            return

        # Verify binary <-> ELF layout & arena bounds before touching controller memory
        syms = load_elf_symbols(args.elf_path)
        for req in (
            "_post_cqe_hook", "_post_cqe_dw1_hook", "_init_hw_ns1_entry", "_get_log_page_lookup",
            "_unhook_entry", "_aux_kick_entry", "zns_q2_io_handler", "zns_ipc294_set_msg",
            "zns_ipc294_signal", "_text_end", "__bss_start", "__bss_end",
        ):
            assert req in syms, f"Missing required ELF symbol {req} in {args.elf_path}"
        code = open(args.bin_path, "rb").read()
        code_pad = code + b"\x00" * ((4 - len(code) % 4) % 4)
        exp_text_len = syms["_text_end"] - CODE_BASE
        bss_start = syms["__bss_start"]
        bss_end = syms["__bss_end"]
        bss_size = bss_end - bss_start
        assert len(code_pad) == exp_text_len, (
            f"Binary/ELF mismatch: {args.bin_path} padded={len(code_pad)} B != "
            f"_text_end-CODE_BASE={exp_text_len} B. Rebuild with `make`."
        )
        assert len(code_pad) <= HS0_ARENA_SIZE, f"HS0 code exceeds {HS0_ARENA_SIZE // 1024} KiB arena: {len(code_pad)} B"
        assert (bss_start >= 0x1006A000 and bss_end <= 0x10070000) or (bss_start >= CODE_BASE + len(code_pad) and (bss_end - CODE_BASE) <= HS0_ARENA_SIZE), (
            f"HS0 bss out of verified bounds: bss=[0x{bss_start:08x}..0x{bss_end:08x})"
        )
        hs3_path = os.path.join(os.path.dirname(args.bin_path), "zns_hs3.bin")
        hs2_path = os.path.join(os.path.dirname(args.bin_path), "zns_hs2.bin")
        em1_path = os.path.join(os.path.dirname(args.bin_path), "zns_em1.bin")
        hs1_path = os.path.join(os.path.dirname(args.bin_path), "zns_hs1.bin")
        hs3_code = open(hs3_path, "rb").read()
        hs2_code = open(hs2_path, "rb").read()
        em1_code = open(em1_path, "rb").read()
        hs1_code = open(hs1_path, "rb").read()
        hs3_pad  = hs3_code + b"\x00" * ((4 - len(hs3_code) % 4) % 4)
        hs2_pad  = hs2_code + b"\x00" * ((4 - len(hs2_code) % 4) % 4)
        em1_pad  = em1_code + b"\x00" * ((4 - len(em1_code) % 4) % 4)
        hs1_pad  = hs1_code + b"\x00" * ((4 - len(hs1_code) % 4) % 4)
        assert 0 < len(hs3_pad) <= HS3_ARENA_SIZE and 0 < len(hs2_pad) <= HS2_ARENA_SIZE and 0 < len(em1_pad) <= EM1_ARENA_SIZE and 0 < len(hs1_pad) <= HS1_ARENA_SIZE
        patched = detect_patched_hooks(fd)
        if patched:
            if not args.force_reload:
                raise RuntimeError(
                    f"Controller {dev} already has live hooks installed ({', '.join(patched)}). "
                    f"Overwriting CODE_BASE live is unsafe while hooks/I-cache point into 0x{CODE_BASE:08x}. "
                    f"Cold power-cycle the machine for a clean install, or unmount & ensure zero I/O and pass --force-reload."
                )
            restore_stock_hooks_for_reload(fd)

        print(
            f"[1] Staging HS0 ({len(code)} B, {bss_size} B bss @ 0x{CODE_BASE:08x}), "
            f"EM1 ({len(em1_code)} B @ 0x{EM1_CODE_BASE:08x}), "
            f"HS3 ({len(hs3_code)} B @ 0x{HS3_CODE_BASE:08x}), "
            f"HS2 ({len(hs2_code)} B @ 0x{HS2_CODE_BASE:08x}), "
            f"HS1 ({len(hs1_code)} B @ 0x{HS1_CODE_BASE:08x}) on {dev} ({sn.decode()})..."
        )
        mem_write(fd, CODE_BASE, code_pad)
        if bss_size > 0:
            mem_write(fd, bss_start, b"\x00" * bss_size)
        mem_write(fd, EM1_CODE_BASE, em1_pad)
        mem_write(fd, HS3_CODE_BASE, hs3_pad)
        mem_write(fd, HS2_CODE_BASE, hs2_pad)
        mem_write(fd, HS1_CODE_BASE, hs1_pad)
        mem_write(fd, MAILBOX_ADDR, b"\x00" * 256)
        # after Table 8 instead of entering broken Table 9 (opcode 0x29 NULL state-5 jump).
        t4_step6 = mem_read(fd, 0x20fb6df4, 1)[0]
        assert t4_step6 in (0x22, 0xFF), f"Unexpected EM1 Table 4 step 6 byte @ 0x20fb6df4: 0x{t4_step6:02x}"
        if t4_step6 != 0xFF:
            mem_write(fd, 0x20fb6df4, b"\xff")
        flush_dcache(fd)
        print("[2] Enabling ZNS NS1 in SRAM + fixing DCCM CNS=0x06 PreVal...")
        mask_addr = struct.unpack("<I", mem_read(fd, 0x10029598, 4))[0] + 0xa30
        orig_csi = mem_read(fd, 0x10029c54, 16)
        new_csi = bytearray(orig_csi)
        new_csi[0] = 0x11
        struct.pack_into("<H", new_csi, 2, 0)
        struct.pack_into("<Q", new_csi, 8, 0x5)  # NVM + ZNS

        new_ns1 = bytearray(0x3c)
        struct.pack_into("<Q", new_ns1, 0x10, ZNS_TOTAL_LBAS)
        struct.pack_into("<I", new_ns1, 0x1c, 0x000c0000)  # LBAF 1: 4096 B LBA
        struct.pack_into("<I", new_ns1, 0x20, 1)           # FLBAS = 1 (4 KiB sectors)
        new_ns1[0x36] = 1                                  # allocated/active
        new_ns1[0x37] = 2                                  # CSI = 2 (ZNS)

        getlog_entry = syms["_get_log_page_lookup"]
        mem_write(fd, ADMIN_JT_GETLOG, struct.pack("<I", getlog_entry))
        print(f"    Patched Admin JT[0x02 GetLogPage] @ 0x{ADMIN_JT_GETLOG:08x} -> 0x{getlog_entry:08x}")

        mem_write(fd, 0x10029c54, bytes(new_csi))
        mem_write(fd, mask_addr, struct.pack("<I", 0x00000002))
        mem_write(fd, 0x1000803c, bytes(new_ns1))
        mem_write(fd, CNS6_PREVAL, struct.pack("<I", 0x20df605e))

        init_entry = syms["_init_hw_ns1_entry"]
        print(f"[3] Invoking _init_hw_ns1_entry (0x{init_entry:08x}) via VS 0x8007/0x0050...")
        orig_jt = struct.unpack("<I", mem_read(fd, JT_8007_0050, 4))[0]
        try:
            mem_write(fd, JT_8007_0050, struct.pack("<I", init_entry))
            rc, st, _ = vs_xfer(fd, 0x8007, 0x0050, b"", 4096)
            print(f"    init call: rc={rc} st=0x{st:04x}")
            assert rc == 0 and st == 0, f"_init_hw_ns1_entry failed: rc={rc} st={st!r}"
        finally:
            mem_write(fd, JT_8007_0050, struct.pack("<I", orig_jt))

        dump_mailbox(fd)

        print("[4] Verifying ALL HS0 hooks, Admin 0x10/0x11 disablement, FEConfig HIF & Identify...")
        verify_all_hooks(fd, syms, sn)
        print("    All 16 HS0/HS2/HS3/64-bit CQE_DW1/ZSZE hooks & Admin Identify verified!")

        if args.nand:
            print("[4b] Running fast in-firmware ZMAP + 2x528 MiB SLC WAL recovery BEFORE ns-rescan...")
            fast_recover_zmap_and_wal(fd, args.elf_path, sn, fresh_wal=args.fresh_wal)
            print("    Enabled nand_mode=1 + recovery_ready=1 before namespace attachment!")
            reclaim_em1_pool5_and_expand_pool1(fd, args.elf_path)
            if args.fast_nfc:
                enable_fast_nfc_no07e0(fd)
    finally:
        os.close(fd)

    if args.mode == "load-rescan" or need_rescan:
        print(f"\n[5] Refreshing Linux controller capabilities (`nvme reset {dev}`) for VWC=7 (FLUSH/FUA) + `nvme ns-rescan`...")
        subprocess.run(["nvme", "reset", dev], check=True)
        time.sleep(1.5)
        subprocess.run(["nvme", "ns-rescan", dev], check=True)
        time.sleep(1.0)
        ns_dev = f"/dev/{ctrl}n1"
        if not os.path.exists(ns_dev):
            cands = sorted(glob.glob(f"/sys/class/nvme/{ctrl}/nvme*n*"))
            if cands:
                ns_dev = f"/dev/{os.path.basename(cands[0])}"
        blk_name = os.path.basename(ns_dev)
        wc_path = f"/sys/block/{blk_name}/queue/write_cache"
        if os.path.exists(wc_path):
            print(f"    Linux queue/write_cache = {open(wc_path).read().strip()!r}")
        sched_path = f"/sys/block/{blk_name}/queue/scheduler"
        if os.path.exists(sched_path):
            try:
                open(sched_path, "w").write("mq-deadline\n")
            except OSError:
                pass
            print(f"    Linux queue/scheduler   = {open(sched_path).read().strip()!r}")
        ra_path = f"/sys/block/{blk_name}/queue/read_ahead_kb"
        if os.path.exists(ra_path):
            try:
                open(ra_path, "w").write("4096\n")
            except OSError:
                pass
            print(f"    Linux queue/read_ahead  = {open(ra_path).read().strip()} KiB")
        print("\n$ nvme list")
        subprocess.run(["nvme", "list"], check=True)
        print(f"\n$ ls -la {dev} {ns_dev}")
        subprocess.run(["ls", "-la", dev, ns_dev], check=True)
        print(f"\n$ blkzone report -c 8 {ns_dev}")
        subprocess.run(["blkzone", "report", "-c", "8", ns_dev], check=True)
        fd2, _, _ = open_micron(serial=args.serial, device=dev)
        try:
            # Start permanent HS1 Auto-PRP PCIe Gen4 Read DMA worker AFTER `nvme reset`
            orig_jt2 = struct.unpack("<I", mem_read(fd2, JT_8007_0050, 4))[0]
            try:
                mem_write(fd2, HS1_RING_ADDR + 4, struct.pack("<I", 0x4B49434B))
                mem_write(fd2, JT_8007_0050, struct.pack("<I", syms["_poll_rings_entry"]))
                rc_k, st_k, _ = vs_xfer(fd2, 0x8007, 0x0050, b"", 4096)
                assert rc_k == 0 and st_k == 0, f"HS1 kick failed: rc={rc_k} st={st_k!r}"
            finally:
                mem_write(fd2, JT_8007_0050, struct.pack("<I", orig_jt2))
            time.sleep(0.03)
            m1, _, _, _, _, _, _, _, _, _, _, _, _, _, hb1, _ = struct.unpack("<16I", mem_read(fd2, HS1_RING_ADDR, 64))
            time.sleep(0.02)
            m2, _, _, _, _, _, _, _, _, _, _, _, _, _, hb2, _ = struct.unpack("<16I", mem_read(fd2, HS1_RING_ADDR, 64))
            if m1 == HS1_RING_MAGIC and m2 == HS1_RING_MAGIC and hb2 > hb1:
                mem_write(fd2, HS1_RING_ADDR + 4, struct.pack("<II", 1, 6))
                print(f"  HS1 AutoPRP: ACTIVE (magic=0x{m2:08x} hb={hb1}->{hb2}, max_inflight=6, 6.0+ GB/s SRAM-ring FIFO-2 DMA)")
            else:
                print(f"  HS1 AutoPRP: STANDBY (magic=0x{m2:08x} hb={hb1}->{hb2}; HS0 FIFO-7 active)")
            dump_mailbox(fd2)
            wm, wcrc, wb, wslot, wseq, wmf, wia, wbe0, wbe1, wcok, wrok, werr, _ = read_wal_cfg_summary(fd2)
            if wm == WAL_CFG_MAGIC:
                print(
                    f"  SLC WAL    : bank={wb} next_slot={wslot}/{WAL_BANK_SLOTS} next_seq={wseq} "
                    f"intent={wia} commits={wcok} rollovers={wrok} bmap_crc=0x{wcrc:08x} "
                    f"erased=(0x{wbe0:012x},0x{wbe1:012x}) last_err=0x{werr:04x}"
                )
            print_smart_status(fd2)
        finally:
            os.close(fd2)


if __name__ == "__main__":
    main()
