#include <stdint.h>

/* Verified HS3 ICCM & high DRAM functions from G0ZZ0008 HS3_EM1_high.asm + unpacked HS3 ICCM */
typedef uint32_t (*fn_u32_0)(void);
typedef uint32_t (*fn_u32_1)(uint32_t);
typedef uint32_t (*fn_u32_2)(uint32_t, uint32_t);
typedef uint32_t (*fn_u32_7)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
typedef uint32_t (*fn_u32_5)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
typedef void     (*fn_void_0)(void);
typedef void     (*fn_void_1)(uint32_t);
typedef void     (*fn_void_2)(uint32_t, uint32_t);
typedef void     (*fn_void_3)(uint32_t, uint32_t, uint32_t);
typedef void     (*fn_void_5)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

#define HS3_GET_DIE_ID        ((fn_u32_1)0x0000c050)
#define HS3_CHECK_BLK         ((fn_u32_2)0x00004940)
#define HS3_GET_PLANES        ((fn_u32_0)0x0000c0a4)
#define HS3_BUILD_DESC        ((fn_void_5)0x0000c378)
#define HS3_SUBMIT_DESC       ((fn_u32_5)0x0000d0b8)
#define HS3_SUBMIT_SLC_READ   ((fn_u32_7)0x0000da78)
#define HS3_SUBMIT_QLC_READ   ((fn_u32_7)0x0000de58)
#define HS3_GET_OUTSTANDING   ((fn_u32_0)0x00006a04)
#define HS3_INC_OUTSTANDING   ((fn_void_0)0x00006a10)
#define HS3_DEC_OUTSTANDING   ((fn_void_0)0x000069f4)
#define HS3_GET_TAG_USED      ((fn_u32_1)0x00007184)
#define HS3_GET_BD_USED       ((fn_u32_1)0x00007248)
#define HS3_FREE_BD           ((fn_void_1)0x000072c0)
#define HS3_FREE_REQ_DESC     ((fn_void_1)0x00007178)
#define HS3_IPC_ALLOC         ((fn_u32_1)0x00001448)
#define HS3_IPC_SEND          ((fn_void_3)0x000021b8)
#define HS3_ORIG_READ_DIRECT  ((fn_u32_2)0x20f9a190)
#define RETRY_DIAG_ADDR       0x42207900u  /* cleanly above HS2_RING [0x42207040..0x42207840) */
#define BATCH_STATS_ADDR      0x42210A00u
/* Lockless uncached HS3 -> HS0 completion ring (256 x 16 B, coalesced IPC 294 doorbell)
 * + 32-slot x 128 B HS0 -> HS3 batched read submission ring (up to 12 pages per single IPC 1030!) */
#define HS3_RING_BASE         0x10070000u  /* 12.3 KiB on-chip shared SRAM 512-CQE ring (100% ld.di/st.di!) */
#define HS3_RING_SIZE         512u
#define HS3_RING_MASK         (HS3_RING_SIZE - 1u)
#define HS3_BATCH_RING_BASE   0x10073040u  /* 2.1 KiB on-chip shared SRAM batch ring (100% ld.di/st.di!) */
#define HS3_BATCH_SLOTS       16u
#define HS3_BATCH_MAX_ITEMS   16u
#define HR_HEAD               (HS3_RING_BASE + 0u)
#define HR_TAIL               (HS3_RING_BASE + 4u)
#define HR_DB_ARMED           (HS3_RING_BASE + 8u)
#define HR_RX_CNT             (HS3_RING_BASE + 12u)
#define HR_BATCH_RX           (HS3_RING_BASE + 16u)
#define HR_BATCH_TX           (HS3_RING_BASE + 20u)
#define HR_TX_DB              (HS3_RING_BASE + 24u)
#define HR_ASSERT_ID          (HS3_RING_BASE + 28u)
#define HR_ASSERT_PC          (HS3_RING_BASE + 32u)
#define HR_HB                 (HS3_RING_BASE + 36u)
#define HR_LAST_OP            (HS3_RING_BASE + 40u)
#define HR_PAD0               (HS3_RING_BASE + 44u)
#define HR_PAD2               (HS3_RING_BASE + 52u)
#define HR_PAD3               (HS3_RING_BASE + 56u)
#define HR_PAD4               (HS3_RING_BASE + 60u)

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
    uint16_t ch_ce_lun; /* ch[3:0] | (ce[2:0] << 4) | (lun[1:0] << 8) | (is_qlc << 15) */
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

