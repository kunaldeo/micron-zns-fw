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
#define HS2_MAX_TAGS           256u
#define HS2_MAX_SLOTS          256u
#define HS2_RING_BASE          0x42207000u
#define HS2_RING_SIZE          256u
#define HS2_SRC_PAIR_ADDR      0x42218000u  /* 256 x 8 B = 2048 B */
#define HS2_SLOT_PBA_ADDR      0x42218800u  /* 256 x 4 B = 1024 B */
#define HS2_SLOT_OWN_ADDR      0x42218C00u  /* 256 x 2 B =  512 B (0x8000 | (plane << 8) | tag) */
#define HS2_BATCH_RING_BASE    0x1006E000u  /* 2.6 KiB shared SRAM HS0->HS2 128-entry batch ring (ld.di/st.di!) */
#define HS2_BATCH_RING_MASK    127u
#define HS2_CLEAN_FLAG_ADDR    0x1006EB00u  /* 3072 B shared SRAM per-buf_id clean tracker (0..2969, ldb.di/stb.di!) */
#define HS2_REQ_TAG_ADDR       0x1006F700u  /* 2048 B HS2-private SRAM uint16_t[1024] O(1) req_id -> (0x8000 | tag) (< 0x10070000!) */
#define HS2_TAG_STATE_ADDR     0x1005F800u  /* 2048 B HS2-private SRAM tst[256] (between IO_Q and PIPE_STATE_V2!) */
#define HS2_PRE_BID_SRAM       0x10062100u  /* 3.75 KiB shared SRAM 120 x 16 x uint16_t zero-copy SLC Pool-0 BIDs */
#define HS2_SCRATCH_BASE       0x10074000u  /* 1-cycle L1D-cached HS2-private SRAM scratch (zero LPDDR4 stalls!) */
#define HS2_SCRATCH_BDS        ((uint16_t *)(HS2_SCRATCH_BASE + 0x000u)) /* 64 x 2 B = 128 B */
#define HS2_SCRATCH_BUFS       ((uint16_t *)(HS2_SCRATCH_BASE + 0x080u)) /* 64 x 2 B = 128 B */
#define HS2_ASYNC_DMA_ADDR     0x10074100u  /* 116 B 1-cycle L1D-cached HS2-private overlapped APEX DMAC state */
#define HS2_CONT_Q_ADDR        0x10074200u  /* 272 B 1-cycle L1D-cached HS2-private JIT subpage continuation ring */
#define HS2_WL_JOBS_ADDR       0x10034000u  /* 256 x 32 B = 8 KiB 1-cycle HS2-private SRAM JIT descriptor templates */
#define HS2_TMARK_ADDR         ((volatile uint32_t *)0x42219000u) /* 256 x 4 B per-tag EM1/HS2 timestamp */
#define HS2_SCRATCH_EMSG       ((uint32_t *)0x4221A140u)                 /* 32 x 4 B = 128 B uncached erase msg */
#define HS2_EARLY_CTRL_ADDR    ((volatile uint32_t *)0x4221AFE0u) /* [0]=mode (0=off,2=early_p1,3=early_p1+req0..2) */
#define HS2_EARLY_TBL_ADDR     0x4221B000u /* 320 x 40 B per-req_id (488..807) ownership records (EM1-visible DRAM) */
#define HS2_PRE_BID_ADDR       0x10030000u /* 128 x 128 B = 16 KiB shared SRAM HS0->HS2 zero-copy Pool-0 BIDs (ld.di!) */
#define HS2_EARLY_MAGIC        0x45525031u /* "ERP1" */
struct hs2_early_ent {
    volatile uint32_t state;   /* 0=idle, 1=armed, 3=early-freed(free BD only!) */
    volatile uint32_t magic;
    volatile uint16_t bufs[16];
};
struct hs2_wl_job {
    uint32_t d0_base;
    uint32_t d1_base;
    uint32_t d2_val;
    uint32_t d11_val;
    uint32_t src_lo;
    uint32_t s1_lo;
    uint32_t s1_hi;
    uint8_t  next_k;
    uint8_t  active;
    uint8_t  pre_slot;
    uint8_t  pad;
};
struct hs2_cont_ring {
    volatile uint32_t head;
    volatile uint32_t tail;
    volatile uint32_t armed;
    uint32_t pad;
    uint8_t  q[256];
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
    uint8_t  active;   /* JIT active flag in 1-cycle SRAM (was pad!) */
    uint16_t err_st;
    uint8_t  next_k;   /* JIT next subpage k (1..4) in 1-cycle SRAM */
    uint8_t  pre_slot; /* JIT zero-copy Pool-0 slot (<128) or 0xFF in 1-cycle SRAM */
};
struct hs2_async_dma {
    uint8_t  tag;
    uint8_t  k;
    uint8_t  sdesc_done;
    uint8_t  pushed;
    uint8_t  popped;
    uint8_t  bd_idx;
    uint8_t  dma_err;
    uint8_t  pad0;
    uint16_t req_id;
    uint16_t pad1;
    uint32_t src_lo;
    uint32_t s1_lo;
    uint32_t s1_hi;
    uint32_t d0;
    uint32_t d1;
    uint32_t d2;
    uint32_t d11;
    uint16_t bds[16];
    uint16_t bufs[16];
};
struct hs2_dma_ring {
    uint8_t  head;
    uint8_t  tail;
    uint8_t  push_cur;
    uint8_t  inflight;
    uint32_t t_busy0;
    struct hs2_async_dma s[2];
};
_Static_assert(sizeof(struct hs2_dma_ring) <= 0x100u, "hs2_dma_ring overlaps HS2_CONT_Q");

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
static inline uint32_t hs2_apex_r32(void) {
    uint32_t v;
    __asm__ volatile ("mov %0, r32" : "=r"(v) :: "memory");
    return v;
}
static inline uint32_t hs2_apex_r34(void) {
    uint32_t v;
    __asm__ volatile ("mov %0, r34" : "=r"(v) :: "memory");
    return v;
}
static inline void hs2_apex_push(uint32_t val, uint32_t fifo) {
    register uint32_t r0 __asm__("r0") = val;
    register uint32_t r1 __asm__("r1") = fifo;
    __asm__ volatile (".short 0x3800, 0x007e" :: "r"(r0), "r"(r1) : "memory");
}
static inline uint32_t hs2_apex_pop_raw(uint32_t fifo) {
    register uint32_t r2 __asm__("r2") = fifo;
    __asm__ volatile (".short 0x3a2f, 0x0080" : "+r"(r2) :: "memory");
    return r2;
}
static inline void hs2_dmac_irq_restore(void) {
    if ((*(volatile uint32_t *)0x8000d3fcu & 2u) == 0u) {
        HS2_IRQ_DIS();
        HS2_FIFO_IRQ_EN(1u, 0u);
        HS2_IRQ_EN();
    }
}
static void hs2_free_pre_subpages(uint32_t pre_slot, uint32_t from_k);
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
        uint8_t  tag    = (uint8_t)((cb_ctx >> 8) & 0xFFu);
        uint16_t bd_id  = *(uint16_t *)(r16 + 8u);
        if (bd_id != 0xFFFFu) HS2_FREE_BD_FN(bd_id);
        /* Stock HS2 dispatcher 0x829a/0x82a8 unregisters & frees req_id after callback returns! */
        HS2_DEC_OUTSTANDING();
        volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
        if (raw_st != 0u && tst[tag].err_st == 0u) {
            tst[tag].err_st  = (uint16_t)(0xFF00u | raw_st);
            tst[tag].raw_err = raw_st;
        }
        if (tst[tag].rem > 0u) tst[tag].rem--;
        if (tst[tag].rem == 0u) {
            hs2_push_cqe_and_ring(tst[tag].err_st, tst[tag].raw_err, tag, tst[tag].gen);
        }
        return;
    }
    uint32_t r16      = req_rec[0];
    uint32_t *desc    = (uint32_t *)r16;
    uint32_t req_id   = *(uint16_t *)st_info & 0x3FFu;
    uint8_t  raw_st   = st_info[2];
    volatile uint16_t *req_tag = (volatile uint16_t *)HS2_REQ_TAG_ADDR;
    volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;

    uint32_t tag = 0xFFFFu;
    uint16_t rt  = req_tag[req_id];
    if ((rt & 0x8000u) != 0u) {
        tag = rt & 0xFFu;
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
        if (tst[tag].active) {
            uint32_t tn; __asm__ volatile ("lr %0, [0x21]" : "=r"(tn) :: "memory");
            volatile uint32_t *bs = (volatile uint32_t *)BATCH_STATS_ADDR;
            bs[76] += ((tn - HS2_TMARK_ADDR[tag]) >> 8);
            bs[78] += 1u;
            bs[79]  = tn;
            HS2_TMARK_ADDR[tag] = tn;
            if (tst[tag].err_st == 0u && tst[tag].next_k < 4u) {
                volatile struct hs2_cont_ring *cr = (volatile struct hs2_cont_ring *)HS2_CONT_Q_ADDR;
                cr->q[cr->tail & 255u] = (uint8_t)tag;
                cr->tail++;
                if (cr->armed == 0u) {
                    cr->armed = 1u;
                    uint8_t *sm = (uint8_t *)HS2_IPC_ALLOC(1u);
                    if (sm) {
                        *(uint32_t *)(sm + 0) = 0xFFFFFFFFu;
                        sm[4] = 8u; sm[5] = 0xAEu; sm[6] = 0u; sm[7] = 0u;
                        HS2_IPC_SEND(776u, (uint32_t)sm, 32u);
                    } else {
                        cr->armed = 0u;
                    }
                }
                return;
            }
            if (tst[tag].pre_slot < 128u && tst[tag].next_k < 4u) {
                hs2_free_pre_subpages(tst[tag].pre_slot, tst[tag].next_k);
            }
            tst[tag].active = 0u;
            hs2_push_cqe_and_ring(tst[tag].err_st, tst[tag].raw_err, (uint8_t)tag, tst[tag].gen);
            return;
        }
        if (tst[tag].rem > 0u) tst[tag].rem--;
        if (tst[tag].rem == 0u) {
            hs2_push_cqe_and_ring(tst[tag].err_st, tst[tag].raw_err, (uint8_t)tag, tst[tag].gen);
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
static void hs2_free_pre_subpages(uint32_t pre_slot, uint32_t from_k) {
    if (pre_slot >= 128u) return;
    uint32_t base = HS2_PRE_BID_ADDR + (pre_slot << 7);
    for (uint32_t kk = from_k; kk < 4u; kk++) {
        for (uint32_t p = 0u; p < 4u; p++) {
            uint32_t off = ((p << 3) | (kk << 1)) << 2;
            uint32_t w0 = hs2_mmio_r(base + off), w1 = hs2_mmio_r(base + off + 4u);
            uint16_t b0 = (uint16_t)(w0 & 0xFFFFu), b1 = (uint16_t)(w0 >> 16);
            uint16_t b2 = (uint16_t)(w1 & 0xFFFFu), b3 = (uint16_t)(w1 >> 16);
            if (b0 != 0xFFFFu) hs2_free_buf(b0);
            if (b1 != 0xFFFFu) hs2_free_buf(b1);
            if (b2 != 0xFFFFu) hs2_free_buf(b2);
            if (b3 != 0xFFFFu) hs2_free_buf(b3);
        }
    }
}

static inline void hs2_free_pre_slot_bids(uint32_t pre_slot, uint32_t n_bids) {
    uint32_t base = (n_bids == 16u && pre_slot < 120u) ? (HS2_PRE_BID_SRAM + (pre_slot << 5))
                                                       : (HS2_PRE_BID_ADDR + (pre_slot << 7));
    uint32_t nw = n_bids >> 1;
    for (uint32_t i = 0u; i < nw; i++) {
        uint32_t w = hs2_mmio_r(base + (i << 2));
        uint16_t b0 = (uint16_t)(w & 0xFFFFu), b1 = (uint16_t)(w >> 16);
        if (b0 != 0xFFFFu) hs2_free_buf(b0);
        if (b1 != 0xFFFFu) hs2_free_buf(b1);
    }
}

/* JIT 1-subpage-at-a-time 4-plane QLC submitter (64 KiB = 1 req_id, 16 BDs, 16 Pool-1 bufs):
 * Allocates Pool-1 ONLY for the active subpage k (freed by EM1 in ~78 us at b17_7=1!),
 * eliminating 2.85/5.63/8.41 ms idle Pool-1 pinning of k=1..3 -> 20x lower Pool-1, unlocks all 256 dies! */
__attribute__((noinline))
static void hs2_fill_sdesc_and_reg(uint32_t req_id, uint32_t tag, uint32_t d0, uint32_t d1,
                                   uint32_t d2, uint32_t d11, const uint16_t *bds, const uint16_t *bufs) {
    uint32_t *sdesc = (uint32_t *)(0x10042d40u + ((req_id & 0x3FFu) << 6));
    sdesc[0] = d0;
    sdesc[1] = d1 | ((req_id & 0x3FFu) << 12);
    sdesc[2] = d2;
    const uint32_t *bd32 = (const uint32_t *)bds;
    for (uint32_t i = 0u; i < 8u; i++) sdesc[3u + i] = bd32[i];
    sdesc[11] = d11;
    sdesc[12] = 0u;
    if (HS2_EARLY_CTRL_ADDR[0] != 0u && req_id >= 488u && req_id < 808u) {
        volatile struct hs2_early_ent *ent = (volatile struct hs2_early_ent *)(HS2_EARLY_TBL_ADDR + (req_id - 488u) * 40u);
        const uint32_t *bf32 = (const uint32_t *)bufs;
        volatile uint32_t *eb32 = (volatile uint32_t *)ent->bufs;
        for (uint32_t i = 0u; i < 8u; i++) eb32[i] = bf32[i];
        ent->magic = HS2_EARLY_MAGIC;
        ent->state = 1u;
    }
    ((volatile uint16_t *)HS2_REQ_TAG_ADDR)[req_id & 0x3FFu] = (uint16_t)(0x8000u | tag);
    uint32_t *srec = (uint32_t *)(0x1004f760u + (req_id & 0x3FFu) * 12u);
    srec[2] = 0u;
    *(uint8_t *)(srec + 1) = (uint8_t)HS2_CB_CLASS;
    srec[0] = (uint32_t)sdesc;
}

static __attribute__((noinline)) void hs2_send_sdesc(uint32_t req_id, uint32_t tag, uint32_t k) {
    uint32_t sdesc = 0x10042d40u + ((req_id & 0x3FFu) << 6);
    uint32_t ts; __asm__ volatile ("lr %0, [0x21]" : "=r"(ts) :: "memory");
    if (k > 0u) ((volatile uint32_t *)BATCH_STATS_ADDR)[77] += (ts - HS2_TMARK_ADDR[tag]);
    HS2_TMARK_ADDR[tag] = ts;
    uint32_t last_bd = ((volatile uint32_t *)sdesc)[10] >> 16;
    if (last_bd < 6144u) (void)hs2_mmio_r(0xa2300000u + last_bd * 20u + 16u);
    __asm__ volatile ("dsync" ::: "memory");
    HS2_SEND_IPC(0x56au, sdesc, 0x34u);
    HS2_INC_OUTSTANDING();
}

__attribute__((noinline))
static void hs2_write_bd(uint32_t bd_id, uint32_t buf_id) {
    uint32_t bd_mmio = 0xa2300000u + bd_id * 20u;
    __asm__ volatile (
        "st.di %0, [%5]\n\tst.di %1, [%5, 4]\n\tst.di %2, [%5, 8]\n\tst.di %3, [%5, 12]\n\tst.di %4, [%5, 16]\n\t"
        : : "r"(0u), "r"(0x10600000u), "r"(buf_id), "r"(0x20u), "r"(buf_id), "r"(bd_mmio) : "memory"
    );
}
static uint32_t hs2_dma_step(void) {
    struct hs2_dma_ring *r = (struct hs2_dma_ring *)HS2_ASYNC_DMA_ADDR;
    if (r->head == r->tail) return 0u;
    /* 1. Drain completed FIFO-1 replies in strict FIFO order and submit finished head slot */
    while (r->head != r->tail && (hs2_apex_r32() & 2u) != 0u) {
        (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u);
        uint32_t rx4 = hs2_apex_pop_raw(1u);
        (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u);
        uint32_t rx9 = hs2_apex_pop_raw(1u);
        struct hs2_async_dma *d = &r->s[r->head & 1u];
        if ((rx4 & 0x0FE00000u) != 0u || ((rx9 >> 24) & 8u) != 0u) d->dma_err = 1u;
        d->popped++;
        if (r->inflight > 0u) r->inflight--;
        if (d->popped >= 16u) {
            if (!d->dma_err) {
                for (; d->bd_idx < 16u; d->bd_idx++) hs2_write_bd(d->bds[d->bd_idx], d->bufs[d->bd_idx]);
                if (!d->sdesc_done) hs2_fill_sdesc_and_reg(d->req_id, d->tag, d->d0, d->d1, d->d2, d->d11, d->bds, d->bufs);
            }
            uint32_t req_id = d->req_id, tag = d->tag, err = d->dma_err;
            r->head++;
            ((volatile uint32_t *)BATCH_STATS_ADDR)[51] += 1u;
            if (r->head == r->tail) {
                uint32_t t1; __asm__ volatile ("lr %0, [0x21]" : "=r"(t1) :: "memory");
                ((volatile uint32_t *)BATCH_STATS_ADDR)[50] += (t1 - r->t_busy0);
            }
            if (err) {
                ((volatile uint16_t *)HS2_REQ_TAG_ADDR)[req_id & 0x3FFu] = 0u;
                if (req_id >= 488u && req_id < 808u) {
                    volatile struct hs2_early_ent *ent = (volatile struct hs2_early_ent *)(HS2_EARLY_TBL_ADDR + (req_id - 488u) * 40u);
                    ent->state = 0u; ent->magic = 0u;
                }
                for (uint32_t j = 0u; j < 16u; j++) { hs2_free_buf(d->bufs[j]); hs2_free_bd(d->bds[j]); }
                hs2_free_req(req_id);
                volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
                tst[tag].active = 0u;
                hs2_push_cqe_and_ring(0xFFFDu, 0x0Du, (uint8_t)tag, tst[tag].gen);
            } else {
                hs2_send_sdesc(req_id, tag, d->k);
            }
        }
    }
    /* 2. Keep FIFO-0 continuously saturated (12/12) across BOTH slots with ZERO drain bubbles! */
    while (r->push_cur != r->tail && r->inflight < 12u && (hs2_apex_r34() & 1u) != 0u) {
        struct hs2_async_dma *p = &r->s[r->push_cur & 1u];
        uint32_t idx  = p->pushed;
        uint32_t src0 = p->src_lo + ((idx >> 2) << 16) + ((idx & 3u) << 12);
        hs2_apex_push((uint32_t)p->bufs[idx] << 16, 0u);
        hs2_apex_push(0u, 0u);
        hs2_apex_push(src0 << 12, 0u);
        hs2_apex_push((src0 >> 20) | p->s1_lo | ((idx & 0xFu) << 22), 0u);
        hs2_apex_push(p->s1_hi, 0u);
        p->pushed++;
        r->inflight++;
        if (p->pushed >= 16u) r->push_cur++;
    }
    /* 3. Overlap BD + sdesc construction for head slot (or next slot once head is built) */
    for (uint8_t cur = r->head; cur != r->tail; cur++) {
        struct hs2_async_dma *b = &r->s[cur & 1u];
        if (b->bd_idx < 16u) {
            hs2_write_bd(b->bds[b->bd_idx], b->bufs[b->bd_idx]);
            b->bd_idx++;
            break;
        } else if (!b->sdesc_done) {
            hs2_fill_sdesc_and_reg(b->req_id, b->tag, b->d0, b->d1, b->d2, b->d11, b->bds, b->bufs);
            b->sdesc_done = 1u;
            break;
        }
    }
    return (r->head != r->tail) ? 1u : 0u;
}

static void hs2_dma_flush(void) {
    struct hs2_dma_ring *r = (struct hs2_dma_ring *)HS2_ASYNC_DMA_ADDR;
    uint32_t guard = 0u;
    while (r->head != r->tail && guard++ < 4000000u) hs2_dma_step();
    if (r->head != r->tail) {
        /* Quarantine timed-out hardware transfers instead of double-freeing live BIDs/BDs */
        volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
        while (r->head != r->tail) {
            struct hs2_async_dma *d = &r->s[r->head & 1u];
            tst[d->tag].active = 0u;
            hs2_push_cqe_and_ring(0xFFFDu, 0x0Du, d->tag, tst[d->tag].gen);
            r->head++;
        }
        r->push_cur = r->tail;
        r->inflight = 0u;
    }
}
/* JIT 1-subpage-at-a-time 4-plane QLC submitter with 1-deep overlapped APEX DMAC CH0 + zero-copy Pass-1 Foggy */
__attribute__((noinline))
static uint16_t hs2_submit_mp4_subpage(uint32_t tag, uint32_t k, uint8_t *raw_out) {
    volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
    volatile struct hs2_wl_job *job = &((volatile struct hs2_wl_job *)HS2_WL_JOBS_ADDR)[tag];
    uint16_t *bds  = HS2_SCRATCH_BDS;
    uint16_t *bufs = HS2_SCRATCH_BUFS;
    uint32_t pre_slot = tst[tag].pre_slot;
    hs2_dma_step();
    uint32_t t_a0;
    __asm__ volatile ("lr %0, [0x21]" : "=r"(t_a0) :: "memory");
    uint32_t req_id = 0xFFFFu;
    for (uint32_t sp = 0u; sp < 4096u && req_id == 0xFFFFu; sp++) req_id = hs2_apex_pop(0x14u);
    if (req_id == 0xFFFFu) {
        if (pre_slot < 128u) hs2_free_pre_subpages(pre_slot, k);
        *raw_out = 0x02u;
        return 0xFFF9u;
    }
    uint32_t n_bds = 0u, n_bufs = 0u;
    for (uint32_t i = 0u; i < 16u; i++) {
        uint32_t bd = 0xFFFFu;
        for (uint32_t sp = 0u; sp < 4096u && bd == 0xFFFFu; sp++) bd = hs2_apex_pop(0x11u);
        if (bd == 0xFFFFu) {
            for (uint32_t j = 0u; j < n_bds; j++) hs2_free_bd(bds[j]);
            hs2_free_req(req_id);
            if (pre_slot < 128u) hs2_free_pre_subpages(pre_slot, k);
            *raw_out = 0x03u;
            return 0xFFFAu;
        }
        bds[n_bds++] = (uint16_t)bd;
    }
    if (pre_slot < 128u) {
        uint32_t base = HS2_PRE_BID_ADDR + (pre_slot << 7);
        uint32_t *buf32 = (uint32_t *)bufs;
        for (uint32_t p = 0u; p < 4u; p++) {
            uint32_t off = ((p << 3) | (k << 1)) << 2;
            buf32[(p << 1) + 0u] = hs2_mmio_r(base + off);
            buf32[(p << 1) + 1u] = hs2_mmio_r(base + off + 4u);
        }
    } else {
        for (uint32_t i = 0u; i < 16u; i++) {
            uint32_t buf = 0xFFFFu;
            for (uint32_t sp = 0u; sp < 4096u; sp++) {
                uint32_t raw;
                __asm__ volatile ("ld.di %0, [%1]" : "=r"(raw) : "r"(0xa3040008u) : "memory");
                if (raw & 0x40000000u) { buf = raw & 0x7FFFu; break; }
            }
            if (buf == 0xFFFFu) {
                for (uint32_t j = 0u; j < n_bufs; j++) hs2_free_buf(bufs[j]);
                for (uint32_t j = 0u; j < 16u; j++) hs2_free_bd(bds[j]);
                hs2_free_req(req_id);
                *raw_out = 0x04u;
                return 0xFFFBu;
            }
            bufs[n_bufs++] = (uint16_t)buf;
        }
    }
    uint32_t t_dma0;
    __asm__ volatile ("lr %0, [0x21]" : "=r"(t_dma0) :: "memory");
    ((volatile uint32_t *)BATCH_STATS_ADDR)[52] += (t_dma0 - t_a0);
    hs2_dma_step();
    uint32_t dma_err = 0u;
    uint32_t zero_ready = 0u;
    uint32_t zero_src[2] = { 0u, 0u };
    uint32_t z_s1_lo = 0u, z_s1_hi = 0u;
    for (uint32_t idx = 0u; idx < 16u; idx++) {
        uint32_t buf_id = bufs[idx];
        if (buf_id >= 3072u || hs2_clean_get(buf_id) == 0u) {
            if (!zero_ready) {
                hs2_dma_flush();
                HS2_ENC_DRAM_ADDR((uint32_t)zero_src, 0x42205000u);
                z_s1_lo = ((zero_src[1] & 0x1Fu) << 12) | 0x00060000u;
                z_s1_hi = ((zero_src[1] & 0x20u) << 13) | 0x300u;
                zero_ready = 1u;
            }
            if ((*(volatile uint32_t *)0x8000d3fcu & 2u) == 0u) {
                /* FIFO-1 IRQ already masked -> direct 1-transfer APEX FIFO-0/1 0x300 scrub (no IRQ toggle!) */
                hs2_apex_push((buf_id << 16) | 0x1000u, 0u);
                hs2_apex_push(0u, 0u);
                hs2_apex_push(zero_src[0] << 12, 0u);
                hs2_apex_push((zero_src[0] >> 20) | z_s1_lo, 0u);
                hs2_apex_push(z_s1_hi, 0u);
                uint32_t sg = 0u;
                while ((hs2_apex_r32() & 2u) == 0u && sg++ < 400000u) __asm__ volatile ("nop" ::: "memory");
                if (sg >= 400000u) {
                    dma_err = 1u;
                } else {
                    (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u);
                    uint32_t rx4 = hs2_apex_pop_raw(1u);
                    (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u);
                    uint32_t rx9 = hs2_apex_pop_raw(1u);
                    if ((rx4 & 0x0FE00000u) != 0u || ((rx9 >> 24) & 8u) != 0u) dma_err = 1u;
                    else if (buf_id < 3072u) hs2_clean_set(buf_id);
                }
            } else if (HS2_HW_DMA((buf_id << 16) | 0x1000u, 0u, 0u, zero_src[0], zero_src[1], 1u, 0x300u, 0u, 0u) != 0x0Bu) {
                dma_err = 1u;
            } else if (buf_id < 3072u) {
                hs2_clean_set(buf_id);
            }
        }
    }
    uint32_t d0 = job->d0_base + (k << 4);
    uint32_t d1 = job->d1_base;
    uint32_t d2 = job->d2_val;
    uint32_t d11 = job->d11_val;
    if (pre_slot >= 128u && !dma_err) {
        uint32_t apex_ok = 0u;
        if ((((volatile uint32_t *)BATCH_STATS_ADDR)[75] & 4u) == 0u) {
            if ((*(volatile uint32_t *)0x8000d3fcu & 2u) == 0u) {
                apex_ok = 1u;
            } else {
                hs2_dma_flush();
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
        }
        if (apex_ok) {
            struct hs2_dma_ring *r = (struct hs2_dma_ring *)HS2_ASYNC_DMA_ADDR;
            uint32_t wg = 0u;
            while ((uint8_t)(r->tail - r->head) >= 2u && wg++ < 4000000u) hs2_dma_step();
            if ((uint8_t)(r->tail - r->head) >= 2u) hs2_dma_flush();
            if (r->head == r->tail) {
                __asm__ volatile ("lr %0, [0x21]" : "=r"(r->t_busy0) :: "memory");
            }
            struct hs2_async_dma *d = &r->s[r->tail & 1u];
            d->tag        = (uint8_t)tag;
            d->k          = (uint8_t)k;
            d->sdesc_done = 0u;
            d->pushed     = 0u;
            d->popped     = 0u;
            d->bd_idx     = 0u;
            d->dma_err    = 0u;
            d->req_id     = (uint16_t)req_id;
            d->src_lo     = job->src_lo + (k << 14);
            d->s1_lo      = job->s1_lo;
            d->s1_hi      = job->s1_hi;
            d->d0         = d0;
            d->d1         = d1;
            d->d2         = d2;
            d->d11        = d11;
            uint32_t *db32 = (uint32_t *)d->bds, *sb32 = (uint32_t *)bds;
            uint32_t *du32 = (uint32_t *)d->bufs, *su32 = (uint32_t *)bufs;
            for (uint32_t i = 0u; i < 8u; i++) { db32[i] = sb32[i]; du32[i] = su32[i]; }
            r->tail++;
            hs2_dma_step();
            return 0u;
        } else {
            hs2_dma_flush();
            hs2_dmac_irq_restore();
            uint32_t k_off  = k << 14;
            uint32_t src_hi = ((job->s1_lo >> 12) & 0x1Fu) | ((job->s1_hi >> 13) & 0x20u);
            for (uint32_t idx = 0u; idx < 16u; idx++) {
                uint32_t src0 = job->src_lo + ((idx >> 2) << 16) + k_off + ((idx & 3u) << 12);
                if (HS2_HW_DMA((uint32_t)bufs[idx] << 16, 0u, 0u, src0, src_hi, 1u, 4096u, 0u, 0u) != 0x0Bu) dma_err = 1u;
            }
        }
    }
    if (dma_err) {
        for (uint32_t j = 0u; j < 16u; j++) { hs2_free_buf(bufs[j]); hs2_free_bd(bds[j]); }
        if (pre_slot < 128u && k < 3u) hs2_free_pre_subpages(pre_slot, k + 1u);
        hs2_free_req(req_id);
        *raw_out = 0x0Du;
        return 0xFFFDu;
    }
    for (uint32_t bi = 0u; bi < 16u; bi++) {
        hs2_write_bd(bds[bi], bufs[bi]);
        if ((bi & 3u) == 3u) hs2_dma_step();
    }
    hs2_fill_sdesc_and_reg(req_id, tag, d0, d1, d2, d11, bds, bufs);
    ((volatile uint32_t *)BATCH_STATS_ADDR)[51] += 1u;
    hs2_send_sdesc(req_id, tag, k);
    hs2_dma_step();
    return 0u;
}

__attribute__((noinline))
static void hs2_drain_cont_q(uint32_t max_n, int rearm_self) {
    volatile struct hs2_cont_ring *cr = (volatile struct hs2_cont_ring *)HS2_CONT_Q_ADDR;
    volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
    uint32_t did = 0u;
    for (;;) {
        while (cr->head != cr->tail && did < max_n) {
            uint8_t ctag = cr->q[cr->head & 255u];
            cr->head++;
            if (!tst[ctag].active || tst[ctag].next_k >= 4u) continue;
            uint32_t ck = tst[ctag].next_k;
            tst[ctag].next_k = (uint8_t)(ck + 1u);
            uint8_t raw_err = 0u;
            uint16_t err_st = hs2_submit_mp4_subpage(ctag, ck, &raw_err);
            if (err_st != 0u) {
                tst[ctag].active = 0u;
                hs2_push_cqe_and_ring(err_st, raw_err, ctag, tst[ctag].gen);
            }
            did++;
        }
        if (did >= max_n) {
            hs2_dma_step();
            HS2_IRQ_DIS();
            if (cr->head == cr->tail) {
                cr->armed = 0u;
                HS2_IRQ_EN();
                return;
            }
            int need_ipc = (rearm_self || cr->armed == 0u) ? 1 : 0;
            if (need_ipc) cr->armed = 1u;
            HS2_IRQ_EN();
            if (need_ipc) {
                uint8_t *sm = (uint8_t *)HS2_IPC_ALLOC(1u);
                if (sm) {
                    *(uint32_t *)(sm + 0) = 0xFFFFFFFFu;
                    sm[4] = 8u; sm[5] = 0xAEu; sm[6] = 0u; sm[7] = 0u;
                    HS2_IPC_SEND(776u, (uint32_t)sm, 32u);
                } else { cr->armed = 0u; }
            }
            return;
        }
        HS2_IRQ_DIS();
        if (cr->head == cr->tail) {
            cr->armed = 0u;
            HS2_IRQ_EN();
            return;
        }
        HS2_IRQ_EN();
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
        for (uint32_t sp = 0u; sp < 256u && r == 0xFFFFu; sp++) r = hs2_apex_pop(0x14u);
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
        for (uint32_t sp = 0u; sp < 256u && bd == 0xFFFFu; sp++) bd = hs2_apex_pop(0x11u);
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
        uint32_t base = HS2_PRE_BID_ADDR + (pre_slot << 7);
        uint32_t *buf32 = (uint32_t *)bufs;
        for (uint32_t p = 0u; p < 4u; p++) {
            for (uint32_t k = 0u; k < 4u; k++) {
                uint32_t off = ((p << 3) | (k << 1)) << 2;
                uint32_t dst_w = (k << 3) | (p << 1);
                buf32[dst_w + 0u] = hs2_mmio_r(base + off);
                buf32[dst_w + 1u] = hs2_mmio_r(base + off + 4u);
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
    volatile uint16_t *req_tag = (volatile uint16_t *)HS2_REQ_TAG_ADDR;
    tst[tag].rem = 4u;
    uint32_t t_dma0;
    __asm__ volatile ("lr %0, [0x21]" : "=r"(t_dma0) :: "memory");
    ((volatile uint32_t *)BATCH_STATS_ADDR)[52] += (t_dma0 - t_a0);
    uint32_t src_base[2] = { 0u, 0u };
    if (pre_slot >= 128u) {
        HS2_ENC_DRAM_ADDR((uint32_t)src_base, dram_256k);
    }
    uint32_t dma_err = 0u;
    /* Rare cold-boot metadata scrub (0 iterations once Pool-0/1 buffers are warmed!) */
    uint32_t zero_ready = 0u;
    uint32_t zero_src[2] = { 0u, 0u };
    for (uint32_t idx = 0u; idx < 64u; idx++) {
        uint32_t buf_id = bufs[idx];
        if (buf_id >= 3072u || hs2_clean_get(buf_id) == 0u) {
            if (!zero_ready) { hs2_dmac_irq_restore(); HS2_ENC_DRAM_ADDR((uint32_t)zero_src, 0x42205000u); zero_ready = 1u; }
            uint32_t meta_dst0 = (buf_id << 16) | 0x1000u;
            if (HS2_HW_DMA(meta_dst0, 0u, 0u, zero_src[0], zero_src[1], 1u, 0x300u, 0u, 0u) != 0x0Bu) {
                dma_err = 1u;
            } else if (buf_id < 3072u) {
                hs2_clean_set(buf_id);
            }
        }
    }
    uint32_t interior = ((npg_base >= 24u && npg_base < 1392u) ||
                         (npg_base >= 1432u && npg_base < 2792u)) ? 1u : 0u;
    uint32_t unchained = (((volatile uint32_t *)BATCH_STATS_ADDR)[75] & 16u) ? 1u : 0u;
    uint32_t d0_base = ((die_id & 0xFFu) << 26) | (((uint32_t)sblks[0] & 0x3FFu) << 16) | ((npg_base & 0xFFFu) << 4);
    uint32_t d1_base = (unchained ? 0x2D800000u : 0x2D800600u) | ((die_id >> 6) & 3u);
    uint32_t d2_val  = (qlc_ctx == HS2_FOGGY_CTX_ADDR) ? 0x50050000u : 0x50010000u;
    uint32_t d11_val = ((uint32_t)sblks[1] & 0x3FFu) |
                       (((uint32_t)sblks[2] & 0x3FFu) << 10) |
                       (((uint32_t)sblks[3] & 0x3FFu) << 20);
    uint32_t early_on = HS2_EARLY_CTRL_ADDR[0];
    uint32_t bd_idx = 0u, sdesc_k = 0u;
    uint32_t ipc_ptrs[4];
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
            /* OVERLAPPED PIPELINE: push 12 APEX DMAs immediately, then interleave 64 BD writes + 4 sdesc builds
             * while hardware APEX DMA transfers all 256 KiB from LPDDR4 -> Pool-1 SRAM! */
            uint32_t s1_lo = ((src_base[1] & 0x1Fu) << 12) | 0x00060000u;
            uint32_t s1_hi = ((src_base[1] & 0x20u) << 13) | 4096u;
            uint32_t pushed = 0u, popped = 0u, guard = 0u;
            while ((pushed < 64u || popped < 64u) && guard < 4000000u) {
                while (pushed < 64u && (pushed - popped) < 12u && (hs2_apex_r34() & 1u) != 0u) {
                    uint32_t k  = pushed >> 4;
                    uint32_t p  = (pushed >> 2) & 3u;
                    uint32_t cw = pushed & 3u;
                    uint32_t src0 = src_base[0] + (p << 16) + (k << 14) + (cw << 12);
                    hs2_apex_push((uint32_t)bufs[pushed] << 16, 0u);
                    hs2_apex_push(0u, 0u);
                    hs2_apex_push(src0 << 12, 0u);
                    hs2_apex_push((src0 >> 20) | s1_lo | ((pushed & 0xFu) << 22), 0u);
                    hs2_apex_push(s1_hi, 0u);
                    pushed++;
                }
                while (popped < pushed && (hs2_apex_r32() & 2u) != 0u) {
                    (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u);
                    uint32_t rx4 = hs2_apex_pop_raw(1u);
                    (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u); (void)hs2_apex_pop_raw(1u);
                    uint32_t rx9 = hs2_apex_pop_raw(1u);
                    if ((rx4 & 0x0FE00000u) != 0u || ((rx9 >> 24) & 8u) != 0u) dma_err = 1u;
                    popped++;
                }
                if (bd_idx < 64u) {
                    uint32_t bd_id  = bds[bd_idx];
                    uint32_t buf_id = bufs[bd_idx];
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
                    bd_idx++;
                } else if (interior && sdesc_k < 4u) {
                    uint32_t req_id = reqs[sdesc_k];
                    uint32_t *sdesc = (uint32_t *)(0x10042d40u + ((req_id & 0x3FFu) << 6));
                    sdesc[0] = d0_base + (sdesc_k << 4);
                    sdesc[1] = d1_base | (unchained ? 0u : (sdesc_k << 7)) | ((req_id & 0x3FFu) << 12);
                    sdesc[2] = d2_val;
                    const uint32_t *bd32 = (const uint32_t *)&bds[sdesc_k << 4];
                    for (uint32_t i = 0u; i < 8u; i++) sdesc[3u + i] = bd32[i];
                    sdesc[11] = d11_val;
                    sdesc[12] = 0u;
                    if (early_on != 0u && req_id >= 488u && req_id < 808u) {
                        volatile struct hs2_early_ent *ent = (volatile struct hs2_early_ent *)(HS2_EARLY_TBL_ADDR + (req_id - 488u) * 40u);
                        const uint32_t *bf32 = (const uint32_t *)&bufs[sdesc_k << 4];
                        volatile uint32_t *eb32 = (volatile uint32_t *)ent->bufs;
                        for (uint32_t i = 0u; i < 8u; i++) eb32[i] = bf32[i];
                        ent->magic = HS2_EARLY_MAGIC;
                        ent->state = 1u;
                    }
                    req_tag[req_id & 0x3FFu] = (uint16_t)(0x8000u | tag);
                    uint32_t *srec = (uint32_t *)(0x1004f760u + (req_id & 0x3FFu) * 12u);
                    srec[2] = 0u;
                    *(uint8_t *)(srec + 1) = (uint8_t)HS2_CB_CLASS;
                    srec[0] = (uint32_t)sdesc;
                    ipc_ptrs[sdesc_k] = (uint32_t)sdesc;
                    sdesc_k++;
                }
                guard++;
            }
            if (popped < 64u) dma_err = 1u;
            HS2_IRQ_DIS();
            HS2_FIFO_IRQ_EN(1u, 0u);
            HS2_IRQ_EN();
        } else {
            hs2_dmac_irq_restore();
            for (uint32_t idx = 0u; idx < 64u; idx++) {
                uint32_t k = idx >> 4, p = (idx >> 2) & 3u, cw = idx & 3u;
                uint32_t src0 = src_base[0] + (p << 16) + (k << 14) + (cw << 12);
                if (HS2_HW_DMA((uint32_t)bufs[idx] << 16, 0u, 0u, src0, src_base[1], 1u, 4096u, 0u, 0u) != 0x0Bu) dma_err = 1u;
            }
        }
    }
    /* Write any remaining BDs (e.g. zero-copy pre_slot path or fallback) */
    if (!dma_err) {
        for (; bd_idx < 64u; bd_idx++) {
            uint32_t bd_id  = bds[bd_idx];
            uint32_t buf_id = bufs[bd_idx];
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
    }
    if (!dma_err) (void)hs2_mmio_r(0xa2300000u + (uint32_t)bds[63] * 20u + 16u);
    __asm__ volatile ("dsync" ::: "memory");
    uint32_t t_dma1;
    __asm__ volatile ("lr %0, [0x21]" : "=r"(t_dma1) :: "memory");
    ((volatile uint32_t *)BATCH_STATS_ADDR)[50] += (t_dma1 - t_dma0);
    ((volatile uint32_t *)BATCH_STATS_ADDR)[51] += 4u;
    if (dma_err) {
        for (uint32_t j = 0u; j < 4u; j++) {
            uint32_t rid = reqs[j];
            req_tag[rid & 0x3FFu] = 0u;
            if (rid >= 488u && rid < 808u) {
                volatile struct hs2_early_ent *ent = (volatile struct hs2_early_ent *)(HS2_EARLY_TBL_ADDR + (rid - 488u) * 40u);
                ent->state = 0u;
                ent->magic = 0u;
            }
        }
        for (uint32_t j = 0u; j < 64u; j++) { hs2_free_buf(bufs[j]); hs2_free_bd(bds[j]); }
        for (uint32_t j = 0u; j < 4u; j++) hs2_free_req(reqs[j]);
        tst[tag].rem = 0u;
        *raw_out = 0x0Du;
        return 0xFFFDu;
    }
    uint32_t t_build = 0u, t_ipc = 0u;
    uint32_t desc[16]; /* 64 B on 1-cycle HS2 DCCM stack (edge WLs only) */
    for (uint32_t k = sdesc_k; k < 4u; k++) {
        uint32_t ts0;
        __asm__ volatile ("lr %0, [0x21]" : "=r"(ts0) :: "memory");
        uint32_t req_id = reqs[k];
        uint32_t *sdesc = (uint32_t *)(0x10042d40u + ((req_id & 0x3FFu) << 6));
        if (interior) {
            sdesc[0] = d0_base + (k << 4);
            sdesc[1] = d1_base | (unchained ? 0u : (k << 7)) | ((req_id & 0x3FFu) << 12);
            sdesc[2] = d2_val;
            const uint32_t *bd32 = (const uint32_t *)&bds[k << 4];
            for (uint32_t i = 0u; i < 8u; i++) sdesc[3u + i] = bd32[i];
            sdesc[11] = d11_val;
            sdesc[12] = 0u;
            if (early_on != 0u && req_id >= 488u && req_id < 808u) {
                volatile struct hs2_early_ent *ent = (volatile struct hs2_early_ent *)(HS2_EARLY_TBL_ADDR + (req_id - 488u) * 40u);
                const uint32_t *bf32 = (const uint32_t *)&bufs[k << 4];
                volatile uint32_t *eb32 = (volatile uint32_t *)ent->bufs;
                for (uint32_t i = 0u; i < 8u; i++) eb32[i] = bf32[i];
                ent->magic = HS2_EARLY_MAGIC;
                ent->state = 1u;
            }
            req_tag[req_id & 0x3FFu] = (uint16_t)(0x8000u | tag);
            uint32_t *srec = (uint32_t *)(0x1004f760u + (req_id & 0x3FFu) * 12u);
            srec[2] = 0u;
            *(uint8_t *)(srec + 1) = (uint8_t)HS2_CB_CLASS;
            srec[0] = (uint32_t)sdesc;
            ipc_ptrs[k] = (uint32_t)sdesc;
        } else {
            for (uint32_t i = 0u; i < 16u; i++) desc[i] = 0u;
            uint32_t pba[2];
            pba[0] = d0_base + (k << 4);
            pba[1] = (die_id & 0xFFu) >> 6;
            HS2_BUILD_DESC((uint32_t)desc, (uint32_t)pba, qlc_ctx, 0u, 1u, 1u);
            desc[2]  &= ~0x03C00000u;
            desc[11]  = (desc[11] & 0xC0000000u) | d11_val;
            desc[1]   = (desc[1] & 0xFF000FFFu) | (2u << 22) | ((req_id & 0x3FFu) << 12);
            const uint32_t *bd32 = (const uint32_t *)&bds[k << 4];
            uint32_t *da32 = (uint32_t *)((uint8_t *)desc + 0x0Cu);
            for (uint32_t i = 0u; i < 8u; i++) da32[i] = bd32[i];
            req_tag[req_id & 0x3FFu] = (uint16_t)(0x8000u | tag);
            __asm__ volatile ("dsync" ::: "memory");
            HS2_REG_REQ(req_id & 0x3FFu, (uint32_t)desc, HS2_CB_CLASS, 0u);
            if (early_on != 0u && req_id >= 488u && req_id < 808u) {
                volatile struct hs2_early_ent *ent = (volatile struct hs2_early_ent *)(HS2_EARLY_TBL_ADDR + (req_id - 488u) * 40u);
                const uint32_t *bf32 = (const uint32_t *)&bufs[k << 4];
                volatile uint32_t *eb32 = (volatile uint32_t *)ent->bufs;
                for (uint32_t i = 0u; i < 8u; i++) eb32[i] = bf32[i];
                ent->magic = HS2_EARLY_MAGIC;
                ent->state = 1u;
            }
            ipc_ptrs[k] = (uint32_t)sdesc;
        }
        uint32_t ti0;
        __asm__ volatile ("lr %0, [0x21]" : "=r"(ti0) :: "memory");
        t_build += (ti0 - ts0);
    }
    __asm__ volatile ("dsync" ::: "memory");
    uint32_t ti0;
    __asm__ volatile ("lr %0, [0x21]" : "=r"(ti0) :: "memory");
    for (uint32_t k = 0u; k < 4u; k++) {
        HS2_SEND_IPC(0x56au, ipc_ptrs[k], 0x34u);
        HS2_INC_OUTSTANDING();
    }
    uint32_t ti1;
    __asm__ volatile ("lr %0, [0x21]" : "=r"(ti1) :: "memory");
    t_ipc = ti1 - ti0;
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
    volatile uint16_t *req_tag = (volatile uint16_t *)HS2_REQ_TAG_ADDR;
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
    req_tag[req_id & 0x3FFu] = (uint16_t)(0x8000u | tag);
    uint32_t *srec = (uint32_t *)(0x1004f760u + (req_id & 0x3FFu) * 12u);
    srec[2] = 0x534C4334u;
    *(uint8_t *)(srec + 1) = (uint8_t)HS2_CB_CLASS;
    srec[0] = (uint32_t)sdesc;
    (void)hs2_mmio_r(0xa2300000u + (uint32_t)bds[15] * 20u + 16u);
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
static __attribute__((noinline)) void hs2_dma_drain_idle(void) {
    volatile struct hs2_cont_ring *cr = (volatile struct hs2_cont_ring *)HS2_CONT_Q_ADDR;
    struct hs2_dma_ring *dr = (struct hs2_dma_ring *)HS2_ASYNC_DMA_ADDR;
    uint32_t br = HS2_BATCH_RING_BASE;
    if (cr->head == cr->tail && hs2_mmio_r(br + 0u) == hs2_mmio_r(br + 4u)) {
        uint32_t guard = 0u;
        while (dr->head != dr->tail && cr->head == cr->tail &&
               hs2_mmio_r(br + 0u) == hs2_mmio_r(br + 4u) && guard++ < 4000000u) {
            hs2_dma_step();
        }
    } else {
        hs2_dma_step();
    }
}

__attribute__((noinline, aligned(128)))
static uint32_t hs2_fast_write_body(uint8_t *msg) {
    *(volatile uint32_t *)HS2_CB_SLOT_ADDR = (uint32_t)hs2_fast_write_done;
    volatile struct hs2_ring_hdr *hdr = (volatile struct hs2_ring_hdr *)HS2_RING_BASE;

    uint8_t  magic    = msg[5];
    uint8_t  tag      = msg[6];
    uint8_t  gen      = msg[7];
    if (magic == 0xAEu) {
        hs2_drain_cont_q(64u, 1);
        hs2_dma_drain_idle();
        return 1u;
    }
    if (magic != 0xAFu && magic != 0xA8u && magic != 0xA9u) {
        hs2_dma_flush();
        hs2_dmac_irq_restore();
    }
    if (magic == 0xAFu) {
        /* Drain lockless SRAM HS2_BATCH_RING_BASE (zero per-op RTOS IPC 776 overhead!) */
        volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
        uint32_t br = HS2_BATCH_RING_BASE;
        uint32_t qlc_budget = 48u;
        for (;;) {
            hs2_drain_cont_q(16u, 0);
            uint32_t head = hs2_mmio_r(br + 0u);
            uint32_t tail = hs2_mmio_r(br + 4u);
            while (head != tail && qlc_budget > 0u) {
                __asm__ volatile ("dmb 3" ::: "memory");
                uint32_t ent = br + 64u + (head & HS2_BATCH_RING_MASK) * 20u;
                uint32_t w0 = hs2_mmio_r(ent + 0u);
                uint32_t w1 = hs2_mmio_r(ent + 4u);
                uint32_t w2 = hs2_mmio_r(ent + 8u);
                uint32_t w3 = hs2_mmio_r(ent + 12u);
                uint32_t w4 = hs2_mmio_r(ent + 16u);
                head++;
                hs2_mmio_w(br + 0u, head);
                uint8_t  bm  = (uint8_t)(w0 & 0xFFu);
                uint8_t  bt  = (uint8_t)((w0 >> 8) & 0xFFu);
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
                    hs2_dma_flush();
                    hs2_submit_fast_erase_mp4(bc, bce, blu, sblks[0], bpg ? 1u : 0u, bt, bg);
                } else if (bm == 0xADu) {
                    hs2_dma_flush();
                    hs2_dmac_irq_restore();
                    tst[bt].gen      = bg;
                    tst[bt].rem      = 0u;
                    tst[bt].raw_err  = 0u;
                    tst[bt].active   = 0u;
                    tst[bt].err_st   = 0u;
                    tst[bt].next_k   = 0u;
                    tst[bt].pre_slot = 0xFFu;
                    uint32_t die_id  = (blu << 6) | (bce << 3) | bc;
                    uint8_t  raw_err = 0u;
                    uint16_t err_st  = hs2_submit_mp4_slc(die_id, bpg, sblks, w4, bt, bps, &raw_err);
                    hdr->rx_cnt++; __asm__ volatile ("dsync" ::: "memory");
                    if (err_st != 0u) hs2_push_cqe_and_ring(err_st, raw_err, bt, bg);
                } else if (bm == 0xA8u || bm == 0xA9u) {
                    tst[bt].gen      = bg;
                    tst[bt].rem      = 0u;
                    tst[bt].raw_err  = 0u;
                    tst[bt].active   = 0u;
                    tst[bt].err_st   = 0u;
                    tst[bt].next_k   = 0u;
                    tst[bt].pre_slot = 0xFFu;
                    uint32_t die_id = (blu << 6) | (bce << 3) | bc;
                    uint32_t qctx   = (bm == 0xA9u) ? HS2_FOGGY_CTX_ADDR : HS2_FINE_CTX_ADDR;
                    uint32_t interior = ((bpg >= 24u && bpg < 1392u) || (bpg >= 1432u && bpg < 2792u)) ? 1u : 0u;
                    uint32_t jit_en   = (interior && ((((volatile uint32_t *)BATCH_STATS_ADDR)[75] & 32u) == 0u)) ? 1u : 0u;
                    if (jit_en) {
                        volatile struct hs2_wl_job *job = &((volatile struct hs2_wl_job *)HS2_WL_JOBS_ADDR)[bt];
                        job->d0_base  = ((die_id & 0xFFu) << 26) | (((uint32_t)sblks[0] & 0x3FFu) << 16) | ((bpg & 0xFFFu) << 4);
                        job->d1_base  = 0x2D800000u | ((die_id >> 6) & 3u);
                        job->d2_val   = (qctx == HS2_FOGGY_CTX_ADDR) ? 0x50050000u : 0x50010000u;
                        job->d11_val  = ((uint32_t)sblks[1] & 0x3FFu) |
                                        (((uint32_t)sblks[2] & 0x3FFu) << 10) |
                                        (((uint32_t)sblks[3] & 0x3FFu) << 20);
                        if (bps < 128u) {
                            ((volatile uint32_t *)BATCH_STATS_ADDR)[72]++;
                            job->src_lo   = 0u;
                            job->s1_lo    = 0u;
                            job->s1_hi    = 0u;
                            job->pre_slot = (uint8_t)bps;
                        } else {
                            ((volatile uint32_t *)BATCH_STATS_ADDR)[73]++;
                            uint32_t sb[2] = { 0u, 0u };
                            HS2_ENC_DRAM_ADDR((uint32_t)sb, w4);
                            job->src_lo   = sb[0];
                            job->s1_lo    = ((sb[1] & 0x1Fu) << 12) | 0x00060000u;
                            job->s1_hi    = ((sb[1] & 0x20u) << 13) | 4096u;
                            job->pre_slot = 0xFFu;
                        }
                        tst[bt].pre_slot = (bps < 128u) ? (uint8_t)bps : 0xFFu;
                        tst[bt].next_k   = 1u;
                        tst[bt].active   = 1u;
                        uint8_t  raw_err = 0u;
                        uint16_t err_st  = hs2_submit_mp4_subpage(bt, 0u, &raw_err);
                        hdr->rx_cnt++; __asm__ volatile ("dsync" ::: "memory");
                        if (err_st != 0u) {
                            tst[bt].active = 0u;
                            hs2_push_cqe_and_ring(err_st, raw_err, bt, bg);
                        }
                    } else {
                        hs2_dma_flush();
                        *(volatile uint32_t *)HS2_CTX_ZERO_ADDR = 0u;
                        *(volatile uint32_t *)(qctx + 0x68u)    = HS2_CTX_ZERO_ADDR;
                        uint8_t  raw_err = 0u;
                        uint16_t err_st  = hs2_submit_mp4_wl(die_id, bpg, sblks, w4, qctx, bt, bps, &raw_err);
                        hdr->rx_cnt++; __asm__ volatile ("dsync" ::: "memory");
                        if (err_st != 0u) hs2_push_cqe_and_ring(err_st, raw_err, bt, bg);
                    }
                    qlc_budget--;
                    hs2_drain_cont_q(8u, 0);
                }
            }
            hs2_dma_drain_idle();
            hs2_mmio_w(br + 8u, 0u);
            __asm__ volatile ("dmb 3" ::: "memory");
            if (hs2_mmio_r(br + 0u) == hs2_mmio_r(br + 4u)) break;
            if (qlc_budget == 0u) {
                uint8_t *sm = (uint8_t *)HS2_IPC_ALLOC(1u);
                if (sm) {
                    hs2_mmio_w(br + 8u, 1u);
                    __asm__ volatile ("dmb 3" ::: "memory");
                    *(uint32_t *)(sm + 0) = 0xFFFFFFFFu;
                    sm[4] = 8u; sm[5] = 0xAFu; sm[6] = 0u; sm[7] = 0u;
                    HS2_IPC_SEND(776u, (uint32_t)sm, 32u);
                }
                break;
            }
            hs2_mmio_w(br + 8u, 1u);
            __asm__ volatile ("dmb 3" ::: "memory");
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
    uint32_t qlc_ctx  = (magic == 0xA7u || magic == 0xA9u) ? HS2_FOGGY_CTX_ADDR : HS2_FINE_CTX_ADDR;
    *(volatile uint32_t *)HS2_CTX_ZERO_ADDR = 0u;
    *(volatile uint32_t *)(HS2_FINE_CTX_ADDR + 0x68u)  = HS2_CTX_ZERO_ADDR;
    *(volatile uint32_t *)(HS2_FOGGY_CTX_ADDR + 0x68u) = HS2_CTX_ZERO_ADDR;

    volatile struct hs2_tag_state *tst = (volatile struct hs2_tag_state *)HS2_TAG_STATE_ADDR;
    tst[tag].gen      = gen;
    tst[tag].rem      = 0u;
    tst[tag].raw_err  = 0u;
    tst[tag].active   = 0u;
    tst[tag].err_st   = 0u;
    tst[tag].next_k   = 0u;
    tst[tag].pre_slot = 0xFFu;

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
        uint8_t raw_err = 0u;
        uint16_t err_st = hs2_submit_mp4_slc(die_id, p[3], sblks, dram_buf, tag, pre_slot, &raw_err);
        hdr->rx_cnt++; __asm__ volatile ("dsync" ::: "memory");
        if (err_st != 0u) hs2_push_cqe_and_ring(err_st, raw_err, tag, gen);
        return 1u;
    }
    if (is_mp4) {
        hs2_dma_flush();
        uint32_t pre_slot = (p[0] & 0x8000u) ? ((uint32_t)(p[0] >> 8) & 0x7Fu) : 0xFFu;
        uint16_t sblks[4] = { p[4], p[5], p[6], p[7] };
        uint32_t npg_base = p[3];
        uint8_t raw_err = 0u;
        uint16_t err_st = hs2_submit_mp4_wl(die_id, npg_base, sblks, dram_buf, qlc_ctx, tag, pre_slot, &raw_err);
        hdr->rx_cnt++; __asm__ volatile ("dsync" ::: "memory");
        if (err_st != 0u) {
            hs2_push_cqe_and_ring(err_st, raw_err, tag, gen);
        }
        hs2_drain_cont_q(16u, 0);
        hs2_dma_flush();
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
        hs2_dmac_irq_restore();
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
        hs2_dmac_irq_restore();
        return HS2_ORIG_WRITE_DIRECT(r0, (uint32_t)msg, r2);
    }
    return hs2_fast_write_body(msg);
}
