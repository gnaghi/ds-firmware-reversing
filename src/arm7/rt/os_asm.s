@ os_asm.s -- Assembly primitives of the ARM7 runtime (clean-room reimplementation).
@
@ 1. BIOS stubs (SWI): numbers verified against the original binary
@    (arm7boot_rebased.bin @ 0x038048D4..0x0380494B) and GBATEK.
@ 2. Interrupt control via the CPSR I bit (ARM mode).
@ 3. Atomic swap (SWP) for shared locks.
@ 4. Context switching of the cooperative threads.

    .text
    .align 2

@ ===================== BIOS stubs (THUMB, like the original) ===============

    .thumb
    .thumb_func
    .global SVC_WaitByLoop
SVC_WaitByLoop:                 @ swi 3 : ~4 cycles per iteration
    swi     0x03
    bx      lr

    .thumb_func
    .global SVC_Halt
SVC_Halt:                       @ swi 6 : halts the CPU until the next IRQ
    swi     0x06
    bx      lr

    .thumb_func
    .global SVC_Sleep
SVC_Sleep:                      @ swi 7 (NDS7) : deep sleep
    swi     0x07
    bx      lr

    .thumb_func
    .global SVC_SetSoundBias
SVC_SetSoundBias:               @ swi 8, r0=1 : bias -> 0x200, r1 = delay/step
    movs    r1, r0
    movs    r0, #1
    swi     0x08
    bx      lr

    .thumb_func
    .global SVC_ResetSoundBias
SVC_ResetSoundBias:             @ swi 8, r0=0 : bias -> 0
    movs    r1, r0
    movs    r0, #0
    swi     0x08
    bx      lr

    .thumb_func
    .global SVC_CpuSet
SVC_CpuSet:                     @ swi 0x0B
    swi     0x0B
    bx      lr

    .thumb_func
    .global SVC_CpuSetFast
SVC_CpuSetFast:                 @ swi 0x0C
    swi     0x0C
    bx      lr

    .thumb_func
    .global SVC_GetSinTable
SVC_GetSinTable:                @ swi 0x1A (NDS7)
    swi     0x1A
    bx      lr

    .thumb_func
    .global SVC_GetPitchTable
SVC_GetPitchTable:              @ swi 0x1B (NDS7)
    swi     0x1B
    bx      lr

    .thumb_func
    .global SVC_GetVolumeTable
SVC_GetVolumeTable:             @ swi 0x1C (NDS7)
    swi     0x1C
    bx      lr

@ ===================== CPSR : bit I (ARM mode) =============================
@ Return the previous state of the I bit (0x80); OS_RestoreInterrupts
@ re-applies it as is. Same convention as the NitroSDK (OSIntrMode).

    .arm
    .global OS_DisableInterrupts
OS_DisableInterrupts:
    mrs     r0, cpsr
    orr     r1, r0, #0x80
    msr     cpsr_c, r1
    and     r0, r0, #0x80
    bx      lr

    .global OS_EnableInterrupts
OS_EnableInterrupts:
    mrs     r0, cpsr
    bic     r1, r0, #0x80
    msr     cpsr_c, r1
    and     r0, r0, #0x80
    bx      lr

    .global OS_RestoreInterrupts
OS_RestoreInterrupts:
    and     r0, r0, #0x80
    mrs     r1, cpsr
    bic     r2, r1, #0x80
    orr     r2, r2, r0
    msr     cpsr_c, r2
    and     r0, r1, #0x80
    bx      lr

@ ===================== Atomic swap =========================================
@ u32 OSi_AtomicSwap32(u32 value, volatile u32 *ptr)

    .global OSi_AtomicSwap32
OSi_AtomicSwap32:
    swp     r0, r0, [r1]
    bx      lr

@ ===================== Context switch ======================================
@ void OSi_SwapContext(OSContext *old, OSContext *new)
@ Layout OSContext (fw_os.h) : r4-r11 (+0..+28), sp (+32), lr (+36).
@ Cooperative: only the non-volatile registers + sp + lr are preserved.

    .global OSi_SwapContext
OSi_SwapContext:
    stmia   r0, {r4-r11}
    str     sp, [r0, #32]
    str     lr, [r0, #36]
    ldmia   r1, {r4-r11}
    ldr     sp, [r1, #32]
    ldr     lr, [r1, #36]
    bx      lr

@ First run of a thread: OS_CreateThread puts func in r4, arg
@ in r5 and OSi_ThreadStarter in the context's lr.

    .global OSi_ThreadStarter
OSi_ThreadStarter:
    mov     r0, r5
    mov     lr, pc
    bx      r4                  @ func(arg)
    ldr     r12, =OS_ExitThread
    bx      r12