/* Unused HS3 DCCM callback slot (class 0x19; verified entry.id==0x19, entry.fn==0x0) */
#define HS3_CB_CLASS          0x19u
#define HS3_CB_SLOT_ADDR      0x80005f04u

static inline uint32_t mmio_read32(uint32_t addr) {
    uint32_t v;
    __asm__ volatile ("ld.di %0, [%1]" : "=r"(v) : "r"(addr) : "memory");
    return v;
}

static inline void mmio_write32(uint32_t addr, uint32_t val) {
    __asm__ volatile ("st.di %0, [%1]" :: "r"(val), "r"(addr) : "memory");
}
#define mmio_r(base, off) ({ uint32_t _v; __asm__ volatile ("ld.di %0, [%1, %2]" : "=r"(_v) : "r"((uint32_t)(base)), "i"(off) : "memory"); _v; })
#define mmio_w(base, off, val) do { __asm__ volatile ("st.di %0, [%1, %2]" :: "r"((uint32_t)(val)), "r"((uint32_t)(base)), "i"(off) : "memory"); } while (0)

static inline uint32_t hs3_tlo(void) {
    uint32_t v;
    __asm__ volatile ("lr %0, [0x21]" : "=r"(v) :: "memory");
    return v;
}


__attribute__((noinline))
static void hs3_assert_logger(uint32_t assert_id) {
    uint32_t ret_pc = (uint32_t)__builtin_return_address(0);
    register uint32_t sp_v __asm__("sp");
    uint32_t hrb = HS3_RING_BASE;
    mmio_w(hrb, 28, assert_id ? assert_id : *(volatile uint32_t *)0x80000008u);
    mmio_w(hrb, 32, ret_pc);
    mmio_w(hrb, 48, *(volatile uint32_t *)(sp_v + 0u));
    mmio_w(hrb, 52, *(volatile uint32_t *)(sp_v + 4u));
    mmio_w(hrb, 56, *(volatile uint32_t *)(sp_v + 8u));
    mmio_w(hrb, 60, *(volatile uint32_t *)(sp_v + 12u));
    mmio_w(hrb, 40, mmio_r(hrb, 40) | 0xDEAD0000u);
    __asm__ volatile ("dsync" ::: "memory");
    for (;;) { __asm__ volatile ("nop"); }
}

static int hs3_send_ipc294(uint16_t st, uint8_t raw_st, uint8_t tag_byte, uint8_t gen) {
    uint8_t *reply = (uint8_t *)HS3_IPC_ALLOC(1u);
    if (!reply) return 0;
    *(uint16_t *)(reply + 0) = st;
    reply[2] = raw_st;
    reply[3] = 0u;
    reply[4] = 0x5Au;
    reply[5] = 0xA5u;
    reply[6] = gen;
    reply[7] = tag_byte;
    HS3_IPC_SEND(294u, (uint32_t)reply, 8u);
    return 1;
}

