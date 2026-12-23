/*
 * os_init.c  --  OS initialisation sequence and calibrated wait
 *                (clean-room reimplementation).
 *
 * Behaviour reference: kameware/docs/spec/03_arm7_boot.md section 3.4.1 and
 * kameware/docs/spec/05_pxi_shared_memory.md section 11.1.
 */

#include "fw_os.h"

/* ======================================================================== */
/* OS_SpinWait  --  Original @ 0x037FF1C8 (named boot_WaitByLoopScaled)      */
/* BIOS wait-by-loop takes ~4 CPU cycles per iteration.                      */
/* ======================================================================== */

void OS_SpinWait(u32 cycles)
{
    SVC_WaitByLoop((s32)(cycles / 4));
}

/* ======================================================================== */
/* OS_Init  --  Original @ 0x037FE484 (named arm7_init_subsystems)           */
/* ======================================================================== */

void OS_Init(void)
{
    OS_InitArena();         /* 1. arena table                                */
    PXI_Init();             /* 2. FIFO + IPCSYNC start-up handshake          */
    OS_InitLock();          /* 3. init-lock protocol + lock-ID bitmap        */
    OS_InitIrqTable();      /* 4. IRQ handler table / check flags            */
    OS_InitTick();          /* 5. tick on timer 0                            */
    OS_InitAlarm();         /* 6. alarms on timer 1                          */
    OS_InitThread();        /* 7. launcher + idle threads                    */
    CTRDG_Init();           /* 8. cartridge common init                      */
}

/* ======================================================================== */
/* CTRDG_Init  --  Original @ 0x038048B0 (named boot_InitBufferOnce)         */
/* ======================================================================== */

void CTRDG_Init(void)
{
    static BOOL sCartridgeInited;

    if (sCartridgeInited)
        return;
    sCartridgeInited = TRUE;
    /* TODO (spec 03 section 3.4.1 step 8): the cartridge common init only
     * prepares pull-out detection, which the firmware never uses; the spec
     * does not describe its state further, so nothing is set up here. */
}
