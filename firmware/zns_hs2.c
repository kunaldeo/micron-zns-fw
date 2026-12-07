#include <stdint.h>

/* Verified HS2 ICCM & high DRAM functions from G0ZZ0008 HS1_HS2_high.asm + unpacked HS2 ICCM */
typedef uint32_t (*fn_u32_0)(void);
typedef uint32_t (*fn_u32_1)(uint32_t);
typedef uint32_t (*fn_u32_2)(uint32_t, uint32_t);
typedef uint32_t (*fn_u32_3)(uint32_t, uint32_t, uint32_t);
typedef uint32_t (*fn_u32_6)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
typedef void     (*fn_void_0)(void);
typedef void     (*fn_void_1)(uint32_t);
typedef void     (*fn_void_2)(uint32_t, uint32_t);
typedef void     (*fn_void_3)(uint32_t, uint32_t, uint32_t);
typedef void     (*fn_void_4)(uint32_t, uint32_t, uint32_t, uint32_t);
typedef void     (*fn_void_6)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
typedef uint32_t (*fn_dma_9)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
typedef void     (*fn_void_8)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
#define HS2_GET_DIE_ID         ((fn_u32_1)0x0000f218)
#define HS2_CHECK_BLK          ((fn_u32_2)0x000050b0)
#define HS2_GET_PLANES         ((fn_u32_0)0x0000f2b8)
#define HS2_BUILD_DESC         ((fn_void_6)0x0000f718)
#define HS2_ERASE_ALLOC        ((fn_u32_1)0x0000f3e8)
#define HS2_BUILD_ERASE        ((fn_void_8)0x0000f460)
#define HS2_ALLOC_REQ          ((fn_u32_1)0x000094c8)
#define HS2_ALLOC_BD           ((fn_u32_1)0x000094f0)
#define HS2_ALLOC_BUF          ((fn_u32_2)0x00009750)
#define HS2_ENC_DRAM_ADDR      ((fn_void_2)0x000049c0)
#define HS2_ENC_POOL_ADDR      ((fn_void_4)0x00004ae8)
#define HS2_HW_DMA             ((fn_dma_9)0x00003508)
#define HS2_UNREG_REQ          ((fn_void_1)0x00005aa0)
#define HS2_REG_REQ            ((fn_void_4)0x00005ac0)
#define HS2_SEND_IPC           ((fn_void_3)0x00002870)
#define HS2_SET_TRIM           ((fn_u32_6)0x00011778)
#define HS2_FREE_BD_FN         ((fn_void_1)0x00009880)
#define HS2_FREE_REQ_FN        ((fn_void_1)0x00009730)
#define HS2_TRIM_DB_ADDR       0x411de658u
#define HS2_TRIM_CTX_MAGIC     0x54520001u
#define HS2_ERASE_CTX_MAGIC    0x45520001u
#define BATCH_STATS_ADDR       0x42210A00u
#define HS2_SUBMIT_SLC_WRITE   ((fn_u32_6)0x00011f90)
#define HS2_SUBMIT_QLC_WRITE   ((fn_u32_6)0x00012030)
#define HS2_INC_OUTSTANDING    ((fn_void_0)0x00008f14)
#define HS2_DEC_OUTSTANDING    ((fn_void_0)0x00008ef8)
#define HS2_FREE_WR_DESC       ((fn_void_3)0x000100a8)
#define HS2_GET_REQ_USED       ((fn_u32_1)0x0000973c)
#define HS2_GET_BUF_USED       ((fn_u32_1)0x00009808)
#define HS2_GET_BD_USED        ((fn_void_2)0x0000988c)
#define HS2_IPC_ALLOC          ((fn_u32_1)0x00001720)
#define HS2_IPC_SEND           ((fn_void_3)0x00002390)
#define HS2_ORIG_WRITE_DIRECT  ((fn_u32_3)0x20ec58a0)
#define HS2_IRQ_DIS            ((fn_void_0)0x00001b18)
#define HS2_IRQ_EN             ((fn_void_0)0x00001b20)
#define HS2_FIFO_PUSH          ((fn_u32_2)0x20ebf878)
#define HS2_FIFO_POP           ((fn_u32_2)0x000095f0)
#define HS2_FIFO_IRQ_EN        ((fn_u32_2)0x00009948)

/* Unused HS2 DCCM completion callback slot class 0x18 (id=0x18 @ 0x80007e20, fn @ 0x80007e24) */
#define HS2_CB_CLASS           0x18u
#define HS2_CB_SLOT_ADDR       0x80007e24u

/* Uncached 64-tag HS2 state (64 WL tags x 4 subpages = 256 concurrent physical pages):
 *   0x42207000: Lockless completion ring + single doorbell (eliminates 30-msg HS2 IPC pool limit!)
 *     [0] wr_head (HS0) | [1] wr_tail (HS2) | [2] doorbell_pending | [3] hs2_rx_cnt (flow control <= 16 queued!)
 *     +0x40: 256 x 8 B { uint16_t status; uint8_t raw_st; uint8_t tag; uint8_t gen; uint8_t pad[3]; }
 *   0x42218000..0x42219000: 4 KiB uncached per-tag/subpage tables (zeroed at init) */
#define HS2_MAX_TAGS           128u
#define HS2_MAX_SLOTS          256u
#define HS2_RING_BASE          0x42207000u
#define HS2_RING_SIZE          256u
#define HS2_SRC_PAIR_ADDR      0x42218000u  /* 256 x 8 B = 2048 B */
#define HS2_SLOT_PBA_ADDR      0x42218800u  /* 256 x 4 B = 1024 B */
#define HS2_SLOT_OWN_ADDR      0x42218C00u  /* 256 x 2 B =  512 B (0x8000 | (plane << 8) | tag) */
#define HS2_BATCH_RING_BASE    0x1006E000u  /* 2.6 KiB shared SRAM HS0->HS2 128-entry batch ring (ld.di/st.di!) */
#define HS2_BATCH_RING_MASK    127u
#define HS2_CLEAN_FLAG_ADDR    0x1006EB00u  /* 3072 B shared SRAM per-buf_id clean tracker (0..2969, ldb.di/stb.di!) */
#define HS2_REQ_TAG_ADDR       0x1006F700u  /* 1024 B HS2-private SRAM O(1) req_id -> (0x80 | tag) */
#define HS2_TAG_STATE_ADDR     0x1006FB00u  /* 1024 B HS2-private SRAM tst[128] (strictly < 0x10070000!) */
#define HS2_PRE_BID_SRAM       0x10062100u  /* 3.75 KiB shared SRAM 120 x 16 x uint16_t zero-copy SLC Pool-0 BIDs */
#define HS2_SCRATCH_BASE       0x4221A000u  /* uncached HS2-private scratch (QLC 64-BD/EMSG) */
#define HS2_SCRATCH_BDS        ((uint16_t *)(HS2_SCRATCH_BASE + 0x000u)) /* 64 x 2 B = 128 B */
#define HS2_SCRATCH_BUFS       ((uint16_t *)(HS2_SCRATCH_BASE + 0x080u)) /* 64 x 2 B = 128 B */
#define HS2_SCRATCH_EMSG       ((uint32_t *)(HS2_SCRATCH_BASE + 0x140u)) /* 32 x 4 B = 128 B */
#define HS2_TAG_T0_ADDR        ((volatile uint32_t *)0x4221A800u) /* 128 x 4 B = 512 B start timer0 */
#define HS2_TAG_PASS_ADDR      ((volatile uint8_t  *)0x4221AA00u) /* 128 x 1 B = 128 B 1=Foggy, 0=Fine */
#define HS2_PASS_STATS_ADDR    ((volatile uint32_t *)0x4221AA80u) /* 16 x 4 B per-subpage stats */
#define HS2_EARLY_CTRL_ADDR    ((volatile uint32_t *)0x4221AFE0u) /* [0]=mode (0=off,1=scribble,2=early_free) */
#define HS2_EARLY_TBL_ADDR     0x4221B000u /* 320 x 40 B per-req_id (488..807) ownership records */
#define HS2_PRE_BID_ADDR       0x42249000u  /* 128 x 128 B uncached HS0->HS2 zero-copy Pool-0 Foggy BID slots */
#define HS2_EARLY_MAGIC        0x45525031u /* "ERP1" */
struct hs2_early_ent {
    volatile uint32_t state;   /* 0=idle, 1=armed, 2=scribbled(free BID+BD), 3=early-freed(free BD only!) */
    volatile uint32_t magic;
    volatile uint16_t bufs[16];
};
#define HS2_FINE_CTX_ADDR      0x42206B00u  /* 128 B ctx ([+40]=0, [+0x68]=&zero) -> desc[2] bit 18 = 0 (Fine) */
#define HS2_FOGGY_CTX_ADDR     0x42206B80u  /* 128 B ctx ([+40]=1, [+0x68]=&zero) -> desc[2] bit 18 = 1 (Foggy) */