static __attribute__((noinline)) void hs3_push_cqe_ex(const uint16_t bids[4], uint32_t p0_w0, uint32_t p0_w1,
                                                      uint16_t st, uint8_t raw_st, uint8_t tag, uint8_t gen, uint8_t ok) {
    uint32_t irq_st;
    __asm__ volatile ("clri %0" : "=r"(irq_st) :: "memory");
    uint32_t hrb = HS3_RING_BASE;
    uint32_t t = mmio_r(hrb, 4);
    uint32_t ca = hrb + 64u + (t & HS3_RING_MASK) * 24u;
    mmio_w(ca, 0,  (uint32_t)bids[0] | ((uint32_t)bids[1] << 16));
    mmio_w(ca, 4,  (uint32_t)bids[2] | ((uint32_t)bids[3] << 16));
    mmio_w(ca, 8,  (uint32_t)st | ((uint32_t)raw_st << 16) | ((uint32_t)tag << 24));
    mmio_w(ca, 12, (uint32_t)gen | ((uint32_t)ok << 8));
    mmio_w(ca, 16, p0_w0);
    mmio_w(ca, 20, p0_w1);
    __asm__ volatile ("dmb 3" ::: "memory");
    mmio_w(hrb, 4, t + 1u);
    __asm__ volatile ("dmb 3" ::: "memory");
    uint32_t need_db = 0u;
    if (mmio_r(hrb, 8) == 0u) {
        mmio_w(hrb, 8, 1u);
        __asm__ volatile ("dmb 3" ::: "memory");
        need_db = 1u;
    }
    __asm__ volatile ("seti %0" :: "r"(irq_st) : "memory");
    if (need_db) {
        if (!hs3_send_ipc294(0u, 0u, 0xBFu, 0u)) {
            mmio_w(hrb, 8, 0u);
            __asm__ volatile ("dmb 3" ::: "memory");
        }
    }
}
static inline void hs3_push_cqe_and_ring(const uint16_t bids[4], uint16_t st, uint8_t raw_st,
                                         uint8_t tag, uint8_t gen, uint8_t ok) {
    hs3_push_cqe_ex(bids, 0xFFFFFFFFu, 0xFFFFFFFFu, st, raw_st, tag, gen, ok);
}
/* Invoked by HS3 completion dispatcher when hardware NAND read finishes (class 0x19) */
__attribute__((noinline))
static void hs3_fast_read_done(uint8_t *st_info, uint32_t *req_rec) {
    uint8_t  raw_st    = st_info[2];
    uint32_t ctx       = req_rec[2];
    uint8_t  tag       = (uint8_t)(ctx & 0xFFu);
    uint8_t  gen       = (uint8_t)((ctx >> 8) & 0xFFu);
    uint32_t was_retry = (ctx >> 16) & 1u;
    uint32_t *r17      = (uint32_t *)req_rec[0];
    uint16_t *bd_arr   = (uint16_t *)((uint8_t *)r17 + 0x0Cu);

    uint32_t ok = (raw_st == 0u || raw_st == 4u) &&
                  (bd_arr[0] != 0xFFFFu) && (bd_arr[1] != 0xFFFFu) &&
                  (bd_arr[2] != 0xFFFFu) && (bd_arr[3] != 0xFFFFu);
    if (ok && (ctx & (1u << 17)) && !was_retry) {
        (*(volatile uint32_t *)0x8000b13cu)--;
        uint8_t ok_c = (ctx & (1u << 18)) ? 3u : 2u;
        hs3_push_cqe_ex(bd_arr, r17[5], r17[6], 0u, raw_st, tag, gen, ok_c);
        return;
    }
    uint16_t err_code = ok ? 0u : (uint16_t)(0xFF00u | raw_st);
    uint16_t bids[4];
    for (uint32_t cw = 0; cw < 4u; cw++) {
        uint16_t bd = bd_arr[cw];
        if (bd == 0xFFFFu) {
            bids[cw] = 0xFFFFu;
            continue;
        }
        uint16_t buf_id = (uint16_t)(mmio_read32(0xa2300008u + (uint32_t)bd * 20u) & 0xFFFFu);
        if (ok) {
            bids[cw] = buf_id;
        } else {
            uint32_t baddr = 0x20000000u + (uint32_t)buf_id * 0x1300u;
            for (uint32_t m = 0x1000u; m < 0x1300u; m += 4u) {
                mmio_write32(baddr + m, 0u);
            }
            mmio_write32(0xa3040000u, (uint32_t)buf_id);
            bids[cw] = 0xFFFFu;
        }
        HS3_FREE_BD((uint32_t)bd);
    }
    (*(volatile uint32_t *)0x8000b13cu)--;
    hs3_push_cqe_and_ring(bids, err_code, raw_st, tag, gen, (uint8_t)ok);
}

