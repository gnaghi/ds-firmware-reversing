/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_power.c

  Power management of the ARM9 boot: sleep when the lid is closed (woken by
  opening it or by the RTC alarm), alarm interrupt, power off when the card
  is pulled out, lid callbacks.

  Original functions: 0x023265A0 .. 0x023268DB (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_power.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

/* sPowerFlags */
#define FW_POWER_ALARM          0x0001      /* alarm interrupt set */
#define FW_POWER_ALARM_RING     0x0002      /* alarm fired: stay awake */
#define FW_POWER_NO_ALARM       0x0010
#define FW_POWER_SLEPT          0x0040
#define FW_POWER_LID_OPENED     0x0100      /* lid opened this frame */
#define FW_POWER_LID_CLOSED     0x0200

/* FWPowerCallback: see fw_boot9.h */

extern void     BeginSleep(void);
extern void     EndSleep(void);

void            power_set_lid_callback(FWPowerCallback callback);
void            power_set_wake_callback(FWPowerCallback callback);
void            power_set_sleep_callback(FWPowerCallback callback);
void            power_cancel_alarm(void);
void            power_stop_alarm_ring(void);
BOOL            power_set_alarm(FWModeWork *w);
void            power_alarm_intr(void);
void            power_update(void);
void            power_init(void);
void            system_update(void);

static vu32     sPowerFlags;            /* 0x023555B8: changed by the alarm interrupt */
static RTCAlarmStatus sAlarmStatus;     /* 0x023555BC */
static FWPowerCallback sSleepCallback;  /* 0x023555C0 */
static FWPowerCallback sWakeCallback;   /* 0x023555C4 */
static FWPowerCallback sLidCallback;    /* 0x023555C8 */
static RTCAlarmParam sAlarmParam;       /* 0x023555CC */

/*---------------------------------------------------------------------------*
  Name:         power_set_lid_callback .. power_set_sleep_callback

  Description:  lid-opened, wake-up and sleep callbacks.

  Original:     0x023265A0, 0x023265AC, 0x023265B8
 *---------------------------------------------------------------------------*/
void power_set_lid_callback(FWPowerCallback callback)
{
    sLidCallback = callback;
}

void power_set_wake_callback(FWPowerCallback callback)
{
    sWakeCallback = callback;
}

void power_set_sleep_callback(FWPowerCallback callback)
{
    sSleepCallback = callback;
}

/*---------------------------------------------------------------------------*
  Name:         power_cancel_alarm / power_stop_alarm_ring

  Description:  cancels the alarm / its ringing state.

  Original:     0x023265C4, 0x023265F8
 *---------------------------------------------------------------------------*/
void power_cancel_alarm(void)
{
    if ((sPowerFlags & FW_POWER_ALARM) == FW_POWER_ALARM)
    {
        OSIntrMode enabled = OS_DisableInterrupts();

        sPowerFlags &= ~FW_POWER_ALARM;
        sPowerFlags &= ~FW_POWER_ALARM_RING;
        (void)OS_RestoreInterrupts(enabled);
    }
}

void power_stop_alarm_ring(void)
{
    if ((sPowerFlags & FW_POWER_ALARM) == FW_POWER_ALARM)
    {
        OSIntrMode enabled = OS_DisableInterrupts();

        sPowerFlags &= ~FW_POWER_ALARM_RING;
        (void)OS_RestoreInterrupts(enabled);
    }
}

/*---------------------------------------------------------------------------*
  Name:         power_set_alarm

  Description:  sets the RTC alarm interrupt at the alarm time.

  Original:     0x02326624
 *---------------------------------------------------------------------------*/
BOOL power_set_alarm(FWModeWork *w)
{
    if ((sPowerFlags & FW_POWER_NO_ALARM) != FW_POWER_NO_ALARM)
    {
        sPowerFlags |= FW_POWER_ALARM;
        sAlarmParam.hour = w->alarm->hour;
        sAlarmParam.minute = w->alarm->minute;
        sAlarmParam.enable = RTC_ALARM_ENABLE_HOUR | RTC_ALARM_ENABLE_MINUTE;
        sAlarmStatus = RTC_ALARM_STATUS_ON;
        RTC_SetAlarmInterrupt(power_alarm_intr);
        (void)RTC_SetAlarmStatus(RTC_ALARM_CHAN_1, &sAlarmStatus);
        (void)RTC_SetAlarmParam(RTC_ALARM_CHAN_1, &sAlarmParam);
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         power_alarm_intr

  Description:  RTC alarm interrupt.

  Original:     0x02326684
 *---------------------------------------------------------------------------*/
void power_alarm_intr(void)
{
    if ((sPowerFlags & FW_POWER_ALARM) == FW_POWER_ALARM)
    {
        sPowerFlags |= FW_POWER_ALARM_RING;
    }
}

/*---------------------------------------------------------------------------*
  Name:         power_update

  Description:  per-frame power management: lid, sleep, card removal.

  Original:     0x023266A0
 *---------------------------------------------------------------------------*/
void power_update(void)
{
    BOOL    fold = PAD_DetectFold();
    BOOL    folded = ((sPowerFlags & FW_POWER_LID_CLOSED) == FW_POWER_LID_CLOSED) ? TRUE : FALSE;

    if (~fold & (fold ^ folded))
    {
        sPowerFlags |= FW_POWER_LID_OPENED;
    }
    else
    {
        sPowerFlags &= ~FW_POWER_LID_OPENED;
    }
    if (fold)
    {
        sPowerFlags |= FW_POWER_LID_CLOSED;
    }
    else
    {
        sPowerFlags &= ~FW_POWER_LID_CLOSED;
    }

    if ((sPowerFlags & FW_POWER_ALARM_RING) != FW_POWER_ALARM_RING && PAD_DetectFold())
    {
        sPowerFlags |= FW_POWER_SLEPT;
        BeginSleep();
        if (sSleepCallback)
        {
            sSleepCallback();
        }
        card_finish_read_id();
        OS_WaitIrq(TRUE, OS_IE_V_BLANK);
        rumble_pattern_stop();
        GX_DispOff();
        GXS_DispOff();
        OS_WaitIrq(TRUE, OS_IE_V_BLANK);
        PM_GoSleepMode((PMWakeUpTrigger)((((sPowerFlags & FW_POWER_ALARM) == FW_POWER_ALARM) ? PM_TRIGGER_RTC_ALARM : 0)
                                         | PM_TRIGGER_COVER_OPEN), 0, 0);
        OS_WaitIrq(TRUE, OS_IE_V_BLANK);
        OS_WaitIrq(TRUE, OS_IE_V_BLANK);
        GX_DispOn();
        GXS_DispOn();
    }
    else if (boot_info_get()->lidBacklight && boot_info_get()->backlightOn && !boot_info_get()->startAgb)
    {
        if (PAD_DetectFold())
        {
            (void)PM_SetBackLight(PM_LCD_ALL, PM_BACKLIGHT_OFF);
        }
        else
        {
            backlight_on();
        }
    }

    if ((sPowerFlags & FW_POWER_SLEPT) == FW_POWER_SLEPT)
    {
        (void)card_check_pulled_out();
        card_finish_read_id();
        if (card_check_pulled_out() || (((FW_BOOT_STATUS & FW_STATUS_AGB) ? TRUE : FALSE) && CTRDG_IsPulledOut()))
        {
            PM_ForceToPowerOff();
        }
        if (sWakeCallback)
        {
            sWakeCallback();
        }
        EndSleep();
        sPowerFlags &= ~FW_POWER_SLEPT;
    }
    else if (card_check_pulled_out() || (((FW_BOOT_STATUS & FW_STATUS_AGB) ? TRUE : FALSE) && CTRDG_IsPulledOut()))
    {
        BeginSleep();
        if (sSleepCallback)
        {
            sSleepCallback();
        }
        OS_Terminate();
    }
    else if ((sPowerFlags & FW_POWER_LID_OPENED) == FW_POWER_LID_OPENED)
    {
        if (sLidCallback)
        {
            sLidCallback();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         power_init

  Description:  initializes the power management and disables both RTC
                alarm interrupts.

  Original:     0x023268B4
 *---------------------------------------------------------------------------*/
void power_init(void)
{
    sPowerFlags = 0;
    sSleepCallback = NULL;
    sWakeCallback = NULL;
    sAlarmStatus = RTC_ALARM_STATUS_OFF;
    (void)RTC_SetAlarmStatus(RTC_ALARM_CHAN_1, &sAlarmStatus);
    (void)RTC_SetAlarmStatus(RTC_ALARM_CHAN_2, &sAlarmStatus);
}

/*---------------------------------------------------------------------------*
  Name:         system_update

  Description:  per-frame system update: power, rumble, sound, frame count.

  Original:     0x023268EC
 *---------------------------------------------------------------------------*/
void system_update(void)
{
    power_update();
    rumble_pattern_update();
    snd_update_capture();
    boot_info_get()->frameCount++;
}