#define HS2_CTX_ZERO_ADDR      0x42206BFCu
struct hs2_cqe {
    uint16_t status;
    uint8_t  raw_st;
    uint8_t  tag;
    uint8_t  gen;
    uint8_t  pad[3];
};

struct hs2_ring_hdr {
    uint32_t head;             /* HS0 consumer index */
    uint32_t tail;             /* HS2 producer index */
    uint32_t doorbell_pending; /* 1 while doorbell IPC 294 is armed */
    uint32_t rx_cnt;           /* HS2 IPC 776 received counter (for HS0 <= 16 pacing) */
};

struct hs2_tag_state {
    uint8_t  gen;
    uint8_t  rem;
    uint8_t  raw_err;
    uint8_t  pad;
    uint16_t err_st;
    uint16_t pad2;
};

static inline uint32_t hs2_mmio_r(uint32_t a) {
    uint32_t v;
    __asm__ volatile ("ld.di %0, [%1]" : "=r"(v) : "r"(a) : "memory");
    return v;
}
static inline void hs2_mmio_w(uint32_t a, uint32_t v) {
    __asm__ volatile ("st.di %0, [%1]" :: "r"(v), "r"(a) : "memory");
}
static inline uint8_t hs2_clean_get(uint32_t bid) {
    uint32_t v;
    __asm__ volatile ("ldb.di %0, [%1]" : "=r"(v) : "r"(HS2_CLEAN_FLAG_ADDR + bid) : "memory");
    return (uint8_t)v;
}
static inline void hs2_clean_set(uint32_t bid) {
    __asm__ volatile ("stb.di %0, [%1]" :: "r"(1u), "r"(HS2_CLEAN_FLAG_ADDR + bid) : "memory");
}
static inline uint32_t hs2_apex_pop(uint32_t fifo) {
    uint32_t r32_val;
    __asm__ volatile ("mov %0, r32" : "=r"(r32_val) :: "memory");
    if ((r32_val & (1u << fifo)) == 0u) return 0xFFFFu;
    register uint32_t r0 __asm__("r0") = fifo;
    __asm__ volatile (".short 0x382f, 0x0000" : "+r"(r0) :: "memory");
    return r0 & 0x3FFFFFFFu;
}

static void hs2_push_cqe_and_ring(uint16_t status, uint8_t raw_st, uint8_t tag, uint8_t gen) {
    volatile struct hs2_ring_hdr *hdr = (volatile struct hs2_ring_hdr *)HS2_RING_BASE;
    volatile struct hs2_cqe      *cq  = (volatile struct hs2_cqe *)(HS2_RING_BASE + 0x40u);
    uint32_t t = hdr->tail;
    volatile struct hs2_cqe *e = &cq[t & (HS2_RING_SIZE - 1u)];
    e->status = status;
    e->raw_st = raw_st;
    e->tag    = tag;
    e->gen    = gen;
    __asm__ volatile ("dsync" ::: "memory");
    hdr->tail = t + 1u;
    __asm__ volatile ("dsync" ::: "memory");
    if (hdr->doorbell_pending == 0u) {
        hdr->doorbell_pending = 1u;
        __asm__ volatile ("dsync" ::: "memory");
        uint8_t *m = (uint8_t *)HS2_IPC_ALLOC(1u);
        if (m) {
            *(uint16_t *)(m + 0) = 0u;
            m[2] = 0u; m[3] = 0u;
            m[4] = 0x5Au;
            m[5] = 0xA5u;
            m[6] = 0u;
            m[7] = 0xFFu; /* coalesced DRAM completion ring doorbell */
            HS2_IPC_SEND(294u, (uint32_t)m, 8u);
        } else {
            hdr->doorbell_pending = 0u;
        }
    }
}

/* Completion callback for HS2 class 0x18: correlates exact req_rec[0][0..1] (PBA) + plane across 256 slots,
 * decrements parent WL tag rem count, and pushes completion into lockless DRAM ring + doorbell! */
__attribute__((noinline, aligned(128)))
static void hs2_fast_write_done(uint8_t *st_info, uint32_t *req_rec) {
    uint32_t cb_ctx   = req_rec[2];
    if ((cb_ctx & 0xFFFF00FFu) == HS2_TRIM_CTX_MAGIC ||
        (cb_ctx & 0xFFFF00FFu) == HS2_ERASE_CTX_MAGIC) {
        uint32_t r16    = req_rec[0];
        uint8_t  raw_st = st_info[2];
        uint8_t  tag    = (uint8_t)((cb_ctx >> 8) & 0x7Fu);
        uint16_t bd_id  = *(uint16_t *)(r16 + 8u);
        if (bd_id != 0xFFFFu) HS2_FREE_BD_FN(bd_id);
        /* Stock HS2 dispatcher 0x829a/0x82a8 unregisters & frees req_id after callback returns! */
        HS2_DEC_OUTSTANDING();
        if (tag < HS2_MAX_TAGS) {
            volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
            if (raw_st != 0u && tst[tag].err_st == 0u) {
                tst[tag].err_st  = (uint16_t)(0xFF00u | raw_st);
                tst[tag].raw_err = raw_st;
            }
            if (tst[tag].rem > 0u) tst[tag].rem--;
            if (tst[tag].rem == 0u) {
                hs2_push_cqe_and_ring(tst[tag].err_st, tst[tag].raw_err, tag, tst[tag].gen);
            }
        }
        return;
    }
    uint32_t r16      = req_rec[0];
    uint32_t *desc    = (uint32_t *)r16;
    uint32_t req_id   = *(uint16_t *)st_info & 0x3FFu;
    uint8_t  raw_st   = st_info[2];
    volatile uint8_t  *req_tag = (volatile uint8_t  *)HS2_REQ_TAG_ADDR;
    volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;

    uint8_t tag = 0xFFu;
    uint8_t rt  = req_tag[req_id];
    if ((rt & 0x80u) != 0u) {
        tag = rt & 0x7Fu;
        req_tag[req_id] = 0u;
    } else {
        uint32_t done_pba = (desc[0] & 0xFFFFFFF0u) | (desc[1] & 3u);
        uint32_t pm       = (~(desc[2] >> 22)) & 0xFu;
        volatile uint32_t *pba_tbl = (volatile uint32_t *)HS2_SLOT_PBA_ADDR;
        volatile uint16_t *own_tbl = (volatile uint16_t *)HS2_SLOT_OWN_ADDR;
        if (pm != 0u && (pm & (pm - 1u)) == 0u) {
            uint32_t dpl     = ((pm & 0xCu) ? 2u : 0u) | ((pm & 0xAu) ? 1u : 0u);
            uint16_t want_hi = (uint16_t)(0x8000u | (dpl << 8));
            for (uint32_t s = 0u; s < HS2_MAX_SLOTS; s++) {
                uint16_t own = own_tbl[s];
                if ((own & 0xFF00u) == want_hi && pba_tbl[s] == done_pba) {
                    tag = (uint8_t)(own & 0x7Fu);
                    own_tbl[s] = 0u;
                    break;
                }
            }
        }
    }
    uint32_t early_freed = 0u;
    if (cb_ctx != 0x534C4334u && req_id >= 488u && req_id < 808u) {
        volatile struct hs2_early_ent *ent = (volatile struct hs2_early_ent *)(HS2_EARLY_TBL_ADDR + (req_id - 488u) * 40u);
        if (ent->magic == HS2_EARLY_MAGIC) {
            uint32_t st_e = ent->state;
            ent->state = 0u;
            ent->magic = 0u;
            if (st_e == 3u) early_freed = 1u;
        }
    }
    if (early_freed) {
        /* EM1 already returned all 16 Pool-1 BIDs at b17_7=1; free ONLY the 16 BDs! (0x90c8 frees req_id) */
        uint16_t *bd_arr = (uint16_t *)((uint8_t *)desc + 12u);
        for (uint32_t i = 0u; i < 16u; i++) {
            uint16_t bd = bd_arr[i];
            if (bd != 0xFFFFu) __asm__ volatile ("st.di %0, [%1]" :: "r"((uint32_t)bd), "r"(0xa305007cu) : "memory");
        }
    } else if (cb_ctx == 0x534C4334u) {
        /* Fast inline 16-BD + 16-BID free (~2 us vs 12.5 us stock 0x100a8!) */
        uint16_t *bd_arr = (uint16_t *)((uint8_t *)desc + 12u);
        for (uint32_t i = 0u; i < 16u; i++) {
            uint32_t bd = bd_arr[i];
            if (bd != 0xFFFFu) {
                uint32_t buf = hs2_mmio_r(0xa2300008u + bd * 20u) & 0xFFFFu;
                if (buf != 0xFFFFu) __asm__ volatile ("st.di %0, [%1]" :: "r"(buf), "r"(0xa3040000u) : "memory");
                __asm__ volatile ("st.di %0, [%1]" :: "r"(bd),  "r"(0xa305007cu) : "memory");
            }
        }
    } else {
        HS2_FREE_WR_DESC(r16, 1u, 0u); /* 0x90c8 frees req_id once after callback returns */
    }
    HS2_DEC_OUTSTANDING();
    if (tag < HS2_MAX_TAGS) {
        if (raw_st != 0u && tst[tag].err_st == 0u) {
            tst[tag].err_st  = (uint16_t)(0xFF00u | raw_st);
            tst[tag].raw_err = raw_st;
        }
        if (tst[tag].rem > 0u) tst[tag].rem--;
        if (tst[tag].rem == 0u) {
            hs2_push_cqe_and_ring(tst[tag].err_st, tst[tag].raw_err, tag, tst[tag].gen);
        }
    }
}

