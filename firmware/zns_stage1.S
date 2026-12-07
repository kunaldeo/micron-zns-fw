.section .text.entry, "ax"
.global _post_cqe_hook
.global _post_cqe_dw1_hook
.global _orig_post_cqe
.global _init_hw_ns1_entry
.global _get_log_page_lookup
.global _poll_rings_entry
.global _unhook_entry
.global _wal_resync_entry
.global _aux_kick_entry

/*
 * Installed via 8-byte jump at 0x20dfb480 (PostCQE):
 *   20dfb480: j 0x21100000
 *
 * Intercepts ALL HS0 Hardware Queue 1 NVMe I/O completions:
 *   - blink == 0x0000d906 : 0x0000d8fe (HS0 Q1 post-0xc3c0 error path: Flush/Read/Write/ZoneRecv!)
 *   - blink == 0x00017dc6 : 0x00017dbe (HS0 Q1 unsupported opcode stub)
 *   - blink == 0x20dff590 : 0x20dff588 (HS0 Q1 stock Flush handler)
 * All other callers (Admin, DMA-done 0x0000a9ec, our own _orig_post_cqe) fall through cleanly.
 */
_post_cqe_hook:
    cmp     blink, 0x0000d906
    beq.d   _intercept_io
    nop
    cmp     blink, 0x00017dc6
    beq.d   _intercept_io
    nop
    cmp     blink, 0x20dff590
    bne.d   _orig_post_cqe
    nop

_intercept_io:
    sub     sp, sp, 8
    st      blink, [sp, 0]
    jl      zns_io_dispatch
    ld      blink, [sp, 0]
    add     sp, sp, 8
    j       [blink]

.align 4
_orig_post_cqe:
    /* Original 8 bytes of 0x20dfb480..0x20dfb487 */
    st.aw   r13, [sp, -48]
    std     r14r15, [sp, 4]
    j       0x20dfb488

/*
 * Installed in DCCM Admin JT[0x02 GetLogPage] @ 0x800154a8 (replaces 0x20df6a62).
 */
.align 4
_get_log_page_lookup:
    mov     r0, zns_get_log_page
    pop_s   blink
    j_s     [blink]

/*
 * One-time init entry point invoked via VS 0x8007/0x0050 jump table (0x80014ad8).
 */
.balign 64
_init_hw_ns1_entry:
    st.aw   r13, [sp, -32]
    std     r14r15, [sp, 4]
    std     r16r17, [sp, 12]
    std     r18r19, [sp, 20]
    st      blink, [sp, 28]

    /* Hardware-flush entire HS0 D-cache & invalidate I-cache right inside this single 64B cache line
     * so all 28 KiB of HS0 code, HS3/HS2 binaries, bss, and EM1 patches are 100% coherent in SRAM! */
    clri    r18
    sr      1, [0x4b]
1:
    lr      r0, [0x48]
    and.f   0, r0, 0x100
    bne     1b
    sr      0, [0x10]
    nop
    nop
    nop
    seti    r18
    jl      zns_init_hw_ns1

    ld      blink, [sp, 28]
    ldd     r18r19, [sp, 20]
    ldd     r16r17, [sp, 12]
    ldd     r14r15, [sp, 4]
    ld.ab   r13, [sp, 32]
    mov     r1, 0
    j       0x20def6f2

/*
 * Live diagnostic entry invoked via VS 0x8007/0x0050 to refresh HIF ring_cnt[0..3].
 */
.align 4
_poll_rings_entry:
    st.aw   r13, [sp, -16]
    st      blink, [sp, 12]
    jl      zns_poll_rings
    ld      blink, [sp, 12]
    ld.ab   r13, [sp, 16]
    mov     r1, 0
    j       0x20def6f2

/*
 * Live idle unhook entry invoked via VS 0x8007/0x0050 (stored in mb->unhook_entry):
 * Restores all HS0 DRAM/DCCM hooks and runs DC_FLSH + IC_IVIC on CPU 0 before reload.
 */
.align 4
_unhook_entry:
    st.aw   r13, [sp, -32]
    std     r14r15, [sp, 4]
    std     r16r17, [sp, 12]
    std     r18r19, [sp, 20]
    st      blink, [sp, 28]

    jl      zns_unhook_all

    ld      blink, [sp, 28]
    ldd     r18r19, [sp, 20]
    ldd     r16r17, [sp, 12]
    ldd     r14r15, [sp, 4]
    ld.ab   r13, [sp, 32]
    mov     r1, 0
    j       0x20def6f2

