/*
 * os_tick.c  --  System tick + alarms (clean-room reimplementation).
 *
 * Observed NitroSDK behaviour: TIMER0 with /64 prescaler, overflow
 * IRQ, 64-bit software counter. Alarms are serviced from the tick
 * IRQ.
 *
 * Spec: kameware/docs/spec/03_arm7_boot.md section 3.4.1 (tick on timer 0, /64
 * prescaler; alarms on timer 1). The function formerly named
 * OSi_StartTickPeriodicAlarm is PAD_InitXYButton (rt/pad.c).
 *
 * TODO (spec 03 section 3.4.1 step 6): the timer-1 alarm service (one-shot
 * and periodic alarms) is not implemented yet.
 */

#include "fw_os.h"

#define FW_REG_TM0CNT_L   (*(vu16 *)0x04000100)
#define FW_REG_TM0CNT_H   (*(vu16 *)0x04000102)

#define FW_TM_ENABLE      0x0080
#define FW_TM_IRQ         0x0040
#define FW_TM_PRESCALE_64 0x0001

static volatile u32 sTickHi;        /* TM0 overflows (16 bits each) */
static BOOL         sTickInited;
static BOOL         sAlarmInited;

static void OSi_TickHandler(void)
{
    sTickHi++;
    OS_SetIrqCheckFlag(OS_IE_TIMER0);
}

void OS_InitTick(void)
{
    if (sTickInited)
        return;
    sTickInited = TRUE;

    FW_REG_TM0CNT_H = 0;
    FW_REG_TM0CNT_L = 0;
    OS_SetIrqFunction(OS_IE_TIMER0, OSi_TickHandler);
    FW_REG_TM0CNT_H = FW_TM_ENABLE | FW_TM_IRQ | FW_TM_PRESCALE_64;
    OS_EnableIrqMask(OS_IE_TIMER0);
}

OSTick OS_GetTick(void)
{
    OSIntrMode state = OS_DisableInterrupts();
    u32 hi  = sTickHi;
    u16 lo  = FW_REG_TM0CNT_L;

    /* Overflow between the two reads? */
    if ((FW_REG_IF & OS_IE_TIMER0) && lo < 0x8000)
        hi++;
    OS_RestoreInterrupts(state);
    return ((OSTick)hi << 16) | lo;
}

void OS_InitAlarm(void)
{
    if (sAlarmInited)
        return;
    sAlarmInited = TRUE;
    /* Individual alarms will be added together with the subsystems that
     * consume them (SND). The tick (source) is initialised separately. */
}