/* Atomic independent-block 4-plane multi-plane QLC wordline submitter (all 4 subpages = 256 KiB):
 * Pre-allocates ALL 4 REQs + 64 BDs + 64 Pool-1 buffers BEFORE sending a single IPC 1386 to EM1,
 * guaranteeing ZERO stranded partial 4-page chains and ZERO buffer/BD/REQ leaks under any load! */
static inline void hs2_free_buf(uint32_t buf_id) {
    __asm__ volatile ("st.di %0, [%1]" :: "r"(buf_id), "r"(0xa3040000u) : "memory");
}
static inline void hs2_free_bd(uint32_t bd_id) {
    __asm__ volatile ("st.di %0, [%1]" :: "r"(bd_id), "r"(0xa305007cu) : "memory");
}
static inline void hs2_free_req(uint32_t req_id) {
    __asm__ volatile ("st.di %0, [%1]" :: "r"(req_id), "r"(0xa30a007cu) : "memory");
}


static inline void hs2_free_pre_slot_bids(uint32_t pre_slot, uint32_t n_bids) {
    if (n_bids == 16u && pre_slot < 120u) {
        uint32_t base = HS2_PRE_BID_SRAM + (pre_slot << 5);
        for (uint32_t i = 0u; i < 8u; i++) {
            uint32_t w = hs2_mmio_r(base + (i << 2));
            uint16_t b0 = (uint16_t)(w & 0xFFFFu), b1 = (uint16_t)(w >> 16);
            if (b0 != 0xFFFFu) hs2_free_buf(b0);
            if (b1 != 0xFFFFu) hs2_free_buf(b1);
        }
        return;
    }
    volatile uint16_t *pb = (volatile uint16_t *)(HS2_PRE_BID_ADDR + (pre_slot << 7));
    for (uint32_t i = 0u; i < n_bids; i++) {
        uint16_t b = pb[i];
        if (b != 0xFFFFu) hs2_free_buf(b);
    }
}

