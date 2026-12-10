             ░▒▓█▄                                            ▄█▓▒░
       ░▒▓███▀▀▀▀╩════════════════════════════════════════════╩▀▀▀▀███▓▒░
  ░▒▓██▀ ░▒▓ T O M C A T 2  //  G 0 Z Z 0 0 0 8  //  A R C  H S 3 8 ▓▒░ ▀██▓▒░
░▒▓╔════════════════════════════════════════════════════════════════════════╗▓▒░
▒▓█║                                                                        ║█▓▒
▓██║ ███╗  ███╗██╗ █████╗█████╗  █████╗ ███╗  ██╗   ██████╗███╗  ██╗██████╗ ║██▓
▓██║ ▓▓▓▓╗▓▓▓▓║▓▓║▓▓╔═══╝▓▓╔═▓▓╗▓▓╔══▓▓╗▓▓▓▓╗ ▓▓║   ╚══▓▓╔╝▓▓▓▓╗ ▓▓║▓▓╔═══╝ ║██▓
▓██║ ▒▒╔▒▒▒╔▒▒║▒▒║▒▒║    ▒▒▒▒▒╔╝▒▒║  ▒▒║▒▒╔▒▒╗▒▒║     ▒▒╔╝ ▒▒╔▒▒╗▒▒║▒▒▒▒▒▒╗ ║██▓
▓██║ ▓▓║╚▓╔╝▓▓║▓▓║▓▓║    ▓▓╔═▓▓╗▓▓║  ▓▓║▓▓║╚▓▓▓▓║    ▓▓╔╝  ▓▓║╚▓▓▓▓║╚═══▓▓║ ║██▓
▓██║ ██║ ╚╝ ██║██║╚█████╗██║ ██║╚█████╔╝██║ ╚███║   ██████╗██║ ╚███║██████║ ║██▓
▓██║ ╚═╝    ╚═╝╚═╝ ╚════╝╚═╝ ╚═╝ ╚════╝ ╚═╝  ╚══╝   ╚═════╝╚═╝  ╚══╝╚═════╝ ║██▓
▒▓█║                                                                        ║█▓▒
░▒▓╠═══════════╦════════════════════════════════════════════════╦═══════════╣▓▒░
 ░▒║ C O R E S ║ 5-CORE ARC HS38 VOLATILE ZNS RUNTIME (~70 KiB) ║  30.72 TB ║▒░
 ░▒║ F L A S H ║ 256 x MICRON N48R 176L QLC/SLC (1,024 PLANES)  ║ 1,788 ZNS ║▒░
 ░▒║ S P E E D ║ 6.02 GB/s AUTO-PRP RD  //  1.45 GB/s QLC WR    ║  1.0s REC ║▒░
  ░╚═══════════╩════════════════════════════════════════════════╩═══════════╝░
       ░▒▓███▄▄▄▄╦════════════════════════════════════════════╦▄▄▄▄███▓▒░
             ░▒▓█▀   :: ZERO NOR WRITES // 100% VOLATILE ::   ▀█▓▒░

micron-zns-fw
=============

Volatile Synopsys ARC HS38 ZNS FTL runtime and host loader for unprovisioned
Micron NVMe SSDs running factory firmware G0ZZ0008 (Tomcat2 12-core ARC
controller: 4 x ARC HS38 + 8 x EM1 channel cores, 2 GiB LPDDR4, hardware
APEX/HostDMA + LDPC, 256 Micron N48R 176-layer QLC/SLC dies / 1,024 planes).

Factory G0ZZ0008 units ship without a customer FTL, boot with zero active or
allocated namespaces, and expose no block device.  This runtime (~70 KiB
total across HS0/HS1/HS3/EM1/HS2) loads into controller RAM via NVMe vendor
Admin 0xC1/0xC2, attaches a 30.72 TB (27.94 TiB) host-managed NVMe ZNS block
device (/dev/nvmeXn1), and exits.  All ZNS mapping, 96-die striping,
Foggy/Fine QLC ordering, SLC write-ahead logging, read retry, and SMART run
autonomously on the drive's own ARC cores with zero host FTL overhead.