static uint32_t hs3_fast_submit_one(uint32_t *desc, uint32_t ctx, uint32_t ch);
static void hs3_submit_one_read(uint32_t ch, uint32_t ce, uint32_t lun, uint32_t blk,
                                uint32_t npg, uint32_t is_qlc, uint32_t use_retry,
                                uint8_t tag, uint8_t gen, uint32_t fast_mode) {
    static const uint16_t bad_bids[4] = { 0xFFFFu, 0xFFFFu, 0xFFFFu, 0xFFFFu };
    uint32_t die_id = (lun << 6) | (ce << 3) | ch;
    if (HS3_CHECK_BLK(die_id & 0xFFFFu, blk) != 0u) {
        hs3_push_cqe_and_ring(bad_bids, 0xFFFCu, 0xFEu, tag, gen, 0u);
        return;
    }
    uint32_t pba_lo = (die_id << 26) | (((blk >> 2) << 16) & 0x03FF0000u) |
                      ((npg << 4) & 0xFFF0u) | ((blk & 3u) << 2);
    uint32_t pba_hi = (die_id >> 6) & 0x3u;
    uint32_t ctx    = (uint32_t)tag | ((uint32_t)gen << 8) | (use_retry << 16);

    if (use_retry) {
        uint32_t p0_lim = mmio_read32(0xa304000cu) & 0x7FFFu;
        if (p0_lim < 256u) p0_lim = 512u;
        if ((HS3_GET_TAG_USED(0u) + 1u) >= 489u ||
            (HS3_GET_BD_USED(0u) + 4u) > p0_lim ||
            HS3_GET_OUTSTANDING() >= 488u) {
            hs3_push_cqe_and_ring(bad_bids, 0xFFFBu, 0xFDu, tag, gen, 0u);
            return;
        }
    }
    uint32_t rc;
    if (is_qlc && !use_retry && (fast_mode & 2u)) {
        uint32_t sc[18];
        sc[0] = pba_lo;
        sc[1] = pba_hi;
        HS3_BUILD_DESC((uint32_t)&sc[2], (uint32_t)&sc[0], 1u, 0u, 3u);
        uint32_t ctx_f = ctx | (1u << 17) | (1u << 18);
        rc = hs3_fast_submit_one(&sc[2], ctx_f, ch);
    } else {
        rc = is_qlc
            ? HS3_SUBMIT_QLC_READ(pba_lo, pba_hi, HS3_CB_CLASS, ctx, 0u, use_retry, 3u)
            : HS3_SUBMIT_SLC_READ(pba_lo, pba_hi, HS3_CB_CLASS, ctx, 0u, 0u, 3u);
    }
    if (rc == 0x60010000u) {
        (*(volatile uint32_t *)0x8000b13cu)++;
    } else {
        mmio_write32(HR_PAD2, mmio_read32(HR_PAD2) + 1u);
        mmio_write32(HR_PAD3, rc);
        hs3_push_cqe_and_ring(bad_bids, 0xFFFCu, (uint8_t)(rc & 0xFFu), tag, gen, 0u);
    }
}

/* Submit a 2-plane or 4-plane grouped QLC read (64 KiB in ONE NAND tR sense!) via stock 0xc378 + 0xd0b8.
 * EM1 0x73e4/0x78ec/0x7aa8 recognizes DW1[10:7] = ((count-1)<<9) | (ord<<7) and DW2[25:22] = 0xF ^ pl_mask.
 * Returns 1 if grouped submit succeeded, 0 to fall back cleanly to independent single-plane reads. */