__attribute__((noinline))
static uint16_t hs2_submit_mp4_wl(uint32_t die_id, uint32_t npg_base, const uint16_t sblks[4],
                                  uint32_t dram_256k, uint32_t qlc_ctx, uint8_t tag, uint32_t pre_slot,
                                  uint8_t *raw_out) {
    uint32_t t_a0;
    __asm__ volatile ("lr %0, [0x21]" : "=r"(t_a0) :: "memory");
    uint16_t reqs[4];
    uint16_t *bds  = HS2_SCRATCH_BDS;
    uint16_t *bufs = HS2_SCRATCH_BUFS;
    uint32_t n_reqs = 0u, n_bds = 0u, n_bufs = 0u;
    for (uint32_t k = 0u; k < 4u; k++) {
        uint32_t r = 0xFFFFu;
        for (uint32_t sp = 0u; sp < 256u && r == 0xFFFFu; sp++) r = HS2_ALLOC_REQ(0x14u);
        if (r == 0xFFFFu) {
            for (uint32_t i = 0u; i < n_reqs; i++) hs2_free_req(reqs[i]);
            if (pre_slot < 128u) hs2_free_pre_slot_bids(pre_slot, 64u);
            *raw_out = 0x02u;
            return 0xFFF9u;
        }
        reqs[n_reqs++] = (uint16_t)r;
    }
    for (uint32_t i = 0u; i < 64u; i++) {
        uint32_t bd = 0xFFFFu;
        for (uint32_t sp = 0u; sp < 256u && bd == 0xFFFFu; sp++) bd = HS2_ALLOC_BD(0x11u);
        if (bd == 0xFFFFu) {
            for (uint32_t j = 0u; j < n_bds; j++) hs2_free_bd(bds[j]);
            for (uint32_t j = 0u; j < n_reqs; j++) hs2_free_req(reqs[j]);
            if (pre_slot < 128u) hs2_free_pre_slot_bids(pre_slot, 64u);
            *raw_out = 0x03u;
            return 0xFFFAu;
        }
        bds[n_bds++] = (uint16_t)bd;
    }
    if (pre_slot < 128u) {
        ((volatile uint32_t *)BATCH_STATS_ADDR)[72]++;
        /* Zero-copy HS0 HostDMA -> Pool-0 Foggy handoff! Transpose logical (p,k,cw) -> BD (k,p,cw). */
        volatile uint16_t *pb = (volatile uint16_t *)(HS2_PRE_BID_ADDR + (pre_slot << 7));
        for (uint32_t k = 0u; k < 4u; k++) {
            for (uint32_t p = 0u; p < 4u; p++) {
                uint32_t dst_off = (k << 4) | (p << 2);
                uint32_t src_off = (p << 4) | (k << 2);
                bufs[dst_off + 0u] = pb[src_off + 0u];
                bufs[dst_off + 1u] = pb[src_off + 1u];
                bufs[dst_off + 2u] = pb[src_off + 2u];
                bufs[dst_off + 3u] = pb[src_off + 3u];
            }
        }
    } else {
        ((volatile uint32_t *)BATCH_STATS_ADDR)[73]++;
        for (uint32_t i = 0u; i < 64u; i++) {
            uint32_t buf = 0xFFFFu;
            for (uint32_t sp = 0u; sp < 256u; sp++) {
                uint32_t raw;
                __asm__ volatile ("ld.di %0, [%1]" : "=r"(raw) : "r"(0xa3040008u) : "memory");
                if (raw & 0x40000000u) { buf = raw & 0x7FFFu; break; }
            }
            if (buf == 0xFFFFu) {
                for (uint32_t j = 0u; j < n_bufs; j++) hs2_free_buf(bufs[j]);
                for (uint32_t j = 0u; j < n_bds; j++) hs2_free_bd(bds[j]);
                for (uint32_t j = 0u; j < n_reqs; j++) hs2_free_req(reqs[j]);
                *raw_out = 0x04u;
                return 0xFFFBu;
            }
            bufs[n_bufs++] = (uint16_t)buf;
        }
    }
    volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
    volatile uint8_t *req_tag = (volatile uint8_t *)HS2_REQ_TAG_ADDR;
    tst[tag].rem = 4u;
    uint32_t t_dma0;
    __asm__ volatile ("lr %0, [0x21]" : "=r"(t_dma0) :: "memory");
    ((volatile uint32_t *)BATCH_STATS_ADDR)[52] += (t_dma0 - t_a0);
    HS2_TAG_T0_ADDR[tag] = t_dma0;
    HS2_TAG_PASS_ADDR[tag] = (qlc_ctx == HS2_FOGGY_CTX_ADDR) ? 1u : 0u;
    uint32_t zero_src[2] = { 0u, 0u };
    HS2_ENC_DRAM_ADDR((uint32_t)zero_src, 0x42205000u);
    uint32_t src_base[2] = { 0u, 0u };
    if (pre_slot >= 128u) {
        HS2_ENC_DRAM_ADDR((uint32_t)src_base, dram_256k);
    }
    uint32_t dma_err = 0u;
    /* Write all 64 BDs + handle rare first-use metadata scrubs before direct APEX burst */
    for (uint32_t idx = 0u; idx < 64u; idx++) {
        uint32_t bd_id  = bds[idx];
        uint32_t buf_id = bufs[idx];
        if (buf_id >= 3072u || hs2_clean_get(buf_id) == 0u) {
            uint32_t meta_dst0 = (buf_id << 16) | 0x1000u;
            if (HS2_HW_DMA(meta_dst0, 0u, 0u, zero_src[0], zero_src[1], 1u, 0x300u, 0u, 0u) != 0x0Bu) {
                dma_err = 1u;
            } else if (buf_id < 3072u) {
                hs2_clean_set(buf_id);
            }
        }
        uint32_t bd_mmio = 0xa2300000u + bd_id * 20u;
        __asm__ volatile (
            "st.di %0, [%5]\n\t"
            "st.di %1, [%5, 4]\n\t"
            "st.di %2, [%5, 8]\n\t"
            "st.di %3, [%5, 12]\n\t"
            "st.di %4, [%5, 16]\n\t"
            :
            : "r"(0u), "r"(0x10600000u), "r"(buf_id), "r"(0x20u), "r"(buf_id), "r"(bd_mmio)
            : "memory"
        );
    }
    if (pre_slot >= 128u && !dma_err) {
        uint32_t apex_ok = 0u;
        if ((((volatile uint32_t *)BATCH_STATS_ADDR)[75] & 4u) == 0u) {
            for (uint32_t sp = 0u; sp < 1024u && *(volatile uint32_t *)0x800082e8u != 0xFFu; sp++) {
                __asm__ volatile ("nop" ::: "memory");
            }
            HS2_IRQ_DIS();
            if (*(volatile uint32_t *)0x800082e8u == 0xFFu) {
                uint32_t sh = *(volatile uint32_t *)0x8000d3fcu & ~2u;
                *(volatile uint32_t *)0x8000d3fcu = sh;
                __asm__ volatile ("st.di %0, [%1]" :: "r"(sh), "r"(0xa003203cu) : "memory");
                __asm__ volatile ("dsync" ::: "memory");
                apex_ok = 1u;
            }
            HS2_IRQ_EN();
        }
        if (apex_ok) {
            uint32_t *tx_desc = *(uint32_t * volatile *)0x80008bc4u;
            volatile uint32_t *rx_st = (volatile uint32_t *)0x80008bdcu;
            uint32_t s1_lo = ((src_base[1] & 0x1Fu) << 12) | 0x00060000u;
            uint32_t s1_hi = ((src_base[1] & 0x20u) << 13) | 4096u;
            uint32_t pushed = 0u, popped = 0u, rcnt = 0u, guard = 0u;
            while ((pushed < 64u || popped < 64u) && guard < 4000000u) {
                if (pushed < 64u && (pushed - popped) < 12u) {
                    uint32_t k = pushed >> 4;
                    uint32_t p = (pushed >> 2) & 3u;
                    uint32_t cw = pushed & 3u;
                    uint32_t src0 = src_base[0] + (p << 16) + (k << 14) + (cw << 12);
                    tx_desc[0] = (uint32_t)bufs[pushed] << 16;
                    tx_desc[1] = 0u;
                    tx_desc[2] = src0 << 12;
                    tx_desc[3] = (src0 >> 20) | s1_lo | ((pushed & 0xFu) << 22);
                    tx_desc[4] = s1_hi;
                    if (HS2_FIFO_PUSH(0x80008bbcu, 0u) != 0u) pushed++;
                }
                if (popped < pushed) {
                    if (HS2_FIFO_POP(0x80008c34u, (uint32_t)&rcnt) != 0u) {
                        if ((rx_st[0] & 0x0FE00000u) != 0u || (((volatile uint8_t *)rx_st)[23] & 8u) != 0u) {
                            dma_err = 1u;
                        }
                        popped++;
                    }
                }
                guard++;
            }
            if (popped < 64u) dma_err = 1u;
            HS2_IRQ_DIS();
            HS2_FIFO_IRQ_EN(1u, 0u);
            HS2_IRQ_EN();
        } else {
            for (uint32_t idx = 0u; idx < 64u; idx++) {
                uint32_t k = idx >> 4, p = (idx >> 2) & 3u, cw = idx & 3u;
                uint32_t src0 = src_base[0] + (p << 16) + (k << 14) + (cw << 12);
                if (HS2_HW_DMA((uint32_t)bufs[idx] << 16, 0u, 0u, src0, src_base[1], 1u, 4096u, 0u, 0u) != 0x0Bu) dma_err = 1u;
            }
        }
    }
    __asm__ volatile ("dsync" ::: "memory");
    uint32_t t_dma1;
    __asm__ volatile ("lr %0, [0x21]" : "=r"(t_dma1) :: "memory");
    ((volatile uint32_t *)BATCH_STATS_ADDR)[50] += (t_dma1 - t_dma0);
    ((volatile uint32_t *)BATCH_STATS_ADDR)[51] += 4u;
    if (dma_err) {
        for (uint32_t j = 0u; j < 64u; j++) { hs2_free_buf(bufs[j]); hs2_free_bd(bds[j]); }
        for (uint32_t j = 0u; j < 4u; j++) hs2_free_req(reqs[j]);
        tst[tag].rem = 0u;
        *raw_out = 0x0Du;
        return 0xFFFDu;
    }
    uint32_t t_build = 0u, t_ipc = 0u;
    uint32_t desc[16]; /* 64 B on 1-cycle HS2 DCCM stack! */
    uint32_t interior = ((npg_base >= 16u && npg_base < 1396u) ||
                         (npg_base >= 1416u && npg_base < 2800u)) ? 1u : 0u;
    uint32_t d0_base = 0u, d1_base = 0u;
    for (uint32_t k = 0u; k < 4u; k++) {
        uint32_t ts0;
        __asm__ volatile ("lr %0, [0x21]" : "=r"(ts0) :: "memory");
        uint32_t req_id = reqs[k];
        if (!interior || k == 0u) {
            for (uint32_t i = 0u; i < 16u; i++) desc[i] = 0u;
            uint32_t pba[2];
            pba[0] = ((die_id & 0xFFu) << 26) | (((uint32_t)sblks[0] << 16) & 0x03FF0000u) |
                     (((npg_base + k) << 4) & 0xFFF0u);
            pba[1] = (die_id & 0xFFu) >> 6;
            HS2_BUILD_DESC((uint32_t)desc, (uint32_t)pba, qlc_ctx, 0u, 1u, 1u);
            desc[2]  &= ~0x03C00000u;
            desc[11]  = (desc[11] & 0xC0000000u) |
                        ((uint32_t)(sblks[1] & 0x3FFu)) |
                        ((uint32_t)(sblks[2] & 0x3FFu) << 10) |
                        ((uint32_t)(sblks[3] & 0x3FFu) << 20);
            d0_base = desc[0];
            d1_base = (desc[1] & 0xFF000FFFu) | (2u << 22);
            desc[1] = d1_base | ((req_id & 0x3FFu) << 12);
            d1_base &= ~0x00000180u;
        } else {
            desc[0] = d0_base + (k << 4);
            desc[1] = d1_base | (k << 7) | ((req_id & 0x3FFu) << 12);
        }
        uint16_t *bd_arr = (uint16_t *)((uint8_t *)desc + 0x0Cu);
        const uint32_t *bd32 = (const uint32_t *)&bds[k << 4];
        uint32_t *da32 = (uint32_t *)bd_arr;
        for (uint32_t i = 0u; i < 8u; i++) da32[i] = bd32[i];
        if (HS2_EARLY_CTRL_ADDR[0] != 0u && req_id >= 488u && req_id < 808u) {
            volatile struct hs2_early_ent *ent = (volatile struct hs2_early_ent *)(HS2_EARLY_TBL_ADDR + (req_id - 488u) * 40u);
            const uint32_t *bf32 = (const uint32_t *)&bufs[k << 4];
            volatile uint32_t *eb32 = (volatile uint32_t *)ent->bufs;
            for (uint32_t i = 0u; i < 8u; i++) eb32[i] = bf32[i];
            ent->magic = HS2_EARLY_MAGIC;
            ent->state = 1u;
        }
        req_tag[req_id & 0x3FFu] = (uint8_t)(0x80u | tag);
        __asm__ volatile ("dsync" ::: "memory");
        HS2_REG_REQ(req_id & 0x3FFu, (uint32_t)desc, HS2_CB_CLASS, 0u);
        uint32_t ti0;
        __asm__ volatile ("lr %0, [0x21]" : "=r"(ti0) :: "memory");
        t_build += (ti0 - ts0);
        HS2_SEND_IPC(0x56au, (uint32_t)desc, 0x34u);
        HS2_INC_OUTSTANDING();
        uint32_t ti1;
        __asm__ volatile ("lr %0, [0x21]" : "=r"(ti1) :: "memory");
        t_ipc += (ti1 - ti0);
    }
    ((volatile uint32_t *)BATCH_STATS_ADDR)[53] += t_build;
    ((volatile uint32_t *)BATCH_STATS_ADDR)[55] += t_ipc;
    return 0u;
}

/* Atomic 4-plane SLC program (64 KiB = 4 planes x 16 KiB, 1 req_id, 16 BDs, 16 buffers):
 * Stock 0x11f40 builder flags (r3=0 multi-plane, r4=0 SLC, r5=1) with explicit per-plane sblks[4] & 16 BDs!
 * Supports: (a) pre_slot < 128 zero-copy Pool-0 BIDs, (b) dram_64k != 0 APEX burst copy, (c) dram_64k == 0 zero-copy Pool-1 bench. */