/*
 * Rebuilds HS0 active/open zone counters and g_p6_oz[] after cold-boot SLC WAL recovery.
 */
.align 4
_wal_resync_entry:
    st.aw   r13, [sp, -32]
    std     r14r15, [sp, 4]
    std     r16r17, [sp, 12]
    std     r18r19, [sp, 20]
    st      blink, [sp, 28]

    jl      zns_wal_resync

    ld      blink, [sp, 28]
    ldd     r18r19, [sp, 20]
    ldd     r16r17, [sp, 12]
    ldd     r14r15, [sp, 4]
    ld.ab   r13, [sp, 32]
    mov     r1, 0
    j       0x20def6f2

/*
 * Triggers asynchronous in-firmware ZMAP / WAL / relocation AUX engine in FE_FeTask
 * via a single zero-NAND HS3 magic 0xAF wakeup ping. Returns immediately to FE_VsCmdTask.
 */
.align 4
_aux_kick_entry:
    st.aw   r13, [sp, -32]
    std     r14r15, [sp, 4]
    std     r16r17, [sp, 12]
    std     r18r19, [sp, 20]
    st      blink, [sp, 28]

    jl      zns_aux_kick

    ld      blink, [sp, 28]
    ldd     r18r19, [sp, 20]
    ldd     r16r17, [sp, 12]
    ldd     r14r15, [sp, 4]
    ld.ab   r13, [sp, 32]
    mov     r1, 0
    j       0x20def6f2

/*
 * Installed via 8-byte jump at 0x20df3020 (inside PostCQE HW CQE FIFO push):
 *   r13 = slot_id (0..511), r14 = CQE hdr, r16 = CQE DW0 ([sqe+0x20]).
 * Reads CQE DW1 from uncached CQE_DW1_ADDR[slot_id] (0x42203000 + slot*4), clears it,
 * and pushes CQE hdr + DW0 + DW1 to the hardware HIF CQE FIFO for full 64-bit Zone Append!
 */
.align 4
_post_cqe_dw1_hook:
    bmsk    r0, r13, 8
    asl_s   r0, r0, 2
    add     r0, r0, 0x42203000
    ld      r1, [r0]
    mov_s   r12, 0
    st      r12, [r0]
    mov_s   r0, r1
    .hword  0x3e40, 0x103e
    .hword  0x3840, 0x203e
    .hword  0x3840, 0x003e
    j       0x20df302e

.globl _ipc294_set_msg_tramp
.align 4
_ipc294_set_msg_tramp:
    mov_s   r1, g_fe_jmpbuf
    ld      r2, [r1, 68]
    brne    r2, 0, .Lskip_save
    st      sp,  [r1, 0]
    st      fp,  [r1, 4]
    st      r13, [r1, 8]
    st      r14, [r1, 12]
    st      r15, [r1, 16]
    st      r16, [r1, 20]
    st      r17, [r1, 24]
    st      r18, [r1, 28]
    st      r19, [r1, 32]
    st      r20, [r1, 36]
    st      r21, [r1, 40]
    st      r22, [r1, 44]
    st      r23, [r1, 48]
    st      r24, [r1, 52]
    st      r25, [r1, 56]
    ld      r2,  [0x800008c0]
    st      r2,  [r1, 64]
    mov_s   r2,  1
    st      r2,  [r1, 68]
.Lskip_save:
    j       zns_ipc294_set_msg

.globl _assert_trap_hook
.align 4
_assert_trap_hook:
    mov     r0, sp
    mov     r1, blink
    jl      zns_assert_trap
    breq    r0, 0, .Ltrap_hang
    mov_s   r1, g_fe_jmpbuf
    ld      sp,  [r1, 0]
    ld      fp,  [r1, 4]
    ld      r13, [r1, 8]
    ld      r14, [r1, 12]
    ld      r15, [r1, 16]
    ld      r16, [r1, 20]
    ld      r17, [r1, 24]
    ld      r18, [r1, 28]
    ld      r19, [r1, 32]
    ld      r20, [r1, 36]
    ld      r21, [r1, 40]
    ld      r22, [r1, 44]
    ld      r23, [r1, 48]
    ld      r24, [r1, 52]
    ld      r25, [r1, 56]
    seti
    j       0x9704
.Ltrap_hang:
    b       .Ltrap_hang
