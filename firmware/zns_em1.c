#include <stdint.h>
/* Permanent EM1 all-8-channel early Pool-1 release hook staged at 0x2110dd00 (<= 256 B).
 * Invoked from EM1 0x52f4 via DCCM dispatch table entry 6 (0x80002bdc -> 0x2110dd00).
 *
 * Verified on live N48R silicon:
 *   - FIFO-7 DW4[15] (byte 17 bit 7 == 1) fires strictly AFTER the NFC hardware completes
 *     ONFI Data-In of all 16 x 4 KiB Pool-1 codewords for each subpage (~78 us data-in),
 *     2.7-14.0 ms BEFORE tPROG completion (0/16,384 readback mismatches when all 16 Pool-1
 *     buffers are overwritten with 0xDEADBEEF at DW4[15]==1 on both Foggy and Fine passes).
 *   - When control word [0x4221AFE0] == 2 and per-req_id record [0x4221B000 + (req_id-488)*40]
 *     is armed (magic=="ERP1", state==1), this hook immediately returns all 16 Pool-1 BIDs to
 *     0xa3040000 and sets state=3 so HS2 final IPC-619 cleanup frees ONLY the 16 BDs.
 *   - Cuts peak Pool-1 usage 2.76x (2,313 -> 839 at 36 passes -> 110+ concurrent passes!). */
__attribute__((section(".hook"), naked))
void em1_early_free_hook(void) {
    __asm__ volatile (
        /* Shared gate: [0x4221AFE0] == 2 (early P1) or 3 (early P1 + early req_0..2 retire) */
        "mov   r2, 0x4221afe0\n\t"
        "ld.di r3, [r2]\n\t"
        "cmp   r3, 2\n\t"
        "blo   .Lh_tail\n\t"
        /* Shared req_id -> HS2_EARLY_TBL lookup (488..807, magic == "ERP1") */
        "ld    r1, [r0, 0]\n\t"
        "lsr   r1, r1, 4\n\t"
        "bmsk  r1, r1, 15\n\t"
        "sub   r1, r1, 488\n\t"
        "cmp   r1, 320\n\t"
        "bhs   .Lh_tail\n\t"
        "asl   r4, r1, 5\n\t"
        "asl   r5, r1, 3\n\t"
        "add   r4, r4, r5\n\t"
        "add   r4, r4, 0x4221b000\n\t"
        "ld.di r5, [r4, 4]\n\t"
        "cmp   r5, 0x45525031\n\t"
        "bne   .Lh_tail\n\t"
        /* Branch: b17_7==1 -> free 16 Pool-0/1 BIDs; b17_7==0 -> mode==3 retire clean k=0..2! */
        "ld    r1, [r0, 16]\n\t"
        "btst  r1, 15\n\t"
        "bne   .Lh_p1\n\t"
        "cmp   r3, 3\n\t"
        "bne   .Lh_tail\n\t"
        "ldb   r1, [r0, 20]\n\t"
        "cmp   r1, 99\n\t"
        "bne   .Lh_tail\n\t"
        "ldh   r1, [r0, 4]\n\t"
        "cmp   r1, 0\n\t"
        "bne   .Lh_tail\n\t"
        "mov   r1, 94\n\t"
        "stb   r1, [r0, 20]\n\t"
        "b     .Lh_tail\n\t"
        /* Data-In Done (b17_7==1): free all 16 Pool-0/1 BIDs immediately & mark state=3 */
        ".Lh_p1:\n\t"
        "ld.di r5, [r4, 0]\n\t"
        "cmp   r5, 1\n\t"
        "bne   .Lh_tail\n\t"
        "mov   r8, 3\n\t"
        "st.di r8, [r4, 0]\n\t"       /* state = 3 (early-freed! HS2 frees BDs only!) */
        "add   r5, r4, 8\n\t"         /* &ent->bufs[0] */
        "mov   r6, 16\n\t"
        "mov   r8, 0xa3040000\n\t"    /* HW buffer free MMIO */
        ".Lfr_loop:\n\t"
        "ldh.di r7, [r5]\n\t"
        "add   r5, r5, 2\n\t"
        "cmp   r7, 2970\n\t"
        "bhs   .Lfr_next\n\t"
        "st.di r7, [r8]\n\t"
        ".Lfr_next:\n\t"
        "sub.f r6, r6, 1\n\t"
        "bne   .Lfr_loop\n\t"
        "dsync\n\t"
        ".Lh_tail:\n\t"
        "j     0x00005708\n\t"
    );
}