__attribute__((noinline))
static uint16_t hs2_submit_mp4_slc(uint32_t die_id, uint32_t npg, const uint16_t sblks[4],
                                   uint32_t dram_64k, uint8_t tag, uint32_t pre_slot,
                                   uint8_t *raw_out) {
    uint32_t req_id = 0xFFFFu;
    for (uint32_t sp = 0u; sp < 256u && req_id == 0xFFFFu; sp++) req_id = hs2_apex_pop(0x14u);
    if (req_id == 0xFFFFu) {
        if (pre_slot < 120u) hs2_free_pre_slot_bids(pre_slot, 16u);
        *raw_out = 0x02u;
        return 0xFFF9u;
    }
    uint16_t bds[16];  /* 32 B on 1-cycle HS2 DCCM stack! */
    uint16_t bufs[16]; /* 32 B on 1-cycle HS2 DCCM stack! */
    uint32_t n_bds = 0u, n_bufs = 0u;
    for (uint32_t i = 0u; i < 16u; i++) {
        uint32_t bd = 0xFFFFu;
        for (uint32_t sp = 0u; sp < 256u && bd == 0xFFFFu; sp++) bd = hs2_apex_pop(0x11u);
        if (bd == 0xFFFFu) {
            for (uint32_t j = 0u; j < n_bds; j++) hs2_free_bd(bds[j]);
            hs2_free_req(req_id);
            if (pre_slot < 120u) hs2_free_pre_slot_bids(pre_slot, 16u);
            *raw_out = 0x03u;
            return 0xFFFAu;
        }
        bds[n_bds++] = (uint16_t)bd;
    }
    if (pre_slot < 120u) {
        uint32_t base = HS2_PRE_BID_SRAM + (pre_slot << 5);
        uint32_t *b32 = (uint32_t *)bufs;
        for (uint32_t i = 0u; i < 8u; i++) b32[i] = hs2_mmio_r(base + (i << 2));
    } else {
        for (uint32_t i = 0u; i < 16u; i++) {
            uint32_t buf = 0xFFFFu;
            for (uint32_t sp = 0u; sp < 256u; sp++) {
                uint32_t raw;
                __asm__ volatile ("ld.di %0, [%1]" : "=r"(raw) : "r"(0xa3040008u) : "memory");
                if (raw & 0x40000000u) { buf = raw & 0x7FFFu; break; }
            }
            if (buf == 0xFFFFu) {
                for (uint32_t j = 0u; j < n_bufs; j++) hs2_free_buf(bufs[j]);
                for (uint32_t j = 0u; j < n_bds; j++) hs2_free_bd(bds[j]);
                hs2_free_req(req_id);
                *raw_out = 0x04u;
                return 0xFFFBu;
            }
            bufs[n_bufs++] = (uint16_t)buf;
        }
    }
    volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
    volatile uint8_t *req_tag = (volatile uint8_t *)HS2_REQ_TAG_ADDR;
    tst[tag].rem = 1u;
    /* zero uncached LPDDR4 profiling RMWs on hot 4-plane SLC path */
    uint32_t zero_src[2] = { 0u, 0u };
    uint32_t zero_enc = 0u;
    uint32_t dma_err = 0u;
    for (uint32_t idx = 0u; idx < 16u; idx++) {
        uint32_t bd_id  = bds[idx];
        uint32_t buf_id = bufs[idx];
        if (buf_id >= 3072u || hs2_clean_get(buf_id) == 0u) {
            if (!zero_enc) { HS2_ENC_DRAM_ADDR((uint32_t)zero_src, 0x42205000u); zero_enc = 1u; }
            uint32_t meta_dst0 = (buf_id << 16) | 0x1000u;
            if (HS2_HW_DMA(meta_dst0, 0u, 0u, zero_src[0], zero_src[1], 1u, 0x300u, 0u, 0u) != 0x0Bu) {
                dma_err = 1u;
            } else if (buf_id < 3072u) {
                hs2_clean_set(buf_id);
            }
        }
        uint32_t bd_mmio = 0xa2300000u + bd_id * 20u;
        __asm__ volatile (
            "st.di %0, [%5]\n\t"
            "st.di %1, [%5, 4]\n\t"
            "st.di %2, [%5, 8]\n\t"
            "st.di %3, [%5, 12]\n\t"
            "st.di %4, [%5, 16]\n\t"
            :
            : "r"(0u), "r"(0x10600000u), "r"(buf_id), "r"(0x20u), "r"(buf_id), "r"(bd_mmio)
            : "memory"
        );
    }
    if (pre_slot >= 120u && dram_64k != 0u && !dma_err) {
        uint32_t src_base[2] = { 0u, 0u };
        HS2_ENC_DRAM_ADDR((uint32_t)src_base, dram_64k);
        uint32_t apex_ok = 0u;
        if ((((volatile uint32_t *)BATCH_STATS_ADDR)[75] & 4u) == 0u) {
            for (uint32_t sp = 0u; sp < 1024u && *(volatile uint32_t *)0x800082e8u != 0xFFu; sp++) {
                __asm__ volatile ("nop" ::: "memory");
            }
            HS2_IRQ_DIS();
            if (*(volatile uint32_t *)0x800082e8u == 0xFFu) {
                uint32_t sh = *(volatile uint32_t *)0x8000d3fcu & ~2u;
                *(volatile uint32_t *)0x8000d3fcu = sh;
                __asm__ volatile ("st.di %0, [%1]" :: "r"(sh), "r"(0xa003203cu) : "memory");
                __asm__ volatile ("dsync" ::: "memory");
                apex_ok = 1u;
            }
            HS2_IRQ_EN();
        }
        if (apex_ok) {
            uint32_t *tx_desc = *(uint32_t * volatile *)0x80008bc4u;
            volatile uint32_t *rx_st = (volatile uint32_t *)0x80008bdcu;
            uint32_t s1_lo = ((src_base[1] & 0x1Fu) << 12) | 0x00060000u;
            uint32_t s1_hi = ((src_base[1] & 0x20u) << 13) | 4096u;
            uint32_t pushed = 0u, popped = 0u, rcnt = 0u, guard = 0u;
            while ((pushed < 16u || popped < 16u) && guard < 4000000u) {
                if (pushed < 16u && (pushed - popped) < 12u) {
                    uint32_t src0 = src_base[0] + (pushed << 12);
                    tx_desc[0] = (uint32_t)bufs[pushed] << 16;
                    tx_desc[1] = 0u;
                    tx_desc[2] = src0 << 12;
                    tx_desc[3] = (src0 >> 20) | s1_lo | ((pushed & 0xFu) << 22);
                    tx_desc[4] = s1_hi;
                    if (HS2_FIFO_PUSH(0x80008bbcu, 0u) != 0u) pushed++;
                }
                if (popped < pushed) {
                    if (HS2_FIFO_POP(0x80008c34u, (uint32_t)&rcnt) != 0u) {
                        if ((rx_st[0] & 0x0FE00000u) != 0u || (((volatile uint8_t *)rx_st)[23] & 8u) != 0u) {
                            dma_err = 1u;
                        }
                        popped++;
                    }
                }
                guard++;
            }
            if (popped < 16u) dma_err = 1u;
            HS2_IRQ_DIS();
            HS2_FIFO_IRQ_EN(1u, 0u);
            HS2_IRQ_EN();
        } else {
            for (uint32_t idx = 0u; idx < 16u; idx++) {
                uint32_t src0 = src_base[0] + (idx << 12);
                if (HS2_HW_DMA((uint32_t)bufs[idx] << 16, 0u, 0u, src0, src_base[1], 1u, 4096u, 0u, 0u) != 0x0Bu) dma_err = 1u;
            }
        }
    }
    if (dma_err) {
        for (uint32_t j = 0u; j < 16u; j++) { hs2_free_buf(bufs[j]); hs2_free_bd(bds[j]); }
        hs2_free_req(req_id);
        tst[tag].rem = 0u;
        *raw_out = 0x0Du;
        return 0xFFFDu;
    }
    /* Direct inline 4-plane SLC descriptor into SRAM sdesc (0x10042d40 + req_id*64) & srec (0x1004f760 + req_id*12)! */
    uint32_t *sdesc = (uint32_t *)(0x10042d40u + ((req_id & 0x3FFu) << 6));
    sdesc[0] = ((die_id & 0xFFu) << 26) | (((uint32_t)sblks[0] & 0x3FFu) << 16) | ((npg & 0xFFFu) << 4);
    sdesc[1] = 0x2C800000u | ((req_id & 0x3FFu) << 12) | ((die_id >> 6) & 3u);
    sdesc[2] = 0x50010000u;
    const uint32_t *bd32 = (const uint32_t *)bds;
    for (uint32_t i = 0u; i < 8u; i++) sdesc[3u + i] = bd32[i];
    sdesc[11] = ((uint32_t)sblks[1] & 0x3FFu) |
                (((uint32_t)sblks[2] & 0x3FFu) << 10) |
                (((uint32_t)sblks[3] & 0x3FFu) << 20);
    sdesc[12] = 0u;
    req_tag[req_id & 0x3FFu] = (uint8_t)(0x80u | tag);
    uint32_t *srec = (uint32_t *)(0x1004f760u + (req_id & 0x3FFu) * 12u);
    srec[2] = 0x534C4334u;
    *(uint8_t *)(srec + 1) = (uint8_t)HS2_CB_CLASS;
    srec[0] = (uint32_t)sdesc;
    __asm__ volatile ("dsync" ::: "memory");
    HS2_SEND_IPC(0x56au, (uint32_t)sdesc, 0x34u);
    HS2_INC_OUTSTANDING();
    return 0u;
}

