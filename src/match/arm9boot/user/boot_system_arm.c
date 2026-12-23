/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_system_arm.c

  ARM code of the system unit (boot_system.c): the reset stub copied to the
  ITCM and run by system_shutdown_to_agb. It tells the ARM7 to reset (9 in the shared
  word), waits for its answer (10), gives the main memory to the ARM7 and
  halts the ARM9.

  Original functions: 0x023272D4 (ARM).
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_system_arm.c --asm
 *---------------------------------------------------------------------------*/

#include <nitro/code32.h>
#include <nitro.h>

void            reset_handover_stub(void);

/*---------------------------------------------------------------------------*
  Name:         reset_handover_stub

  Description:  reset hand-over to the ARM7 (runs from the ITCM).

  Original:     0x023272D4
 *---------------------------------------------------------------------------*/
asm void reset_handover_stub(void)
{
        ldr     r0, =HW_RED_RESERVED + 0x80
        mov     r1, #9
        str     r1, [r0]                // request: reset
        ldr     r1, =HW_RED_RESERVED + 0x84
        b       @1
@0:
        mov     r0, #0x400
        swi     0x30000                 // SVC_WaitByLoop
@1:
        ldr     r0, [r1]
        cmp     r0, #10                 // ARM7 ready
        bne     @0

        ldr     r1, =REG_EXMEMCNT_ADDR
        ldrh    r0, [r1]
        bic     r0, r0, #0x4000         // main memory interface: ARM7
        strh    r0, [r1]

        mov     r0, #0
        mcr     p15, 0, r0, c7, c0, 4   // wait for interrupt
        bx      lr
}

#include <nitro/codereset.h>