Nothing is written to boot NOR or firmware flash slots; a cold power cycle
always returns the controller to stock G0ZZ0008.  User data, ZMAP v2, spare
and defect bitmaps, zone write pointers, and un-Fined open-zone tails persist
on NAND and recover automatically in ~1.0 s on cold boot.

See ARCHITECTURE.txt for the hardware memory map, hooks, DMA, and IPC design.


Notice and Safety Warning
-------------------------

- Independent project: not affiliated with, sponsored by, or endorsed by
  Micron Technology, Inc.  Names such as Micron, Tomcat2, N48R, and G0ZZ0008
  are used solely descriptively to identify compatible hardware.
- Experimental, unsupported firmware: this is a third-party runtime provided
  with no warranty.  Bugs, unexpected power events, or provisioning errors
  can cause data loss or controller hangs requiring a cold power cycle.
  First-time provisioning (--fresh-wal) wipes existing zone metadata.  Test
  on a scratch drive and do not rely on it as the sole copy of irreplaceable
  data.


Capabilities
------------

- Namespace:      4 KiB LBA, 1,788 x 16.00 GiB host-managed zones
                  (30.72 TB / 27.94 TiB), MAR = MOR = 4, NOWS = 128 KiB,
                  MDTS = 512 KiB, VWC = 7 (FLUSH/FUA).
- Commands:       Read (0x02), Write (0x01), Zone Append (0x7D, 64-bit CQE),
                  Flush (0x00), Zone Management Send (0x79) and Receive
                  (0x7A), Identify (CNS 0x00/0x02/0x03/0x05/0x06/0x08),
                  Get Log Page (LID 0x01..0x06, including NVMe SMART).
- Geometry:       96 dies/zone (12 tiers x 8 channels, 4-plane superblocks),
                  lazy 12-tier prefetch erase, factory defect + 472 FW-
                  reserved block exclusion, 2-pass Foggy/Fine QLC ordering.
- Recovery:       Mirrored ZMAP v2 + ping-pong 2 x 528 MiB CE1/LUN0 SLC WAL,
                  open-intent tracking, automatic clean-block relocation on
                  unclean power loss, fail-closed CRC + serial verification.
- Read retry:     12-step bimodal per-WLG read-offset trim ladder (HS2 0xAA)
                  with 4 KiB SRAM sticky per-(die,wlg,sp) cache and bounded
                  stock EM1 r5=1 fallback.
- SMART/Thermal:  LID 0x02 / 0x06 with live non-blocking ASIC PVT ADC +
                  live PCB I2C sensors, Composite=max(ASIC,PCB), 3-level
                  closed-loop HCTM throttling (TMT1 72C / TMT2 77C / CRIT
                  85C, 3C hysteresis), and WAL-persisted lifetime counters
                  (TBW, reads, commands, busy time, power cycles, power-on
                  hours, unsafe shutdowns, wear, spare, thermal timers).
- Measured speed: read: 6.02 GB/s (QD=128 raw QLC), 5.93 GB/s (QD=64 raw
                  QLC), 4.32 GB/s (16-thread cold O_DIRECT multi-file Zoned
                  XFS), 2.67 GB/s (QD=1 verified pread), 1.80 GB/s (single-
                  stream cold buffered Zoned XFS), and 1.14 GB/s (cold 4 GiB
                  SHA-256) via HS1 Auto-PRP + SRAM rings + default NO-07E0
                  fast NFC; write: 2.90 GB/s 256-die 4-plane SLC burst,
                  1,446 MB/s sustained multi-zone unbuffered direct-to-QLC
                  (92% of 128-die Tomcat2 NFC hardware ceiling via EM1 early
                  Pool-1/req_0..2 release + HS2 inline SRAM sdesc JIT + HS1
                  FIFO-3 Auto-PRP Write), 922-935 MB/s single-file 4 GiB
                  buffered+fsync (mc/cp), and 877 MB/s single-file direct+
                  sync on Native Linux 7.2 Zoned XFS (mq-deadline); recovery:
                  ~1.0 s cold S3 recovery (8 GiB bit-exact post-S3 SHA-256,
                  0 IOMMU faults, 0 HW pool leaks).