__attribute__((noinline))
static uint32_t hs2_submit_fast_erase_mp4(uint32_t ch, uint32_t ce, uint32_t lun, uint32_t sblk,
                                          uint32_t is_qlc, uint8_t tag, uint8_t gen) {
    volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
    uint32_t die_id = HS2_GET_DIE_ID(ch | (ce << 8) | (lun << 16));
    for (uint32_t pl = 0u; pl < 4u; pl++) {
        if (HS2_CHECK_BLK(die_id & 0xFFFFu, (sblk << 2) + pl) != 0u) {
            hs2_push_cqe_and_ring(0xFFFCu, 0xFEu, tag, gen);
            return 1u;
        }
    }
    uint32_t res[2];
    if (!HS2_ERASE_ALLOC((uint32_t)res)) {
        hs2_push_cqe_and_ring(0xFFF9u, 0xFDu, tag, gen);
        return 1u;
    }
    uint32_t pba[2];
    pba[0] = ((die_id & 0xFFu) << 26) | ((sblk << 16) & 0x03FF0000u);
    pba[1] = (die_id & 0xFFu) >> 6;
    uint32_t *emsg = HS2_SCRATCH_EMSG;
    HS2_BUILD_ERASE((uint32_t)emsg, (uint32_t)pba, (uint32_t)res, 0u, is_qlc, 0x16u, 0u, 0u);
    tst[tag].gen     = gen;
    tst[tag].rem     = 1u;
    tst[tag].err_st  = 0u;
    tst[tag].raw_err = 0u;
    HS2_REG_REQ(res[1], (uint32_t)&emsg[1], HS2_CB_CLASS, HS2_ERASE_CTX_MAGIC | ((uint32_t)tag << 8));
    HS2_SEND_IPC(1392u, (uint32_t)emsg, 0x80u);
    HS2_INC_OUTSTANDING();
    return 1u;
}

__attribute__((noinline))
static uint32_t hs2_submit_fast_erase(uint32_t ch, uint32_t ce, uint32_t lun, uint32_t blk,
                                      uint32_t is_qlc, uint8_t tag, uint8_t gen) {
    volatile struct hs2_ring_hdr *hdr = (volatile struct hs2_ring_hdr *)HS2_RING_BASE;
    volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
    hdr->rx_cnt++;
    uint32_t die_id = HS2_GET_DIE_ID(ch | (ce << 8) | (lun << 16));
    if (HS2_CHECK_BLK(die_id & 0xFFFFu, blk) != 0u) {
        hs2_push_cqe_and_ring(0xFFFCu, 0xFEu, tag, gen);
        return 1u;
    }
    uint32_t res[2];
    if (!HS2_ERASE_ALLOC((uint32_t)res)) {
        hs2_push_cqe_and_ring(0xFFF9u, 0xFDu, tag, gen);
        return 1u;
    }
    uint32_t planes = HS2_GET_PLANES();
    uint32_t sblk   = blk / planes;
    uint32_t pl     = blk % planes;
    uint32_t pba[2];
    pba[0] = ((die_id & 0xFFu) << 26) | ((sblk << 16) & 0x03FF0000u) | ((pl << 2) & 0x0Cu);
    pba[1] = (die_id & 0xFFu) >> 6;
    uint32_t excl = ~((~0u << planes) | (1u << pl));
    uint32_t *emsg = HS2_SCRATCH_EMSG;
    HS2_BUILD_ERASE((uint32_t)emsg, (uint32_t)pba, (uint32_t)res, excl, is_qlc, 0x16u, 0u, 0u);
    tst[tag].gen     = gen;
    tst[tag].rem     = 1u;
    tst[tag].err_st  = 0u;
    tst[tag].raw_err = 0u;
    HS2_REG_REQ(res[1], (uint32_t)&emsg[1], HS2_CB_CLASS, HS2_ERASE_CTX_MAGIC | ((uint32_t)tag << 8));
    HS2_SEND_IPC(1392u, (uint32_t)emsg, 0x80u);
    HS2_INC_OUTSTANDING();
    return 1u;
}
/* Aligned past 128-byte entry/unhook prefix so 0xFE IC_IVIC never re-caches fast body.
 * Supports:
 *   msg[5] == 0xA5: single 16 KiB SLC page write (0x11f90)
 *   msg[5] == 0xA6: atomic 4-page (64 KiB) N48R QLC wordline FINE/EDGE write (bit18=0)
 *   msg[5] == 0xA7: atomic 4-page (64 KiB) N48R QLC wordline FOGGY pass-1 write (bit18=1) */
