/*
 * os_irq.c  --  ARM7 IRQ handling (clean-room reimplementation).
 *
 * Behaviour observed in the original binary (Ghidra, base 0x037FA800):
 *  - arm7_irq_handler @ 0x037FD7xx : dispatcher installed at 0x0380FFFC;
 *    acknowledges the lowest IRQ bit of IE&IF, then calls the handler
 *    from the table (25 entries, IRQ 0..24).
 *  - OS_EnableIrqMask/DisableIrqMask/SetIrqMask @ 0x037FDA5C.. : modify
 *    REG_IE with REG_IME cleared (saved/restored).
 *  - OS_SetIrqFunction @ 0x037FDBxx : VBLANK (0), TIMER0-3 (3..6) and
 *    DMA0-3 (8..11) go through "callback info" entries (function +
 *    enable flag + counter); the other IRQs through the plain table.
 *  - OS_WaitIrq @ 0x037FF1C8-region : waits for a bit of the check flag
 *    (set by the handlers via OS_SetIrqCheckFlag), SVC_Halt between
 *    tests, IRQ window opened on each iteration.
 *
 * The code below is an original implementation of this behaviour.
 */

#include "fw_os.h"

/* User IRQ vector and BIOS check flag (GBATEK, ARM7 WRAM). */
#define FW_IRQ_VECTOR_SLOT   (*(vu32 *)0x0380FFFC)
#define FW_BIOS_IRQ_FLAGS    (*(vu32 *)0x0380FFF8)

/* ---- "Callback info" entry (VBLANK / TIMERx / DMAx) --------------------- */
typedef struct {
    OSIrqFunction func;
    u32           enable;
    u32           count;
} OSiIrqCallbackInfo;

static OSiIrqCallbackInfo sIrqCallbackInfo[9];  /* [0..3]=DMA0-3, [4..7]=TIMER0-3, [8]=VBLANK */

/* Check flag consumed by OS_WaitIrq (equivalent to OSi_IrqCheckFlag). */
static volatile u32 sIrqCheckFlag;
static volatile u16 sIrqProcessing;

/* IRQ depth: consulted by the scheduler (no context switch from
 * a handler). */
volatile u16 OSi_IrqDepth;

static void OSi_IrqCallbackDispatch(int infoIdx, OSIrqMask bit)
{
    OSiIrqCallbackInfo *info = &sIrqCallbackInfo[infoIdx];

    if (info->enable && info->func != NULL)
        info->func();
    sIrqCheckFlag |= bit;
    FW_BIOS_IRQ_FLAGS |= bit;
}

/* Internal handlers of the IRQs that go through the "callback info" entries. */
#define FW_DEFINE_INFO_HANDLER(name, idx, bit) \
    static void name(void) { OSi_IrqCallbackDispatch(idx, bit); }

FW_DEFINE_INFO_HANDLER(OSi_IrqDma0,   0, OS_IE_DMA0)
FW_DEFINE_INFO_HANDLER(OSi_IrqDma1,   1, OS_IE_DMA1)
FW_DEFINE_INFO_HANDLER(OSi_IrqDma2,   2, OS_IE_DMA2)
FW_DEFINE_INFO_HANDLER(OSi_IrqDma3,   3, OS_IE_DMA3)
FW_DEFINE_INFO_HANDLER(OSi_IrqTimer0, 4, OS_IE_TIMER0)
FW_DEFINE_INFO_HANDLER(OSi_IrqTimer1, 5, OS_IE_TIMER1)
FW_DEFINE_INFO_HANDLER(OSi_IrqTimer2, 6, OS_IE_TIMER2)
FW_DEFINE_INFO_HANDLER(OSi_IrqTimer3, 7, OS_IE_TIMER3)
FW_DEFINE_INFO_HANDLER(OSi_IrqVBlank, 8, OS_IE_VBLANK)

static void OSi_IrqNull(void)
{
}

/* Dispatch table (IRQ 0..24). The "callback info" slots point to the
 * internal handlers; the rest is populated by OS_SetIrqFunction. */
static OSIrqFunction sIrqTable[OS_IRQ_TABLE_MAX] = {
    OSi_IrqVBlank,  /* 0  VBLANK   */
    OSi_IrqNull,    /* 1  HBLANK   */
    OSi_IrqNull,    /* 2  VCOUNT   */
    OSi_IrqTimer0,  /* 3  TIMER0   */
    OSi_IrqTimer1,  /* 4  TIMER1   */
    OSi_IrqTimer2,  /* 5  TIMER2   */
    OSi_IrqTimer3,  /* 6  TIMER3   */
    OSi_IrqNull,    /* 7  RTC      */
    OSi_IrqDma0,    /* 8  DMA0     */
    OSi_IrqDma1,    /* 9  DMA1     */
    OSi_IrqDma2,    /* 10 DMA2     */
    OSi_IrqDma3,    /* 11 DMA3     */
    OSi_IrqNull,    /* 12 KEY      */
    OSi_IrqNull,    /* 13 GBA slot */
    OSi_IrqNull, OSi_IrqNull,
    OSi_IrqNull,    /* 16 IPC SYNC */
    OSi_IrqNull,    /* 17 FIFO send empty */
    OSi_IrqNull,    /* 18 FIFO recv full  */
    OSi_IrqNull,    /* 19 card (data)     */
    OSi_IrqNull,    /* 20 card (IREQ)     */
    OSi_IrqNull, OSi_IrqNull,
    OSi_IrqNull,    /* 23 SPI      */
    OSi_IrqNull,    /* 24 wireless */
};