__attribute__((noinline))
static uint32_t hs3_fast_submit_one(uint32_t *desc, uint32_t ctx, uint32_t ch) {
    uint32_t req_id = ((fn_u32_1)0x00006e68u)(0x14u);
    if (req_id == 0xFFFFu) return 0x60010002u;
    desc[1] = (desc[1] & ~0x003FF000u) | ((req_id & 0x3FFu) << 12);
    uint32_t *sdesc  = (uint32_t *)(0x10042d40u + (req_id << 6));
    uint16_t *bd_dst = (uint16_t *)&desc[3];
    uint16_t *p0_dst = (uint16_t *)&sdesc[5];
    for (uint32_t cw = 0u; cw < 4u; cw++) {
        uint32_t bd = ((fn_u32_1)0x00006eb8u)(0x12u);
        if (bd == 0xFFFFu) {
            ((fn_void_2)0x0000ccb8u)((uint32_t)desc, cw);
            return 0x60010003u;
        }
        uint32_t bid = ((fn_u32_2)0x00007198u)(0u, 0x11u);
        if (bid == 0xFFFFu) {
            HS3_FREE_BD(bd);
            ((fn_void_2)0x0000ccb8u)((uint32_t)desc, cw);
            return 0x60010004u;
        }
        uint32_t ba = 0xa2300000u + bd * 20u;
        mmio_w(ba, 0,  0u);
        mmio_w(ba, 4,  0x10900040u);
        mmio_w(ba, 8,  bid);
        mmio_w(ba, 12, 0x20u);
        mmio_w(ba, 16, bid);
        bd_dst[cw] = (uint16_t)bd;
        p0_dst[cw] = (uint16_t)bid;
    }
    (void)mmio_r(0xa2300000u + (uint32_t)bd_dst[3] * 20u, 16);
    __asm__ volatile ("dsync" ::: "memory");
    uint32_t d0 = desc[0], d1 = desc[1], d2 = desc[2], d3 = desc[3], d4 = desc[4];
    sdesc[0] = d0; sdesc[1] = d1; sdesc[2] = d2; sdesc[3] = d3; sdesc[4] = d4;
    uint32_t *srec = (uint32_t *)(0x1004f760u + req_id * 12u);
    /* Match stock 0x4aa0 publication order: context, class, pointer-last! */
    srec[2] = ctx;
    *(uint8_t *)(srec + 1) = (uint8_t)HS3_CB_CLASS;
    srec[0] = (uint32_t)sdesc;
    for (;;) {
        register uint32_t st __asm__("r0");
        __asm__ volatile (".short 0x200a, 0x0880" : "=r"(st) :: "memory");
        if (st & (1u << 13)) break;
        ((volatile uint32_t *)0x4220E700u)[6]++;
        ((fn_void_0)0x00010a5cu)();
    }
    register uint32_t f_id __asm__("r15") = 13u;
    register uint32_t p0 __asm__("r2") = ch << 28;
    register uint32_t p1 __asm__("r3") = d0;
    __asm__ volatile (".short 0x3a00, 0x03fe\n\t.short 0x3b00, 0x03fe" :: "r"(p0), "r"(p1), "r"(f_id) : "memory");
    p0 = d1; p1 = d2;
    __asm__ volatile (".short 0x3a00, 0x03fe\n\t.short 0x3b00, 0x03fe" :: "r"(p0), "r"(p1), "r"(f_id) : "memory");
    p0 = d3; p1 = d4;
    __asm__ volatile (".short 0x3a00, 0x03fe\n\t.short 0x3b00, 0x03fe" :: "r"(p0), "r"(p1), "r"(f_id) : "memory");
    return 0x60010000u;
}