__attribute__((noinline, aligned(128)))
static uint32_t hs2_fast_write_body(uint8_t *msg) {
    *(volatile uint32_t *)HS2_CB_SLOT_ADDR = (uint32_t)hs2_fast_write_done;
    volatile struct hs2_ring_hdr *hdr = (volatile struct hs2_ring_hdr *)HS2_RING_BASE;

    uint8_t  magic    = msg[5];
    uint8_t  tag      = msg[6] & 0x7Fu;
    uint8_t  gen      = msg[7];
    if (magic == 0xAFu) {
        /* Drain lockless SRAM HS2_BATCH_RING_BASE (zero per-op RTOS IPC 776 overhead!) */
        volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
        uint32_t br = HS2_BATCH_RING_BASE;
        for (;;) {
            uint32_t head = hs2_mmio_r(br + 0u);
            uint32_t tail = hs2_mmio_r(br + 4u);
            while (head != tail) {
                uint32_t ent = br + 64u + (head & HS2_BATCH_RING_MASK) * 20u;
                uint32_t w0 = hs2_mmio_r(ent + 0u);
                uint32_t w1 = hs2_mmio_r(ent + 4u);
                uint32_t w2 = hs2_mmio_r(ent + 8u);
                uint32_t w3 = hs2_mmio_r(ent + 12u);
                uint32_t w4 = hs2_mmio_r(ent + 16u);
                head++;
                hs2_mmio_w(br + 0u, head);
                uint8_t  bm  = (uint8_t)(w0 & 0xFFu);
                uint8_t  bt  = (uint8_t)((w0 >> 8) & 0x7Fu);
                uint8_t  bg  = (uint8_t)((w0 >> 16) & 0xFFu);
                uint32_t bps = (w0 >> 24) & 0xFFu;
                uint32_t bc  = w1 & 7u;
                uint32_t bce = (w1 >> 4) & 7u;
                uint32_t blu = (w1 >> 8) & 3u;
                uint32_t bpg = (w1 >> 16) & 0xFFFFu;
                uint16_t sblks[4] = {
                    (uint16_t)(w2 & 0xFFFFu), (uint16_t)(w2 >> 16),
                    (uint16_t)(w3 & 0xFFFFu), (uint16_t)(w3 >> 16)
                };
                if (bm == 0xAEu) {
                    hs2_submit_fast_erase_mp4(bc, bce, blu, sblks[0], bpg ? 1u : 0u, bt, bg);
                } else if (bm == 0xADu) {
                    tst[bt].gen     = bg;
                    tst[bt].rem     = 0u;
                    tst[bt].raw_err = 0u;
                    tst[bt].err_st  = 0u;
                    uint32_t die_id = (blu << 6) | (bce << 3) | bc;
                    uint8_t  raw_err = 0u;
                    uint16_t err_st = hs2_submit_mp4_slc(die_id, bpg, sblks, w4, bt, bps, &raw_err);
                    if (err_st != 0u) hs2_push_cqe_and_ring(err_st, raw_err, bt, bg);
                }
            }
            hs2_mmio_w(br + 8u, 0u);
            __asm__ volatile ("dsync" ::: "memory");
            if (hs2_mmio_r(br + 0u) == hs2_mmio_r(br + 4u)) break;
            hs2_mmio_w(br + 8u, 1u);
        }
        return 1u;
    }
    uint16_t *p       = (uint16_t *)(msg + 8);
    uint32_t ch       = p[0] & 0xFFu;
    uint32_t ce       = p[1] & 0xFFu;
    uint32_t lun      = p[2] & 0xFFu;
    if (magic == 0xABu) {
        return hs2_submit_fast_erase(ch, ce, lun, p[3], p[4] ? 1u : 0u, tag, gen);
    }
    if (magic == 0xAEu) {
        hdr->rx_cnt++;
        return hs2_submit_fast_erase_mp4(ch, ce, lun, p[3], p[4] ? 1u : 0u, tag, gen);
    }
    if (magic == 0xACu) {
        hdr->rx_cnt++; __asm__ volatile ("dsync" ::: "memory");
        uint32_t *emsg = HS2_SCRATCH_EMSG;
        for (uint32_t c = 0u; c < 8u; c++) {
            for (uint32_t i = 0u; i < 32u; i++) emsg[i] = 0u;
            emsg[0] = (c & 7u) << 28;
            emsg[1] = c;
            emsg[2] = 0x2c800220u; /* EM1 0x6a74 -> opcode 4 -> 0x6b48 -> jl 0x20faa914 */
            HS2_SEND_IPC(1392u, (uint32_t)emsg, 0x80u);
        }
        return 1u;
    }
    uint32_t dram_buf = *(uint32_t *)(msg + 24);
    uint32_t is_mp4   = (magic == 0xA8u || magic == 0xA9u) ? 1u : 0u;
    uint32_t is_qlc   = (is_mp4 || magic == 0xA6u || magic == 0xA7u) ? 1u : 0u;
    uint32_t npages   = is_qlc ? 4u : 1u;
    uint32_t nplanes  = is_mp4 ? 4u : 1u;
    uint32_t qlc_ctx  = (magic == 0xA7u || magic == 0xA9u) ? HS2_FOGGY_CTX_ADDR : HS2_FINE_CTX_ADDR;
    *(volatile uint32_t *)HS2_CTX_ZERO_ADDR = 0u;
    *(volatile uint32_t *)(HS2_FINE_CTX_ADDR + 0x68u)  = HS2_CTX_ZERO_ADDR;
    *(volatile uint32_t *)(HS2_FOGGY_CTX_ADDR + 0x68u) = HS2_CTX_ZERO_ADDR;

    volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
    tst[tag].gen     = gen;
    tst[tag].rem     = 0u;
    tst[tag].raw_err = 0u;
    tst[tag].err_st  = 0u;

    uint32_t die_id = HS2_GET_DIE_ID(ch | (ce << 8) | (lun << 16));
    if (magic == 0xAAu) {
        static const uint8_t sp_cnt[4]  = { 4u, 4u, 3u, 4u };
        static const uint8_t sp_base[4] = { 0u, 4u, 8u, 11u };
        static const uint8_t sp_reg[15] = {
            0x0u, 0x3u, 0x5u, 0xAu,
            0x2u, 0x6u, 0x8u, 0xCu,
            0x1u, 0x7u, 0xDu,
            0x4u, 0x9u, 0xBu, 0xEu
        };
        hdr->rx_cnt++; __asm__ volatile ("dsync" ::: "memory");
        uint32_t wlg      = p[3] & 7u;
        uint32_t subpage  = p[4] & 3u;
        int32_t  a_off    = (int32_t)(int16_t)p[5];
        int32_t  slope_x2 = (int32_t)(int16_t)p[6];
        uint32_t n_regs   = sp_cnt[subpage];
        uint16_t bd_used = 0u, bd_other = 0u;
        HS2_GET_BD_USED((uint32_t)&bd_used, (uint32_t)&bd_other);
        uint16_t rej = 0u;
        if ((HS2_GET_REQ_USED(1u) + n_regs) > 304u)       rej = 0xFFF9u;
        else if (((uint32_t)bd_used + n_regs) > 0x1800u)  rej = 0xFFFAu;
        if (rej != 0u) {
            hs2_push_cqe_and_ring(rej, 0xFDu, tag, gen);
            return 1u;
        }
        uint32_t accepted = 0u;
        uint32_t base_off = (die_id & 0xFFu) * 120u + wlg * 15u;
        uint32_t ctx_val  = HS2_TRIM_CTX_MAGIC | ((uint32_t)tag << 8);
        tst[tag].rem = (uint8_t)n_regs;
        for (uint32_t i = 0u; i < n_regs; i++) {
            uint32_t db_idx   = (uint32_t)sp_base[subpage] + i;
            uint32_t reg_off  = (uint32_t)sp_reg[db_idx];
            int32_t  base_v   = (int32_t)*(volatile uint8_t *)(HS2_TRIM_DB_ADDR + base_off + db_idx);
            int32_t  lv       = (int32_t)reg_off + 1;
            int32_t  delta    = a_off + ((slope_x2 * (lv - 8)) / 2);
            uint32_t val      = (uint32_t)(base_v + delta) & 0xFFu;
            uint32_t t_addr   = 0x40u + (wlg << 4) + reg_off;
            uint32_t rc       = HS2_SET_TRIM(die_id & 0xFFFFu, t_addr, val, HS2_CB_CLASS, ctx_val, 0u);
            if (rc == 0x60011000u) {
                accepted++;
                HS2_INC_OUTSTANDING();
            } else {
                tst[tag].rem = (uint8_t)(tst[tag].rem - (n_regs - i));
                if (tst[tag].err_st == 0u) {
                    tst[tag].err_st  = 0xFFFDu;
                    tst[tag].raw_err = (uint8_t)(rc & 0xFFu);
                }
                break;
            }
        }
        if (accepted == 0u) {
            hs2_push_cqe_and_ring(tst[tag].err_st ? tst[tag].err_st : 0xFFFDu, tst[tag].raw_err, tag, gen);
        }
        return 1u;
    }
    if (magic == 0xADu) {
        uint32_t pre_slot = (p[0] & 0x8000u) ? ((uint32_t)(p[0] >> 8) & 0x7Fu) : 0xFFu;
        uint16_t sblks[4] = { p[4], p[5], p[6], p[7] };
        uint32_t npg      = p[3];
        uint16_t bd_used = 0u, bd_other = 0u;
        HS2_GET_BD_USED((uint32_t)&bd_used, (uint32_t)&bd_other);
        uint32_t need_cw = 16u;
        uint16_t rej = 0u;
        if ((HS2_GET_REQ_USED(1u) + 1u) > 319u)             rej = 0xFFF9u;
        else if (((uint32_t)bd_used + need_cw) > 0x1800u)   rej = 0xFFFAu;
        else if (pre_slot >= 128u) {
            uint32_t hw_p1_reg, u01, u23, u45, u67, tot_reg;
            __asm__ volatile ("ld.di %0, [%1]" : "=r"(hw_p1_reg) : "r"(0xa304000cu) : "memory");
            __asm__ volatile ("ld.di %0, [%1]" : "=r"(u01)       : "r"(0xa3040010u) : "memory");
            __asm__ volatile ("ld.di %0, [%1]" : "=r"(u23)       : "r"(0xa3040040u) : "memory");
            __asm__ volatile ("ld.di %0, [%1]" : "=r"(u45)       : "r"(0xa3040044u) : "memory");
            __asm__ volatile ("ld.di %0, [%1]" : "=r"(u67)       : "r"(0xa3040048u) : "memory");
            __asm__ volatile ("ld.di %0, [%1]" : "=r"(tot_reg)   : "r"(0xa3040028u) : "memory");
            uint32_t hw_p1_max = (hw_p1_reg >> 15) & 0x7FFFu;
            if (hw_p1_max < 64u) hw_p1_max = 256u;
            uint32_t p1_used = (u01 >> 15) & 0x7FFFu;
            uint32_t all_used = (u01 & 0x7FFFu) + p1_used +
                (u23 & 0x1FFFu) + ((u23 >> 16) & 0x1FFFu) +
                (u45 & 0x1FFFu) + ((u45 >> 16) & 0x1FFFu) +
                (u67 & 0x1FFFu) + ((u67 >> 16) & 0x1FFFu);
            uint32_t tot_max = tot_reg & 0xFFFFu;
            if ((p1_used + need_cw) > (hw_p1_max - 32u)) rej = 0xFFFBu;
            else if (tot_max > 128u && (all_used + need_cw + 32u) > tot_max) rej = 0xFFFCu;
        }
        if (rej != 0u) {
            if (pre_slot < 128u) hs2_free_pre_slot_bids(pre_slot, 16u);
            hdr->rx_cnt++; __asm__ volatile ("dsync" ::: "memory");
            hs2_push_cqe_and_ring(rej, 0xFDu, tag, gen);
            return 1u;
        }
        uint8_t raw_err = 0u;
        uint16_t err_st = hs2_submit_mp4_slc(die_id, npg, sblks, dram_buf, tag, pre_slot, &raw_err);
        hdr->rx_cnt++; __asm__ volatile ("dsync" ::: "memory");
        if (err_st != 0u) {
            hs2_push_cqe_and_ring(err_st, raw_err, tag, gen);
        }
        return 1u;
    }
    if (is_mp4) {
        uint32_t pre_slot = (p[0] & 0x8000u) ? ((uint32_t)(p[0] >> 8) & 0x7Fu) : 0xFFu;
        uint16_t sblks[4] = { p[4], p[5], p[6], p[7] };
        uint32_t npg_base = p[3];
        uint16_t bd_used = 0u, bd_other = 0u;
        HS2_GET_BD_USED((uint32_t)&bd_used, (uint32_t)&bd_other);
        uint32_t need_cw = npages * nplanes * 4u; /* 64 buffers/BDs per 4-plane QLC WL */
        uint16_t rej = 0u;
        if ((HS2_GET_REQ_USED(1u) + npages) > 319u)            rej = 0xFFF9u;
        else if (((uint32_t)bd_used + need_cw) > 0x1800u)      rej = 0xFFFAu;
        else if (pre_slot >= 128u) {
            uint32_t hw_p1_reg, u01, u23, u45, u67, tot_reg;
            __asm__ volatile ("ld.di %0, [%1]" : "=r"(hw_p1_reg) : "r"(0xa304000cu) : "memory");
            __asm__ volatile ("ld.di %0, [%1]" : "=r"(u01)       : "r"(0xa3040010u) : "memory");
            __asm__ volatile ("ld.di %0, [%1]" : "=r"(u23)       : "r"(0xa3040040u) : "memory");
            __asm__ volatile ("ld.di %0, [%1]" : "=r"(u45)       : "r"(0xa3040044u) : "memory");
            __asm__ volatile ("ld.di %0, [%1]" : "=r"(u67)       : "r"(0xa3040048u) : "memory");
            __asm__ volatile ("ld.di %0, [%1]" : "=r"(tot_reg)   : "r"(0xa3040028u) : "memory");
            uint32_t hw_p1_max = (hw_p1_reg >> 15) & 0x7FFFu;
            if (hw_p1_max < 64u) hw_p1_max = 256u;
            uint32_t p1_used = (u01 >> 15) & 0x7FFFu;
            uint32_t all_used = (u01 & 0x7FFFu) + p1_used +
                (u23 & 0x1FFFu) + ((u23 >> 16) & 0x1FFFu) +
                (u45 & 0x1FFFu) + ((u45 >> 16) & 0x1FFFu) +
                (u67 & 0x1FFFu) + ((u67 >> 16) & 0x1FFFu);
            uint32_t tot_max = tot_reg & 0xFFFFu;
            if ((p1_used + need_cw) > (hw_p1_max - 32u)) rej = 0xFFFBu;
            else if (tot_max > 128u && (all_used + need_cw + 32u) > tot_max) rej = 0xFFFCu;
        }
        if (rej != 0u) {
            if (pre_slot < 128u) hs2_free_pre_slot_bids(pre_slot, 64u);
            hdr->rx_cnt++; __asm__ volatile ("dsync" ::: "memory");
            hs2_push_cqe_and_ring(rej, 0xFDu, tag, gen);
            return 1u;
        }
        uint8_t raw_err = 0u;
        uint16_t err_st = hs2_submit_mp4_wl(die_id, npg_base, sblks, dram_buf, qlc_ctx, tag, pre_slot, &raw_err);
        hdr->rx_cnt++; __asm__ volatile ("dsync" ::: "memory");
        if (err_st != 0u) {
            hs2_push_cqe_and_ring(err_st, raw_err, tag, gen);
        }
        return 1u;
    }
    hdr->rx_cnt++; __asm__ volatile ("dsync" ::: "memory");
    uint32_t blk      = p[3];
    uint32_t npg_base = p[4];
    if (HS2_CHECK_BLK(die_id & 0xFFFFu, blk) != 0u) {
        hs2_push_cqe_and_ring(0xFFFDu, 0xFEu, tag, gen);
        return 1u;
    }
    /* Exact stock resource admission check (HS2 0xe582..0xe5e6) against LIVE HW Pool-1 reg 0xa304000c! */
    uint16_t bd_used = 0u, bd_other = 0u;
    HS2_GET_BD_USED((uint32_t)&bd_used, (uint32_t)&bd_other);
    uint32_t hw_p1_reg;
    __asm__ volatile ("ld.di %0, [%1]" : "=r"(hw_p1_reg) : "r"(0xa304000cu) : "memory");
    uint32_t hw_p1_max = (hw_p1_reg >> 15) & 0x7FFFu;
    if (hw_p1_max < 64u) hw_p1_max = 256u;
    uint32_t buf_lim = hw_p1_max - 32u;
    uint16_t rej = 0u;
    if ((HS2_GET_REQ_USED(1u) + npages) > 304u)            rej = 0xFFF9u;
    else if (((uint32_t)bd_used + (npages << 2)) > 0x1800u) rej = 0xFFFAu;
    else if ((HS2_GET_BUF_USED(1u) + (npages << 2)) > buf_lim) rej = 0xFFFBu;
    if (rej != 0u) {
        hs2_push_cqe_and_ring(rej, 0xFDu, tag, gen);
        return 1u;
    }
    uint32_t planes = HS2_GET_PLANES();
    uint32_t sblk   = blk / planes;
    uint32_t plane  = blk % planes;
    volatile uint32_t *pba_tbl = (volatile uint32_t *)HS2_SLOT_PBA_ADDR;
    volatile uint16_t *own_tbl = (volatile uint16_t *)HS2_SLOT_OWN_ADDR;

    uint32_t accepted = 0u;
    tst[tag].rem = (uint8_t)npages;
    for (uint32_t k = 0; k < npages; k++) {
        uint32_t slot = ((uint32_t)tag << 2) + k;
        uint32_t npg  = npg_base + k;
        uint32_t pba[2];
        pba[0] = ((die_id & 0xFFu) << 26) | ((sblk << 16) & 0x03FF0000u) |
                 ((npg << 4) & 0xFFF0u) | ((plane << 2) & 0x0Cu);
        pba[1] = (die_id & 0xFFu) >> 6;

        volatile uint32_t *pair = (volatile uint32_t *)(HS2_SRC_PAIR_ADDR + (slot << 3));
        pair[0] = dram_buf + (k << 14);
        pair[1] = 0u;
        pba_tbl[slot] = (pba[0] & 0xFFFFFFF0u) | (pba[1] & 3u);
        own_tbl[slot] = (uint16_t)(0x8000u | ((plane & 3u) << 8) | tag);
        __asm__ volatile ("dsync" ::: "memory");

        /* MUST pass r3=0 so HS2 0x10e20 executes HW DMA 0x3508 from pair[0] (dram_buf) -> NAND pool! */
        uint32_t rc = is_qlc
            ? HS2_SUBMIT_QLC_WRITE((uint32_t)pba, (uint32_t)pair, HS2_CB_CLASS, 0u, qlc_ctx, 2u)
            : HS2_SUBMIT_SLC_WRITE((uint32_t)pba, (uint32_t)pair, HS2_CB_CLASS, 0u, 0u, 2u);
        if (rc == 0x6000f000u) {
            accepted++;
            HS2_INC_OUTSTANDING();
        } else {
            own_tbl[slot] = 0u;
            tst[tag].rem  = (uint8_t)(tst[tag].rem - (npages - k));
            if (tst[tag].err_st == 0u) {
                tst[tag].err_st  = 0xFFFDu;
                tst[tag].raw_err = (uint8_t)(rc & 0xFFu);
            }
            break;
        }
    }

    if (accepted == 0u) {
        hs2_push_cqe_and_ring(tst[tag].err_st ? tst[tag].err_st : 0xFFFDu, tst[tag].raw_err, tag, gen);
    }
    return 1u;
}

/* Fixed 0x21106000 entry (< 128 B): handles 0xFE self-unhook, stock fallback, or jumps to aligned body */
__attribute__((section(".text.entry")))
uint32_t hs2_fast_write_entry(uint32_t r0, uint8_t *msg, uint32_t r2) {
    uint8_t magic = msg[5];
    if (magic == 0xFEu) {
        *(volatile uint32_t *)HS2_CB_SLOT_ADDR = 0u;
        *(volatile uint32_t *)0x20ec834cu      = 0x20ec58a0u;
        uint32_t tbl = 0x20ec834cu;
        __asm__ volatile (
            "sr    %0, [0x4c]\n\t"
            "1: lr r12, [0x48]\n\t"
            "bbit1 r12, 8, 1b\n\t"
            "sr    %0, [0x4a]\n\t"
            "sr    0, [0x10]\n\t"
            "dsync\n\t"
            "nop\n\tnop\n\tnop\n\t"
            : : "r"(tbl) : "r12", "memory"
        );
        return 1u;
    }
    if ((magic & 0xF0u) != 0xA0u) {
        return HS2_ORIG_WRITE_DIRECT(r0, (uint32_t)msg, r2);
    }
    return hs2_fast_write_body(msg);
}
