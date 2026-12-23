/* nioufw: NitroSDK 3.2 pm_utility.c; <nitro.h> included first so that OS_Panic / SDK_ASSERT are declared outside the SDK build tree. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi - pm
  File:     pm_utility.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pm_utility.c,v $
  Revision 1.10  2006/06/16 04:49:28  okubata_ryoma
  PMIC_CTL_SND_VOLCTRLÇÃèCê≥

  Revision 1.9  2006/03/28 08:03:56  okubata_ryoma
  CopyrightÅ@fix

  Revision 1.7  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.6  2004/09/09 04:15:33  yada
  turn sound power off before force to system power off

  Revision 1.5  2004/08/26 08:17:04  yada
  add PMi_SetLED

  Revision 1.4  2004/08/23 08:08:16  yada
  add LED self blink

  Revision 1.3  2004/08/05 06:05:55  yada
  fix a little

  Revision 1.2  2004/08/04 00:46:07  yada
  decrease code

  Revision 1.1  2004/07/29 08:58:27  yada
  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include <nitro.h>
#include <nitro/spi.h>
#include <nitro/spi/common/pm_common.h>
#include "../include/pm_pmic.h"
#include "../include/pm_utility.h"
#include "../include/pm_selfBlink.h"
#include <nitro/snd/common/global.h>

extern PMLEDPattern PMi_BlinkPatternNo;

PMLEDStatus PMi_LEDStatus = PM_LED_ON;

//================================================================================
/*---------------------------------------------------------------------------*
  Name:         PMi_SwitchUtilityProc

  Description:  switch to each procedure about utility

  Arguments:    procNumber : proc number

  Returns:      None
 *---------------------------------------------------------------------------*/
void PMi_SwitchUtilityProc(u32 procNumber)
{
    switch (procNumber)
    {
        //---------------- LED
    case PM_UTIL_LED_ON:
        PM_SetLEDPattern(PM_LED_PATTERN_ON);
        PMi_SetLED(PM_LED_ON);
        break;
    case PM_UTIL_LED_BLINK_HIGH_SPEED:
        PM_SetLEDPattern(PM_LED_PATTERN_BLINK_HIGH);
        PMi_SetLED(PM_LED_BLINK_HIGH);
        break;
    case PM_UTIL_LED_BLINK_LOW_SPEED:
        PM_SetLEDPattern(PM_LED_PATTERN_BLINK_LOW);
        PMi_SetLED(PM_LED_BLINK_LOW);
        break;

        //---------------- LCD
    case PM_UTIL_LCD1_BACKLIGHT_ON:
        PMi_SetControl(PMIC_CTL_BKLT1);
        break;
    case PM_UTIL_LCD1_BACKLIGHT_OFF:
        PMi_ResetControl(PMIC_CTL_BKLT1);
        break;
    case PM_UTIL_LCD2_BACKLIGHT_ON:
        PMi_SetControl(PMIC_CTL_BKLT2);
        break;
    case PM_UTIL_LCD2_BACKLIGHT_OFF:
        PMi_ResetControl(PMIC_CTL_BKLT2);
        break;
    case PM_UTIL_LCD12_BACKLIGHT_ON:
        PMi_SetControl(PMIC_CTL_BKLT1 | PMIC_CTL_BKLT2);
        break;
    case PM_UTIL_LCD12_BACKLIGHT_OFF:
        PMi_ResetControl(PMIC_CTL_BKLT1 | PMIC_CTL_BKLT2);
        break;

        //---------------- SOUND
    case PM_UTIL_SOUND_POWER_ON:
        PMi_SetControl(PMIC_CTL_SND_PWR);
        break;
    case PM_UTIL_SOUND_POWER_OFF:
        PMi_ResetControl(PMIC_CTL_SND_PWR);
        break;
/* nioufw: before the 2006/06/16 PMIC_CTL_SND_VOLCTRL fix */
    case PM_UTIL_SOUND_VOL_CTRL_ON:
        PMi_SetControl(PMIC_CTL_SND_VOLCTRL);
        break;
    case PM_UTIL_SOUND_VOL_CTRL_OFF:
        PMi_ResetControl(PMIC_CTL_SND_VOLCTRL);
        break;

        //---------------- FORCED POWER
    case PM_UTIL_FORCE_POWER_ON:
        PMi_ResetControl(PMIC_CTL_PWR_OFF);
        break;
    case PM_UTIL_FORCE_POWER_OFF:
        SND_BeginSleep();
/* nioufw: the 2.0 library also turns the sound power off */
        PMi_ResetControl(PMIC_CTL_SND_PWR);
        PMi_SetControl(PMIC_CTL_PWR_OFF);
        break;
    }
}

/*---------------------------------------------------------------------------*
  Name:         PMi_SetLED

  Description:  set LED status

  Arguments:    status : status to set
                   PM_LED_ON         : on
                   PM_LED_BLINK_HIGH : blink in high speed
                   PM_LED_BLINK_LOW  : blink in low speed

  Returns:      None
 *---------------------------------------------------------------------------*/
void PMi_SetLED(PMLEDStatus status)
{
    switch (status)
    {
    case PM_LED_ON:
        PMi_ResetControl(PMIC_CTL_LED_SW);
        break;
    case PM_LED_BLINK_HIGH:
        PMi_SetControl(PMIC_CTL_LED_SP | PMIC_CTL_LED_SW);
        break;
    case PM_LED_BLINK_LOW:
        PMi_ResetControl(PMIC_CTL_LED_SP);
        PMi_SetControl(PMIC_CTL_LED_SW);
        break;
    default:
        OS_Panic("Bad LED status");
        break;
    }

    PMi_SetLEDStatus(status);
}
