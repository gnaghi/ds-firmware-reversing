/* nioufw: NitroSDK 3.2 pm_sleep.c adapted to the 2.0 library (SDK_VERSION_MAJOR < 3): RCNT restored
   unconditionally, no backlight recovery, IRQ mask restored with OS_EnableIrqMask. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi - pm
  File:     pm_sleep.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pm_sleep.c,v $
  Revision 1.19  2006/06/14 02:22:43  yada
  Fixed the mistake of wrong restore of the register of gpio.

  Revision 1.18  2006/01/18 02:12:27  kitase_hirotake
  do-indent

  Revision 1.17  2005/11/29 06:00:47  terui
  RTC割り込み関連の修正。

  Revision 1.16  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.15  2004/10/06 08:26:43  yada
  fix a bit

  Revision 1.14  2004/10/05 01:01:54  yada
  After sleep mode, IRQMask is not restored properly. Fixed.

  Revision 1.13  2004/10/04 11:21:20  yada
  treat backlight status in sleeping, and recover

  Revision 1.12  2004/09/10 00:31:25  yada
  add code which access PMIC sound clock before/after sleeping.

  Revision 1.11  2004/09/03 04:47:14  yada
  add sound include

  Revision 1.10  2004/08/26 08:17:59  yada
  fix a little

  Revision 1.9  2004/08/24 05:17:09  yada
  add sound setting in start sleep and end sleep

  Revision 1.8  2004/08/19 12:21:28  yada
  add RTC alarm setting

  Revision 1.7  2004/08/17 09:01:53  yada
  not touch sound bias. this operation must be done outside.

  Revision 1.6  2004/08/10 10:54:01  yada
  only delete comment

  Revision 1.5  2004/08/05 05:58:25  yada
  fix a little

  Revision 1.4  2004/08/03 08:39:30  yada
  fix baudrate to default value

  Revision 1.3  2004/08/02 12:54:43  yada
  change wake up factor name

  Revision 1.2  2004/08/02 06:15:10  yada
  TRIG->TRIGGER

  Revision 1.1  2004/08/02 02:20:35  yada
  pm_stop.c -> pm_sleep.c

  Revision 1.2  2004/08/02 00:40:32  yada
  change stop sequense (temp)

  Revision 1.1  2004/07/29 08:58:27  yada
  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include <nitro/spi/common/pm_common.h>
#include "../include/pm_sp.h"
#include "../include/pm_send.h"
#include "../include/pm_pmic.h"
#include "../include/pm_sleep.h"
#include "../include/pm_utility.h"
#include <nitro/pxi.h>
#include <nitro/exi.h>
#include <nitro/spi.h>
#include <nitro/exi/ARM7/genPort.h>
#include <nitro/snd/common/global.h>

extern u16 PMi_TriggerBL;
extern u16 PMi_KeyPattern;
extern PMWork PMi_Work;

/*---------------------------------------------------------------------------*
  Name:         PMi_DoSleep

  Description:  go to be in sleep mode

  Arguments:    None

  Returns:      None
 *---------------------------------------------------------------------------*/
void PMi_DoSleep(void)
{
    BOOL    prepIrq;                   // IME
    OSIntrMode prepIntrMode;           // CPSR-IRQ
    OSIrqMask prepIntrMask;            // IE

    u8      pmic_reg_backup;
    u16     rcnt_reg_backup;

    //---- disable all interrupt
    prepIrq = OS_DisableIrq();         // IME       D
    prepIntrMode = OS_DisableInterrupts();      // CPSR-IRQ  D
    prepIntrMask = OS_DisableIrqMask((1 << OS_IRQ_TABLE_MAX) - 1);      // IE        D

    //---- blink LED in low speed
    pmic_reg_backup = PMi_GetRegister(REG_PMIC_CTL_ADDR);
    PM_SetLEDPattern(PM_LED_PATTERN_BLINK_LOW);
    PMi_SetLED(PM_LED_BLINK_LOW);
    PMi_SetLED(PM_LED_BLINK_LOW);      // (twice.)

    //---- turn off sound setting
    SND_BeginSleep();
    PMi_ResetControl(PMIC_CTL_SND_PWR);

    //---- interrupt setting
    //---- key
    if (PMi_TriggerBL & PM_TRIGGER_KEY)
    {
        reg_PAD_KEYCNT = (u16)(REG_PAD_KEYCNT_INTR_MASK | PMi_KeyPattern);
        (void)OS_EnableIrqMask(OS_IE_KEY);      // IE        E
    }

    //---- cover
    if (PMi_TriggerBL & PM_TRIGGER_COVER_OPEN)
    {
        (void)OS_EnableIrqMask(OS_IE_POWERMAN); // IE        E
    }

    //---- RTC
    if (PMi_TriggerBL & PM_TRIGGER_RTC_ALARM)
    {
        rcnt_reg_backup = EXIi_GetRcnt0L();

        //---- setting of gpio
        EXIi_SelectRcnt(EXI_GPIOIF_GPIO);
        /*
         * 割り込み信号線の direction を 出力方向に指定していたため、ハード依存で
         * スリープから復帰できたりできなかったりする不具合が発生していた。
         * これを修正するために direction を入力方向に修正。
         */
#if 0
        EXIi_SetBitRcnt0L(REG_EXI_RCNT0_L_DIR_SI_MASK, REG_EXI_RCNT0_L_DIR_SI_MASK);
#else
        EXIi_SetBitRcnt0L(REG_EXI_RCNT0_L_DIR_SI_MASK, 0x0000);
#endif
        EXIi_SetBitRcnt0L(REG_EXI_RCNT0_L_I_MASK, REG_EXI_RCNT0_L_I_MASK);

        (void)OS_EnableIrqMask(OS_IE_SIO);      // IE        E
    }

    //---- card
    if (PMi_TriggerBL & PM_TRIGGER_CARD)
    {
        (void)OS_EnableIrqMask(OS_IE_CARD_IREQ);        // IE        E
    }

    //---- cartridge
    if (PMi_TriggerBL & PM_TRIGGER_CARTRIDGE)
    {
        (void)OS_EnableIrqMask(OS_IE_CARTRIDGE);        // IE        E
    }

    //---- restore interrupts
    (void)OS_RestoreInterrupts(prepIntrMode);   // CPSR-IRQ  E
    (void)OS_EnableIrq();              // IME       E


    //==== Sleep ==============
    SVC_Sleep();
    //=========================

    //---- restore PMIC register
    PMi_SetRegister(REG_PMIC_CTL_ADDR, pmic_reg_backup);
    /* nioufw: the 2.0 library restores RCNT unconditionally and has no backlight recovery */
    EXIi_SetRcnt0L(rcnt_reg_backup);

    //---- restore sound setting
    PMi_SetControl(PMIC_CTL_SND_PWR);
    SND_EndSleep();

    //---- clear status
    PMi_Work.status = PM_STATUS_READY;

    //---- send SLEEP_END command to ARM9
    PMi_SendPxiCommand(SPI_PXI_COMMAND_PM_SLEEP_END, 0, 0);

    //---- restore interrupts
    (void)OS_DisableInterrupts();      // CPSR-IRQ D (IME D in it)
    (void)OS_EnableIrqMask(prepIntrMask);
    (void)OS_RestoreInterrupts(prepIntrMode);   // CPSR-IRQ R
    (void)OS_RestoreIrq(prepIrq);      // IME   R
}
