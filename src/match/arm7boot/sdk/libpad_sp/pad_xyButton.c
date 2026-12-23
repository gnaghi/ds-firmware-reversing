/*---------------------------------------------------------------------------*
  Project:  NitroSDK - PAD
  File:     pad_xyButton.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pad_xyButton.c,v $
  Revision 1.14  2006/01/18 02:11:30  kitase_hirotake
  do-indent

  Revision 1.13  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.12  2004/06/11 11:20:34  terui
  close SDK_BB support.
  開閉検知ポートをR8->R7に変更

  Revision 1.11  2004/06/11 11:02:27  terui
  初期化時のGPIOポートのDirection設定処理をTEGとTSで切替。
  サンプリング時に開閉判定も同時に行う改造。

  Revision 1.10  2004/06/11 06:24:03  yada
  close SDK_BB support

  Revision 1.9  2004/04/06 06:35:19  yasu
  work for unused warning with SDK_TS

  Revision 1.8  2004/03/16 13:04:50  takano_makoto
  Add DEBUG button.

  Revision 1.7  2004/02/28 09:51:19  yasu
  Change it to be more safe on thread OS

  Revision 1.6  2004/02/25 11:30:21  yada
  systemClock→Tick に伴う変更

  Revision 1.5  2004/02/24 12:39:35  yada
  スペルミス修正

  Revision 1.4  2004/02/24 11:51:28  yada
  XYボタン走査時間をmilliSecondsで表記

  Revision 1.3  2004/02/18 06:02:45  yada
  BBとTEGのときのみRCNTの方向設定を行うようにした

  Revision 1.2  2004/02/18 04:18:40  yasu
  small fix

  Revision 1.1  2004/02/18 01:19:09  yada
  firstRelease


  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include <nitro_sp.h>

//---- パッドの XY ボタンを走査する間隔(OS_Alarmでのカウント)
#define PAD_XYBUTTON_PERIOD   OS_MicroSecondsToTicks( 4000 )

//---- XYボタン走査のためのアラーム
static OSAlarm PADi_XYButtonAlarm;

//---- XYボタン走査システムの使用フラグ
BOOL    PADi_XYButtonAvailable = FALSE;

static void PADi_XYButton_Callback(void *arg);

/*---------------------------------------------------------------------------*
  Name:         PAD_InitXYButton

  Description:  Start to sense XY-Button.
                Need to start systemClock and Alarm before this function.

  Arguments:    None.

  Returns:      TRUE if initialize, FALSE if not initialize.
 *---------------------------------------------------------------------------*/
BOOL PAD_InitXYButton(void)
{
    // To sense X&Y button, needs tick and alarm
    if (!(OS_IsTickAvailable() && OS_IsAlarmAvailable()))
    {
        SDK_WARNING(TRUE, "PAD Service are not starting...\n");
        return FALSE;
    }

    // avoid to start doubly
    if (PADi_XYButtonAvailable)
    {
        return FALSE;
    }


#if defined( SDK_TEG )
    {
        OSIntrMode enabled;

        enabled = OS_DisableInterrupts();
        // Gpio port R0,R1,R2,R3 turned to READ MODE
        EXIi_SetBitRcnt0H(REG_EXI_RCNT0_H_DIR_R0_MASK |
                          REG_EXI_RCNT0_H_DIR_R1_MASK |
                          REG_EXI_RCNT0_H_DIR_R2_MASK | REG_EXI_RCNT0_H_DIR_R3_MASK, 0x0000);
        (void)OS_RestoreInterrupts(enabled);
    }
#endif

    //---- setting periodic alarm
    OS_CreateAlarm(&PADi_XYButtonAlarm);
    OS_SetPeriodicAlarm(&PADi_XYButtonAlarm, OS_GetTick() + PAD_XYBUTTON_PERIOD,
                        PAD_XYBUTTON_PERIOD, &PADi_XYButton_Callback, 0);

    PADi_XYButtonAvailable = TRUE;
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         PADi_XYButton_Callback

  Description:  callback for periodic alarm to sense XY-Button

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void PADi_XYButton_Callback(void *arg)
{
#pragma unused( arg )

    u16     r;
    u16     fold = 0;

    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);  // Configure GPIO I/F
    r = EXIi_GetRcnt0H();

    // Detect fold
    if (r & EXI_GPIO_PADFOLD)
    {
        fold = PAD_DETECT_FOLD_MASK;
    }

    *(vu16 *)HW_BUTTON_XY_BUF = (u16)(((r & (EXI_GPIO_PADX |
                                             EXI_GPIO_PADY | EXI_GPIO_PADDEBUG)) << 10) | fold);
}