/* ======================================================================== */
/* arm7_irq_handler  --  Original @ vector 0x0380FFFC                        */
/* Called by the BIOS in ARM mode: compiled forced to ARM.                   */
/* ======================================================================== */
__attribute__((target("arm")))
void arm7_irq_handler(void)
{
    u32 pending;
    u32 i;

    if (FW_REG_IME == 0)
        return;

    pending = FW_REG_IE & FW_REG_IF;
    if (pending == 0)
        return;

    /* Isolate the lowest bit, acknowledge it, call its handler. */
    for (i = 0; (pending & (1u << i)) == 0; i++)
        ;
    FW_REG_IF = 1u << i;

    if (i < OS_IRQ_TABLE_MAX) {
        OSi_IrqDepth++;
        sIrqTable[i]();
        OSi_IrqDepth--;
    }
}

/* ======================================================================== */
/* REG_IE masks with IME cleared  --  Originals @ 0x037FDA5C..0x037FDAD8    */
/* ======================================================================== */

OSIrqMask OS_SetIrqMask(OSIrqMask mask)
{
    u16 ime = FW_REG_IME;
    u32 old;

    FW_REG_IME = 0;
    old = FW_REG_IE;
    FW_REG_IE = mask;
    FW_REG_IME = ime;
    return old;
}

OSIrqMask OS_EnableIrqMask(OSIrqMask mask)
{
    u16 ime = FW_REG_IME;
    u32 old;

    FW_REG_IME = 0;
    old = FW_REG_IE;
    FW_REG_IE = old | mask;
    FW_REG_IME = ime;
    return old;
}

OSIrqMask OS_DisableIrqMask(OSIrqMask mask)
{
    u16 ime = FW_REG_IME;
    u32 old;

    FW_REG_IME = 0;
    old = FW_REG_IE;
    FW_REG_IE = old & ~mask;
    FW_REG_IME = ime;
    return old;
}

/* ======================================================================== */
/* OS_SetIrqFunction  --  Original @ 0x037FDBxx                              */
/* For each bit of intrBit: VBLANK/TIMERx/DMAx -> callback info entry       */
/* (function + enable=1 + count=0), otherwise the plain table.               */
/* ======================================================================== */

void OS_SetIrqFunction(OSIrqMask intrBit, OSIrqFunction function)
{
    int i;

    for (i = 0; i < OS_IRQ_TABLE_MAX; i++, intrBit >>= 1) {
        OSiIrqCallbackInfo *info = NULL;

        if ((intrBit & 1) == 0)
            continue;

        if (i >= 8 && i <= 11) {
            info = &sIrqCallbackInfo[i - 8];        /* DMA0-3   */
        } else if (i >= 3 && i <= 6) {
            info = &sIrqCallbackInfo[i + 1];        /* TIMER0-3 */
        } else if (i == 0) {
            info = &sIrqCallbackInfo[8];            /* VBLANK   */
        } else {
            sIrqTable[i] = function;
        }

        if (info != NULL) {
            info->func   = function;
            info->count  = 0;
            info->enable = 1;
        }
    }
}

/* ======================================================================== */
/* Check flag + OS_WaitIrq  --  Original @ region 0x037FF1C0                 */
/* ======================================================================== */

void OS_SetIrqCheckFlag(OSIrqMask mask)
{
    sIrqCheckFlag |= mask;
    FW_BIOS_IRQ_FLAGS |= mask;
}

void OS_WaitIrq(BOOL clear, OSIrqMask mask)
{
    OSIntrMode state = OS_DisableInterrupts();
    u16 procSave = sIrqProcessing;

    sIrqProcessing = 1;
    if (clear)
        sIrqCheckFlag &= ~mask;

    while ((mask & sIrqCheckFlag) == 0) {
        SVC_Halt();
        OS_EnableInterrupts();      /* window to service the IRQ */
        OS_DisableInterrupts();
    }

    sIrqCheckFlag &= ~mask;
    sIrqProcessing = procSave;
    OS_RestoreInterrupts(state);
}

/* ======================================================================== */
/* OS_InitIrqTable  --  Original @ 0x037FDB8C (named boot_ClearSyncState)    */
/* The dispatch table is statically initialised with the dummy handler;     */
/* only the IRQ check flags need resetting.                                  */
/* ======================================================================== */

void OS_InitIrqTable(void)
{
    sIrqCheckFlag = 0;
    FW_BIOS_IRQ_FLAGS = 0;
}