Layout
------

  Makefile              Build, verify, and install ARC elf32 toolchain
  README.txt            Setup and usage guide
  ARCHITECTURE.txt      Hardware, memory-map, hook, and protocol reference
  LICENSE               MIT license
  firmware/
    zns_stage1.{S,c,ld} HS0 ZNS scheduler, APEX burst DMA, AUX WAL/ZMAP, SMART
    zns_hs1.{c,ld}      HS1 Auto-PRP PCIe Gen4 Read (FIFO 2) + Write (FIFO 3)
                        + async DMAC CH 1 worker
    zns_hs3.{c,ld}      HS3 zero-MMIO grouped + 1-plane read handler (0x19)
    zns_em1.{c,ld}      EM1 FIFO-7 Data-In Done early Pool-1 + req_0..2 hook
    zns_hs2.{c,ld}      HS2 inline SRAM sdesc JIT 4-plane QLC/SLC + trims
  scripts/
    load_zns_stage1.py  Serial/FW-guarded 5-core loader and diagnostics CLI
  packaging/
    PKGBUILD            Arch Linux package (binary + udev + systemd units)
    micron-zns-boot     Idempotent flock + ensure wrapper
    99-micron-zns.rules udev boot/rescan attach rule
    micron-zns*.{service,timer}  systemd boot, S3 resume, and scrub units
  tests/
    zns_qual.c          LBA-seeded integrity, boundary, Append & disturb verifier
    test_conformance.py 39-assertion NVMe ZNS 1.1c conformance & error matrix
    test_spor.py        Abrupt S3 power-loss (SPOR) WAL recovery verifier
    run_suite.py        Tiered runner (--tier fast | full | spor | soak)

Prerequisites
-------------

- Linux host with CONFIG_BLK_DEV_ZONED=y.
- Native Zoned XFS (Linux 6.15+ with CONFIG_XFS_RT=y, xfsprogs >= 7.2) or
  Zoned Btrfs (btrfs-progs).
- Packages: python3, nvme-cli, util-linux (blkzone), make, curl, tar, xz
  (optional: smartmontools).
- Target drive visible in /sys/class/nvme/nvme* with firmware_rev == G0ZZ0008
  and state == live.


Build
-----

  make install-toolchain
  make check

Pass ARC_PREFIX=/path/to/arc-elf32- if an ARC GNU toolchain is already
installed.  Runtime loading requires only Python 3 (no toolchain on target).


Load and Provision
------------------

First-time provisioning (creates mirrored ZMAP v2 and clean SLC WAL v2; wipes
existing zone metadata):

  sudo python3 scripts/load_zns_stage1.py load-rescan --nand --fresh-wal

Normal cold boot or post-S3 recovery (~1.0 s ZMAP + WAL replay; NO-07E0 fast
NFC enabled by default, pass --no-fast-nfc to disable):

  sudo python3 scripts/load_zns_stage1.py load-rescan --nand

Idempotent check (no-op if live and recovered; full cold recovery otherwise):

  sudo python3 scripts/load_zns_stage1.py ensure

Pass --serial <SN> (or set MICRON_SERIAL=<SN>) to pin a specific drive.
Other subcommands: load, nand-on, status, smart, dry-on, dry-off, poll-rings,
test-admin.

To reload a rebuilt binary without a cold power cycle, unmount /dev/nvmeXn1,
ensure zero I/O is active, and pass --force-reload:

  sudo python3 scripts/load_zns_stage1.py load-rescan --force-reload --nand

A cold power cycle remains the safest way to load new firmware.


Filesystem Setup
----------------

Native Zoned XFS (recommended, Linux 6.15+ / xfsprogs >= 7.2):

  sudo mkdir -p /var/lib/micron-zns /mnt/micron-zns
  sudo truncate -s 2G /var/lib/micron-zns/xfs-meta.img
  LOOP=$(sudo losetup --sector-size 4096 --find --show \
         /var/lib/micron-zns/xfs-meta.img)
  sudo blkzone reset /dev/nvme1n1
  sudo mkfs.xfs -f -s size=4096 -d name="$LOOP" -r rtdev=/dev/nvme1n1,zoned=1
  sudo mount -t xfs -o rtdev=/dev/nvme1n1 "$LOOP" /mnt/micron-zns