__attribute__((noinline))
static int hs3_submit_grouped_qlc_read(uint32_t ch, uint32_t ce, uint32_t lun, uint32_t sblk,
                                       uint32_t npg, uint32_t count, const uint8_t pls[4],
                                       const uint8_t tags[4], const uint8_t gens[4],
                                       uint32_t fast_mode) {
    static const uint16_t bad_bids[4] = { 0xFFFFu, 0xFFFFu, 0xFFFFu, 0xFFFFu };
    if (count != 2u && count != 4u) return 0;
    uint32_t p0_lim = mmio_read32(0xa304000cu) & 0x7FFFu;
    if ((HS3_GET_TAG_USED(0u) + count) >= 472u ||
        (HS3_GET_BD_USED(0u) + (count << 2) + 48u) > p0_lim ||
        (*(volatile uint32_t *)0x8000b13cu + count) >= 472u) {
        return 0;
    }
    uint32_t die_id = (lun << 6) | (ce << 3) | ch;
    uint32_t pl_mask = 0u;
    for (uint32_t o = 0u; o < count; o++) {
        if (!fast_mode) {
            uint32_t blk = sblk * 4u + (uint32_t)pls[o];
            if (HS3_CHECK_BLK(die_id & 0xFFFFu, blk) != 0u) return 0;
        }
        pl_mask |= (1u << (pls[o] & 3u));
    }
    uint32_t pba_base_lo = (die_id << 26) | ((sblk << 16) & 0x03FF0000u) | ((npg << 4) & 0xFFF0u);
    uint32_t pba_hi      = (die_id >> 6) & 0x3u;
    uint32_t sc[18]; /* >= 64 B past &sc[2] so stock 0x4aa0 never over-reads stack! */
    sc[0] = pba_base_lo | ((uint32_t)(pls[0] & 3u) << 2);
    sc[1] = pba_hi;
    HS3_BUILD_DESC((uint32_t)&sc[2], (uint32_t)&sc[0], 1u, 0u, 3u);
    sc[4] = (sc[4] & ~0x03C00000u) | (((0xFu ^ pl_mask) & 0xFu) << 22);

    uint32_t grp_cnt_field = ((count - 1u) & 3u) << 9;
    uint32_t use_fsub      = (fast_mode & 2u);
    uint32_t ctx_flags     = ((fast_mode & 1u) << 17) | (use_fsub ? (1u << 18) : 0u);
    for (uint32_t o = 0u; o < count; o++) {
        sc[2] = pba_base_lo | ((uint32_t)(pls[o] & 3u) << 2);
        sc[3] = (sc[3] & ~0x0000078Fu) | (pba_hi & 0xFu) | grp_cnt_field | ((o & 3u) << 7);
        uint32_t ctx = (uint32_t)tags[o] | ((uint32_t)gens[o] << 8) | ctx_flags;
        uint32_t rc  = use_fsub
            ? hs3_fast_submit_one(&sc[2], ctx, ch)
            : HS3_SUBMIT_DESC((uint32_t)&sc[2], HS3_CB_CLASS, ctx, 0u, 0u);
        if (rc == 0x60010000u) {
            (*(volatile uint32_t *)0x8000b13cu)++;
        } else {
            (*(volatile uint32_t *)(BATCH_STATS_ADDR + 120u))++;
            hs3_push_cqe_and_ring(bad_bids, 0xFFFCu, (uint8_t)(rc & 0xFFu), tags[o], gens[o], 0u);
        }
    }
    uint32_t hrb = HS3_RING_BASE;
    if (count == 4u) mmio_w(hrb, 60, mmio_r(hrb, 60) + 1u);
    else mmio_w(hrb, 56, mmio_r(hrb, 56) + 1u);
    return 1;
}

