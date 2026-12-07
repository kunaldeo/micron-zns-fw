#include <stdint.h>

/* Verified stock G0ZZ0008 HS0 ICCM & high DRAM function pointers */
typedef uint32_t (*fn_u32_0)(void);
typedef uint64_t (*fn_u64_0)(void);
typedef uint32_t (*fn_u32_1)(uint32_t);
typedef uint32_t (*fn_u32_2)(uint32_t, uint32_t);
typedef uint32_t (*fn_u32_3)(uint32_t, uint32_t, uint32_t);
typedef uint32_t (*fn_hw_dma)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
typedef void     (*fn_void_1)(uint32_t);
typedef void     (*fn_void_2)(uint32_t, uint32_t);
typedef void     (*fn_void_3)(uint32_t, uint32_t, uint32_t);
typedef void     (*fn_hw_ns_cfg)(uint32_t nsid, uint32_t fmt, uint32_t lbads, uint32_t r3,
                                 uint32_t r4, uint32_t nsze_lo, uint32_t nsze_hi);

extern void _orig_post_cqe(uint32_t slot_id, uint32_t flags);
extern void _post_cqe_dw1_hook(void);
extern void _unhook_entry(void);

#define FW_HIF_RING_CNT       ((fn_u32_1)0x00013820)
#define FW_HW_NS_ENABLE       ((fn_void_1)0x00013450)
#define FW_HW_NS_CFG          ((fn_hw_ns_cfg)0x000141d0)
#define FW_GET_NS_FMT         ((fn_u32_1)0x20df6f68)
#define FW_GET_NS_LBADS       ((fn_u32_1)0x20df6f30)
#define FW_GET_NS_R3          ((fn_u32_1)0x00017ca0)

/* HostDMA & hardware cache/memory DMA APIs (HostDMAGetBuf returns 0x20000000 + buf_id*0x1300) */
#define FW_HOST_DMA_ALLOC     ((fn_u32_3)0x20dedd78)
#define FW_HOST_DMA_FREE      ((fn_void_1)0x20dee2f0)
#define FW_HOST_DMA_GETBUF    ((fn_u32_2)0x20dee578)
#define FW_SLOT_LOOKUP        ((fn_u32_2)0x00016228)
#define FW_HOST_DMA_XFER      ((fn_void_2)0x20dfbe90)
#define FW_REG_DMA_CB         ((fn_void_2)0x000087b0)
#define FW_COMPLETE_DMA_CQE   ((fn_void_2)0x0000a930)
#define FW_DMA_DONE_CQE_CB    0x20e517b8u
#define FW_DCACHE_FLUSH_RANGE ((fn_void_2)0x000184d0)
#define FW_DCACHE_INV_RANGE   ((fn_void_2)0x000184f0)
#define FW_WORD_COPY          ((fn_void_3)0x00017c00)
#define FW_WORD_ZERO          ((fn_void_2)0x00017c30)
#define FW_DMA_ENCODE_ADDR    ((fn_void_2)0x00007058)
#define FW_HW_MEM_DMA         ((fn_hw_dma)0x00005c88)
#define FW_GET_GFRC           ((fn_u64_0)0x00019a50)
#define FW_SET_STATUS         ((fn_void_2)0x20e10994)
#define FW_IPC_ALLOC          ((fn_u32_1)0x00002468)
#define FW_IPC_FREE           ((fn_void_1)0x000028d8)
#define FW_IPC_SEND           ((fn_void_3)0x000035e8)

/* Shared SRAM & DRAM state locations */
#define SQE_SRAM_BASE         0x10000000u
#define ERR_LOG_BASE          0x42818434u

/* Reserved uncached arena inside firmware's 6 MiB FW-download buffer [0x42199918..0x42799918),
 * well past [0x42199918..0x421ba998) UART/telemetry clears; Admin 0x10/0x11 disabled at init.
 * Ends cleanly at 0x42680000 (< 0x42799918, 1.10 MiB free headroom). */
#define MAILBOX_ADDR          0x42200000u  /* 4 KiB uncached diagnostic mailbox */
#define IO_LOG_ADDR           0x42201000u  /* 8 KiB uncached I/O ring log */
#define CQE_DW1_ADDR          0x42203000u  /* 2 KiB uncached uint32_t[512] for 64-bit Zone Append CQE DW1 */
#define IO_Q_ADDR             0x1005F000u  /* 2 KiB 4-tick HS0-private cached SRAM I/O queue */
#define LOG_SCRATCH_ADDR      0x42204000u  /* 4 KiB uncached scratch for Get Log Page offset slicing */
#define ZERO_PAGE_ADDR        0x42205000u  /* 4 KiB uncached static zero page for HW DMA zero-fill */
#define IPC_HANDOFF_BASE      0x42206000u  /* 4 KiB shared HS2/HS3 uncached handoff tables (zeroed at init) */
#define READ_HANDOFF_ADDR     0x42206000u  /* 32 x 16 B uncached HS3->HS0 buf_id handoff table */
#define ZONE_ERASED_MASK_ADDR 0x42208000u  /* 16 KiB uncached uint16_t[1788] lazy 12-tier erase masks */
#define SMART_PERSIST_ADDR    0x4220C000u  /* 4 KiB uncached persistent SMART & spare counters (synced with ZMAP) */
#define SMART_PERSIST_MAGIC   0x534D5254u  /* "SMRT" */
#define WR_PIPE_BUF_BASE      0x42680000u  /* 1 MiB (64 x 16 KiB = 4 super-WLs) legacy barrier write staging */
#define ZONE_TABLE_ADDR       0x42390000u  /* 512 KiB (7,152 x 40 B = 286,080 B) ZNS zone state table */
#define ZONE_BLK_MAP_ADDR     0x42410000u  /* 1.375 MiB (7,152 x 96 x 2 B = 1,373,184 B) 4-plane independent block map */
#define NAND_RD_DMA_BUF       0x42570004u  /* legacy QD=1 fallback buffer (+4 -> 8-byte CW align) */
#define RAM_BACKING_ADDR      0x42580000u  /* 1 MiB uncached Stage-1 RAM smoke window */
#define RAM_BACKING_LBAS      256u
#define HS2_FOGGY_CTX_BIT18   (0x42206B80u + 40u) /* [r17+40]=1 -> HS2 0xf9a0 sets desc[2] bit 18 (Foggy) */
/* 512 MiB uncached LPDDR4 Foggy-Fine 4-plane QLC ring pool (16 open zones x 128 slots x 256 KiB = 32 MiB/zone):
 *   Proved non-aliasing & zero stock refs in [0x50000000..0x70000000), natively 1:1 in HS0 0x5c88 & HS2 0x3508! */
#define FOGGY_RING_BASE       0x50000000u
#define FOGGY_RING_SLOTS      512u
#define FOGGY_BUF(idx, rwl)   (FOGGY_RING_BASE + ((uint32_t)(idx) << 27) + (((uint32_t)(rwl) & 511u) << 18))

#define HS3_FAST_CODE_BASE    0x2110D000u
#define HS2_FAST_CODE_BASE    0x2110E000u
#define HS3_TBL_READ_DIRECT   0x20f9b4fcu
#define HS2_TBL_WRITE_DIRECT  0x20ec834cu
#define HS1_FAST_CODE_BASE    0x21111500u
#define HS1_TBL_IDRM          0x20e99e2cu
#define HS1_STOCK_IDRM        0x20e92818u
#define HS1_RING_ADDR         0x4220E000u  /* Control/telemetry mailbox (boot/unhook/stats) */
#define HS1_FAST_RING_ADDR    0x10073900u  /* 784 B on-chip shared SRAM SQ/CQ ring (100% ld.di/st.di!) */
#define HS1_RING_MAGIC        0x48533152u  /* "HS1R" */
#define HS1_RING_STOPPED      0x53544F50u  /* "STOP" */
#define HS1_RING_MASK         31u
#define RD_PIPE_MAX           24u          /* legacy barrier read pipe max */
#define P6_RD_PIPE_MAX        448u         /* up to 448 concurrent 16 KiB QLC pages (28 dies = 3.5 dies/ch!) */
#define WR_WL_PIPE_MAX        28u          /* legacy barrier write pipe max (<= 32 slots in g_wr_pipe) */
#define P6_WR_WL_PIPE_MAX     80u          /* up to 80 concurrent 256 KiB 4-plane super-WLs (320 planes, tags 0..79!) */
#define HS2_TRIM_TAG          127u         /* reserved HS2 ring tag for per-WLG read-offset trim retries */
#define HS2_RING_BASE         0x42207000u  /* 4 KiB uncached HS2->HS0 completion ring + doorbell + rx_cnt */
#define HS2_RING_SIZE         256u
#define HS2_STATE_BASE        0x42218000u  /* 4 KiB uncached HS2 64-tag/256-slot tables */
#define HS2_BATCH_RING_BASE   0x1006E000u  /* 2.6 KiB shared SRAM HS0->HS2 128-entry batch ring (ld.di/st.di!) */
#define HS2_BATCH_RING_MASK   127u
#define HS2_CLEAN_FLAG_ADDR   0x1006EB00u  /* 3072 B shared SRAM per-buf_id clean tracker (0..2969, stb.di!) */
#define HS2_REQ_TAG_SRAM      0x1006F700u  /* 1024 B HS2-private SRAM req_tag */
#define HS2_TAG_STATE_SRAM    0x1006FB00u  /* 1024 B HS2-private SRAM tag_state (strictly < 0x10070000!) */
#define HS2_PRE_BID_SRAM      0x10062100u  /* 3.75 KiB shared SRAM 120 x 16 x uint16_t zero-copy SLC Pool-0 BIDs */
#define STAGING_POOL_BUF_ADDR 0x10063000u  /* 8 KiB (512 x 16 B) 1-cycle L1D-cached SRAM HostDMA staging pool */
#define STAGING_POOL_BMP_ADDR 0x10062000u  /* 64 B 1-cycle L1D-cached SRAM bitmap */
#define XFER_DESC_BUF_ADDR    0x10065000u  /* 20 KiB (512 x 40 B) 1-cycle L1D-cached SRAM HostDMA xfer desc pool */
#define XFER_DESC_BMP_ADDR    0x10062080u  /* 64 B 1-cycle L1D-cached SRAM bitmap */
#define HS3_RING_BASE         0x10070000u  /* 12.3 KiB on-chip shared SRAM 512-CQE ring (100% ld.di/st.di!) */
#define HS3_RING_SIZE         512u
#define HS3_RING_MASK         (HS3_RING_SIZE - 1u)
#define HS3_BATCH_RING_BASE   0x10073040u  /* 2.1 KiB on-chip shared SRAM batch ring (100% ld.di/st.di!) */
#define HS3_BATCH_SLOTS       16u
#define HS3_BATCH_MAX_ITEMS   16u
#define HS2_ERASE_TAG_BASE    112u         /* 8 parallel HS2 ring erase tags 112..119 (1 per die in sub-block) */
#define PIPE_STATE_V2_ADDR    0x10060000u  /* 8 KiB 1-cycle L1D-cached SRAM HS0-private P6 state [0x10060000..0x10061F40) */
#define WR_BATCH_MAX          32u          /* legacy barrier coalescing cap */
#define WR_BATCH_MAX_LBAS     256u
#define RD_BATCH_MAX          8u
#define RD_BATCH_MAX_LBAS     96u
#define RD_STAGE_BUF_BASE     0x42680000u  /* legacy barrier read staging [0x42680000..0x42780000) */
#define RD_CTX_MAX            64u          /* 64 concurrent NVMe Read slots (32 dies = 4.0 dies/ch!) */
#define P6_RD_CTX_ADDR        0x10059000u  /* 12,032 B (64 x 188 B) 4-tick HS0-private cached SRAM */
#define P6_RD_PIPE_ADDR       0x1005C000u  /*  8,960 B (448 x 20 B) 4-tick HS0-private cached SRAM */
#define P6_MAX_CONC_RD_DMA    8u           /* up to 8 concurrent 128 KiB PCIe Read HostDMAs */
#define P6_MAX_CONC_WR_DMA    6u           /* up to 6 concurrent 128 KiB PCIe Write HostDMAs (1/zone) */
#define P6_MAX_CONC_TOT_DMA   10u          /* <= 330 / 352 CACHED staging nodes active simultaneously */
#define P6_WR_DMA_SLOTS       8u
#define BATCH_STATS_ADDR      0x42210A00u  /* [0..2] wr stats, [3..5] rd stats, [6] wr_pipe_cap, [7] rd_pipe_cap */
/* Phase 7/9: Reboot-Safe Ping-Pong SLC WAL (2 x 528 MiB) + Mirrored ZMAP + FE_FeTask AUX Engine */
#define WAL_CFG_ADDR          0x42206800u  /* 512 B uncached WAL & ZMAP geometry (0x42206800..0x42206A00) */
#define AUX_CMD_ADDR          0x42206C00u  /* 512 B uncached FE_FeTask AUX recovery/relocation mailbox */
#define WAL_MANIFEST_BUF      0x42220000u  /* 16 KiB uncached scratch for CRC32-sealed manifest page */
#define WAL_CKPT_BUF          0x42224000u  /* 112 KiB (7 x 16 KiB) uncached full zone-table checkpoint */
#define WAL_DIRTY_BMP_ADDR    0x42240000u  /* 1 KiB (8192 bits) per-zone dirty bitmap since last WAL commit */
#define WAL_FLUSHED_LBA_ADDR  0x42241000u  /* 32 KiB uint32_t[7152] per-zone persisted relative LBA watermark */
#define PRE_BID_TBL_ADDR      0x42249000u  /* 16 KiB uncached 128 x 64 x uint16_t zero-copy Foggy Pool-0 BIDs */
#define PRE_BID_SLOTS         128u
#define WAL_STAGE_BUF         0x42250000u  /* 128 KiB (8 x 16 KiB) uncached staging for partial/zero-padded pages */
#define ZMAP_HDR_ADDR         0x42270000u  /* 16 KiB uncached mirrored ZMAP commit header */
#define ZMAP_SPARE_ADDR       0x42274000u  /* 16 KiB uncached per-(die,plane) spare cursors */
#define ZMAP_BAD_BMP_ADDR     0x42278000u  /* 16 KiB uncached 512-bit/die spare bad-block bitmap [2744..3255] */
#define AUX_SLC_BUF           0x42280000u  /* 128 KiB (8 x 16 KiB) parallel SLC read/write scratch */
#define AUX_SLOT_MAP_ADDR     0x422A0000u  /* 128 KiB (32768 x 4 B) O(1) active-zone un-Fined WAL slot map */
#define AUX_MF_CHAIN_ADDR     0x422C0000u  /* 128 KiB (2 banks x 16384 x 4 B) WAL manifest chain slots */
#define AUX_RELOC_BLKS_ADDR   0x422E0000u  /* 4 KiB relocation new_blks[384] (+0) + old_blks[384] (+1024) scratch */
#define RELOC_FOGGY_RING      0x70000000u  /* 128 MiB (512 x 256 KiB) dedicated clean-block relocation ring (<0x80000000) */
#define RELOC_BUF(rwl)        (RELOC_FOGGY_RING + (((uint32_t)(rwl) & 511u) << 18))
#define WAL_CFG_MAGIC         0x57414C31u  /* "WAL1" */
#define WAL_REC_MAGIC         0x5A57414Cu  /* "ZWAL" */
#define ZMAP_MAGIC            0x5A4D4150u  /* "ZMAP" */
#define ZMAP_SPARE_MAGIC      0x5A535052u  /* "ZSPR" */
#define AUX_CMD_MAGIC         0x41555831u  /* "AUX1" */
#define WAL_TYPE_DELTA        1u
#define WAL_TYPE_CKPT         2u
#define WAL_TYPE_EXT_REFS     3u
#define WAL_TYPE_OPEN_INTENT  4u
#define WAL_FLAG_CLEAN        1u
#define WAL_BANK_BLKS_CH      6u           /* 6 blocks/ch x 8 ch = 48 blocks/bank = 528 MiB/bank */
#define WAL_BANK_BLKS_TOT     48u
#define WAL_BANK_ERASED_ALL   0x0000FFFFFFFFFFFFull
#define WAL_BANK_SLOTS        33792u       /* 8 ch x 6 blks x 704 SLC pages = 528 MiB/bank (> 16 open zones!) */
#define WAL_CKPT_PAGES        2u           /* 1,788 zones x 16 B = 28,608 B <= 2 x 16,384 B (32,768 B) */
#define WAL_MAX_ZONES_INLINE  64u
#define WAL_MAX_REFS_INLINE   1900u
#define ZMAP_VERSION          2u           /* v2: 96-die (16 GiB) wide-zone geometry */
#define WAL_VERSION           2u
#define ZMAP_BMAP_BYTES       1373184u     /* 1,788 x 384 x 2 B = exact same 84 pages! */
#define ZMAP_BMAP_PAGES       84u          /* 84 x 16,384 = 1,376,256 B (last 3,072 B zero-padded) */
#define ZMAP_SPARE_SLOT       84u          /* Page 84 (ch=4,npg=10) = ZMAP_SPARE_ADDR */
#define ZMAP_BAD_BMP_SLOT     85u          /* Page 85 (ch=5,npg=10) = ZMAP_BAD_BMP_ADDR */
#define ZMAP_HDR_SLOT0        88u          /* Pages 88, 89, 90 on ch=0,1,2 (npg=11): 3x redundant commit headers! */
#define ZMAP_TOTAL_SLOTS      91u
#define ZMAP_BAD_BMP_BASE     2744u        /* 2744..3255 inclusive = 512 blocks/die x 256 dies = 16,384 B */
/* Full-Capacity 30.72 TB 96-Die Wide 4-Plane Independent-Block QLC Geometry (Micron 6400 ZNS, 256 N48R dies):
 *   Each 16.00 GiB zone stripes across 96 dies (12 tiers x 8 ch, grp = (12*z + tier) & 31 -> 670..671 blks/die)
 *   with 1 4-plane superblock/die = 384 physical blocks (16,896 MiB -> 16,384 MiB, exact 3.03% slack!).
 *   65,536 x 256 KiB super-WLs/zone -> wl_on_die = 0..682 (< 704); Deck-1 starts at swl 33,792. */
#define ZNS_NUM_ZONES         1788u
#define ZNS_ZONE_SHIFT        22u          /* 2^22 = 0x400000 = 4,194,304 x 4 KiB LBAs = 16.00 GiB */
#define ZNS_ZONE_LBAS         (1u << ZNS_ZONE_SHIFT)
#define ZNS_ZONE_SWLS         (ZNS_ZONE_LBAS >> 6) /* 65,536 x 256 KiB super-WLs/zone */
#define ZNS_ZONE_MASK         (ZNS_ZONE_LBAS - 1u)
#define ZNS_ZONE_DIES         96u          /* 96 dies/zone (12 tiers x 8 channels) */
#define ZNS_ZONE_TIERS        12u          /* 12 erase tiers x 8 dies = 96 dies */
#define ZNS_PLANES            4u           /* 4-plane independent-block multi-plane QLC per super-WL */
#define ZNS_SB_BLKS           32u          /* 32 physical blocks per 8-die erase tier (8 dies x 4 planes) */
#define ZNS_BLKS_PER_DIE      1u           /* 1 virtual 4-plane superblock per die */
#define ZNS_BLKS_PER_ZONE     (ZNS_ZONE_DIES * ZNS_PLANES) /* 384 physical blocks per 16 GiB zone */
#define ZNS_DECK1_SWL         33792u       /* 352 Deck-0 WLs x 96 dies */
#define ZNS_OPEN_BUFS         4u           /* MAR = MOR = 4 active/open zones (4 x 128 MiB = 512 MiB FOGGY_RING) */
#define ZNS_TOTAL_LBAS        ((uint64_t)ZNS_NUM_ZONES * (uint64_t)ZNS_ZONE_LBAS)
#define ZNS_MAX_NLB           128u         /* MDTS = 7 -> 512 KiB */
#define ZNS_BASE_BLK          100u

/* Zone states (NVMe ZNS 1.1) */
#define ZS_EMPTY              0x1u
#define ZS_IMP_OPEN           0x2u
#define ZS_EXP_OPEN           0x3u
#define ZS_CLOSED             0x4u
#define ZS_FULL               0xEu
#define ZS_OFFLINE            0xFu

/* NVMe completion status codes (DNR=0x4000 | SCT<<8 | SC) */
#define NVME_SC_INVALID_OPCODE      0x4001u
#define NVME_SC_INVALID_FIELD       0x4002u
#define NVME_SC_INTERNAL_ERROR      0x4006u
#define NVME_SC_INVALID_NS          0x400Bu
#define NVME_SC_LBA_RANGE           0x4080u
#define NVME_SC_INVALID_LOG_PAGE    0x4109u
#define NVME_SC_ZONE_BOUNDARY_ERR   0x41B8u
#define NVME_SC_ZONE_IS_FULL        0x41B9u
#define NVME_SC_ZONE_IS_READ_ONLY   0x41BAu
#define NVME_SC_ZONE_IS_OFFLINE     0x41BBu
#define NVME_SC_ZONE_INVALID_WRITE  0x41BCu
#define NVME_SC_ZONE_TOO_MANY_ACT   0x41BDu
#define NVME_SC_ZONE_TOO_MANY_OPEN  0x41BEu
#define NVME_SC_ZONE_INVALID_TRANS  0x41BFu
#define NVME_SC_WRITE_FAULT         0x4280u
#define NVME_SC_UNRECOVERED_READ    0x4281u

/* Async NAND state machine ops */
#define NAND_OP_IDLE          0u
#define NAND_OP_READ          1u
#define NAND_OP_WRITE         2u
#define NAND_OP_ERASE         3u
#define NAND_OP_FINISH        4u
#define NAND_OP_LAZY_ERASE    5u
#define NAND_OP_WAL           6u
#define NAND_OP_AUX           7u

struct io_log_entry {
    uint32_t seq;
    uint32_t slot_id;
    uint32_t dw0;
    uint32_t nsid;
    uint32_t cdw10;
    uint32_t cdw11;
    uint32_t cdw12;
    uint32_t cdw13;
};

struct zns_mailbox {
    uint32_t magic;
    uint32_t init_done;
    uint32_t ring_cnt[4];
    uint32_t hif_5b4[5];
    uint32_t hw_ns1_before[4];
    uint32_t hw_ns1_after[4];
    uint32_t io_count;
    uint32_t report_zones_cnt;
    uint32_t zone_mgmt_cnt;
    uint32_t read_cnt;
    uint32_t write_cnt;
    uint32_t other_cnt;
    uint32_t nand_mode;          /* 0 = Stage-1 RAM smoke window, 1 = real N48R QLC NAND IPC */
    uint32_t last_opcode;
    uint32_t nand_rd_cnt;
    uint32_t nand_wr_cnt;
    uint32_t nand_er_cnt;
    uint32_t nand_last_st;
    uint32_t last_sqe_w9;
    uint32_t last_prp1_lo;
    uint32_t dry_run;
    uint32_t dbg_nand_op;
    uint32_t dbg_rd_off;
    uint32_t dbg_wr_off;
    uint32_t dbg_io_busy;
    uint32_t nand_err_cnt;
    uint32_t nand_first_err_st;
    uint32_t unhook_entry;
    uint32_t dma_win_pages;      /* HostDMA staging window in 4 KiB pages (default 32 = 128 KiB) */
    uint32_t copy_mode;          /* 0=64-bit ldd/std, 1=ICCM 0x17c00, 2=HW DMA 0x5c88 */
    uint32_t prof_copy_ticks;
    uint32_t prof_nand_ticks;
    uint32_t prof_dma_ticks;
    uint32_t prof_ops;
    uint32_t fast_pipe;          /* 1 = 8-ch parallel HS3 QLC read + HS2 atomic 4-page QLC WL write */
    uint32_t recovery_ready;     /* word 48: 1 once ZMAP + WAL + any unclean-crash relocation finished */
};

struct smart_persist {
    uint32_t magic;            /* 0x534D5254 "SMRT" */
    uint32_t init_min_spare;   /* initial minimum clean spare blocks/die across 256 dies */
    uint32_t cur_min_spare;    /* current minimum clean spare blocks/die across 256 dies */
    uint32_t total_remaps;     /* cumulative grown-defect + unclean-crash remaps */
    uint64_t power_cycles;
    uint64_t unsafe_shutdowns;
    uint64_t base_rd_lbas;
    uint64_t base_wr_lbas;
    uint64_t base_rd_cmds;
    uint64_t base_wr_cmds;
    uint64_t base_erases;
    uint64_t live_rd_lbas;
    uint64_t live_wr_lbas;
};

static inline void smart_add_rd_lbas(uint32_t nlb) {
    volatile struct smart_persist *sp = (volatile struct smart_persist *)SMART_PERSIST_ADDR;
    sp->live_rd_lbas += (uint64_t)nlb;
}

static inline void smart_add_wr_lbas(uint32_t nlb) {
    volatile struct smart_persist *sp = (volatile struct smart_persist *)SMART_PERSIST_ADDR;
    sp->live_wr_lbas += (uint64_t)nlb;
}

static inline uint64_t smart_lbas_to_units(uint64_t lbas) {
    /* Exact lbas / 125 (1 NVMe Data Unit = 1000 x 512 B = 125 x 4 KiB LBAs) without 64-bit libgcc div */
    uint32_t hi = (uint32_t)(lbas >> 32);
    uint32_t lo = (uint32_t)lbas;
    return (uint64_t)hi * 34359738ull + (uint64_t)(lo / 125u) +
           (uint64_t)(((lo % 125u) + (hi % 125u) * 46u) / 125u);
}

struct zone_state {
    uint64_t wp;
    uint64_t written_end;
    uint32_t wbuf_mask[2];       /* 64-bit bitmask of populated 4 KiB LBAs in 256 KiB 4-plane super-WL */
    uint32_t wbuf_wl;            /* global 256 KiB super-WL index (lba >> 6) staged directly in FOGGY_BUF */
    uint32_t fine_end;           /* zone-relative 256 KiB super-WL count Fine-programmed to flash (0..16384) */
    uint32_t foggy_end;          /* zone-relative 256 KiB super-WL count Foggy-programmed & cached */
    uint8_t  state;
    uint8_t  buf_idx;            /* 0..15 active buffer slot (16 MiB FOGGY_RING), 0xFF=none */
    uint8_t  pad[2];
};
static inline int  wbuf_any(const struct zone_state *z)             { return (z->wbuf_mask[0] | z->wbuf_mask[1]) != 0u; }
static inline int  wbuf_full(const struct zone_state *z)            { return (z->wbuf_mask[0] & z->wbuf_mask[1]) == 0xFFFFFFFFu; }
static inline int  wbuf_test(const struct zone_state *z, uint32_t b){ return (z->wbuf_mask[b >> 5] & (1u << (b & 31u))) != 0u; }
static inline void wbuf_set(struct zone_state *z, uint32_t b)       { z->wbuf_mask[b >> 5] |= (1u << (b & 31u)); }
static inline void wbuf_clear(struct zone_state *z)                 { z->wbuf_mask[0] = 0u; z->wbuf_mask[1] = 0u; }
struct nand_req_ctx {
    uint32_t op;
    uint32_t slot_id;
    uint64_t slba;
    uint32_t nlba_total;
    uint32_t lba_done;
    uint32_t erase_z;
    uint32_t erase_sb;           /* sub_blk 0..2 being lazily erased */
    uint32_t erase_die;          /* 0..31 physical block index within sub_blk (8 dies x 4 planes) */
    uint32_t erase_die_end;
    uint32_t erase_for_finish;   /* 1 = return to kick_next_nand_finish() after lazy erase */
    uint32_t finish_z;
    uint32_t finish_z_end;
    uint32_t finish_select_all;
    uint32_t wr_flushing_active;
    uint32_t wr_flushing_z;
    uint32_t wr_wave_is_fine;    /* 1 = active HS2 wave is Pass-2 Fine drain, 0 = Pass-1 Foggy/Edge */
    uint32_t wr_wave_next_end;   /* zone-relative super-WL count to commit to fine_end or foggy_end */
    uint32_t wr_wave_z;
    uint16_t err_st;
    uint16_t zone_err;
};

struct rz_ctx {
    uint32_t start_z;
    uint32_t zrasf;
    uint32_t partial;
    uint32_t byte_len;
    uint32_t total_pages;
    uint32_t page_off;
    uint32_t total_matched;
    uint32_t total_emitted;
    uint32_t scan_z;
    uint32_t scan_seen;
};

struct rd_pipe_slot {
    uint8_t  active;
    uint8_t  gen;
    uint8_t  n_lbas;
    uint8_t  retry_st; /* 0 = initial r5=0, 1 = pending single-page r5=1 retry, 2 = retried */
    uint32_t gpage;
    uint8_t  bidx[4];
    uint8_t  dma_idx[4];
    uint8_t  cw[4];
};

struct wr_wl_slot {
    uint8_t  active;
    uint8_t  gen;
    uint8_t  clears_wbuf;
    uint8_t  pad;
    uint32_t z;                  /* full 32-bit zone index (supports > 256 zones!) */
    uint32_t wl;
};

struct wr_batch_item {
    uint16_t slot_id;
    uint8_t  is_q2;
    uint8_t  is_append;
    uint64_t slba;
    uint32_t nlb;
    uint32_t buf_lba_off;
};

struct rd_batch_item {
    uint16_t slot_id;
    uint8_t  is_q2;
    uint8_t  pad;
    uint16_t err_st;
    uint16_t buf_lba_off;
    uint64_t slba;
    uint32_t nlb;
};
#define PIPE_STATE_ADDR       0x42210000u  /* uncached scratch for P6 pipes, contexts & open-zone schedulers */
#define g_rd_pipe             ((struct rd_pipe_slot  *)(PIPE_STATE_ADDR + 0x000u)) /* 24 x 20 B = 480 B */
#define g_wr_pipe             ((struct wr_wl_slot    *)(PIPE_STATE_ADDR + 0x400u)) /* 24 x 16 B = 384 B */
#define g_wr_batch            ((struct wr_batch_item *)(PIPE_STATE_ADDR + 0x600u)) /* legacy barrier path */
#define g_rd_batch            ((struct rd_batch_item *)(PIPE_STATE_ADDR + 0x900u)) /* legacy barrier path */

#define DMA_OWN_NONE          0u
#define DMA_OWN_RD_XFER       2u /* Read HostDMA XFER actively transferring over PCIe */
#define DMA_OWN_WR_XFER       3u /* Write HostDMA XFER actively transferring over PCIe */

#define RD_STATE_FREE         0u
#define RD_STATE_READING      1u
#define RD_STATE_WAIT_DMA     2u
#define RD_STATE_DMA_ACTIVE   3u
#define RD_STATE_HS1_DMA      4u

struct hs1_sqe {
    uint32_t dw0, dw1, dw2, dw3;
    uint16_t slot_id;
    uint8_t  ctx_idx, is_q2, nlb, pad[3];
    uint32_t t_sub, rsv;
};
struct hs1_cqe {
    uint16_t slot_id;
    uint8_t  ctx_idx, is_q2, nlb, fifo_id;
    uint16_t status;
    uint32_t dt_ticks, w3;
};
struct hs1_rd_ring {
    volatile uint32_t magic, ctrl, max_inflight;
    volatile uint32_t sq_prod, sq_cons, cq_prod, cq_cons, in_flight;
    volatile uint32_t ops_done, pages_done, err_cnt, bd_fail;
    volatile uint32_t dma_ticks, last_fifo, hb, last_w4;
    struct hs1_sqe sq[32];
    struct hs1_cqe cq[32];
    uint32_t pend[32]; /* 8 x 16 B HS1-private pending table */
};

struct hs2_cqe {
    uint16_t status;
    uint8_t  raw_st;
    uint8_t  tag;
    uint8_t  gen;
    uint8_t  pad[3];
};

struct hs2_ring_hdr {
    uint32_t head;
    uint32_t tail;
    uint32_t doorbell_pending;
    uint32_t rx_cnt;
};

struct p6_rd_ctx {
    uint8_t  state;
    uint8_t  is_q2;
    uint8_t  pad[2];
    uint16_t slot_id;
    uint16_t err_st;
    uint64_t slba;
    uint32_t nlb;
    uint32_t next_lba;
    uint32_t rem_pages;
    uint16_t lba_bids[32]; /* TRUE 0-COPY: up to 128 KiB (32 x 4 KiB = host max_hw_sectors_kb) */
    uint16_t lba_p0[32];   /* Zero-MMIO Pool-0 buf_ids for kind==4 (HS3 sdesc[5..6] passback!) */
    uint8_t  lba_kind[32]; /* 0 = FLASH_BID, 1 = ZERO, 2 = DRAM_STAGE, 3 = BD_ONLY, 4 = BD+P0_BID */
};
struct p6_rd_pipe {
    uint8_t  active;
    uint8_t  gen;
    uint8_t  n_lbas;
    uint8_t  retry_st;   /* 0=init, 1=queued, 2=drain+set_trim, 3=wait_trim_set, 4=wait_read, 5=wait_restore, 6=need_restore, 7=ready_read */
    uint8_t  dma_idx[4]; /* 4-byte aligned for 1-cycle word store! */
    uint8_t  cw[4];      /* 4-byte aligned for 1-cycle word store! */
    uint8_t  ctx_idx;
    uint8_t  die;
    uint8_t  retry_step;
    uint8_t  orig_trim;
    uint32_t gpage;
};

struct p6_wr_pipe {
    uint8_t  active;
    uint8_t  gen;
    uint8_t  is_fine;
    uint8_t  oz_idx;
    uint16_t die;
    uint16_t pre_slot;
    uint32_t z;
    uint32_t rel_wl;
};

#define OZ_CQE_Q_SIZE 64u
struct p6_wr_cqe {
    uint16_t slot_id;
    uint8_t  is_q2;
    uint8_t  is_append;
    uint32_t slba_rel;
    uint32_t end_lba_rel;
    uint32_t need_wl;
};

struct p6_oz_ctx {
    uint32_t z;
    uint64_t alloc_wp;
    uint32_t staged_wl;
    uint32_t foggy_sub;
    uint32_t fine_sub;
    uint32_t foggy_done_bm[16];
    uint32_t fine_done_bm[16];
    uint16_t err_st;
    uint16_t in_flight;
    uint8_t  cqe_head;
    uint8_t  cqe_tail;
    uint8_t  dma_busy;
    uint8_t  pad0;
    struct p6_wr_cqe cqe_q[OZ_CQE_Q_SIZE];
};

struct hs3_ring_hdr {
    volatile uint32_t head;
    volatile uint32_t tail;
    volatile uint32_t doorbell_armed;
    volatile uint32_t rx_cnt;
    volatile uint32_t batch_rx;
    volatile uint32_t batch_tx;
    volatile uint32_t tx_doorbell;
    volatile uint32_t hs3_assert_id;
    volatile uint32_t hs3_assert_pc;
    volatile uint32_t hs3_hb;
    volatile uint32_t hs3_last_op;
    uint32_t pad[5];
};

struct hs3_cqe {
    uint16_t bid[4];
    uint16_t st;
    uint8_t  raw_st;
    uint8_t  tag;
    uint8_t  gen;
    uint8_t  ok;
    uint16_t pad;
    uint16_t p0_bid[4];
};

struct hs3_batch_item {
    uint16_t ch_ce_lun;
    uint16_t blk;
    uint16_t npg;
    uint8_t  tag;
    uint8_t  gen;
};

struct hs3_batch_slot {
    uint32_t cnt;
    uint32_t pad;
    struct hs3_batch_item items[HS3_BATCH_MAX_ITEMS];
};

struct p6_wr_dma_slot {
    uint8_t  active;
    uint8_t  oz;
    uint8_t  is_q2;
    uint8_t  is_append;
    uint16_t slot_id;
    uint16_t nlb;
    uint32_t t0;
    uint64_t slba;
};

#define g_p6_rd_ctx  ((struct p6_rd_ctx *)P6_RD_CTX_ADDR)
#define g_p6_rd_pipe ((struct p6_rd_pipe *)P6_RD_PIPE_ADDR)
struct wal_cfg {
    uint32_t magic;
    uint32_t bmap_crc32;
    uint32_t active_bank;
    uint32_t next_slot;
    uint64_t next_seq;
    uint32_t last_manifest_slot;
    uint32_t intent_armed;       /* 0 = clean since last FLUSH; 1 = OPEN_INTENT persisted on SLC */
    uint64_t bank_erased[2];     /* 48-bit mask per bank (WAL_BANK_ERASED_ALL = all 48 blks erased) */
    uint32_t commits_ok;
    uint32_t rollovers_ok;
    uint32_t last_err;
    uint32_t rsvd0;
    uint16_t bank_blks[2][8][6]; /* [bank][ch][0..5] on ce=1, lun=0 (528 MiB/bank) */
    uint16_t zmap_blks[2][8];    /* [copy 0..1][ch 0..7] mirrored ZMAP SLC blocks */
};

struct zmap_hdr {
    uint32_t magic;              /* 0x5A4D4150 "ZMAP" */
    uint32_t version;            /* 1 */
    uint64_t gen;                /* monotonic mirror generation (ping-pong Copy gen&1) */
    uint32_t bmap_crc32;         /* IEEE CRC32 over exact ZMAP_BMAP_BYTES */
    uint32_t spare_crc32;        /* IEEE CRC32 over ZMAP_SPARE_ADDR[0..16379] */
    uint32_t bmap_bytes;         /* 1,373,184 */
    uint32_t self_slot;          /* 85, 86, or 87 (npg=10 on ch=5,6,7) */
    uint32_t copy_idx;           /* 0 or 1 */
    uint32_t hdr_crc32;          /* IEEE CRC32 over 16 KiB with hdr_crc32=0 */
    uint8_t  serial[24];         /* NUL-padded drive serial guard */
    uint16_t wal_bank_blks[2][8][6];
    uint16_t zmap_blks[2][8];
    struct smart_persist smart;  /* persisted SMART counters */
};

struct zmap_spare_page {
    uint32_t magic;              /* 0x5A535052 "ZSPR" */
    uint32_t version;
    uint32_t init_min_spare;
    uint32_t cur_min_spare;
    uint32_t retired_cnt;
    uint32_t bmp_crc32;          /* IEEE CRC32 over 16 KiB ZMAP_BAD_BMP_ADDR */
    uint16_t spare_top[256][4];  /* next descending clean spare blk per (die, plane), (blk&3)==pl */
    uint16_t spare_min[256][4];  /* strict lower bound (highest zone blk on (die, plane)) */
    uint16_t spare_rem[256];     /* remaining good spare blocks per die */
    /* crc32 over [0..16379] stored in last 4 bytes [16380..16383] */
};

#define AUX_ST_IDLE           0u
#define AUX_ST_PENDING        1u
#define AUX_ST_RUNNING        2u
#define AUX_ST_DONE           3u
#define AUX_ST_ERR            4u

#define AUX_OP_SAVE_ZMAP      2u
#define AUX_OP_LOAD_ZMAP      3u
#define AUX_OP_RECOVER_WAL    4u
#define AUX_OP_RELOC_ZONE     5u
#define AUX_OP_ERASE_BLKS     6u
#define AUX_OP_COMMIT_CKPT    7u
#define AUX_OP_RECLAIM_P5     8u
#define AUX_OP_SLC4_BENCH     9u

struct zns_aux_cmd {
    uint32_t magic;              /* 0x41555831 "AUX1" */
    uint32_t op;
    uint32_t state;
    uint32_t arg0;
    uint32_t arg1;
    uint32_t status;
    uint32_t res0;
    uint32_t res1;
    uint32_t res2;
    uint32_t res3;
    uint64_t res_seq;
    uint32_t epoch;
    uint32_t progress;
    uint32_t dirty_z_cnt;
    uint32_t dirty_z[16];
};

struct wal_zone_entry {
    uint32_t z_and_flags;
    uint32_t wp_rel;
    uint32_t written_end_rel;
    uint16_t fine_end;
    uint16_t foggy_end;
};

struct wal_data_ref {
    uint32_t gpage;
    uint16_t wal_slot;
    uint8_t  valid_lbas;
    uint8_t  pad;
};

struct wal_manifest_page {
    uint32_t magic;
    uint32_t version;
    uint32_t rec_type;
    uint32_t bmap_crc32;
    uint64_t seq;
    uint32_t bank;
    uint32_t self_slot;
    uint32_t prev_manifest_slot;
    uint32_t ckpt_base_slot;
    uint32_t n_zones;
    uint32_t n_data_refs;
    uint32_t crc32;
    uint32_t rsvd;
    struct wal_zone_entry zones[WAL_MAX_ZONES_INLINE];
    struct wal_data_ref   refs[WAL_MAX_REFS_INLINE];
    uint8_t               pad[16384u - 56u - (WAL_MAX_ZONES_INLINE * 16u) - (WAL_MAX_REFS_INLINE * 8u)];
};

#define WAL_ST_IDLE           0u
#define WAL_ST_ERASE          1u
#define WAL_ST_DATA           2u
#define WAL_ST_EXT_MANIFEST   3u
#define WAL_ST_CKPT_TBL       4u
#define WAL_ST_FINAL_MANIFEST 5u
#define WAL_ST_INTENT         6u

struct wal_rt {
    uint8_t  state;
    uint8_t  is_ckpt;
    uint8_t  target_bank;
    uint8_t  is_q2;
    uint16_t slot_id;
    uint16_t err_st;
    uint32_t erase_idx;
    uint32_t cur_slot;
    uint32_t prev_mf_slot;
    uint32_t ckpt_base_slot;
    uint32_t oz_scan;
    uint32_t oz_gpage;
    uint32_t oz_end_gpage;
    uint32_t oz_wp_rel;
    uint32_t oz_bidx;
    uint32_t oz_z;
    uint32_t pending;
    uint8_t  wave_active[8];
    uint8_t  wave_gen[8];
    uint64_t commit_seq;
};
static struct wal_rt g_wal;
/* g_p6_rd_pipe lives in 1-cycle SRAM .bss (160 x 20 B = 3200 B) */
static uint8_t           g_p6_rd_die_cnt[256]; /* 1-cycle SRAM .bss (was uncached LPDDR4: saves ~12.5 Mt/512M!) */
static uint32_t          g_p6_ch_rd_cnt[8];    /* 1-cycle SRAM .bss (was uncached LPDDR4: saves ~12.5 Mt/512M!) */
static uint8_t           g_p6_slot_rd_ctx[512];/* 1-cycle SRAM .bss */
#define g_p6_slot_wr_dma      ((volatile uint8_t       *)(PIPE_STATE_V2_ADDR + 0x1C00u)) /* 512 B slot_id -> wr_dma slot */
static uint32_t          g_p6_rd_dma_t0[RD_CTX_MAX]; /* 64 x 4 B per-read-ctx DMA start tick in 1-cycle SRAM .bss */
#define g_p6_wr_dma           ((struct p6_wr_dma_slot  *)(PIPE_STATE_V2_ADDR + 0x1E80u)) /* 8 x 24 B concurrent Write HostDMA slots */
#define g_p6_wr_pipe          ((struct p6_wr_pipe      *)(PIPE_STATE_ADDR + 0x1800u))    /* 64 x 16 B = 1024 B [0x1800..0x1C00) */
#define g_p6_oz               ((struct p6_oz_ctx       *)(PIPE_STATE_ADDR + 0x2000u))    /* 16 x ~824 B [0x2000..0x6000) */
static volatile uint32_t g_p6_die_busy[8];
static volatile uint32_t g_p6_hs2_tx_cnt;
static volatile uint32_t g_p6_hs3_batch_tx;
static volatile uint32_t g_p6_rd_dma_cnt;
static volatile uint32_t g_p6_rd_hs1_cnt;
static volatile uint32_t g_p6_rd_dma_pages;
static volatile uint32_t g_p6_wr_dma_cnt;
static volatile uint32_t g_p6_rd_active;
static uint32_t          g_p6_rd_need_sub_bm[2];
static uint32_t          g_p6_rd_wait_dma_bm[2];
static uint32_t          g_p6_rd_free_ctx_bm[2];
static inline void bm64_set(uint32_t bm[2], uint32_t i) { bm[i >> 5] |= (1u << (i & 31u)); }
static inline void bm64_clr(uint32_t bm[2], uint32_t i) { bm[i >> 5] &= ~(1u << (i & 31u)); }
static inline uint32_t bm64_any(const uint32_t bm[2]) { return bm[0] | bm[1]; }
static uint32_t          g_nand_rd_cnt_sram;
static inline uint32_t bm64_ctz(const uint32_t bm[2]) { return bm[0] ? (uint32_t)__builtin_ctz(bm[0]) : (32u + (uint32_t)__builtin_ctz(bm[1])); }
static uint32_t          g_hs1_sq_prod;
static uint32_t          g_hs1_cq_cons;
static uint32_t          g_hs1_active;
static uint32_t          g_hs1_defer_for_wr;
static volatile uint32_t g_p6_rd_pending;
static volatile uint32_t g_p6_rd_retry_active;
static volatile uint32_t g_p6_rd_retry_cnt;
static volatile uint32_t g_p6_rd_retry_tag;
static volatile uint32_t g_p6_rd_retry_die;
static volatile uint8_t  g_p6_rd_retry_gen;
static volatile uint16_t g_p6_rd_retry_err;
#define RD_TRIM_STEPS 12u
static const int8_t g_retry_a[RD_TRIM_STEPS] = { -8, 10, -14, 16, -6, 6, -20, 22, -12, 10, -26, -16 };
static const int8_t g_retry_s[RD_TRIM_STEPS] = { -3,  5,  -5,  7, -2, 3,  -7,  8,   0,  0,  -9,   0 };
static uint8_t      g_rd_trim_cur[4096]; /* packed 4-bit active trim code per (die,wlg,sp): 0=base, 1..12=step */
static uint8_t      g_p6_rd_retry_cand;
__attribute__((noinline)) static uint8_t rd_trim_get(uint32_t k) {
    uint8_t b = g_rd_trim_cur[k >> 1];
    return (k & 1u) ? (uint8_t)(b >> 4) : (uint8_t)(b & 0xFu);
}
__attribute__((noinline)) static void rd_trim_set(uint32_t k, uint8_t v) {
    uint8_t b = g_rd_trim_cur[k >> 1];
    g_rd_trim_cur[k >> 1] = (k & 1u) ? (uint8_t)((b & 0x0Fu) | ((v & 0xFu) << 4))
                                     : (uint8_t)((b & 0xF0u) | (v & 0xFu));
}
__attribute__((noinline)) static uint8_t rd_trim_next_cand(uint8_t orig_trim, uint8_t attempt) {
    if (attempt >= RD_TRIM_STEPS) return 0xFFu;
    if (orig_trim == 0u) return (uint8_t)(attempt + 1u);
    if (attempt == 0u) return 0u;
    uint8_t c = attempt;
    if (c >= orig_trim) c++;
    return c;
}
static uint32_t          g_p6_rd_free_bm[14];
static uint32_t          g_p6_rd_active_ch_cnt;
static volatile uint32_t g_p6_wr_pending;
static volatile uint32_t g_p6_wr_slots_active;
struct p6_oz_pre {
    uint32_t acc_wl;
    uint8_t  acc_slot;
    uint8_t  acc_cnt;
    uint8_t  q_head;
    uint8_t  q_tail;
    uint32_t q_wl[8];
    uint8_t  q_slot[8];
};
static struct p6_oz_pre g_oz_pre[ZNS_OPEN_BUFS];
static uint32_t g_pre_free_bm[4];

static uint8_t pre_slot_alloc(void) {
    for (uint32_t w = 0u; w < 4u; w++) {
        uint32_t m = g_pre_free_bm[w];
        if (m != 0u) {
            uint32_t b = 0u;
            while (((m >> b) & 1u) == 0u) b++;
            g_pre_free_bm[w] = m & ~(1u << b);
            return (uint8_t)((w << 5) | b);
        }
    }
    return 0xFFu;
}
static void pre_slot_free_only(uint32_t slot) {
    if (slot < PRE_BID_SLOTS) g_pre_free_bm[slot >> 5] |= (1u << (slot & 31u));
}
static void pre_slot_free_with_bids(uint32_t slot) {
    if (slot >= PRE_BID_SLOTS) return;
    volatile uint16_t *pb = (volatile uint16_t *)(PRE_BID_TBL_ADDR + (slot << 7));
    for (uint32_t i = 0u; i < 64u; i++) {
        uint16_t bid = pb[i];
        if (bid < 2970u) {
            pb[i] = 0xFFFFu;
            __asm__ volatile ("st.di %0, [%1]" :: "r"((uint32_t)bid), "r"(0xa3040000u) : "memory");
        }
    }
    pre_slot_free_only(slot);
}
static void p6_oz_pre_reset(uint32_t bidx) {
    if (bidx >= ZNS_OPEN_BUFS) return;
    struct p6_oz_pre *pr = &g_oz_pre[bidx];
    if (pr->acc_slot < PRE_BID_SLOTS) pre_slot_free_with_bids(pr->acc_slot);
    pr->acc_slot = 0xFFu;
    pr->acc_wl   = 0xFFFFFFFFu;
    pr->acc_cnt  = 0u;
    while (pr->q_head != pr->q_tail) {
        uint8_t s = pr->q_slot[pr->q_head & 7u];
        pr->q_head++;
        if (s < PRE_BID_SLOTS) pre_slot_free_with_bids(s);
    }
}
static volatile uint32_t g_p6_er_busy;
static volatile uint32_t g_p6_er_in_flight;
static volatile uint32_t g_p6_er_z;
static volatile uint32_t g_p6_er_sb;
static volatile uint32_t g_p6_er_die;
static volatile uint32_t g_p6_er_oz;
static volatile uint32_t g_p6_er_err;
static volatile uint32_t g_p6_er_act_bm;
static uint8_t           g_p6_er_die_pl[8];
static uint8_t           g_p6_er_gen[8];
static uint8_t           g_p6_er_die_id[8];
static volatile uint32_t g_p6_wr_rr;
static volatile uint32_t g_p6_rd_rr;
static volatile uint32_t g_p6_in_pump;
static uint32_t          g_orig_staging_pool[4];
static uint32_t          g_orig_xfer_pool[4];
static uint32_t          g_dma_pool_expanded;
static volatile struct nand_req_ctx g_nand;
static volatile struct rz_ctx g_rz;
static volatile uint32_t g_wr_batch_cnt;
static volatile uint32_t g_wr_batch_idx;
static volatile uint32_t g_rd_batch_cnt;
static volatile uint32_t g_rd_batch_dma_idx;
static volatile uint32_t g_rd_pending;
static volatile uint32_t g_rd_n_slots;
static volatile uint32_t g_wr_pending;
static volatile uint32_t g_wr_wave_cnt;
static volatile uint32_t g_wr_zbuf_busy;
static volatile uint8_t  g_ipc_gen;
static volatile uint16_t g_open_buf_bmp;
static volatile uint16_t g_p6_oz_dirty_bm;
static volatile uint32_t g_active_zones;
static volatile uint32_t g_open_zones;
static volatile uint32_t g_nand_reply_msg;
static volatile uint32_t g_nand_reply_owned;
static volatile uint64_t g_rd_slba;
static volatile uint32_t g_rd_nlba;
static volatile uint32_t g_rd_off;
static volatile uint64_t g_wr_slba;
static volatile uint32_t g_wr_nlba;
static volatile uint32_t g_wr_off;
static volatile uint32_t g_io_head;
static volatile uint32_t g_io_tail;
static uint32_t          g_io_q_nonrd;
static uint32_t          g_io_cnt_sram;
static uint32_t          g_rd_cnt_sram;
static volatile uint32_t g_io_busy;
static volatile uint32_t g_cur_is_q2;
static volatile uint32_t g_cur_is_fua;
static volatile uint32_t g_cur_is_append;
static volatile uint32_t g_cur_win;
static volatile uint32_t g_t_nand_start;
static volatile uint32_t g_t_dma_start;
#define IO_Q_SIZE 1024u
#define g_io_q ((uint16_t *)IO_Q_ADDR)

static void zns_pump_queue(void);
static void zns_start_read_chunk(uint32_t slot_id);
static void zns_start_write_chunk(uint32_t slot_id);
static void zns_start_rz_chunk(uint32_t slot_id);
static void kick_next_nand_write(void);
static void kick_next_nand_finish(void);
void zns_q2_io_handler(uint32_t sqe_addr, uint32_t slot_id);
void zns_ipc294_set_msg(uint32_t msg);
void zns_ipc294_signal(uint32_t bit);

static inline void zns_complete_slot(uint32_t slot_id, uint32_t is_q2) {
    if (is_q2) {
        FW_COMPLETE_DMA_CQE(slot_id, 0);
    } else {
        _orig_post_cqe(slot_id, 0);
    }
}

static void zns_fail_slot_one(uint32_t slot_id, uint32_t is_q2, uint16_t nvme_sc) {
    uint32_t *sqe = (uint32_t *)(SQE_SRAM_BASE + (slot_id << 6));
    sqe[0x20 / 4] = 0u;
    ((volatile uint32_t *)CQE_DW1_ADDR)[slot_id] = 0u;
    *(uint16_t *)((uint8_t *)sqe + 0x24) = nvme_sc;
    *(uint8_t *)(ERR_LOG_BASE + slot_id * 0x14u + 0x10u) = 0u;
    zns_complete_slot(slot_id, is_q2);
}

static void zns_fail_active_slot(uint32_t slot_id, uint16_t nvme_sc) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    uint32_t op = g_nand.op;
    g_nand.op = NAND_OP_IDLE;
    g_nand.wr_flushing_active = 0u;
    mb->dbg_nand_op = NAND_OP_IDLE;
    if ((op == NAND_OP_WRITE || op == NAND_OP_LAZY_ERASE) && g_wr_batch_cnt > 0u) {
        uint32_t cnt = g_wr_batch_cnt;
        g_wr_batch_cnt = 0u;
        for (uint32_t b = 0; b < cnt; b++) {
            zns_fail_slot_one(g_wr_batch[b].slot_id, g_wr_batch[b].is_q2, nvme_sc);
        }
    } else if (op == NAND_OP_READ && g_rd_batch_cnt > 0u) {
        uint32_t cnt = g_rd_batch_cnt;
        g_rd_batch_cnt = 0u;
        for (uint32_t b = 0; b < cnt; b++) {
            zns_fail_slot_one(g_rd_batch[b].slot_id, g_rd_batch[b].is_q2, nvme_sc);
        }
    } else {
        zns_fail_slot_one(slot_id, g_cur_is_q2, nvme_sc);
    }
    g_io_busy = 0u;
    zns_pump_queue();
}

static inline void dcache_flush(void) {
    uint32_t ctrl;
    __asm__ volatile (
        "sr 1, [0x4b]\n"
        "1:\n"
        "lr %0, [0x48]\n"
        "and.f 0, %0, 0x100\n"
        "bne 1b\n"
        : "=&r"(ctrl) :: "memory"
    );
}

static inline void sync_icache_dcache(void) {
    uint32_t ctrl;
    __asm__ volatile (
        "sr 1, [0x4b]\n"
        "1:\n"
        "lr %0, [0x48]\n"
        "and.f 0, %0, 0x100\n"
        "bne 1b\n"
        "sr 0, [0x10]\n"
        "nop\nnop\nnop\n"
        : "=&r"(ctrl) :: "memory"
    );
}

static inline uint32_t mmio_read32(uint32_t addr) {
    uint32_t val;
    __asm__ volatile ("ld.di %0, [%1]" : "=r"(val) : "r"(addr) : "memory");
    return val;
}

static inline void mmio_write32(uint32_t addr, uint32_t val) {
    __asm__ volatile ("st.di %0, [%1]" :: "r"(val), "r"(addr) : "memory");
}
#define mmio_r(base, off) ({ uint32_t _v; __asm__ volatile ("ld.di %0, [%1, %2]" : "=r"(_v) : "r"((uint32_t)(base)), "i"(off) : "memory"); _v; })
#define mmio_w(base, off, val) do { __asm__ volatile ("st.di %0, [%1, %2]" :: "r"((uint32_t)(val)), "r"((uint32_t)(base)), "i"(off) : "memory"); } while (0)
static void mmio_zero(uint32_t addr, uint32_t len) {
    for (uint32_t off = 0u; off < len; off += 4u) mmio_write32(addr + off, 0u);
}

static void memzero(void *dst, uint32_t len) {
    uint32_t a = (uint32_t)dst;
    if ((a & 7u) == 0u && (len & 31u) == 0u) {
        uint64_t *p = (uint64_t *)dst;
        uint32_t n = len >> 3;
        for (uint32_t i = 0; i < n; i += 4u) {
            p[i] = 0ULL; p[i + 1u] = 0ULL; p[i + 2u] = 0ULL; p[i + 3u] = 0ULL;
        }
        return;
    }
    if ((a & 3u) == 0u && (len & 3u) == 0u) {
        FW_WORD_ZERO(a, len >> 2);
        return;
    }
    uint8_t *p = (uint8_t *)dst;
    for (uint32_t i = 0; i < len; i++) p[i] = 0;
}

static void memcopy(void *dst, const void *src, uint32_t len) {
    uint32_t da = (uint32_t)dst, sa = (uint32_t)src;
    if (((da | sa) & 7u) == 0u && (len & 31u) == 0u) {
        uint64_t *d = (uint64_t *)dst;
        const uint64_t *s = (const uint64_t *)src;
        uint32_t n = len >> 3;
        for (uint32_t i = 0; i < n; i += 4u) {
            uint64_t v0 = s[i], v1 = s[i + 1u], v2 = s[i + 2u], v3 = s[i + 3u];
            d[i] = v0; d[i + 1u] = v1; d[i + 2u] = v2; d[i + 3u] = v3;
        }
        return;
    }
    if (((da | sa) & 3u) == 0u && (len & 3u) == 0u) {
        FW_WORD_COPY(da, sa, len >> 2);
        return;
    }
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (uint32_t i = 0; i < len; i++) d[i] = s[i];
}

static inline uint32_t gfrc_lo(void) {
    return (uint32_t)FW_GET_GFRC();
}

static int hw_dma_copy_len(uint32_t dst, uint32_t src, uint32_t len, uint32_t slot_id) {
    uint32_t enc_src[2] = {0u, 0u};
    uint32_t enc_dst[2] = {0u, 0u};
    FW_DMA_ENCODE_ADDR((uint32_t)enc_src, src);
    FW_DMA_ENCODE_ADDR((uint32_t)enc_dst, dst);
    return FW_HW_MEM_DMA(enc_dst[0], enc_dst[1], 1u,
                         enc_src[0], enc_src[1], 1u,
                         len, 0u, slot_id) == 0x0Bu;
}

static int hw_dma_copy_4k(uint32_t dst, uint32_t src, uint32_t slot_id) {
    return hw_dma_copy_len(dst, src, 4096u, slot_id);
}

typedef void (*fn_void_0)(void);
struct hs0_dma_batch {
    volatile uint32_t done;
    volatile uint32_t err;
};
static uint16_t g_hs0_wr_bids[64];


static void hs0_dma_done_cb(uint32_t token, uint32_t cookie, uint32_t status) {
    (void)token;
    struct hs0_dma_batch *b = (struct hs0_dma_batch *)cookie;
    if (status != 0x0Bu) b->err = status;
    b->done++;
    __asm__ volatile ("dsync" ::: "memory");
}

static inline void hs0_dma_poll_if_needed(void) {
    ((fn_void_1)0x00006728u)(0u);
    ((void (*)(void))0x000065e0u)();
}

static __attribute__((noinline)) int hw_dma_submit_async_4k(uint32_t dst, uint32_t src, struct hs0_dma_batch *b,
                                         uint32_t *issued, uint32_t max_in_flight) {
    uint32_t enc_src[2] = { 0u, 0u };
    uint32_t enc_dst[2] = { 0u, 0u };
    FW_DMA_ENCODE_ADDR((uint32_t)enc_src, src);
    FW_DMA_ENCODE_ADDR((uint32_t)enc_dst, dst);
    while ((*issued - b->done) >= max_in_flight) {
        hs0_dma_poll_if_needed();
    }
    for (uint32_t spin = 0u; spin < 32768u; spin++) {
        uint32_t rc = FW_HW_MEM_DMA(enc_dst[0], enc_dst[1], 1u,
                                    enc_src[0], enc_src[1], 1u,
                                    4096u, (uint32_t)hs0_dma_done_cb, (uint32_t)b);
        if (rc < 8u) {
            (*issued)++;
            return 1;
        }
        hs0_dma_poll_if_needed();
    }
    return FW_HW_MEM_DMA(enc_dst[0], enc_dst[1], 1u, enc_src[0], enc_src[1], 1u, 4096u, 0u, 0u) == 0x0Bu;
}

static void fast_copy_to_host_4k(uint32_t dst, uint32_t src, uint32_t slot_id) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    uint32_t t0 = gfrc_lo();
    uint32_t mode = mb->copy_mode;
    if (mode == 2u) {
        if (dst < 0x40000000u) FW_DCACHE_INV_RANGE(dst, 4096u);
        if (hw_dma_copy_4k(dst, src, slot_id)) {
            mb->prof_copy_ticks += (gfrc_lo() - t0);
            return;
        }
    }
    if (src < 0x40000000u) {
        FW_DCACHE_INV_RANGE(src, 4096u);
    }
    if (mode == 1u) {
        FW_WORD_COPY(dst, src, 1024u);
    } else {
        memcopy((void *)dst, (const void *)src, 4096u);
    }
    FW_DCACHE_FLUSH_RANGE(dst, 4096u);
    mb->prof_copy_ticks += (gfrc_lo() - t0);
}

static void fast_zero_to_host_4k(uint32_t dst, uint32_t slot_id) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    uint32_t t0 = gfrc_lo();
    uint32_t mode = mb->copy_mode;
    if (mode == 2u) {
        FW_DCACHE_INV_RANGE(dst, 4096u);
        if (hw_dma_copy_4k(dst, ZERO_PAGE_ADDR, slot_id)) {
            mb->prof_copy_ticks += (gfrc_lo() - t0);
            return;
        }
    }
    if (mode == 1u) {
        FW_WORD_ZERO(dst, 1024u);
    } else {
        memzero((void *)dst, 4096u);
    }
    FW_DCACHE_FLUSH_RANGE(dst, 4096u);
    mb->prof_copy_ticks += (gfrc_lo() - t0);
}

static void fast_copy_from_host_4k(uint32_t dst, uint32_t src, uint32_t slot_id) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    uint32_t t0 = gfrc_lo();
    uint32_t mode = mb->copy_mode;
    if (mode == 2u) {
        if (hw_dma_copy_4k(dst, src, slot_id)) {
            mb->prof_copy_ticks += (gfrc_lo() - t0);
            return;
        }
    }
    if (src < 0x40000000u) {
        FW_DCACHE_INV_RANGE(src, 4096u);
    }
    if (mode == 1u) {
        FW_WORD_COPY(dst, src, 1024u);
    } else {
        memcopy((void *)dst, (const void *)src, 4096u);
    }
    mb->prof_copy_ticks += (gfrc_lo() - t0);
}

static inline uint32_t get_dma_win_pages(void) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    uint32_t w = mb->dma_win_pages;
    if (w < 2u) w = 2u;
    if (w > 32u) w = 32u;
    return w;
}

/* Active-zone 64 KiB QLC wordline buffer pool (16 slots matching MAR = MOR = 16) */
static void p6_init_oz_from_zt(uint32_t bidx, uint32_t z) {
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    struct p6_oz_ctx *oz  = &g_p6_oz[bidx];
    oz->z         = z;
    oz->alloc_wp  = zt[z].wp;
    oz->staged_wl = zt[z].foggy_end;
    oz->foggy_sub = zt[z].foggy_end;
    oz->fine_sub  = zt[z].fine_end;
    for (uint32_t bm = 0u; bm < 16u; bm++) { oz->foggy_done_bm[bm] = 0u; oz->fine_done_bm[bm] = 0u; }
    oz->err_st    = 0u;
    oz->in_flight = 0u;
    oz->cqe_head  = 0u;
    oz->cqe_tail  = 0u;
    g_p6_oz_dirty_bm |= (uint16_t)(1u << bidx);
    p6_oz_pre_reset(bidx);
}

static uint8_t alloc_zone_buf(uint32_t z) {
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    if (zt[z].buf_idx < ZNS_OPEN_BUFS) return zt[z].buf_idx;
    for (uint32_t i = 0; i < ZNS_OPEN_BUFS; i++) {
        if ((g_open_buf_bmp & (1u << i)) == 0u) {
            g_open_buf_bmp |= (uint16_t)(1u << i);
            zt[z].buf_idx   = (uint8_t)i;
            wbuf_clear(&zt[z]);
            zt[z].wbuf_wl   = 0u;
            p6_init_oz_from_zt(i, z);
            return (uint8_t)i;
        }
    }
    return 0xFFu;
}

static void free_zone_buf(uint32_t z) {
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    uint8_t idx = zt[z].buf_idx;
    if (idx < ZNS_OPEN_BUFS) {
        g_open_buf_bmp &= (uint16_t)~(1u << idx);
        g_p6_oz_dirty_bm &= (uint16_t)~(1u << idx);
        g_p6_oz[idx].z  = 0xFFFFFFFFu;
        p6_oz_pre_reset(idx);
    }
    zt[z].buf_idx   = 0xFFu;
    wbuf_clear(&zt[z]);
}

static void zone_leave_active_state(uint32_t z) {
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    uint8_t zs = zt[z].state;
    if (zs == ZS_IMP_OPEN || zs == ZS_EXP_OPEN) {
        if (g_open_zones > 0u) g_open_zones--;
        if (g_active_zones > 0u) g_active_zones--;
    } else if (zs == ZS_CLOSED) {
        if (g_active_zones > 0u) g_active_zones--;
    }
    free_zone_buf(z);
}

static void init_zones(void) {
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    uint16_t *emask = (uint16_t *)ZONE_ERASED_MASK_ADDR;
    g_open_buf_bmp = 0u;
    g_p6_oz_dirty_bm = 0u;
    g_active_zones = 0u;
    g_open_zones   = 0u;
    for (uint32_t z = 0; z < ZNS_NUM_ZONES; z++) {
        uint64_t zslba    = (uint64_t)z << ZNS_ZONE_SHIFT;
        zt[z].wp          = zslba;
        zt[z].written_end = zslba;
        zt[z].state       = ZS_EMPTY;
        zt[z].buf_idx     = 0xFFu;
        wbuf_clear(&zt[z]);
        zt[z].wbuf_wl     = 0u;
        zt[z].fine_end    = 0u;
        zt[z].foggy_end   = 0u;
        emask[z]          = 0u;
    }
}

static inline int is_qlc_2pass_npg(uint16_t npg) {
    /* Exact match to HS2 0x7618 (0x8000a55c): 4-page 2-pass Foggy-Fine interior vs 2-page single-pass edges */
    return (npg >= 8u && npg < 1400u) || (npg >= 1416u && npg < 2808u);
}

static inline uint32_t swl_to_wl96(uint32_t swl) {
    /* Exact floor(swl / 96) for all swl in 0..65535: max (swl>>5)=2047, 2047*0xAAAB < 2^32 */
    return ((swl >> 5) * 0xAAABu) >> 17;
}

static inline uint32_t swl_to_die96(uint32_t swl) {
    uint32_t wl = swl_to_wl96(swl);
    return swl - ((wl << 6) + (wl << 5)); /* swl % 96 in 0..95 */
}

static inline uint32_t swl_to_tier(uint32_t swl) {
    return swl_to_die96(swl) >> 3; /* 0..11 (each tier = 8 dies = 32 physical blocks) */
}

static inline uint16_t rel_wl_to_npg(uint32_t rel_wl) {
    return (uint16_t)(swl_to_wl96(rel_wl) << 2);
}

static uint32_t compute_fine_target(uint32_t fine_end, uint32_t foggy_end, int drain_all) {
    if (drain_all || foggy_end >= ZNS_ZONE_SWLS) return foggy_end;
    if (fine_end >= foggy_end) return fine_end;
    /* Preserve N48R Deck-0 -> Deck-1 barrier across all 96 dies (swl 33,792 = wl 352) */
    if (fine_end < ZNS_DECK1_SWL && foggy_end >= ZNS_DECK1_SWL) return ZNS_DECK1_SWL;
    /* Strict 4-WL Foggy lead per die across 96 dies = 384 super-WLs (96 MiB) */
    return (foggy_end > 384u) ? (foggy_end - 384u) : 0u;
}

/* Unified 256-die 96-Die Wide 4-Plane Independent-Block QLC mapper (Reads, Writes, Erases & Finish):
 *   Each 16 GiB zone spans 12 (ce, lun) groups x 8 channels = 96 dies via grp = (12*z + tier) & 31.
 *   Across 1,788 zones, all 256 dies balance uniformly (670..671 superblocks/die). */
static inline void zone_die_to_tuple(uint32_t z, uint32_t die_in_grp,
                                     uint16_t *ch, uint16_t *ce, uint16_t *lun) {
    uint32_t tier = die_in_grp >> 3;
    uint32_t grp  = (z * ZNS_ZONE_TIERS + tier) & 31u;
    *ch  = (uint16_t)(die_in_grp & 7u);
    *ce  = (uint16_t)(grp & 7u);
    *lun = (uint16_t)((grp >> 3) & 3u);
}

static void map_swl_to_mp4(uint32_t z, uint32_t swl_in_z, uint16_t *ch, uint16_t *ce,
                           uint16_t *lun, uint16_t sblks[4], uint16_t *npg) {
    uint32_t wl_on_die  = swl_to_wl96(swl_in_z);
    uint32_t die_in_grp = swl_in_z - ((wl_on_die << 6) + (wl_on_die << 5));
    zone_die_to_tuple(z, die_in_grp, ch, ce, lun);
    uint16_t *bmap = (uint16_t *)ZONE_BLK_MAP_ADDR;
    if (z < ZNS_NUM_ZONES) {
        uint32_t base = z * ZNS_BLKS_PER_ZONE + (die_in_grp << 2);
        sblks[0] = (uint16_t)(bmap[base + 0u] >> 2);
        sblks[1] = (uint16_t)(bmap[base + 1u] >> 2);
        sblks[2] = (uint16_t)(bmap[base + 2u] >> 2);
        sblks[3] = (uint16_t)(bmap[base + 3u] >> 2);
    } else {
        sblks[0] = sblks[1] = sblks[2] = sblks[3] = (uint16_t)(ZNS_BASE_BLK >> 2);
    }
    *npg = (uint16_t)(wl_on_die << 2);
}

struct zmap_cache_ent {
    uint32_t z;
    uint8_t  is_full;
    uint8_t  pad[3];
    uint64_t wend;
    uint16_t blks[ZNS_BLKS_PER_ZONE];
};
static struct zmap_cache_ent g_zmap_cache[8];
static void zmap_cache_invalidate_all(void) {
    for (uint32_t i = 0u; i < 8u; i++) g_zmap_cache[i].z = 0xFFFFFFFFu;
}
static __attribute__((noinline)) const struct zmap_cache_ent *zmap_cache_get_ent(uint32_t z) {
    uint32_t slot = z & 7u;
    struct zmap_cache_ent *e = &g_zmap_cache[slot];
    if (e->z != z) {
        const uint16_t *src = &((const uint16_t *)ZONE_BLK_MAP_ADDR)[z * ZNS_BLKS_PER_ZONE];
        for (uint32_t k = 0u; k < ZNS_BLKS_PER_ZONE; k++) e->blks[k] = src[k];
        const struct zone_state *zt = (const struct zone_state *)ZONE_TABLE_ADDR;
        e->is_full = (zt[z].state == ZS_FULL) ? 1u : 0u;
        e->wend    = zt[z].written_end;
        e->z       = z;
    }
    return e;
}
static void map_page_to_nand(uint32_t gpage, uint16_t *ch, uint16_t *ce,
                             uint16_t *lun, uint16_t *blk, uint16_t *npg) {
    uint32_t z          = gpage >> 20;                  /* 0..1787 (2^20 x 16 KiB = 16.00 GiB) */
    uint32_t p_in_z     = gpage & 0xFFFFFu;             /* 0..1,048,575 */
    uint32_t swl_in_z   = p_in_z >> 4;                  /* 0..65,535 (256 KiB 4-plane super-WLs) */
    uint32_t pl         = (p_in_z >> 2) & 3u;           /* 0..3 plane within super-WL */
    uint32_t pg_in_wl   = p_in_z & 3u;                  /* 0..3 subpage within 64 KiB WL */
    uint32_t wl_on_die  = swl_to_wl96(swl_in_z);        /* 0..682 (< 704) */
    uint32_t die_in_grp = swl_in_z - ((wl_on_die << 6) + (wl_on_die << 5)); /* 0..95 */
    zone_die_to_tuple(z, die_in_grp, ch, ce, lun);
    *blk = (z < ZNS_NUM_ZONES)
         ? zmap_cache_get_ent(z)->blks[(die_in_grp << 2) + pl]
         : (uint16_t)(ZNS_BASE_BLK + pl);
    *npg = (uint16_t)((wl_on_die << 2) | pg_in_wl);
}
static void zns_nand_ipc_done_cb(uint32_t reply_msg);

void zns_ipc294_set_msg(uint32_t msg) {
    volatile uint8_t *b = (volatile uint8_t *)msg;
    if (g_nand.op != NAND_OP_IDLE || g_p6_er_in_flight ||
        (b[4] == 0x5Au && b[5] == 0xA5u && (b[7] & 0x80u) != 0u)) {
        g_nand_reply_msg = msg;
        g_nand_reply_owned = 1u;
        return;
    }
    g_nand_reply_owned = 0u;
    *(volatile uint32_t *)0x428114c8u = msg;
}

void zns_ipc294_signal(uint32_t bit) {
    if (bit == 2u && g_nand_reply_owned) {
        uint32_t msg = g_nand_reply_msg;
        g_nand_reply_owned = 0u;
        zns_nand_ipc_done_cb(msg);
        return;
    }
    ((fn_void_2)0x00017f1cu)(0x8001e7d8u, bit);
}

static int send_nand_erase_ipc(uint16_t ch, uint16_t ce, uint16_t lun, uint16_t blk) {
    uint8_t *msg = (uint8_t *)FW_IPC_ALLOC(1);
    if (!msg) return -1;
    memzero(msg, 32);
    *(uint32_t *)(msg + 0) = 0xFFFFFFFFu;
    msg[4] = 7u; /* ERASE_DIRECT */
    uint16_t *p = (uint16_t *)(msg + 8);
    p[0] = ch; p[1] = ce; p[2] = lun;
    p[3] = blk; p[4] = blk; p[5] = 1u; p[6] = 0u; p[7] = 0u;
    FW_IPC_SEND(776u, (uint32_t)msg, 32u);
    return 0;
}

static int send_nand_erase_fast_ipc(uint16_t ch, uint16_t ce, uint16_t lun, uint16_t blk,
                                    uint8_t tag, uint8_t gen) {
    uint8_t *msg = (uint8_t *)FW_IPC_ALLOC(1);
    if (!msg) return -1;
    memzero(msg, 32);
    *(uint32_t *)(msg + 0) = 0xFFFFFFFFu;
    msg[4] = 8u;    /* routed through HS2 fast table */
    msg[5] = 0xABu; /* parallel multi-die fast erase -> HS2_RING_BASE */
    msg[6] = tag;
    msg[7] = gen;
    uint16_t *p = (uint16_t *)(msg + 8);
    p[0] = ch; p[1] = ce; p[2] = lun; p[3] = blk; p[4] = 1u; /* QLC block erase */
    FW_IPC_SEND(776u, (uint32_t)msg, 32u);
    g_p6_hs2_tx_cnt++;
    return 0;
}

static int send_nand_read_fast_ipc(uint16_t ch, uint16_t ce, uint16_t lun, uint16_t blk,
                                   uint16_t npg, uint8_t tag, uint8_t gen, uint8_t use_retry) {
    uint8_t *msg = (uint8_t *)FW_IPC_ALLOC(1);
    if (!msg) return -1;
    memzero(msg, 32);
    *(uint32_t *)(msg + 0) = 0xFFFFFFFFu;
    msg[4] = 9u;
    msg[5] = use_retry ? 0xA8u : 0xA5u; /* 0xA5 = r5=0 hard read, 0xA8 = r5=1 bounded EM1 retry */
    msg[6] = tag;
    msg[7] = gen;
    uint16_t *p = (uint16_t *)(msg + 8);
    p[0] = ch; p[1] = ce; p[2] = lun; p[3] = blk; p[4] = npg;
    p[5] = 0x000Fu; /* all 4 codewords */
    p[6] = 0x0008u; /* bit 3 = 1 -> 2,816-page QLC read (HS3 0xde58) */
    p[7] = 0u;
    FW_IPC_SEND(1030u, (uint32_t)msg, 32u);
    return 0;
}

static __attribute__((noinline)) void send_nand_read_batch_ipc(void) {
    uint32_t hrb = HS3_RING_BASE;
    __asm__ volatile ("dmb 3" ::: "memory");
    g_p6_hs3_batch_tx++;
    mmio_w(hrb, 20, g_p6_hs3_batch_tx);
    __asm__ volatile ("dmb 3" ::: "memory");
    if (mmio_r(hrb, 24) == 0u) {
        uint8_t *msg = (uint8_t *)FW_IPC_ALLOC(1);
        if (!msg) return;
        memzero(msg, 32);
        *(uint32_t *)(msg + 0) = 0xFFFFFFFFu;
        msg[4] = 9u;
        msg[5] = 0xA7u; /* coalesced doorbell: HS3 drains all batch_rx..batch_tx slots! */
        mmio_w(hrb, 24, 1u);
        __asm__ volatile ("dmb 3" ::: "memory");
        FW_IPC_SEND(1030u, (uint32_t)msg, 32u);
    }
}

static int send_nand_read_slc_ipc(uint16_t ch, uint16_t ce, uint16_t lun, uint16_t blk,
                                  uint16_t npg, uint8_t tag, uint8_t gen) {
    uint8_t *msg = (uint8_t *)FW_IPC_ALLOC(1);
    if (!msg) return -1;
    memzero(msg, 32);
    *(uint32_t *)(msg + 0) = 0xFFFFFFFFu;
    msg[4] = 9u;
    msg[5] = 0xA5u;
    msg[6] = tag;
    msg[7] = gen;
    uint16_t *p = (uint16_t *)(msg + 8);
    p[0] = ch; p[1] = ce; p[2] = lun; p[3] = blk; p[4] = npg;
    p[5] = 0x000Fu;
    p[6] = 0x0000u; /* bit 3 clear => 704-page SLC read (HS3 0xda78, never retires blocks!) */
    p[7] = 0u;
    FW_IPC_SEND(1030u, (uint32_t)msg, 32u);
    return 0;
}

/* Sends ONE IPC 776 (magic=0xA8 Fine/Edge bit18=0, or 0xA9 Foggy Pass-1 bit18=1) for a 256 KiB 4-plane super-WL */
static uint8_t g_hs2_clean_active;
static int send_nand_write_mp4_pre_ipc(uint16_t ch, uint16_t ce, uint16_t lun, const uint16_t sblks[4],
                                       uint16_t npg_base, uint32_t dram_buf_256k, uint8_t tag,
                                       uint8_t gen, uint8_t is_foggy, uint16_t pre_slot) {
    uint8_t *msg = (uint8_t *)FW_IPC_ALLOC(1);
    if (!msg) return -1;
    memzero(msg, 32);
    *(uint32_t *)(msg + 0) = 0xFFFFFFFFu;
    msg[4] = 8u;
    msg[5] = is_foggy ? 0xA9u : 0xA8u;
    msg[6] = tag;
    msg[7] = gen;
    uint16_t *p = (uint16_t *)(msg + 8);
    p[0] = (pre_slot < PRE_BID_SLOTS) ? (uint16_t)((ch & 0xFFu) | 0x8000u | ((pre_slot & 0x7Fu) << 8)) : ch;
    p[1] = ce; p[2] = lun; p[3] = npg_base;
    p[4] = sblks[0]; p[5] = sblks[1]; p[6] = sblks[2]; p[7] = sblks[3];
    *(uint32_t *)(msg + 24) = dram_buf_256k;
    g_hs2_clean_active = 1u;
    FW_IPC_SEND(776u, (uint32_t)msg, 32u);
    g_p6_hs2_tx_cnt++;
    return 0;
}
static int send_nand_write_mp4_ipc(uint16_t ch, uint16_t ce, uint16_t lun, const uint16_t sblks[4],
                                   uint16_t npg_base, uint32_t dram_buf_256k, uint8_t tag,
                                   uint8_t gen, uint8_t is_foggy) {
    return send_nand_write_mp4_pre_ipc(ch, ce, lun, sblks, npg_base, dram_buf_256k, tag, gen, is_foggy, 0xFFFFu);
}

/* Exact N48R QLC wordline group (0..7) boundaries verified from HS2 DCCM 0x8000810c */
__attribute__((noinline)) static uint16_t npg_to_wlg(uint16_t npg) {
    if (npg <= 87u)   return 0u;
    if (npg <= 695u)  return 1u;
    if (npg <= 1303u) return 2u;
    if (npg <= 1407u) return 3u;
    if (npg <= 1463u) return 4u;
    if (npg <= 1783u) return 5u;
    if (npg <= 2615u) return 6u;
    return 7u;
}
__attribute__((noinline)) static uint32_t rd_trim_key_npg(uint32_t die, uint16_t npg) {
    return ((die & 0xFFu) << 5) | (((uint32_t)npg_to_wlg(npg) & 7u) << 2) | ((uint32_t)npg & 3u);
}

static int send_hs2_trim_ipc(uint16_t ch, uint16_t ce, uint16_t lun, uint16_t wlg,
                             uint16_t subpage, int16_t a_off, int16_t slope_x2, uint8_t gen) {
    uint8_t *msg = (uint8_t *)FW_IPC_ALLOC(1);
    if (!msg) return -1;
    memzero(msg, 32);
    *(uint32_t *)(msg + 0) = 0xFFFFFFFFu;
    msg[4] = 8u;
    msg[5] = 0xAAu;
    msg[6] = HS2_TRIM_TAG;
    msg[7] = gen;
    uint16_t *p = (uint16_t *)(msg + 8);
    p[0] = ch; p[1] = ce; p[2] = lun;
    p[3] = wlg; p[4] = subpage;
    p[5] = (uint16_t)a_off;
    p[6] = (uint16_t)slope_x2;
    FW_IPC_SEND(776u, (uint32_t)msg, 32u);
    g_p6_hs2_tx_cnt++;
    return 0;
}
static int send_nand_write_slc_ipc(uint16_t ch, uint16_t ce, uint16_t lun, uint16_t blk,
                                   uint16_t npg, uint32_t dram_buf_16k, uint8_t tag, uint8_t gen) {
    uint8_t *msg = (uint8_t *)FW_IPC_ALLOC(1);
    if (!msg) return -1;
    memzero(msg, 32);
    *(uint32_t *)(msg + 0) = 0xFFFFFFFFu;
    msg[4] = 8u;
    msg[5] = 0xA5u; /* HS2_SUBMIT_SLC_WRITE (0x11f90), single 16 KiB SLC page */
    msg[6] = tag;
    msg[7] = gen;
    uint16_t *p = (uint16_t *)(msg + 8);
    p[0] = ch; p[1] = ce; p[2] = lun; p[3] = blk; p[4] = npg;
    *(uint32_t *)(msg + 24) = dram_buf_16k;
    FW_IPC_SEND(776u, (uint32_t)msg, 32u);
    g_p6_hs2_tx_cnt++;
    return 0;
}
static int send_nand_erase_mp4_ipc(uint16_t ch, uint16_t ce, uint16_t lun, uint16_t sblk,
                                   uint8_t is_qlc, uint8_t tag, uint8_t gen) {
    uint8_t *msg = (uint8_t *)FW_IPC_ALLOC(1);
    if (!msg) return -1;
    memzero(msg, 32);
    *(uint32_t *)(msg + 0) = 0xFFFFFFFFu;
    msg[4] = 8u;
    msg[5] = 0xAEu; /* 4-plane erase (excl=0) */
    msg[6] = tag;
    msg[7] = gen;
    uint16_t *p = (uint16_t *)(msg + 8);
    p[0] = ch; p[1] = ce; p[2] = lun; p[3] = sblk; p[4] = is_qlc ? 1u : 0u;
    FW_IPC_SEND(776u, (uint32_t)msg, 32u);
    g_p6_hs2_tx_cnt++;
    return 0;
}

static int hs2_batch_push(uint8_t magic, uint8_t tag, uint8_t gen, uint8_t pre_slot,
                          uint16_t ch, uint16_t ce, uint16_t lun, uint16_t npg,
                          const uint16_t sblks[4], uint32_t dram_buf) {
    uint32_t br   = HS2_BATCH_RING_BASE;
    uint32_t head = mmio_r(br, 0u);
    uint32_t tail = mmio_r(br, 4u);
    if ((uint32_t)(tail - head) >= 120u) return -1;
    uint32_t ent  = br + 64u + (tail & HS2_BATCH_RING_MASK) * 20u;
    mmio_w(ent, 0u,  (uint32_t)magic | ((uint32_t)tag << 8) | ((uint32_t)gen << 16) | ((uint32_t)pre_slot << 24));
    mmio_w(ent, 4u,  ((uint32_t)ch & 7u) | (((uint32_t)ce & 7u) << 4) | (((uint32_t)lun & 3u) << 8) | ((uint32_t)npg << 16));
    mmio_w(ent, 8u,  (uint32_t)sblks[0] | ((uint32_t)sblks[1] << 16));
    mmio_w(ent, 12u, (uint32_t)sblks[2] | ((uint32_t)sblks[3] << 16));
    mmio_w(ent, 16u, dram_buf);
    __asm__ volatile ("dsync" ::: "memory");
    mmio_w(br, 4u, tail + 1u);
    g_hs2_clean_active = 1u;
    return 0;
}

static void hs2_batch_ring_doorbell(void) {
    uint32_t br = HS2_BATCH_RING_BASE;
    __asm__ volatile ("dsync" ::: "memory");
    if (mmio_r(br, 8u) == 0u) {
        mmio_w(br, 8u, 1u);
        __asm__ volatile ("dsync" ::: "memory");
        uint8_t *msg = (uint8_t *)FW_IPC_ALLOC(1);
        if (msg) {
            memzero(msg, 32);
            *(uint32_t *)(msg + 0) = 0xFFFFFFFFu;
            msg[4] = 8u;
            msg[5] = 0xAFu;
            FW_IPC_SEND(776u, (uint32_t)msg, 32u);
        } else {
            mmio_w(br, 8u, 0u);
        }
    }
}

static inline void wal_dirty_set(uint32_t z) {
    if (z < ZNS_NUM_ZONES) {
        ((volatile uint32_t *)WAL_DIRTY_BMP_ADDR)[z >> 5] |= (1u << (z & 31u));
    }
}

static uint32_t wal_crc32(const uint8_t *data, uint32_t len) {
    static const uint32_t tbl[16] = {
        0x00000000u, 0x1DB71064u, 0x3B6E20C8u, 0x26D930ACu,
        0x76DC4190u, 0x6B6B51F4u, 0x4DB26158u, 0x5005713Cu,
        0xEDB88320u, 0xF00F9344u, 0xD6D6A3E8u, 0xCB61B38Cu,
        0x9B64C2B0u, 0x86D3D2D4u, 0xA00AE278u, 0xBDBDF21Cu
    };
    uint32_t c = 0xFFFFFFFFu;
    for (uint32_t i = 0u; i < len; i++) {
        c ^= (uint32_t)data[i];
        c = (c >> 4) ^ tbl[c & 0xFu];
        c = (c >> 4) ^ tbl[c & 0xFu];
    }
    return c ^ 0xFFFFFFFFu;
}

static inline void wal_slot_to_nand(const volatile struct wal_cfg *wcfg, uint32_t bank, uint32_t slot,
                                    uint16_t *ch, uint16_t *blk, uint16_t *npg) {
    uint32_t c      = slot & 7u;
    uint32_t per_ch = slot >> 3;
    uint32_t bi     = 0u;
    while (per_ch >= 704u) {
        per_ch -= 704u;
        bi++;
    }
    *ch  = (uint16_t)c;
    *blk = wcfg->bank_blks[bank & 1u][c][bi];
    *npg = (uint16_t)per_ch;
}

static inline void pool_mark_dirty(uint16_t bid) {
    if (g_hs2_clean_active && bid < 3072u) {
        __asm__ volatile ("stb.di %0, [%1]" :: "r"(0u), "r"(HS2_CLEAN_FLAG_ADDR + (uint32_t)bid) : "memory");
    }
}

static void wal_step(void);
static int  wal_commit_start(uint32_t slot_id, uint32_t is_q2, int force_ckpt);

static void send_core_unhook_ipc(uint32_t ipc_id, uint8_t sub_op) {
    uint8_t *msg = (uint8_t *)FW_IPC_ALLOC(1);
    if (!msg) return;
    memzero(msg, 32);
    *(uint32_t *)(msg + 0) = 0xFFFFFFFFu;
    msg[4] = sub_op;
    msg[5] = 0xFEu;
    FW_IPC_SEND(ipc_id, (uint32_t)msg, 32u);
}

static void scrub_pool_meta(uint32_t buf_base) {
    /* Zero 768-byte (+0x1000..+0x12ff) pool metadata in ONE HW-DMA burst (~0.5us vs 192 uncached st.di!) */
    if (hw_dma_copy_len(buf_base + 0x1000u, ZERO_PAGE_ADDR, 0x300u, 0u)) return;
    memzero((void *)(buf_base + 0x1000u), 0x300u);
    FW_DCACHE_FLUSH_RANGE(buf_base + 0x1000u, 0x300u);
}

static void zns_read_chunk_done_cb(uint32_t unused_r0, uint32_t slot_id);

static void zns_finish_rd_batch_step(void) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    while (g_rd_batch_dma_idx < g_rd_batch_cnt) {
        uint32_t idx = g_rd_batch_dma_idx;
        struct rd_batch_item *it = &g_rd_batch[idx];
        if (it->err_st != 0u) {
            zns_fail_slot_one(it->slot_id, it->is_q2, NVME_SC_UNRECOVERED_READ);
            g_rd_batch_dma_idx++;
            continue;
        }
        if (mb->nand_mode && g_rd_nlba <= g_cur_win) {
            /* Deferred single-slot HostDMA alloc (<= 33 of 64 shared nodes -> never starves Admin C1!) */
            uint32_t nbytes = it->nlb << 12;
            uint32_t apgs   = (it->nlb < 2u) ? 2u : it->nlb;
            uint32_t *sqe   = (uint32_t *)(SQE_SRAM_BASE + ((uint32_t)it->slot_id << 6));
            sqe[0x28 / 4]   = nbytes;
            if (!FW_HOST_DMA_ALLOC(it->slot_id, apgs << 12, nbytes)) {
                zns_fail_slot_one(it->slot_id, it->is_q2, NVME_SC_INTERNAL_ERROR);
                g_rd_batch_dma_idx++;
                continue;
            }
            for (uint32_t i = 0; i < it->nlb; i++) {
                uint32_t dst = FW_HOST_DMA_GETBUF(it->slot_id, i);
                uint32_t src = RD_STAGE_BUF_BASE + (((uint32_t)it->buf_lba_off + i) << 12);
                fast_copy_to_host_4k(dst, src, it->slot_id);
            }
        }
        g_t_dma_start = gfrc_lo();
        FW_REG_DMA_CB((uint32_t)zns_read_chunk_done_cb, it->slot_id);
        FW_HOST_DMA_XFER(it->slot_id, (g_rd_batch_cnt == 1u && g_rd_nlba > g_cur_win) ? g_rd_off : 0u);
        return;
    }
    g_rd_batch_cnt     = 0u;
    g_rd_batch_dma_idx = 0u;
    g_io_busy          = 0u;
    zns_pump_queue();
}

static void zns_read_chunk_done_cb(uint32_t unused_r0, uint32_t slot_id) {
    (void)unused_r0;
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    mb->prof_dma_ticks += (gfrc_lo() - g_t_dma_start);
    if (mb->nand_mode && g_rd_nlba <= g_cur_win && g_rd_batch_cnt > 0u) {
        uint32_t idx = g_rd_batch_dma_idx;
        struct rd_batch_item *it = &g_rd_batch[idx];
        for (uint32_t i = 0; i < it->nlb; i++) {
            scrub_pool_meta(FW_HOST_DMA_GETBUF(slot_id, i));
        }
        smart_add_rd_lbas(it->nlb);
        zns_complete_slot(slot_id, it->is_q2);
        g_rd_batch_dma_idx = idx + 1u;
        zns_finish_rd_batch_step();
        return;
    }
    uint32_t rem   = g_rd_nlba - g_rd_off;
    uint32_t win   = g_cur_win;
    uint32_t chunk = (rem > win) ? win : rem;
    for (uint32_t i = 0; i < chunk; i++) {
        scrub_pool_meta(FW_HOST_DMA_GETBUF(slot_id, i));
    }
    g_rd_off += chunk;
    if (g_rd_off < g_rd_nlba) {
        zns_start_read_chunk(slot_id);
        return;
    }
    g_rd_batch_cnt = 0u;
    smart_add_rd_lbas(g_rd_nlba);
    zns_complete_slot(slot_id, g_cur_is_q2);
    g_io_busy = 0u;
    zns_pump_queue();
}

static void kick_next_nand_read(void) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    mb->dbg_nand_op = g_nand.op;
    mb->dbg_rd_off  = g_rd_off;

    g_rd_pending = 0u;
    g_rd_n_slots = 0u;
    uint32_t staged = (g_rd_nlba <= g_cur_win) ? 1u : 0u;
    uint32_t bcnt   = (staged && g_rd_batch_cnt > 0u) ? g_rd_batch_cnt : 1u;
    uint32_t tot_lbas = 0u;
    for (uint32_t b = 0; b < bcnt; b++) {
        uint64_t b_slba = staged ? g_rd_batch[b].slba : g_nand.slba;
        uint32_t b_nlb  = staged ? g_rd_batch[b].nlb  : g_nand.nlba_total;
        uint32_t b_slot = staged ? g_rd_batch[b].slot_id : g_nand.slot_id;
        uint32_t b_off  = staged ? (uint32_t)g_rd_batch[b].buf_lba_off : 0u;
        tot_lbas += b_nlb;
        for (uint32_t i = 0; i < b_nlb; i++) {
            uint64_t cur_lba = b_slba + (uint64_t)i;
            uint32_t gpage   = (uint32_t)(cur_lba >> 2);
            uint32_t cw      = (uint32_t)(cur_lba & 3u);
            uint32_t z       = (uint32_t)(cur_lba >> ZNS_ZONE_SHIFT);
            uint32_t cur_wl  = (uint32_t)(cur_lba >> 6);
            uint32_t wl_lba  = (uint32_t)(cur_lba & 63u);

            if (z >= ZNS_NUM_ZONES || cur_lba >= zt[z].written_end) {
                uint32_t dst = staged ? (RD_STAGE_BUF_BASE + ((b_off + i) << 12)) : FW_HOST_DMA_GETBUF(b_slot, i);
                fast_zero_to_host_4k(dst, b_slot);
                continue;
            }
            uint32_t rel_wl = (uint32_t)((cur_lba & (uint64_t)ZNS_ZONE_MASK) >> 6);
            if (zt[z].buf_idx < ZNS_OPEN_BUFS &&
                ((rel_wl >= zt[z].fine_end && rel_wl < zt[z].foggy_end) ||
                 (wbuf_any(&zt[z]) && zt[z].wbuf_wl == cur_wl && wbuf_test(&zt[z], wl_lba)))) {
                uint32_t dst = staged ? (RD_STAGE_BUF_BASE + ((b_off + i) << 12)) : FW_HOST_DMA_GETBUF(b_slot, i);
                fast_copy_to_host_4k(dst, FOGGY_BUF(zt[z].buf_idx, rel_wl) + (wl_lba << 12), b_slot);
                continue;
            }
            uint32_t found = RD_PIPE_MAX;
            for (uint32_t t = 0; t < g_rd_n_slots; t++) {
                if (g_rd_pipe[t].gpage == gpage && g_rd_pipe[t].n_lbas < 4u) {
                    found = t;
                    break;
                }
            }
            if (found < RD_PIPE_MAX) {
                uint32_t idx = g_rd_pipe[found].n_lbas;
                g_rd_pipe[found].bidx[idx]    = (uint8_t)b;
                g_rd_pipe[found].dma_idx[idx] = (uint8_t)i;
                g_rd_pipe[found].cw[idx]      = (uint8_t)cw;
                g_rd_pipe[found].n_lbas       = (uint8_t)(idx + 1u);
            } else if (g_rd_n_slots < RD_PIPE_MAX) {
                uint32_t t = g_rd_n_slots++;
                g_ipc_gen++;
                g_rd_pipe[t].active     = 1u;
                g_rd_pipe[t].gen        = g_ipc_gen;
                g_rd_pipe[t].n_lbas     = 1u;
                g_rd_pipe[t].retry_st   = 0u;
                g_rd_pipe[t].gpage      = gpage;
                g_rd_pipe[t].bidx[0]    = (uint8_t)b;
                g_rd_pipe[t].dma_idx[0] = (uint8_t)i;
                g_rd_pipe[t].cw[0]      = (uint8_t)cw;
            }
        }
    }
    g_nand.lba_done = tot_lbas;
    if (g_rd_n_slots > 0u) {
        g_t_nand_start = gfrc_lo();
        for (uint32_t t = 0; t < g_rd_n_slots; t++) {
            uint16_t ch, ce, lun, blk, npg;
            map_page_to_nand(g_rd_pipe[t].gpage, &ch, &ce, &lun, &blk, &npg);
            mb->nand_rd_cnt++;
            if (send_nand_read_fast_ipc(ch, ce, lun, blk, npg, (uint8_t)t, g_rd_pipe[t].gen, 0u) == 0) {
                g_rd_pending++;
            } else {
                g_rd_pipe[t].active = 0u;
                if (g_nand.err_st == 0u) g_nand.err_st = 0xFFFEu;
                for (uint32_t k = 0; k < g_rd_pipe[t].n_lbas; k++) {
                    uint32_t bi = g_rd_pipe[t].bidx[k];
                    if (bi < g_rd_batch_cnt && g_rd_batch[bi].err_st == 0u) g_rd_batch[bi].err_st = 0xFFFEu;
                }
            }
        }
        if (g_rd_pending > 0u) return;
        zns_fail_active_slot(g_nand.slot_id, NVME_SC_INTERNAL_ERROR);
        return;
    }

    g_nand.op = NAND_OP_IDLE;
    mb->dbg_nand_op = NAND_OP_IDLE;
    g_rd_batch_dma_idx = 0u;
    zns_finish_rd_batch_step();
}

/* Lazy per-sub_blk erase across all 32 physical blocks (8 dies x 4 planes) of (erase_z, erase_sb) */
static void kick_next_lazy_erase(void) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    uint16_t *emask = (uint16_t *)ZONE_ERASED_MASK_ADDR;
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;

    if (g_nand.erase_die < g_nand.erase_die_end) {
        uint32_t z   = g_nand.erase_z;
        uint32_t sb  = g_nand.erase_sb;
        uint32_t idx = g_nand.erase_die++;
        uint16_t ch, ce, lun;
        zone_die_to_tuple(z, (sb << 3) | (idx >> 2), &ch, &ce, &lun);
        uint16_t *bmap = (uint16_t *)ZONE_BLK_MAP_ADDR;
        uint16_t blk = bmap[z * ZNS_BLKS_PER_ZONE + sb * ZNS_SB_BLKS + idx];
        mb->nand_er_cnt++;
        if (send_nand_erase_ipc(ch, ce, lun, blk) != 0) {
            zns_fail_active_slot(g_nand.slot_id, NVME_SC_INTERNAL_ERROR);
        }
        return;
    }

    uint32_t z = g_nand.erase_z;
    if (g_nand.zone_err != 0u) {
        if (z < ZNS_NUM_ZONES) {
            zone_leave_active_state(z);
            zt[z].state       = ZS_OFFLINE;
            zt[z].written_end = (uint64_t)z << ZNS_ZONE_SHIFT;
        }
        zns_fail_active_slot(g_nand.slot_id, NVME_SC_WRITE_FAULT);
        return;
    }

    if (z < ZNS_NUM_ZONES) {
        emask[z] |= (uint16_t)(1u << g_nand.erase_sb);
    }
    if (g_nand.erase_for_finish) {
        g_nand.erase_for_finish = 0u;
        g_nand.op = NAND_OP_FINISH;
        mb->dbg_nand_op = NAND_OP_FINISH;
        kick_next_nand_finish();
        return;
    }
    g_nand.op = NAND_OP_WRITE;
    mb->dbg_nand_op = NAND_OP_WRITE;
    kick_next_nand_write();
}

static inline uint32_t get_wr_pipe_cap(void) {
    uint32_t c = *(volatile uint32_t *)(BATCH_STATS_ADDR + 24u);
    if (c == 0u) c = 77u; /* default: 77 concurrent 4-plane super-WLs = 308 subpages (max 320 hardware req_ids!) */
    if (c > P6_WR_WL_PIPE_MAX) c = P6_WR_WL_PIPE_MAX;
    return c;
}

static inline uint32_t get_rd_pipe_cap(void) {
    uint32_t c = *(volatile uint32_t *)(BATCH_STATS_ADDR + 28u);
    if (c == 0u) c = 384u; /* default: 384 concurrent 16 KiB QLC pages across 8 ch (6.0+ GB/s!) */
    if (c > 416u) c = 416u; /* strict cap below HS3 488 req_id ceiling */
    return c;
}

/* Advances fine_end past single-pass edge WLs and submits up to get_wr_pipe_cap()
 * parallel Pass-2 FINE (bit18=0) QLC WLs from FOGGY_BUF(bidx, w). Returns 1 if wave launched. */
static int submit_fine_drain_wave(uint32_t z, uint32_t target) {
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    while (zt[z].fine_end < target && !is_qlc_2pass_npg(rel_wl_to_npg(zt[z].fine_end))) {
        zt[z].fine_end++;
    }
    if (zt[z].fine_end >= target) return 0;

    uint8_t bidx = zt[z].buf_idx;
    if (bidx >= ZNS_OPEN_BUFS) return 0;

    g_wr_pending           = 0u;
    g_wr_wave_cnt          = 0u;
    g_nand.wr_wave_is_fine = 1u;
    g_nand.wr_wave_z       = z;
    uint32_t w0   = zt[z].fine_end;
    uint32_t wcap = get_wr_pipe_cap();
    if (wcap > 8u) wcap = 8u; /* 1 Fine super-WL per physical die inside a single zone's 8-die superblock */
    uint32_t cnt  = 0u;
    while (w0 + cnt < target && cnt < wcap) {
        if (!is_qlc_2pass_npg(rel_wl_to_npg(w0 + cnt))) break;
        cnt++;
    }
    if (cnt == 0u) return 0;
    for (uint32_t i = 0u; i < cnt; i++) {
        uint32_t w   = w0 + i;
        uint32_t tag = i;
        uint16_t ch, ce, lun, npg, sblks[4];
        map_swl_to_mp4(z, w, &ch, &ce, &lun, sblks, &npg);
        g_ipc_gen++;
        g_wr_pipe[tag].active      = 1u;
        g_wr_pipe[tag].gen         = g_ipc_gen;
        g_wr_pipe[tag].clears_wbuf = 0u;
        g_wr_pipe[tag].z           = z;
        g_wr_pipe[tag].wl          = (z << 14) | w;
        mb->nand_wr_cnt += 16u;
        if (g_wr_pending == 0u) g_t_nand_start = gfrc_lo();
        if (send_nand_write_mp4_ipc(ch, ce, lun, sblks, npg,
                                    FOGGY_BUF(bidx, w), (uint8_t)tag, g_ipc_gen, 0u) == 0) {
            g_wr_pending++;
            g_wr_wave_cnt += 16u;
        } else {
            g_wr_pipe[tag].active = 0u;
            if (g_nand.err_st == 0u) g_nand.err_st = 0xFFFEu;
            break;
        }
    }
    g_nand.wr_wave_next_end = w0 + cnt;
    return (g_wr_pending > 0u) ? 1 : 0;
}

/* Schedules up to 8 concurrent 64 KiB QLC wordlines across all 8 channels with automatic
 * Micron N48R 2-Pass Foggy (bit18=1) -> neighbor Foggy -> Fine (bit18=0) sequencing! */
static void kick_next_nand_write(void) {
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    uint16_t *emask = (uint16_t *)ZONE_ERASED_MASK_ADDR;

    uint32_t z = (uint32_t)(g_wr_slba >> ZNS_ZONE_SHIFT);
    if (z >= ZNS_NUM_ZONES) {
        zns_fail_active_slot(g_nand.slot_id, NVME_SC_LBA_RANGE);
        return;
    }

    /* Guarantee every sub_blk touched by this Write is freshly erased before programming */
    if (g_nand.lba_done < g_wr_nlba) {
        uint32_t swl0 = (uint32_t)(((g_wr_slba + (uint64_t)g_nand.lba_done) & (uint64_t)ZNS_ZONE_MASK) >> 6);
        uint32_t swl1 = (uint32_t)(((g_wr_slba + (uint64_t)g_wr_nlba - 1u) & (uint64_t)ZNS_ZONE_MASK) >> 6);
        uint16_t need_tiers = 0u;
        if (swl1 - swl0 >= ZNS_ZONE_DIES) {
            need_tiers = 0x0FFFu;
        } else {
            for (uint32_t w = swl0; w <= swl1; w++) need_tiers |= (uint16_t)(1u << swl_to_tier(w));
        }
        for (uint32_t sb = 0u; sb < ZNS_ZONE_TIERS; sb++) {
            if ((need_tiers & (1u << sb)) != 0u && (emask[z] & (1u << sb)) == 0u) {
                g_nand.op               = NAND_OP_LAZY_ERASE;
                g_nand.erase_z          = z;
                g_nand.erase_sb         = sb;
                g_nand.erase_die        = 0u;
                g_nand.erase_die_end    = ZNS_SB_BLKS;
                g_nand.erase_for_finish = 0u;
                g_nand.zone_err         = 0u;
                mb->dbg_nand_op         = NAND_OP_LAZY_ERASE;
                kick_next_lazy_erase();
                return;
            }
        }
    }

    /* Drain any ready Pass-2 Fine wordlines before admitting more Pass-1 Foggy wordlines */
    uint32_t fine_tgt = compute_fine_target(zt[z].fine_end, zt[z].foggy_end, 0);
    if (submit_fine_drain_wave(z, fine_tgt)) return;
    if (g_nand.err_st != 0u) {
        zns_fail_active_slot(g_nand.slot_id, NVME_SC_WRITE_FAULT);
        return;
    }

    g_wr_pending           = 0u;
    g_wr_wave_cnt          = 0u;
    g_wr_zbuf_busy         = 0u;
    g_nand.wr_wave_is_fine = 0u;
    g_nand.wr_wave_z       = z;
    g_nand.wr_wave_next_end = zt[z].foggy_end;
    uint32_t tag           = 0u;

    if (g_nand.lba_done < g_wr_nlba) {
        uint8_t bidx = alloc_zone_buf(z);
        if (bidx >= ZNS_OPEN_BUFS) {
            zns_fail_active_slot(g_nand.slot_id, NVME_SC_ZONE_TOO_MANY_ACT);
            return;
        }
        uint32_t wcap = get_wr_pipe_cap();
        while (g_nand.lba_done < g_wr_nlba && tag < wcap) {
            /* Keep FOGGY_RING span strictly < 112 (< 128 slots) so ring slots never wrap! */
            if (g_nand.wr_wave_next_end >= zt[z].fine_end + 480u) break;
            uint64_t cur_lba  = g_wr_slba + (uint64_t)g_nand.lba_done;
            uint32_t cur_wl   = (uint32_t)(cur_lba >> 6);
            uint32_t rel_wl   = (uint32_t)((cur_lba & (uint64_t)ZNS_ZONE_MASK) >> 6);
            uint32_t off_wl   = (uint32_t)(cur_lba & 63u);
            uint32_t rem_lbas = g_wr_nlba - g_nand.lba_done;
            uint32_t fbuf     = FOGGY_BUF(bidx, rel_wl);

            /* Stage directly into FOGGY_BUF(bidx, rel_wl) (no OPEN_WR_BUF copy!) */
            if (!wbuf_any(&zt[z])) {
                zt[z].wbuf_wl = cur_wl;
            }
            uint32_t space = 64u - off_wl;
            uint32_t take  = (rem_lbas < space) ? rem_lbas : space;
            for (uint32_t k = 0; k < take; k++) {
                uint32_t src_4k = WR_PIPE_BUF_BASE + ((g_nand.lba_done + k) << 12);
                fast_copy_from_host_4k(fbuf + ((off_wl + k) << 12), src_4k, g_nand.slot_id);
                wbuf_set(&zt[z], off_wl + k);
            }
            g_nand.lba_done += take;

            if (wbuf_full(&zt[z])) {
                wbuf_clear(&zt[z]);
                uint16_t ch, ce, lun, npg, sblks[4];
                map_swl_to_mp4(z, rel_wl, &ch, &ce, &lun, sblks, &npg);
                uint8_t is_foggy = is_qlc_2pass_npg(npg) ? 1u : 0u;
                g_ipc_gen++;
                g_wr_pipe[tag].active      = 1u;
                g_wr_pipe[tag].gen         = g_ipc_gen;
                g_wr_pipe[tag].clears_wbuf = 0u;
                g_wr_pipe[tag].z           = z;
                g_wr_pipe[tag].wl          = cur_wl;
                mb->nand_wr_cnt += 16u;
                if (g_wr_pending == 0u) g_t_nand_start = gfrc_lo();
                if (send_nand_write_mp4_ipc(ch, ce, lun, sblks, npg, fbuf, (uint8_t)tag, g_ipc_gen, is_foggy) == 0) {
                    g_wr_pending++;
                    g_wr_wave_cnt += 16u;
                    tag++;
                    if (rel_wl + 1u > g_nand.wr_wave_next_end) g_nand.wr_wave_next_end = rel_wl + 1u;
                } else {
                    g_wr_pipe[tag].active = 0u;
                    if (g_nand.err_st == 0u) g_nand.err_st = 0xFFFEu;
                    break;
                }
            }
        }
    }

    if (g_wr_pending > 0u) return;
    if (g_nand.err_st != 0u) {
        zns_fail_active_slot(g_nand.slot_id, NVME_SC_WRITE_FAULT);
        return;
    }

    /* Final Pass-2 Fine drain check (drains all 64 trailing WLs if zone reached end_lba!) */
    uint64_t end_lba = (uint64_t)(z + 1u) << ZNS_ZONE_SHIFT;
    uint64_t new_wp  = g_wr_slba + (uint64_t)g_wr_nlba;
    fine_tgt = compute_fine_target(zt[z].fine_end, zt[z].foggy_end, (new_wp >= end_lba) ? 1 : 0);
    if (submit_fine_drain_wave(z, fine_tgt)) return;
    if (g_nand.err_st != 0u) {
        zns_fail_active_slot(g_nand.slot_id, NVME_SC_WRITE_FAULT);
        return;
    }

    /* All LBAs of this (single or coalesced) NVMe Write batch committed cleanly */
    uint32_t slot = g_nand.slot_id;
    g_nand.op = NAND_OP_IDLE;
    mb->dbg_nand_op = NAND_OP_IDLE;

    if (new_wp >= end_lba) {
        zone_leave_active_state(z);
        zt[z].wp = end_lba;
        zt[z].written_end = end_lba;
        zt[z].state = ZS_FULL;
    } else {
        uint8_t prev = zt[z].state;
        if (prev == ZS_EMPTY) {
            g_active_zones++;
            g_open_zones++;
            zt[z].state = ZS_IMP_OPEN;
        } else if (prev == ZS_CLOSED) {
            g_open_zones++;
            zt[z].state = ZS_IMP_OPEN;
        }
        zt[z].wp = new_wp;
        zt[z].written_end = new_wp;
    }
    if (zt[z].buf_idx < ZNS_OPEN_BUFS) {
        p6_init_oz_from_zt(zt[z].buf_idx, z);
    }
    wal_dirty_set(z);
    if (g_cur_is_fua && mb->nand_mode && !mb->dry_run) {
        g_wr_batch_cnt = 0u;
        if (g_cur_is_append) {
            ((uint32_t *)(SQE_SRAM_BASE + (slot << 6)))[0x20 / 4] = (uint32_t)(g_wr_slba & 0xFFFFFFFFu);
            ((volatile uint32_t *)CQE_DW1_ADDR)[slot]             = (uint32_t)(g_wr_slba >> 32);
        }
        if (wal_commit_start(slot, g_cur_is_q2, 0)) return;
    }

    if (g_wr_batch_cnt > 0u) {
        uint32_t cnt = g_wr_batch_cnt;
        g_wr_batch_cnt = 0u;
        for (uint32_t b = 0; b < cnt; b++) {
            uint32_t bs = g_wr_batch[b].slot_id;
            if (g_wr_batch[b].is_append) {
                ((uint32_t *)(SQE_SRAM_BASE + (bs << 6)))[0x20 / 4] = (uint32_t)(g_wr_batch[b].slba & 0xFFFFFFFFu);
                ((volatile uint32_t *)CQE_DW1_ADDR)[bs]             = (uint32_t)(g_wr_batch[b].slba >> 32);
            }
            smart_add_wr_lbas(g_wr_batch[b].nlb);
            zns_complete_slot(bs, g_wr_batch[b].is_q2);
        }
    } else {
        if (g_cur_is_append) {
            ((uint32_t *)(SQE_SRAM_BASE + (slot << 6)))[0x20 / 4] = (uint32_t)(g_wr_slba & 0xFFFFFFFFu);
            ((volatile uint32_t *)CQE_DW1_ADDR)[slot]             = (uint32_t)(g_wr_slba >> 32);
        }
        smart_add_wr_lbas(g_wr_nlba);
        zns_complete_slot(slot, g_cur_is_q2);
    }
    g_io_busy = 0u;
    zns_pump_queue();
}

static void kick_next_nand_finish(void) {
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    while (g_nand.finish_z < g_nand.finish_z_end) {
        uint32_t z = g_nand.finish_z;
        if (z < ZNS_NUM_ZONES) {
            uint8_t zs = zt[z].state;
            if (g_nand.finish_select_all &&
                zs != ZS_IMP_OPEN && zs != ZS_EXP_OPEN && zs != ZS_CLOSED) {
                g_nand.finish_z++;
                continue;
            }
            if (zs == ZS_OFFLINE) {
                g_nand.finish_z++;
                continue;
            }
            /* Step 1: Flush any partial (< 256 KiB) super-WL staged in FOGGY_BUF */
            if (zs != ZS_FULL && zt[z].buf_idx < ZNS_OPEN_BUFS && wbuf_any(&zt[z])) {
                uint8_t  bidx  = zt[z].buf_idx;
                uint32_t w_rel = zt[z].wbuf_wl & 0xFFFFu;
                uint32_t sb    = swl_to_tier(w_rel);
                uint16_t *emask = (uint16_t *)ZONE_ERASED_MASK_ADDR;
                if ((emask[z] & (1u << sb)) == 0u) {
                    g_nand.op               = NAND_OP_LAZY_ERASE;
                    g_nand.erase_z          = z;
                    g_nand.erase_sb         = sb;
                    g_nand.erase_die        = 0u;
                    g_nand.erase_die_end    = ZNS_SB_BLKS;
                    g_nand.erase_for_finish = 1u;
                    g_nand.zone_err         = 0u;
                    mb->dbg_nand_op         = NAND_OP_LAZY_ERASE;
                    kick_next_lazy_erase();
                    return;
                }
                uint32_t fbuf  = FOGGY_BUF(bidx, w_rel);
                for (uint32_t k = 0u; k < 64u; k++) {
                    if (!wbuf_test(&zt[z], k)) {
                        fast_zero_to_host_4k(fbuf + (k << 12), g_nand.slot_id);
                    }
                }
                uint16_t ch, ce, lun, npg, sblks[4];
                map_swl_to_mp4(z, w_rel, &ch, &ce, &lun, sblks, &npg);
                uint8_t is_foggy = is_qlc_2pass_npg(npg) ? 1u : 0u;
                g_ipc_gen++;
                g_wr_pipe[0].active      = 1u;
                g_wr_pipe[0].gen         = g_ipc_gen;
                g_wr_pipe[0].clears_wbuf = 1u;
                g_wr_pipe[0].z           = z;
                g_wr_pipe[0].wl          = zt[z].wbuf_wl;
                g_wr_pending             = 1u;
                g_wr_wave_cnt            = 16u;
                g_nand.wr_wave_is_fine   = 0u;
                g_nand.wr_wave_z         = z;
                g_nand.wr_wave_next_end  = w_rel + 1u;
                g_nand.wr_flushing_active = 1u;
                g_nand.wr_flushing_z      = z;
                mb->nand_wr_cnt += 16u;
                g_t_nand_start = gfrc_lo();
                if (send_nand_write_mp4_ipc(ch, ce, lun, sblks, npg, fbuf, 0u, g_ipc_gen, is_foggy) != 0) {
                    g_wr_pipe[0].active = 0u;
                    g_wr_pending = 0u;
                    zns_fail_active_slot(g_nand.slot_id, NVME_SC_INTERNAL_ERROR);
                }
                return;
            }
            /* Step 2: Drain all remaining Foggy super-WLs [fine_end..foggy_end) with Pass-2 Fine! */
            if (zs != ZS_FULL && zt[z].buf_idx < ZNS_OPEN_BUFS && zt[z].fine_end < zt[z].foggy_end) {
                if (submit_fine_drain_wave(z, zt[z].foggy_end)) return;
                if (g_nand.err_st != 0u) {
                    zns_fail_active_slot(g_nand.slot_id, NVME_SC_WRITE_FAULT);
                    return;
                }
            }
            if (zs != ZS_FULL) {
                zone_leave_active_state(z);
                zt[z].wp    = (uint64_t)(z + 1u) << ZNS_ZONE_SHIFT;
                zt[z].state = ZS_FULL;
                ((volatile uint32_t *)WAL_FLUSHED_LBA_ADDR)[z] = 0u;
                wal_dirty_set(z);
            }
        }
        g_nand.finish_z++;
    }

    uint32_t slot = g_nand.slot_id;
    g_nand.op = NAND_OP_IDLE;
    mb->dbg_nand_op = NAND_OP_IDLE;
    if (wal_commit_start(slot, g_cur_is_q2, 0)) return;
    zns_complete_slot(slot, g_cur_is_q2);
    g_io_busy = 0u;
    zns_pump_queue();
}
/* =========================================================================
 * Phase 6.1 Multi-Slot Concurrent Scheduler (Zero g_io_busy Barrier!)
 *   - Up to 8 concurrent Read slots -> continuous 24-page HS3 sliding window
 *     with zero-copy direct HS3->HostDMA on the lead slot + overlapped PCIe DMA
 *   - Up to 16 open zones (256 dies) -> continuous 24-WL HS2 sliding window
 *     with direct HostDMA->FOGGY_BUF ingress, 256-bit per-die exclusion,
 *     out-of-order cross-zone / in-order per-zone scheduling, and async erase
 * ========================================================================= */
static void p6_pump_step(void);
static void p6_rd_dma_done_cb(uint32_t unused_r0, uint32_t slot_id);
static void p6_wr_dma_done_cb(uint32_t unused_r0, uint32_t slot_id);

static inline int p6_is_idle(void) {
    if (*(volatile uint32_t *)(BATCH_STATS_ADDR + 0xE8u) != 0u && g_p6_oz_dirty_bm != 0u) return 0;
    return g_p6_rd_dma_cnt == 0u &&
           g_p6_rd_hs1_cnt == 0u &&
           g_p6_wr_dma_cnt == 0u &&
           g_p6_rd_active == 0u &&
           g_p6_rd_pending == 0u &&
           g_p6_rd_retry_active == 0u &&
           g_p6_wr_pending == 0u &&
           g_p6_wr_slots_active == 0u &&
           g_p6_er_busy == 0u;
}

static inline uint32_t p6_die_idx(uint16_t ch, uint16_t ce, uint16_t lun) {
    return (((uint32_t)ch & 7u) << 5) | (((uint32_t)ce & 7u) << 2) | ((uint32_t)lun & 3u);
}

static inline int p6_die_is_busy(uint32_t die) {
    return (g_p6_die_busy[die >> 5] & (1u << (die & 31u))) != 0u;
}

static inline void p6_die_set_busy(uint32_t die) {
    g_p6_die_busy[die >> 5] |= (1u << (die & 31u));
}

static inline void p6_die_clr_busy(uint32_t die) {
    g_p6_die_busy[die >> 5] &= ~(1u << (die & 31u));
}

static __attribute__((noinline)) void p6_log_io_cmd(uint32_t slot_id, uint32_t is_q2, uint32_t *sqe) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    uint32_t seq = mb->io_count++;
    if (seq < 16u) {
        mb->last_opcode = sqe[0] & 0xFFu;
        struct io_log_entry *log = (struct io_log_entry *)IO_LOG_ADDR;
        log[seq].seq     = seq;
        log[seq].slot_id = slot_id | (is_q2 ? 0x8000u : 0u);
        log[seq].dw0     = sqe[0];
        log[seq].nsid    = sqe[1];
        log[seq].cdw10   = sqe[2];
        log[seq].cdw11   = sqe[3];
        log[seq].cdw12   = sqe[4];
        log[seq].cdw13   = sqe[5];
    }
    sqe[0x20 / 4] = 0u;
    *(uint16_t *)((uint8_t *)sqe + 0x24) = 0u;
    *(uint8_t *)(ERR_LOG_BASE + slot_id * 0x14u + 0x10u) = 0u;
}

static void io_q_remove_at(uint32_t offset) {
    for (uint32_t i = offset; i > 0u; i--) {
        g_io_q[(g_io_head + i) & (IO_Q_SIZE - 1u)] =
            g_io_q[(g_io_head + i - 1u) & (IO_Q_SIZE - 1u)];
    }
    g_io_head++;
}

static void p6_oz_try_complete_cqes(uint32_t bidx) {
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    struct p6_oz_ctx  *oz = &g_p6_oz[bidx];
    uint32_t z = oz->z;
    if (z >= ZNS_NUM_ZONES) return;
    uint64_t zslba   = (uint64_t)z << ZNS_ZONE_SHIFT;
    uint64_t end_lba = zslba + (uint64_t)ZNS_ZONE_LBAS;

    while (oz->cqe_head != oz->cqe_tail) {
        struct p6_wr_cqe *it = &oz->cqe_q[oz->cqe_head & (OZ_CQE_Q_SIZE - 1u)];
        if (oz->err_st != 0u) {
            if (oz->in_flight > 0u) return; /* wait for in-flight WLs of this zone to drain before failing */
            zns_fail_slot_one(it->slot_id, it->is_q2, NVME_SC_WRITE_FAULT);
            oz->cqe_head++;
            if (g_p6_wr_slots_active > 0u) g_p6_wr_slots_active--;
            continue;
        }
        uint32_t wr_wb = *(volatile uint32_t *)(BATCH_STATS_ADDR + 0xE8u);
        if (wr_wb ? (oz->staged_wl < it->need_wl) : (zt[z].foggy_end < it->need_wl)) break;
        int is_full = (it->end_lba_rel >= ZNS_ZONE_LBAS) ? 1 : 0;
        if (is_full && (zt[z].fine_end < (ZNS_ZONE_LBAS >> 6) || oz->in_flight > 0u)) break;

        if (is_full) {
            zt[z].wp          = end_lba;
            zt[z].written_end = end_lba;
            zone_leave_active_state(z);
            zt[z].state       = ZS_FULL;
        } else {
            uint64_t new_wp   = zslba + (uint64_t)it->end_lba_rel;
            zt[z].wp          = new_wp;
            zt[z].written_end = new_wp;
        }
        wal_dirty_set(z);
        if (it->is_append) {
            uint64_t cqe_slba = zslba + (uint64_t)it->slba_rel;
            ((uint32_t *)(SQE_SRAM_BASE + ((uint32_t)it->slot_id << 6)))[0x20 / 4] =
                (uint32_t)(cqe_slba & 0xFFFFFFFFu);
            ((volatile uint32_t *)CQE_DW1_ADDR)[it->slot_id] = (uint32_t)(cqe_slba >> 32);
        }
        uint16_t sid = it->slot_id;
        uint8_t  iq2 = it->is_q2;
        smart_add_wr_lbas(it->end_lba_rel - it->slba_rel);
        oz->cqe_head++;
        if (g_p6_wr_slots_active > 0u) g_p6_wr_slots_active--;
        zns_complete_slot(sid, iq2);
        if (is_full) return;
    }
    if (oz->err_st != 0u && oz->in_flight == 0u && oz->cqe_head == oz->cqe_tail) {
        /* Rewind zone staging cursors to last committed wp after write fault */
        p6_init_oz_from_zt(bidx, z);
    }
}

static __attribute__((noinline)) void free_one_bid_or_bd(uint16_t id, uint8_t is_bd) {
    if (id == 0xFFFFu) return;
    uint16_t bid = id;
    if (is_bd) {
        bid = (uint16_t)(mmio_read32(0xa2300008u + (uint32_t)id * 20u) & 0xFFFFu);
        mmio_write32(0xa305007cu, (uint32_t)id);
    }
    pool_mark_dirty(bid);
    __asm__ volatile ("dsync" ::: "memory");
    mmio_write32(0xa3040000u, (uint32_t)bid);
}

static void p6_free_rd_ctx_bids(struct p6_rd_ctx *rc) {
    for (uint32_t k = 0u; k < rc->nlb; k++) {
        uint16_t id = rc->lba_bids[k];
        if (id != 0xFFFFu) {
            rc->lba_bids[k] = 0xFFFFu;
            free_one_bid_or_bd(id, rc->lba_kind[k] >= 3u ? 1u : 0u);
        }
    }
}

static __attribute__((noinline)) void free_pool0_bids_ex(const uint16_t bids[4], uint8_t is_bd) {
    for (uint32_t cw = 0u; cw < 4u; cw++) {
        if (bids[cw] != 0xFFFFu) free_one_bid_or_bd(bids[cw], is_bd);
    }
}

static void free_pool0_bids(const uint16_t bids[4]) {
    free_pool0_bids_ex(bids, 0u);
}

/* True 1-pass zero-alloc HostDMA setup for Reads: attaches HS3's rc->lba_bids[] directly to BDs
 * and CACHED staging nodes without allocating or freeing 32 dummy Pool-0 buffers! */
static int zns_host_dma_alloc_0copy(uint32_t slot_id, uint32_t nbytes, struct p6_rd_ctx *rc,
                                    struct zone_state *zt) {
    uint32_t rec = FW_SLOT_LOOKUP(0x10029160u, slot_id);
    if (!rec) {
        ((fn_void_3)0x00016318u)(0x10029160u, slot_id, 0x20e6abb4u);
        rec = FW_SLOT_LOOKUP(0x10029160u, slot_id);
        if (!rec) return 0;
        uint32_t l_prp = rec + 0x0Cu;
        uint32_t l_dat = rec + 0x18u;
        *(uint32_t *)(l_prp + 0u) = l_prp;
        *(uint32_t *)(l_prp + 4u) = l_prp;
        *(uint32_t *)(l_prp + 8u) = 0u;
        *(uint32_t *)(l_dat + 0u) = l_dat;
        *(uint32_t *)(l_dat + 4u) = l_dat;
        *(uint32_t *)(l_dat + 8u) = 0u;
    }
    uint16_t err_out = 0u;
    uint32_t prp1_off = mmio_read32(0xa1410020u + (slot_id << 7)) & 0xFFFu;
    uint32_t end_off  = nbytes + prp1_off;
    uint32_t n_prp_pgs = (end_off >> 12) - (((end_off & 0xFFFu) == 0u) ? 1u : 0u);
    if (n_prp_pgs >= 2u) {
        uint32_t prp2_off   = mmio_read32(0xa1410028u + (slot_id << 7)) & 0xFFFu;
        uint32_t n_extra    = n_prp_pgs / 513u;
        uint32_t list_bytes = prp2_off + ((n_prp_pgs + n_extra) << 3);
        uint32_t n_list_pgs = (list_bytes >> 12) + (((list_bytes & 0xFFFu) == 0u) ? 0u : 1u);
        if (!((fn_u32_3)0x20dedf10u)(rec + 0x0Cu, n_list_pgs, (uint32_t)&err_out)) {
            *(uint16_t *)(rec + 0x26u) = err_out;
            FW_HOST_DMA_FREE(slot_id);
            return 0;
        }
    }

    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    uint32_t use_async = (mb->copy_mode == 2u && *(volatile uint32_t *)(BATCH_STATS_ADDR + 100u) != 0u) ? 1u : 0u;
    struct hs0_dma_batch hdb = { 0u, 0u };
    uint32_t dma_issued = 0u;
    uint32_t need = (rc->nlb < 2u) ? 2u : rc->nlb;
    uint32_t l_dat = rec + 0x18u;
    uint32_t owned_bm = 0u;
    uint32_t n_att = 0u;
    const volatile uint32_t *spd = (const volatile uint32_t *)0x10029588u;
    uint32_t our_sp = (g_dma_pool_expanded && spd[0] == 512u && spd[1] == 16u &&
                       spd[2] == STAGING_POOL_BUF_ADDR && spd[3] == STAGING_POOL_BMP_ADDR) ? 1u : 0u;

    for (uint32_t k = 0u; k < need; k++) {
        if (k < rc->nlb && rc->lba_kind[k] >= 3u && rc->lba_bids[k] != 0xFFFFu) {
            uint16_t obd = rc->lba_bids[k];
            rc->lba_bids[k] = (uint16_t)(mmio_read32(0xa2300008u + (uint32_t)obd * 20u) & 0xFFFFu);
            mmio_write32(0xa305007cu, (uint32_t)obd);
            rc->lba_kind[k] = 0u;
        }
        uint32_t bd = ((fn_u32_1)0x00011868u)(0x1Au);
        uint32_t is_owned = (k < rc->nlb && rc->lba_kind[k] == 0u && rc->lba_bids[k] != 0xFFFFu) ? 1u : 0u;
        uint32_t bid = is_owned ? (uint32_t)rc->lba_bids[k] : ((fn_u32_1)0x00015480u)(0x19u);
        uint32_t node = 0u;
        if (bd != 0xFFFFu && bid != 0xFFFFu) {
            if (our_sp) {
                volatile uint32_t *bmp = (volatile uint32_t *)STAGING_POOL_BMP_ADDR;
                for (uint32_t w = 0u; w < 16u; w++) {
                    uint32_t inv = ~bmp[w];
                    if (inv) {
                        uint32_t bit = (uint32_t)__builtin_ctz(inv);
                        bmp[w] |= (1u << bit);
                        node = STAGING_POOL_BUF_ADDR + (((w << 5) | bit) << 4);
                        *(uint32_t *)(node + 12u) = 0u;
                        break;
                    }
                }
            } else {
                node = ((fn_u32_1)0x20def470u)(0x10029588u);
            }
        }
        if (!node) {
            if (bd != 0xFFFFu) ((fn_void_1)0x000159fcu)(bd);
            if (!is_owned && bid != 0xFFFFu) mmio_write32(0xa3040000u, bid);
            while (hdb.done < dma_issued) hs0_dma_poll_if_needed();
            uint32_t cur = *(uint32_t *)(l_dat + 4u);
            for (uint32_t j = 0u; j < n_att && cur != l_dat; j++) {
                if (j < 32u && (owned_bm & (1u << j)) != 0u) {
                    uint32_t pk = *(uint32_t *)(cur + 8u);
                    rc->lba_bids[j] = (uint16_t)(pk >> 16);
                    *(uint32_t *)(cur + 8u) = 0xFFFF0000u | (pk & 0xFFFFu);
                }
                cur = *(uint32_t *)(cur + 4u);
            }
            FW_HOST_DMA_FREE(slot_id);
            return 0;
        }
        if (is_owned) {
            rc->lba_bids[k] = 0xFFFFu;
            pool_mark_dirty((uint16_t)bid);
        } else if (k < rc->nlb) {
            uint32_t dst = 0x20000000u + bid * 0x1300u;
            uint32_t src = ZERO_PAGE_ADDR;
            if (rc->lba_kind[k] != 1u) {
                uint64_t cur_lba = rc->slba + (uint64_t)k;
                uint32_t z       = (uint32_t)(cur_lba >> ZNS_ZONE_SHIFT);
                uint32_t wl_lba  = (uint32_t)(cur_lba & 63u);
                uint32_t rel_wl  = (uint32_t)((cur_lba & (uint64_t)ZNS_ZONE_MASK) >> 6);
                uint8_t  bidx    = (z < ZNS_NUM_ZONES) ? zt[z].buf_idx : 0xFFu;
                if (bidx < ZNS_OPEN_BUFS) {
                    src = FOGGY_BUF(bidx, rel_wl) + (wl_lba << 12);
                }
            }
            if (use_async) {
                if (!hw_dma_submit_async_4k(dst, src, &hdb, &dma_issued, 6u)) {
                    if (src == ZERO_PAGE_ADDR) fast_zero_to_host_4k(dst, slot_id);
                    else fast_copy_to_host_4k(dst, src, slot_id);
                }
            } else if (src == ZERO_PAGE_ADDR) {
                fast_zero_to_host_4k(dst, slot_id);
            } else {
                fast_copy_to_host_4k(dst, src, slot_id);
            }
        }
        *(uint32_t *)(node + 8u) = (bid << 16) | (bd & 0xFFFFu);
        uint32_t bd_mmio = 0xa2300000u + bd * 20u;
        mmio_write32(bd_mmio + 0u,  0xFFFFFFFFu);
        mmio_write32(bd_mmio + 4u,  0x10000000u);
        mmio_write32(bd_mmio + 8u,  bid);
        mmio_write32(bd_mmio + 12u, 0x20u);
        mmio_write32(bd_mmio + 16u, 0xFFFFFFFFu);
        uint32_t tail = *(uint32_t *)(l_dat + 0u);
        *(uint32_t *)(tail + 4u) = node;
        *(uint32_t *)(l_dat + 0u) = node;
        *(uint32_t *)(node + 0u) = tail;
        *(uint32_t *)(node + 4u) = l_dat;
        *(uint32_t *)(l_dat + 8u) += 1u;
        if (is_owned && n_att < 32u) owned_bm |= (1u << n_att);
        n_att++;
    }
    __asm__ volatile ("dsync" ::: "memory");
    while (hdb.done < dma_issued) {
        hs0_dma_poll_if_needed();
    }
    if (hdb.err != 0u) {
        uint32_t cur = *(uint32_t *)(l_dat + 4u);
        for (uint32_t j = 0u; j < n_att && j < rc->nlb && cur != l_dat; j++) {
            if ((owned_bm & (1u << j)) == 0u) {
                uint32_t bid = *(uint32_t *)(cur + 8u) >> 16;
                uint32_t dst = 0x20000000u + bid * 0x1300u;
                uint32_t src = ZERO_PAGE_ADDR;
                if (rc->lba_kind[j] != 1u) {
                    uint64_t cur_lba = rc->slba + (uint64_t)j;
                    uint32_t z       = (uint32_t)(cur_lba >> ZNS_ZONE_SHIFT);
                    uint32_t wl_lba  = (uint32_t)(cur_lba & 63u);
                    uint32_t rel_wl  = (uint32_t)((cur_lba & (uint64_t)ZNS_ZONE_MASK) >> 6);
                    uint8_t  bidx    = (z < ZNS_NUM_ZONES) ? zt[z].buf_idx : 0xFFu;
                    if (bidx < ZNS_OPEN_BUFS) src = FOGGY_BUF(bidx, rel_wl) + (wl_lba << 12);
                }
                if (src == ZERO_PAGE_ADDR) fast_zero_to_host_4k(dst, slot_id);
                else fast_copy_to_host_4k(dst, src, slot_id);
            }
            cur = *(uint32_t *)(cur + 4u);
        }
    }
    *(uint16_t *)(rec + 0x26u) = err_out;
    return 1;
}
struct p6_rd_dma_meta {
    uint32_t rec;
    uint16_t prp;
    uint16_t prp2_off;
    uint16_t total;
    uint8_t  fast;
    uint8_t  func_id;
};
static struct p6_rd_dma_meta g_p6_rd_dm[RD_CTX_MAX];
static uint32_t g_smart_rd_pending;
static inline void smart_add_rd_lbas_fast(uint32_t nlb) {
    g_smart_rd_pending += nlb;
    if (g_smart_rd_pending >= 2048u) {
        smart_add_rd_lbas(g_smart_rd_pending);
        g_smart_rd_pending = 0u;
    }
}
static inline void smart_flush_rd_lbas(void) {
    if (g_smart_rd_pending > 0u) {
        smart_add_rd_lbas(g_smart_rd_pending);
        g_smart_rd_pending = 0u;
    }
}



static __attribute__((noinline)) uint32_t zns_drain_hs1_cq(void) {
    if (g_p6_rd_hs1_cnt == 0u) return 0u;
    uint32_t fr = HS1_FAST_RING_ADDR;
    uint32_t p = mmio_r(fr, 8);
    uint32_t c = g_hs1_cq_cons;
    if (c == p) return 0u;
    __asm__ volatile ("dmb 3" ::: "memory");
    uint32_t did = 0u;
    while (c != p) {
        uint32_t w0      = mmio_read32(HS1_FAST_RING_ADDR + 0x210u + ((c & HS1_RING_MASK) << 3));
        uint32_t slot_id = w0 & 0xFFFFu;
        uint32_t ci      = (w0 >> 16) & 0xFFu;
        uint32_t is_q2   = (w0 >> 24) & 0xFFu;
        c++;
        if (ci < RD_CTX_MAX && g_p6_rd_ctx[ci].state == RD_STATE_HS1_DMA &&
            g_p6_rd_ctx[ci].slot_id == (uint16_t)slot_id) {
            g_p6_rd_ctx[ci].state = RD_STATE_FREE;
            bm64_set(g_p6_rd_free_ctx_bm, ci);
            if (g_p6_rd_active > 0u) g_p6_rd_active--;
            if (g_p6_rd_hs1_cnt > 0u) g_p6_rd_hs1_cnt--;
            zns_complete_slot(slot_id, is_q2);
            did++;
        }
    }
    g_hs1_cq_cons = c;
    __asm__ volatile ("dmb 3" ::: "memory");
    mmio_w(fr, 12, c);
    return did;
}

static __attribute__((noinline)) uint32_t zns_can_submit_hs1_dma(const struct p6_rd_ctx *rc) {
    if (!g_hs1_active) {
        volatile struct hs1_rd_ring *hr = (volatile struct hs1_rd_ring *)HS1_RING_ADDR;
        if (hr->magic != HS1_RING_MAGIC || hr->ctrl != 1u) return 0u;
        g_hs1_active = 1u;
    }
    uint32_t nlb = rc->nlb;
    if (nlb == 0u || nlb > 32u || rc->pad[0] == 0u) return 0u;
    if (nlb == 32u) {
        const uint32_t *kp = (const uint32_t *)(const void *)rc->lba_kind;
        for (uint32_t w = 0u; w < 8u; w++) {
            if (kp[w] != 0x04040404u) return 0u;
        }
    } else {
        for (uint32_t k = 0u; k < nlb; k++) {
            if (rc->lba_kind[k] != 4u || rc->lba_bids[k] == 0xFFFFu) return 0u;
        }
    }
    return 1u;
}

static __attribute__((noinline)) uint32_t zns_try_submit_hs1_dma(struct p6_rd_ctx *rc, uint32_t c) {
    if (g_p6_rd_hs1_cnt >= 24u) {
        zns_drain_hs1_cq();
        if (g_p6_rd_hs1_cnt >= 24u) return 2u;
    }
    uint32_t sp = g_hs1_sq_prod;
    uint32_t nlb     = rc->nlb;
    uint32_t slot_id = rc->slot_id;
    uint32_t slba_lo = (uint32_t)(rc->slba & 0xFFFFFFFFu);
    uint32_t slba_hi = (uint32_t)(rc->slba >> 32);
    uint16_t head_bd = rc->lba_bids[0];
    for (uint32_t k = 0u; k < nlb; k++) {
        uint32_t cur     = rc->lba_bids[k];
        uint32_t next_bd = (k + 1u < nlb) ? (uint32_t)rc->lba_bids[k + 1u] : 0xFFFFu;
        uint32_t base    = 0xa2300000u + cur * 20u;
        mmio_w(base, 8, (next_bd << 16) | (uint32_t)rc->lba_p0[k]);
        if (k == 0u) mmio_w(base, 16, nlb);
        rc->lba_bids[k] = 0xFFFFu;
    }
    uint32_t fr  = HS1_FAST_RING_ADDR;
    uint32_t sqa = fr + 16u + ((sp & HS1_RING_MASK) << 4);
    mmio_w(sqa, 0,  slba_lo);
    mmio_w(sqa, 4,  0x00010000u | (slba_hi & 0xFFFFu));
    mmio_w(sqa, 8,  (slot_id << 23) | ((nlb & 0x7Fu) << 16) | (uint32_t)head_bd);
    mmio_w(sqa, 12, (slot_id & 0xFFFFu) | ((c & 0xFFu) << 16) | (((uint32_t)rc->is_q2 & 1u) << 24) | ((nlb & 0x7Fu) << 25));
    rc->state   = RD_STATE_HS1_DMA;
    g_p6_rd_hs1_cnt++;
    sp++;
    g_hs1_sq_prod = sp;
    __asm__ volatile ("dmb 3" ::: "memory");
    mmio_w(fr, 0, sp);
    return 1u;
}

static __attribute__((noinline)) void p6_pump_host_dma(void) {
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    zns_drain_hs1_cq();
    if (g_p6_rd_hs1_cnt == 0u) g_hs1_defer_for_wr = 0u;
    uint32_t bm[2] = { g_p6_rd_wait_dma_bm[0], g_p6_rd_wait_dma_bm[1] };
    if (!bm64_any(bm)) return;
    uint32_t max_rd_dma = *(volatile uint32_t *)(BATCH_STATS_ADDR + 0xE0u);
    if (max_rd_dma == 0u || max_rd_dma > P6_MAX_CONC_RD_DMA) max_rd_dma = 3u;

    /* Strict HS1 vs HS0 FW_HOST_DMA_XFER mutual exclusion (zero concurrent HIF/0xa12105ac races):
     * if any fallback read or write is waiting, stop admitting new HS1 packets so HS1 drains cleanly. */
    uint32_t defer_hs1 = g_hs1_defer_for_wr;
    if (!defer_hs1 && g_hs1_active) {
        uint32_t sbm[2] = { bm[0], bm[1] };
        while (bm64_any(sbm)) {
            uint32_t sc = bm64_ctz(sbm);
            bm64_clr(sbm, sc);
            struct p6_rd_ctx *src = &g_p6_rd_ctx[sc];
            if (src->state == RD_STATE_WAIT_DMA && src->err_st == 0u && !zns_can_submit_hs1_dma(src)) {
                defer_hs1 = 1u;
                break;
            }
        }
    }

    while (bm64_any(bm)) {
        uint32_t c = bm64_ctz(bm);
        bm64_clr(bm, c);
        struct p6_rd_ctx *rc = &g_p6_rd_ctx[c];
        if (rc->state != RD_STATE_WAIT_DMA) {
            bm64_clr(g_p6_rd_wait_dma_bm, c);
            continue;
        }
        if (rc->err_st != 0u) {
            uint16_t sid = rc->slot_id;
            uint8_t  iq2 = rc->is_q2;
            p6_free_rd_ctx_bids(rc);
            rc->state = RD_STATE_FREE;
            bm64_set(g_p6_rd_free_ctx_bm, c);
            bm64_clr(g_p6_rd_wait_dma_bm, c);
            if (g_p6_rd_active > 0u) g_p6_rd_active--;
            zns_fail_slot_one(sid, iq2, NVME_SC_UNRECOVERED_READ);
            continue;
        }
        if (zns_can_submit_hs1_dma(rc)) {
            if (defer_hs1 || g_p6_rd_dma_cnt > 0u || g_p6_wr_dma_cnt > 0u) continue;
            uint32_t hs1_rc = zns_try_submit_hs1_dma(rc, c);
            if (hs1_rc == 1u) {
                bm64_clr(g_p6_rd_wait_dma_bm, c);
                g_p6_rd_rr = (c + 1u) & (RD_CTX_MAX - 1u);
                continue;
            }
            if (hs1_rc == 2u) {
                zns_drain_hs1_cq();
                continue;
            }
        }
        if (g_p6_rd_hs1_cnt > 0u) {
            zns_drain_hs1_cq();
            if (g_p6_rd_hs1_cnt > 0u) continue;
        }
        if (g_p6_rd_dma_cnt >= max_rd_dma ||
            (g_p6_rd_dma_cnt + g_p6_wr_dma_cnt) >= P6_MAX_CONC_TOT_DMA) continue;
        if (g_p6_rd_dma_cnt > 0u && (g_p6_rd_dma_pages + rc->nlb) > 128u) continue;
        uint32_t t_ph0 = gfrc_lo();
        uint32_t nbytes = rc->nlb << 12;
        uint32_t *sqe   = (uint32_t *)(SQE_SRAM_BASE + ((uint32_t)rc->slot_id << 6));
        sqe[0x28 / 4]   = nbytes;
        if (!zns_host_dma_alloc_0copy(rc->slot_id, nbytes, rc, zt)) {
            break;
        }
        rc->state                      = RD_STATE_DMA_ACTIVE;
        bm64_clr(g_p6_rd_wait_dma_bm, c);
        g_p6_slot_rd_ctx[rc->slot_id]  = (uint8_t)c;
        g_p6_rd_dma_t0[c]              = gfrc_lo();
        g_p6_rd_dma_cnt++;
        g_p6_rd_dma_pages += rc->nlb;
        {
            volatile uint32_t *pst = (volatile uint32_t *)BATCH_STATS_ADDR;
            if (g_p6_rd_dma_cnt > pst[14]) pst[14] = g_p6_rd_dma_cnt;
        }
        g_p6_rd_rr = (c + 1u) & (RD_CTX_MAX - 1u);
        FW_REG_DMA_CB((uint32_t)p6_rd_dma_done_cb, rc->slot_id);
        FW_HOST_DMA_XFER(rc->slot_id, 0u);
        ((volatile uint32_t *)BATCH_STATS_ADDR)[18] += (gfrc_lo() - t_ph0);
    }
}
static void zns_drain_q1_fifo(void);
static volatile uint32_t g_in_dma_svc;
static volatile uint32_t g_assert_frozen;
static void p6_rd_dma_done_cb(uint32_t unused_r0, uint32_t slot_id) {
    (void)unused_r0;
    if (g_assert_frozen) return;
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    if (slot_id >= 512u) return;
    uint32_t c = (uint32_t)g_p6_slot_rd_ctx[slot_id];
    if (c >= RD_CTX_MAX) return;
    struct p6_rd_ctx *rc = &g_p6_rd_ctx[c];
    if (rc->state != RD_STATE_DMA_ACTIVE || rc->slot_id != (uint16_t)slot_id) return;
    g_p6_slot_rd_ctx[slot_id] = 0xFFu;
    uint32_t t_now = gfrc_lo();
    mb->prof_dma_ticks += (t_now - g_p6_rd_dma_t0[c]);
    ((volatile uint32_t *)BATCH_STATS_ADDR)[63] = t_now;
    uint8_t is_q2 = rc->is_q2;
    uint32_t nlb  = rc->nlb;
    smart_add_rd_lbas_fast(nlb);
    if (*(volatile uint32_t *)(BATCH_STATS_ADDR + 32u) != 0u) {
        uint32_t rec  = FW_SLOT_LOOKUP(0x10029160u, slot_id);
        uint32_t node = rec + 0x18u;
        for (uint32_t k = 0u; k < nlb; k++) {
            node = *(volatile uint32_t *)(node + 4u);
            uint16_t bid = (uint16_t)(*(volatile uint32_t *)(node + 8u) >> 16);
            scrub_pool_meta(0x20000000u + (uint32_t)bid * 0x1300u);
        }
    }
    rc->state = RD_STATE_FREE;
    bm64_set(g_p6_rd_free_ctx_bm, c);
    if (g_p6_rd_active > 0u) g_p6_rd_active--;
    if (g_p6_rd_dma_cnt > 0u) g_p6_rd_dma_cnt--;
    if (g_p6_rd_dma_pages >= nlb) g_p6_rd_dma_pages -= nlb; else g_p6_rd_dma_pages = 0u;
    zns_complete_slot(slot_id, is_q2);
    if (!g_in_dma_svc) {
        zns_drain_q1_fifo();
        zns_pump_queue();
    }
}


static __attribute__((noinline)) void p6_pump_hs3_reads(void) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    uint32_t rcap = get_rd_pipe_cap();

    /* Priority 1: Crash-free per-WLG linear-tilt read-offset trim retry ladder (mode 1, default)
     * OR legacy stock EM1 r5=1 retry (mode 2). At most ONE retry active globally, with exclusive die lock. */
    uint32_t retry_mode = *(volatile uint32_t *)0x42206FECu;
    if ((g_p6_rd_retry_cnt != 0u || g_p6_rd_retry_active != 0u) && retry_mode != 0u) {
        volatile struct hs2_ring_hdr *hs2_hdr = (volatile struct hs2_ring_hdr *)HS2_RING_BASE;
        if (!g_p6_rd_retry_active) {
            for (uint32_t t = 0u; t < P6_RD_PIPE_MAX; t++) {
                if (g_p6_rd_pipe[t].active && g_p6_rd_pipe[t].retry_st == 1u) {
                    uint16_t ch, ce, lun, blk, npg;
                    map_page_to_nand(g_p6_rd_pipe[t].gpage, &ch, &ce, &lun, &blk, &npg);
                    uint32_t die = p6_die_idx(ch, ce, lun);
                    if (p6_die_is_busy(die)) continue;
                    p6_die_set_busy(die);
                    g_p6_rd_retry_active = 1u;
                    g_p6_rd_retry_tag    = t;
                    g_p6_rd_retry_die    = die;
                    g_p6_rd_retry_err    = 0xFF02u;
                    g_p6_rd_pipe[t].die  = (uint8_t)die;
                    uint8_t cur = rd_trim_get(rd_trim_key_npg(die, npg));
                    if (cur != g_p6_rd_pipe[t].orig_trim) {
                        /* Sibling already switched this (die,wlg,sp) to a working sticky trim! */
                        g_p6_rd_retry_cand         = cur;
                        g_p6_rd_pipe[t].orig_trim  = cur;
                        g_p6_rd_pipe[t].retry_step = 0xFFu;
                        g_p6_rd_pipe[t].retry_st   = 7u;
                    } else {
                        g_p6_rd_pipe[t].retry_st   = 2u;
                    }
                    break;
                }
            }
        }
        if (g_p6_rd_retry_active && g_p6_rd_retry_tag < P6_RD_PIPE_MAX) {
            uint32_t t = g_p6_rd_retry_tag;
            struct p6_rd_pipe *rp = &g_p6_rd_pipe[t];
            uint16_t ch, ce, lun, blk, npg;
            map_page_to_nand(rp->gpage, &ch, &ce, &lun, &blk, &npg);
            if (rp->retry_st == 2u) {
                if (g_p6_rd_die_cnt[g_p6_rd_retry_die] == 0u &&
                    (uint32_t)(g_p6_hs2_tx_cnt - hs2_hdr->rx_cnt) < 16u) {
                    uint8_t cand = rd_trim_next_cand(rp->orig_trim, rp->retry_step);
                    if (cand == 0xFFu) {
                        rp->retry_st = 6u;
                    } else {
                        int16_t ao = (cand == 0u) ? 0 : (int16_t)g_retry_a[cand - 1u];
                        int16_t so = (cand == 0u) ? 0 : (int16_t)g_retry_s[cand - 1u];
                        g_p6_rd_retry_cand = cand;
                        g_ipc_gen++;
                        g_p6_rd_retry_gen = g_ipc_gen;
                        if (send_hs2_trim_ipc(ch, ce, lun, npg_to_wlg(npg), npg & 3u, ao, so, g_ipc_gen) == 0) {
                            rp->retry_st = 3u;
                        }
                    }
                }
            } else if (rp->retry_st == 7u) {
                if (g_p6_rd_pending < rcap) {
                    g_ipc_gen++;
                    uint8_t gen7 = (uint8_t)(g_ipc_gen & 0x7Fu);
                    rp->gen = gen7;
                    mb->nand_rd_cnt++;
                    if (send_nand_read_fast_ipc(ch, ce, lun, blk, npg, (uint8_t)(t & 0xFFu), (uint8_t)(gen7 | ((t & 0x100u) >> 1)), 0u) == 0) {
                        g_p6_rd_die_cnt[g_p6_rd_retry_die]++;
                        if (g_p6_ch_rd_cnt[ch & 7u]++ == 0u) g_p6_rd_active_ch_cnt++;
                        g_p6_rd_pending++;
                        rp->retry_st = 4u;
                    } else {
                        g_p6_rd_retry_err = 0xFFFEu;
                        rp->retry_st = 6u;
                    }
                }
            } else if (rp->retry_st == 6u) {
                if ((uint32_t)(g_p6_hs2_tx_cnt - hs2_hdr->rx_cnt) < 16u) {
                    g_ipc_gen++;
                    g_p6_rd_retry_gen = g_ipc_gen;
                    if (send_hs2_trim_ipc(ch, ce, lun, npg_to_wlg(npg), npg & 3u, 0, 0, g_ipc_gen) == 0) {
                        rp->retry_st = 5u;
                    }
                }
            } else if (rp->retry_st == 8u) {
                /* Hybrid Stage 2 fallback (after baseline trim restored): bounded stock EM1 r5=1 (Tables 0..8) */
                if (g_p6_rd_pending < rcap) {
                    g_ipc_gen++;
                    uint8_t gen7 = (uint8_t)(g_ipc_gen & 0x7Fu);
                    rp->gen = gen7;
                    mb->nand_rd_cnt++;
                    if (send_nand_read_fast_ipc(ch, ce, lun, blk, npg, (uint8_t)(t & 0xFFu), (uint8_t)(gen7 | ((t & 0x100u) >> 1)), 1u) == 0) {
                        g_p6_rd_die_cnt[g_p6_rd_retry_die]++;
                        if (g_p6_ch_rd_cnt[ch & 7u]++ == 0u) g_p6_rd_active_ch_cnt++;
                        g_p6_rd_pending++;
                        rp->retry_st = 9u;
                    }
                }
            }
        }
    }

    /* Priority 2: Continuous 96-page sliding-window batched submission (up to 12 pages per IPC 1030!)
     * with live Pool-0 admission headroom (>= 160 bufs reserved for concurrent HostDMA!) */
    if (g_p6_rd_active == 0u || !bm64_any(g_p6_rd_need_sub_bm) || g_p6_rd_pending >= rcap) return;
    uint32_t p0_lim   = mmio_read32(0xa304000cu) & 0x7FFFu;
    if (p0_lim < 256u) p0_lim = 512u;
    uint32_t p0_used  = mmio_read32(0xa3040010u) & 0x7FFFu;
    uint32_t batch_rx = mmio_r(HS3_RING_BASE, 16);
    uint32_t q_bufs   = (uint32_t)(g_p6_hs3_batch_tx - batch_rx) << 6; /* account for unread batch ring bufs! */
    int32_t  p0_avail = (int32_t)p0_lim - (int32_t)p0_used - (int32_t)q_bufs - 256;
    uint32_t b_cnt = 0u;
    uint32_t n_sub = 0u;
    uint32_t bslot = g_p6_hs3_batch_tx & (HS3_BATCH_SLOTS - 1u);
    uint32_t bsa   = HS3_BATCH_RING_BASE + bslot * sizeof(struct hs3_batch_slot);
    uint32_t prev_z = 0xFFFFFFFFu;
    uint64_t prev_wend = 0ull;
    uint32_t prev_fend = 0xFFFFFFFFu;

    /* 2-phase Banker's priority + 4-plane cross-context sibling pairing over g_p6_rd_need_sub_bm */
    for (uint32_t phase = 0u; phase < 2u; phase++) {
        uint32_t bm[2] = { g_p6_rd_need_sub_bm[0], g_p6_rd_need_sub_bm[1] };
        while (bm64_any(bm)) {
            uint32_t c0 = bm64_ctz(bm);
            bm64_clr(bm, c0);
            struct p6_rd_ctx *rc0 = &g_p6_rd_ctx[c0];
            if (rc0->state != RD_STATE_READING) {
                bm64_clr(g_p6_rd_need_sub_bm, c0);
                continue;
            }
            if (phase == 0u && rc0->next_lba == 0u) continue;
            if (phase == 1u && rc0->next_lba != 0u) continue;

            uint32_t pair[2] = { c0, 0xFFu };
            uint32_t npair = 1u;
            if (phase == 1u && rc0->nlb == 32u && (rc0->slba & 31ull) == 0ull) {
                /* Look for 4-plane sibling on exact same 256 KiB super-WL (pl 0+1 <-> pl 2+3 on same die!) */
                uint64_t sib_slba = rc0->slba ^ 32ull;
                uint32_t sbm[2] = { bm[0], bm[1] };
                while (bm64_any(sbm)) {
                    uint32_t s = bm64_ctz(sbm);
                    bm64_clr(sbm, s);
                    struct p6_rd_ctx *rcs = &g_p6_rd_ctx[s];
                    if (rcs->state == RD_STATE_READING && rcs->next_lba == 0u &&
                        rcs->nlb == 32u && rcs->slba == sib_slba) {
                        pair[1] = s;
                        npair = 2u;
                        bm64_clr(bm, s);
                        break;
                    }
                }
                uint32_t need_pg = npair * 8u;
                if (g_p6_rd_pending > 0u &&
                    (g_p6_rd_pending + need_pg > rcap || p0_avail < (int32_t)(need_pg * 4u))) {
                    continue; /* wait for full 8/16 tags rather than shattering 2pl/4pl grouping */
                }
                /* Keep entire 8-page (2pl) or 16-page (4pl) group inside ONE HS3 batch slot! */
                if (b_cnt > 0u && (b_cnt + need_pg) > HS3_BATCH_MAX_ITEMS) {
                    if ((uint32_t)(g_p6_hs3_batch_tx - batch_rx) >= (HS3_BATCH_SLOTS - 2u)) {
                        batch_rx = mmio_r(HS3_RING_BASE, 16);
                        if ((uint32_t)(g_p6_hs3_batch_tx - batch_rx) >= (HS3_BATCH_SLOTS - 2u)) break;
                    }
                    mmio_w(bsa, 0, b_cnt);
                    send_nand_read_batch_ipc();
                    b_cnt = 0u;
                    bslot = g_p6_hs3_batch_tx & (HS3_BATCH_SLOTS - 1u);
                    bsa   = HS3_BATCH_RING_BASE + bslot * sizeof(struct hs3_batch_slot);
                }
            }

            for (uint32_t pi = 0u; pi < npair; pi++) {
                uint32_t c = pair[pi];
                struct p6_rd_ctx *rc = &g_p6_rd_ctx[c];
                uint32_t z = (uint32_t)(rc->slba >> ZNS_ZONE_SHIFT);
                uint64_t z_wend;
                uint32_t z_fend;
                if (z == prev_z) {
                    z_wend = prev_wend;
                    z_fend = prev_fend;
                } else {
                    z_wend = 0ull;
                    z_fend = 0xFFFFFFFFu;
                    if (z < ZNS_NUM_ZONES) {
                        const struct zmap_cache_ent *ze = zmap_cache_get_ent(z);
                        if (ze->is_full) {
                            z_wend = ze->wend;
                        } else {
                            z_wend = zt[z].written_end;
                            uint8_t bidx = zt[z].buf_idx;
                            if (bidx < ZNS_OPEN_BUFS) z_fend = zt[z].fine_end;
                        }
                    }
                    prev_z    = z;
                    prev_wend = z_wend;
                    prev_fend = z_fend;
                }
                uint32_t cached_pwl = 0xFFFFFFFFu;
                uint16_t c_ch = 0u, c_ce = 0u, c_lun = 0u, c_blk = 0u, c_npg_base = 0u;
                uint32_t c_die = 0u;

                while (rc->next_lba < rc->nlb) {
                    uint32_t i       = rc->next_lba;
                    uint64_t cur_lba = rc->slba + (uint64_t)i;
                    uint32_t rel_wl  = (uint32_t)((cur_lba & (uint64_t)ZNS_ZONE_MASK) >> 6);
                    if (cur_lba >= z_wend) {
                        rc->lba_kind[i] = 1u;
                        rc->next_lba++;
                        continue;
                    }
                    if (rel_wl >= z_fend) {
                        rc->lba_kind[i] = 2u;
                        rc->next_lba++;
                        continue;
                    }
                    if (g_p6_rd_pending >= rcap || p0_avail < 4) break;
                    if ((uint32_t)(g_p6_hs3_batch_tx - batch_rx) >= (HS3_BATCH_SLOTS - 2u)) {
                        batch_rx = mmio_r(HS3_RING_BASE, 16);
                        if ((uint32_t)(g_p6_hs3_batch_tx - batch_rx) >= (HS3_BATCH_SLOTS - 2u)) break;
                    }
                    uint32_t tag = P6_RD_PIPE_MAX;
                    for (uint32_t w = 0u; w < 14u; w++) {
                        if (g_p6_rd_free_bm[w]) {
                            tag = (w << 5) + (uint32_t)__builtin_ctz(g_p6_rd_free_bm[w]);
                            break;
                        }
                    }
                    if (tag >= P6_RD_PIPE_MAX) break;
                    uint32_t gpage = (uint32_t)(cur_lba >> 2);
                    uint32_t pwl   = gpage >> 2;
                    uint16_t npg;
                    if (pwl != cached_pwl) {
                        map_page_to_nand(gpage & ~3u, &c_ch, &c_ce, &c_lun, &c_blk, &c_npg_base);
                        c_die = p6_die_idx(c_ch, c_ce, c_lun);
                        cached_pwl = pwl;
                    }
                    npg = (uint16_t)(c_npg_base | (gpage & 3u));
                    if (p6_die_is_busy(c_die)) break;
                    if (g_p6_rd_retry_active && (c_ch & 7u) == ((g_p6_rd_retry_die >> 5) & 7u)) break;
                    uint32_t nl = 0u;
                    if ((cur_lba & 3ull) == 0ull && (rc->nlb - i) >= 4u &&
                        (cur_lba + 4ull) <= z_wend && rel_wl < z_fend) {
                        *(uint32_t *)g_p6_rd_pipe[tag].dma_idx =
                            i | ((i + 1u) << 8) | ((i + 2u) << 16) | ((i + 3u) << 24);
                        *(uint32_t *)g_p6_rd_pipe[tag].cw = 0x03020100u;
                        rc->next_lba = i + 4u;
                        nl           = 4u;
                    } else {
                        while (rc->next_lba < rc->nlb && nl < 4u) {
                            uint64_t l2 = rc->slba + (uint64_t)rc->next_lba;
                            if ((uint32_t)(l2 >> 2) != gpage) break;
                            if (l2 >= z_wend) break;
                            uint32_t rwl2 = (uint32_t)((l2 & (uint64_t)ZNS_ZONE_MASK) >> 6);
                            if (rwl2 >= z_fend) break;
                            g_p6_rd_pipe[tag].dma_idx[nl] = (uint8_t)rc->next_lba;
                            g_p6_rd_pipe[tag].cw[nl]      = (uint8_t)(l2 & 3u);
                            nl++;
                            rc->next_lba++;
                        }
                        if (nl == 0u) {
                            rc->lba_kind[i] = 1u;
                            rc->next_lba++;
                            continue;
                        }
                    }
                    g_ipc_gen++;
                    uint8_t gen7 = (uint8_t)(g_ipc_gen & 0x7Fu);
                    g_p6_rd_free_bm[tag >> 5] &= ~(1u << (tag & 31u));
                    g_p6_rd_pipe[tag].active   = 1u;
                    g_p6_rd_pipe[tag].gen      = gen7;
                    g_p6_rd_pipe[tag].n_lbas   = (uint8_t)nl;
                    g_p6_rd_pipe[tag].retry_st = 0u;
                    g_p6_rd_pipe[tag].ctx_idx  = (uint8_t)c;
                    g_p6_rd_pipe[tag].die      = (uint8_t)c_die;
                    g_p6_rd_pipe[tag].gpage    = gpage;
                    uint32_t cel = (c_ch & 0xFu) | ((c_ce & 0xFu) << 4) | ((c_lun & 0xFu) << 8) | 0x8000u;
                    uint32_t iwa = bsa + 8u + (b_cnt << 3);
                    uint32_t gen_enc = (uint32_t)gen7 | ((tag & 0x100u) >> 1);
                    mmio_w(iwa, 0, cel | ((uint32_t)c_blk << 16));
                    mmio_w(iwa, 4, (uint32_t)npg | ((tag & 0xFFu) << 16) | (gen_enc << 24));
                    b_cnt++;
                    n_sub++;
                    g_p6_rd_die_cnt[c_die]++;
                    if (g_p6_ch_rd_cnt[c_ch & 7u]++ == 0u) g_p6_rd_active_ch_cnt++;
                    g_p6_rd_pending++;
                    p0_avail -= 4;
                    rc->rem_pages++;

                    if (b_cnt >= HS3_BATCH_MAX_ITEMS) {
                        mmio_w(bsa, 0, b_cnt);
                        send_nand_read_batch_ipc();
                        b_cnt = 0u;
                        bslot = g_p6_hs3_batch_tx & (HS3_BATCH_SLOTS - 1u);
                        bsa   = HS3_BATCH_RING_BASE + bslot * sizeof(struct hs3_batch_slot);
                    }
                }
                if (rc->next_lba >= rc->nlb) {
                    bm64_clr(g_p6_rd_need_sub_bm, c);
                    if (rc->rem_pages == 0u) { rc->state = RD_STATE_WAIT_DMA; bm64_set(g_p6_rd_wait_dma_bm, c); }
                }
            }
        }
    }
    if (b_cnt > 0u) {
        mmio_w(bsa, 0, b_cnt);
        send_nand_read_batch_ipc();
    }
    if (n_sub > 0u) g_nand_rd_cnt_sram += n_sub;
}

static void p6_kick_next_erase(void) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    volatile struct hs2_ring_hdr *hs2_hdr = (volatile struct hs2_ring_hdr *)HS2_RING_BASE;
    uint16_t *emask = (uint16_t *)ZONE_ERASED_MASK_ADDR;
    uint16_t *bmap = (uint16_t *)ZONE_BLK_MAP_ADDR;
    if (!g_p6_er_busy) return;

    uint32_t all_done = 1u;
    for (uint32_t d = 0u; d < 8u; d++) {
        if (g_p6_er_die_pl[d] >= 4u) continue;
        all_done = 0u;
        if ((g_p6_er_act_bm & (1u << d)) != 0u) continue;
        if ((uint32_t)(g_p6_hs2_tx_cnt - hs2_hdr->rx_cnt) >= 20u) continue;
        uint16_t ch, ce, lun;
        zone_die_to_tuple(g_p6_er_z, (g_p6_er_sb << 3) | d, &ch, &ce, &lun);
        uint32_t die = p6_die_idx(ch, ce, lun);
        if (p6_die_is_busy(die) || g_p6_rd_die_cnt[die] != 0u) continue;
        uint16_t blk = bmap[g_p6_er_z * ZNS_BLKS_PER_ZONE + g_p6_er_sb * ZNS_SB_BLKS + (d << 2) + g_p6_er_die_pl[d]];
        p6_die_set_busy(die);
        g_ipc_gen++;
        g_p6_er_gen[d]    = g_ipc_gen;
        g_p6_er_die_id[d] = (uint8_t)die;
        g_p6_er_act_bm   |= (1u << d);
        mb->nand_er_cnt++;
        if (send_nand_erase_fast_ipc(ch, ce, lun, blk, (uint8_t)(HS2_ERASE_TAG_BASE + d), g_ipc_gen) != 0) {
            g_p6_er_act_bm &= ~(1u << d);
            p6_die_clr_busy(die);
            if (g_p6_er_err == 0u) g_p6_er_err = 0xFFFEu;
            g_p6_er_die_pl[d] = 4u;
        }
    }

    if (all_done && g_p6_er_act_bm == 0u) {
        if (g_p6_er_err == 0u) {
            emask[g_p6_er_z] |= (uint16_t)(1u << g_p6_er_sb);
        } else {
            g_p6_oz[g_p6_er_oz].err_st = (uint16_t)g_p6_er_err;
            p6_oz_try_complete_cqes(g_p6_er_oz);
        }
        g_p6_er_busy = 0u;
    }
}

static void p6_on_fast_erase_done(uint16_t st, uint8_t gen, uint32_t d) {
    if (!g_p6_er_busy || d >= 8u || (g_p6_er_act_bm & (1u << d)) == 0u || g_p6_er_gen[d] != gen) return;
    g_p6_er_act_bm &= ~(1u << d);
    p6_die_clr_busy(g_p6_er_die_id[d]);
    if (st != 0u && g_p6_er_err == 0u) g_p6_er_err = st;
    if (g_p6_er_die_pl[d] < 4u) g_p6_er_die_pl[d]++;
    g_p6_oz_dirty_bm |= (uint16_t)(1u << g_p6_er_oz);
    p6_kick_next_erase();
    zns_pump_queue();
}

static __attribute__((noinline)) int p6_hw_pool_has_room_for_mp4(uint32_t queued_ipc) {
    uint32_t q_cw  = queued_ipc << 6;
    uint32_t q_req = queued_ipc << 2;
    uint32_t lim = mmio_read32(0xa304000cu);
    uint32_t u01 = mmio_read32(0xa3040010u);
    uint32_t u23 = mmio_read32(0xa3040040u);
    uint32_t u45 = mmio_read32(0xa3040044u);
    uint32_t u67 = mmio_read32(0xa3040048u);
    uint32_t tot = mmio_read32(0xa3040028u) & 0xFFFFu;
    uint32_t p0  = u01 & 0x7FFFu;
    uint32_t p1  = (u01 >> 15) & 0x7FFFu;
    uint32_t p1m = (lim >> 15) & 0x7FFFu;
    uint32_t all = p0 + p1 +
        (u23 & 0x1FFFu) + ((u23 >> 16) & 0x1FFFu) +
        (u45 & 0x1FFFu) + ((u45 >> 16) & 0x1FFFu) +
        (u67 & 0x1FFFu) + ((u67 >> 16) & 0x1FFFu);
    volatile uint32_t *wp = (volatile uint32_t *)(BATCH_STATS_ADDR + 0x100u);
    if (p1 > wp[1]) wp[1] = p1;
    if (all > wp[2]) wp[2] = all;
    if (p1 + q_cw + 128u > p1m) { wp[4]++; return 0; }
    if (tot > 256u && (all + q_cw + 128u) > tot) { wp[4]++; return 0; }
    if (((mmio_read32(0xa30a000cu) >> 15) & 0x7FFFu) + q_req + 4u > 319u) return 0;
    if ((mmio_read32(0xa305000cu) & 0x7FFFu) + q_cw + 128u > 0x1800u) return 0;
    return 1;
}
static __attribute__((noinline)) int p6_wr_has_room(uint32_t wcap) {
    volatile uint32_t *wp = (volatile uint32_t *)(BATCH_STATS_ADDR + 0x100u);
    if (g_p6_wr_pending > wp[0]) wp[0] = g_p6_wr_pending;
    if (g_p6_wr_pending >= wcap) { wp[5]++; return 0; }
    volatile struct hs2_ring_hdr *hs2_hdr = (volatile struct hs2_ring_hdr *)HS2_RING_BASE;
    uint32_t q = (uint32_t)(g_p6_hs2_tx_cnt - hs2_hdr->rx_cnt);
    if (q > wp[3]) wp[3] = q;
    if (q >= 8u) { wp[6]++; return 0; }
    return p6_hw_pool_has_room_for_mp4(q);
}

static int wal_arm_open_intent(void);
static void p6_pump_hs2_writes(void) {
    if (!g_p6_er_busy && g_p6_oz_dirty_bm == 0u) return;
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    uint16_t *emask = (uint16_t *)ZONE_ERASED_MASK_ADDR;
    uint32_t wcap  = get_wr_pipe_cap();
    if (g_nand.op != NAND_OP_IDLE) return;
    /* Priority 1: Continue or start 8-die parallel per-sub_blk lazy erase without blocking other zones */
    if (g_p6_er_busy) {
        p6_kick_next_erase();
    } else {
        uint16_t dbm = g_p6_oz_dirty_bm & g_open_buf_bmp;
        for (uint32_t i = 0u; i < ZNS_OPEN_BUFS && dbm != 0u; i++) {
            if ((dbm & (1u << i)) == 0u) continue;
            dbm &= (uint16_t)~(1u << i);
            struct p6_oz_ctx *oz = &g_p6_oz[i];
            uint32_t z = oz->z;
            if (z >= ZNS_NUM_ZONES || oz->err_st != 0u || oz->foggy_sub >= oz->staged_wl) continue;
            uint32_t sb = swl_to_tier(oz->foggy_sub);
            if ((emask[z] & (1u << sb)) != 0u) {
                /* Prefetch-erase next tier 1 tier ahead (on disjoint dies!) so 12-tier erase never stalls streaming */
                uint32_t next_sb = ZNS_ZONE_TIERS;
                for (uint32_t t = 1u; t < ZNS_ZONE_TIERS; t++) {
                    if (oz->staged_wl > ((t - 1u) << 3) && (emask[z] & (1u << t)) == 0u) { next_sb = t; break; }
                }
                if (next_sb < ZNS_ZONE_TIERS) sb = next_sb;
                else continue;
            }
            g_p6_er_busy   = 1u;
            g_p6_er_z      = z;
            g_p6_er_sb     = sb;
            g_p6_er_die    = 0u;
            g_p6_er_oz     = i;
            g_p6_er_err    = 0u;
            g_p6_er_act_bm = 0u;
            for (uint32_t d = 0u; d < 8u; d++) g_p6_er_die_pl[d] = 0u;
            p6_kick_next_erase();
            break;
        }
    }

    /* Priority 2 & 3: Continuous multi-zone sliding window across dirty open zones!
     * Pace unread IPC 776 queue (g_p6_hs2_tx_cnt - hdr->rx_cnt) strictly < 16 (< 30 HS2 IPC pool)! */
    int progress = 1;
    int room_ok  = p6_wr_has_room(wcap);
    uint16_t still_dirty = 0u;
    while (progress && room_ok) {
        progress = 0;
        still_dirty = 0u;
        /* Pass A: Ready Pass-2 FINE WLs (drains FOGGY_RING & finishes zones) */
        for (uint32_t step = 0u; step < ZNS_OPEN_BUFS && room_ok; step++) {
            uint32_t bidx = (g_p6_wr_rr + step) & (ZNS_OPEN_BUFS - 1u);
            if ((g_open_buf_bmp & g_p6_oz_dirty_bm & (1u << bidx)) == 0u) continue;
            struct p6_oz_ctx *oz = &g_p6_oz[bidx];
            uint32_t z = oz->z;
            if (z >= ZNS_NUM_ZONES || oz->err_st != 0u) continue;
            uint64_t end_lba = (uint64_t)(z + 1u) << ZNS_ZONE_SHIFT;
            int closing = (oz->alloc_wp >= end_lba && oz->staged_wl >= (ZNS_ZONE_LBAS >> 6)) ? 1 : 0;
            uint32_t fine_tgt = compute_fine_target(zt[z].fine_end, zt[z].foggy_end, closing);
            if (oz->fine_sub < zt[z].fine_end) oz->fine_sub = zt[z].fine_end;
            while (oz->fine_sub < fine_tgt && !is_qlc_2pass_npg(rel_wl_to_npg(oz->fine_sub))) {
                oz->fine_sub++;
            }
            if (oz->fine_sub >= fine_tgt) continue;
            uint32_t w = oz->fine_sub;
            uint16_t ch, ce, lun, npg, sblks[4];
            map_swl_to_mp4(z, w, &ch, &ce, &lun, sblks, &npg);
            uint32_t die = p6_die_idx(ch, ce, lun);
            if (p6_die_is_busy(die) || g_p6_rd_die_cnt[die] != 0u) continue;
            uint32_t tag = P6_WR_WL_PIPE_MAX;
            for (uint32_t t = 0u; t < P6_WR_WL_PIPE_MAX; t++) {
                if (!g_p6_wr_pipe[t].active) { tag = t; break; }
            }
            if (tag >= P6_WR_WL_PIPE_MAX) break;
            g_ipc_gen++;
            g_p6_wr_pipe[tag].active  = 1u;
            g_p6_wr_pipe[tag].gen     = g_ipc_gen;
            g_p6_wr_pipe[tag].is_fine = 1u;
            g_p6_wr_pipe[tag].oz_idx   = (uint8_t)bidx;
            g_p6_wr_pipe[tag].die      = (uint16_t)die;
            g_p6_wr_pipe[tag].pre_slot = 0xFFFFu;
            g_p6_wr_pipe[tag].z        = z;
            g_p6_wr_pipe[tag].rel_wl   = w;
            if (send_nand_write_mp4_ipc(ch, ce, lun, sblks, npg,
                                        FOGGY_BUF(bidx, w), (uint8_t)tag, g_ipc_gen, 0u) == 0) {
                p6_die_set_busy(die);
                oz->fine_sub++;
                oz->in_flight++;
                g_p6_wr_pending++;
                g_p6_wr_rr = (bidx + 1u) & (ZNS_OPEN_BUFS - 1u);
                progress = 1;
                still_dirty |= (uint16_t)(1u << bidx);
                room_ok = p6_wr_has_room(wcap);
            } else {
                g_p6_wr_pipe[tag].active = 0u;
                oz->err_st = 0xFFFEu;
                p6_oz_try_complete_cqes(bidx);
            }
        }

        /* Pass B: Ready Pass-1 FOGGY / Edge WLs across dirty open zones */
        for (uint32_t step = 0u; step < ZNS_OPEN_BUFS && room_ok; step++) {
            uint32_t bidx = (g_p6_wr_rr + step) & (ZNS_OPEN_BUFS - 1u);
            if ((g_open_buf_bmp & g_p6_oz_dirty_bm & (1u << bidx)) == 0u) continue;
            struct p6_oz_ctx *oz = &g_p6_oz[bidx];
            uint32_t z = oz->z;
            if (z >= ZNS_NUM_ZONES || oz->err_st != 0u || oz->foggy_sub >= oz->staged_wl) continue;
            still_dirty |= (uint16_t)(1u << bidx);
            uint32_t w = oz->foggy_sub;
            if (w >= zt[z].fine_end + 480u) continue; /* never wrap 512-slot FOGGY_RING (96-die headroom above 384 lead!) */
            uint32_t sb = swl_to_tier(w);
            if ((emask[z] & (1u << sb)) == 0u) continue; /* awaiting lazy tier erase */
            /* Preserve N48R Deck-0 -> Deck-1 barrier across all 24 dies (swl 8448 = wl 352) */
            if (zt[z].fine_end < ZNS_DECK1_SWL && w >= ZNS_DECK1_SWL) continue;
            uint16_t ch, ce, lun, npg, sblks[4];
            map_swl_to_mp4(z, w, &ch, &ce, &lun, sblks, &npg);
            uint32_t die = p6_die_idx(ch, ce, lun);
            if (p6_die_is_busy(die) || g_p6_rd_die_cnt[die] != 0u) continue;
            uint32_t tag = P6_WR_WL_PIPE_MAX;
            for (uint32_t t = 0u; t < P6_WR_WL_PIPE_MAX; t++) {
                if (!g_p6_wr_pipe[t].active) { tag = t; break; }
            }
            if (tag >= P6_WR_WL_PIPE_MAX) break;
            uint8_t is_foggy = is_qlc_2pass_npg(npg) ? 1u : 0u;
            g_ipc_gen++;
            /* Pop matching zero-copy HostDMA->Pool-0 pre_slot for Pass-1 WL w (if staged) */
            struct p6_oz_pre *pr = &g_oz_pre[bidx];
            uint16_t pslot = 0xFFFFu;
            while (pr->q_head != pr->q_tail && pr->q_wl[pr->q_head & 7u] < w) {
                pre_slot_free_with_bids(pr->q_slot[pr->q_head & 7u]);
                pr->q_head++;
            }
            if (pr->q_head != pr->q_tail && pr->q_wl[pr->q_head & 7u] == w) {
                pslot = pr->q_slot[pr->q_head & 7u];
                pr->q_head++;
            }
            g_p6_wr_pipe[tag].active   = 1u;
            g_p6_wr_pipe[tag].gen      = g_ipc_gen;
            g_p6_wr_pipe[tag].is_fine  = 0u;
            g_p6_wr_pipe[tag].oz_idx   = (uint8_t)bidx;
            g_p6_wr_pipe[tag].die      = (uint16_t)die;
            g_p6_wr_pipe[tag].pre_slot = pslot;
            g_p6_wr_pipe[tag].z        = z;
            g_p6_wr_pipe[tag].rel_wl   = w;
            mb->nand_wr_cnt += 16u;
            if (send_nand_write_mp4_pre_ipc(ch, ce, lun, sblks, npg,
                                            FOGGY_BUF(bidx, w), (uint8_t)tag, g_ipc_gen, is_foggy, pslot) == 0) {
                p6_die_set_busy(die);
                oz->foggy_sub++;
                oz->in_flight++;
                g_p6_wr_pending++;
                g_p6_wr_rr = (bidx + 1u) & (ZNS_OPEN_BUFS - 1u);
                progress = 1;
                room_ok = p6_wr_has_room(wcap);
            } else {
                if (pslot < PRE_BID_SLOTS) pre_slot_free_with_bids(pslot);
                g_p6_wr_pipe[tag].active = 0u;
                g_p6_wr_pipe[tag].pre_slot = 0xFFFFu;
                oz->err_st = 0xFFFEu;
                p6_oz_try_complete_cqes(bidx);
            }
        }
    }
    if (room_ok && !g_p6_er_busy) {
        uint16_t rem = g_p6_oz_dirty_bm & g_open_buf_bmp;
        for (uint32_t i = 0u; i < ZNS_OPEN_BUFS && rem != 0u; i++) {
            if ((rem & (1u << i)) == 0u) continue;
            rem &= (uint16_t)~(1u << i);
            struct p6_oz_ctx *oz = &g_p6_oz[i];
            if (oz->in_flight != 0u || (still_dirty & (1u << i)) != 0u) continue;
            uint32_t z = oz->z;
            if (z < ZNS_NUM_ZONES && oz->err_st == 0u) {
                if (oz->foggy_sub < oz->staged_wl) continue;
                uint64_t end_lba = (uint64_t)(z + 1u) << ZNS_ZONE_SHIFT;
                int closing = (oz->alloc_wp >= end_lba && oz->staged_wl >= (ZNS_ZONE_LBAS >> 6)) ? 1 : 0;
                uint32_t ftgt = compute_fine_target(zt[z].fine_end, zt[z].foggy_end, closing);
                if (oz->fine_sub < ftgt) continue;
            }
            g_p6_oz_dirty_bm &= (uint16_t)~(1u << i);
        }
    }
}

static void p6_wr_dma_done_cb(uint32_t unused_r0, uint32_t slot_id) {
    (void)unused_r0;
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    uint32_t widx = (slot_id < 512u) ? (uint32_t)g_p6_slot_wr_dma[slot_id] : P6_WR_DMA_SLOTS;
    if (widx >= P6_WR_DMA_SLOTS || !g_p6_wr_dma[widx].active) return;
    struct p6_wr_dma_slot *wd = &g_p6_wr_dma[widx];
    mb->prof_dma_ticks += (gfrc_lo() - wd->t0);

    uint32_t bidx      = wd->oz;
    uint64_t slba      = wd->slba;
    uint32_t nlb       = wd->nlb;
    uint32_t is_q2     = wd->is_q2;
    uint32_t is_append = wd->is_append;
    wd->active         = 0u;
    struct p6_oz_ctx *oz = &g_p6_oz[bidx];
    uint32_t z = oz->z;

    /* Direct O(nlb) HostDMA -> FOGGY_BUF(bidx, rel_wl) staging with 6-way async HW-DMA! */
    uint32_t rec  = FW_SLOT_LOOKUP(0x10029160u, slot_id);
    uint32_t node = rec + 0x18u;
    uint32_t opt_dis = ((volatile uint32_t *)BATCH_STATS_ADDR)[75];
    uint32_t pre_en  = ((opt_dis & 2u) != 0u) ? 1u : 0u; /* default OFF: APEX burst hits 576 MB/s w/ zero Pool-0 pressure */
    uint32_t u01 = pre_en ? mmio_read32(0xa3040010u) : 0xFFFFFFFFu;
    uint32_t p0_used  = u01 & 0x7FFFu;
    uint32_t tot_used = p0_used + ((u01 >> 15) & 0x7FFFu);
    struct p6_oz_pre *pr = &g_oz_pre[bidx];
    uint32_t i = 0u;
    while (i < nlb) {
        uint64_t cur_lba = slba + (uint64_t)i;
        uint32_t cur_wl  = (uint32_t)(cur_lba >> 6);
        uint32_t rel_wl  = (uint32_t)((cur_lba & (uint64_t)ZNS_ZONE_MASK) >> 6);
        uint32_t off_wl  = (uint32_t)(cur_lba & 63u);
        uint32_t rem     = nlb - i;
        uint32_t space   = 64u - off_wl;
        uint32_t take    = (rem < space) ? rem : space;
        uint32_t fbuf    = FOGGY_BUF(bidx, rel_wl);
        if (!wbuf_any(&zt[z])) {
            zt[z].wbuf_wl = cur_wl;
        }
        if (pre_en) {
            if (pr->acc_slot < PRE_BID_SLOTS && pr->acc_wl != rel_wl) {
                pre_slot_free_with_bids(pr->acc_slot);
                pr->acc_slot = 0xFFu;
                pr->acc_wl   = 0xFFFFFFFFu;
                pr->acc_cnt  = 0u;
            }
            if (off_wl == 0u && pr->acc_slot >= PRE_BID_SLOTS &&
                p0_used < 960u && tot_used < 2112u && (uint8_t)(pr->q_tail - pr->q_head) < 2u) {
                uint8_t s = pre_slot_alloc();
                if (s < PRE_BID_SLOTS) {
                    volatile uint16_t *pb = (volatile uint16_t *)(PRE_BID_TBL_ADDR + ((uint32_t)s << 7));
                    for (uint32_t j = 0u; j < 64u; j++) pb[j] = 0xFFFFu;
                    pr->acc_slot = s;
                    pr->acc_wl   = rel_wl;
                    pr->acc_cnt  = 0u;
                }
            }
        }
        volatile uint16_t *acc_pb = (pr->acc_slot < PRE_BID_SLOTS && pr->acc_wl == rel_wl)
            ? (volatile uint16_t *)(PRE_BID_TBL_ADDR + ((uint32_t)pr->acc_slot << 7)) : (volatile uint16_t *)0;
        uint32_t enc_dst_base[2] = { 0u, 0u };
        uint32_t fast_dma = (mb->copy_mode == 2u) ? 1u : 0u;
        uint32_t pipe_dma = (fast_dma && ((opt_dis & 1u) == 0u)) ? 1u : 0u;
        if (fast_dma) FW_DMA_ENCODE_ADDR((uint32_t)enc_dst_base, fbuf);
        uint32_t t_cp0 = gfrc_lo();
        if (pipe_dma) {
            uint32_t node_start = node;
            for (uint32_t k = 0u; k < take; k++) {
                node = *(volatile uint32_t *)(node + 4u);
                g_hs0_wr_bids[k] = (uint16_t)(*(volatile uint32_t *)(node + 8u) >> 16);
            }
            uint32_t need_fb = 0u;
            uint32_t apex_ok = 0u;
            if ((opt_dis & 8u) == 0u) {
                for (uint32_t sp = 0u; sp < 1024u && *(volatile uint32_t *)0x80019d00u != 0xFFu; sp++) {
                    __asm__ volatile ("nop" ::: "memory");
                }
                ((fn_void_0)0x00002c38u)();
                if (*(volatile uint32_t *)0x80019d00u == 0xFFu) {
                    uint32_t sh = *(volatile uint32_t *)0x8001e888u & ~0x00100000u;
                    *(volatile uint32_t *)0x8001e888u = sh;
                    __asm__ volatile ("st.di %0, [%1]" :: "r"(sh), "r"(0xa001203cu) : "memory");
                    __asm__ volatile ("dsync" ::: "memory");
                    apex_ok = 1u;
                }
                ((fn_void_0)0x00002c40u)();
            }
            if (apex_ok) {
                uint32_t *tx_desc = *(uint32_t * volatile *)0x8001afb8u;
                volatile uint32_t *rx_st = (volatile uint32_t *)0x8001afd0u;
                uint32_t d1_w1 = (enc_dst_base[1] & 0x1Fu) | 0x20u;
                uint32_t d1_w4 = 4096u | ((enc_dst_base[1] & 0x20u) << 11);
                uint32_t pushed = 0u, popped = 0u, rcnt = 0u, guard = 0u;
                while ((pushed < take || popped < take) && guard < 4000000u) {
                    if (pushed < take && (pushed - popped) < 12u) {
                        uint32_t src0 = (uint32_t)g_hs0_wr_bids[pushed] * 0x1300u;
                        tx_desc[0] = enc_dst_base[0] + ((off_wl + pushed) << 12);
                        tx_desc[1] = d1_w1;
                        tx_desc[2] = src0 << 12;
                        tx_desc[3] = (src0 >> 20) | 0x00060000u | ((pushed & 0xFu) << 22);
                        tx_desc[4] = d1_w4;
                        if (((fn_u32_2)0x20dcb068u)(0x8001afb0u, 0u) != 0u) pushed++;
                    }
                    if (popped < pushed) {
                        if (((fn_u32_2)0x00011cb8u)(0x8001b028u, (uint32_t)&rcnt) != 0u) {
                            if ((rx_st[0] & 0x0FE00000u) != 0u || (((volatile uint8_t *)rx_st)[23] & 8u) != 0u) {
                                need_fb = 1u;
                            }
                            popped++;
                        }
                    }
                    guard++;
                }
                if (popped < take) need_fb = 1u;
                ((fn_void_0)0x00002c38u)();
                ((fn_u32_2)0x00015d80u)(20u, 0u);
                ((fn_void_0)0x00002c40u)();
            } else {
                need_fb = 1u;
            }
            uint32_t n2 = node_start;
            if (need_fb) ((volatile uint32_t *)BATCH_STATS_ADDR)[74]++;
            for (uint32_t k = 0u; k < take; k++) {
                n2 = *(volatile uint32_t *)(n2 + 4u);
                uint16_t bid = (uint16_t)(*(volatile uint32_t *)(n2 + 8u) >> 16);
                if (need_fb) {
                    uint32_t src = 0x20000000u + (uint32_t)bid * 0x1300u;
                    uint32_t dst = fbuf + ((off_wl + k) << 12);
                    fast_copy_from_host_4k(dst, src, slot_id);
                }
                if (acc_pb && bid < 2970u) {
                    acc_pb[off_wl + k] = bid;
                    *(volatile uint32_t *)(n2 + 8u) |= 0xFFFF0000u; /* detach Pool-0 BID after DMA settled! */
                    pr->acc_cnt++;
                    p0_used++; tot_used++;
                }
                wbuf_set(&zt[z], off_wl + k);
            }
        } else {
            for (uint32_t k = 0u; k < take; k++) {
                node = *(volatile uint32_t *)(node + 4u);
                uint16_t bid = (uint16_t)(*(volatile uint32_t *)(node + 8u) >> 16);
                uint32_t src = 0x20000000u + (uint32_t)bid * 0x1300u;
                uint32_t dst = fbuf + ((off_wl + k) << 12);
                if (fast_dma) {
                    if (FW_HW_MEM_DMA(enc_dst_base[0] + ((off_wl + k) << 12), enc_dst_base[1], 1u,
                                      (uint32_t)bid * 0x1300u, 0u, 1u, 4096u, 0u, slot_id) != 0x0Bu) {
                        fast_copy_from_host_4k(dst, src, slot_id);
                    }
                } else {
                    fast_copy_from_host_4k(dst, src, slot_id);
                }
                if (acc_pb && bid < 2970u) {
                    acc_pb[off_wl + k] = bid;
                    *(volatile uint32_t *)(node + 8u) |= 0xFFFF0000u; /* detach Pool-0 BID for zero-copy Foggy! */
                    pr->acc_cnt++;
                    p0_used++; tot_used++;
                }
                wbuf_set(&zt[z], off_wl + k);
            }
        }
        if (fast_dma) mb->prof_copy_ticks += (gfrc_lo() - t_cp0);
        if (wbuf_full(&zt[z])) {
            wbuf_clear(&zt[z]);
            oz->staged_wl = rel_wl + 1u;
            g_p6_oz_dirty_bm |= (uint16_t)(1u << bidx);
            if (pr->acc_slot < PRE_BID_SLOTS) {
                if (pr->acc_cnt == 64u && pr->acc_wl == rel_wl) {
                    __asm__ volatile ("dsync" ::: "memory");
                    pr->q_wl[pr->q_tail & 7u]   = rel_wl;
                    pr->q_slot[pr->q_tail & 7u] = pr->acc_slot;
                    pr->q_tail++;
                    pr->acc_slot = 0xFFu;
                    pr->acc_wl   = 0xFFFFFFFFu;
                    pr->acc_cnt  = 0u;
                } else {
                    pre_slot_free_with_bids(pr->acc_slot);
                    pr->acc_slot = 0xFFu;
                    pr->acc_wl   = 0xFFFFFFFFu;
                    pr->acc_cnt  = 0u;
                }
            }
        }
        i += take;
    }
    uint64_t zslba = (uint64_t)z << ZNS_ZONE_SHIFT;
    struct p6_wr_cqe *cqe = &oz->cqe_q[oz->cqe_tail & (OZ_CQE_Q_SIZE - 1u)];
    cqe->slot_id     = (uint16_t)slot_id;
    cqe->is_q2       = (uint8_t)is_q2;
    cqe->is_append   = (uint8_t)is_append;
    cqe->slba_rel    = (uint32_t)(slba - zslba);
    cqe->end_lba_rel = (uint32_t)(slba + (uint64_t)nlb - zslba);
    cqe->need_wl     = oz->staged_wl;
    oz->cqe_tail++;
    oz->dma_busy     = 0u;
    g_p6_wr_slots_active++;

    FW_HOST_DMA_FREE(slot_id);
    if (g_p6_wr_dma_cnt > 0u) g_p6_wr_dma_cnt--;
    volatile uint32_t *st = (volatile uint32_t *)BATCH_STATS_ADDR;
    st[0]++;
    st[1]++;
    if (g_p6_wr_pending > st[2]) st[2] = g_p6_wr_pending;

    p6_oz_try_complete_cqes(bidx);
    if (!g_in_dma_svc) {
        zns_drain_q1_fifo();
        zns_pump_queue();
    }
}

static __attribute__((noinline)) void p6_admit_from_io_q(void) {
    if (g_io_head == g_io_tail) { g_io_q_nonrd = 0u; return; }
    if (g_p6_rd_active >= RD_CTX_MAX && g_io_q_nonrd == 0u) return;
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    uint32_t win = g_cur_win;
    uint32_t prev_ok_z = 0xFFFFFFFFu;
    uint32_t blocked_z[8];
    uint32_t n_blocked = 0u;
    uint32_t off = 0u;
    while (off < (uint32_t)(g_io_tail - g_io_head) && off < 32u) {
        uint16_t entry = g_io_q[(g_io_head + off) & (IO_Q_SIZE - 1u)];
        uint32_t slot  = (uint32_t)(entry & 0x7FFFu);
        uint32_t is_q2 = (uint32_t)((entry >> 15) & 1u);
        uint32_t *sqe  = (uint32_t *)(SQE_SRAM_BASE + (slot << 6));
        uint32_t op    = sqe[0] & 0xFFu;
        uint32_t nsid  = sqe[1];

        /* Barrier or non-fast-path op: stop scanning past it so barriers stay strictly ordered */
        if (nsid != 1u || (op != 0x02u && op != 0x01u && op != 0x7Du)) {
            break;
        }
        uint32_t nlb = (sqe[4] & 0xFFFFu) + 1u;
        if ((op == 0x01u || op == 0x7Du) && (sqe[4] & 0x40000000u) != 0u) {
            break; /* FUA write/append runs through barrier path + SLC WAL commit */
        }
        if (nlb > win) {
            break; /* rare > 128 KiB I/O falls back to barrier path */
        }
        uint64_t slba = ((uint64_t)sqe[3] << 32) | (uint64_t)sqe[2];
        uint32_t z    = (slba < ZNS_TOTAL_LBAS) ? (uint32_t)(slba >> ZNS_ZONE_SHIFT) : 0xFFFFFFFFu;

        int is_blocked = 0;
        for (uint32_t b = 0u; b < n_blocked; b++) {
            if (blocked_z[b] == z) { is_blocked = 1; break; }
        }
        if (is_blocked) { off++; continue; }

        /* Fast-path concurrent READ (0x02): admit up to RD_CTX_MAX (8) slots! */
        if (op == 0x02u) {
            if (g_p6_rd_active >= RD_CTX_MAX) { off++; continue; }
            if (g_p6_rd_active == (RD_CTX_MAX - 1u) && nlb == 32u && (slba & 31ull) == 0ull &&
                (off + 1u) < (uint32_t)(g_io_tail - g_io_head)) {
                uint16_t e2 = g_io_q[(g_io_head + off + 1u) & (IO_Q_SIZE - 1u)];
                uint32_t *sq2 = (uint32_t *)(SQE_SRAM_BASE + (((uint32_t)(e2 & 0x7FFFu)) << 6));
                if ((sq2[0] & 0xFFu) == 0x02u && ((sq2[4] & 0xFFFFu) + 1u) == 32u &&
                    ((((uint64_t)sq2[3] << 32) | (uint64_t)sq2[2]) == (slba ^ 32ull))) {
                    break; /* hold 1 slot so 4-plane pair admits together instead of splitting into 2pl */
                }
            }
            if (!bm64_any(g_p6_rd_free_ctx_bm)) { off++; continue; }
            uint32_t c = bm64_ctz(g_p6_rd_free_ctx_bm);
            io_q_remove_at(off);
            if (g_io_cnt_sram < 16u) {
                p6_log_io_cmd(slot, is_q2, sqe);
                g_io_cnt_sram = mb->io_count;
            } else {
                g_io_cnt_sram++;
                sqe[0x20 / 4] = 0u;
                *(uint16_t *)((uint8_t *)sqe + 0x24) = 0u;
                *(uint8_t *)(ERR_LOG_BASE + slot * 0x14u + 0x10u) = 0u;
            }
            g_rd_cnt_sram++;
            if (slba >= ZNS_TOTAL_LBAS || (uint64_t)nlb > (ZNS_TOTAL_LBAS - slba)) {
                zns_fail_slot_one(slot, is_q2, NVME_SC_LBA_RANGE);
                continue;
            }
            if (z != (uint32_t)((slba + (uint64_t)nlb - 1u) >> ZNS_ZONE_SHIFT)) {
                zns_fail_slot_one(slot, is_q2, NVME_SC_ZONE_BOUNDARY_ERR);
                continue;
            }
            if (z != prev_ok_z) {
                if (zt[z].state == ZS_OFFLINE) {
                    zns_fail_slot_one(slot, is_q2, NVME_SC_ZONE_IS_OFFLINE);
                    continue;
                }
                prev_ok_z = z;
            }
            uint32_t nbytes = nlb << 12;
            uint32_t prp1   = mmio_read32(0xa1410020u + (slot << 7));
            if (nbytes > 8192u && (prp1 & 0xFFFu) != 0u) {
                zns_fail_slot_one(slot, is_q2, NVME_SC_INVALID_FIELD);
                continue;
            }

            struct p6_rd_ctx *rc = &g_p6_rd_ctx[c];
            rc->state     = RD_STATE_READING;
            rc->is_q2     = (uint8_t)is_q2;
            rc->pad[0]    = ((prp1 & 0xFFFu) == 0u) ? 1u : 0u;
            rc->slot_id   = (uint16_t)slot;
            rc->err_st    = 0u;
            rc->slba      = slba;
            rc->nlb       = nlb;
            rc->next_lba  = 0u;
            rc->rem_pages = 0u;
            {
                uint32_t *bp = (uint32_t *)rc->lba_bids;
                uint32_t nw  = (nlb + 1u) >> 1;
                for (uint32_t k = 0u; k < nw; k++) bp[k] = 0xFFFFFFFFu;
                uint32_t *kp = (uint32_t *)rc->lba_kind;
                uint32_t nk  = (nlb + 3u) >> 2;
                for (uint32_t k = 0u; k < nk; k++) kp[k] = 0u;
            }
            bm64_clr(g_p6_rd_free_ctx_bm, c);
            g_p6_rd_active++;
            bm64_set(g_p6_rd_need_sub_bm, c);
            continue;
        }

        /* Fast-path concurrent WRITE (0x01) / ZONE APPEND (0x7D) across all 16 open zones! */
        if (g_p6_rd_hs1_cnt > 0u) {
            zns_drain_hs1_cq();
            if (g_p6_rd_hs1_cnt > 0u) {
                g_hs1_defer_for_wr = 1u;
                if (n_blocked < 8u) blocked_z[n_blocked++] = z;
                off++;
                continue;
            }
            g_hs1_defer_for_wr = 0u;
        }
        if (g_p6_wr_dma_cnt >= P6_MAX_CONC_WR_DMA ||
            (g_p6_rd_dma_cnt + g_p6_wr_dma_cnt) >= P6_MAX_CONC_TOT_DMA) {
            if (n_blocked < 8u) blocked_z[n_blocked++] = z;
            off++;
            continue;
        }
        uint32_t p0_used = mmio_read32(0xa3040010u) & 0x7FFFu;
        uint32_t p0_lim  = mmio_read32(0xa304000cu) & 0x7FFFu;
        if (p0_lim < 256u) p0_lim = 512u;
        if (p0_used + nlb + 64u > p0_lim) {
            if (n_blocked < 8u) blocked_z[n_blocked++] = z;
            off++;
            continue;
        }
        uint32_t widx = P6_WR_DMA_SLOTS;
        for (uint32_t k = 0u; k < P6_WR_DMA_SLOTS; k++) {
            if (!g_p6_wr_dma[k].active) { widx = k; break; }
        }
        if (widx >= P6_WR_DMA_SLOTS) {
            if (n_blocked < 8u) blocked_z[n_blocked++] = z;
            off++;
            continue;
        }
        if (slba >= ZNS_TOTAL_LBAS) {
            io_q_remove_at(off);
            p6_log_io_cmd(slot, is_q2, sqe);
            mb->write_cnt++;
            zns_fail_slot_one(slot, is_q2, NVME_SC_LBA_RANGE);
            continue;
        }
        uint64_t zslba   = (uint64_t)z << ZNS_ZONE_SHIFT;
        uint64_t end_lba = zslba + (uint64_t)ZNS_ZONE_LBAS;
        uint8_t  bidx    = zt[z].buf_idx;
        uint64_t cur_wp  = (bidx < ZNS_OPEN_BUFS && g_p6_oz[bidx].z == z) ? g_p6_oz[bidx].alloc_wp : zt[z].wp;
        int is_append    = (op == 0x7Du) ? 1 : 0;

        /* Check per-zone dma_busy, ring & CQE backpressure BEFORE popping from g_io_q */
        if (bidx < ZNS_OPEN_BUFS && g_p6_oz[bidx].z == z) {
            struct p6_oz_ctx *oz = &g_p6_oz[bidx];
            uint32_t after_wl = (uint32_t)(((cur_wp + (uint64_t)nlb - zslba) + 63u) >> 6);
            if (oz->dma_busy || (uint8_t)(oz->cqe_tail - oz->cqe_head) >= OZ_CQE_Q_SIZE ||
                after_wl > zt[z].fine_end + 496u || oz->err_st != 0u) {
                if (n_blocked < 8u) blocked_z[n_blocked++] = z;
                off++;
                continue;
            }
        }

        /* Pop and validate ZNS write/append semantics */
        io_q_remove_at(off);
        p6_log_io_cmd(slot, is_q2, sqe);
        mb->write_cnt++;
        if (zt[z].state == ZS_OFFLINE) {
            zns_fail_slot_one(slot, is_q2, NVME_SC_ZONE_IS_OFFLINE);
            continue;
        }
        uint64_t actual_slba = slba;
        if (is_append) {
            if (slba != zslba) { zns_fail_slot_one(slot, is_q2, NVME_SC_INVALID_FIELD); continue; }
            if (zt[z].state == ZS_FULL || cur_wp >= end_lba) { zns_fail_slot_one(slot, is_q2, NVME_SC_ZONE_IS_FULL); continue; }
            actual_slba = cur_wp;
            if ((uint64_t)nlb > (end_lba - actual_slba)) { zns_fail_slot_one(slot, is_q2, NVME_SC_ZONE_BOUNDARY_ERR); continue; }
        } else {
            if (zt[z].state == ZS_FULL || cur_wp >= end_lba) { zns_fail_slot_one(slot, is_q2, NVME_SC_ZONE_IS_FULL); continue; }
            if (slba != cur_wp) { zns_fail_slot_one(slot, is_q2, NVME_SC_ZONE_INVALID_WRITE); continue; }
            if ((uint64_t)nlb > (end_lba - actual_slba)) { zns_fail_slot_one(slot, is_q2, NVME_SC_ZONE_BOUNDARY_ERR); continue; }
        }
        uint32_t nbytes = nlb << 12;
        uint32_t prp1   = mmio_read32(0xa1410020u + (slot << 7));
        if (nbytes > 8192u && (prp1 & 0xFFFu) != 0u) {
            zns_fail_slot_one(slot, is_q2, NVME_SC_INVALID_FIELD);
            continue;
        }
        uint8_t prev_state = zt[z].state;
        if (prev_state == ZS_EMPTY) {
            if (g_active_zones >= ZNS_OPEN_BUFS) { zns_fail_slot_one(slot, is_q2, NVME_SC_ZONE_TOO_MANY_ACT); continue; }
            if (g_open_zones >= ZNS_OPEN_BUFS)   { zns_fail_slot_one(slot, is_q2, NVME_SC_ZONE_TOO_MANY_OPEN); continue; }
        } else if (prev_state == ZS_CLOSED && g_open_zones >= ZNS_OPEN_BUFS) {
            zns_fail_slot_one(slot, is_q2, NVME_SC_ZONE_TOO_MANY_OPEN);
            continue;
        }
        uint32_t apgs = (nlb < 2u) ? 2u : nlb;
        sqe[0x28 / 4] = nbytes;
        if (!FW_HOST_DMA_ALLOC(slot, apgs << 12, nbytes)) {
            zns_fail_slot_one(slot, is_q2, NVME_SC_INTERNAL_ERROR);
            continue;
        }
        bidx = alloc_zone_buf(z);
        if (bidx >= ZNS_OPEN_BUFS) {
            FW_HOST_DMA_FREE(slot);
            zns_fail_slot_one(slot, is_q2, NVME_SC_ZONE_TOO_MANY_ACT);
            continue;
        }
        if (prev_state == ZS_EMPTY) {
            g_active_zones++;
            g_open_zones++;
            zt[z].state = ZS_IMP_OPEN;
        } else if (prev_state == ZS_CLOSED) {
            g_open_zones++;
            zt[z].state = ZS_IMP_OPEN;
        }
        g_p6_oz[bidx].alloc_wp    = actual_slba + (uint64_t)nlb;
        g_p6_oz[bidx].dma_busy    = 1u;
        g_p6_wr_dma[widx].active    = 1u;
        g_p6_wr_dma[widx].oz        = bidx;
        g_p6_wr_dma[widx].is_q2     = (uint8_t)is_q2;
        g_p6_wr_dma[widx].is_append = (uint8_t)is_append;
        g_p6_wr_dma[widx].slot_id   = (uint16_t)slot;
        g_p6_wr_dma[widx].nlb       = (uint16_t)nlb;
        g_p6_wr_dma[widx].slba      = actual_slba;
        g_p6_wr_dma[widx].t0        = gfrc_lo();
        g_p6_slot_wr_dma[slot]      = (uint8_t)widx;
        g_p6_wr_dma_cnt++;
        FW_REG_DMA_CB((uint32_t)p6_wr_dma_done_cb, slot);
        FW_HOST_DMA_XFER(slot, 0u);
    }
    if (g_p6_rd_active == 0u && g_io_cnt_sram >= 16u) {
        mb->io_count    = g_io_cnt_sram;
        mb->read_cnt    = g_rd_cnt_sram;
        mb->nand_rd_cnt = g_nand_rd_cnt_sram;
    }
}

static int p6_needs_open_intent(void) {
    if (g_p6_oz_dirty_bm == 0u) return 0;
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    volatile struct wal_cfg *wcfg = (volatile struct wal_cfg *)WAL_CFG_ADDR;
    if (wcfg->magic != WAL_CFG_MAGIC || wcfg->next_seq <= 1ull || wcfg->intent_armed != 0u) return 0;
    for (uint32_t i = 0u; i < ZNS_OPEN_BUFS; i++) {
        if ((g_open_buf_bmp & g_p6_oz_dirty_bm & (1u << i)) == 0u) continue;
        struct p6_oz_ctx *oz = &g_p6_oz[i];
        uint32_t z = oz->z;
        if (z < ZNS_NUM_ZONES && oz->err_st == 0u) {
            uint32_t ftgt = compute_fine_target(zt[z].fine_end, zt[z].foggy_end, 0);
            uint32_t fs   = (oz->fine_sub < zt[z].fine_end) ? zt[z].fine_end : oz->fine_sub;
            while (fs < ftgt && !is_qlc_2pass_npg(rel_wl_to_npg(fs))) fs++;
            if (oz->foggy_sub < oz->staged_wl || fs < ftgt) return 1;
        }
    }
    return 0;
}

static void p6_pump_step(void) {
    if (g_nand.op != NAND_OP_IDLE) return;
    for (uint32_t pass = 0u; pass < 2u; pass++) {
        p6_pump_host_dma();
        if (p6_needs_open_intent()) {
            if (!g_p6_er_busy && g_p6_wr_pending == 0u && g_p6_rd_pending == 0u &&
                g_p6_rd_dma_cnt == 0u && g_p6_rd_hs1_cnt == 0u && g_p6_wr_dma_cnt == 0u) {
                wal_arm_open_intent();
            }
            return;
        }
        p6_admit_from_io_q();
        p6_pump_hs3_reads();
        if (p6_needs_open_intent()) {
            if (!g_p6_er_busy && g_p6_wr_pending == 0u && g_p6_rd_pending == 0u &&
                g_p6_rd_dma_cnt == 0u && g_p6_rd_hs1_cnt == 0u && g_p6_wr_dma_cnt == 0u) {
                wal_arm_open_intent();
            }
            p6_pump_host_dma();
            return;
        }
        if (g_p6_oz_dirty_bm || g_p6_wr_pending || g_p6_er_busy) p6_pump_hs2_writes();
        p6_pump_host_dma();
        /* If HS1 is the sole remaining async work, drain until HS1 empties OR new async work starts! */
        if (g_p6_rd_hs1_cnt > 0u && g_p6_rd_pending == 0u &&
            g_p6_rd_dma_cnt == 0u && g_p6_wr_dma_cnt == 0u &&
            g_p6_wr_pending == 0u && !g_p6_rd_retry_active) {
            uint32_t tw0 = gfrc_lo();
            while (g_p6_rd_hs1_cnt > 0u && g_p6_rd_pending == 0u &&
                   g_p6_rd_dma_cnt == 0u && g_p6_wr_dma_cnt == 0u &&
                   g_p6_wr_pending == 0u && !g_p6_rd_retry_active &&
                   (uint32_t)(gfrc_lo() - tw0) < 4000000u) {
                if (zns_drain_hs1_cq() > 0u) {
                    zns_drain_q1_fifo();
                    p6_admit_from_io_q();
                    p6_pump_hs3_reads();
                    if (g_p6_oz_dirty_bm || g_p6_wr_pending || g_p6_er_busy) p6_pump_hs2_writes();
                    p6_pump_host_dma();
                    tw0 = gfrc_lo();
                }
            }
        }
        break;
    }
}

__attribute__((noinline)) static void p6_rd_finish_tag(uint32_t tag) {
    struct p6_rd_pipe *rp = &g_p6_rd_pipe[tag];
    uint32_t ci           = rp->ctx_idx;
    struct p6_rd_ctx  *rc = &g_p6_rd_ctx[ci];
    rp->active   = 0u;
    rp->retry_st = 0u;
    g_p6_rd_free_bm[tag >> 5] |= (1u << (tag & 31u));
    if (rc->rem_pages > 0u) rc->rem_pages--;
    if (rc->rem_pages == 0u && rc->next_lba >= rc->nlb) {
        rc->state = RD_STATE_WAIT_DMA;
        bm64_set(g_p6_rd_wait_dma_bm, ci);
    }
}

static void p6_on_hs3_done(uint16_t st, uint8_t gen, uint32_t tag,
                           const uint16_t in_bids[4], uint8_t bids_ok) {
    if (tag >= P6_RD_PIPE_MAX || !g_p6_rd_pipe[tag].active || g_p6_rd_pipe[tag].gen != gen) {
        if (bids_ok) free_pool0_bids_ex(in_bids, bids_ok >= 2u ? 1u : 0u);
        return;
    }
    struct p6_rd_pipe *rp = &g_p6_rd_pipe[tag];
    if (g_p6_rd_die_cnt[rp->die] > 0u) g_p6_rd_die_cnt[rp->die]--;
    uint32_t ch = ((uint32_t)rp->die >> 5) & 7u;
    if (g_p6_ch_rd_cnt[ch] > 0u && --g_p6_ch_rd_cnt[ch] == 0u && g_p6_rd_active_ch_cnt > 0u) {
        g_p6_rd_active_ch_cnt--;
    }
    uint32_t c            = rp->ctx_idx;
    struct p6_rd_ctx  *rc = &g_p6_rd_ctx[c];
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    uint16_t bids[4]      = { in_bids[0], in_bids[1], in_bids[2], in_bids[3] };
    uint32_t sched_retry  = 0u;
    uint32_t retry_mode   = (st != 0u || rp->retry_st != 0u) ? *(volatile uint32_t *)0x42206FECu : 0u;
    uint32_t in_trim_ret  = (retry_mode != 0u && rp->retry_st == 4u) ? 1u : 0u;
    if (rp->retry_st == 9u) {
        p6_die_clr_busy(g_p6_rd_retry_die);
        g_p6_rd_retry_active = 0u;
        if (g_p6_rd_retry_cnt > 0u) g_p6_rd_retry_cnt--;
        if (st == 0u) (*(volatile uint32_t *)(BATCH_STATS_ADDR + 40u))++;
    }
    if (st == 0xFF02u && rp->retry_st == 0u && retry_mode != 0u) {
        uint16_t tch, tce, tlun, tblk, tnpg;
        map_page_to_nand(rp->gpage, &tch, &tce, &tlun, &tblk, &tnpg);
        rp->orig_trim  = rd_trim_get(rd_trim_key_npg(rp->die, tnpg));
        rp->retry_st   = 1u;
        rp->retry_step = 0u;
        g_p6_rd_retry_cnt++;
        sched_retry    = 1u;
    } else if (!in_trim_ret && st != 0u) {
        mb->nand_err_cnt++;
        if (mb->nand_first_err_st == 0u) mb->nand_first_err_st = st;
        if (rc->err_st == 0u) rc->err_st = st;
    }

    if (bids_ok && st == 0u) {
        uint8_t  kd = (bids_ok >= 2u) ? 3u : 0u;
        uint32_t nl = rp->n_lbas;
        for (uint32_t k = 0u; k < nl; k++) {
            uint32_t cw_i = rp->cw[k];
            uint16_t bid  = bids[cw_i];
            if (bid != 0xFFFFu) {
                rc->lba_bids[rp->dma_idx[k]] = bid;
                rc->lba_kind[rp->dma_idx[k]] = kd;
                bids[cw_i] = 0xFFFFu;
            } else if (rc->err_st == 0u) {
                rc->err_st = 0xFFFBu;
            }
        }
        if (nl < 4u) free_pool0_bids_ex(bids, bids_ok >= 2u ? 1u : 0u);
    } else {
        if (bids_ok) free_pool0_bids_ex(bids, bids_ok >= 2u ? 1u : 0u);
        if (!sched_retry && !in_trim_ret && st == 0u) {
            if (rc->err_st == 0u) rc->err_st = 0xFFFBu;
        }
    }

    if (g_p6_rd_pending > 0u) g_p6_rd_pending--;
    if (in_trim_ret) {
        if (st == 0u) {
            /* Sticky success: keep winning trim active on (die,wlg,sp), ZERO restore overhead! */
            (*(volatile uint32_t *)(BATCH_STATS_ADDR + 40u))++;
            p6_die_clr_busy(g_p6_rd_retry_die);
            g_p6_rd_retry_active = 0u;
            if (g_p6_rd_retry_cnt > 0u) g_p6_rd_retry_cnt--;
            p6_rd_finish_tag(tag);
        } else if (st == 0xFF02u && rp->retry_step == 0xFFu) {
            rp->retry_step = 0u;
            rp->retry_st   = 2u;
        } else if (st == 0xFF02u && (rp->retry_step + 1u) < RD_TRIM_STEPS) {
            rp->retry_step++;
            rp->retry_st   = 2u;
        } else {
            g_p6_rd_retry_err = st;
            rp->retry_st      = 6u;
        }
    } else if (!sched_retry) {
        p6_rd_finish_tag(tag);
    }
}

static void p6_on_trim_done(uint16_t st, uint8_t gen) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    if (!g_p6_rd_retry_active || g_p6_rd_retry_tag >= P6_RD_PIPE_MAX || gen != g_p6_rd_retry_gen) return;
    struct p6_rd_pipe *rp = &g_p6_rd_pipe[g_p6_rd_retry_tag];
    uint16_t ch, ce, lun, blk, npg;
    map_page_to_nand(rp->gpage, &ch, &ce, &lun, &blk, &npg);
    uint32_t tk = rd_trim_key_npg(g_p6_rd_retry_die, npg);
    if (rp->retry_st == 3u) {
        if (st == 0u) {
            rd_trim_set(tk, g_p6_rd_retry_cand);
            rp->retry_st = 7u; /* READY_FOR_READ */
        } else if (st == 0xFFF9u || st == 0xFFFAu) {
            rp->retry_st = 2u; /* retry trim set after transient REQ/BD pressure */
        } else {
            g_p6_rd_retry_err = 0xFF02u;
            rp->retry_st      = 6u; /* restore baseline before failing */
        }
    } else if (rp->retry_st == 5u) {
        if (st == 0xFFF9u || st == 0xFFFAu) {
            rp->retry_st = 6u; /* retry baseline restore */
        } else if (g_p6_rd_retry_err == 0xFF02u && rp->retry_step <= RD_TRIM_STEPS) {
            if (st == 0u) rd_trim_set(tk, 0u);
            /* Trim ladder exhausted & baseline restored: escalate to bounded EM1 r5=1 (Tables 0..8) */
            rp->retry_step = RD_TRIM_STEPS + 1u;
            rp->retry_st   = 8u;
        } else {
            if (st == 0u) rd_trim_set(tk, 0u);
            p6_die_clr_busy(g_p6_rd_retry_die);
            g_p6_rd_retry_active = 0u;
            struct p6_rd_ctx *rc = &g_p6_rd_ctx[rp->ctx_idx];
            if (g_p6_rd_retry_err != 0u) {
                mb->nand_err_cnt++;
                if (mb->nand_first_err_st == 0u) mb->nand_first_err_st = g_p6_rd_retry_err;
                if (rc->err_st == 0u) rc->err_st = g_p6_rd_retry_err;
            }
            if (g_p6_rd_retry_cnt > 0u) g_p6_rd_retry_cnt--;
            p6_rd_finish_tag(g_p6_rd_retry_tag);
        }
    }
    zns_pump_queue();
}

static void p6_on_hs2_done(uint16_t st, uint8_t gen, uint32_t tag) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    if (tag >= P6_WR_WL_PIPE_MAX || !g_p6_wr_pipe[tag].active || g_p6_wr_pipe[tag].gen != gen) return;

    struct p6_wr_pipe *wp = &g_p6_wr_pipe[tag];
    uint32_t bidx         = wp->oz_idx;
    uint32_t z            = wp->z;
    uint32_t rel_wl       = wp->rel_wl;
    uint32_t is_fine      = wp->is_fine;
    uint32_t die          = wp->die;
    uint16_t pslot        = wp->pre_slot;
    wp->active   = 0u;
    wp->pre_slot = 0xFFFFu;
    if (pslot < PRE_BID_SLOTS) pre_slot_free_only(pslot);
    p6_die_clr_busy(die);
    if (g_p6_wr_pending > 0u) g_p6_wr_pending--;
    mb->prof_ops += 16u;

    struct p6_oz_ctx *oz = &g_p6_oz[bidx];
    if (oz->in_flight > 0u) oz->in_flight--;
    g_p6_oz_dirty_bm |= (uint16_t)(1u << bidx);
    if (st != 0u) {
        if (oz->err_st == 0u) oz->err_st = st;
        p6_oz_pre_reset(bidx);
    }

    if (st == 0u && z < ZNS_NUM_ZONES && oz->z == z) {
        uint32_t bit = rel_wl & 511u;
        if (is_fine) {
            oz->fine_done_bm[bit >> 5] |= (1u << (bit & 31u));
            while (zt[z].fine_end < zt[z].foggy_end) {
                uint32_t fb = zt[z].fine_end & 511u;
                if (!is_qlc_2pass_npg(rel_wl_to_npg(zt[z].fine_end))) {
                    zt[z].fine_end++;
                    continue;
                }
                if ((oz->fine_done_bm[fb >> 5] & (1u << (fb & 31u))) == 0u) break;
                oz->fine_done_bm[fb >> 5] &= ~(1u << (fb & 31u));
                zt[z].fine_end++;
            }
        } else {
            oz->foggy_done_bm[bit >> 5] |= (1u << (bit & 31u));
            while (zt[z].foggy_end < oz->staged_wl) {
                uint32_t fb = zt[z].foggy_end & 511u;
                if ((oz->foggy_done_bm[fb >> 5] & (1u << (fb & 31u))) == 0u) break;
                oz->foggy_done_bm[fb >> 5] &= ~(1u << (fb & 31u));
                zt[z].foggy_end++;
            }
            while (zt[z].fine_end < zt[z].foggy_end &&
                   !is_qlc_2pass_npg(rel_wl_to_npg(zt[z].fine_end))) {
                zt[z].fine_end++;
            }
        }
        if (oz->fine_sub < zt[z].fine_end) oz->fine_sub = zt[z].fine_end;
        wal_dirty_set(z);
    }

    p6_oz_try_complete_cqes(bidx);
    zns_pump_queue();
}

static void p6_on_erase_done(uint16_t st) {
    g_p6_er_in_flight = 0u;
    if (!g_p6_er_busy) return;
    if (g_p6_er_die > 0u) {
        uint16_t ch, ce, lun;
        zone_die_to_tuple(g_p6_er_z, (g_p6_er_sb << 3) | ((g_p6_er_die - 1u) >> 2), &ch, &ce, &lun);
        p6_die_clr_busy(p6_die_idx(ch, ce, lun));
    }
    if (st != 0u && g_p6_er_err == 0u) g_p6_er_err = st;
    p6_kick_next_erase();
    zns_pump_queue();
}

/* =========================================================================
 * Phase 7: Reboot-Safe SLC Checkpoint + Write-Ahead Log (WAL) Engine
 * ========================================================================= */
static void aux_on_wal_done(int ok);
static int  wal_arm_open_intent(void);

static void wal_finish_commit(int ok) {
    volatile struct zns_mailbox *mb   = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    volatile struct wal_cfg     *wcfg = (volatile struct wal_cfg *)WAL_CFG_ADDR;
    struct zone_state           *zt   = (struct zone_state *)ZONE_TABLE_ADDR;
    volatile uint32_t           *wfl  = (volatile uint32_t *)WAL_FLUSHED_LBA_ADDR;
    uint32_t slot  = g_wal.slot_id;
    uint32_t is_q2 = g_wal.is_q2;
    int      is_intent = (g_wal.state == WAL_ST_INTENT) ? 1 : 0;

    if (ok) {
        if (is_intent) {
            wcfg->next_slot    = g_wal.cur_slot;
            wcfg->intent_armed = 1u;
            __asm__ volatile ("dsync" ::: "memory");
        } else {
            uint32_t old_bank = wcfg->active_bank;
            if (g_wal.is_ckpt && g_wal.target_bank != old_bank) {
                wcfg->bank_erased[old_bank & 1u] = 0ull;
            }
            wcfg->active_bank        = g_wal.target_bank;
            wcfg->next_slot          = g_wal.cur_slot;
            wcfg->next_seq           = g_wal.commit_seq + 1ull;
            wcfg->last_manifest_slot = g_wal.prev_mf_slot;
            wcfg->intent_armed       = 0u;
            wcfg->commits_ok++;
            if (g_wal.is_ckpt) wcfg->rollovers_ok++;
            memzero((void *)WAL_DIRTY_BMP_ADDR, 1024u);
            for (uint32_t i = 0u; i < ZNS_OPEN_BUFS; i++) {
                if ((g_open_buf_bmp & (1u << i)) == 0u) continue;
                uint32_t z = g_p6_oz[i].z;
                if (z < ZNS_NUM_ZONES) {
                    wfl[z] = (uint32_t)(zt[z].wp - ((uint64_t)z << ZNS_ZONE_SHIFT));
                }
            }
            __asm__ volatile ("dsync" ::: "memory");
        }
    } else {
        /* Advance attempted slot on partial failure so retries NEVER reprogram already-written SLC pages! */
        if (g_wal.target_bank == (wcfg->active_bank & 1u) && g_wal.cur_slot > wcfg->next_slot) {
            wcfg->next_slot = g_wal.cur_slot;
        }
        if (g_wal.is_ckpt) {
            wcfg->bank_erased[g_wal.target_bank & 1u] = 0ull;
        }
        wcfg->last_err = g_wal.err_st ? g_wal.err_st : 0xFFFEu;
        __asm__ volatile ("dsync" ::: "memory");
    }

    g_wal.state     = WAL_ST_IDLE;
    g_nand.op       = NAND_OP_IDLE;
    mb->dbg_nand_op = NAND_OP_IDLE;
    if (slot == 0xFFFFu) {
        g_io_busy = 0u;
        aux_on_wal_done(ok);
        zns_pump_queue();
        return;
    }
    if (ok) {
        zns_complete_slot(slot, is_q2);
    } else {
        zns_fail_slot_one(slot, is_q2, NVME_SC_WRITE_FAULT);
    }
    g_io_busy = 0u;
    zns_pump_queue();
}

static void wal_seal_and_write_manifest(uint32_t rec_type) {
    volatile struct zns_mailbox *mb   = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    volatile struct wal_cfg     *wcfg = (volatile struct wal_cfg *)WAL_CFG_ADDR;
    struct wal_manifest_page    *mf   = (struct wal_manifest_page *)WAL_MANIFEST_BUF;

    if (g_wal.cur_slot >= WAL_BANK_SLOTS) {
        g_wal.err_st = 0xFFFDu;
        wal_finish_commit(0);
        return;
    }
    uint32_t slot = g_wal.cur_slot++;
    mf->magic              = WAL_REC_MAGIC;
    mf->version            = WAL_VERSION;
    mf->rec_type           = rec_type;
    mf->bmap_crc32         = wcfg->bmap_crc32;
    mf->seq                = g_wal.commit_seq;
    mf->bank               = g_wal.target_bank;
    mf->self_slot          = slot;
    mf->prev_manifest_slot = g_wal.prev_mf_slot;
    mf->ckpt_base_slot     = (rec_type == WAL_TYPE_CKPT) ? g_wal.ckpt_base_slot : 0xFFFFFFFFu;
    mf->crc32              = 0u;
    mf->rsvd               = (rec_type == WAL_TYPE_DELTA || rec_type == WAL_TYPE_CKPT) ? WAL_FLAG_CLEAN : 0u;
    mf->crc32              = wal_crc32((const uint8_t *)mf, 16384u);
    __asm__ volatile ("dsync" ::: "memory");

    if (rec_type != WAL_TYPE_OPEN_INTENT) {
        g_wal.prev_mf_slot = slot;
    }
    uint16_t ch, blk, npg;
    wal_slot_to_nand(wcfg, g_wal.target_bank, slot, &ch, &blk, &npg);
    g_ipc_gen++;
    g_wal.wave_active[0] = 1u;
    g_wal.wave_gen[0]    = g_ipc_gen;
    g_wal.pending        = 1u;
    mb->nand_wr_cnt++;
    if (send_nand_write_slc_ipc(ch, 1u, 0u, blk, npg, WAL_MANIFEST_BUF, 0u, g_ipc_gen) != 0) {
        g_wal.wave_active[0] = 0u;
        g_wal.pending        = 0u;
        g_wal.err_st         = 0xFFFEu;
        wal_finish_commit(0);
    }
}

static int wal_arm_open_intent(void) {
    volatile struct zns_mailbox *mb   = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    volatile struct wal_cfg     *wcfg = (volatile struct wal_cfg *)WAL_CFG_ADDR;
    if (!mb->nand_mode || mb->dry_run || wcfg->magic != WAL_CFG_MAGIC ||
        wcfg->next_seq <= 1ull || wcfg->intent_armed != 0u) {
        return 0;
    }
    uint32_t cur_bank = wcfg->active_bank & 1u;
    if (wcfg->bank_erased[cur_bank] != WAL_BANK_ERASED_ALL ||
        (wcfg->next_slot + 16u) >= WAL_BANK_SLOTS) {
        /* Bank nearly full: atomically roll over first, then next pump arms OPEN_INTENT */
        return wal_commit_start(0xFFFFu, 0u, 1);
    }
    memzero((void *)&g_wal, sizeof(g_wal));
    memzero((void *)WAL_MANIFEST_BUF, 16384u);
    g_wal.state        = WAL_ST_INTENT;
    g_wal.target_bank  = (uint8_t)cur_bank;
    g_wal.slot_id      = 0xFFFFu;
    g_wal.cur_slot     = wcfg->next_slot;
    g_wal.prev_mf_slot = wcfg->last_manifest_slot;
    g_wal.commit_seq   = wcfg->next_seq;
    g_nand.op          = NAND_OP_WAL;
    mb->dbg_nand_op    = NAND_OP_WAL;
    wal_seal_and_write_manifest(WAL_TYPE_OPEN_INTENT);
    return 1;
}

static void wal_advance_oz_cursor(void) {
    struct zone_state *zt  = (struct zone_state *)ZONE_TABLE_ADDR;
    volatile uint32_t *wfl = (volatile uint32_t *)WAL_FLUSHED_LBA_ADDR;
    while (g_wal.oz_scan < ZNS_OPEN_BUFS) {
        uint32_t i = g_wal.oz_scan;
        if ((g_open_buf_bmp & (1u << i)) != 0u) {
            uint32_t z = g_p6_oz[i].z;
            if (z < ZNS_NUM_ZONES) {
                uint32_t wp_rel   = (uint32_t)(zt[z].wp - ((uint64_t)z << ZNS_ZONE_SHIFT));
                uint32_t fine_lba = zt[z].fine_end << 6;
                uint32_t st_lba   = g_wal.is_ckpt ? fine_lba : wfl[z];
                if (st_lba < fine_lba) st_lba = fine_lba;
                if (wp_rel > st_lba) {
                    g_wal.oz_bidx      = i;
                    g_wal.oz_z         = z;
                    g_wal.oz_wp_rel    = wp_rel;
                    g_wal.oz_gpage     = st_lba >> 2;
                    g_wal.oz_end_gpage = ((wp_rel - 1u) >> 2) + 1u;
                    return;
                }
            }
        }
        g_wal.oz_scan++;
    }
}

static void wal_step(void) {
    volatile struct zns_mailbox *mb    = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    volatile struct wal_cfg     *wcfg  = (volatile struct wal_cfg *)WAL_CFG_ADDR;
    struct zone_state           *zt    = (struct zone_state *)ZONE_TABLE_ADDR;
    uint16_t                    *emask = (uint16_t *)ZONE_ERASED_MASK_ADDR;
    struct wal_manifest_page    *mf    = (struct wal_manifest_page *)WAL_MANIFEST_BUF;

    if (g_wal.err_st != 0u) {
        wal_finish_commit(0);
        return;
    }

    if (g_wal.state == WAL_ST_ERASE) {
        while (g_wal.erase_idx < WAL_BANK_BLKS_TOT) {
            uint64_t bm = wcfg->bank_erased[g_wal.target_bank];
            uint32_t part = (g_wal.erase_idx < 32u) ? (uint32_t)bm : (uint32_t)(bm >> 32);
            if ((part & (1u << (g_wal.erase_idx & 31u))) == 0u) break;
            g_wal.erase_idx++;
        }
        if (g_wal.erase_idx < WAL_BANK_BLKS_TOT) {
            uint16_t ch  = (uint16_t)(g_wal.erase_idx & 7u);
            uint32_t bi  = g_wal.erase_idx >> 3;
            uint16_t blk = wcfg->bank_blks[g_wal.target_bank][ch][bi];
            mb->nand_er_cnt++;
            if (send_nand_erase_ipc(ch, 1u, 0u, blk) != 0) {
                g_wal.err_st = 0xFFFEu;
                wal_finish_commit(0);
            }
            return;
        }
        /* Standby bank 100% erased: begin streaming all live un-Fined open-zone data */
        g_wal.cur_slot     = 0u;
        g_wal.prev_mf_slot = 0xFFFFFFFFu;
        g_wal.oz_scan      = 0u;
        g_wal.oz_gpage     = 0u;
        g_wal.oz_end_gpage = 0u;
        memzero((void *)mf, 16384u);
        g_wal.state = WAL_ST_DATA;
    }

    if (g_wal.state == WAL_ST_DATA) {
        /* Emit up to 8 parallel 16 KiB SLC data pages across channels 0..7 */
        uint32_t wave = 0u;
        while (wave < 8u && mf->n_data_refs < WAL_MAX_REFS_INLINE) {
            if (g_wal.oz_gpage >= g_wal.oz_end_gpage) {
                if (g_wal.oz_end_gpage != 0u) {
                    g_wal.oz_scan++;
                    g_wal.oz_gpage = g_wal.oz_end_gpage = 0u;
                }
                wal_advance_oz_cursor();
                if (g_wal.oz_scan >= ZNS_OPEN_BUFS) break;
            }
            if (g_wal.cur_slot >= (WAL_BANK_SLOTS - 16u)) {
                g_wal.err_st = 0xFFFDu;
                break;
            }
            uint32_t p_in_z = g_wal.oz_gpage++;
            uint32_t lba0   = p_in_z << 2;
            uint32_t valid  = (g_wal.oz_wp_rel - lba0 >= 4u) ? 4u : (g_wal.oz_wp_rel - lba0);
            uint32_t rel_wl = p_in_z >> 4;
            uint32_t pg_swl = p_in_z & 15u;
            uint32_t src16k = FOGGY_BUF(g_wal.oz_bidx, rel_wl) + (pg_swl << 14);
            uint32_t dma16k = src16k;
            if (valid < 4u) {
                dma16k = WAL_STAGE_BUF + (wave << 14);
                for (uint32_t k = 0u; k < valid; k++) {
                    hw_dma_copy_len(dma16k + (k << 12), src16k + (k << 12), 4096u, 0u);
                }
                for (uint32_t k = valid; k < 4u; k++) {
                    hw_dma_copy_len(dma16k + (k << 12), ZERO_PAGE_ADDR, 4096u, 0u);
                }
            }
            uint32_t wslot = g_wal.cur_slot++;
            uint32_t ridx  = mf->n_data_refs++;
            mf->refs[ridx].gpage      = (g_wal.oz_z << 20) | p_in_z;
            mf->refs[ridx].wal_slot   = (uint16_t)wslot;
            mf->refs[ridx].valid_lbas = (uint8_t)valid;
            mf->refs[ridx].pad        = 0u;

            uint16_t ch, blk, npg;
            wal_slot_to_nand(wcfg, g_wal.target_bank, wslot, &ch, &blk, &npg);
            g_ipc_gen++;
            g_wal.wave_active[wave] = 1u;
            g_wal.wave_gen[wave]    = g_ipc_gen;
            g_wal.pending++;
            mb->nand_wr_cnt++;
            if (send_nand_write_slc_ipc(ch, 1u, 0u, blk, npg, dma16k, (uint8_t)wave, g_ipc_gen) != 0) {
                g_wal.wave_active[wave] = 0u;
                g_wal.pending--;
                g_wal.err_st = 0xFFFEu;
                break;
            }
            wave++;
        }
        if (g_wal.pending > 0u) return;
        if (g_wal.err_st != 0u) {
            wal_finish_commit(0);
            return;
        }
        /* If inline refs filled before finishing all data, flush an EXT_REFS page and keep going */
        if (mf->n_data_refs >= WAL_MAX_REFS_INLINE && g_wal.oz_scan < ZNS_OPEN_BUFS) {
            g_wal.state = WAL_ST_EXT_MANIFEST;
            wal_seal_and_write_manifest(WAL_TYPE_EXT_REFS);
            return;
        }
        /* All un-Fined open-zone data is now durably on SLC flash! */
        if (g_wal.is_ckpt) {
            /* Build full 7-page zone table checkpoint (7,152 x 16 B = 114,432 B) */
            memzero((void *)WAL_CKPT_BUF, WAL_CKPT_PAGES * 16384u);
            struct wal_zone_entry *ze = (struct wal_zone_entry *)WAL_CKPT_BUF;
            for (uint32_t z = 0u; z < ZNS_NUM_ZONES; z++) {
                uint64_t zbase = (uint64_t)z << ZNS_ZONE_SHIFT;
                ze[z].z_and_flags     = (z & 0x7FFu) | (((uint32_t)zt[z].state & 0xFu) << 11) |
                                        ((zt[z].foggy_end >= ZNS_ZONE_SWLS) ? (1u << 15) : 0u) |
                                        (((uint32_t)emask[z] & 0xFFFu) << 16) |
                                        ((zt[z].fine_end >= ZNS_ZONE_SWLS) ? (1u << 28) : 0u);
                ze[z].wp_rel          = (uint32_t)(zt[z].wp - zbase);
                ze[z].written_end_rel = (uint32_t)(zt[z].written_end - zbase);
                ze[z].fine_end        = (uint16_t)(zt[z].fine_end & 0xFFFFu);
                ze[z].foggy_end       = (uint16_t)(zt[z].foggy_end & 0xFFFFu);
            }
            __asm__ volatile ("dsync" ::: "memory");
            g_wal.ckpt_base_slot = g_wal.cur_slot;
            g_wal.state          = WAL_ST_CKPT_TBL;
            for (uint32_t k = 0u; k < WAL_CKPT_PAGES; k++) {
                uint32_t wslot = g_wal.cur_slot++;
                uint16_t ch, blk, npg;
                wal_slot_to_nand(wcfg, g_wal.target_bank, wslot, &ch, &blk, &npg);
                g_ipc_gen++;
                g_wal.wave_active[k] = 1u;
                g_wal.wave_gen[k]    = g_ipc_gen;
                g_wal.pending++;
                mb->nand_wr_cnt++;
                if (send_nand_write_slc_ipc(ch, 1u, 0u, blk, npg, WAL_CKPT_BUF + (k << 14),
                                            (uint8_t)k, g_ipc_gen) != 0) {
                    g_wal.wave_active[k] = 0u;
                    g_wal.pending--;
                    g_wal.err_st = 0xFFFEu;
                    break;
                }
            }
            if (g_wal.pending == 0u) wal_finish_commit(0);
            return;
        }
        /* Incremental DELTA: populate up to 64 dirty zone entries inline and seal! */
        volatile uint32_t *dbmp = (volatile uint32_t *)WAL_DIRTY_BMP_ADDR;
        mf->n_zones = 0u;
        for (uint32_t w = 0u; w < 224u && mf->n_zones < WAL_MAX_ZONES_INLINE; w++) {
            uint32_t bits = dbmp[w];
            while (bits != 0u && mf->n_zones < WAL_MAX_ZONES_INLINE) {
                uint32_t b = 0u;
                while (((bits >> b) & 1u) == 0u) b++;
                bits &= ~(1u << b);
                uint32_t z = (w << 5) + b;
                if (z >= ZNS_NUM_ZONES) break;
                uint64_t zbase = (uint64_t)z << ZNS_ZONE_SHIFT;
                uint32_t zi    = mf->n_zones++;
                mf->zones[zi].z_and_flags     = (z & 0x7FFu) | (((uint32_t)zt[z].state & 0xFu) << 11) |
                                                ((zt[z].foggy_end >= ZNS_ZONE_SWLS) ? (1u << 15) : 0u) |
                                                (((uint32_t)emask[z] & 0xFFFu) << 16) |
                                                ((zt[z].fine_end >= ZNS_ZONE_SWLS) ? (1u << 28) : 0u);
                mf->zones[zi].wp_rel          = (uint32_t)(zt[z].wp - zbase);
                mf->zones[zi].written_end_rel = (uint32_t)(zt[z].written_end - zbase);
                mf->zones[zi].fine_end        = (uint16_t)(zt[z].fine_end & 0xFFFFu);
                mf->zones[zi].foggy_end       = (uint16_t)(zt[z].foggy_end & 0xFFFFu);
            }
        }
        g_wal.state = WAL_ST_FINAL_MANIFEST;
        wal_seal_and_write_manifest(WAL_TYPE_DELTA);
        return;
    }
}

static void wal_on_hs2_done(uint16_t st, uint8_t gen, uint32_t tag) {
    if (tag >= 8u || !g_wal.wave_active[tag] || g_wal.wave_gen[tag] != gen) return;
    g_wal.wave_active[tag] = 0u;
    if (st != 0u && g_wal.err_st == 0u) g_wal.err_st = st;
    if (g_wal.pending > 0u) g_wal.pending--;
    if (g_wal.pending > 0u) return;

    if (g_wal.err_st != 0u) {
        wal_finish_commit(0);
        return;
    }
    if (g_wal.state == WAL_ST_DATA) {
        wal_step();
    } else if (g_wal.state == WAL_ST_EXT_MANIFEST) {
        memzero((void *)WAL_MANIFEST_BUF, 16384u);
        g_wal.state = WAL_ST_DATA;
        wal_step();
    } else if (g_wal.state == WAL_ST_CKPT_TBL) {
        g_wal.state = WAL_ST_FINAL_MANIFEST;
        wal_seal_and_write_manifest(WAL_TYPE_CKPT);
    } else if (g_wal.state == WAL_ST_FINAL_MANIFEST || g_wal.state == WAL_ST_INTENT) {
        wal_finish_commit(1);
    }
}

static void wal_on_erase_done(uint16_t st) {
    volatile struct wal_cfg *wcfg = (volatile struct wal_cfg *)WAL_CFG_ADDR;
    if (st != 0u) {
        g_wal.err_st = st;
        wal_finish_commit(0);
        return;
    }
    uint64_t bm = wcfg->bank_erased[g_wal.target_bank];
    uint32_t lo = (uint32_t)bm;
    uint32_t hi = (uint32_t)(bm >> 32);
    if (g_wal.erase_idx < 32u) lo |= (1u << g_wal.erase_idx);
    else hi |= (1u << (g_wal.erase_idx - 32u));
    wcfg->bank_erased[g_wal.target_bank] = ((uint64_t)hi << 32) | (uint64_t)lo;
    g_wal.erase_idx++;
    wal_step();
}

static int wal_commit_start(uint32_t slot_id, uint32_t is_q2, int force_ckpt) {
    volatile struct zns_mailbox *mb   = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    volatile struct wal_cfg     *wcfg = (volatile struct wal_cfg *)WAL_CFG_ADDR;
    struct zone_state           *zt   = (struct zone_state *)ZONE_TABLE_ADDR;
    volatile uint32_t           *dbmp = (volatile uint32_t *)WAL_DIRTY_BMP_ADDR;
    volatile uint32_t           *wfl  = (volatile uint32_t *)WAL_FLUSHED_LBA_ADDR;

    if (!mb->nand_mode || mb->dry_run || wcfg->magic != WAL_CFG_MAGIC) return 0;

    uint32_t dirty_pages_delta = 0u;
    for (uint32_t i = 0u; i < ZNS_OPEN_BUFS; i++) {
        if ((g_open_buf_bmp & (1u << i)) == 0u) continue;
        uint32_t z = g_p6_oz[i].z;
        if (z >= ZNS_NUM_ZONES) continue;
        uint32_t wp_rel   = (uint32_t)(zt[z].wp - ((uint64_t)z << ZNS_ZONE_SHIFT));
        uint32_t fine_lba = zt[z].fine_end << 6;
        uint32_t st_lba   = wfl[z];
        if (st_lba < fine_lba) st_lba = fine_lba;
        if (wp_rel > st_lba) {
            dirty_pages_delta += (((wp_rel - 1u) >> 2) - (st_lba >> 2)) + 1u;
            wal_dirty_set(z);
        }
    }

    uint32_t dirty_zones = 0u;
    for (uint32_t w = 0u; w < 224u; w++) {
        uint32_t bits = dbmp[w];
        while (bits) {
            bits &= (bits - 1u);
            dirty_zones++;
        }
    }
    if (!force_ckpt && dirty_zones == 0u && dirty_pages_delta == 0u && wcfg->intent_armed == 0u) return 0;

    uint32_t cur_bank   = wcfg->active_bank & 1u;
    uint32_t need_delta = dirty_pages_delta + (dirty_pages_delta / WAL_MAX_REFS_INLINE) + 4u;
    int      do_ckpt    = 0;
    if (force_ckpt || dirty_zones > WAL_MAX_ZONES_INLINE ||
        wcfg->bank_erased[cur_bank] != WAL_BANK_ERASED_ALL ||
        wcfg->next_seq <= 1ull ||
        (wcfg->next_slot + need_delta + 16u) >= WAL_BANK_SLOTS) {
        do_ckpt = 1;
    }

    uint32_t tgt_bank = cur_bank;
    if (do_ckpt && wcfg->next_seq > 1ull) {
        tgt_bank = 1u - cur_bank; /* ping-pong rollover: never clobber previous committed bank! */
    }

    memzero((void *)&g_wal, sizeof(g_wal));
    g_wal.is_ckpt        = (uint8_t)do_ckpt;
    g_wal.target_bank    = (uint8_t)tgt_bank;
    g_wal.slot_id        = (uint16_t)slot_id;
    g_wal.is_q2          = (uint8_t)is_q2;
    g_wal.commit_seq     = (wcfg->next_seq == 0ull) ? 1ull : wcfg->next_seq;
    g_wal.ckpt_base_slot = 0xFFFFFFFFu;

    g_nand.op       = NAND_OP_WAL;
    mb->dbg_nand_op = NAND_OP_WAL;

    if (do_ckpt) {
        g_wal.state     = WAL_ST_ERASE;
        g_wal.erase_idx = 0u;
    } else {
        g_wal.state        = WAL_ST_DATA;
        g_wal.cur_slot     = wcfg->next_slot;
        g_wal.prev_mf_slot = wcfg->last_manifest_slot;
        memzero((void *)WAL_MANIFEST_BUF, 16384u);
    }
    wal_step();
    return 1;
}

void zns_wal_resync(void) {
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    g_open_buf_bmp = 0u;
    g_active_zones = 0u;
    g_open_zones   = 0u;
    for (uint32_t i = 0u; i < ZNS_OPEN_BUFS; i++) g_p6_oz[i].z = 0xFFFFFFFFu;
    memzero((void *)WAL_DIRTY_BMP_ADDR, 1024u);
    mmio_zero(HS2_CLEAN_FLAG_ADDR, 3072u); /* force 1-time scrub of any Pool-1 buf touched by boot READ_DIRECT */
    for (uint32_t z = 0u; z < ZNS_NUM_ZONES; z++) {
        uint8_t zs = zt[z].state;
        if (zs == ZS_IMP_OPEN || zs == ZS_EXP_OPEN) {
            g_open_zones++;
            g_active_zones++;
        } else if (zs == ZS_CLOSED) {
            g_active_zones++;
        }
        uint8_t bidx = zt[z].buf_idx;
        if (bidx < ZNS_OPEN_BUFS) {
            g_open_buf_bmp |= (uint16_t)(1u << bidx);
            uint32_t wp_rel = (uint32_t)(zt[z].wp - ((uint64_t)z << ZNS_ZONE_SHIFT));
            uint32_t rem    = wp_rel & 63u;
            wbuf_clear(&zt[z]);
            zt[z].wbuf_wl = (uint32_t)(zt[z].wp >> 6);
            for (uint32_t k = 0u; k < rem; k++) wbuf_set(&zt[z], k);
            p6_init_oz_from_zt(bidx, z);
        } else {
            wbuf_clear(&zt[z]);
            zt[z].wbuf_wl = 0u;
        }
    }
    g_p6_oz_dirty_bm = 0u;
}

/* =========================================================================
 * Phase 9: FE_FeTask Private Non-Retiring AUX Recovery & Relocation Engine
 * ========================================================================= */
struct aux_erase_item {
    uint16_t ch, ce, lun, blk;
};

struct aux_bank_res {
    uint8_t  valid;
    uint8_t  blank0;
    uint8_t  unclean;
    uint8_t  pad;
    uint32_t end_slot;
    uint32_t head_slot;
    uint32_t ckpt_base;
    uint32_t chain_cnt;
    uint64_t head_seq;
};

struct aux_rt {
    uint8_t  active;
    uint8_t  op;
    uint8_t  sub;
    uint8_t  copy_idx;
    uint32_t epoch;
    uint32_t idx;
    uint32_t cnt;
    uint32_t pending;
    uint32_t err_st;
    uint8_t  wave_act[24];
    uint8_t  wave_gen[24];
    uint32_t wave_dst[24];
    uint16_t wave_meta[24];
    /* LOAD_ZMAP scan state */
    uint32_t scan_blk;
    uint64_t best_gen[2];
    uint16_t best_copy_blks[2][8];
    uint8_t  best_found[2];
    uint8_t  load_try;
    uint8_t  pad0[2];
    /* RECOVER_WAL state */
    uint32_t cur_bank;
    uint32_t bs_lo;
    uint32_t bs_hi;
    uint32_t bs_mid;
    uint32_t scan_slot;
    uint32_t walk_prev;
    uint64_t walk_seq;
    uint8_t  walk_has_ckpt;
    uint8_t  walk_unclean;
    uint8_t  pad1[2];
    uint32_t walk_ckpt_base;
    uint64_t walk_ckpt_seq;
    struct aux_bank_res bres[2];
    uint32_t win_bank;
    uint32_t mf_pass;
    uint32_t mf_idx;
    uint32_t data_scan;
    uint32_t rec_pages;
    /* RELOC_ZONE state */
    uint32_t rz;
    uint32_t r_bidx;
    uint32_t r_emask;
    uint32_t r_orig_fine;
    uint32_t r_orig_foggy;
    uint32_t r_er_idx;
    uint32_t r_staged;
    uint32_t r_rd_swl;
    uint32_t r_rd_pend;
    uint32_t r_foggy_sub;
    uint32_t r_foggy_end;
    uint32_t r_fine_sub;
    uint32_t r_fine_end;
    uint32_t r_wr_pend;
    uint32_t r_foggy_bm[16];
    uint32_t r_fine_bm[16];
    uint8_t  r_wr_act[28];
    uint8_t  r_wr_gen[28];
    uint8_t  r_wr_fine[28];
    uint16_t r_wr_die[28];
    uint32_t r_wr_swl[28];
    /* Relocation read trim-retry (single page at a time) */
    uint8_t  r_ret_st;       /* 0=none, 1=set_trim, 2=rd, 3=restore */
    uint8_t  r_ret_step;
    uint8_t  r_ret_tag;
    uint8_t  r_ret_gen;
    uint16_t r_ret_ch, r_ret_ce, r_ret_lun, r_ret_blk, r_ret_npg;
    uint32_t r_ret_dst;
    uint16_t r_ret_err;
    uint16_t r_ret_pad;
    /* AUX_OP_SLC4_BENCH (op=9) state */
    uint8_t  s4_mode;        /* 0=single-die verify, 1=multi-ch bench, 2=4-plane readback */
    uint8_t  s4_flags;       /* bit0=erase, bit1=zero-copy P1 (dram=0), bit2=zero-copy P0 pre_slot */
    uint8_t  s4_nch;
    uint8_t  s4_dpc;
    uint16_t s4_ndies;
    uint16_t s4_npages;
    uint8_t  s4_max_inf;
    uint8_t  s4_inf;
    uint16_t s4_sblk;
    uint32_t s4_done;
    uint32_t s4_cur_d;
    uint32_t s4_t0;
    uint32_t s4_t_er;
    uint32_t s4_err_cnt;
    uint16_t s4_ch, s4_ce, s4_lun, s4_npg;
    uint16_t s4_tag_die[112];
    uint8_t  s4_tag_act[112];
    uint8_t  s4_tag_gen[112];
    uint8_t  s4_tag_pre[112];
};
static struct aux_rt g_aux;

static void aux_step(void);

void zns_aux_kick(void) {
    volatile struct zns_aux_cmd *cmd = (volatile struct zns_aux_cmd *)AUX_CMD_ADDR;
    uint8_t *msg = (uint8_t *)FW_IPC_ALLOC(1);
    if (!msg) return;
    memzero(msg, 32);
    *(uint32_t *)(msg + 0) = 0xFFFFFFFFu;
    msg[4] = 9u;
    msg[5] = 0xAFu; /* zero-NAND HS3 wakeup ping -> FE_FeTask tag=31 */
    msg[6] = 31u;
    msg[7] = (uint8_t)(cmd->epoch & 0xFFu);
    FW_IPC_SEND(1030u, (uint32_t)msg, 32u);
}

static void aux_finish(uint32_t st) {
    zmap_cache_invalidate_all();
    volatile struct zns_mailbox *mb  = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    volatile struct zns_aux_cmd *cmd = (volatile struct zns_aux_cmd *)AUX_CMD_ADDR;
    g_aux.active    = 0u;
    g_nand.op       = NAND_OP_IDLE;
    mb->dbg_nand_op = NAND_OP_IDLE;
    cmd->status     = st;
    cmd->state      = (st == 0u) ? AUX_ST_DONE : AUX_ST_ERR;
    __asm__ volatile ("dsync" ::: "memory");
    zns_pump_queue();
}

static void aux_on_wal_done(int ok) {
    if (g_aux.active && g_aux.op == AUX_OP_COMMIT_CKPT) {
        aux_finish(ok ? 0u : 0xFFFEu);
    }
}

static void aux_copy_hs3_bufs_to_dram(const uint16_t in_bids[4], uint8_t bids_ok,
                                      uint32_t dst_16k, uint32_t valid_lbas) {
    for (uint32_t cw = 0u; cw < 4u; cw++) {
        uint16_t bid = bids_ok ? in_bids[cw] : 0xFFFFu;
        if (bids_ok == 2u && bid != 0xFFFFu) {
            uint16_t obd = bid;
            bid = (uint16_t)(mmio_read32(0xa2300008u + (uint32_t)obd * 20u) & 0xFFFFu);
            mmio_write32(0xa305007cu, (uint32_t)obd);
        }
        if (cw < valid_lbas && bid != 0xFFFFu) {
            uint32_t src = 0x20000000u + (uint32_t)bid * 0x1300u;
            if (!hw_dma_copy_4k(dst_16k + (cw << 12), src, 0u)) {
                FW_DCACHE_INV_RANGE(src, 4096u);
                memcopy((void *)(dst_16k + (cw << 12)), (const void *)src, 4096u);
            }
        } else if (cw >= valid_lbas) {
            if (!hw_dma_copy_4k(dst_16k + (cw << 12), ZERO_PAGE_ADDR, 0u)) {
                memzero((void *)(dst_16k + (cw << 12)), 4096u);
            }
        }
        if (bid != 0xFFFFu) {
            pool_mark_dirty(bid);
            __asm__ volatile ("dsync" ::: "memory");
            mmio_write32(0xa3040000u, (uint32_t)bid);
        }
    }
}

static int aux_check_zmap_hdr(const struct zmap_hdr *h, uint32_t exp_slot) {
    if (h->magic != ZMAP_MAGIC || h->version != ZMAP_VERSION || h->gen == 0ull ||
        h->bmap_bytes != ZMAP_BMAP_BYTES || h->self_slot != exp_slot || h->copy_idx > 1u) {
        return 0;
    }
    uint32_t saved = h->hdr_crc32;
    struct zmap_hdr *m = (struct zmap_hdr *)h;
    m->hdr_crc32 = 0u;
    uint32_t calc = wal_crc32((const uint8_t *)h, 16384u);
    m->hdr_crc32 = saved;
    return (calc == saved) ? 1 : 0;
}

static int aux_check_wal_mf(const struct wal_manifest_page *mf, uint32_t exp_bank,
                            uint32_t exp_slot, uint32_t exp_bcrc) {
    if (mf->magic != WAL_REC_MAGIC || mf->version != WAL_VERSION || mf->bmap_crc32 != exp_bcrc ||
        mf->bank != exp_bank || mf->self_slot != exp_slot || mf->seq == 0ull ||
        mf->n_zones > WAL_MAX_ZONES_INLINE || mf->n_data_refs > WAL_MAX_REFS_INLINE ||
        mf->rec_type < WAL_TYPE_DELTA || mf->rec_type > WAL_TYPE_OPEN_INTENT) {
        return 0;
    }
    uint32_t saved = mf->crc32;
    struct wal_manifest_page *m = (struct wal_manifest_page *)mf;
    m->crc32 = 0u;
    uint32_t calc = wal_crc32((const uint8_t *)mf, 16384u);
    m->crc32 = saved;
    return (calc == saved) ? 1 : 0;
}

static int aux_is_retired(const struct zmap_spare_page *sp, uint16_t die, uint16_t blk) {
    (void)sp;
    if (die >= 256u || blk < ZMAP_BAD_BMP_BASE || blk >= (ZMAP_BAD_BMP_BASE + 512u)) return 1;
    uint32_t off = (uint32_t)(blk - ZMAP_BAD_BMP_BASE);
    const uint8_t *bmp = (const uint8_t *)ZMAP_BAD_BMP_ADDR;
    return (bmp[((uint32_t)die << 6) + (off >> 3)] >> (off & 7u)) & 1u;
}

static void aux_add_retired(struct zmap_spare_page *sp, uint16_t die, uint16_t blk) {
    if (die >= 256u || blk < ZMAP_BAD_BMP_BASE || blk >= (ZMAP_BAD_BMP_BASE + 512u)) return;
    uint32_t off = (uint32_t)(blk - ZMAP_BAD_BMP_BASE);
    uint8_t *bmp = (uint8_t *)ZMAP_BAD_BMP_ADDR;
    uint8_t mask = (uint8_t)(1u << (off & 7u));
    uint32_t idx = ((uint32_t)die << 6) + (off >> 3);
    if ((bmp[idx] & mask) == 0u) {
        bmp[idx] |= mask;
        sp->retired_cnt++;
    }
}
static uint16_t aux_pop_spare(struct zmap_spare_page *sp, uint16_t die, uint32_t pl) {
    uint16_t top = sp->spare_top[die][pl];
    uint16_t minb = sp->spare_min[die][pl];
    while (top > minb + 4u) {
        uint16_t cand = top;
        top = (uint16_t)(top - 4u);
        if ((cand & 3u) != pl) continue;
        if (aux_is_retired(sp, die, cand)) continue;
        sp->spare_top[die][pl] = top;
        if (sp->spare_rem[die] > 0u) sp->spare_rem[die]--;
        return cand;
    }
    sp->spare_top[die][pl] = top;
    return 0xFFFFu;
}

static void aux_recalc_min_spare(struct zmap_spare_page *sp) {
    uint32_t mn = 0xFFFFu;
    for (uint32_t d = 0u; d < 256u; d++) {
        if (sp->spare_rem[d] < mn) mn = sp->spare_rem[d];
    }
    sp->cur_min_spare = mn;
    volatile struct smart_persist *smp = (volatile struct smart_persist *)SMART_PERSIST_ADDR;
    smp->cur_min_spare = mn;
}

static void aux_reloc_pump(void) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    volatile struct zns_aux_cmd *cmd = (volatile struct zns_aux_cmd *)AUX_CMD_ADDR;
    uint16_t *new_blks = (uint16_t *)AUX_RELOC_BLKS_ADDR;
    uint16_t *old_blks = (uint16_t *)(AUX_RELOC_BLKS_ADDR + 1024u);
    uint32_t z = g_aux.rz;

    if (g_aux.err_st != 0u) {
        if (g_aux.r_rd_pend == 0u && g_aux.r_wr_pend == 0u && g_aux.r_ret_st == 0u) {
            aux_finish(g_aux.err_st);
        }
        return;
    }

    /* Handle single-page trim retry on relocation read if active */
    if (g_aux.r_ret_st == 1u) {
        uint32_t die = p6_die_idx(g_aux.r_ret_ch, g_aux.r_ret_ce, g_aux.r_ret_lun);
        if (p6_die_is_busy(die) || g_aux.r_rd_pend > 0u) return;
        g_ipc_gen++;
        g_aux.r_ret_gen = g_ipc_gen;
        g_aux.r_ret_st  = 4u; /* wait trim set */
        p6_die_set_busy(die);
        if (send_hs2_trim_ipc(g_aux.r_ret_ch, g_aux.r_ret_ce, g_aux.r_ret_lun,
                              npg_to_wlg(g_aux.r_ret_npg), (uint16_t)(g_aux.r_ret_npg & 3u),
                              (int16_t)g_retry_a[g_aux.r_ret_step], (int16_t)g_retry_s[g_aux.r_ret_step], g_ipc_gen) != 0) {
            p6_die_clr_busy(die);
            g_aux.err_st = 0xFFFEu;
            g_aux.r_ret_st = 0u;
        }
        return;
    }
    if (g_aux.r_ret_st == 2u) {
        g_ipc_gen++;
        g_aux.r_ret_gen = g_ipc_gen;
        g_aux.r_ret_st  = 5u; /* wait retried read */
        g_aux.r_rd_pend++;
        if (send_nand_read_fast_ipc(g_aux.r_ret_ch, g_aux.r_ret_ce, g_aux.r_ret_lun,
                                    g_aux.r_ret_blk, g_aux.r_ret_npg, 20u, g_ipc_gen, 0u) != 0) {
            g_aux.r_rd_pend--;
            g_aux.err_st = 0xFFFEu;
            g_aux.r_ret_st = 3u;
        }
        return;
    }
    if (g_aux.r_ret_st == 3u) {
        g_ipc_gen++;
        g_aux.r_ret_gen = g_ipc_gen;
        g_aux.r_ret_st  = 6u; /* wait restore */
        if (send_hs2_trim_ipc(g_aux.r_ret_ch, g_aux.r_ret_ce, g_aux.r_ret_lun,
                              npg_to_wlg(g_aux.r_ret_npg), (uint16_t)(g_aux.r_ret_npg & 3u),
                              0, 0, g_ipc_gen) != 0) {
            p6_die_clr_busy(p6_die_idx(g_aux.r_ret_ch, g_aux.r_ret_ce, g_aux.r_ret_lun));
            g_aux.err_st = 0xFFFEu;
            g_aux.r_ret_st = 0u;
        }
        return;
    }
    if (g_aux.r_ret_st != 0u) return;

    /* Stage next super-WL into RELOC_FOGGY_RING while ring has room (< r_fine_end + 112) */
    while (g_aux.r_staged < g_aux.r_orig_foggy && g_aux.r_staged < g_aux.r_fine_end + 480u &&
           g_aux.r_rd_pend == 0u) {
        uint32_t swl = g_aux.r_staged;
        uint32_t dst256 = RELOC_BUF(swl);
        if (swl >= g_aux.r_orig_fine) {
            /* Already in recovered FOGGY_BUF: copy 256 KiB via 0x5c88 HW-DMA! */
            uint32_t src256 = FOGGY_BUF(g_aux.r_bidx, swl);
            for (uint32_t p = 0u; p < 64u; p++) {
                if (!hw_dma_copy_4k(dst256 + (p << 12), src256 + (p << 12), 0u)) {
                    memcopy((void *)(dst256 + (p << 12)), (const void *)(src256 + (p << 12)), 4096u);
                }
            }
            g_aux.r_staged++;
            continue;
        }
        /* Read all 16 x 16 KiB pages of swl from old_blks[] in 1 parallel wave! */
        uint32_t wl  = swl_to_wl96(swl);
        uint32_t die = swl - ((wl << 6) + (wl << 5));
        uint16_t ch, ce, lun;
        zone_die_to_tuple(z, die, &ch, &ce, &lun);
        uint32_t die_id = p6_die_idx(ch, ce, lun);
        if (p6_die_is_busy(die_id)) break;
        p6_die_set_busy(die_id);
        g_aux.r_rd_swl = swl;
        for (uint32_t idx = 0u; idx < 16u; idx++) {
            uint32_t pl = idx >> 2;
            uint32_t sp = idx & 3u;
            uint16_t blk = old_blks[(die << 2) + pl];
            uint16_t npg = (uint16_t)((wl << 2) | sp);
            g_ipc_gen++;
            g_aux.wave_act[idx]  = 1u;
            g_aux.wave_gen[idx]  = g_ipc_gen;
            g_aux.wave_dst[idx]  = dst256 + (pl << 16) + (sp << 14);
            g_aux.wave_meta[idx] = blk;
            g_aux.r_rd_pend++;
            mb->nand_rd_cnt++;
            if (send_nand_read_fast_ipc(ch, ce, lun, blk, npg, (uint8_t)idx, g_ipc_gen, 0u) != 0) {
                g_aux.wave_act[idx] = 0u;
                g_aux.r_rd_pend--;
                g_aux.err_st = 0xFFFEu;
                break;
            }
        }
        if (g_aux.r_rd_pend == 0u) p6_die_clr_busy(die_id);
        break;
    }

    /* Pump 24-die 4-plane Pass-2 Fine and Pass-1 Foggy writes onto new_blks[] */
    volatile struct hs2_ring_hdr *hs2_hdr = (volatile struct hs2_ring_hdr *)HS2_RING_BASE;
    uint32_t wcap = get_wr_pipe_cap();
    if (wcap > 28u) wcap = 28u;
    int prog = 1;
    while (prog && g_aux.r_wr_pend < wcap &&
           (uint32_t)(g_p6_hs2_tx_cnt - hs2_hdr->rx_cnt) < 16u &&
           p6_hw_pool_has_room_for_mp4((uint32_t)(g_p6_hs2_tx_cnt - hs2_hdr->rx_cnt))) {
        prog = 0;
        /* Pass A: Fine */
        uint32_t ftgt = compute_fine_target(g_aux.r_fine_end, g_aux.r_foggy_end, 0);
        if (g_aux.r_fine_sub < g_aux.r_fine_end) g_aux.r_fine_sub = g_aux.r_fine_end;
        while (g_aux.r_fine_sub < ftgt && !is_qlc_2pass_npg(rel_wl_to_npg(g_aux.r_fine_sub))) {
            g_aux.r_fine_sub++;
        }
        if (g_aux.r_fine_sub < ftgt) {
            uint32_t w = g_aux.r_fine_sub;
            uint32_t wl = swl_to_wl96(w);
            uint32_t dg = w - ((wl << 6) + (wl << 5));
            uint16_t ch, ce, lun, sblks[4];
            zone_die_to_tuple(z, dg, &ch, &ce, &lun);
            uint32_t die_id = p6_die_idx(ch, ce, lun);
            if (!p6_die_is_busy(die_id)) {
                uint32_t tag = 28u;
                for (uint32_t t = 0u; t < 28u; t++) if (!g_aux.r_wr_act[t]) { tag = t; break; }
                if (tag < 28u) {
                    for (uint32_t p = 0u; p < 4u; p++) sblks[p] = (uint16_t)(new_blks[(dg << 2) + p] >> 2);
                    g_ipc_gen++;
                    g_aux.r_wr_act[tag]  = 1u;
                    g_aux.r_wr_gen[tag]  = g_ipc_gen;
                    g_aux.r_wr_fine[tag] = 1u;
                    g_aux.r_wr_die[tag]  = (uint16_t)die_id;
                    g_aux.r_wr_swl[tag]  = w;
                    mb->nand_wr_cnt += 16u;
                    if (send_nand_write_mp4_ipc(ch, ce, lun, sblks, (uint16_t)(wl << 2),
                                                RELOC_BUF(w), (uint8_t)tag, g_ipc_gen, 0u) == 0) {
                        p6_die_set_busy(die_id);
                        g_aux.r_fine_sub++;
                        g_aux.r_wr_pend++;
                        prog = 1;
                    } else {
                        g_aux.r_wr_act[tag] = 0u;
                        g_aux.err_st = 0xFFFEu;
                    }
                }
            }
        }
        /* Pass B: Foggy / Edge */
        if (g_aux.r_wr_pend < wcap && g_aux.r_foggy_sub < g_aux.r_staged &&
            g_aux.r_foggy_sub < g_aux.r_fine_end + 480u &&
            !(g_aux.r_fine_end < ZNS_DECK1_SWL && g_aux.r_foggy_sub >= ZNS_DECK1_SWL) &&
            (uint32_t)(g_p6_hs2_tx_cnt - hs2_hdr->rx_cnt) < 16u &&
            p6_hw_pool_has_room_for_mp4((uint32_t)(g_p6_hs2_tx_cnt - hs2_hdr->rx_cnt))) {
            uint32_t w = g_aux.r_foggy_sub;
            uint32_t wl = swl_to_wl96(w);
            uint32_t dg = w - ((wl << 6) + (wl << 5));
            uint16_t ch, ce, lun, sblks[4];
            zone_die_to_tuple(z, dg, &ch, &ce, &lun);
            uint32_t die_id = p6_die_idx(ch, ce, lun);
            if (!p6_die_is_busy(die_id)) {
                uint32_t tag = 28u;
                for (uint32_t t = 0u; t < 28u; t++) if (!g_aux.r_wr_act[t]) { tag = t; break; }
                if (tag < 28u) {
                    for (uint32_t p = 0u; p < 4u; p++) sblks[p] = (uint16_t)(new_blks[(dg << 2) + p] >> 2);
                    uint16_t npg = (uint16_t)(wl << 2);
                    g_ipc_gen++;
                    g_aux.r_wr_act[tag]  = 1u;
                    g_aux.r_wr_gen[tag]  = g_ipc_gen;
                    g_aux.r_wr_fine[tag] = 0u;
                    g_aux.r_wr_die[tag]  = (uint16_t)die_id;
                    g_aux.r_wr_swl[tag]  = w;
                    mb->nand_wr_cnt += 16u;
                    if (send_nand_write_mp4_ipc(ch, ce, lun, sblks, npg, RELOC_BUF(w),
                                                (uint8_t)tag, g_ipc_gen, is_qlc_2pass_npg(npg) ? 1u : 0u) == 0) {
                        p6_die_set_busy(die_id);
                        g_aux.r_foggy_sub++;
                        g_aux.r_wr_pend++;
                        prog = 1;
                    } else {
                        g_aux.r_wr_act[tag] = 0u;
                        g_aux.err_st = 0xFFFEu;
                    }
                }
            }
        }
    }
    cmd->progress = g_aux.r_foggy_end;

    /* Completion check: all foggy_end rebuilt and all pending Fine drained cleanly */
    uint32_t final_ftgt = compute_fine_target(g_aux.r_fine_end, g_aux.r_orig_foggy, 0);
    if (g_aux.r_rd_pend == 0u && g_aux.r_wr_pend == 0u &&
        g_aux.r_foggy_end >= g_aux.r_orig_foggy && g_aux.r_fine_end >= final_ftgt) {
        struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
        uint16_t *bmap = (uint16_t *)ZONE_BLK_MAP_ADDR;
        for (uint32_t k = 0u; k < ZNS_BLKS_PER_ZONE; k++) {
            bmap[z * ZNS_BLKS_PER_ZONE + k] = new_blks[k];
        }
        zt[z].fine_end  = g_aux.r_fine_end;
        zt[z].foggy_end = g_aux.r_foggy_end;
        /* Zero 3,072 B trailing pad on page 83, recompute exact bmap_crc32 & spare_crc32 */
        memzero((void *)(ZONE_BLK_MAP_ADDR + ZMAP_BMAP_BYTES), (ZMAP_BMAP_PAGES * 16384u) - ZMAP_BMAP_BYTES);
        uint32_t new_crc = wal_crc32((const uint8_t *)ZONE_BLK_MAP_ADDR, ZMAP_BMAP_BYTES);
        volatile struct wal_cfg *wcfg = (volatile struct wal_cfg *)WAL_CFG_ADDR;
        struct zmap_hdr *zh = (struct zmap_hdr *)ZMAP_HDR_ADDR;
        struct zmap_spare_page *sp = (struct zmap_spare_page *)ZMAP_SPARE_ADDR;
        aux_recalc_min_spare(sp);
        sp->bmp_crc32 = wal_crc32((const uint8_t *)ZMAP_BAD_BMP_ADDR, 16384u);
        *(uint32_t *)(ZMAP_SPARE_ADDR + 16380u) = wal_crc32((const uint8_t *)sp, 16380u);
        wcfg->bmap_crc32 = new_crc;
        zh->bmap_crc32   = new_crc;
        zh->spare_crc32  = *(uint32_t *)(ZMAP_SPARE_ADDR + 16380u);
        volatile struct smart_persist *smp = (volatile struct smart_persist *)SMART_PERSIST_ADDR;
        smp->total_remaps++;
        zns_wal_resync();
        cmd->res0 = new_crc;
        cmd->res1 = g_aux.r_fine_end;
        cmd->res2 = g_aux.r_foggy_end;
        aux_finish(0u);
    }
}

static void aux_slc4_die_tuple(uint32_t idx, uint16_t *ch, uint16_t *ce, uint16_t *lun) {
    uint32_t c = idx % g_aux.s4_nch;
    uint32_t d = idx / g_aux.s4_nch;
    *ch  = (uint16_t)c;
    *ce  = (uint16_t)(d & 7u);
    *lun = (uint16_t)((d >> 3) & 3u);
}

static void aux_slc4_pump(void) {
    volatile struct zns_aux_cmd *cmd = (volatile struct zns_aux_cmd *)AUX_CMD_ADDR;
    if (g_aux.s4_mode == 0u) {
        /* Single-die 4-plane SLC correctness test: sub=0 erase -> sub=1 write -> sub=2 read 4 planes */
        if (g_aux.err_st != 0u) { aux_finish(g_aux.err_st); return; }
        if (g_aux.sub == 0u) {
            if (g_aux.s4_inf > 0u) return;
            g_ipc_gen++;
            g_aux.s4_t0 = gfrc_lo();
            g_aux.s4_tag_act[0] = 1u;
            g_aux.s4_tag_gen[0] = g_ipc_gen;
            g_aux.s4_inf = 1u;
            if (send_nand_erase_mp4_ipc(g_aux.s4_ch, g_aux.s4_ce, g_aux.s4_lun, g_aux.s4_sblk, 0u, 0u, g_ipc_gen) != 0) {
                aux_finish(0xFFFEu);
            }
            return;
        }
        if (g_aux.sub == 1u) {
            if (g_aux.s4_inf > 0u) return;
            uint16_t sblks[4] = { g_aux.s4_sblk, g_aux.s4_sblk, g_aux.s4_sblk, g_aux.s4_sblk };
            uint16_t pslot = 0xFFFFu;
            if (g_aux.s4_flags & 4u) {
                /* Verify real Pool-0 zero-copy BID handoff via SRAM HS2_PRE_BID_SRAM! */
                uint16_t tmp_b[16];
                uint32_t ok = 1u;
                for (uint32_t i = 0u; i < 16u; i++) {
                    uint32_t b = 0xFFFFu;
                    for (uint32_t sp = 0u; sp < 256u; sp++) {
                        uint32_t raw = mmio_read32(0xa3040004u);
                        if (raw & 0x40000000u) { b = raw & 0x7FFFu; break; }
                    }
                    if (b == 0xFFFFu) {
                        for (uint32_t j = 0u; j < i; j++) mmio_write32(0xa3040000u, tmp_b[j]);
                        ok = 0u; break;
                    }
                    tmp_b[i] = (uint16_t)b;
                    uint32_t *dst = (uint32_t *)(0x20000000u + b * 0x1300u);
                    const uint32_t *src = (const uint32_t *)(AUX_SLC_BUF + (i << 12));
                    for (uint32_t w = 0u; w < 1024u; w++) dst[w] = src[w];
                }
                if (!ok) { aux_finish(0xFFFBu); return; }
                for (uint32_t i = 0u; i < 8u; i++) {
                    mmio_write32(HS2_PRE_BID_SRAM + (i << 2), (uint32_t)tmp_b[i * 2u] | ((uint32_t)tmp_b[i * 2u + 1u] << 16));
                }
                pslot = 0u;
            }
            g_ipc_gen++;
            g_aux.s4_t0 = gfrc_lo();
            g_aux.s4_tag_act[0] = 1u;
            g_aux.s4_tag_gen[0] = g_ipc_gen;
            g_aux.s4_inf = 1u;
            if (hs2_batch_push(0xADu, 0u, g_ipc_gen, (pslot < 120u) ? (uint8_t)pslot : 0xFFu,
                               g_aux.s4_ch, g_aux.s4_ce, g_aux.s4_lun, g_aux.s4_npg, sblks, AUX_SLC_BUF) != 0) {
                aux_finish(0xFFFEu);
                return;
            }
            hs2_batch_ring_doorbell();
            return;
        }
        if (g_aux.sub == 2u) {
            if (g_aux.pending > 0u) return;
            for (uint32_t pl = 0u; pl < 4u; pl++) {
                g_ipc_gen++;
                g_aux.wave_act[pl] = 1u;
                g_aux.wave_gen[pl] = g_ipc_gen;
                g_aux.wave_dst[pl] = AUX_SLC_BUF + 0x10000u + (pl << 14);
                g_aux.pending++;
                if (send_nand_read_slc_ipc(g_aux.s4_ch, g_aux.s4_ce, g_aux.s4_lun,
                                           (uint16_t)((g_aux.s4_sblk << 2) + pl), g_aux.s4_npg,
                                           (uint8_t)pl, g_ipc_gen) != 0) {
                    aux_finish(0xFFFEu);
                    return;
                }
            }
            return;
        }
        aux_finish(0u);
        return;
    }
    if (g_aux.s4_mode == 2u) {
        if (g_aux.err_st != 0u) { aux_finish(g_aux.err_st); return; }
        if (g_aux.sub == 0u) {
            g_aux.sub = 1u;
            for (uint32_t pl = 0u; pl < 4u; pl++) {
                g_ipc_gen++;
                g_aux.wave_act[pl] = 1u;
                g_aux.wave_gen[pl] = g_ipc_gen;
                g_aux.wave_dst[pl] = AUX_SLC_BUF + 0x10000u + (pl << 14);
                g_aux.pending++;
                if (send_nand_read_slc_ipc(g_aux.s4_ch, g_aux.s4_ce, g_aux.s4_lun,
                                           (uint16_t)((g_aux.s4_sblk << 2) + pl), g_aux.s4_npg,
                                           (uint8_t)pl, g_ipc_gen) != 0) {
                    aux_finish(0xFFFEu);
                    return;
                }
            }
            return;
        }
        aux_finish(0u);
        return;
    }
    /* Mode 1: Multi-channel 4-plane SLC throughput sweep (sub=0 optional erase, sub=1 write burst) */
    uint16_t *sblk_tbl = (uint16_t *)AUX_SLOT_MAP_ADDR;
    uint16_t *die_npg  = (uint16_t *)AUX_MF_CHAIN_ADDR;
    if (g_aux.sub == 0u) {
        uint32_t pushed = 0u;
        while (g_aux.s4_inf < g_aux.s4_max_inf && g_aux.s4_cur_d < g_aux.s4_ndies) {
            uint32_t tag = 0xFFu;
            for (uint32_t t = 0u; t < g_aux.s4_max_inf; t++) {
                if (!g_aux.s4_tag_act[t]) { tag = t; break; }
            }
            if (tag >= 112u) break;
            uint32_t d = g_aux.s4_cur_d;
            uint16_t ch, ce, lun;
            aux_slc4_die_tuple(d, &ch, &ce, &lun);
            uint16_t sblks[4] = { sblk_tbl[d], 0u, 0u, 0u };
            g_ipc_gen++;
            if (hs2_batch_push(0xAEu, (uint8_t)tag, g_ipc_gen, 0xFFu, ch, ce, lun, 0u, sblks, 0u) != 0) break;
            g_aux.s4_cur_d++;
            g_aux.s4_tag_act[tag] = 1u;
            g_aux.s4_tag_gen[tag] = g_ipc_gen;
            g_aux.s4_tag_die[tag] = (uint16_t)d;
            g_aux.s4_inf++;
            pushed++;
        }
        if (pushed) hs2_batch_ring_doorbell();
        if (g_aux.s4_inf == 0u && g_aux.s4_cur_d >= g_aux.s4_ndies) {
            g_aux.s4_t_er = gfrc_lo() - g_aux.s4_t0;
            cmd->res2 = g_aux.s4_t_er;
            if (g_aux.err_st != 0u) { cmd->res3 = g_aux.s4_err_cnt; aux_finish(g_aux.err_st); return; }
            g_aux.sub = 1u;
            g_aux.s4_done = 0u;
            g_aux.s4_cur_d = 0u;
            g_aux.s4_t0 = gfrc_lo();
        } else {
            return;
        }
    }
    if (g_aux.sub == 1u) {
        uint32_t total = (uint32_t)g_aux.s4_ndies * (uint32_t)g_aux.s4_npages;
        uint32_t dram_src = (g_aux.s4_flags & 2u) ? 0u : AUX_SLC_BUF;
        uint32_t use_p0   = (g_aux.s4_flags & 4u) ? 1u : 0u;
        uint32_t pushed = 0u;
        while (g_aux.s4_inf < g_aux.s4_max_inf) {
            uint32_t tag = 0xFFu;
            for (uint32_t t = 0u; t < g_aux.s4_max_inf; t++) {
                if (!g_aux.s4_tag_act[t]) { tag = t; break; }
            }
            if (tag >= 112u) break;
            uint32_t found = 0xFFFFu;
            for (uint32_t k = 0u; k < g_aux.s4_ndies; k++) {
                uint32_t d = g_aux.s4_cur_d + k;
                if (d >= g_aux.s4_ndies) d -= g_aux.s4_ndies;
                if (die_npg[d] >= g_aux.s4_npages) continue;
                uint16_t ch, ce, lun;
                aux_slc4_die_tuple(d, &ch, &ce, &lun);
                uint32_t did = p6_die_idx(ch, ce, lun);
                if (!p6_die_is_busy(did)) { found = d; break; }
            }
            if (found == 0xFFFFu) break;
            uint8_t pslot = 0xFFu;
            if (use_p0) {
                uint32_t u01 = mmio_read32(0xa3040010u);
                uint32_t lim = mmio_read32(0xa304000cu);
                if ((u01 & 0x7FFFu) + 48u > (lim & 0x7FFFu)) break;
                uint16_t tmp_b[16];
                uint32_t ok = 1u;
                for (uint32_t i = 0u; i < 16u; i++) {
                    uint32_t b = 0xFFFFu;
                    for (uint32_t sp = 0u; sp < 64u; sp++) {
                        uint32_t raw = mmio_read32(0xa3040004u);
                        if (raw & 0x40000000u) { b = raw & 0x7FFFu; break; }
                    }
                    if (b == 0xFFFFu) {
                        for (uint32_t j = 0u; j < i; j++) mmio_write32(0xa3040000u, tmp_b[j]);
                        ok = 0u; break;
                    }
                    tmp_b[i] = (uint16_t)b;
                }
                if (!ok) break;
                uint32_t sbase = HS2_PRE_BID_SRAM + (tag << 5);
                for (uint32_t i = 0u; i < 8u; i++) {
                    mmio_write32(sbase + (i << 2), (uint32_t)tmp_b[i * 2u] | ((uint32_t)tmp_b[i * 2u + 1u] << 16));
                }
                pslot = (uint8_t)tag;
            }
            uint16_t ch, ce, lun;
            aux_slc4_die_tuple(found, &ch, &ce, &lun);
            uint32_t did = p6_die_idx(ch, ce, lun);
            uint16_t sb = sblk_tbl[found];
            uint16_t sblks[4] = { sb, sb, sb, sb };
            uint16_t npg = die_npg[found];
            g_ipc_gen++;
            if (hs2_batch_push(0xADu, (uint8_t)tag, g_ipc_gen, pslot, ch, ce, lun, npg, sblks, dram_src) != 0) {
                if (pslot < 120u) {
                    uint32_t sbase = HS2_PRE_BID_SRAM + (tag << 5);
                    for (uint32_t i = 0u; i < 8u; i++) {
                        uint32_t w = mmio_read32(sbase + (i << 2));
                        mmio_write32(0xa3040000u, w & 0xFFFFu);
                        mmio_write32(0xa3040000u, w >> 16);
                    }
                }
                break;
            }
            p6_die_set_busy(did);
            die_npg[found] = (uint16_t)(npg + 1u);
            g_aux.s4_tag_act[tag] = 1u;
            g_aux.s4_tag_gen[tag] = g_ipc_gen;
            g_aux.s4_tag_die[tag] = (uint16_t)found;
            g_aux.s4_inf++;
            g_aux.s4_cur_d = found + 1u;
            if (g_aux.s4_cur_d >= g_aux.s4_ndies) g_aux.s4_cur_d = 0u;
            pushed++;
        }
        if (pushed) hs2_batch_ring_doorbell();
        if (g_aux.s4_inf == 0u && g_aux.s4_done >= total) {
            cmd->res0 = gfrc_lo() - g_aux.s4_t0;
            cmd->res1 = g_aux.s4_done;
            cmd->res3 = g_aux.s4_err_cnt;
            aux_finish(g_aux.err_st);
        }
    }
}

static void aux_step(void) {
    volatile struct zns_mailbox *mb   = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    volatile struct wal_cfg     *wcfg = (volatile struct wal_cfg *)WAL_CFG_ADDR;
    volatile struct zns_aux_cmd *cmd  = (volatile struct zns_aux_cmd *)AUX_CMD_ADDR;
    struct zone_state           *zt   = (struct zone_state *)ZONE_TABLE_ADDR;
    uint16_t                    *emask = (uint16_t *)ZONE_ERASED_MASK_ADDR;

    if (g_aux.err_st != 0u) {
        aux_finish(g_aux.err_st);
        return;
    }

    if (g_aux.op == AUX_OP_SLC4_BENCH) {
        aux_slc4_pump();
        return;
    }
    /* ---------- AUX_OP_ERASE_BLKS (op=6): erase cmd->arg0 descriptors @ AUX_SLC_BUF ---------- */
    if (g_aux.op == AUX_OP_ERASE_BLKS) {
        if (g_aux.idx < g_aux.cnt) {
            struct aux_erase_item *it = &((struct aux_erase_item *)AUX_SLC_BUF)[g_aux.idx];
            mb->nand_er_cnt++;
            if (send_nand_erase_ipc(it->ch, it->ce, it->lun, it->blk) != 0) aux_finish(0xFFFEu);
            return;
        }
        aux_finish(0u);
        return;
    }

    /* ---------- AUX_OP_SAVE_ZMAP (op=2): erase 8 blks + write pages 0..84 + 3x commit hdrs 85..87 ---------- */
    if (g_aux.op == AUX_OP_SAVE_ZMAP) {
        uint32_t cidx = g_aux.copy_idx & 1u;
        if (g_aux.sub == 0u) {
            if (g_aux.idx < 8u) {
                mb->nand_er_cnt++;
                if (send_nand_erase_ipc((uint16_t)g_aux.idx, 1u, 0u, wcfg->zmap_blks[cidx][g_aux.idx]) != 0) {
                    aux_finish(0xFFFEu);
                }
                return;
            }
            /* Erase done -> prep CRCs & zero padding on last map page, begin streaming pages 0..84 */
            memzero((void *)(ZONE_BLK_MAP_ADDR + ZMAP_BMAP_BYTES), (ZMAP_BMAP_PAGES * 16384u) - ZMAP_BMAP_BYTES);
            struct zmap_hdr *zh = (struct zmap_hdr *)ZMAP_HDR_ADDR;
            struct zmap_spare_page *sp = (struct zmap_spare_page *)ZMAP_SPARE_ADDR;
            zh->magic       = ZMAP_MAGIC;
            zh->version     = ZMAP_VERSION;
            zh->bmap_bytes  = ZMAP_BMAP_BYTES;
            zh->copy_idx    = cidx;
            zh->bmap_crc32  = wal_crc32((const uint8_t *)ZONE_BLK_MAP_ADDR, ZMAP_BMAP_BYTES);
            sp->bmp_crc32   = wal_crc32((const uint8_t *)ZMAP_BAD_BMP_ADDR, 16384u);
            uint32_t scrc   = wal_crc32((const uint8_t *)sp, 16380u);
            *(uint32_t *)(ZMAP_SPARE_ADDR + 16380u) = scrc;
            zh->spare_crc32 = scrc;
            /* Snapshot persisted SMART counters into ZMAP header */
            volatile struct smart_persist *smp = (volatile struct smart_persist *)SMART_PERSIST_ADDR;
            memcopy(&zh->smart, (const void *)smp, sizeof(struct smart_persist));
            zh->smart.base_rd_lbas += smp->live_rd_lbas;
            zh->smart.base_wr_lbas += smp->live_wr_lbas;
            zh->smart.base_rd_cmds += (uint64_t)mb->read_cnt;
            zh->smart.base_wr_cmds += (uint64_t)mb->write_cnt;
            zh->smart.base_erases  += (uint64_t)mb->nand_er_cnt;
            zh->smart.live_rd_lbas  = 0ull;
            zh->smart.live_wr_lbas  = 0ull;
            wcfg->bmap_crc32 = zh->bmap_crc32;
            g_aux.sub = 1u;
            g_aux.idx = 0u;
        }
        if (g_aux.sub == 1u) {
            /* Stream pages 0..87 (84 bmap + spare + bad_bmp + spare/bmp mirrors) in 8-channel parallel waves */
            if (g_aux.idx < ZMAP_HDR_SLOT0) {
                uint32_t w = 0u;
                while (w < 8u && g_aux.idx < ZMAP_HDR_SLOT0) {
                    uint32_t s = g_aux.idx++;
                    uint16_t ch  = (uint16_t)(s & 7u);
                    uint16_t npg = (uint16_t)(s >> 3);
                    uint32_t src = (s < ZMAP_BMAP_PAGES) ? (ZONE_BLK_MAP_ADDR + (s << 14))
                                 : ((s & 1u) == 0u ? ZMAP_SPARE_ADDR : ZMAP_BAD_BMP_ADDR);
                    g_ipc_gen++;
                    g_aux.wave_act[w] = 1u;
                    g_aux.wave_gen[w] = g_ipc_gen;
                    g_aux.pending++;
                    mb->nand_wr_cnt++;
                    if (send_nand_write_slc_ipc(ch, 1u, 0u, wcfg->zmap_blks[cidx][ch], npg, src, (uint8_t)w, g_ipc_gen) != 0) {
                        g_aux.wave_act[w] = 0u; g_aux.pending--; g_aux.err_st = 0xFFFEu; break;
                    }
                    w++;
                }
                if (g_aux.pending == 0u) aux_finish(g_aux.err_st ? g_aux.err_st : 0xFFFEu);
                return;
            }
            /* All 85 body pages durable -> write 3 redundant CRC-sealed commit headers @ slots 85, 86, 87 (ch=5,6,7)! */
            g_aux.sub = 2u;
            g_aux.idx = 0u;
        }
        if (g_aux.sub == 2u) {
            if (g_aux.idx < 3u) {
                uint32_t s = ZMAP_HDR_SLOT0 + g_aux.idx;
                struct zmap_hdr *zh = (struct zmap_hdr *)ZMAP_HDR_ADDR;
                zh->self_slot = s;
                zh->hdr_crc32 = 0u;
                zh->hdr_crc32 = wal_crc32((const uint8_t *)zh, 16384u);
                __asm__ volatile ("dsync" ::: "memory");
                uint16_t ch  = (uint16_t)(s & 7u);
                uint16_t npg = (uint16_t)(s >> 3);
                g_ipc_gen++;
                g_aux.wave_act[0] = 1u;
                g_aux.wave_gen[0] = g_ipc_gen;
                g_aux.pending = 1u;
                g_aux.idx++;
                mb->nand_wr_cnt++;
                if (send_nand_write_slc_ipc(ch, 1u, 0u, wcfg->zmap_blks[cidx][ch], npg, ZMAP_HDR_ADDR, 0u, g_ipc_gen) != 0) {
                    g_aux.wave_act[0] = 0u; g_aux.pending = 0u; aux_finish(0xFFFEu);
                }
                return;
            }
            cmd->res0 = ((struct zmap_hdr *)ZMAP_HDR_ADDR)->bmap_crc32;
            cmd->res_seq = ((struct zmap_hdr *)ZMAP_HDR_ADDR)->gen;
            aux_finish(0u);
            return;
        }
    }

    /* ---------- AUX_OP_LOAD_ZMAP (op=3): scan CE1/LUN0 ch=0,1,2 blks 3255..3200 @ npg=11 ---------- */
    if (g_aux.op == AUX_OP_LOAD_ZMAP) {
        if (g_aux.sub == 0u) {
            if (g_aux.scan_blk >= 3200u) {
                uint32_t w = 0u;
                for (uint32_t k = 0u; k < 3u; k++) {
                    uint16_t ch = (uint16_t)k;
                    g_ipc_gen++;
                    g_aux.wave_act[w]  = 1u;
                    g_aux.wave_gen[w]  = g_ipc_gen;
                    g_aux.wave_dst[w]  = AUX_SLC_BUF + (w << 14);
                    g_aux.wave_meta[w] = (uint16_t)(ZMAP_HDR_SLOT0 + k);
                    g_aux.pending++;
                    if (send_nand_read_slc_ipc(ch, 1u, 0u, (uint16_t)g_aux.scan_blk, 11u, (uint8_t)w, g_ipc_gen) != 0) {
                        g_aux.wave_act[w] = 0u; g_aux.pending--; g_aux.err_st = 0xFFFEu; break;
                    }
                    w++;
                }
                if (g_aux.pending == 0u) aux_finish(0xFFFEu);
                return;
            }
            if (!g_aux.best_found[0] && !g_aux.best_found[1]) {
                aux_finish(0xFF03u); /* unprovisioned: no ZMAP found */
                return;
            }
            uint32_t pick = 0u;
            if (g_aux.best_found[0] && g_aux.best_found[1]) {
                pick = (g_aux.best_gen[1] > g_aux.best_gen[0]) ? 1u : 0u;
                if (g_aux.load_try == 1u) pick = 1u - pick;
            } else {
                if (g_aux.load_try == 1u) { aux_finish(0xFF02u); return; }
                pick = g_aux.best_found[1] ? 1u : 0u;
            }
            g_aux.copy_idx = (uint8_t)pick;
            g_aux.sub = 1u;
            g_aux.idx = 0u;
        }
        if (g_aux.sub == 1u) {
            uint32_t pick = g_aux.copy_idx;
            for (uint32_t k = 0u; k < 3u; k++) {
                uint16_t ch = (uint16_t)k;
                g_ipc_gen++;
                g_aux.wave_act[k]  = 1u;
                g_aux.wave_gen[k]  = g_ipc_gen;
                g_aux.wave_dst[k]  = AUX_SLC_BUF + (k << 14);
                g_aux.wave_meta[k] = (uint16_t)(ZMAP_HDR_SLOT0 + k);
                g_aux.pending++;
                if (send_nand_read_slc_ipc(ch, 1u, 0u, g_aux.best_copy_blks[pick][ch], 11u, (uint8_t)k, g_ipc_gen) != 0) {
                    g_aux.wave_act[k] = 0u; g_aux.pending--; g_aux.err_st = 0xFFFEu; break;
                }
            }
            if (g_aux.pending == 0u) aux_finish(0xFFFEu);
            return;
        }
        if (g_aux.sub == 2u) {
            uint32_t pick = g_aux.copy_idx;
            if (g_aux.idx < (ZMAP_BAD_BMP_SLOT + 1u)) {
                uint32_t w = 0u;
                while (w < 8u && g_aux.idx < (ZMAP_BAD_BMP_SLOT + 1u)) {
                    uint32_t s = g_aux.idx++;
                    uint16_t ch  = (uint16_t)(s & 7u);
                    uint16_t npg = (uint16_t)(s >> 3);
                    uint32_t dst = (s < ZMAP_BMAP_PAGES) ? (ZONE_BLK_MAP_ADDR + (s << 14))
                                 : (s == ZMAP_SPARE_SLOT ? ZMAP_SPARE_ADDR : ZMAP_BAD_BMP_ADDR);
                    g_ipc_gen++;
                    g_aux.wave_act[w]  = 1u;
                    g_aux.wave_gen[w]  = g_ipc_gen;
                    g_aux.wave_dst[w]  = dst;
                    g_aux.wave_meta[w] = (uint16_t)s;
                    g_aux.pending++;
                    if (send_nand_read_slc_ipc(ch, 1u, 0u, g_aux.best_copy_blks[pick][ch], npg, (uint8_t)w, g_ipc_gen) != 0) {
                        g_aux.wave_act[w] = 0u; g_aux.pending--; g_aux.err_st = 0xFFFEu; break;
                    }
                    w++;
                }
                if (g_aux.pending == 0u) aux_finish(0xFFFEu);
                return;
            }
            struct zmap_hdr *zh = (struct zmap_hdr *)ZMAP_HDR_ADDR;
            struct zmap_spare_page *sp = (struct zmap_spare_page *)ZMAP_SPARE_ADDR;
            uint32_t bc  = wal_crc32((const uint8_t *)ZONE_BLK_MAP_ADDR, ZMAP_BMAP_BYTES);
            uint32_t sc  = wal_crc32((const uint8_t *)sp, 16380u);
            uint32_t bmc = wal_crc32((const uint8_t *)ZMAP_BAD_BMP_ADDR, 16384u);
            if (bc != zh->bmap_crc32 || sc != zh->spare_crc32 || bmc != sp->bmp_crc32 || sp->magic != ZMAP_SPARE_MAGIC) {
                if (g_aux.load_try == 0u) {
                    g_aux.load_try = 1u;
                    g_aux.sub = 0u;
                    g_aux.scan_blk = 3199u;
                    aux_step();
                    return;
                }
                aux_finish(0xFF02u);
                return;
            }
            wcfg->magic      = WAL_CFG_MAGIC;
            wcfg->bmap_crc32 = zh->bmap_crc32;
            for (uint32_t b = 0u; b < 2u; b++) {
                for (uint32_t ch = 0u; ch < 8u; ch++) {
                    for (uint32_t k = 0u; k < WAL_BANK_BLKS_CH; k++) {
                        wcfg->bank_blks[b][ch][k] = zh->wal_bank_blks[b][ch][k];
                    }
                    wcfg->zmap_blks[b][ch] = zh->zmap_blks[b][ch];
                }
            }
            volatile struct smart_persist *smp = (volatile struct smart_persist *)SMART_PERSIST_ADDR;
            memcopy((void *)smp, &zh->smart, sizeof(struct smart_persist));
            smp->magic         = SMART_PERSIST_MAGIC;
            smp->cur_min_spare = sp->cur_min_spare;
            smp->power_cycles++;
            smp->live_rd_lbas  = 0ull;
            smp->live_wr_lbas  = 0ull;
            cmd->res0    = zh->bmap_crc32;
            cmd->res1    = (uint32_t)zh->copy_idx;
            cmd->res2    = sp->cur_min_spare;
            cmd->res_seq = zh->gen;
            aux_finish(0u);
            return;
        }
    }

    /* ---------- AUX_OP_RECOVER_WAL (op=4): fast in-FW binary search + EXT_REFS->CKPT + 8-ch replay ---------- */
    if (g_aux.op == AUX_OP_RECOVER_WAL) {
        if (g_aux.sub == 0u) {
            if (g_aux.cur_bank >= 2u) {
                int v0 = g_aux.bres[0].valid, v1 = g_aux.bres[1].valid;
                if (!v0 && !v1) {
                    if (g_aux.bres[0].blank0 && g_aux.bres[1].blank0) {
                        aux_finish(0xFF03u); /* both banks cleanly blank -> unprovisioned empty WAL */
                    } else {
                        aux_finish(0xFF02u); /* FAIL CLOSED: non-blank corrupt/mismatched WAL! */
                    }
                    return;
                }
                g_aux.win_bank = (v0 && v1) ? ((g_aux.bres[1].head_seq > g_aux.bres[0].head_seq) ? 1u : 0u) : (v1 ? 1u : 0u);
                g_aux.sub = 4u;
            } else {
                uint16_t ch, blk, npg;
                wal_slot_to_nand(wcfg, g_aux.cur_bank, 0u, &ch, &blk, &npg);
                g_ipc_gen++;
                g_aux.wave_act[0] = 1u; g_aux.wave_gen[0] = g_ipc_gen; g_aux.wave_dst[0] = AUX_SLC_BUF;
                g_aux.pending = 1u;
                if (send_nand_read_slc_ipc(ch, 1u, 0u, blk, npg, 0u, g_ipc_gen) != 0) aux_finish(0xFFFEu);
                return;
            }
        }
        if (g_aux.sub == 1u) {
            if (g_aux.bs_lo < g_aux.bs_hi) {
                g_aux.bs_mid = (g_aux.bs_lo + g_aux.bs_hi) >> 1;
                uint16_t ch, blk, npg;
                wal_slot_to_nand(wcfg, g_aux.cur_bank, g_aux.bs_mid, &ch, &blk, &npg);
                g_ipc_gen++;
                g_aux.wave_act[0] = 1u; g_aux.wave_gen[0] = g_ipc_gen; g_aux.wave_dst[0] = AUX_SLC_BUF;
                g_aux.pending = 1u;
                if (send_nand_read_slc_ipc(ch, 1u, 0u, blk, npg, 0u, g_ipc_gen) != 0) aux_finish(0xFFFEu);
                return;
            }
            g_aux.bres[g_aux.cur_bank].end_slot = g_aux.bs_lo;
            g_aux.scan_slot = (g_aux.bs_lo + 7u < WAL_BANK_SLOTS) ? (g_aux.bs_lo + 7u) : (WAL_BANK_SLOTS - 1u);
            g_aux.walk_unclean = 0u;
            g_aux.sub = 2u;
        }
        if (g_aux.sub == 2u) {
            uint16_t ch, blk, npg;
            wal_slot_to_nand(wcfg, g_aux.cur_bank, g_aux.scan_slot, &ch, &blk, &npg);
            g_ipc_gen++;
            g_aux.wave_act[0] = 1u; g_aux.wave_gen[0] = g_ipc_gen; g_aux.wave_dst[0] = AUX_SLC_BUF;
            g_aux.pending = 1u;
            if (send_nand_read_slc_ipc(ch, 1u, 0u, blk, npg, 0u, g_ipc_gen) != 0) aux_finish(0xFFFEu);
            return;
        }
        if (g_aux.sub == 3u) {
            if (g_aux.walk_prev != 0xFFFFFFFFu) {
                uint16_t ch, blk, npg;
                wal_slot_to_nand(wcfg, g_aux.cur_bank, g_aux.walk_prev, &ch, &blk, &npg);
                g_ipc_gen++;
                g_aux.wave_act[0] = 1u; g_aux.wave_gen[0] = g_ipc_gen; g_aux.wave_dst[0] = AUX_SLC_BUF;
                g_aux.pending = 1u;
                if (send_nand_read_slc_ipc(ch, 1u, 0u, blk, npg, 0u, g_ipc_gen) != 0) aux_finish(0xFFFEu);
                return;
            }
            uint32_t b = g_aux.cur_bank;
            if (g_aux.walk_has_ckpt) {
                uint32_t *ch_arr = (uint32_t *)(AUX_MF_CHAIN_ADDR + (b << 16));
                uint32_t n = g_aux.bres[b].chain_cnt;
                for (uint32_t i = 0u; i < (n >> 1); i++) {
                    uint32_t tmp = ch_arr[i]; ch_arr[i] = ch_arr[n - 1u - i]; ch_arr[n - 1u - i] = tmp;
                }
                g_aux.bres[b].valid     = 1u;
                g_aux.bres[b].unclean   = g_aux.walk_unclean;
                g_aux.bres[b].ckpt_base = g_aux.walk_ckpt_base;
            }
            g_aux.cur_bank++;
            g_aux.sub = 0u;
            aux_step();
            return;
        }
        if (g_aux.sub == 4u) {
            uint32_t wb = g_aux.win_bank;
            uint32_t base = g_aux.bres[wb].ckpt_base;
            for (uint32_t k = 0u; k < WAL_CKPT_PAGES; k++) {
                uint16_t ch, blk, npg;
                wal_slot_to_nand(wcfg, wb, base + k, &ch, &blk, &npg);
                g_ipc_gen++;
                g_aux.wave_act[k] = 1u; g_aux.wave_gen[k] = g_ipc_gen;
                g_aux.wave_dst[k] = WAL_CKPT_BUF + (k << 14);
                g_aux.pending++;
                if (send_nand_read_slc_ipc(ch, 1u, 0u, blk, npg, (uint8_t)k, g_ipc_gen) != 0) {
                    g_aux.wave_act[k] = 0u; g_aux.pending--; g_aux.err_st = 0xFFFEu; break;
                }
            }
            if (g_aux.pending == 0u) aux_finish(0xFFFEu);
            return;
        }
        if (g_aux.sub == 5u) {
            uint32_t wb = g_aux.win_bank;
            uint32_t *ch_arr = (uint32_t *)(AUX_MF_CHAIN_ADDR + (wb << 16));
            uint32_t n = g_aux.bres[wb].chain_cnt;
            if (g_aux.mf_idx < n) {
                for (uint32_t k = 0u; k < 8u; k++) g_aux.wave_dst[k] = 0u;
                uint32_t w = 0u;
                while (w < 8u && g_aux.mf_idx < n) {
                    uint32_t s = ch_arr[g_aux.mf_idx++];
                    uint16_t ch, blk, npg;
                    wal_slot_to_nand(wcfg, wb, s, &ch, &blk, &npg);
                    g_ipc_gen++;
                    g_aux.wave_act[w]  = 1u; g_aux.wave_gen[w] = g_ipc_gen;
                    g_aux.wave_dst[w]  = AUX_SLC_BUF + (w << 14);
                    g_aux.wave_meta[w] = (uint16_t)s;
                    g_aux.pending++;
                    if (send_nand_read_slc_ipc(ch, 1u, 0u, blk, npg, (uint8_t)w, g_ipc_gen) != 0) {
                        g_aux.wave_act[w] = 0u; g_aux.pending--; g_aux.err_st = 0xFFFEu; break;
                    }
                    w++;
                }
                if (g_aux.pending == 0u) aux_finish(0xFFFEu);
                return;
            }
            if (g_aux.mf_pass == 0u) {
                uint32_t next_bidx = 0u;
                uint32_t non_empty = 0u;
                volatile uint32_t *wfl = (volatile uint32_t *)WAL_FLUSHED_LBA_ADDR;
                memzero((void *)WAL_FLUSHED_LBA_ADDR, ZNS_NUM_ZONES * 4u);
                memzero((void *)AUX_SLOT_MAP_ADDR, 131072u);
                cmd->dirty_z_cnt = 0u;
                for (uint32_t z = 0u; z < ZNS_NUM_ZONES; z++) {
                    uint64_t zbase  = (uint64_t)z << ZNS_ZONE_SHIFT;
                    uint32_t wp_rel = (uint32_t)(zt[z].wp - zbase);
                    uint8_t  sz     = zt[z].state;
                    if (sz != ZS_EMPTY || wp_rel != 0u) non_empty++;
                    if (sz == ZS_IMP_OPEN || sz == ZS_EXP_OPEN || sz == ZS_CLOSED) {
                        if (next_bidx >= ZNS_OPEN_BUFS) { aux_finish(0xFF06u); return; }
                        zt[z].buf_idx = (uint8_t)next_bidx++;
                        wfl[z] = wp_rel;
                        if (emask[z] != 0u && cmd->dirty_z_cnt < 16u) {
                            cmd->dirty_z[cmd->dirty_z_cnt++] = z;
                        }
                    } else {
                        zt[z].buf_idx = 0xFFu;
                    }
                }
                cmd->res1 = non_empty;
                g_aux.mf_pass = 1u;
                g_aux.mf_idx  = 0u;
                aux_step();
                return;
            }
            uint32_t *smap = (uint32_t *)AUX_SLOT_MAP_ADDR;
            for (uint32_t z = 0u; z < ZNS_NUM_ZONES; z++) {
                uint8_t bidx = zt[z].buf_idx;
                if (bidx >= ZNS_OPEN_BUFS) continue;
                uint32_t wp_rel = (uint32_t)(zt[z].wp - ((uint64_t)z << ZNS_ZONE_SHIFT));
                uint32_t fine_lba = zt[z].fine_end << 6;
                if (wp_rel > fine_lba) {
                    uint32_t p0 = fine_lba >> 2;
                    uint32_t p1 = ((wp_rel - 1u) >> 2) + 1u;
                    for (uint32_t p = p0; p < p1; p++) {
                        uint32_t key = ((uint32_t)bidx << 13) | (((p >> 4) & 511u) << 4) | (p & 15u);
                        if ((smap[key] & 0x80000000u) == 0u) {
                            aux_finish(0xFF04u);
                            return;
                        }
                    }
                }
            }
            g_aux.sub       = 6u;
            g_aux.data_scan = 0u;
            g_aux.rec_pages = 0u;
        }
        if (g_aux.sub == 6u) {
            uint32_t *smap = (uint32_t *)AUX_SLOT_MAP_ADDR;
            uint32_t wb = g_aux.win_bank;
            uint32_t w = 0u;
            while (w < 8u && g_aux.data_scan < 32768u) {
                uint32_t key = g_aux.data_scan++;
                uint32_t ent = smap[key];
                if ((ent & 0x80000000u) == 0u) continue;
                uint32_t wslot = ent & 0xFFFFu;
                uint32_t vlbas = (ent >> 24) & 7u;
                uint32_t bidx  = key >> 13;
                uint32_t rwl   = (key >> 4) & 511u;
                uint32_t pg    = key & 15u;
                uint32_t dst   = FOGGY_RING_BASE + (bidx << 27) + (rwl << 18) + (pg << 14);
                uint16_t ch, blk, npg;
                wal_slot_to_nand(wcfg, wb, wslot, &ch, &blk, &npg);
                g_ipc_gen++;
                g_aux.wave_act[w]  = 1u; g_aux.wave_gen[w] = g_ipc_gen;
                g_aux.wave_dst[w]  = dst;
                g_aux.wave_meta[w] = (uint16_t)vlbas;
                g_aux.pending++;
                g_aux.rec_pages++;
                if (send_nand_read_slc_ipc(ch, 1u, 0u, blk, npg, (uint8_t)w, g_ipc_gen) != 0) {
                    g_aux.wave_act[w] = 0u; g_aux.pending--; g_aux.err_st = 0xFFFEu; break;
                }
                w++;
            }
            if (g_aux.pending > 0u) { cmd->progress = g_aux.rec_pages; return; }
            uint32_t next_s = g_aux.bres[wb].head_slot + 1u;
            if (g_aux.bres[wb].end_slot > next_s) next_s = g_aux.bres[wb].end_slot;
            wcfg->active_bank        = wb;
            wcfg->next_slot          = next_s;
            wcfg->next_seq           = g_aux.bres[wb].head_seq + 1ull;
            wcfg->last_manifest_slot = g_aux.bres[wb].head_slot;
            wcfg->intent_armed       = 0u;
            wcfg->bank_erased[wb]    = WAL_BANK_ERASED_ALL;
            wcfg->bank_erased[1u - wb] = 0ull;
            zns_wal_resync();
            if (g_aux.bres[wb].unclean) {
                ((volatile struct smart_persist *)SMART_PERSIST_ADDR)->unsafe_shutdowns++;
            }
            cmd->res0    = wb;
            cmd->res2    = g_aux.rec_pages;
            cmd->res3    = g_aux.bres[wb].unclean;
            cmd->res_seq = g_aux.bres[wb].head_seq;
            aux_finish(0u);
            return;
        }
    }

    /* ---------- AUX_OP_RELOC_ZONE (op=5): erase fresh spare blks + 24-die Foggy/Fine rebuild ---------- */
    if (g_aux.op == AUX_OP_RELOC_ZONE) {
        if (g_aux.sub == 0u) {
            uint16_t *new_blks = (uint16_t *)AUX_RELOC_BLKS_ADDR;
            while (g_aux.r_er_idx < ZNS_BLKS_PER_ZONE) {
                uint32_t tier = g_aux.r_er_idx >> 5;
                if ((g_aux.r_emask & (1u << tier)) == 0u) { g_aux.r_er_idx += 32u; continue; }
                uint16_t ch, ce, lun;
                zone_die_to_tuple(g_aux.rz, g_aux.r_er_idx >> 2, &ch, &ce, &lun);
                mb->nand_er_cnt++;
                if (send_nand_erase_ipc(ch, ce, lun, new_blks[g_aux.r_er_idx]) != 0) aux_finish(0xFFFEu);
                return;
            }
            g_aux.sub = 1u;
        }
        aux_reloc_pump();
        return;
    }
}

static void aux_on_erase_done(uint16_t st) {
    if (g_aux.op == AUX_OP_RELOC_ZONE && g_aux.sub == 0u) {
        if (st != 0u) {
            uint16_t *new_blks = (uint16_t *)AUX_RELOC_BLKS_ADDR;
            uint16_t ch, ce, lun;
            zone_die_to_tuple(g_aux.rz, g_aux.r_er_idx >> 2, &ch, &ce, &lun);
            uint16_t die = (uint16_t)p6_die_idx(ch, ce, lun);
            uint32_t pl  = g_aux.r_er_idx & 3u;
            struct zmap_spare_page *sp = (struct zmap_spare_page *)ZMAP_SPARE_ADDR;
            aux_add_retired(sp, die, new_blks[g_aux.r_er_idx]);
            uint16_t nb = aux_pop_spare(sp, die, pl);
            if (nb == 0xFFFFu) { aux_finish(0xFFF0u); return; }
            new_blks[g_aux.r_er_idx] = nb;
            aux_step();
            return;
        }
        g_aux.r_er_idx++;
        aux_step();
        return;
    }
    if (st != 0u) { aux_finish(st); return; }
    g_aux.idx++;
    aux_step();
}

static void aux_on_hs2_done(uint16_t st, uint8_t gen, uint32_t tag) {
    if (g_aux.op == AUX_OP_SLC4_BENCH) {
        if (tag >= 112u || !g_aux.s4_tag_act[tag] || g_aux.s4_tag_gen[tag] != gen) return;
        g_aux.s4_tag_act[tag] = 0u;
        if (g_aux.s4_inf > 0u) g_aux.s4_inf--;
        if (st != 0u) {
            g_aux.s4_err_cnt++;
            if (g_aux.err_st == 0u) g_aux.err_st = st;
        }
        volatile struct zns_aux_cmd *cmd = (volatile struct zns_aux_cmd *)AUX_CMD_ADDR;
        if (g_aux.s4_mode == 0u) {
            uint32_t dt = gfrc_lo() - g_aux.s4_t0;
            if (g_aux.sub == 0u) { cmd->res2 = dt; g_aux.sub = 1u; }
            else if (g_aux.sub == 1u) { cmd->res0 = dt; cmd->res1 = 1u; g_aux.sub = 2u; }
        } else if (g_aux.s4_mode == 1u) {
            if (g_aux.sub == 1u) {
                uint16_t ch, ce, lun;
                aux_slc4_die_tuple(g_aux.s4_tag_die[tag], &ch, &ce, &lun);
                p6_die_clr_busy(p6_die_idx(ch, ce, lun));
                g_aux.s4_done++;
                cmd->progress = g_aux.s4_done;
            }
        }
        aux_slc4_pump();
        return;
    }
    if (g_aux.op == AUX_OP_RELOC_ZONE) {
        if (tag >= 28u || !g_aux.r_wr_act[tag] || g_aux.r_wr_gen[tag] != gen) return;
        g_aux.r_wr_act[tag] = 0u;
        p6_die_clr_busy(g_aux.r_wr_die[tag]);
        if (g_aux.r_wr_pend > 0u) g_aux.r_wr_pend--;
        if (st != 0u && g_aux.err_st == 0u) g_aux.err_st = st;
        if (st == 0u) {
            uint32_t bit = g_aux.r_wr_swl[tag] & 511u;
            if (g_aux.r_wr_fine[tag]) {
                g_aux.r_fine_bm[bit >> 5] |= (1u << (bit & 31u));
                while (g_aux.r_fine_end < g_aux.r_foggy_end) {
                    uint32_t fb = g_aux.r_fine_end & 511u;
                    if (!is_qlc_2pass_npg(rel_wl_to_npg(g_aux.r_fine_end))) { g_aux.r_fine_end++; continue; }
                    if ((g_aux.r_fine_bm[fb >> 5] & (1u << (fb & 31u))) == 0u) break;
                    g_aux.r_fine_bm[fb >> 5] &= ~(1u << (fb & 31u));
                    g_aux.r_fine_end++;
                }
            } else {
                g_aux.r_foggy_bm[bit >> 5] |= (1u << (bit & 31u));
                while (g_aux.r_foggy_end < g_aux.r_staged) {
                    uint32_t fb = g_aux.r_foggy_end & 511u;
                    if ((g_aux.r_foggy_bm[fb >> 5] & (1u << (fb & 31u))) == 0u) break;
                    g_aux.r_foggy_bm[fb >> 5] &= ~(1u << (fb & 31u));
                    g_aux.r_foggy_end++;
                }
                while (g_aux.r_fine_end < g_aux.r_foggy_end &&
                       !is_qlc_2pass_npg(rel_wl_to_npg(g_aux.r_fine_end))) {
                    g_aux.r_fine_end++;
                }
            }
            if (g_aux.r_fine_sub < g_aux.r_fine_end) g_aux.r_fine_sub = g_aux.r_fine_end;
        }
        aux_reloc_pump();
        return;
    }
    if (tag >= 8u || !g_aux.wave_act[tag] || g_aux.wave_gen[tag] != gen) return;
    g_aux.wave_act[tag] = 0u;
    if (st != 0u && g_aux.err_st == 0u) g_aux.err_st = st;
    if (g_aux.pending > 0u) g_aux.pending--;
    if (g_aux.pending == 0u) aux_step();
}

static void aux_reloc_next_retry_or_advance(void) {
    uint32_t wl = swl_to_wl96(g_aux.r_rd_swl);
    uint32_t dg = g_aux.r_rd_swl - ((wl << 6) + (wl << 5));
    uint16_t ch, ce, lun;
    zone_die_to_tuple(g_aux.rz, dg, &ch, &ce, &lun);
    uint32_t die_id = p6_die_idx(ch, ce, lun);
    if (g_aux.err_st == 0u) {
        for (uint32_t k = 0u; k < 16u; k++) {
            if (g_aux.wave_act[k] == 2u) {
                g_aux.wave_act[k] = 0u;
                g_aux.r_ret_ch   = ch;
                g_aux.r_ret_ce   = ce;
                g_aux.r_ret_lun  = lun;
                g_aux.r_ret_blk  = g_aux.wave_meta[k];
                g_aux.r_ret_npg  = (uint16_t)((wl << 2) | (k & 3u));
                g_aux.r_ret_dst  = g_aux.wave_dst[k];
                g_aux.r_ret_step = 0u;
                g_aux.r_ret_err  = 0u;
                g_aux.r_ret_st   = 1u;
                p6_die_clr_busy(die_id);
                aux_reloc_pump();
                return;
            }
        }
        g_aux.r_staged++;
    }
    p6_die_clr_busy(die_id);
    aux_reloc_pump();
}

static void aux_on_trim_done(uint16_t st, uint8_t gen) {
    if (!g_aux.active || g_aux.op != AUX_OP_RELOC_ZONE || g_aux.r_ret_gen != gen) return;
    if (g_aux.r_ret_st == 4u) {
        if (st == 0u) g_aux.r_ret_st = 2u;
        else { g_aux.r_ret_err = 0xFF02u; g_aux.r_ret_st = 3u; }
        aux_reloc_pump();
    } else if (g_aux.r_ret_st == 6u) {
        if (g_aux.r_ret_err != 0u && g_aux.err_st == 0u) g_aux.err_st = g_aux.r_ret_err;
        g_aux.r_ret_st = 0u;
        aux_reloc_next_retry_or_advance();
    }
}

static void aux_on_hs3_done(uint16_t st, uint8_t raw_st, uint8_t gen, uint32_t tag,
                            const uint16_t bids[4], uint8_t bids_ok) {
    volatile struct wal_cfg *wcfg = (volatile struct wal_cfg *)WAL_CFG_ADDR;
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    uint16_t *emask = (uint16_t *)ZONE_ERASED_MASK_ADDR;

    if (g_aux.op == AUX_OP_RELOC_ZONE) {
        if (tag == 20u && g_aux.r_ret_st == 5u && g_aux.r_ret_gen == gen) {
            if (g_aux.r_rd_pend > 0u) g_aux.r_rd_pend--;
            if (st == 0u) {
                aux_copy_hs3_bufs_to_dram(bids, bids_ok, g_aux.r_ret_dst, 4u);
                (*(volatile uint32_t *)(BATCH_STATS_ADDR + 40u))++;
                g_aux.r_ret_err = 0u;
                g_aux.r_ret_st  = 3u;
            } else {
                if (bids_ok) free_pool0_bids_ex(bids, bids_ok == 2u ? 1u : 0u);
                if (st == 0xFF02u && g_aux.r_ret_step + 1u < RD_TRIM_STEPS) {
                    g_aux.r_ret_step++;
                    g_aux.r_ret_st = 1u;
                    p6_die_clr_busy(p6_die_idx(g_aux.r_ret_ch, g_aux.r_ret_ce, g_aux.r_ret_lun));
                } else {
                    g_aux.r_ret_err = st ? st : 0xFF02u;
                    g_aux.r_ret_st  = 3u;
                }
            }
            aux_reloc_pump();
            return;
        }
        if (tag >= 16u || !g_aux.wave_act[tag] || g_aux.wave_gen[tag] != gen) {
            if (bids_ok) free_pool0_bids_ex(bids, bids_ok == 2u ? 1u : 0u);
            return;
        }
        g_aux.wave_act[tag] = 0u;
        if (g_aux.r_rd_pend > 0u) g_aux.r_rd_pend--;
        if (st == 0u) {
            aux_copy_hs3_bufs_to_dram(bids, bids_ok, g_aux.wave_dst[tag], 4u);
            g_aux.wave_meta[tag] = 0u;
        } else {
            if (bids_ok) free_pool0_bids_ex(bids, bids_ok == 2u ? 1u : 0u);
            if (st == 0xFF02u) {
                g_aux.wave_act[tag] = 2u;
            } else if (g_aux.err_st == 0u) {
                g_aux.err_st = st;
            }
        }
        if (g_aux.r_rd_pend > 0u) return;
        aux_reloc_next_retry_or_advance();
        return;
    }

    if (tag >= 8u || !g_aux.wave_act[tag] || g_aux.wave_gen[tag] != gen) {
        if (bids_ok) free_pool0_bids_ex(bids, bids_ok == 2u ? 1u : 0u);
        return;
    }
    g_aux.wave_act[tag] = 0u;
    if (st == 0u) {
        uint32_t vlbas = (g_aux.op == AUX_OP_RECOVER_WAL && g_aux.sub == 6u) ? g_aux.wave_meta[tag] : 4u;
        aux_copy_hs3_bufs_to_dram(bids, bids_ok, g_aux.wave_dst[tag], vlbas);
    } else {
        if (bids_ok) free_pool0_bids_ex(bids, bids_ok == 2u ? 1u : 0u);
        if (g_aux.op == AUX_OP_LOAD_ZMAP && g_aux.sub == 2u) {
            if (g_aux.err_st == 0u) g_aux.err_st = st;
        } else if (g_aux.op == AUX_OP_RECOVER_WAL && g_aux.sub >= 4u) {
            if (g_aux.err_st == 0u) g_aux.err_st = st;
        }
        else if (g_aux.op == AUX_OP_SLC4_BENCH) {
            if (g_aux.err_st == 0u) g_aux.err_st = st;
        }
    }
    if (g_aux.pending > 0u) g_aux.pending--;
    if (g_aux.pending > 0u) return;
    if (g_aux.err_st != 0u) {
        aux_step();
        return;
    }
    if (g_aux.op == AUX_OP_SLC4_BENCH) {
        g_aux.sub = 3u;
        aux_slc4_pump();
        return;
    }
    if (g_aux.op == AUX_OP_LOAD_ZMAP) {
        if (g_aux.sub == 0u) {
            for (uint32_t k = 0u; k < 3u; k++) {
                struct zmap_hdr *h = (struct zmap_hdr *)(AUX_SLC_BUF + (k << 14));
                if (aux_check_zmap_hdr(h, ZMAP_HDR_SLOT0 + k)) {
                    uint32_t ci = h->copy_idx & 1u;
                    if (!g_aux.best_found[ci] || h->gen > g_aux.best_gen[ci]) {
                        g_aux.best_found[ci] = 1u;
                        g_aux.best_gen[ci]   = h->gen;
                        for (uint32_t c = 0u; c < 8u; c++) g_aux.best_copy_blks[ci][c] = h->zmap_blks[ci][c];
                    }
                }
            }
            memzero((void *)AUX_SLC_BUF, 3u * 16384u);
            if (g_aux.scan_blk > 3200u) g_aux.scan_blk--;
            else g_aux.scan_blk = 3199u;
            aux_step();
            return;
        }
        if (g_aux.sub == 1u) {
            int found = 0;
            for (uint32_t k = 0u; k < 3u; k++) {
                struct zmap_hdr *h = (struct zmap_hdr *)(AUX_SLC_BUF + (k << 14));
                if (aux_check_zmap_hdr(h, ZMAP_HDR_SLOT0 + k)) {
                    memcopy((void *)ZMAP_HDR_ADDR, (const void *)h, 16384u);
                    found = 1;
                    break;
                }
            }
            if (!found) { aux_finish(0xFF02u); return; }
            g_aux.sub = 2u;
            g_aux.idx = 0u;
            aux_step();
            return;
        }
        aux_step();
        return;
    }

    if (g_aux.op == AUX_OP_RECOVER_WAL) {
        uint32_t b = g_aux.cur_bank;
        if (g_aux.sub == 0u) {
            if (raw_st == 0x03u) {
                g_aux.bres[b].blank0 = 1u;
                g_aux.cur_bank++;
                aux_step();
                return;
            }
            g_aux.bs_lo = 1u;
            g_aux.bs_hi = WAL_BANK_SLOTS;
            g_aux.sub   = 1u;
            aux_step();
            return;
        }
        if (g_aux.sub == 1u) {
            if (raw_st == 0x03u) g_aux.bs_hi = g_aux.bs_mid;
            else g_aux.bs_lo = g_aux.bs_mid + 1u;
            aux_step();
            return;
        }
        if (g_aux.sub == 2u) {
            struct wal_manifest_page *mf = (struct wal_manifest_page *)AUX_SLC_BUF;
            if (st == 0u && aux_check_wal_mf(mf, b, g_aux.scan_slot, wcfg->bmap_crc32)) {
                if (mf->rec_type == WAL_TYPE_OPEN_INTENT) {
                    g_aux.walk_unclean = 1u;
                } else if (mf->rec_type == WAL_TYPE_DELTA || mf->rec_type == WAL_TYPE_CKPT) {
                    uint32_t *ch_arr = (uint32_t *)(AUX_MF_CHAIN_ADDR + (b << 16));
                    ch_arr[0] = g_aux.scan_slot;
                    g_aux.bres[b].head_slot = g_aux.scan_slot;
                    g_aux.bres[b].head_seq  = mf->seq;
                    g_aux.bres[b].chain_cnt = 1u;
                    g_aux.walk_prev         = mf->prev_manifest_slot;
                    g_aux.walk_seq          = mf->seq;
                    g_aux.walk_has_ckpt     = (mf->rec_type == WAL_TYPE_CKPT) ? 1u : 0u;
                    g_aux.walk_ckpt_base    = mf->ckpt_base_slot;
                    g_aux.walk_ckpt_seq     = mf->seq;
                    g_aux.sub               = 3u;
                    aux_step();
                    return;
                }
            }
            if (g_aux.scan_slot == 0u) {
                g_aux.cur_bank++;
                g_aux.sub = 0u;
                aux_step();
                return;
            }
            g_aux.scan_slot--;
            aux_step();
            return;
        }
        if (g_aux.sub == 3u) {
            struct wal_manifest_page *mf = (struct wal_manifest_page *)AUX_SLC_BUF;
            uint32_t *ch_arr = (uint32_t *)(AUX_MF_CHAIN_ADDR + (b << 16));
            uint32_t prev_s  = g_aux.walk_prev;
            uint32_t last_s  = ch_arr[g_aux.bres[b].chain_cnt - 1u];
            if (st != 0u || prev_s >= last_s || g_aux.bres[b].chain_cnt >= 16384u ||
                !aux_check_wal_mf(mf, b, prev_s, wcfg->bmap_crc32) || mf->seq > g_aux.walk_seq ||
                mf->rec_type == WAL_TYPE_OPEN_INTENT) {
                g_aux.cur_bank++;
                g_aux.sub = 0u;
                aux_step();
                return;
            }
            if (g_aux.walk_has_ckpt && (mf->rec_type != WAL_TYPE_EXT_REFS || mf->seq != g_aux.walk_ckpt_seq)) {
                g_aux.cur_bank++;
                g_aux.sub = 0u;
                aux_step();
                return;
            }
            if (mf->rec_type == WAL_TYPE_CKPT) {
                g_aux.walk_has_ckpt  = 1u;
                g_aux.walk_ckpt_base = mf->ckpt_base_slot;
                g_aux.walk_ckpt_seq  = mf->seq;
            }
            ch_arr[g_aux.bres[b].chain_cnt++] = prev_s;
            g_aux.walk_prev = mf->prev_manifest_slot;
            g_aux.walk_seq  = mf->seq;
            aux_step();
            return;
        }
        if (g_aux.sub == 4u) {
            struct wal_zone_entry *ze = (struct wal_zone_entry *)WAL_CKPT_BUF;
            for (uint32_t z = 0u; z < ZNS_NUM_ZONES; z++) {
                uint64_t zbase    = (uint64_t)z << ZNS_ZONE_SHIFT;
                uint32_t zf       = ze[z].z_and_flags;
                zt[z].wp          = zbase + (uint64_t)ze[z].wp_rel;
                zt[z].written_end = zbase + (uint64_t)ze[z].written_end_rel;
                zt[z].fine_end    = (zf & (1u << 28)) ? ZNS_ZONE_SWLS : (uint32_t)ze[z].fine_end;
                zt[z].foggy_end   = (zf & (1u << 15)) ? ZNS_ZONE_SWLS : (uint32_t)ze[z].foggy_end;
                zt[z].state       = (uint8_t)((zf >> 11) & 0xFu);
                zt[z].buf_idx     = 0xFFu;
                emask[z]          = (uint16_t)((zf >> 16) & 0xFFFu);
            }
            g_aux.sub     = 5u;
            g_aux.mf_pass = 0u;
            g_aux.mf_idx  = 0u;
            aux_step();
            return;
        }
        if (g_aux.sub == 5u) {
            uint32_t wb = g_aux.win_bank;
            uint32_t *smap = (uint32_t *)AUX_SLOT_MAP_ADDR;
            for (uint32_t w = 0u; w < 8u; w++) {
                if (g_aux.wave_dst[w] == 0u) continue;
                struct wal_manifest_page *mf = (struct wal_manifest_page *)g_aux.wave_dst[w];
                g_aux.wave_dst[w] = 0u;
                if (!aux_check_wal_mf(mf, wb, g_aux.wave_meta[w], wcfg->bmap_crc32)) {
                    aux_finish(0xFF02u);
                    return;
                }
                if (g_aux.mf_pass == 0u) {
                    if (mf->rec_type == WAL_TYPE_DELTA) {
                        for (uint32_t i = 0u; i < mf->n_zones; i++) {
                            uint32_t zf = mf->zones[i].z_and_flags;
                            uint32_t z  = zf & 0x7FFu;
                            if (z < ZNS_NUM_ZONES) {
                                uint64_t zbase = (uint64_t)z << ZNS_ZONE_SHIFT;
                                zt[z].wp          = zbase + (uint64_t)mf->zones[i].wp_rel;
                                zt[z].written_end = zbase + (uint64_t)mf->zones[i].written_end_rel;
                                zt[z].fine_end    = (zf & (1u << 28)) ? ZNS_ZONE_SWLS : (uint32_t)mf->zones[i].fine_end;
                                zt[z].foggy_end   = (zf & (1u << 15)) ? ZNS_ZONE_SWLS : (uint32_t)mf->zones[i].foggy_end;
                                zt[z].state       = (uint8_t)((zf >> 11) & 0xFu);
                                emask[z]          = (uint16_t)((zf >> 16) & 0xFFFu);
                            }
                        }
                    }
                } else {
                    for (uint32_t i = 0u; i < mf->n_data_refs; i++) {
                        uint32_t gp = mf->refs[i].gpage;
                        uint32_t z  = gp >> 20;
                        uint32_t pz = gp & 0xFFFFFu;
                        if (z < ZNS_NUM_ZONES && zt[z].buf_idx < ZNS_OPEN_BUFS) {
                            uint32_t bidx   = zt[z].buf_idx;
                            uint32_t wp_rel = (uint32_t)(zt[z].wp - ((uint64_t)z << ZNS_ZONE_SHIFT));
                            uint32_t fine_p = zt[z].fine_end << 4;
                            uint32_t wp_p   = wp_rel ? (((wp_rel - 1u) >> 2) + 1u) : 0u;
                            if (pz >= fine_p && pz < wp_p) {
                                uint32_t key = (bidx << 13) | (((pz >> 4) & 511u) << 4) | (pz & 15u);
                                smap[key] = 0x80000000u | ((uint32_t)mf->refs[i].valid_lbas << 24) |
                                            (uint32_t)mf->refs[i].wal_slot;
                            }
                        }
                    }
                }
            }
            aux_step();
            return;
        }
        aux_step();
        return;
    }
}

static void zns_aux_start(uint8_t ping_epoch) {
    volatile struct zns_mailbox *mb  = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    volatile struct zns_aux_cmd *cmd = (volatile struct zns_aux_cmd *)AUX_CMD_ADDR;
    if (cmd->magic != AUX_CMD_MAGIC || cmd->state != AUX_ST_PENDING) return;
    if ((uint8_t)(cmd->epoch & 0xFFu) != ping_epoch) return;
    if (g_nand.op != NAND_OP_IDLE || !p6_is_idle() || g_aux.active) return;

    memzero((void *)&g_aux, sizeof(g_aux));
    g_aux.active   = 1u;
    g_aux.op       = (uint8_t)cmd->op;
    g_aux.epoch    = cmd->epoch;
    cmd->state     = AUX_ST_RUNNING;
    cmd->status    = 0u;
    cmd->progress  = 0u;
    g_nand.op      = NAND_OP_AUX;
    mb->dbg_nand_op = NAND_OP_AUX;

    if (g_aux.op == AUX_OP_SAVE_ZMAP) {
        g_aux.copy_idx = (uint8_t)(cmd->arg0 & 1u);
    } else if (g_aux.op == AUX_OP_LOAD_ZMAP) {
        g_aux.scan_blk = 3255u;
        memzero((void *)AUX_SLC_BUF, 3u * 16384u);
    } else if (g_aux.op == AUX_OP_RECOVER_WAL) {
        g_aux.cur_bank = 0u;
    } else if (g_aux.op == AUX_OP_ERASE_BLKS) {
        g_aux.cnt = cmd->arg0;
        if (g_aux.cnt > 512u) { aux_finish(0xFF01u); return; }
    } else if (g_aux.op == AUX_OP_COMMIT_CKPT) {
        g_nand.op = NAND_OP_IDLE;
        if (!wal_commit_start(0xFFFFu, 0u, 1)) {
            aux_finish(0xFFFEu);
        }
        return;
    } else if (g_aux.op == AUX_OP_RECLAIM_P5) {
        uint8_t *m = (uint8_t *)FW_IPC_ALLOC(1);
        if (!m) { aux_finish(0xFFFEu); return; }
        memzero(m, 32u);
        *(uint32_t *)(m + 0) = 0xFFFFFFFFu;
        m[4] = 8u; m[5] = 0xACu;
        g_p6_hs2_tx_cnt++;
        FW_IPC_SEND(776u, (uint32_t)m, 32u);
        aux_finish(0u);
        return;
    } else if (g_aux.op == AUX_OP_RELOC_ZONE) {
        uint32_t z = cmd->arg0;
        struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
        uint16_t *emask = (uint16_t *)ZONE_ERASED_MASK_ADDR;
        if (z >= ZNS_NUM_ZONES || zt[z].buf_idx >= ZNS_OPEN_BUFS || emask[z] == 0u) {
            aux_finish(0u);
            return;
        }
        g_aux.rz           = z;
        g_aux.r_bidx       = zt[z].buf_idx;
        g_aux.r_emask      = emask[z];
        g_aux.r_orig_fine  = zt[z].fine_end;
        g_aux.r_orig_foggy = zt[z].foggy_end;
        uint16_t *bmap     = (uint16_t *)ZONE_BLK_MAP_ADDR;
        uint16_t *new_blks = (uint16_t *)AUX_RELOC_BLKS_ADDR;
        uint16_t *old_blks = (uint16_t *)(AUX_RELOC_BLKS_ADDR + 1024u);
        struct zmap_spare_page *sp = (struct zmap_spare_page *)ZMAP_SPARE_ADDR;
        for (uint32_t k = 0u; k < ZNS_BLKS_PER_ZONE; k++) {
            old_blks[k] = bmap[z * ZNS_BLKS_PER_ZONE + k];
            new_blks[k] = old_blks[k];
        }
        for (uint32_t t = 0u; t < ZNS_ZONE_TIERS; t++) {
            if ((g_aux.r_emask & (1u << t)) == 0u) continue;
            for (uint32_t ch = 0u; ch < 8u; ch++) {
                uint32_t dg = (t << 3) | ch;
                uint16_t rc, rce, rlun;
                zone_die_to_tuple(z, dg, &rc, &rce, &rlun);
                uint16_t die_id = (uint16_t)p6_die_idx(rc, rce, rlun);
                for (uint32_t pl = 0u; pl < 4u; pl++) {
                    uint16_t nb = aux_pop_spare(sp, die_id, pl);
                    if (nb == 0xFFFFu) { aux_finish(0xFFF0u); return; }
                    new_blks[(dg << 2) + pl] = nb;
                }
            }
        }
        g_aux.r_er_idx = 0u;
    } else if (g_aux.op == AUX_OP_SLC4_BENCH) {
        g_aux.s4_mode  = (uint8_t)(cmd->arg1 & 0xFFu);
        g_aux.s4_flags = (uint8_t)((cmd->arg1 >> 8) & 0xFFu);
        if (g_aux.s4_mode == 0u || g_aux.s4_mode == 2u) {
            g_aux.s4_ch   = (uint16_t)(cmd->arg0 & 7u);
            g_aux.s4_ce   = (uint16_t)((cmd->arg0 >> 8) & 7u);
            g_aux.s4_lun  = (uint16_t)((cmd->arg0 >> 16) & 3u);
            g_aux.s4_sblk = (uint16_t)((cmd->arg0 >> 20) & 0x3FFu);
            g_aux.s4_npg  = (uint16_t)((cmd->arg1 >> 16) & 0x3FFu);
        } else if (g_aux.s4_mode == 1u) {
            g_aux.s4_nch     = (uint8_t)(cmd->arg0 & 0xFFu);
            g_aux.s4_dpc     = (uint8_t)((cmd->arg0 >> 8) & 0xFFu);
            g_aux.s4_npages  = (uint16_t)((cmd->arg0 >> 16) & 0xFFu);
            g_aux.s4_max_inf = (uint8_t)((cmd->arg0 >> 24) & 0xFFu);
            if (g_aux.s4_nch < 1u || g_aux.s4_nch > 8u) g_aux.s4_nch = 8u;
            if (g_aux.s4_dpc < 1u || g_aux.s4_dpc > 32u) g_aux.s4_dpc = 1u;
            if (g_aux.s4_npages < 1u) g_aux.s4_npages = 1u;
            if (g_aux.s4_max_inf < 1u || g_aux.s4_max_inf > 112u) g_aux.s4_max_inf = 64u;
            g_aux.s4_ndies = (uint16_t)((uint32_t)g_aux.s4_nch * (uint32_t)g_aux.s4_dpc);
            memzero((void *)AUX_MF_CHAIN_ADDR, 512u);
            for (uint32_t i = 0u; i < 8u; i++) g_p6_die_busy[i] = 0u;
            g_aux.sub   = (g_aux.s4_flags & 1u) ? 0u : 1u;
            g_aux.s4_t0 = gfrc_lo();
        } else {
            aux_finish(0xFF01u);
            return;
        }
    } else {
        aux_finish(0xFF01u);
        return;
    }
    aux_step();
}

/* Eliminates FE_FeTask 0x9b6c IPC-294 starvation of 0x9d24 (HostDMADone) & 0x9e2e (0xa4d0)!
 * Drains live HW HostDMA completion FIFOs 9 & 10 and invokes stock 0x8000e404 callbacks ONCE per batch. */
static inline uint32_t hw_fifo_status(void);
static inline uint32_t hw_fifo_out_ready(void) {
    register uint32_t r0 __asm__("r0");
    __asm__ volatile (".short 0x200a, 0x0880" : "=r"(r0) :: "memory"); /* mov r0, r34 */
    return r0;
}

static void zns_service_host_dma_now(void) {
    if (g_in_dma_svc || (g_p6_rd_dma_cnt == 0u && g_p6_wr_dma_cnt == 0u)) return;
    volatile uint32_t *q = (volatile uint32_t *)0x8000e404u;
    uint32_t fstat = hw_fifo_status();
    if ((fstat & ((1u << 9) | (1u << 10))) == 0u &&
        *(volatile uint32_t *)0x20e6b5b8u == 0u &&
        q[0] == (uint32_t)q && q[1] == (uint32_t)q) {
        return;
    }
    g_in_dma_svc = 1u;
    ((volatile uint32_t *)BATCH_STATS_ADDR)[24]++;
    uint32_t t_f0 = gfrc_lo();
    uint32_t did_f9 = 0u, did_f10 = 0u;
    /* FIFO 9 = Host->Device (PRP-list fetch + Write data) */
    if (fstat & (1u << 9)) {
        did_f9 = 1u;
        ((fn_void_2)0x20e4a6f8u)(9u, 0u);
    }
    /* FIFO 10 = Device->Host (stock HostDMADone for rare non-HS1 fallback reads) */
    if (fstat & (1u << 10)) {
        did_f10 = 1u;
        ((fn_void_2)0x20e4a6f8u)(10u, 1u);
    }
    if (did_f9) ((volatile uint32_t *)BATCH_STATS_ADDR)[60]++;
    if (did_f10) ((volatile uint32_t *)BATCH_STATS_ADDR)[61]++;
    if (!did_f9 && !did_f10) ((volatile uint32_t *)BATCH_STATS_ADDR)[62]++;
    uint32_t def_cnt = *(volatile uint32_t *)0x20e6b5b8u;
    if (def_cnt != 0u) {
        volatile uint32_t *pst = (volatile uint32_t *)BATCH_STATS_ADDR;
        if (def_cnt > pst[9]) pst[9] = def_cnt;
        if ((hw_fifo_out_ready() & (1u << 7)) != 0u) {
            ((fn_void_2)0x20e4a900u)(0u, 9u);
        }
    }
    uint32_t t_f1 = gfrc_lo();
    ((volatile uint32_t *)BATCH_STATS_ADDR)[20] += (t_f1 - t_f0);
    uint32_t did_cb = 0u;
    while (!(q[0] == (uint32_t)q && q[1] == (uint32_t)q)) {
        uint32_t node    = q[1];
        uint32_t next    = *(volatile uint32_t *)(node + 4u);
        uint32_t slot_id = *(volatile uint32_t *)(node + 8u);
        q[1] = next;
        q[2]--;
        *(volatile uint32_t *)next = (uint32_t)q;
        ((fn_void_2)0x20def3f8u)(0x8000e5a8u, node);
        if (slot_id >= 512u) {
            ((fn_void_1)0x20deefe0u)(slot_id);
            continue;
        }
        uint32_t sqe = *(volatile uint32_t *)0x8001a30cu + (slot_id << 6);
        uint32_t cb  = *(volatile uint32_t *)(sqe + 0x2cu);
        if (cb) {
            ((volatile uint32_t *)BATCH_STATS_ADDR)[30]++;
            ((fn_void_2)cb)(sqe, slot_id);
            did_cb = 1u;
        }
    }
    if (did_cb) {
        ((volatile uint32_t *)BATCH_STATS_ADDR)[26] += (gfrc_lo() - t_f1);
    }
    g_in_dma_svc = 0u;
}

static inline uint32_t hw_fifo_status(void) {
    register uint32_t r0 __asm__("r0");
    __asm__ volatile (".short 0x200a, 0x0800" : "=r"(r0) :: "memory"); /* mov r0, r32 */
    return r0;
}

static volatile uint32_t g_in_q1_drain;

/* Stock FE_FeTask 0xd740 (Q1) and 0xa4d0 (Q2) pop ONLY ONE NVMe command per event-loop cycle,
 * starving QD > 4 whenever IPC 294 is busy. Drain waiting Q1 + Q2 commands cleanly ONLY at outer FE boundaries! */
void zns_io_dispatch(uint32_t slot_id, uint32_t orig_flags);
static __attribute__((noinline)) void zns_drain_q1_fifo(void) {
    if (g_in_q1_drain || g_p6_in_pump || g_in_dma_svc) return;
    if ((hw_fifo_status() & (1u << 1)) == 0u) return;
    g_in_q1_drain = 1u;
    uint32_t t_q0 = gfrc_lo();
    uint32_t popped = 0u;
    uint32_t sqe_base = *(volatile uint32_t *)0x8001a310u;
    for (uint32_t lim = 0u; lim < 24u; lim++) {
        if ((hw_fifo_status() & (1u << 1)) == 0u) break;
        if ((uint32_t)(g_io_tail - g_io_head) >= 48u) break;
        if (*(volatile uint32_t *)0x8000e2a0u <= 1u) break;
        uint32_t w    = ((fn_u32_1)0x000143d0u)(1u);
        uint32_t slot = w & 0x1FFu;
        if ((w & (1u << 14)) == 0u) ((fn_void_1)0x00014388u)(slot);
        uint32_t *sqe = (uint32_t *)(sqe_base + (slot << 6));
        sqe[0x3Cu / 4u] |= 0x80000000u;
        if (((fn_u32_1)0x20e01cd8u)(slot) == 0u) sqe[0x34u / 4u] = 0xFFFFFFFFu;
        zns_io_dispatch(slot, 0u);
        popped++;
    }
    if (popped) {
        if ((hw_fifo_status() & (1u << 1)) == 0u) {
            ((fn_void_2)0x0000c264u)(1u << 13, 1u);
            ((fn_void_2)0x0000c280u)(1u << 13, 1u);
        } else {
            ((fn_void_2)0x0000c2c0u)(1u << 13, 1u);
        }
        ((fn_void_2)0x00015d80u)(1u, 0u);
        ((volatile uint32_t *)BATCH_STATS_ADDR)[22] += popped;
        ((volatile uint32_t *)BATCH_STATS_ADDR)[27] += (gfrc_lo() - t_q0);
    }
    g_in_q1_drain = 0u;
}


static void zns_nand_ipc_done_cb(uint32_t reply_msg) {
    if (g_assert_frozen) { FW_IPC_FREE(reply_msg); return; }
    uint16_t st       = *(uint16_t *)reply_msg;
    uint8_t  raw_st   = ((uint8_t *)reply_msg)[2];
    uint8_t  gen      = ((uint8_t *)reply_msg)[6];
    uint8_t  tag_byte = ((uint8_t *)reply_msg)[7];
    FW_IPC_FREE(reply_msg);

    /* Dispatch zero-NAND AUX wakeup ping (tag=31, raw_st=0xAF) BEFORE normal read/error accounting! */
    if (tag_byte == (0x80u | 31u) && raw_st == 0xAFu) {
        zns_aux_start(gen);
        return;
    }

    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    mb->nand_last_st = st;
    if (st != 0u && (tag_byte & 0xC0u) != 0x80u && g_nand.op != NAND_OP_AUX) {
        mb->nand_err_cnt++;
        if (mb->nand_first_err_st == 0u) mb->nand_first_err_st = st;
        if (g_nand.err_st == 0u) g_nand.err_st = st;
    }

    /* Lockless HS3 CQE ring drain (tag_byte 0xBF: coalesced doorbell for 0..96 parallel reads!) */
    if (tag_byte == 0xBFu) {
        uint32_t t_ipc0 = (g_nand.op == NAND_OP_AUX) ? gfrc_lo() : 0u;
        uint32_t need_p6_pump = 0u;
        uint32_t hrb = HS3_RING_BASE;
        uint32_t h = mmio_r(hrb, 0);
        uint16_t last_cst = 0u;
        for (;;) {
            uint32_t tail = mmio_r(hrb, 4);
            __asm__ volatile ("dmb 3" ::: "memory");
            uint32_t cqe_did = 0u;
            while (h != tail) {
                uint32_t cwa = hrb + 64u + (h & HS3_RING_MASK) * 24u;
                uint32_t w0  = mmio_r(cwa, 0);
                uint32_t w1  = mmio_r(cwa, 4);
                uint32_t w2  = mmio_r(cwa, 8);
                uint32_t w3  = mmio_r(cwa, 12);
                h++;
                cqe_did = 1u;
                /* ZERO-COPY, ZERO-CALL INLINE FAST PATH for clean aligned 4-LBA BD+P0_BID completions (ok==3)! */
                if (g_nand.op == NAND_OP_IDLE && (w2 & 0xFFFFu) == 0u && ((w3 >> 8) & 0xFFu) == 3u) {
                    uint32_t ctag = ((w2 >> 24) & 0xFFu) | (((w3 >> 7) & 1u) << 8);
                    uint8_t  cgen = (uint8_t)(w3 & 0x7Fu);
                    if (ctag < P6_RD_PIPE_MAX) {
                        struct p6_rd_pipe *rp = &g_p6_rd_pipe[ctag];
                        if (rp->active && rp->gen == cgen && rp->retry_st == 0u &&
                            rp->n_lbas == 4u && rp->cw[0] == 0u && (rp->dma_idx[0] & 3u) == 0u) {
                            uint32_t w4 = mmio_r(cwa, 16);
                            uint32_t w5 = mmio_r(cwa, 20);
                            if (g_p6_rd_die_cnt[rp->die] > 0u) g_p6_rd_die_cnt[rp->die]--;
                            uint32_t ch = ((uint32_t)rp->die >> 5) & 7u;
                            if (g_p6_ch_rd_cnt[ch] > 0u && --g_p6_ch_rd_cnt[ch] == 0u && g_p6_rd_active_ch_cnt > 0u) {
                                g_p6_rd_active_ch_cnt--;
                            }
                            uint32_t ci = rp->ctx_idx;
                            struct p6_rd_ctx *rc = &g_p6_rd_ctx[ci];
                            uint32_t d0 = rp->dma_idx[0];
                            uint32_t *bp = (uint32_t *)(void *)&rc->lba_bids[d0];
                            bp[0] = w0; bp[1] = w1;
                            uint32_t *pp = (uint32_t *)(void *)&rc->lba_p0[d0];
                            pp[0] = w4; pp[1] = w5;
                            *(uint32_t *)(void *)&rc->lba_kind[d0] = 0x04040404u;
                            if (g_p6_rd_pending > 0u) g_p6_rd_pending--;
                            rp->active = 0u;
                            g_p6_rd_free_bm[ctag >> 5] |= (1u << (ctag & 31u));
                            if (rc->rem_pages > 0u) rc->rem_pages--;
                            if (rc->rem_pages == 0u && rc->next_lba >= rc->nlb) {
                                rc->state = RD_STATE_WAIT_DMA;
                                bm64_set(g_p6_rd_wait_dma_bm, ci);
                            }
                            last_cst = 0u;
                            need_p6_pump = 1u;
                            continue;
                        }
                    }
                }
                uint16_t cbids[4] = {
                    (uint16_t)(w0 & 0xFFFFu), (uint16_t)(w0 >> 16),
                    (uint16_t)(w1 & 0xFFFFu), (uint16_t)(w1 >> 16)
                };
                uint16_t cst      = (uint16_t)(w2 & 0xFFFFu);
                uint8_t  craw_st  = (uint8_t)((w2 >> 16) & 0xFFu);
                uint32_t ctag     = (uint32_t)((w2 >> 24) & 0xFFu);
                uint8_t  cgen     = (uint8_t)(w3 & 0xFFu);
                uint8_t  cok      = (uint8_t)((w3 >> 8) & 0xFFu);
                last_cst = cst;
                if (g_nand.op == NAND_OP_AUX) {
                    mmio_w(hrb, 0, h);
                    mb->nand_last_st = cst;
                    aux_on_hs3_done(cst, craw_st, cgen, ctag, cbids, cok);
                    continue;
                }
                if (g_nand.op == NAND_OP_IDLE || g_nand.op == NAND_OP_WAL) {
                    p6_on_hs3_done(cst, (uint8_t)(cgen & 0x7Fu), ctag | (((uint32_t)(cgen >> 7) & 1u) << 8), cbids, cok);
                    need_p6_pump = 1u;
                    continue;
                }
                mmio_w(hrb, 0, h);
                mb->nand_last_st = cst;
                if (ctag >= RD_PIPE_MAX || !g_rd_pipe[ctag].active ||
                    g_rd_pipe[ctag].gen != cgen || g_nand.op != NAND_OP_READ) {
                    if (cok) free_pool0_bids(cbids);
                    continue;
                }
                uint32_t sched_retry = 0u;
                if (cst == 0xFF02u && g_rd_pipe[ctag].retry_st == 0u &&
                    *(volatile uint32_t *)0x42206FECu != 0u) {
                    g_rd_pipe[ctag].retry_st = 1u;
                    sched_retry = 1u;
                } else if (cst != 0u) {
                    mb->nand_err_cnt++;
                    if (mb->nand_first_err_st == 0u) mb->nand_first_err_st = cst;
                    if (g_nand.err_st == 0u) g_nand.err_st = cst;
                    for (uint32_t k = 0; k < g_rd_pipe[ctag].n_lbas; k++) {
                        uint32_t bi = g_rd_pipe[ctag].bidx[k];
                        if (bi < g_rd_batch_cnt && g_rd_batch[bi].err_st == 0u) g_rd_batch[bi].err_st = cst;
                    }
                }
                if (cok && cst == 0u) {
                    uint32_t nl = g_rd_pipe[ctag].n_lbas;
                    uint32_t staged = (g_rd_nlba <= g_cur_win) ? 1u : 0u;
                    for (uint32_t k = 0; k < nl; k++) {
                        uint16_t bid = cbids[g_rd_pipe[ctag].cw[k]];
                        uint32_t bi  = g_rd_pipe[ctag].bidx[k];
                        uint32_t dslot = (staged && bi < g_rd_batch_cnt)
                                         ? g_rd_batch[bi].slot_id : g_nand.slot_id;
                        if (bid != 0xFFFFu) {
                            uint32_t dst = staged
                                ? (RD_STAGE_BUF_BASE + (((uint32_t)g_rd_batch[bi].buf_lba_off + g_rd_pipe[ctag].dma_idx[k]) << 12))
                                : FW_HOST_DMA_GETBUF(dslot, g_rd_pipe[ctag].dma_idx[k]);
                            fast_copy_to_host_4k(dst, 0x20000000u + (uint32_t)bid * 0x1300u, dslot);
                        } else {
                            if (g_nand.err_st == 0u) g_nand.err_st = 0xFFFBu;
                            if (bi < g_rd_batch_cnt && g_rd_batch[bi].err_st == 0u) g_rd_batch[bi].err_st = 0xFFFBu;
                        }
                    }
                    free_pool0_bids(cbids);
                } else {
                    if (cok) free_pool0_bids(cbids);
                    if (!sched_retry && cst == 0u) {
                        if (g_nand.err_st == 0u) g_nand.err_st = 0xFFFBu;
                        for (uint32_t k = 0; k < g_rd_pipe[ctag].n_lbas; k++) {
                            uint32_t bi = g_rd_pipe[ctag].bidx[k];
                            if (bi < g_rd_batch_cnt && g_rd_batch[bi].err_st == 0u) g_rd_batch[bi].err_st = 0xFFFBu;
                        }
                    }
                }
                g_rd_pipe[ctag].active = 0u;
                if (g_rd_pending > 0u) g_rd_pending--;
                if (g_rd_pending == 0u) {
                    /* Bounded single-page EM1 hardware retry (r5=1) for legacy barrier read */
                    int launched_retry = 0;
                    for (uint32_t t = 0; t < g_rd_n_slots; t++) {
                        if (g_rd_pipe[t].retry_st == 1u) {
                            uint16_t ch, ce, lun, blk, npg;
                            map_page_to_nand(g_rd_pipe[t].gpage, &ch, &ce, &lun, &blk, &npg);
                            g_ipc_gen++;
                            g_rd_pipe[t].retry_st = 2u;
                            g_rd_pipe[t].active   = 1u;
                            g_rd_pipe[t].gen      = g_ipc_gen;
                            mb->nand_rd_cnt++;
                            if (send_nand_read_fast_ipc(ch, ce, lun, blk, npg, (uint8_t)t, g_ipc_gen, 1u) == 0) {
                                g_rd_pending = 1u;
                                launched_retry = 1;
                                break;
                            }
                            g_rd_pipe[t].active = 0u;
                            if (g_nand.err_st == 0u) g_nand.err_st = 0xFFFEu;
                            for (uint32_t k = 0; k < g_rd_pipe[t].n_lbas; k++) {
                                uint32_t bi = g_rd_pipe[t].bidx[k];
                                if (bi < g_rd_batch_cnt && g_rd_batch[bi].err_st == 0u) g_rd_batch[bi].err_st = 0xFFFEu;
                            }
                        }
                    }
                    if (!launched_retry) {
                        mb->prof_nand_ticks += (gfrc_lo() - g_t_nand_start);
                        mb->prof_ops += g_rd_n_slots;
                        g_nand.op = NAND_OP_IDLE;
                        mb->dbg_nand_op = NAND_OP_IDLE;
                        if (g_rd_batch_cnt <= 1u && g_nand.err_st != 0u) {
                            g_rd_batch_cnt = 0u;
                            zns_fail_active_slot(g_nand.slot_id, NVME_SC_UNRECOVERED_READ);
                        } else {
                            g_rd_batch_dma_idx = 0u;
                            zns_finish_rd_batch_step();
                        }
                    }
                }
            }
            if (cqe_did) {
                mmio_w(hrb, 0, h);
                if (last_cst != 0u) mb->nand_last_st = last_cst;
            }
            /* Service finished HostDMAs & kick next wave WHILE doorbell_armed==1 so HS3 does not
             * re-fire IPC 294 before we return to FE_FeTask (eliminating Q1 & HostDMA starvation!) */
            if (need_p6_pump) {
                need_p6_pump = 0u;
                zns_drain_hs1_cq();
                zns_service_host_dma_now();
                zns_drain_q1_fifo();
                zns_pump_queue();
            }
            if (g_p6_rd_hs1_cnt > 0u && g_p6_rd_pending == 0u &&
                g_p6_rd_dma_cnt == 0u && g_p6_wr_dma_cnt == 0u &&
                g_p6_wr_pending == 0u && !g_p6_rd_retry_active) {
                p6_pump_step();
            }
            if (g_nand.op == NAND_OP_AUX && (uint32_t)(gfrc_lo() - t_ipc0) >= 200000u && h != mmio_r(hrb, 4)) {
                uint8_t *sm = (uint8_t *)FW_IPC_ALLOC(1);
                if (sm) {
                    *(uint32_t *)(sm + 0) = 0u;
                    sm[4] = 0x5Au; sm[5] = 0xA5u; sm[6] = 0u; sm[7] = 0xBFu;
                    FW_IPC_SEND(294u, (uint32_t)sm, 8u);
                    break;
                }
            }
            mmio_w(hrb, 8, 0u);
            __asm__ volatile ("dmb 3" ::: "memory");
            if (h == mmio_r(hrb, 4)) break;
            mmio_w(hrb, 8, 1u);
            __asm__ volatile ("dmb 3" ::: "memory");
        }
        if (g_p6_rd_active == 0u && g_io_cnt_sram >= 16u) {
            mb->io_count    = g_io_cnt_sram;
            mb->read_cnt    = g_rd_cnt_sram;
            mb->nand_rd_cnt = g_nand_rd_cnt_sram;
        }
        return;
    }
    if ((tag_byte & 0xC0u) == 0x80u) {
        return;
    }

    /* Coalesced HS2 DRAM completion ring doorbell (0xFF) OR legacy single-reply (0xC0..0xFE) */
    if (tag_byte == 0xFFu) {
        uint32_t t_hs2_0 = gfrc_lo();
        volatile struct hs2_ring_hdr *hdr = (volatile struct hs2_ring_hdr *)HS2_RING_BASE;
        volatile struct hs2_cqe      *cq  = (volatile struct hs2_cqe *)(HS2_RING_BASE + 0x40u);
        for (;;) {
            uint32_t tail = hdr->tail;
            __asm__ volatile ("dsync" ::: "memory");
            while (hdr->head != tail) {
                volatile struct hs2_cqe *e = &cq[hdr->head & (HS2_RING_SIZE - 1u)];
                uint16_t cst = e->status;
                uint8_t  cgn = e->gen;
                uint32_t ctg = e->tag;
                hdr->head++;
                __asm__ volatile ("dsync" ::: "memory");
                if (ctg == HS2_TRIM_TAG) {
                    if (g_nand.op == NAND_OP_AUX) aux_on_trim_done(cst, cgn);
                    else p6_on_trim_done(cst, cgn);
                    continue;
                }
                if (ctg >= HS2_ERASE_TAG_BASE && ctg < (HS2_ERASE_TAG_BASE + 8u)) {
                    p6_on_fast_erase_done(cst, cgn, ctg - HS2_ERASE_TAG_BASE);
                    continue;
                }
                mb->nand_last_st = cst;
                if (cst != 0u && g_nand.op != NAND_OP_AUX) {
                    mb->nand_err_cnt++;
                    if (mb->nand_first_err_st == 0u) mb->nand_first_err_st = cst;
                    if (g_nand.err_st == 0u) g_nand.err_st = cst;
                }
                if (g_nand.op == NAND_OP_AUX) {
                    aux_on_hs2_done(cst, cgn, ctg);
                } else if (g_nand.op == NAND_OP_IDLE) {
                    p6_on_hs2_done(cst, cgn, ctg);
                } else if (g_nand.op == NAND_OP_WAL) {
                    wal_on_hs2_done(cst, cgn, ctg);
                } else if ((g_nand.op == NAND_OP_WRITE || g_nand.op == NAND_OP_FINISH) &&
                           ctg < WR_WL_PIPE_MAX && g_wr_pipe[ctg].active && g_wr_pipe[ctg].gen == cgn) {
                    if (g_wr_pipe[ctg].clears_wbuf) {
                        uint32_t fz = g_wr_pipe[ctg].z;
                        if (cst == 0u && fz < ZNS_NUM_ZONES) wbuf_clear(&zt[fz]);
                        g_wr_zbuf_busy = 0u;
                    }
                    g_wr_pipe[ctg].active = 0u;
                    if (g_wr_pending > 0u) g_wr_pending--;
                    if (g_wr_pending == 0u) {
                        g_nand.wr_flushing_active = 0u;
                        mb->prof_nand_ticks += (gfrc_lo() - g_t_nand_start);
                        mb->prof_ops += g_wr_wave_cnt;
                        if (g_nand.err_st != 0u) {
                            zns_fail_active_slot(g_nand.slot_id, NVME_SC_WRITE_FAULT);
                            return;
                        }
                        uint32_t wz = g_nand.wr_wave_z;
                        if (wz < ZNS_NUM_ZONES) {
                            if (g_nand.wr_wave_is_fine) {
                                if (g_nand.wr_wave_next_end > zt[wz].fine_end) zt[wz].fine_end = g_nand.wr_wave_next_end;
                            } else {
                                if (g_nand.wr_wave_next_end > zt[wz].foggy_end) zt[wz].foggy_end = g_nand.wr_wave_next_end;
                                while (zt[wz].fine_end < zt[wz].foggy_end &&
                                       !is_qlc_2pass_npg(rel_wl_to_npg(zt[wz].fine_end))) {
                                    zt[wz].fine_end++;
                                }
                            }
                        }
                        if (g_nand.op == NAND_OP_FINISH) kick_next_nand_finish();
                        else kick_next_nand_write();
                    }
                }
            }
            if (g_nand.op != NAND_OP_AUX) {
                zns_service_host_dma_now();
                zns_drain_q1_fifo();
                zns_pump_queue();
            }
            if ((uint32_t)(gfrc_lo() - t_hs2_0) >= 1800000u && hdr->head != hdr->tail) {
                uint8_t *sm = (uint8_t *)FW_IPC_ALLOC(1);
                if (sm) {
                    *(uint32_t *)(sm + 0) = 0u;
                    sm[4] = 0x5Au; sm[5] = 0xA5u; sm[6] = 0u; sm[7] = 0xFFu;
                    FW_IPC_SEND(294u, (uint32_t)sm, 8u);
                    break;
                }
            }
            hdr->doorbell_pending = 0u;
            __asm__ volatile ("dsync" ::: "memory");
            if (hdr->head == hdr->tail) break;
            hdr->doorbell_pending = 1u;
            __asm__ volatile ("dsync" ::: "memory");
        }
        return;
    }
    if ((tag_byte & 0xC0u) == 0xC0u) {
        uint32_t tag = (uint32_t)(tag_byte & 0x3Fu);
        if (g_nand.op == NAND_OP_IDLE) {
            p6_on_hs2_done(st, gen, tag);
            return;
        }
        if (tag >= WR_WL_PIPE_MAX || !g_wr_pipe[tag].active || g_wr_pipe[tag].gen != gen) {
            return;
        }
        if (g_nand.op != NAND_OP_WRITE && g_nand.op != NAND_OP_FINISH) return;
        if (g_wr_pipe[tag].clears_wbuf) {
            uint32_t fz = g_wr_pipe[tag].z;
            if (st == 0u && fz < ZNS_NUM_ZONES) wbuf_clear(&zt[fz]);
            g_wr_zbuf_busy = 0u;
        }
        g_wr_pipe[tag].active = 0u;
        if (g_wr_pending > 0u) g_wr_pending--;
        if (g_wr_pending > 0u) return;

        g_nand.wr_flushing_active = 0u;
        mb->prof_nand_ticks += (gfrc_lo() - g_t_nand_start);
        mb->prof_ops += g_wr_wave_cnt;
        if (g_nand.err_st != 0u) {
            zns_fail_active_slot(g_nand.slot_id, NVME_SC_WRITE_FAULT);
            return;
        }
        /* Commit Foggy or Fine progress for this wave cleanly */
        uint32_t wz = g_nand.wr_wave_z;
        if (wz < ZNS_NUM_ZONES) {
            if (g_nand.wr_wave_is_fine) {
                if (g_nand.wr_wave_next_end > zt[wz].fine_end) {
                    zt[wz].fine_end = g_nand.wr_wave_next_end;
                }
            } else {
                if (g_nand.wr_wave_next_end > zt[wz].foggy_end) {
                    zt[wz].foggy_end = g_nand.wr_wave_next_end;
                }
                /* Immediately advance fine_end across single-pass edge WLs (0..7, 1400..1415, 2808..2815) */
                while (zt[wz].fine_end < zt[wz].foggy_end &&
                       !is_qlc_2pass_npg(rel_wl_to_npg(zt[wz].fine_end))) {
                    zt[wz].fine_end++;
                }
            }
        }
        if (g_nand.op == NAND_OP_FINISH) {
            kick_next_nand_finish();
        } else {
            kick_next_nand_write();
        }
        return;
    }
    if (g_nand.op == NAND_OP_AUX) {
        aux_on_erase_done(st);
        return;
    }
    if (g_nand.op == NAND_OP_LAZY_ERASE) {
        if (st != 0u && g_nand.zone_err == 0u) {
            g_nand.zone_err = st;
        }
        kick_next_lazy_erase();
        return;
    }
    if (g_nand.op == NAND_OP_WAL) {
        wal_on_erase_done(st);
        return;
    }
    if (g_p6_er_busy) {
        p6_on_erase_done(st);
    }
}

extern void _assert_trap_hook(void);
extern void _ipc294_set_msg_tramp(void);
uint32_t g_fe_jmpbuf[18];
static uint32_t g_trap_ev[8];
uint32_t zns_assert_trap(uint32_t sp_val, uint32_t ret_pc) {
    volatile uint32_t *st = (volatile uint32_t *)(BATCH_STATS_ADDR + 0x80u);
    if (st[0] != 0xDEAD0001u) {
        st[0] = 0xDEAD0001u;
        st[1] = *(volatile uint32_t *)0x80000008u;
        st[2] = *(volatile uint32_t *)sp_val;
        st[3] = ret_pc;
        st[4] = sp_val;
        st[5] = g_p6_rd_dma_cnt;
        st[6] = g_p6_rd_active;
        st[7] = g_p6_rd_pending;
        st[8] = mmio_read32(0xa3040010u) & 0x7FFu;
        st[9] = (g_in_dma_svc << 16) | (g_in_q1_drain << 8) | g_p6_in_pump;
        uint32_t sp_u = 0u, xd_u = 0u;
        const volatile uint32_t *sp_b = (const volatile uint32_t *)STAGING_POOL_BMP_ADDR;
        const volatile uint32_t *xd_b = (const volatile uint32_t *)XFER_DESC_BMP_ADDR;
        for (uint32_t i = 0u; i < 16u; i++) {
            uint32_t v = sp_b[i]; while (v) { sp_u++; v &= v - 1u; }
            v = xd_b[i]; while (v) { xd_u++; v &= v - 1u; }
        }
        st[10] = sp_u;
        st[11] = xd_u;
        st[12] = *(volatile uint32_t *)0x10029588u;
        st[13] = *(volatile uint32_t *)0x10028b8cu;
        st[14] = (uint32_t)(g_io_tail - g_io_head);
        st[15] = ((mmio_read32(HS3_RING_BASE + 0u) & 0xFFFFu) << 16) | (mmio_read32(HS3_RING_BASE + 4u) & 0xFFFFu);
        volatile uint32_t *bt = (volatile uint32_t *)(BATCH_STATS_ADDR + 0xC0u);
        for (uint32_t k = 0u; k < 8u; k++) bt[k] = *(volatile uint32_t *)(sp_val + (k << 2));
    }
    g_assert_frozen = 1u;
    g_in_dma_svc = 0u;
    g_in_q1_drain = 0u;
    g_p6_in_pump = 0u;
    __asm__ volatile ("dsync" ::: "memory");
    if (g_fe_jmpbuf[17] == 1u && *(volatile uint32_t *)0x800008c0u == g_fe_jmpbuf[16]) {
        return 1u;
    }
    g_trap_ev[2] = (uint32_t)&g_trap_ev[2];
    g_trap_ev[3] = (uint32_t)&g_trap_ev[2];
    g_trap_ev[4] = 0u;
    g_trap_ev[6] = 0u;
    for (;;) {
        ((fn_u32_3)0x0001803cu)((uint32_t)g_trap_ev, 1u, 0u);
    }
}

void zns_init_hw_ns1(void) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    memzero((void *)mb, sizeof(*mb));
    memzero((void *)CQE_DW1_ADDR, 2048u);
    memzero((void *)ZERO_PAGE_ADDR, 4096u);
    memzero((void *)IPC_HANDOFF_BASE, 4096u);
    *(volatile uint32_t *)HS2_FOGGY_CTX_BIT18 = 1u; /* [r17+40]=1 -> desc[2] bit 18 = Foggy Pass 1 */
    *(volatile uint32_t *)0x42206FECu         = 1u; /* crash-free per-WLG linear-tilt trim retry ladder ON by default */
    memzero((void *)&g_nand, sizeof(g_nand));
    memzero((void *)&g_rz, sizeof(g_rz));
    memzero((void *)PIPE_STATE_ADDR, 0x8000u);
    memzero((void *)&g_wal, sizeof(g_wal));
    memzero((void *)WAL_CFG_ADDR, 512u);
    memzero((void *)AUX_CMD_ADDR, 512u);
    memzero((void *)WAL_DIRTY_BMP_ADDR, 1024u);
    memzero((void *)SMART_PERSIST_ADDR, sizeof(struct smart_persist));
    {
        volatile struct smart_persist *sp = (volatile struct smart_persist *)SMART_PERSIST_ADDR;
        sp->magic          = SMART_PERSIST_MAGIC;
        sp->init_min_spare = 100u;
        sp->cur_min_spare  = 100u;
    }
    memzero((void *)WAL_FLUSHED_LBA_ADDR, ZNS_NUM_ZONES * 4u);
    g_cur_is_fua = 0u;
    memzero((void *)HS2_RING_BASE, 4096u);
    memzero((void *)HS2_STATE_BASE, 0x6200u); /* zeroes 0x42218000..0x4221E200 incl. 128-tag & EM1 early-release table */
    mmio_zero(HS3_RING_BASE, 0x3C20u);
    mmio_zero(HS2_BATCH_RING_BASE, 0x2000u); /* zeroes batch ring + 3K clean_flag + 1K req_tag + 1K tag_state (< 0x10070000!) */
    memzero((void *)PIPE_STATE_V2_ADDR, 0x2100u);
    memzero((void *)P6_RD_CTX_ADDR, RD_CTX_MAX * sizeof(struct p6_rd_ctx));
    memzero((void *)P6_RD_PIPE_ADDR, P6_RD_PIPE_MAX * sizeof(struct p6_rd_pipe));
    memzero((void *)g_p6_rd_dm, sizeof(g_p6_rd_dm));
    memzero((void *)g_p6_rd_die_cnt, sizeof(g_p6_rd_die_cnt));
    memzero((void *)g_p6_ch_rd_cnt, sizeof(g_p6_ch_rd_cnt));
    g_p6_rd_hs1_cnt = 0u;
    g_p6_rd_wait_dma_bm[0] = 0u; g_p6_rd_wait_dma_bm[1] = 0u;
    g_p6_rd_free_ctx_bm[0] = 0xFFFFFFFFu; g_p6_rd_free_ctx_bm[1] = 0xFFFFFFFFu;
    g_hs1_sq_prod   = 0u;
    g_hs1_cq_cons   = 0u;
    g_hs1_active    = 0u;
    g_hs1_defer_for_wr = 0u;
    memzero((void *)HS1_RING_ADDR, sizeof(struct hs1_rd_ring));
    memzero((void *)0x4220E6C0u, 0x60u);
    *(volatile uint32_t *)0x4220E6C4u = 3u; /* HS3 fast zero-MMIO BD+P0 passback ON at boot */
    zmap_cache_invalidate_all();
    g_hs2_clean_active = 0u;
    g_smart_rd_pending = 0u;
    for (uint32_t i = 0u; i < 512u; i++) g_p6_slot_rd_ctx[i] = 0xFFu;
    memzero((void *)BATCH_STATS_ADDR, 320u);
    *(volatile uint32_t *)(BATCH_STATS_ADDR + 28u)   = 0u; /* use default 384 concurrent pages */
    *(volatile uint32_t *)(BATCH_STATS_ADDR + 0xD4u) = 1u; /* no double-count: p0_used + q_bufs tracks exact bufs */
    *(volatile uint32_t *)(BATCH_STATS_ADDR + 0xE0u) = 3u; /* max concurrent fallback Read HostDMAs */
    *(volatile uint32_t *)(BATCH_STATS_ADDR + 0xDCu) = 0u; /* spin_mode=0 (optimal with on-chip SRAM rings!) */
    *(volatile uint32_t *)(BATCH_STATS_ADDR + 0xE4u) = 0u; /* q0_mode=0 (Queue 6) at boot */
    g_assert_frozen = 0u;
    g_fe_jmpbuf[17] = 0u;
    *(volatile uint32_t *)(BATCH_STATS_ADDR + 44u)   = 1u; /* Direct FIFO-7/8 HostDMA XFER bypass ON */
    *(volatile uint32_t *)(BATCH_STATS_ADDR + 64u)   = 0u; /* Stock HostDMADone for non-HS1 fallback reads */
    *(volatile uint32_t *)(BATCH_STATS_ADDR + 92u)   = 1u; /* auto 2/4-plane grouped QLC reads ON */
    *(volatile uint32_t *)(BATCH_STATS_ADDR + 100u)  = 0u; /* sync HW-DMA copy at boot */
    *(volatile uint32_t *)(BATCH_STATS_ADDR + 124u)  = 1u; /* 1-pass zero-alloc HostDMA ON */
    for (uint32_t i = 0u; i < 8u; i++) g_p6_die_busy[i] = 0u;
    for (uint32_t i = 0u; i < ZNS_OPEN_BUFS; i++) g_p6_oz[i].z = 0xFFFFFFFFu;
    g_p6_hs2_tx_cnt      = 0u;
    g_p6_hs3_batch_tx    = 0u;
    g_p6_rd_dma_cnt      = 0u;
    g_p6_rd_dma_pages    = 0u;
    g_p6_wr_dma_cnt      = 0u;
    g_p6_rd_active       = 0u;
    *(volatile uint32_t *)(BATCH_STATS_ADDR + 0xE4u) = 0u; /* q0_mode=0 (Queue 6) at boot */
    *(volatile uint32_t *)(BATCH_STATS_ADDR + 0xE8u) = 1u; /* wr_wb_mode=1 (NVMe VWC=1 write-back + FLUSH/FUA SLC WAL durability) */
    *(volatile uint32_t *)(BATCH_STATS_ADDR + 0xECu) = 1u; /* zero-copy HS0 HostDMA->Pool-0 Foggy handoff ON! */
    for (uint32_t i = 0u; i < 4u; i++) g_pre_free_bm[i] = 0xFFFFFFFFu;
    for (uint32_t i = 0u; i < ZNS_OPEN_BUFS; i++) {
        g_oz_pre[i].acc_slot = 0xFFu;
        g_oz_pre[i].acc_wl   = 0xFFFFFFFFu;
        g_oz_pre[i].acc_cnt  = 0u;
        g_oz_pre[i].q_head   = 0u;
        g_oz_pre[i].q_tail   = 0u;
    }
    g_p6_rd_need_sub_bm[0] = 0u; g_p6_rd_need_sub_bm[1] = 0u;
    g_p6_rd_retry_active = 0u;
    g_p6_rd_retry_cnt    = 0u;
    g_p6_rd_retry_tag    = 0u;
    g_p6_rd_retry_die    = 0u;
    g_p6_rd_retry_gen    = 0u;
    g_p6_rd_retry_err    = 0u;
    for (uint32_t i = 0u; i < 14u; i++) g_p6_rd_free_bm[i] = 0xFFFFFFFFu; /* 448 pipe tags (0..447) */
    g_p6_rd_active_ch_cnt = 0u;
    g_in_dma_svc         = 0u;
    g_in_q1_drain        = 0u;
    g_p6_wr_pending      = 0u;
    g_p6_wr_slots_active = 0u;
    g_p6_er_busy         = 0u;
    g_p6_er_in_flight    = 0u;
    g_p6_er_act_bm       = 0u;
    g_p6_wr_rr           = 0u;
    g_p6_rd_rr           = 0u;
    g_p6_in_pump         = 0u;
    g_wr_batch_cnt     = 0u;
    g_wr_batch_idx     = 0u;
    g_rd_batch_cnt     = 0u;
    g_rd_batch_dma_idx = 0u;
    g_rd_pending       = 0u;
    g_rd_n_slots       = 0u;
    g_wr_pending       = 0u;
    g_wr_wave_cnt      = 0u;
    g_wr_zbuf_busy     = 0u;
    g_ipc_gen          = 0u;
    g_nand_reply_owned = 0u;
    g_io_head          = 0u;
    g_io_tail          = 0u;
    g_io_q_nonrd       = 0u;
    g_io_cnt_sram      = 0u;
    g_rd_cnt_sram      = 0u;
    g_nand_rd_cnt_sram = 0u;
    g_io_busy          = 0u;
    g_cur_is_q2        = 0u;
    g_cur_is_append    = 0u;
    g_cur_win          = 32u;
    mb->dma_win_pages  = 32u;  /* 128 KiB HostDMA window (32 x 4 KiB pages = Linux max_hw_sectors_kb) */
    mb->copy_mode      = 2u;   /* HW DDR-burst DMA 0x5c88 */
    mb->fast_pipe      = 1u;   /* 8-ch parallel HS3 QLC read + HS2 atomic 4-page QLC WL write */
    init_zones();

    for (uint32_t r = 0; r < 4; r++) {
        mb->ring_cnt[r] = FW_HIF_RING_CNT(r);
    }
    for (uint32_t i = 0; i < 5; i++) {
        mb->hif_5b4[i] = mmio_read32(0xa13205b4u + i * 4u);
    }

    mb->hw_ns1_before[0] = mmio_read32(0xa1021000u);
    mb->hw_ns1_before[1] = mmio_read32(0xa1022000u);
    mb->hw_ns1_before[2] = mmio_read32(0xa1028000u);
    mb->hw_ns1_before[3] = mmio_read32(0xa1026000u);

    uint32_t fmt   = FW_GET_NS_FMT(1);
    uint32_t lbads = FW_GET_NS_LBADS(1);
    uint32_t r3    = FW_GET_NS_R3(1);
    FW_HW_NS_CFG(1, fmt, lbads, r3, 0,
                 (uint32_t)(ZNS_TOTAL_LBAS & 0xFFFFFFFFu),
                 (uint32_t)(ZNS_TOTAL_LBAS >> 32));
    FW_HW_NS_ENABLE(1);

    mb->hw_ns1_after[0] = mmio_read32(0xa1021000u);
    mb->hw_ns1_after[1] = mmio_read32(0xa1022000u);
    mb->hw_ns1_after[2] = mmio_read32(0xa1028000u);
    mb->hw_ns1_after[3] = mmio_read32(0xa1026000u);

    mb->init_done = 1;
    mb->magic     = 0x5A4E5333u; /* "ZNS3" */

    /* Configure Identify NS ZNS (0x8001ae54 = ZSZE = 2 GiB), ZOC=0, MAR=MOR=15 (16 active/open), MDTS=7 (512 KiB) */
    *(volatile uint32_t *)0x8001ae54u = ZNS_ZONE_LBAS;
    *(volatile uint16_t *)0x20fbe87au = 0u;
    *(volatile uint32_t *)0x20fbe674u = ZNS_OPEN_BUFS - 1u;
    *(volatile uint32_t *)0x20fbe678u = ZNS_OPEN_BUFS - 1u;
    *(volatile uint32_t *)0x20fbe888u = 7u; /* MDTS = 7 -> 512 KiB */
    /* Patch Identify NS 4 KiB NOWS @ 0x20e269be: sth 7,[r15,72] -> sth 31,[r15,72] (optimal_io_size = 128 KiB) */
    volatile uint16_t *idns_nows = (volatile uint16_t *)0x20e269beu;
    if (idns_nows[0] == 0x1f48u && (idns_nows[1] == 0x11c5u || idns_nows[1] == 0x17c5u)) {
        idns_nows[1] = 0x17c5u;
    }
    /* Patch Identify Controller VWC @ 0x20e264ee: stb 6,[r14,13] -> stb 7,[r14,13] (bit0=1: Volatile Write Cache Present
     * so Linux enables write-back + sends FLUSH (0x00) / FUA to persist open-zone FOGGY_BUF tails into SLC WAL!) */
    volatile uint16_t *idctrl_vwc = (volatile uint16_t *)0x20e264eeu;
    if (idctrl_vwc[0] == 0x1e0du && (idctrl_vwc[1] == 0x1183u || idctrl_vwc[1] == 0x11c3u)) {
        idctrl_vwc[1] = 0x11c3u;
    }
    /* Configure HW Pool-0 (read/HostDMA) = 1536 and Pool-1 (4-plane write) = 1376 (2912/2970 buffers!) */
    uint32_t p1_cfg = mmio_read32(0xa304000cu);
    mmio_write32(0xa304000cu, (p1_cfg & ~0x3FFFFFFFu) | (1376u << 15) | 1536u);
    /* Expand HostDMA Staging Pool (64 -> 512 @ 0x10063000) & Xfer Desc Pool (64 -> 512 @ 0x10065000)! */
    volatile uint32_t *sp_desc = (volatile uint32_t *)0x10029588u;
    volatile uint32_t *xd_desc = (volatile uint32_t *)0x10028b8cu;
    if (!g_dma_pool_expanded && sp_desc[0] == 64u && xd_desc[0] == 64u) {
        for (uint32_t k = 0u; k < 4u; k++) {
            g_orig_staging_pool[k] = sp_desc[k];
            g_orig_xfer_pool[k]    = xd_desc[k];
        }
        memzero((void *)STAGING_POOL_BUF_ADDR, 512u * 16u);
        memzero((void *)XFER_DESC_BUF_ADDR,    512u * 40u);
        memzero((void *)STAGING_POOL_BMP_ADDR, 64u);
        memzero((void *)XFER_DESC_BMP_ADDR,    64u);
        sp_desc[0] = 512u;
        sp_desc[2] = STAGING_POOL_BUF_ADDR;
        sp_desc[3] = STAGING_POOL_BMP_ADDR;
        xd_desc[0] = 512u;
        xd_desc[2] = XFER_DESC_BUF_ADDR;
        xd_desc[3] = XFER_DESC_BMP_ADDR;
        g_dma_pool_expanded = 1u;
    }
    *(volatile uint16_t *)0x20e62518u &= 0x7FFFu;
    *(volatile uint16_t *)0x20e62524u &= 0x7FFFu;
    *(volatile uint32_t *)0x800154e0u = 0x20df6bacu;
    *(volatile uint32_t *)0x800154e4u = 0x20df6bacu;

    /* Route 0x79 (Zone Mgmt Send) and 0x7D (Zone Append) to HS0 Q2 in MMIO & FEConfig */
    *(volatile uint32_t *)0x20fbe4b4u = 0x80056079u;
    *(volatile uint32_t *)0x20fbe4ccu = 0x8005607du;
    *(volatile uint32_t *)0x20fbe4d0u = 0x00000000u;
    *(volatile uint32_t *)0x20fbe4d4u = 0x0000003du;
    mmio_write32(0xa1020100u, 0x80056079u);
    mmio_write32(0xa1020120u, 0x8005607du);
    mmio_write32(0xa1020124u, 0x00000000u);
    mmio_write32(0xa1020128u, 0x0000003du);

    uint32_t irq_st;
    __asm__ volatile ("clri %0" : "=r"(irq_st) :: "memory");
    /* Patch Q2 I/O opcode lookup at 0x20df6c18 -> zns_q2_io_handler */
    volatile uint16_t *io_q2_lookup = (volatile uint16_t *)0x20df6c18u;
    if (io_q2_lookup[0] == 0x40c3u) {
        uint32_t fn = (uint32_t)zns_q2_io_handler;
        io_q2_lookup[1] = (uint16_t)(fn >> 16);
        io_q2_lookup[2] = (uint16_t)(fn & 0xFFFFu);
    }

    /* Patch FE_FeTask IPC 294 helpers (0x20df02e8 & 0x20df02f8) -> direct single-threaded dispatch */
    volatile uint16_t *ipc_set = (volatile uint16_t *)0x20df02e8u;
    if ((ipc_set[0] == 0x1e00u && ipc_set[1] == 0x7000u) || (ipc_set[0] == 0x2020u && ipc_set[1] == 0x0f80u)) {
        uint32_t fn = (uint32_t)_ipc294_set_msg_tramp;
        ipc_set[0] = 0x2020u; ipc_set[1] = 0x0f80u;
        ipc_set[2] = (uint16_t)(fn >> 16); ipc_set[3] = (uint16_t)(fn & 0xFFFFu);
    }
    volatile uint16_t *ipc_sig = (volatile uint16_t *)0x20df02f8u;
    if ((ipc_sig[0] == 0x4100u && ipc_sig[1] == 0x40c3u) || (ipc_sig[0] == 0x2020u && ipc_sig[1] == 0x0f80u)) {
        uint32_t fn = (uint32_t)zns_ipc294_signal;
        ipc_sig[0] = 0x2020u; ipc_sig[1] = 0x0f80u;
        ipc_sig[2] = (uint16_t)(fn >> 16); ipc_sig[3] = (uint16_t)(fn & 0xFFFFu);
    }

    /* Patch GetLogPage PreVal LID filter at 0x20e01d10 -> mov_s r0,1; j_s [blink] */
    volatile uint16_t *log_preval = (volatile uint16_t *)0x20e01d10u;
    if (log_preval[0] == 0x6849u && log_preval[1] == 0x4100u) {
        log_preval[0] = 0x710cu;
        log_preval[1] = 0x7ee0u;
    }

    /* Patch PostCQE DW0 at 0x20dfb4c2 -> always load CQE DW0 from [sqe+0x20] */
    volatile uint16_t *cqe_dw0 = (volatile uint16_t *)0x20dfb4c2u;
    if (cqe_dw0[0] == 0x000au && cqe_dw0[1] == 0x0021u && cqe_dw0[2] == 0x70edu) {
        cqe_dw0[0] = 0x78e0u; cqe_dw0[1] = 0x78e0u; cqe_dw0[2] = 0x78e0u;
    }
    /* Patch PostCQE HW FIFO push at 0x20df3020 -> j _post_cqe_dw1_hook (full 64-bit Zone Append > 16 TiB!) */
    volatile uint16_t *cqe_dw1 = (volatile uint16_t *)0x20df3020u;
    if ((cqe_dw1[0] == 0x700cu && cqe_dw1[1] == 0x3e40u) || (cqe_dw1[0] == 0x2020u && cqe_dw1[1] == 0x0f80u)) {
        uint32_t fn = (uint32_t)_post_cqe_dw1_hook;
        cqe_dw1[0] = 0x2020u; cqe_dw1[1] = 0x0f80u;
        cqe_dw1[2] = (uint16_t)(fn >> 16); cqe_dw1[3] = (uint16_t)(fn & 0xFFFFu);
    }
    volatile uint32_t *post_cqe = (volatile uint32_t *)0x20dfb480u;
    if (post_cqe[0] == 0xb3481cd0u && post_cqe[1] == 0x33861c04u) {
        post_cqe[0] = 0x0f802020u;
        post_cqe[1] = 0x00002110u;
    }
    mb->unhook_entry = (uint32_t)_unhook_entry;
    /* Non-fatal assert trap at 0x20dca9a0: logs assert_id/caller_pc to 0x42210A80 & suspends only asserting task */
    volatile uint16_t *atrap = (volatile uint16_t *)0x20dca9a0u;
    if ((atrap[0] == 0x1cf0u && atrap[1] == 0xb348u) || (atrap[0] == 0x2020u && atrap[1] == 0x0f80u)) {
        uint32_t fn = (uint32_t)_assert_trap_hook;
        atrap[0] = 0x2020u; atrap[1] = 0x0f80u;
        atrap[2] = (uint16_t)(fn >> 16); atrap[3] = (uint16_t)(fn & 0xFFFFu);
    }
    sync_icache_dcache();

    /* Hook HS3 IPC 1030 READ_DIRECT (0x20f9b4fc), HS2 IPC 776 WRITE_DIRECT (0x20ec834c), and HS1 IDRM (0x20e99e2c) */
    if (*(volatile uint32_t *)HS3_FAST_CODE_BASE != 0u) {
        *(volatile uint32_t *)HS3_TBL_READ_DIRECT = HS3_FAST_CODE_BASE;
    }
    if (*(volatile uint32_t *)HS2_FAST_CODE_BASE != 0u) {
        *(volatile uint32_t *)HS2_TBL_WRITE_DIRECT = HS2_FAST_CODE_BASE;
    }
    /* HS1 is kicked cleanly AFTER `nvme reset` via _poll_rings_entry (ctrl == 0x4B49434B "KICK") */
    sync_icache_dcache();
    __asm__ volatile ("seti %0" :: "r"(irq_st) : "memory");
}

void zns_unhook_all(void) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    if (g_io_busy || g_nand.op != NAND_OP_IDLE || g_rd_pending || g_wr_pending || !p6_is_idle()) return;

    if (*(volatile uint32_t *)HS3_TBL_READ_DIRECT == HS3_FAST_CODE_BASE) {
        send_core_unhook_ipc(1030u, 9u);
    }
    if (*(volatile uint32_t *)HS2_TBL_WRITE_DIRECT == HS2_FAST_CODE_BASE) {
        send_core_unhook_ipc(776u, 8u);
    }
    if (*(volatile uint32_t *)HS1_TBL_IDRM == HS1_FAST_CODE_BASE) {
        volatile struct hs1_rd_ring *hr = (volatile struct hs1_rd_ring *)HS1_RING_ADDR;
        hr->ctrl = 0xDEAD0000u;
        __asm__ volatile ("dsync" ::: "memory");
        uint32_t tw0 = gfrc_lo();
        while (hr->magic != HS1_RING_STOPPED && (uint32_t)(gfrc_lo() - tw0) < 2000000u) {
            __asm__ volatile ("nop" ::: "memory");
        }
        *(volatile uint32_t *)HS1_TBL_IDRM = HS1_STOCK_IDRM;
    }

    volatile uint32_t *post_cqe = (volatile uint32_t *)0x20dfb480u;
    post_cqe[0] = 0xb3481cd0u; post_cqe[1] = 0x33861c04u;

    volatile uint16_t *cqe_dw0 = (volatile uint16_t *)0x20dfb4c2u;
    cqe_dw0[0] = 0x000au; cqe_dw0[1] = 0x0021u; cqe_dw0[2] = 0x70edu;

    volatile uint16_t *cqe_dw1 = (volatile uint16_t *)0x20df3020u;
    cqe_dw1[0] = 0x700cu; cqe_dw1[1] = 0x3e40u; cqe_dw1[2] = 0x103eu; cqe_dw1[3] = 0x3840u;

    volatile uint16_t *io_q2 = (volatile uint16_t *)0x20df6c18u;
    io_q2[0] = 0x40c3u; io_q2[1] = 0x20e5u; io_q2[2] = 0x1840u;

    volatile uint16_t *log_preval = (volatile uint16_t *)0x20e01d10u;
    log_preval[0] = 0x6849u; log_preval[1] = 0x4100u;
    volatile uint16_t *idns_nows = (volatile uint16_t *)0x20e269beu;
    if (idns_nows[0] == 0x1f48u && idns_nows[1] == 0x17c5u) {
        idns_nows[1] = 0x11c5u;
    }
    volatile uint16_t *idctrl_vwc = (volatile uint16_t *)0x20e264eeu;
    if (idctrl_vwc[0] == 0x1e0du && idctrl_vwc[1] == 0x11c3u) {
        idctrl_vwc[1] = 0x1183u;
    }
    uint32_t p1_cfg = mmio_read32(0xa304000cu);
    mmio_write32(0xa304000cu, (p1_cfg & ~0x3FFFFFFFu) | (256u << 15) | 512u);
    if (g_dma_pool_expanded) {
        volatile uint32_t *sp_desc = (volatile uint32_t *)0x10029588u;
        volatile uint32_t *xd_desc = (volatile uint32_t *)0x10028b8cu;
        for (uint32_t k = 0u; k < 4u; k++) {
            sp_desc[k] = g_orig_staging_pool[k];
            xd_desc[k] = g_orig_xfer_pool[k];
        }
        g_dma_pool_expanded = 0u;
    }

    volatile uint32_t *ipc = (volatile uint32_t *)0x20df02e8u;
    ipc[0] = 0x70001e00u; ipc[1] = 0x14c84281u;
    ipc[2] = 0x78e07ee0u; ipc[3] = 0x78e078e0u;
    ipc[4] = 0x40c34100u; ipc[5] = 0xe7d88001u;
    ipc[6] = 0x0f802020u; ipc[7] = 0x7f1c0001u;

    volatile uint16_t *atrap = (volatile uint16_t *)0x20dca9a0u;
    atrap[0] = 0x1cf0u; atrap[1] = 0xb348u; atrap[2] = 0xc641u; atrap[3] = 0x1c08u;
    *(volatile uint32_t *)0x800154a8u = 0x20df6a62u;
    mb->unhook_entry = 0u;
    sync_icache_dcache();
}

void zns_poll_rings(void) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    for (uint32_t r = 0; r < 4; r++) {
        mb->ring_cnt[r] = FW_HIF_RING_CNT(r);
    }
    volatile struct hs1_rd_ring *hr = (volatile struct hs1_rd_ring *)HS1_RING_ADDR;
    if (hr->ctrl == 0x4B49434Bu && *(volatile uint32_t *)HS1_FAST_CODE_BASE != 0u) {
        g_p6_rd_hs1_cnt = 0u;
        g_hs1_sq_prod   = 0u;
        g_hs1_defer_for_wr = 0u;
        g_hs1_cq_cons   = 0u;
        g_hs1_active    = 0u;
        mmio_zero(HS1_FAST_RING_ADDR, 0x320u);
        memzero((void *)HS1_RING_ADDR, sizeof(struct hs1_rd_ring));
        hr->max_inflight = 1u;
        *(volatile uint32_t *)HS1_TBL_IDRM = HS1_FAST_CODE_BASE;
        sync_icache_dcache();
        uint32_t *m1 = (uint32_t *)FW_IPC_ALLOC(1u);
        if (m1) {
            m1[0] = 0x30304141u; m1[1] = 0u; m1[2] = 0x4d524449u; m1[3] = 0u;
            FW_IPC_SEND(519u, (uint32_t)m1, 16u);
        }
        uint32_t *m2 = (uint32_t *)FW_IPC_ALLOC(1u);
        if (m2) {
            m2[0] = 0x30304144u; m2[1] = 0u; m2[2] = 0u; m2[3] = 0u;
            FW_IPC_SEND(519u, (uint32_t)m2, 16u);
        }
    }
}

uint32_t zns_get_log_page(uint32_t sqe_addr, uint32_t slot_id) {
    uint32_t *sqe  = (uint32_t *)sqe_addr;
    uint32_t cdw10 = sqe[2];
    uint32_t cdw11 = sqe[3];
    uint64_t lpo   = ((uint64_t)sqe[5] << 32) | (uint64_t)sqe[4];
    uint8_t  lid   = (uint8_t)(cdw10 & 0xFFu);

    if ((lpo & 3u) != 0u) {
        *(uint8_t *)(ERR_LOG_BASE + slot_id * 0x14u + 0x10u) = 0u;
        FW_SET_STATUS(sqe_addr, NVME_SC_INVALID_FIELD);
        FW_COMPLETE_DMA_CQE(slot_id, 0);
        return 0;
    }

    if (lid >= 0x01u && lid <= 0x06u) {
        uint32_t numd = (cdw10 >> 16) | ((cdw11 & 0xFFFFu) << 16);
        if (numd >= 1024u) {
            *(uint8_t *)(ERR_LOG_BASE + slot_id * 0x14u + 0x10u) = 0u;
            FW_SET_STATUS(sqe_addr, NVME_SC_INVALID_FIELD);
            FW_COMPLETE_DMA_CQE(slot_id, 0);
            return 0;
        }
        uint32_t blen = (numd + 1u) * 4u;
        sqe[0x28 / 4] = blen;
        if (!FW_HOST_DMA_ALLOC(slot_id, 4096u, blen)) {
            *(uint8_t *)(ERR_LOG_BASE + slot_id * 0x14u + 0x10u) = 0u;
            FW_SET_STATUS(sqe_addr, NVME_SC_INTERNAL_ERROR);
            FW_COMPLETE_DMA_CQE(slot_id, 0);
            return 0;
        }

        uint32_t *page = (uint32_t *)LOG_SCRATCH_ADDR;
        uint8_t  *b    = (uint8_t *)page;
        uint32_t  page_len = 512u;
        memzero(page, 4096u);

        volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
        if (lid == 0x01u) {
            if (mb->nand_err_cnt > 0u) {
                *(uint64_t *)(b + 0)  = (uint64_t)mb->nand_err_cnt;
                *(uint16_t *)(b + 12) = (uint16_t)(mb->nand_first_err_st & 0xFFFFu);
            }
        } else if (lid == 0x02u) {
            smart_flush_rd_lbas();
            volatile struct smart_persist *sp = (volatile struct smart_persist *)SMART_PERSIST_ADDR;
            /* Lock-free hardware sensor reads:
             *  1. Stock ASIC temp ring accessor 0x20dd45d0(0) (Q12.4 C from 0x20e73834, zero MMIO/sleep/ASSERT!)
             *     with passive read-only 0xa5000018 fallback.
             *  2. Stock I2C PCB/Board sensor leaf 0x20e2a204 (signed C from DCCM 0x8001dae8). */
            int32_t q4 = (int32_t)(int16_t)((fn_u32_1)0x20dd45d0u)(0u);
            int32_t comp_c = q4 >> 4;
            uint32_t raw_adc = mmio_read32(0xa5000018u) & 0xFFFu;
            int32_t asic_c = comp_c;
            if (raw_adc > 100u && raw_adc < 4090u) {
                int32_t adc_c = ((((int32_t)((raw_adc * 239u) / 4094u)) << 4) - 1212) >> 4;
                if (adc_c >= 0 && adc_c <= 125) asic_c = adc_c;
            }
            if (q4 == 0 || comp_c < 0 || comp_c > 125) comp_c = (asic_c >= 0 && asic_c <= 125) ? asic_c : 35;
            int32_t board_c = (int32_t)(int8_t)((fn_u32_0)0x20e2a204u)();
            if (board_c < 0 || board_c > 125) board_c = comp_c;
            uint16_t comp_k  = (uint16_t)(comp_c + 273);
            uint16_t asic_k  = (uint16_t)(asic_c + 273);
            uint16_t board_k = (uint16_t)(board_c + 273);

            uint32_t avail_spare = 100u;
            if (sp->magic == SMART_PERSIST_MAGIC && sp->init_min_spare > 0u) {
                avail_spare = (sp->cur_min_spare * 100u) / sp->init_min_spare;
                if (avail_spare > 100u) avail_spare = 100u;
            }
            uint64_t tot_erases = ((sp->magic == SMART_PERSIST_MAGIC) ? sp->base_erases : 0ull) + (uint64_t)mb->nand_er_cnt;
            /* 7,152 zones x 96 blks = 686,592 blks/drive; 10 full-drive cycles = 1% of 1000-cycle QLC rating */
            uint32_t pct_used = ((uint32_t)(tot_erases >> 16)) / 105u;
            if (pct_used > 100u) pct_used = 100u;

            uint8_t crit = 0u;
            if (avail_spare < 10u) crit |= 0x01u;
            if (asic_c >= 80)      crit |= 0x02u;
            if (mb->nand_err_cnt > 0u) crit |= 0x04u;

            uint64_t tot_rd_lbas = ((sp->magic == SMART_PERSIST_MAGIC) ? sp->base_rd_lbas : 0ull) + sp->live_rd_lbas;
            uint64_t tot_wr_lbas = ((sp->magic == SMART_PERSIST_MAGIC) ? sp->base_wr_lbas : 0ull) + sp->live_wr_lbas;
            uint64_t tot_rd_cmds = ((sp->magic == SMART_PERSIST_MAGIC) ? sp->base_rd_cmds : 0ull) + (uint64_t)mb->read_cnt;
            uint64_t tot_wr_cmds = ((sp->magic == SMART_PERSIST_MAGIC) ? sp->base_wr_cmds : 0ull) + (uint64_t)mb->write_cnt;
            uint64_t du_rd = (tot_rd_lbas > 0ull) ? smart_lbas_to_units(tot_rd_lbas + 124ull) : 0ull;
            uint64_t du_wr = (tot_wr_lbas > 0ull) ? smart_lbas_to_units(tot_wr_lbas + 124ull) : 0ull;

            b[0] = crit;
            b[1] = (uint8_t)(comp_k & 0xFFu);
            b[2] = (uint8_t)(comp_k >> 8);
            b[3] = (uint8_t)avail_spare;
            b[4] = 10u; /* Available Spare Threshold = 10% */
            b[5] = (uint8_t)pct_used;
            *(uint64_t *)(b + 32)  = du_rd;
            *(uint64_t *)(b + 48)  = du_wr;
            *(uint64_t *)(b + 64)  = tot_rd_cmds;
            *(uint64_t *)(b + 80)  = tot_wr_cmds;
            *(uint64_t *)(b + 112) = (sp->magic == SMART_PERSIST_MAGIC) ? sp->power_cycles : 1ull;
            *(uint64_t *)(b + 144) = (sp->magic == SMART_PERSIST_MAGIC) ? sp->unsafe_shutdowns : 0ull;
            *(uint64_t *)(b + 160) = (uint64_t)mb->nand_err_cnt;
            *(uint64_t *)(b + 176) = (uint64_t)mb->nand_err_cnt;
            *(uint16_t *)(b + 200) = asic_k;  /* Temperature Sensor 1: Controller ASIC */
            *(uint16_t *)(b + 202) = board_k; /* Temperature Sensor 2: PCB / Board */
        } else if (lid == 0x03u) {
            b[0] = 0x01u;
            b[8]  = 'G'; b[9]  = '0'; b[10] = 'Z'; b[11] = 'Z';
            b[12] = '0'; b[13] = '0'; b[14] = '0'; b[15] = '8';
        } else if (lid == 0x04u) {
            page_len = 4096u;
            page[0] = 1u;
        } else if (lid == 0x05u) {
            page_len = 4096u;
            page[0x00] = 1u; page[0x01] = 1u; page[0x02] = 1u;
            page[0x04] = 1u; page[0x05] = 1u; page[0x06] = 1u;
            page[0x09] = 1u; page[0x0A] = 1u; page[0xC1] = 1u; page[0xC2] = 1u;
            page[256 + 0x00] = 1u;
            page[256 + 0x01] = 3u;
            page[256 + 0x02] = 1u;
            page[256 + 0x79] = 3u;
            page[256 + 0x7A] = 1u;
            page[256 + 0x7D] = 3u;
        } else if (lid == 0x06u) {
            /* NVMe Device Self-test Log (564 B): no test in progress, 20 unused result entries (status=0x0F) */
            page_len = 564u;
            for (uint32_t i = 0u; i < 20u; i++) {
                b[4u + i * 28u] = 0x0Fu;
            }
        }

        uint8_t *dst = (uint8_t *)FW_HOST_DMA_GETBUF(slot_id, 0);
        memzero(dst, blen);
        if (lpo < (uint64_t)page_len) {
            uint32_t off   = (uint32_t)lpo;
            uint32_t avail = page_len - off;
            uint32_t ncopy = (blen < avail) ? blen : avail;
            memcopy(dst, b + off, ncopy);
        }

        FW_DCACHE_FLUSH_RANGE((uint32_t)dst, blen);
        dcache_flush();
        FW_REG_DMA_CB(FW_DMA_DONE_CQE_CB, slot_id);
        FW_HOST_DMA_XFER(slot_id, 0);
        return 0;
    }

    *(uint8_t *)(ERR_LOG_BASE + slot_id * 0x14u + 0x10u) = 0u;
    FW_SET_STATUS(sqe_addr, NVME_SC_INVALID_LOG_PAGE);
    FW_COMPLETE_DMA_CQE(slot_id, 0);
    return 0;
}

static int try_coalesce_next_write(void) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    if (!mb->nand_mode || mb->dry_run || g_cur_is_fua || g_wr_batch_cnt >= WR_BATCH_MAX || g_io_head == g_io_tail) {
        return 0;
    }
    uint16_t entry  = g_io_q[g_io_head & (IO_Q_SIZE - 1u)];
    uint32_t nslot  = (uint32_t)(entry & 0x7FFFu);
    uint32_t nis_q2 = (uint32_t)((entry >> 15) & 1u);
    uint32_t *nsqe  = (uint32_t *)(SQE_SRAM_BASE + (nslot << 6));
    uint32_t dw0    = nsqe[0];
    uint32_t nop    = dw0 & 0xFFu;
    if (nsqe[1] != 1u || (nop != 0x01u && nop != 0x7Du)) return 0;
    if ((nsqe[4] & 0x40000000u) != 0u) return 0;
    uint32_t nnlb = (nsqe[4] & 0xFFFFu) + 1u;
    if (nnlb > ZNS_MAX_NLB || (g_wr_nlba + nnlb) > WR_BATCH_MAX_LBAS) return 0;

    uint64_t exp_slba = g_wr_slba + (uint64_t)g_wr_nlba;
    uint32_t z        = (uint32_t)(g_wr_slba >> ZNS_ZONE_SHIFT);
    uint64_t zslba    = (uint64_t)z << ZNS_ZONE_SHIFT;
    uint64_t end_lba  = zslba + (uint64_t)ZNS_ZONE_LBAS;
    if ((uint64_t)nnlb > (end_lba - exp_slba)) return 0;

    uint64_t nslba = ((uint64_t)nsqe[3] << 32) | (uint64_t)nsqe[2];
    if (nop == 0x01u) {
        if (nslba != exp_slba) return 0;
    } else {
        if (nslba != zslba) return 0;
    }

    uint32_t nbytes = nnlb << 12;
    uint32_t nprp1  = mmio_read32(0xa1410020u + (nslot << 7));
    if (nbytes > 8192u && (nprp1 & 0xFFFu) != 0u) return 0;

    uint32_t win       = g_cur_win;
    uint32_t alloc_pgs = (nnlb < win) ? nnlb : win;
    if (alloc_pgs < 2u) alloc_pgs = 2u;
    nsqe[0x28 / 4] = nbytes;
    if (!FW_HOST_DMA_ALLOC(nslot, alloc_pgs << 12, nbytes)) return 0;

    g_io_head++;
    mb->write_cnt++;
    uint32_t seq = mb->io_count++;
    struct io_log_entry *log = (struct io_log_entry *)IO_LOG_ADDR;
    uint32_t lidx = seq & 255u;
    log[lidx].seq     = seq;
    log[lidx].slot_id = nslot | (nis_q2 ? 0x8000u : 0u);
    log[lidx].dw0     = dw0;
    log[lidx].nsid    = 1u;
    log[lidx].cdw10   = nsqe[2];
    log[lidx].cdw11   = nsqe[3];
    log[lidx].cdw12   = nsqe[4];
    log[lidx].cdw13   = nsqe[5];

    nsqe[0x20 / 4] = 0u;
    ((volatile uint32_t *)CQE_DW1_ADDR)[nslot] = 0u;
    *(uint16_t *)((uint8_t *)nsqe + 0x24) = 0u;
    *(uint8_t *)(ERR_LOG_BASE + nslot * 0x14u + 0x10u) = 0u;

    uint32_t b = g_wr_batch_cnt++;
    g_wr_batch[b].slot_id     = (uint16_t)nslot;
    g_wr_batch[b].is_q2       = (uint8_t)nis_q2;
    g_wr_batch[b].is_append   = (uint8_t)(nop == 0x7Du ? 1u : 0u);
    g_wr_batch[b].slba        = exp_slba;
    g_wr_batch[b].nlb         = nnlb;
    g_wr_batch[b].buf_lba_off = g_wr_nlba;
    g_wr_batch_idx            = b;
    g_wr_nlba                += nnlb;
    g_wr_off                  = 0u;
    zns_start_write_chunk(nslot);
    return 1;
}

static void zns_write_dma_done_cb(uint32_t unused_r0, uint32_t slot_id) {
    (void)unused_r0;
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    mb->prof_dma_ticks += (gfrc_lo() - g_t_dma_start);
    uint32_t item_nlb = (g_wr_batch_cnt > 0u) ? g_wr_batch[g_wr_batch_idx].nlb : g_wr_nlba;
    uint32_t buf_off  = (g_wr_batch_cnt > 0u) ? g_wr_batch[g_wr_batch_idx].buf_lba_off : 0u;
    uint32_t rem   = item_nlb - g_wr_off;
    uint32_t win   = g_cur_win;
    uint32_t chunk = (rem > win) ? win : rem;

    if (mb->nand_mode) {
        /* Stage HostDMA chunk contiguously into WR_PIPE_BUF_BASE (up to 1 MiB) via 0x5c88 DMA,
         * and scrub HostDMA E2E/metadata (+0x1000..+0x12ff) with uncached st.di! */
        for (uint32_t i = 0; i < chunk; i++) {
            uint32_t src = FW_HOST_DMA_GETBUF(slot_id, i);
            fast_copy_from_host_4k(WR_PIPE_BUF_BASE + ((buf_off + g_wr_off + i) << 12), src, slot_id);
            scrub_pool_meta(src);
        }
        g_wr_off += chunk;
        mb->dbg_wr_off = g_wr_off;
        if (g_wr_off < item_nlb) {
            zns_start_write_chunk(slot_id);
            return;
        }
        /* Release this slot's 33 HostDMA nodes immediately (data is staged in WR_PIPE_BUF_BASE!)
         * so coalescing up to 8 slots (1 MiB = 16 WLs) never hits the 64-node HostDMA pool limit! */
        FW_HOST_DMA_FREE(slot_id);
        if (try_coalesce_next_write()) {
            return;
        }
        volatile uint32_t *st = (volatile uint32_t *)BATCH_STATS_ADDR;
        st[0]++;
        st[1] += g_wr_batch_cnt;
        if (g_wr_batch_cnt > st[2]) st[2] = g_wr_batch_cnt;
        g_nand.op                 = NAND_OP_WRITE;
        g_nand.slot_id            = g_wr_batch[0].slot_id;
        g_nand.slba               = g_wr_slba;
        g_nand.nlba_total         = g_wr_nlba;
        g_nand.lba_done           = 0u;
        g_nand.err_st             = 0u;
        g_nand.wr_flushing_active = 0u;
        mb->dbg_nand_op           = NAND_OP_WRITE;
        kick_next_nand_write();
        return;
    }

    uint64_t slba = g_wr_slba + (uint64_t)g_wr_off;
    for (uint32_t i = 0; i < chunk; i++) {
        uint32_t lba = (uint32_t)(slba + (uint64_t)i);
        uint32_t src = FW_HOST_DMA_GETBUF(slot_id, i);
        fast_copy_from_host_4k(RAM_BACKING_ADDR + (lba << 12), src, slot_id);
    }
    g_wr_off += chunk;
    if (g_wr_off < g_wr_nlba) {
        zns_start_write_chunk(slot_id);
        return;
    }

    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    uint32_t z = (uint32_t)(g_wr_slba >> ZNS_ZONE_SHIFT);
    if (z < ZNS_NUM_ZONES) {
        uint64_t end_lba = (uint64_t)(z + 1u) << ZNS_ZONE_SHIFT;
        uint64_t new_wp  = g_wr_slba + (uint64_t)g_wr_nlba;
        if (new_wp >= end_lba) {
            zone_leave_active_state(z);
            zt[z].wp = end_lba; zt[z].written_end = end_lba; zt[z].state = ZS_FULL;
        } else {
            uint8_t prev = zt[z].state;
            if (prev == ZS_EMPTY) { g_active_zones++; g_open_zones++; zt[z].state = ZS_IMP_OPEN; }
            else if (prev == ZS_CLOSED) { g_open_zones++; zt[z].state = ZS_IMP_OPEN; }
            zt[z].wp = new_wp; zt[z].written_end = new_wp;
        }
    }
    if (g_cur_is_append) {
        ((uint32_t *)(SQE_SRAM_BASE + (slot_id << 6)))[0x20 / 4] = (uint32_t)(g_wr_slba & 0xFFFFFFFFu);
        ((volatile uint32_t *)CQE_DW1_ADDR)[slot_id]             = (uint32_t)(g_wr_slba >> 32);
    }
    zns_complete_slot(slot_id, g_cur_is_q2);
    g_io_busy = 0u;
    zns_pump_queue();
}

static int zone_matches_zrasf(uint8_t zs, uint32_t zrasf) {
    switch (zrasf) {
        case 0x00: return 1;
        case 0x01: return zs == ZS_EMPTY;
        case 0x02: return zs == ZS_IMP_OPEN;
        case 0x03: return zs == ZS_EXP_OPEN;
        case 0x04: return zs == ZS_CLOSED;
        case 0x05: return zs == ZS_FULL;
        case 0x06: return 0;
        case 0x07: return zs == ZS_OFFLINE;
        default:   return 0;
    }
}

static void fill_rz_page(uint8_t *buf, uint32_t page_idx) {
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    memzero(buf, 4096u);

    uint32_t first_desc = (page_idx == 0u) ? 0u : (63u + (page_idx - 1u) * 64u);
    uint32_t max_in_pg  = (page_idx == 0u) ? 63u : 64u;
    uint32_t desc_base  = (page_idx == 0u) ? 64u : 0u;

    if (page_idx == 0u) {
        *(uint64_t *)(buf + 0) = g_rz.partial ? (uint64_t)g_rz.total_emitted : (uint64_t)g_rz.total_matched;
    }

    /* O(1) direct indexing for unfiltered Report Zones (zrasf==0) across 14,305 zones */
    if (g_rz.zrasf == 0x00u) {
        for (uint32_t idx_in_pg = 0; idx_in_pg < max_in_pg; idx_in_pg++) {
            uint32_t seen = first_desc + idx_in_pg;
            if (seen >= g_rz.total_emitted) break;
            uint32_t z = g_rz.start_z + seen;
            if (z >= ZNS_NUM_ZONES) break;
            uint8_t zs = zt[z].state;
            uint8_t *d = buf + desc_base + idx_in_pg * 64u;
            d[0] = 0x02u;
            d[1] = (uint8_t)(zs << 4);
            d[2] = 0x00u;
            *(uint64_t *)(d + 8)  = (uint64_t)ZNS_ZONE_LBAS;
            *(uint64_t *)(d + 16) = (uint64_t)z << ZNS_ZONE_SHIFT;
            *(uint64_t *)(d + 24) = (zs == ZS_FULL || zs == ZS_OFFLINE) ? ~0ULL : zt[z].wp;
        }
        return;
    }

    /* Incremental cursor scan for filtered zrasf (0x01..0x07) */
    uint32_t seen = g_rz.scan_seen;
    uint32_t z    = g_rz.scan_z;
    for (; z < ZNS_NUM_ZONES; z++) {
        uint8_t zs = zt[z].state;
        if (!zone_matches_zrasf(zs, g_rz.zrasf)) continue;
        if (seen >= g_rz.total_emitted) break;
        if (seen >= first_desc) {
            uint32_t idx_in_pg = seen - first_desc;
            if (idx_in_pg >= max_in_pg) break;
            uint8_t *d = buf + desc_base + idx_in_pg * 64u;
            d[0] = 0x02u;
            d[1] = (uint8_t)(zs << 4);
            d[2] = 0x00u;
            *(uint64_t *)(d + 8)  = (uint64_t)ZNS_ZONE_LBAS;
            *(uint64_t *)(d + 16) = (uint64_t)z << ZNS_ZONE_SHIFT;
            *(uint64_t *)(d + 24) = (zs == ZS_FULL || zs == ZS_OFFLINE) ? ~0ULL : zt[z].wp;
        }
        seen++;
    }
    g_rz.scan_z    = z;
    g_rz.scan_seen = seen;
}

static void zns_rz_chunk_done_cb(uint32_t unused_r0, uint32_t slot_id) {
    (void)unused_r0;
    uint32_t rem   = g_rz.total_pages - g_rz.page_off;
    uint32_t chunk = (rem > 2u) ? 2u : rem;
    for (uint32_t i = 0; i < chunk; i++) {
        scrub_pool_meta(FW_HOST_DMA_GETBUF(slot_id, i));
    }
    g_rz.page_off += chunk;
    if (g_rz.page_off < g_rz.total_pages) {
        zns_start_rz_chunk(slot_id);
        return;
    }
    zns_complete_slot(slot_id, g_cur_is_q2);
    g_io_busy = 0u;
    zns_pump_queue();
}

static void zns_start_rz_chunk(uint32_t slot_id) {
    uint32_t rem   = g_rz.total_pages - g_rz.page_off;
    uint32_t chunk = (rem > 2u) ? 2u : rem;
    for (uint32_t i = 0; i < chunk; i++) {
        uint8_t *dst = (uint8_t *)FW_HOST_DMA_GETBUF(slot_id, i);
        fill_rz_page(dst, g_rz.page_off + i);
        FW_DCACHE_FLUSH_RANGE((uint32_t)dst, 4096u);
    }
    dcache_flush();
    FW_REG_DMA_CB((uint32_t)zns_rz_chunk_done_cb, slot_id);
    FW_HOST_DMA_XFER(slot_id, g_rz.page_off);
}

static int handle_zone_mgmt_recv(uint32_t *sqe, uint32_t slot_id) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    mb->report_zones_cnt++;

    uint64_t slba    = ((uint64_t)sqe[3] << 32) | (uint64_t)sqe[2];
    uint32_t numd    = sqe[4];
    uint32_t cdw13   = sqe[5];
    uint32_t zra     = cdw13 & 0xFFu;
    uint32_t zrasf   = (cdw13 >> 8) & 0xFFu;
    uint32_t partial = (cdw13 >> 16) & 1u;

    if (slba >= ZNS_TOTAL_LBAS) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_LBA_RANGE;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }
    if (zra != 0u || zrasf > 0x07u || (cdw13 >> 17) != 0u ||
        numd < 15u || numd >= (ZNS_MAX_NLB * 1024u)) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INVALID_FIELD;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }

    uint32_t byte_len  = (numd + 1u) * 4u;
    if (byte_len > 8192u && (mb->last_prp1_lo & 0xFFFu) != 0u) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INVALID_FIELD;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }
    uint32_t alloc_len = (byte_len > 4096u) ? 8192u : 4096u;
    sqe[0x28 / 4] = byte_len;
    if (!FW_HOST_DMA_ALLOC(slot_id, alloc_len, byte_len)) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INTERNAL_ERROR;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }

    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    uint32_t start_z  = (uint32_t)(slba >> ZNS_ZONE_SHIFT);
    uint32_t max_desc = (byte_len > 64u) ? ((byte_len - 64u) >> 6) : 0u;
    uint32_t matched  = 0u;
    if (zrasf == 0x00u) {
        matched = ZNS_NUM_ZONES - start_z;
    } else {
        for (uint32_t z = start_z; z < ZNS_NUM_ZONES; z++) {
            if (zone_matches_zrasf(zt[z].state, zrasf)) matched++;
        }
    }

    g_rz.start_z       = start_z;
    g_rz.zrasf         = zrasf;
    g_rz.partial       = partial;
    g_rz.byte_len      = byte_len;
    g_rz.total_pages   = (byte_len + 4095u) >> 12;
    g_rz.page_off      = 0u;
    g_rz.total_matched = matched;
    g_rz.total_emitted = (matched < max_desc) ? matched : max_desc;
    g_rz.scan_z        = start_z;
    g_rz.scan_seen     = 0u;

    zns_start_rz_chunk(slot_id);
    return 1;
}

static int handle_zone_mgmt_send(uint32_t *sqe, uint32_t slot_id) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    mb->zone_mgmt_cnt++;

    uint64_t slba       = ((uint64_t)sqe[3] << 32) | (uint64_t)sqe[2];
    uint32_t cdw13      = sqe[5];
    uint32_t zsa        = cdw13 & 0xFFu;
    uint32_t select_all = (cdw13 >> 8) & 1u;

    if (zsa < 0x01u || zsa > 0x04u) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INVALID_FIELD;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }
    if (!select_all) {
        if (slba >= ZNS_TOTAL_LBAS) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_LBA_RANGE;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
        if ((slba & (uint64_t)ZNS_ZONE_MASK) != 0u) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INVALID_FIELD;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
    }

    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    uint16_t *emask = (uint16_t *)ZONE_ERASED_MASK_ADDR;
    uint32_t z0 = select_all ? 0u : (uint32_t)(slba >> ZNS_ZONE_SHIFT);
    uint32_t z1 = select_all ? ZNS_NUM_ZONES : (z0 + 1u);

    if (zsa == 0x04u) {
        if (!select_all && zt[z0].state == ZS_OFFLINE) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_INVALID_TRANS;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
        /* Zone Reset: clear erased_mask so every sub_blk auto-erases cleanly before its first write!
         * Completes in < 1 ms even across all 14,305 zones (30.72 TB). */
        for (uint32_t z = z0; z < z1; z++) {
            if (zt[z].state == ZS_OFFLINE) continue;
            zone_leave_active_state(z);
            uint64_t zslba    = (uint64_t)z << ZNS_ZONE_SHIFT;
            zt[z].wp          = zslba;
            zt[z].written_end = zslba;
            zt[z].state       = ZS_EMPTY;
            zmap_cache_invalidate_all();
            zt[z].fine_end    = 0u;
            zt[z].foggy_end   = 0u;
            emask[z]          = 0u;
            ((volatile uint32_t *)WAL_FLUSHED_LBA_ADDR)[z] = 0u;
            wal_dirty_set(z);
        }
        if (wal_commit_start(slot_id, g_cur_is_q2, select_all ? 1 : 0)) return 1;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }
    if (zsa == 0x02u) {
        if (!select_all && zt[z0].state == ZS_OFFLINE) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_IS_OFFLINE;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
        if (mb->nand_mode && z0 < z1) {
            g_nand.op                 = NAND_OP_FINISH;
            g_nand.slot_id            = slot_id;
            g_nand.finish_z           = z0;
            g_nand.finish_z_end       = z1;
            g_nand.finish_select_all  = select_all;
            g_nand.wr_flushing_active = 0u;
            g_nand.err_st             = 0u;
            mb->dbg_nand_op           = NAND_OP_FINISH;
            kick_next_nand_finish();
            return 1;
        }
        for (uint32_t z = z0; z < z1; z++) {
            uint8_t zs = zt[z].state;
            if (zs == ZS_OFFLINE) continue;
            if (select_all && zs != ZS_IMP_OPEN && zs != ZS_EXP_OPEN && zs != ZS_CLOSED) continue;
            zone_leave_active_state(z);
            zt[z].wp    = (uint64_t)(z + 1u) << ZNS_ZONE_SHIFT;
            zt[z].state = ZS_FULL;
        }
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }

    if (!select_all) {
        uint8_t zs = zt[z0].state;
        uint64_t zslba = (uint64_t)z0 << ZNS_ZONE_SHIFT;
        if (zs == ZS_OFFLINE) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_IS_OFFLINE;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
        if (zsa == 0x03u) { /* OPEN */
            if (zs == ZS_FULL) {
                *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_INVALID_TRANS;
            } else if (zs == ZS_EMPTY) {
                if (g_active_zones >= ZNS_OPEN_BUFS) {
                    *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_TOO_MANY_ACT;
                } else if (g_open_zones >= ZNS_OPEN_BUFS) {
                    *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_TOO_MANY_OPEN;
                } else {
                    alloc_zone_buf(z0);
                    g_active_zones++;
                    g_open_zones++;
                    zt[z0].state = ZS_EXP_OPEN;
                }
            } else if (zs == ZS_CLOSED) {
                if (g_open_zones >= ZNS_OPEN_BUFS) {
                    *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_TOO_MANY_OPEN;
                } else {
                    g_open_zones++;
                    zt[z0].state = ZS_EXP_OPEN;
                }
            } else {
                zt[z0].state = ZS_EXP_OPEN;
            }
        } else if (zsa == 0x01u) { /* CLOSE */
            if (zs == ZS_IMP_OPEN || zs == ZS_EXP_OPEN) {
                if (zt[z0].wp == zslba) {
                    zone_leave_active_state(z0);
                    zt[z0].state = ZS_EMPTY;
                    zmap_cache_invalidate_all();
                } else {
                    if (g_open_zones > 0u) g_open_zones--;
                    zt[z0].state = ZS_CLOSED;
                }
                wal_dirty_set(z0);
                if (wal_commit_start(slot_id, g_cur_is_q2, 0)) return 1;
            } else if (zs != ZS_CLOSED) {
                *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_INVALID_TRANS;
            }
        }
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }

    int any_closed = 0;
    for (uint32_t z = z0; z < z1; z++) {
        uint64_t zslba = (uint64_t)z << ZNS_ZONE_SHIFT;
        if (zsa == 0x03u) {
            if (zt[z].state == ZS_CLOSED && g_open_zones < ZNS_OPEN_BUFS) {
                g_open_zones++;
                zt[z].state = ZS_EXP_OPEN;
            }
        } else if (zsa == 0x01u) {
            if (zt[z].state == ZS_IMP_OPEN || zt[z].state == ZS_EXP_OPEN) {
                if (zt[z].wp == zslba) {
                    zone_leave_active_state(z);
                    zt[z].state = ZS_EMPTY;
                    zmap_cache_invalidate_all();
                } else {
                    if (g_open_zones > 0u) g_open_zones--;
                    zt[z].state = ZS_CLOSED;
                }
                wal_dirty_set(z);
                any_closed = 1;
            }
        }
    }

    if (any_closed && wal_commit_start(slot_id, g_cur_is_q2, 0)) return 1;
    zns_complete_slot(slot_id, g_cur_is_q2);
    return 0;
}

static void zns_start_read_chunk(uint32_t slot_id) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    uint32_t rem   = g_rd_nlba - g_rd_off;
    uint32_t win   = g_cur_win;
    uint32_t chunk = (rem > win) ? win : rem;
    uint64_t slba  = g_rd_slba + (uint64_t)g_rd_off;

    if (mb->nand_mode) {
        g_nand.op         = NAND_OP_READ;
        g_nand.slot_id    = slot_id;
        g_nand.slba       = slba;
        g_nand.nlba_total = chunk;
        g_nand.lba_done   = 0u;
        g_nand.err_st     = 0u;
        mb->dbg_nand_op   = NAND_OP_READ;
        mb->dbg_rd_off    = g_rd_off;
        kick_next_nand_read();
        return;
    }

    for (uint32_t i = 0; i < chunk; i++) {
        uint32_t dst = FW_HOST_DMA_GETBUF(slot_id, i);
        uint64_t lba = slba + (uint64_t)i;
        uint32_t z   = (uint32_t)(lba >> ZNS_ZONE_SHIFT);
        if (z < ZNS_NUM_ZONES && lba < zt[z].written_end && lba < RAM_BACKING_LBAS) {
            fast_copy_to_host_4k(dst, RAM_BACKING_ADDR + ((uint32_t)lba << 12), slot_id);
        } else {
            fast_zero_to_host_4k(dst, slot_id);
        }
    }

    g_t_dma_start = gfrc_lo();
    FW_REG_DMA_CB((uint32_t)zns_read_chunk_done_cb, slot_id);
    FW_HOST_DMA_XFER(slot_id, g_rd_off);
}

static int handle_read(uint32_t *sqe, uint32_t slot_id) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    mb->read_cnt++;

    uint64_t slba = ((uint64_t)sqe[3] << 32) | (uint64_t)sqe[2];
    uint32_t nlb  = (sqe[4] & 0xFFFFu) + 1u;
    if (slba >= ZNS_TOTAL_LBAS || (uint64_t)nlb > (ZNS_TOTAL_LBAS - slba)) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_LBA_RANGE;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }
    if (nlb > ZNS_MAX_NLB) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INVALID_FIELD;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }
    uint32_t z = (uint32_t)(slba >> ZNS_ZONE_SHIFT);
    if (z != (uint32_t)((slba + (uint64_t)nlb - 1u) >> ZNS_ZONE_SHIFT)) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_BOUNDARY_ERR;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }
    if (zt[z].state == ZS_OFFLINE) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_IS_OFFLINE;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }

    uint32_t nbytes = nlb << 12;
    if (nbytes > 8192u && (mb->last_prp1_lo & 0xFFFu) != 0u) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INVALID_FIELD;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }
    uint32_t win = get_dma_win_pages();
    if (!mb->nand_mode || nlb > win) {
        uint32_t alloc_pgs = (nlb < win) ? nlb : win;
        if (alloc_pgs < 2u) alloc_pgs = 2u;
        sqe[0x28 / 4] = nbytes;
        if (!FW_HOST_DMA_ALLOC(slot_id, alloc_pgs << 12, nbytes)) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INTERNAL_ERROR;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
    }

    g_cur_win = win;
    g_rd_slba = slba;
    g_rd_nlba = nlb;
    g_rd_off  = 0u;
    g_rd_batch[0].slot_id     = (uint16_t)slot_id;
    g_rd_batch[0].is_q2       = (uint8_t)g_cur_is_q2;
    g_rd_batch[0].err_st      = 0u;
    g_rd_batch[0].buf_lba_off = 0u;
    g_rd_batch[0].slba        = slba;
    g_rd_batch[0].nlb         = nlb;
    g_rd_batch_cnt            = 1u;
    g_rd_batch_dma_idx        = 0u;
    zns_start_read_chunk(slot_id);
    return 1;
}

static int handle_flush(uint32_t slot_id) {
    if (wal_commit_start(slot_id, g_cur_is_q2, 0)) return 1;
    zns_complete_slot(slot_id, g_cur_is_q2);
    return 0;
}

static void zns_start_write_chunk(uint32_t slot_id) {
    g_t_dma_start = gfrc_lo();
    FW_REG_DMA_CB((uint32_t)zns_write_dma_done_cb, slot_id);
    FW_HOST_DMA_XFER(slot_id, g_wr_off);
}

static int handle_write(uint32_t *sqe, uint32_t slot_id, int is_append) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    struct zone_state *zt = (struct zone_state *)ZONE_TABLE_ADDR;
    mb->write_cnt++;

    uint64_t slba = ((uint64_t)sqe[3] << 32) | (uint64_t)sqe[2];
    uint32_t nlb  = (sqe[4] & 0xFFFFu) + 1u;
    g_cur_is_fua  = ((sqe[4] & 0x40000000u) != 0u) ? 1u : 0u;

    if (slba >= ZNS_TOTAL_LBAS) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_LBA_RANGE;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }
    if (nlb > ZNS_MAX_NLB) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INVALID_FIELD;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }

    uint32_t z       = (uint32_t)(slba >> ZNS_ZONE_SHIFT);
    uint64_t zslba   = (uint64_t)z << ZNS_ZONE_SHIFT;
    uint64_t end_lba = zslba + (uint64_t)ZNS_ZONE_LBAS;

    if (zt[z].state == ZS_OFFLINE) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_IS_OFFLINE;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }

    if (is_append) {
        if (slba != zslba) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INVALID_FIELD;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
        if (zt[z].state == ZS_FULL || zt[z].wp >= end_lba) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_IS_FULL;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
        slba = zt[z].wp;
        if ((uint64_t)nlb > (end_lba - slba)) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_BOUNDARY_ERR;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
    } else {
        if (zt[z].state == ZS_FULL || zt[z].wp >= end_lba) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_IS_FULL;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
        if (slba != zt[z].wp) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_INVALID_WRITE;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
        if ((uint64_t)nlb > (end_lba - slba)) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_BOUNDARY_ERR;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
    }

    /* Enforce MAR / MOR limits before implicitly opening a zone */
    if (zt[z].state == ZS_EMPTY) {
        if (g_active_zones >= ZNS_OPEN_BUFS) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_TOO_MANY_ACT;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
        if (g_open_zones >= ZNS_OPEN_BUFS) {
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_TOO_MANY_OPEN;
            zns_complete_slot(slot_id, g_cur_is_q2);
            return 0;
        }
    } else if (zt[z].state == ZS_CLOSED && g_open_zones >= ZNS_OPEN_BUFS) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_ZONE_TOO_MANY_OPEN;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }

    if (!mb->nand_mode && (slba + (uint64_t)nlb) > (uint64_t)RAM_BACKING_LBAS) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_WRITE_FAULT;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }

    uint32_t nbytes = nlb << 12;
    if (nbytes > 8192u && (mb->last_prp1_lo & 0xFFFu) != 0u) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INVALID_FIELD;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }
    uint32_t win       = get_dma_win_pages();
    uint32_t alloc_pgs = (nlb < win) ? nlb : win;
    if (alloc_pgs < 2u) alloc_pgs = 2u;
    sqe[0x28 / 4] = nbytes;
    if (!FW_HOST_DMA_ALLOC(slot_id, alloc_pgs << 12, nbytes)) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INTERNAL_ERROR;
        zns_complete_slot(slot_id, g_cur_is_q2);
        return 0;
    }

    g_cur_win                 = win;
    g_wr_slba                 = slba;
    g_wr_nlba                 = nlb;
    g_wr_off                  = 0u;
    g_wr_batch[0].slot_id     = (uint16_t)slot_id;
    g_wr_batch[0].is_q2       = (uint8_t)g_cur_is_q2;
    g_wr_batch[0].is_append   = (uint8_t)(is_append ? 1u : 0u);
    g_wr_batch[0].slba        = slba;
    g_wr_batch[0].nlb         = nlb;
    g_wr_batch[0].buf_lba_off = 0u;
    g_wr_batch_cnt            = 1u;
    g_wr_batch_idx            = 0u;
    zns_start_write_chunk(slot_id);
    return 1;
}

static int zns_start_slot(uint32_t slot_id, uint32_t is_q2) {
    uint32_t *sqe = (uint32_t *)(SQE_SRAM_BASE + (slot_id << 6));
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    uint32_t dw0    = sqe[0];
    uint32_t opcode = dw0 & 0xFFu;
    uint32_t nsid   = sqe[1];

    g_cur_is_q2     = is_q2;
    g_cur_is_append = (opcode == 0x7Du) ? 1u : 0u;
    mb->last_opcode  = opcode;
    mb->last_sqe_w9  = sqe[9];
    mb->last_prp1_lo = mmio_read32(0xa1410020u + (slot_id << 7));

    uint32_t seq = mb->io_count++;
    struct io_log_entry *log = (struct io_log_entry *)IO_LOG_ADDR;
    uint32_t idx = seq & 255u;
    log[idx].seq     = seq;
    log[idx].slot_id = slot_id | (is_q2 ? 0x8000u : 0u);
    log[idx].dw0     = dw0;
    log[idx].nsid    = nsid;
    log[idx].cdw10   = sqe[2];
    log[idx].cdw11   = sqe[3];
    log[idx].cdw12   = sqe[4];
    log[idx].cdw13   = sqe[5];

    sqe[0x20 / 4] = 0u;
    ((volatile uint32_t *)CQE_DW1_ADDR)[slot_id] = 0u;
    *(uint16_t *)((uint8_t *)sqe + 0x24) = 0u;
    *(uint8_t *)(ERR_LOG_BASE + slot_id * 0x14u + 0x10u) = 0u;

    if (nsid != 1u) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INVALID_NS;
        zns_complete_slot(slot_id, is_q2);
        return 0;
    }

    if (mb->dry_run) {
        *(uint16_t *)((uint8_t *)sqe + 0x24) = (opcode == 0x01u || opcode == 0x02u || opcode == 0x00u ||
                                                opcode == 0x79u || opcode == 0x7Au || opcode == 0x7Du)
                                               ? NVME_SC_INTERNAL_ERROR : NVME_SC_INVALID_OPCODE;
        zns_complete_slot(slot_id, is_q2);
        return 0;
    }

    switch (opcode) {
        case 0x00u: return handle_flush(slot_id);
        case 0x01u: return handle_write(sqe, slot_id, 0);
        case 0x02u: return handle_read(sqe, slot_id);
        case 0x79u: return handle_zone_mgmt_send(sqe, slot_id);
        case 0x7Au: return handle_zone_mgmt_recv(sqe, slot_id);
        case 0x7Du: return handle_write(sqe, slot_id, 1);
        default:
            mb->other_cnt++;
            *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INVALID_OPCODE;
            zns_complete_slot(slot_id, is_q2);
            return 0;
    }
}

static void zns_pump_queue(void) {
    volatile struct zns_mailbox *mb = (volatile struct zns_mailbox *)MAILBOX_ADDR;
    if (g_p6_in_pump) return;
    /* Gate all host NVMe I/O while AUX recovery/relocation is running or before nand recovery_ready! */
    if (g_aux.active || (mb->nand_mode && !mb->recovery_ready)) return;
    g_p6_in_pump = 1u;
    for (;;) {
        if (!g_io_busy && g_nand.op == NAND_OP_IDLE && mb->nand_mode && !mb->dry_run) {
            p6_pump_step();
            if (!p6_is_idle() || g_nand.op != NAND_OP_IDLE) break;
        }
        if (g_io_busy || g_nand.op != NAND_OP_IDLE || g_io_head == g_io_tail) break;
        if (mb->nand_mode && !mb->dry_run) {
            uint16_t e0   = g_io_q[g_io_head & (IO_Q_SIZE - 1u)];
            uint32_t *sq0 = (uint32_t *)(SQE_SRAM_BASE + (((uint32_t)(e0 & 0x7FFFu)) << 6));
            uint32_t op0  = sq0[0] & 0xFFu;
            uint32_t nlb0 = (sq0[4] & 0xFFFFu) + 1u;
            if (sq0[1] == 1u && nlb0 <= get_dma_win_pages() &&
                (op0 == 0x02u || ((op0 == 0x01u || op0 == 0x7Du) && (sq0[4] & 0x40000000u) == 0u))) {
                break;
            }
            /* Arm 1-page SLC OPEN_INTENT before any barrier Write/FUA/Finish touches NAND */
            if (op0 == 0x01u || op0 == 0x7Du || (op0 == 0x79u && (sq0[5] & 0xFFu) == 0x02u)) {
                if (wal_arm_open_intent()) break;
            }
        }
        uint16_t entry  = g_io_q[g_io_head & (IO_Q_SIZE - 1u)];
        g_io_head++;
        uint32_t slot   = (uint32_t)(entry & 0x7FFFu);
        uint32_t is_q2  = (uint32_t)((entry >> 15) & 1u);
        g_io_busy       = 1u;
        mb->dbg_io_busy = 1u;
        if (!zns_start_slot(slot, is_q2)) {
            g_io_busy       = 0u;
            mb->dbg_io_busy = 0u;
            continue;
        }
        break;
    }
    g_p6_in_pump = 0u;
    mb->dbg_io_busy = (g_io_busy || !p6_is_idle()) ? 1u : 0u;
}

static void zns_enqueue_slot(uint32_t slot_id, uint32_t is_q2) {
    if ((uint32_t)(g_io_tail - g_io_head) >= IO_Q_SIZE) {
        uint32_t *sqe = (uint32_t *)(SQE_SRAM_BASE + (slot_id << 6));
        *(uint16_t *)((uint8_t *)sqe + 0x24) = NVME_SC_INTERNAL_ERROR;
        zns_complete_slot(slot_id, is_q2);
        return;
    }
    if (is_q2 || ((*(volatile uint32_t *)(SQE_SRAM_BASE + (slot_id << 6))) & 0xFFu) != 0x02u) {
        g_io_q_nonrd++;
    }
    g_io_q[g_io_tail & (IO_Q_SIZE - 1u)] = (uint16_t)((slot_id & 0x7FFFu) | (is_q2 ? 0x8000u : 0u));
    g_io_tail++;
    if (g_in_q1_drain) return;
    if (!is_q2 && (hw_fifo_status() & (1u << 1)) != 0u) zns_drain_q1_fifo();
    zns_pump_queue();
}

void zns_q2_io_handler(uint32_t sqe_addr, uint32_t slot_id) {
    (void)sqe_addr;
    zns_enqueue_slot(slot_id, 1u);
}

void zns_io_dispatch(uint32_t slot_id, uint32_t orig_flags) {
    (void)orig_flags;
    zns_enqueue_slot(slot_id, 0u);
}
