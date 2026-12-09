/* Permanent volatile ARC HS38 Core-1 (HS1) Auto-PRP PCIe Gen4 Read DMA worker (0x21111500).
 *
 * Hooked at HS1 IDRM handler table 0x20e99e2c (stock 0x20e92818), woken once via IPC 519
 * ("AA00" + "DA00") from zns_init_hw_ns1(). Stays resident cleanly without breaking HS0/VS
 * C1/C2 admin traffic (clears a0[40]=0 to suppress stock 0x7df4 unsolicited reply).
 *
 * Consumes chained N-BD Read requests from HS0 via lockless uncached DRAM2 ring at 0x4220E000,
 * submits 5-word packets to HS1 APEX FIFO 2 (dw0=0x40170053, stock MMIO profile 1), harvests
 * completions from FIFOs 4..7 (hardware auto-frees all N BDs and all N Pool-0 buffers!), and
 * publishes CQEs back to HS0. Supports 1..8 concurrent in-flight FIFO-2 packets via slot_id
 * matching in echoed FIFO-6 word 3. Cleanly self-unhooks on ctrl == 0xDEAD0000.
 */
#include <stdint.h>

#define HS1_RING_ADDR       0x4220E000u  /* Control & telemetry mailbox (boot/unhook/stats only!) */
#define HS1_FAST_RING_ADDR  0x10073900u  /* 784 B on-chip shared SRAM SQ/CQ ring (100% ld.di/st.di!) */
#define HS1_PEND_SRAM_ADDR  0x10073D00u  /* 96 B HS1-private cached SRAM pending table (4-tick!) */
#define HS1_CP_STATE_ADDR   0x10073D60u  /* 348 B HS1-private cached SRAM async DMAC CH1 copy state (<0x10074000!) */
#define HS1_CP_JOBS_ADDR    0x10074400u  /* 8 x 96 B = 768 B shared SRAM write-copy jobs (HS0->HS1, ld.di/st.di!) */
#define HS1_WR_PRIV_ADDR    0x10036000u  /* 1 KiB HS1-private cached SRAM wr_bds[8][32] (+0) & wr_bids[8][32] (+0x200) */
#define HS1_PRE_BID_ADDR    0x10030000u  /* 16 KiB shared SRAM HS1->HS2 zero-copy Foggy BIDs (st.di!) */
#define HS1_RING_MAGIC      0x48533152u  /* "HS1R" */
#define HS1_RING_STOPPED    0x53544F50u  /* "STOP" */
#define HS1_RING_MASK       31u
#define HS1_MAX_PEND        8u
#define HS1_TBL_IDRM        0x20e99e2cu
#define HS1_STOCK_IDRM      0x20e92818u
struct hs1_sqe {
    uint32_t dw0;
    uint32_t dw1;
    uint32_t dw2;
    uint32_t dw3;
    uint16_t slot_id;
    uint8_t  ctx_idx;
    uint8_t  is_q2;
    uint8_t  nlb;
    uint8_t  pad[3];
    uint32_t t_sub;
    uint32_t rsv;
};

struct hs1_cqe {
    uint16_t slot_id;
    uint8_t  ctx_idx;
    uint8_t  is_q2;
    uint8_t  nlb;
    uint8_t  fifo_id;
    uint16_t status;
    uint32_t dt_ticks;
    uint32_t w3;
};

struct hs1_pend_slot {
    uint32_t t0;
    uint16_t slot_id;
    uint8_t  ctx_idx;
    uint8_t  is_q2;
    uint8_t  nlb;
    uint8_t  active;
    uint8_t  is_wr;
    uint8_t  self_alloc;
};

struct hs1_cp_qent {
    uint16_t slot_id;
    uint8_t  ctx_idx;
    uint8_t  is_q2;
    uint8_t  nlb;
    uint8_t  fifo_id;
    uint16_t status;
};

struct hs1_cp_state {
    uint32_t q_head;
    uint32_t q_tail;
    uint32_t act;
    uint32_t pushed;
    uint32_t popped;
    uint32_t take;
    uint32_t keep_bids;
    uint32_t pre_slot;
    uint32_t off_wl;
    uint32_t err;
    uint32_t dst_lo;
    uint32_t d1_w1;
    uint32_t d1_w4;
    uint32_t t0;
    struct hs1_cp_qent cur;
    struct hs1_cp_qent q[8];
    uint16_t bids[32];
};