__attribute__((noinline))
static uint32_t hs3_process_batch_ring(void) {
    uint32_t use_grp   = *(volatile uint32_t *)(BATCH_STATS_ADDR + 92u);
    uint32_t fast_mode = *(volatile uint32_t *)0x4220E6C4u;
    uint32_t hrb = HS3_RING_BASE;
    uint32_t brx = mmio_r(hrb, 16);
    for (;;) {
        uint32_t tx = mmio_r(hrb, 20);
        __asm__ volatile ("dmb 3" ::: "memory");
        while (brx != tx) {
            uint32_t bslot = brx & (HS3_BATCH_SLOTS - 1u);
            uint32_t bsa   = HS3_BATCH_RING_BASE + bslot * sizeof(struct hs3_batch_slot);
            uint32_t cnt   = mmio_read32(bsa);
            if (cnt > HS3_BATCH_MAX_ITEMS) cnt = HS3_BATCH_MAX_ITEMS;
            uint32_t iw[32];
            for (uint32_t wi = 0u; wi < (cnt << 1); wi++) {
                iw[wi] = mmio_read32(bsa + 8u + (wi << 2));
            }
            const struct hs3_batch_item *items = (const struct hs3_batch_item *)iw;
            mmio_w(hrb, 12, mmio_r(hrb, 12) + cnt);
            uint32_t batch_fast = 0u;
            if (fast_mode) {
                uint32_t p0_lim = mmio_read32(0xa304000cu) & 0x7FFFu;
                if ((HS3_GET_TAG_USED(0u) + cnt) < 472u &&
                    (HS3_GET_BD_USED(0u) + (cnt << 2) + 48u) <= p0_lim &&
                    (HS3_GET_OUTSTANDING() + cnt) < 472u) {
                    batch_fast = fast_mode;
                }
            }
            uint32_t done_bm = 0u;
            for (uint32_t k = 0u; k < cnt; k++) {
                if (done_bm & (1u << k)) continue;
                uint32_t a0 = iw[k * 2u], a1 = iw[k * 2u + 1u];
                if (use_grp && (a0 & 0x00038000u) == 0x8000u &&
                    (k + 12u) < cnt && (done_bm & (0x1111u << k)) == 0u) {
                    uint32_t b0 = iw[(k + 4u) * 2u];
                    uint32_t c0 = iw[(k + 8u) * 2u];
                    uint32_t d0 = iw[(k + 12u) * 2u];
                    if (b0 == a0 + 0x10000u && c0 == a0 + 0x20000u && d0 == a0 + 0x30000u) {
                        uint32_t b1 = iw[(k + 4u) * 2u + 1u];
                        uint32_t c1 = iw[(k + 8u) * 2u + 1u];
                        uint32_t d1 = iw[(k + 12u) * 2u + 1u];
                        if ((((a1 ^ b1) | (a1 ^ c1) | (a1 ^ d1)) & 0xFFFFu) == 0u) {
                            static const uint8_t pls0123[4] = { 0u, 1u, 2u, 3u };
                            uint8_t tags[4] = { (uint8_t)(a1 >> 16), (uint8_t)(b1 >> 16), (uint8_t)(c1 >> 16), (uint8_t)(d1 >> 16) };
                            uint8_t gens[4] = { (uint8_t)(a1 >> 24), (uint8_t)(b1 >> 24), (uint8_t)(c1 >> 24), (uint8_t)(d1 >> 24) };
                            if (hs3_submit_grouped_qlc_read(a0 & 0xFu, (a0 >> 4) & 0xFu, (a0 >> 8) & 0xFu,
                                                            a0 >> 18, a1 & 0xFFFFu, 4u, pls0123, tags, gens, batch_fast)) {
                                done_bm |= (0x1111u << k);
                                continue;
                            }
                        }
                    }
                }
                uint16_t cel    = (uint16_t)(a0 & 0xFFFFu);
                uint32_t ch     = (uint32_t)(cel & 0xFu);
                uint32_t ce     = (uint32_t)((cel >> 4) & 0xFu);
                uint32_t lun    = (uint32_t)((cel >> 8) & 0xFu);
                uint32_t is_qlc = (uint32_t)((cel >> 15) & 1u);
                uint32_t blk    = a0 >> 16;
                uint32_t npg    = a1 & 0xFFFFu;
                if (use_grp && is_qlc) {
                    uint32_t sblk = blk >> 2;
                    uint8_t idx_by_pl[4] = { 0xFFu, 0xFFu, 0xFFu, 0xFFu };
                    uint32_t mcnt = 1u;
                    idx_by_pl[blk & 3u] = (uint8_t)k;
                    for (uint32_t j = k + 1u; j < cnt && mcnt < 4u; j++) {
                        if (done_bm & (1u << j)) continue;
                        if (items[j].ch_ce_lun != cel || items[j].npg != npg) continue;
                        uint32_t bj = items[j].blk;
                        if ((bj >> 2) != sblk) continue;
                        uint32_t pj = bj & 3u;
                        if (idx_by_pl[pj] == 0xFFu) {
                            idx_by_pl[pj] = (uint8_t)j;
                            mcnt++;
                        }
                    }
                    uint32_t want = (mcnt == 4u) ? 4u : ((mcnt >= 2u) ? 2u : 0u);
                    if (want >= 2u) {
                        uint8_t pls[4], tags[4], gens[4];
                        uint32_t gmask = 0u, n = 0u;
                        for (uint32_t p = 0u; p < 4u && n < want; p++) {
                            uint32_t ji = idx_by_pl[p];
                            if (ji != 0xFFu) {
                                pls[n]  = (uint8_t)p;
                                tags[n] = items[ji].tag;
                                gens[n] = items[ji].gen;
                                gmask  |= (1u << ji);
                                n++;
                            }
                        }
                        if (hs3_submit_grouped_qlc_read(ch, ce, lun, sblk, npg, n, pls, tags, gens, batch_fast)) {
                            done_bm |= gmask;
                            if (done_bm & (1u << k)) continue;
                        }
                    }
                }
                done_bm |= (1u << k);
                hs3_submit_one_read(ch, ce, lun, blk, npg, is_qlc, 0u, (uint8_t)(a1 >> 16), (uint8_t)(a1 >> 24), batch_fast);
            }
            __asm__ volatile ("dmb 3" ::: "memory");
            brx++;
            mmio_w(hrb, 16, brx);
        }
        mmio_w(hrb, 24, 0u);
        __asm__ volatile ("dmb 3" ::: "memory");
        if (brx == mmio_r(hrb, 20)) break;
        mmio_w(hrb, 24, 1u);
    }
    return 1u;
}

