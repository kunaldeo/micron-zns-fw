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
    uint8_t  pad[2];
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

static inline uint32_t ack_hif_err_banks(uint32_t nlb) {
    /* ZERO-LPDDR4 fast path: ack valid 0x88000000 BANK1 notices strictly while bit 31 is set */
    uint32_t b1 = mmio_r(0xa12105acu);
    if (b1 == 0x88000000u) {
        uint32_t cnt = 0u;
        uint32_t lim = nlb + 64u;
        while (cnt < lim) {
            mmio_w(0xa12105acu, 0u);
            cnt++;
            uint32_t w0 = mmio_r(0xa12105acu);
            if ((int32_t)w0 >= 0) break;
        }
        return cnt;
    }
    volatile uint32_t *log = (volatile uint32_t *)0x4220E6D0u;
    for (uint32_t k = 0u; k < 64u; k++) {
        uint32_t w0 = mmio_r(0xa12105a0u);
        if ((int32_t)w0 >= 0) break;
        uint32_t w1 = mmio_r(0xa12105a4u);
        uint32_t w2 = mmio_r(0xa12105a8u);
        mmio_w(0xa12105a0u, 0u);
        log[0] = w0; log[1] = w1; log[2] = w2; log[3]++;
    }
    uint32_t cnt = 0u;
    for (uint32_t k = 0u; k < 64u; k++) {
        uint32_t w0 = (k == 0u) ? b1 : mmio_r(0xa12105acu);
        if ((int32_t)w0 >= 0) break;
        uint32_t w1 = mmio_r(0xa12105b0u);
        uint32_t w2 = mmio_r(0xa12105b4u);
        mmio_w(0xa12105acu, 0u);
        log[4] = w0; log[5] = w1; log[6] = w2; cnt++;
    }
    if (cnt) log[7] += cnt;
    return 0u;
}

__attribute__((section(".text.entry")))
uint32_t zns_hs1_entry(uint32_t a0, uint32_t a1) {
    (void)a1;
    volatile struct hs1_rd_ring *hr = (volatile struct hs1_rd_ring *)HS1_RING_ADDR;

    /* Suppress stock 0x7df4 unsolicited IPC reply on every tick */
    *(volatile uint8_t *)(a0 + 40u) = 0u;

    /* Clean self-unhook for --force-reload */
    if (hr->ctrl == 0xDEAD0000u) {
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
        hr->magic = HS1_RING_MAGIC;
    }
    hr->hb++;

    uint32_t max_inf = hr->max_inflight;
    if (max_inf == 0u) max_inf = 1u;
    if (max_inf > HS1_MAX_PEND) max_inf = HS1_MAX_PEND;

    uint32_t inf     = hr->in_flight;
    uint32_t loc_ops = 0u, loc_pgs = 0u, loc_err = 0u, loc_dma = 0u, loc_b1 = 0u;
    uint32_t loc_f   = 0u, loc_w4  = 0u;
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
            loc_f  = f;
            loc_w4 = w4;
            if (f >= 6u) {
                uint32_t done_nlb = (w3 >> 16) & 0x7Fu;
                loc_b1 += ack_hif_err_banks(done_nlb ? done_nlb : 1u);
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
                uint32_t cqa = HS1_FAST_RING_ADDR + 0x210u + ((cp & HS1_RING_MASK) << 3);
                uint32_t cw0 = (uint32_t)pend[match].slot_id |
                               ((uint32_t)pend[match].ctx_idx << 16) |
                               ((uint32_t)pend[match].is_q2 << 24);
                mmio_w(cqa + 0u, cw0);
                mmio_w(cqa + 4u, (w4 & 0xFFFFu) | (f << 16));
                pend[match].active = 0u;
                if (inf > 0u) inf--;
                loc_ops++;
                loc_pgs += pend[match].nlb;
                loc_dma += dt;
                cp++;
                __asm__ volatile ("dmb 3" ::: "memory");
                mmio_w(HS1_FAST_RING_ADDR + 8u, cp);
            } else {
                loc_err++;
            }
            hit = apex_r32() & 0xF0u;
        }

        /* 2. Submit newly queued SQEs from on-chip SRAM ring to APEX FIFO 2 up to max_inflight */
        uint32_t sp = mmio_r(HS1_FAST_RING_ADDR + 0u);
        while (sc != sp && inf < max_inf && (apex_r34() & 4u) != 0u) {
            uint32_t pslot = HS1_MAX_PEND;
            for (uint32_t i = 0u; i < HS1_MAX_PEND; i++) {
                if (!pend[i].active) { pslot = i; break; }
            }
            if (pslot >= HS1_MAX_PEND) break;
            __asm__ volatile ("dmb 3" ::: "memory");
            uint32_t sqa  = HS1_FAST_RING_ADDR + 16u + ((sc & HS1_RING_MASK) << 4);
            uint32_t dw1  = mmio_r(sqa + 0u);
            uint32_t dw2  = mmio_r(sqa + 4u);
            uint32_t dw3  = mmio_r(sqa + 8u);
            uint32_t meta = mmio_r(sqa + 12u);
            pend[pslot].slot_id = (uint16_t)(meta & 0xFFFFu);
            pend[pslot].ctx_idx = (uint8_t)((meta >> 16) & 0xFFu);
            pend[pslot].is_q2   = (uint8_t)((meta >> 24) & 1u);
            pend[pslot].nlb     = (uint8_t)((meta >> 25) & 0x7Fu);
            pend[pslot].t0      = timer_lo();
            pend[pslot].active  = 1u;
            inf++;
            sc++;
            mmio_w(HS1_FAST_RING_ADDR + 4u, sc);
            apex_push(0x40170053u, 2u);
            apex_push(dw1, 2u);
            apex_push(dw2, 2u);
            apex_push(dw3, 2u);
            apex_push(0u,  2u);
        }

        /* 3. Yield back to HS1 RTOS promptly when idle or after 200 us burst window */
        if (inf == 0u && sc == mmio_r(HS1_FAST_RING_ADDR + 0u)) break;
        if ((uint32_t)(timer_lo() - t_enter) >= 1600000u) break;
    }

    hr->in_flight = inf;
    if (loc_ops) {
        hr->ops_done   += loc_ops;
        hr->pages_done += loc_pgs;
        hr->dma_ticks  += loc_dma;
        hr->last_fifo   = loc_f;
        hr->last_w4     = loc_w4;
    }
    if (loc_b1) ((volatile uint32_t *)0x4220E6D0u)[7] += loc_b1;
    if (loc_err) hr->err_cnt += loc_err;
    return 0u;
}