After reboot or power cycle, run `ensure`, reattach xfs-meta.img with
`losetup --sector-size 4096`, and mount without re-running mkfs.xfs.
Keep xfs-meta.img backed up; it holds the XFS metadata tree.

Zoned Btrfs (self-contained, no external metadata image):

  sudo mkfs.btrfs -O zoned -f /dev/nvme1n1
  sudo mount /dev/nvme1n1 /mnt/micron-zns


Qualification Test Suite
------------------------

Unmount /dev/nvmeXn1 and run against empty scratch zones (default Z10 & Z1700);
refuses to touch mounted devices or non-EMPTY zones and checks zero hardware
pool leaks and zero new kernel dmesg errors:

  fast (~20 s)    39-assertion ZNS 1.1c conformance (Admin, Report Zones,
                  Open/Close/Finish/Reset, illegal status codes, >16 TB
                  64-bit Zone Append), unaligned 1..32 LBA + fsync, Append+FUA,
                  concurrent R/W + 5 Hz Admin storm:
                    sudo python3 tests/run_suite.py --tier fast

  full (~1.5-3 m) fast + full 16 GiB mixed and aligned zone closes
                  (wl=0..682, Deck-0->Deck-1) + factory-bad-block substituted
                  zone + >16 TB high-zone mixed/append verification:
                    sudo python3 tests/run_suite.py --tier full

  spor (~35 s)    Unclean mid-write host S3 PCIe slot power cut (PCI remove
                  + rtcwake, no sync/umount; not a physical mid-transaction
                  power-rail pull), verifying unclean WAL replay, zone
                  relocation, and bit-exact recovery of flushed data:
                    sudo python3 tests/run_suite.py --tier spor --confirm-s3

  soak (~10-15 m) full + 10,000x QLC read-disturb soak + multi-zone cycling:
                    sudo python3 tests/run_suite.py --tier soak

Verified live (--tier fast, 17.9 s on scratch zones Z10 & Z1700):

  ZNS 1.1c conformance  39/39 PASS (Admin, Report Zones filters, Open/Close/
                        Finish/Reset, illegal status matrix, read-beyond-WP
                        zeros, >16 TB 64-bit Zone Append on Z1700)
  clip64 (BD-fence)     512 MiB, QD=1, 9,462 ops (158 / 2,140 MiB/s): 0 err
  mixed (1..32 LBA)     1,024 MiB, QD=16, 16,340 ops + fsync
                        (142 / 1,576 MiB/s): 0 UECC, 0 mismatch
  append (Append+FUA)   128 MiB, 2,576 ops + 40 FUA: 0 UECC, 0 mismatch
  rwmix (conc. R/W)     512 MiB QD=16 + 199 live reads (2,119 MiB/s): 0 err
  Admin storm (5 Hz)    72/72 ok, 0 errors
  HW health / leaks     +38,737 Auto-PRP ops (0 err), pool delta (0,0,0,0),
                        +0 kernel dmesg errors


Arch Linux Packaging
--------------------

  make check
  cd packaging && makepkg -si
  sudo systemctl enable micron-zns-resume.service micron-zns-scrub.timer

Installs /usr/bin/micron-zns, /usr/lib/micron-zns/*, udev auto-load rules,
and systemd boot/resume/scrub units.


Operational Notes and Recovery
------------------------------

- Halted controller (CSTS=0x1 / state=dead): PCIe FLR and sysfs rescan cannot
  recover a halted Tomcat2 core.  Perform a cold power cycle (or S3 power cut
  to PCIe slots) so stock G0ZZ0008 boots cleanly.
- Fail-closed gate: if ZMAP/WAL CRCs or controller serial do not match,
  recovery_ready stays 0 (host I/O gated) rather than overwriting user data.
- Spare pool: smartctl reports Available Spare against the initial per-die
  minimum (380 blocks/die) and flags Critical Warning below 10%, >= 80 C, or
  on any unrecovered NAND error.
- QLC retention: periodically scrub or rewrite long-lived open zones so QLC
  read margins remain healthy across long power-off periods.