struct hs1_rd_ring {
    volatile uint32_t magic;
    volatile uint32_t ctrl;
    volatile uint32_t max_inflight;
    volatile uint32_t sq_prod;
    volatile uint32_t sq_cons;
    volatile uint32_t cq_prod;
    volatile uint32_t cq_cons;
    volatile uint32_t in_flight;
    volatile uint32_t ops_done;
    volatile uint32_t pages_done;
    volatile uint32_t err_cnt;
    volatile uint32_t bd_fail;
    volatile uint32_t dma_ticks;
    volatile uint32_t last_fifo;
    volatile uint32_t hb;
    volatile uint32_t last_w4;
    struct hs1_sqe       sq[32];
    struct hs1_cqe       cq[32];
    struct hs1_pend_slot pend[HS1_MAX_PEND];
};

static inline uint32_t timer_lo(void) {
    uint32_t v;
    __asm__ volatile ("lr %0, [0x21]" : "=r"(v) :: "memory");
    return v;
}

static inline uint32_t apex_r32(void) {
    uint32_t v;
    __asm__ volatile ("mov %0, r32" : "=r"(v) :: "memory");
    return v;
}
static inline uint32_t apex_r36(void) {
    uint32_t v;
    __asm__ volatile ("mov %0, r36" : "=r"(v) :: "memory");
    return v;
}

static inline uint32_t apex_r34(void) {
    uint32_t v;
    __asm__ volatile ("mov %0, r34" : "=r"(v) :: "memory");
    return v;
}
static inline void apex_push(uint32_t val, uint32_t fifo) {
    register uint32_t r0 __asm__("r0") = val;
    register uint32_t r1 __asm__("r1") = fifo;
    __asm__ volatile (".short 0x3800, 0x007e" :: "r"(r0), "r"(r1) : "memory");
}

static inline uint32_t apex_pop(uint32_t fifo) {
    register uint32_t r2 __asm__("r2") = fifo;
    __asm__ volatile (".short 0x3a2f, 0x0080" : "+r"(r2) :: "memory");
    return r2;
}

static inline uint32_t mmio_r(uint32_t a) {
    uint32_t v;
    __asm__ volatile ("ld.di %0, [%1]" : "=r"(v) : "r"(a) : "memory");
    return v;
}

static inline void mmio_w(uint32_t a, uint32_t v) {
    __asm__ volatile ("st.di %0, [%1]" :: "r"(v), "r"(a) : "memory");
}

static __attribute__((noinline)) void hs1_free_arr(uint32_t port, const uint16_t *arr, uint32_t n) {
    for (uint32_t k = 0u; k < n; k++) mmio_w(port, (uint32_t)arr[k]);
}

static __attribute__((noinline)) uint32_t hs1_emit_cqe(uint32_t cp, uint32_t cw0, uint32_t cw1) {
    uint32_t cqa = HS1_FAST_RING_ADDR + 0x210u + ((cp & HS1_RING_MASK) << 3);
    mmio_w(cqa + 0u, cw0);
    mmio_w(cqa + 4u, cw1);
    cp++;
    __asm__ volatile ("dmb 3" ::: "memory");
    mmio_w(HS1_FAST_RING_ADDR + 8u, cp);
    return cp;
}

static __attribute__((noinline)) uint32_t ack_hif_err_banks(uint32_t nlb) {
    uint32_t lim = nlb + 64u, cnt = 0u;
    while (cnt < lim && (int32_t)mmio_r(0xa12105acu) < 0) { mmio_w(0xa12105acu, 0u); cnt++; }
    for (uint32_t k = 0u; k < 64u && (int32_t)mmio_r(0xa12105a0u) < 0; k++) mmio_w(0xa12105a0u, 0u);
    return cnt;
}

static __attribute__((noinline)) uint32_t hs1_pop_alloc(uint32_t is_bd) {
    for (uint32_t sp = 0u; sp < 256u; sp++) {
        if (is_bd ? ((apex_r36() & 0x01000000u) != 0u) : ((apex_r32() & 0x40000000u) != 0u)) {
            return apex_pop(is_bd ? 0x20u : 0x1eu) & 0x7FFFu;
        }
    }
    return 0xFFFFu;
}

