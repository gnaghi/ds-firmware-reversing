/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_card_arm.c

  Final boot code of the ARM9 (ARM, position independent): boot_prepare_start
  copies it to 0x023FEE00 and the ARM9 runs it from there. It synchronises
  with the ARM7 through IPCSYNC, resets the CP15, the stacks, the ITCM and
  the DTCM, then jumps to the ARM9 entry of the card header.

  Original functions: 0x02327D80 .. 0x02327EE7 (ARM).
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_card_arm.c --asm
 *---------------------------------------------------------------------------*/

#include <nitro/code32.h>
#include <nitro.h>

void            boot_final_jump(void);
void            cp15_reset(void);
void            boot_reset_stacks(void);
void            mem_clear32(register void *dst, register u32 size);

/*---------------------------------------------------------------------------*
  Name:         boot_final_jump

  Description:  final boot: waits for the ARM7 (IPCSYNC 2 then 1), resets
                the ARM9 state, then jumps to the program entry with r0-r10
                taken from the DTCM.

  Original:     0x02327D80
 *---------------------------------------------------------------------------*/
asm void boot_final_jump(void)
{
        mov     r0, #0
        mcr     p15, 0, r0, c7, c6, 0           // invalidate the data cache

        ldr     r1, =REG_SUBPINTF_ADDR
@0:     ldrh    r0, [r1]
        and     r0, r0, #0x000f
        cmp     r0, #2
        bne     @0                              // ARM7 status 2
        mov     r0, #0x0200
        strh    r0, [r1]

        ldr     r1, =REG_SUBPINTF_ADDR
@1:     ldrh    r0, [r1]
        and     r0, r0, #0x000f
        cmp     r0, #1
        bne     @1                              // ARM7 status 1
        mov     r0, #0x0100
        strh    r0, [r1]

        bl      boot_reset_stacks
        bl      cp15_reset

        ldr     r1, =REG_SUBPINTF_ADDR
@2:     ldrh    r0, [r1]
        and     r0, r0, #0x000f
        cmp     r0, #1
        beq     @2                              // ARM7 status 0
        mov     r0, #0
        strh    r0, [r1]

        ldr     r3, =HW_MAIN_MEM_EX_END
        ldr     r12, [r3, #HW_ROM_HEADER_BUF + 0x24 - HW_MAIN_MEM_EX_END]  // ARM9 entry
        mov     lr, r12
        ldr     r11, =0x03000000
        ldmia   r11, {r0-r10}
        mov     r11, #0
        bx      r12
}

/*---------------------------------------------------------------------------*
  Name:         cp15_reset

  Description:  CP15: control register, protection region 5 off, caches
                invalidated, write buffer drained.

  Original:     0x02327E0C
 *---------------------------------------------------------------------------*/
asm void cp15_reset(void)
{
        ldr     r0, =0x00012078
        mcr     p15, 0, r0, c1, c0, 0
        mov     r0, #0
        mcr     p15, 0, r0, c6, c5, 0
        mov     r0, #0
        mcr     p15, 0, r0, c7, c5, 0
        mcr     p15, 0, r0, c7, c6, 0
        mcr     p15, 0, r0, c7, c10, 4
        bx      lr
}

/*---------------------------------------------------------------------------*
  Name:         boot_reset_stacks

  Description:  sets the SVC, IRQ and system stacks in the DTCM and clears
                the ITCM and the DTCM.

  Original:     0x02327E34
 *---------------------------------------------------------------------------*/
asm void boot_reset_stacks(void)
{
        mov     r12, lr

        mov     r0, #HW_PSR_SVC_MODE | HW_PSR_IRQ_DISABLE | HW_PSR_FIQ_DISABLE
        msr     cpsr_fsxc, r0
        ldr     r0, =0x03000000
        add     r0, r0, #0x3fc0
        mov     sp, r0
        mov     lr, #0
        msr     spsr_fsxc, lr

        mov     r0, #HW_PSR_IRQ_MODE | HW_PSR_IRQ_DISABLE | HW_PSR_FIQ_DISABLE
        msr     cpsr_fsxc, r0
        ldr     r0, =0x03000000
        add     r0, r0, #0x3fc0
        sub     r0, r0, #0x40
        mov     sp, r0
        mov     lr, #0
        msr     spsr_fsxc, lr

        ldr     r1, =0x1000
        sub     r1, r0, r1
        mov     r0, #HW_PSR_SYS_MODE | HW_PSR_IRQ_DISABLE | HW_PSR_FIQ_DISABLE
        msr     cpsr_fsxc, r0
        sub     sp, r1, #4

        ldr     r0, =HW_ITCM
        mov     r1, #0x8000
        bl      mem_clear32
        ldr     r0, =0x03000000
        mov     r1, #0x4000
        bl      mem_clear32
        bx      r12
}

/*---------------------------------------------------------------------------*
  Name:         mem_clear32

  Description:  clears memory by 32-byte blocks.

  Original:     0x02327EB0
 *---------------------------------------------------------------------------*/
asm void mem_clear32(register void *dst, register u32 size)
{
        add     r2, r0, r1
        mov     r1, r1, lsr #5
        mov     r3, #0
        mov     r4, r3
        mov     r5, r3
        mov     r6, r3
        mov     r7, r3
        mov     r8, r3
        mov     r9, r3
        mov     r10, r3
@0:     cmp     r0, r2
        stmltia r0!, {r3-r10}
        blt     @0
        bx      lr
}

#include <nitro/codereset.h>