/* Separate fast path aligned past 128-byte (2-line) entry/unhook prefix so 0xFE IC_IVIC never re-caches it */
__attribute__((noinline))
static uint32_t hs3_fast_read_body(uint8_t *msg) {
    /* Register private completion callback at unused HS3 DCCM class 0x19 */
    *(volatile uint32_t *)HS3_CB_SLOT_ADDR = (uint32_t)hs3_fast_read_done;
    uint32_t hrb = HS3_RING_BASE;
    if (mmio_r(hrb, 44) == 0u) {
        volatile uint32_t *ha = (volatile uint32_t *)0x20f964b0u;
        uint32_t w0 = ha[0];
        if (w0 == 0xb3481cf0u || w0 == 0x0f802020u) {
            uint32_t fn = (uint32_t)hs3_assert_logger;
            ha[0] = 0x0f802020u;
            ha[1] = (fn >> 16) | (fn << 16);
            __asm__ volatile ("sr 0, [0x10]\n\tdsync\n\tnop\n\tnop" ::: "memory");
        }
        mmio_w(hrb, 44, 1u);
    }
    mmio_w(hrb, 36, mmio_r(hrb, 36) + 1u);
    if (msg[5] == 0xAFu) {
        /* Zero-NAND FE_FeTask wakeup ping: direct IPC 294 with tag=31, raw_st=0xAF */
        hs3_send_ipc294(0u, 0xAFu, (uint8_t)(0x80u | 31u), msg[7]);
        return 1u;
    }
    if (msg[5] == 0xA7u) {
        return hs3_process_batch_ring();
    }
    mmio_w(hrb, 12, mmio_r(hrb, 12) + 1u);
    uint8_t   tag    = msg[6];
    uint8_t   gen    = msg[7];
    uint16_t *p      = (uint16_t *)(msg + 8);
    uint32_t  ch     = p[0] & 0xFFu;
    uint32_t  ce     = p[1] & 0xFFu;
    uint32_t  lun    = p[2] & 0xFFu;
    uint32_t  blk    = p[3];
    uint32_t  npg    = p[4];
    uint32_t  is_qlc = (p[6] >> 3) & 1u;
    uint32_t  use_retry = (msg[5] == 0xA8u) ? 1u : 0u;
    hs3_submit_one_read(ch, ce, lun, blk, npg, is_qlc, use_retry, tag, gen, 0u);
    return 1u;
}

/* Fixed 0x21104000 entry (< 128 B): handles 0xFE self-unhook, stock fallback, or jumps to aligned 0xA5 body */
__attribute__((section(".text.entry")))
uint32_t hs3_fast_read_entry(uint32_t r0, uint8_t *msg) {
    uint8_t magic = msg[5];
    if (magic == 0xFEu) {
        *(volatile uint32_t *)HS3_CB_SLOT_ADDR = 0u;
        *(volatile uint32_t *)0x20f9b4fcu      = 0x20f9a190u;
        volatile uint16_t *ha = (volatile uint16_t *)0x20f964b0u;
        ha[0] = 0x1cf0u; ha[1] = 0xb348u; ha[2] = 0xc641u; ha[3] = 0x1c08u;
        mmio_write32(HR_PAD0, 0u);
        uint32_t tbl = 0x20f9b4fcu;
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
        return HS3_ORIG_READ_DIRECT(r0, (uint32_t)msg);
    }
    return hs3_fast_read_body(msg);
}