__attribute__((section(".text.entry")))
uint32_t zns_hs1_entry(uint32_t a0, uint32_t a1) {
    (void)a1;
    volatile struct hs1_rd_ring *hr = (volatile struct hs1_rd_ring *)HS1_RING_ADDR;

    /* Suppress stock 0x7df4 unsolicited IPC reply on every tick */
    *(volatile uint8_t *)(a0 + 40u) = 0u;

    struct hs1_cp_state *cpst = (struct hs1_cp_state *)HS1_CP_STATE_ADDR;

    /* Clean self-unhook for --force-reload */
    if (hr->ctrl == 0xDEAD0000u) {
        cpst->act = 0u;
        *(volatile uint8_t *)(a0 + 0u) = 0u;
        *(volatile uint32_t *)HS1_TBL_IDRM = HS1_STOCK_IDRM;
        hr->magic = HS1_RING_STOPPED;
        __asm__ volatile (
            "sr 1, [0x4b]\n"
            "dsync\n"
            "sr 0, [0x10]\n"
            "nop\n nop\n nop\n"
            ::: "memory"
        );
        return 0u;
    }

    /* Stay resident in HS1 IDRM poll loop */
    *(volatile uint8_t *)(a0 + 0u) = 1u;
    uint32_t flags = *(volatile uint32_t *)(a0 + 0x40u);
    *(volatile uint32_t *)(a0 + 0x40u) = (flags & ~3u) | 1u;
    struct hs1_pend_slot *pend = (struct hs1_pend_slot *)HS1_PEND_SRAM_ADDR;
    if (hr->magic != HS1_RING_MAGIC) {
        for (uint32_t i = 0u; i < HS1_MAX_PEND; i++) pend[i].active = 0u;
        cpst->q_head = 0u;
        cpst->q_tail = 0u;
        cpst->act    = 0u;
        hr->magic = HS1_RING_MAGIC;
    }
    /* Mask HS1 APEX FIFO 15 (DMAC CH 1 RX) IRQ on HS1 (0xa002203c) if set so 0x3c40 never steals completions */
    uint32_t irq_en = mmio_r(0xa002203cu);
    if ((irq_en & 0x8000u) != 0u) {
        mmio_w(0xa002203cu, irq_en & ~0x8000u);
        __asm__ volatile ("dsync" ::: "memory");
    }
    hr->hb++;

    uint32_t max_inf = hr->max_inflight;
    if (max_inf == 0u) max_inf = 1u;
    if (max_inf > HS1_MAX_PEND) max_inf = HS1_MAX_PEND;
    uint32_t inf     = hr->in_flight;
    uint32_t loc_ops = 0u, loc_pgs = 0u, loc_err = 0u, loc_dma = 0u;
    uint32_t loc_cp_ops = 0u, loc_cp_ticks = 0u, loc_cp_err = 0u;
    uint32_t sc      = mmio_r(HS1_FAST_RING_ADDR + 4u);
    uint32_t cp      = mmio_r(HS1_FAST_RING_ADDR + 8u);
    uint32_t t_enter = timer_lo();
    for (;;) {
        /* 1. Harvest any completed Auto-PRP DMA packets from FIFOs 4..7 */
        uint32_t hit = apex_r32() & 0xF0u;
        while (hit) {
            uint32_t f = 4u;
            while (f <= 7u && (hit & (1u << f)) == 0u) f++;
            uint32_t w0 = apex_pop(f);
            uint32_t w1 = apex_pop(f);
            uint32_t w2 = 0u, w3 = 0u, w4 = 0u;
            if (f >= 6u) {
                w2 = apex_pop(f);
                w3 = apex_pop(f);
                w4 = apex_pop(f);
            }
            (void)w0; (void)w1; (void)w2;
            if (f >= 6u) {
                uint32_t done_nlb = (w3 >> 16) & 0x7Fu;
                (void)ack_hif_err_banks(done_nlb ? done_nlb : 1u);
            }

            /* Match to pending slot: FIFO 4/5 encodes slot_id in w0[31:23], FIFO 6/7 in w3[31:23] */
            uint32_t match = HS1_MAX_PEND;
            uint32_t done_slot = (f >= 6u) ? (w3 >> 23) : (w0 >> 23);
            for (uint32_t i = 0u; i < HS1_MAX_PEND; i++) {
                if (pend[i].active && pend[i].slot_id == (uint16_t)done_slot) {
                    match = i;
                    break;
                }
            }

            if (match < HS1_MAX_PEND) {
                uint32_t dt = timer_lo() - pend[match].t0;
                uint32_t st16 = (f >= 6u ? w4 : w1) & 0xFFFFu;
                uint32_t ci   = pend[match].ctx_idx;
                uint32_t nlb_m = pend[match].nlb;
                if (pend[match].is_wr && pend[match].self_alloc && ci < 8u) {
                    hs1_free_arr(0xa305007cu, (const uint16_t *)(HS1_WR_PRIV_ADDR + (ci << 6)), nlb_m);
                }
                uint32_t dst_lo = (pend[match].is_wr && f < 6u && ci < 8u && (uint32_t)(cpst->q_tail - cpst->q_head) < 8u)
                    ? mmio_r(HS1_CP_JOBS_ADDR + ci * 96u) : 0u;
                if (dst_lo != 0u) {
                    struct hs1_cp_qent *qe = &cpst->q[cpst->q_tail & 7u];
                    qe->slot_id = pend[match].slot_id;
                    qe->ctx_idx = (uint8_t)ci;
                    qe->is_q2   = pend[match].is_q2;
                    qe->nlb     = (uint8_t)nlb_m;
                    qe->fifo_id = (uint8_t)f;
                    qe->status  = (uint16_t)st16;
                    cpst->q_tail++;
                } else {
                    uint32_t err_bit = 0u;
                    if (pend[match].is_wr && pend[match].self_alloc && ci < 8u) {
                        hs1_free_arr(0xa3040000u, (const uint16_t *)(HS1_WR_PRIV_ADDR + 0x200u + (ci << 6)), nlb_m);
                        err_bit = 0x40000000u;
                    }
                    uint32_t cw0 = err_bit | (uint32_t)pend[match].slot_id |
                                   ((uint32_t)pend[match].is_wr << 15) | (ci << 16) |
                                   ((uint32_t)pend[match].is_q2 << 24);
                    cp = hs1_emit_cqe(cp, cw0, st16 | (f << 16));
                }
                pend[match].active = 0u;
                if (inf > 0u) inf--;
                loc_ops++;
                loc_pgs += nlb_m;
                loc_dma += dt;
            } else {
                loc_err++;
            }
            hit = apex_r32() & 0xF0u;
        }

        /* 1b. Non-blocking async DMAC CH 1 (APEX FIFO 14/15) Pool-0 SRAM -> LPDDR4 FOGGY_BUF copy! */
        if (!cpst->act && cpst->q_head != cpst->q_tail) {
            cpst->cur = cpst->q[cpst->q_head & 7u];
            cpst->q_head++;
            uint32_t ja = HS1_CP_JOBS_ADDR + (uint32_t)cpst->cur.ctx_idx * 96u;
            cpst->dst_lo = mmio_r(ja + 0u);
            cpst->d1_w1  = mmio_r(ja + 4u);
            cpst->d1_w4  = mmio_r(ja + 8u);
            uint32_t tk_raw = mmio_r(ja + 12u);
            cpst->keep_bids = (tk_raw >> 31) & 1u;
            cpst->pre_slot  = (tk_raw >> 8) & 0xFFu;
            cpst->off_wl    = (tk_raw >> 16) & 0x3Fu;
            uint32_t tk     = tk_raw & 0xFFu;
            if (tk > 32u) tk = 32u;
            cpst->take      = tk;
            uint16_t *wbids = (uint16_t *)(HS1_WR_PRIV_ADDR + 0x200u + ((uint32_t)cpst->cur.ctx_idx << 6));
            for (uint32_t k = 0u; k < tk; k++) cpst->bids[k] = wbids[k];
            cpst->pushed = 0u;
            cpst->popped = 0u;
            cpst->err    = 0u;
            cpst->t0     = timer_lo();
            cpst->act    = 1u;
        }
        if (cpst->act) {
            while (cpst->pushed < cpst->take && (cpst->pushed - cpst->popped) < 12u && (apex_r34() & 0x4000u) != 0u) {
                uint32_t idx = cpst->pushed;
                uint32_t bid = cpst->bids[idx];
                apex_push(cpst->dst_lo + (idx << 12), 14u);
                apex_push(cpst->d1_w1, 14u);
                apex_push(bid << 28, 14u);
                apex_push((bid >> 4) | 0x00040000u | ((idx & 0xFu) << 22), 14u);
                apex_push(cpst->d1_w4, 14u);
                cpst->pushed++;
            }
            while (cpst->popped < cpst->pushed && (apex_r32() & 0x8000u) != 0u) {
                for (uint32_t w = 0u; w < 10u; w++) {
                    uint32_t v = apex_pop(15u);
                    if ((w == 4u && (v & 0x0FE00000u) != 0u) || (w == 9u && (v & 0x08000000u) != 0u)) cpst->err = 1u;
                }
                cpst->popped++;
            }
            if (cpst->popped == cpst->take) {
                uint32_t copied_bit = 0x40000000u;
                if (!cpst->err) {
                    if (cpst->keep_bids && cpst->pre_slot < 128u) {
                        uint32_t dst_a = HS1_PRE_BID_ADDR + (cpst->pre_slot << 7) + (cpst->off_wl << 1);
                        uint32_t pairs = cpst->take >> 1;
                        for (uint32_t p = 0u; p < pairs; p++) {
                            mmio_w(dst_a + (p << 2), (uint32_t)cpst->bids[p << 1] | ((uint32_t)cpst->bids[(p << 1) + 1u] << 16));
                        }
                    } else {
                        hs1_free_arr(0xa3040000u, cpst->bids, cpst->take);
                    }
                    copied_bit = 0x80000000u;
                    loc_cp_ops++;
                    loc_cp_ticks += (timer_lo() - cpst->t0);
                } else {
                    hs1_free_arr(0xa3040000u, cpst->bids, cpst->take);
                    loc_cp_err++;
                }
                uint32_t cw0 = copied_bit | (uint32_t)cpst->cur.slot_id | 0x8000u |
                               ((uint32_t)cpst->cur.ctx_idx << 16) | ((uint32_t)cpst->cur.is_q2 << 24);
                cp = hs1_emit_cqe(cp, cw0, (uint32_t)cpst->cur.status | ((uint32_t)cpst->cur.fifo_id << 16));
                cpst->act = 0u;
            }
        }
        /* 2. Submit newly queued SQEs from on-chip SRAM ring to APEX FIFO 2 (Read) or FIFO 3 (Write) */
        uint32_t sp = mmio_r(HS1_FAST_RING_ADDR + 0u);
        while (sc != sp && inf < max_inf) {
            __asm__ volatile ("dmb 3" ::: "memory");
            uint32_t sqa   = HS1_FAST_RING_ADDR + 16u + ((sc & HS1_RING_MASK) << 4);
            uint32_t meta  = mmio_r(sqa + 12u);
            uint32_t is_wr = (meta >> 15) & 1u;
            if ((apex_r34() & (is_wr ? 8u : 4u)) == 0u) break;
            uint32_t pslot = HS1_MAX_PEND;
            for (uint32_t i = 0u; i < HS1_MAX_PEND; i++) {
                if (!pend[i].active) { pslot = i; break; }
            }
            if (pslot >= HS1_MAX_PEND) break;
            uint32_t dw1 = mmio_r(sqa + 0u);
            uint32_t dw2 = mmio_r(sqa + 4u);
            uint32_t dw3 = mmio_r(sqa + 8u);
            uint32_t slot_id = meta & 0x7FFFu;
            uint32_t ci      = (meta >> 16) & 0xFFu;
            uint32_t nlb_s   = (meta >> 25) & 0x7Fu;
            uint32_t self_al = (is_wr && (dw3 & 0xFFFFu) == 0xFFFFu && ci < 8u) ? 1u : 0u;
            if (self_al) {
                uint16_t *wbds  = (uint16_t *)(HS1_WR_PRIV_ADDR + (ci << 6));
                uint16_t *wbids = (uint16_t *)(HS1_WR_PRIV_ADDR + 0x200u + (ci << 6));
                uint32_t ok = 1u;
                for (uint32_t k = 0u; k < nlb_s; k++) {
                    uint32_t bd  = hs1_pop_alloc(1u);
                    uint32_t bid = (bd < 6144u) ? hs1_pop_alloc(0u) : 0xFFFFu;
                    if (bd >= 6144u || bid >= 2970u) {
                        if (bd < 6144u)  mmio_w(0xa305007cu, bd);
                        if (bid < 2970u) mmio_w(0xa3040000u, bid);
                        hs1_free_arr(0xa305007cu, wbds, k);
                        hs1_free_arr(0xa3040000u, wbids, k);
                        ok = 0u;
                        break;
                    }
                    wbds[k]  = (uint16_t)bd;
                    wbids[k] = (uint16_t)bid;
                }
                if (!ok) {
                    sc++;
                    mmio_w(HS1_FAST_RING_ADDR + 4u, sc);
                    cp = hs1_emit_cqe(cp, 0x40000000u | slot_id | 0x8000u | (ci << 16) | (((meta >> 24) & 1u) << 24), 0xFFF9u);
                    loc_err++;
                    continue;
                }
                uint32_t slba_hi_6 = dw2 & 0x3Fu;
                for (uint32_t k = 0u; k < nlb_s; k++) {
                    uint32_t cur     = wbds[k];
                    uint32_t next_bd = (k + 1u < nlb_s) ? (uint32_t)wbds[k + 1u] : 0xFFFFu;
                    uint32_t base    = 0xa2300000u + cur * 20u;
                    mmio_w(base + 0u,  dw1 + k);
                    mmio_w(base + 4u,  0x10000000u | slba_hi_6);
                    mmio_w(base + 8u,  (next_bd << 16) | (uint32_t)wbids[k]);
                    mmio_w(base + 12u, (slot_id << 15) | 0x20u);
                    mmio_w(base + 16u, (k == 0u) ? nlb_s : 0u);
                }
                (void)mmio_r(0xa2300000u + (uint32_t)wbds[nlb_s - 1u] * 20u + 16u);
                __asm__ volatile ("dsync" ::: "memory");
                dw3 = (dw3 & 0xFFFF0000u) | (uint32_t)wbds[0];
            }
            pend[pslot].slot_id    = (uint16_t)slot_id;
            pend[pslot].is_wr      = (uint8_t)is_wr;
            pend[pslot].self_alloc = (uint8_t)self_al;
            pend[pslot].ctx_idx    = (uint8_t)ci;
            pend[pslot].is_q2      = (uint8_t)((meta >> 24) & 1u);
            pend[pslot].nlb        = (uint8_t)nlb_s;
            pend[pslot].t0         = timer_lo();
            pend[pslot].active     = 1u;
            inf++;
            sc++;
            mmio_w(HS1_FAST_RING_ADDR + 4u, sc);
            uint32_t pf = is_wr ? 3u : 2u;
            apex_push(is_wr ? 0x40130057u : 0x40170053u, pf);
            apex_push(dw1, pf);
            apex_push(dw2, pf);
            apex_push(dw3, pf);
            apex_push(0u,  pf);
        }
        /* 3. Yield back to HS1 RTOS promptly when idle or after 2 ms burst window */
        if (inf == 0u && !cpst->act && cpst->q_head == cpst->q_tail && sc == mmio_r(HS1_FAST_RING_ADDR + 0u)) break;
        if ((uint32_t)(timer_lo() - t_enter) >= 1600000u) break;
    }

    hr->in_flight = inf;
    if (loc_ops) {
        hr->ops_done   += loc_ops;
        hr->pages_done += loc_pgs;
        hr->dma_ticks  += loc_dma;
    }
    volatile uint32_t *lg = (volatile uint32_t *)0x4220E6D0u;
    if (loc_cp_ops) { lg[8] += loc_cp_ops; lg[9] += loc_cp_ticks; }
    if (loc_cp_err) lg[10] += loc_cp_err;
    if (loc_err) hr->err_cnt += loc_err;
    return 0u;
}
