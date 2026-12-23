/*---------------------------------------------------------------------------*
  Project:  NitroSDK - RTC - libraries
  File:     instruction.c

  Copyright 2003-2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: instruction.c,v $
  Revision 1.5  2005/03/22 07:08:05  terui
  RTC_WriteDate関数が想定通り動作しないのでこれを削除

  Revision 1.4  2005/02/28 05:26:03  yosizaki
  do-indent.

  Revision 1.3  2004/08/19 13:17:39  terui
  RTC_SetHourFormatにおいて、12時間表記に変更できないように改造。

  Revision 1.2  2004/05/12 11:00:52  terui
  コードサイズ圧縮のため、GPIO操作シーケンスをローカル関数化

  Revision 1.1  2004/05/12 02:36:59  terui
  initial upload

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    <nitro/rtc/ARM7/instruction.h>
#include    <nitro/rtc/ARM7/gpio.h>
#include    <nitro/exi/ARM7/genPort.h>


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void RtcChangeAlarmFormat24to12(RTCRawAlarm *alarm);
static void RtcChangeAlarmFormat12to24(RTCRawAlarm *alarm);
static void RtcGpioTransfer(u16 inst, u16 param, void *buf, u32 size);

/*---------------------------------------------------------------------------*
  Name:         RTC_Reset

  Description:  RTCデバイスをリセットする。
       Notice:  リセットにより、RTC内部時刻は 00年01月01日0曜00時00分00秒 になる。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_Reset(void)
{
    RTCRawStatus1 stat;

    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // リセットフラグをステータスレジスタ１に書き込み
    stat.reset = 1;
    RtcGpioTransfer(RTC_INSTRUCTION_WRITE, RTC_INSTRUCTION_STAT1, (void *)(&stat), 1);
}

/*---------------------------------------------------------------------------*
  Name:         RTC_SetHourFormat

  Description:  RTCでの時間表記フォーマットを変更する。

  Arguments:    format - 0 : 12時間表記
                         1 : 24時間表記

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_SetHourFormat(u16 format)
{
    RTCRawStatus1 stat1;
    RTCRawAlarm alarm;

    // 引数チェック
    format %= 2;
    if (format != 1)
    {
        // 12時間表記モードに変更しようとした場合は終了
        return;
    }

    // ステータス１レジスタ読み出し
    RTC_ReadStatus1(&stat1);

    // 時間フォーマットを確認
    if (stat1.format != format)
    {
        // 時間フォーマット変更
        stat1.format = format;
        RTC_WriteStatus1(&stat1);

        // アラーム１レジスタ読み出し
        RtcGpioTransfer(RTC_INSTRUCTION_READ, RTC_INSTRUCTION_ALARM1, (void *)(&alarm), 3);

        // 時間表記モード変更
        if (format == 0)
        {
            // 12時間表記に変更
            RtcChangeAlarmFormat24to12(&alarm);
        }
        else
        {
            // 24時間表記に変更
            RtcChangeAlarmFormat12to24(&alarm);
        }

        // アラーム１レジスタ書き込み
        RtcGpioTransfer(RTC_INSTRUCTION_WRITE, RTC_INSTRUCTION_ALARM1, (void *)(&alarm), 3);

        // アラーム２レジスタ読み出し
        RtcGpioTransfer(RTC_INSTRUCTION_READ, RTC_INSTRUCTION_ALARM2, (void *)(&alarm), 3);

        // 時間表記モード変更
        if (format == 0)
        {
            // 12時間表記に変更
            RtcChangeAlarmFormat24to12(&alarm);
        }
        else
        {
            // 24時間表記に変更
            RtcChangeAlarmFormat12to24(&alarm);
        }

        // アラーム２レジスタ書き込み
        RtcGpioTransfer(RTC_INSTRUCTION_WRITE, RTC_INSTRUCTION_ALARM2, (void *)(&alarm), 3);
    }
}

/*---------------------------------------------------------------------------*
  Name:         RTC_ReadDateTime

  Description:  日付・時刻を読み出す。

  Arguments:    data - 日付・時刻データを読み出すバッファ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_ReadDateTime(RTCRawData *data)
{
    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // 7バイト読み出し
    RtcGpioTransfer(RTC_INSTRUCTION_READ, RTC_INSTRUCTION_FULL, (void *)data, 7);
}

/*---------------------------------------------------------------------------*
  Name:         RTC_WriteDateTime

  Description:  日付・時刻を書き込む。

  Arguments:    data - 日付・時刻データの格納されているバッファ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_WriteDateTime(const RTCRawData *data)
{
    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // 7バイト書き込み
    RtcGpioTransfer(RTC_INSTRUCTION_WRITE, RTC_INSTRUCTION_FULL, (void *)data, 7);
}

/*---------------------------------------------------------------------------*
  Name:         RTC_ReadDate

  Description:  日付を読み出す。

  Arguments:    date - 日付データを読み出すバッファ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_ReadDate(RTCRawDate *date)
{
    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // 4バイト読み出し
    RtcGpioTransfer(RTC_INSTRUCTION_READ, RTC_INSTRUCTION_FULL, (void *)date, 4);
}

/*---------------------------------------------------------------------------*
  Name:         RTC_ReadTime

  Description:  時刻を読み出す。

  Arguments:    time - 時刻データを読み出すバッファ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_ReadTime(RTCRawTime *time)
{
    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // 3バイト読み出し
    RtcGpioTransfer(RTC_INSTRUCTION_READ, RTC_INSTRUCTION_TIME, (void *)time, 3);
}

/*---------------------------------------------------------------------------*
  Name:         RTC_WriteTime

  Description:  時刻を書き込む。

  Arguments:    time - 時刻データの格納されているバッファ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_WriteTime(const RTCRawTime *time)
{
    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // 3バイト書き込み
    RtcGpioTransfer(RTC_INSTRUCTION_WRITE, RTC_INSTRUCTION_TIME, (void *)time, 3);
}

/*---------------------------------------------------------------------------*
  Name:         RTC_ReadPulse

  Description:  周波数定常割込みレジスタを読み出す。

  Arguments:    pulse - パルスデータを読み出すバッファ。

  Returns:      BOOL  - デバイスの割込みモードが周波数定常割込みモードでない場合、
                        FALSEを返す。
 *---------------------------------------------------------------------------*/
BOOL RTC_ReadPulse(RTCRawPulse *pulse)
{
    RTCRawStatus2 stat2;

    // ステータス２レジスタを読み出し
    RTC_ReadStatus2(&stat2);

    // 割込みモードを確認
    if ((stat2.intr_mode & RTC_INTERRUPT_MASK_PULSE) == RTC_INTERRUPT_MODE_PULSE)
    {
        // 割込みレジスタ1から1バイト読み出し
        RtcGpioTransfer(RTC_INSTRUCTION_READ, RTC_INSTRUCTION_PULSE, (void *)pulse, 1);
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         RTC_WritePulse

  Description:  周波数定常割込みレジスタを書き込む。

  Arguments:    pulse - パルスデータの格納されているバッファ。

  Returns:      BOOL  - デバイスの割込みモードが周波数定常割込みモードでない場合、
                        FALSEを返す。
 *---------------------------------------------------------------------------*/
BOOL RTC_WritePulse(const RTCRawPulse *pulse)
{
    RTCRawStatus2 stat2;

    // ステータス２レジスタ2を読み出し
    RTC_ReadStatus2(&stat2);

    // 割込みモードを確認
    if ((stat2.intr_mode & RTC_INTERRUPT_MASK_PULSE) == RTC_INTERRUPT_MODE_PULSE)
    {
        // 割込みレジスタ1に1バイト書き込み
        RtcGpioTransfer(RTC_INSTRUCTION_WRITE, RTC_INSTRUCTION_PULSE, (void *)pulse, 1);
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         RTC_ReadAlarm1

  Description:  アラーム１レジスタを読み出す。
                曜日、時、分をそれぞれ1バイトで取得。

  Arguments:    alarm - アラームデータの格納されているバッファ。

  Returns:      BOOL  - デバイスの割込みモードが周波数定常割込みモードでない場合、
                        FALSEを返す。
 *---------------------------------------------------------------------------*/
BOOL RTC_ReadAlarm1(RTCRawAlarm *alarm)
{
    RTCRawStatus2 stat2;

    // ステータスレジスタ2を読み出し
    RTC_ReadStatus2(&stat2);

    // 割込みモードを確認
    if (stat2.intr_mode == RTC_INTERRUPT_MODE_ALARM)
    {
        // 割込みレジスタ1から3バイト読み出し
        RtcGpioTransfer(RTC_INSTRUCTION_READ, RTC_INSTRUCTION_ALARM1, (void *)alarm, 3);
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         RTC_WriteAlarm1

  Description:  アラーム１レジスタを書き込む。
                曜日、時、分をそれぞれ1バイトで格納。

  Arguments:    alarm - アラームデータの格納されているバッファ。

  Returns:      BOOL  - デバイスの割込みモードがアラーム１モードでない場合、
                        FALSEを返す。
 *---------------------------------------------------------------------------*/
BOOL RTC_WriteAlarm1(const RTCRawAlarm *alarm)
{
    RTCRawStatus2 stat2;

    // ステータスレジスタ2を読み出し
    RTC_ReadStatus2(&stat2);

    // 割込みモードを確認
    if (stat2.intr_mode == RTC_INTERRUPT_MODE_ALARM)
    {
        // 割込みレジスタ1に3バイト書き込み
        RtcGpioTransfer(RTC_INSTRUCTION_WRITE, RTC_INSTRUCTION_ALARM1, (void *)alarm, 3);
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         RTC_ReadAlarm2

  Description:  アラーム２レジスタを読み出す。
                曜日、時、分をそれぞれ1バイトで取得。

  Arguments:    alarm - アラームデータを読み出すバッファ。

  Returns:      BOOL  - デバイスのアラーム２割込みが禁止されている場合、
                        FALSEを返す。
 *---------------------------------------------------------------------------*/
BOOL RTC_ReadAlarm2(RTCRawAlarm *alarm)
{
    RTCRawStatus2 stat2;

    // ステータスレジスタ2を読み出し
    RTC_ReadStatus2(&stat2);

    if (stat2.intr2_mode)
    {
        // 割込みレジスタ2から3バイト読み出し
        RtcGpioTransfer(RTC_INSTRUCTION_READ, RTC_INSTRUCTION_ALARM2, (void *)alarm, 3);
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         RTC_WriteAlarm2

  Description:  アラーム２レジスタを書き込む。
                曜日、時、分をそれぞれ1バイトで格納。

  Arguments:    alarm - アラームデータの格納されているバッファ。

  Returns:      BOOL  - デバイスのアラーム２割込みが禁止されている場合、
                        FALSEを返す。
 *---------------------------------------------------------------------------*/
BOOL RTC_WriteAlarm2(const RTCRawAlarm *alarm)
{
    RTCRawStatus2 stat2;

    // ステータスレジスタ2を読み出し
    RTC_ReadStatus2(&stat2);

    if (stat2.intr2_mode)
    {
        // 割込みレジスタ2に3バイト書き込み
        RtcGpioTransfer(RTC_INSTRUCTION_WRITE, RTC_INSTRUCTION_ALARM2, (void *)alarm, 3);
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         RTC_ReadStatus1

  Description:  ステータス１レジスタを読み出す。

  Arguments:    stat - レジスタデータを読み出すバッファ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_ReadStatus1(RTCRawStatus1 *stat)
{
    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // 1バイト読み出し
    RtcGpioTransfer(RTC_INSTRUCTION_READ, RTC_INSTRUCTION_STAT1, (void *)stat, 1);
}

/*---------------------------------------------------------------------------*
  Name:         RTC_WriteStatus1

  Description:  ステータス１レジスタを書き込む。

  Arguments:    stat - 設定するデータの格納されているバッファ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_WriteStatus1(const RTCRawStatus1 *stat)
{
    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // 1バイト書き込み
    RtcGpioTransfer(RTC_INSTRUCTION_WRITE, RTC_INSTRUCTION_STAT1, (void *)stat, 1);
}

/*---------------------------------------------------------------------------*
  Name:         RTC_ReadStatus2

  Description:  ステータス２レジスタを読み出す。

  Arguments:    stat - レジスタデータを読み出すバッファ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_ReadStatus2(RTCRawStatus2 *stat)
{
    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // 1バイト読み出し
    RtcGpioTransfer(RTC_INSTRUCTION_READ, RTC_INSTRUCTION_STAT2, (void *)stat, 1);
}

/*---------------------------------------------------------------------------*
  Name:         RTC_WriteStatus2

  Description:  ステータス２レジスタを書き込む。

  Arguments:    stat - 設定するデータの格納されているバッファ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_WriteStatus2(const RTCRawStatus2 *stat)
{
    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // 1バイト書き込み
    RtcGpioTransfer(RTC_INSTRUCTION_WRITE, RTC_INSTRUCTION_STAT2, (void *)stat, 1);
}

/*---------------------------------------------------------------------------*
  Name:         RTC_ReadAdjust

  Description:  クロック調整用レジスタを読み出す。

  Arguments:    adjust - レジスタデータを読み出すバッファ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_ReadAdjust(RTCRawAdjust *adjust)
{
    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // 1バイト読み出し
    RtcGpioTransfer(RTC_INSTRUCTION_READ, RTC_INSTRUCTION_ADJUST, (void *)adjust, 1);
}

/*---------------------------------------------------------------------------*
  Name:         RTC_WriteAdjust

  Description:  クロック調整用レジスタを書き込む。

  Arguments:    adjust - レジスタデータの格納されているバッファ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_WriteAdjust(const RTCRawAdjust *adjust)
{
    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // 1バイト書き込み
    RtcGpioTransfer(RTC_INSTRUCTION_WRITE, RTC_INSTRUCTION_ADJUST, (void *)adjust, 1);
}

/*---------------------------------------------------------------------------*
  Name:         RTC_ReadFree

  Description:  フリーレジスタを読み出す。

  Arguments:    free - レジスタデータを読み出すバッファ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_ReadFree(RTCRawFree *free)
{
    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // 1バイト読み出し
    RtcGpioTransfer(RTC_INSTRUCTION_READ, RTC_INSTRUCTION_FREE, (void *)free, 1);
}

/*---------------------------------------------------------------------------*
  Name:         RTC_WriteFree

  Description:  フリーレジスタを書き込む。

  Arguments:    free - レジスタデータの格納されているバッファ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_WriteFree(const RTCRawFree *free)
{
    // EXIをGPIOモードに
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);

    // 1バイト書き込み
    RtcGpioTransfer(RTC_INSTRUCTION_WRITE, RTC_INSTRUCTION_FREE, (void *)free, 1);
}

/*---------------------------------------------------------------------------*
  Name:         RtcChangeAlarmFormat24to12

  Description:  アラーム設定構造体を24時間表記から12時間表記に変更する。

  Arguments:    alarm - 設定変更するアラーム設定構造体。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void RtcChangeAlarmFormat24to12(RTCRawAlarm *alarm)
{
    switch (alarm->hour)
    {
        // 0時 ~ 11時
    case 0x00:
    case 0x01:
    case 0x02:
    case 0x03:
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x07:
    case 0x08:
    case 0x09:
    case 0x10:
    case 0x11:
        // 24時間表記と同じなので、念のためp.m.ビットだけ落とす
        alarm->afternoon = 0x0;
        break;
        // 12時 ~ 19時 、 22時 ~ 23時
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x22:
    case 0x23:
        alarm->afternoon = 0x1;
        alarm->hour -= 0x12;
        break;
        // 20時 、 21時
    case 0x20:
    case 0x21:
        alarm->afternoon = 0x1;
        alarm->hour -= 0x18;
        break;
        // 不正な設定
    default:
        alarm->afternoon = 0x0;
        alarm->hour = 0x00;
    }
}

/*---------------------------------------------------------------------------*
  Name:         RtcChangeAlarmFormat12to24

  Description:  アラーム設定構造体を12時間表記から24時間表記に変更する。

  Arguments:    alarm - 設定変更するアラーム設定構造体。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void RtcChangeAlarmFormat12to24(RTCRawAlarm *alarm)
{
    switch (alarm->hour)
    {
        // 0時 ~ 7時 、 10時 ~ 11時
    case 0x00:
    case 0x01:
    case 0x02:
    case 0x03:
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x07:
    case 0x10:
    case 0x11:
        if (alarm->afternoon)
        {
            alarm->hour += 0x12;
        }
        break;
        // 8時 、 9時
    case 0x08:
    case 0x09:
        if (alarm->afternoon)
        {
            alarm->hour += 0x18;
        }
        break;
        // 12時 ~ 23時
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
        // すでに24時間表記
        alarm->afternoon = 0x1;
        break;
        // 不正な設定
    default:
        alarm->afternoon = 0x0;
        alarm->hour = 0x00;
    }
}

/*---------------------------------------------------------------------------*
  Name:         RtcGpioTransfer

  Description:  GPIOを操作する共通シーケンス

  Arguments:    inst  - インストラクション。
                param - パラメータ。
                buf   - 操作対象バッファ
                size  - 操作バイト数。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void RtcGpioTransfer(u16 inst, u16 param, void *buf, u32 size)
{
    RTCi_GpioStart();
    RTCi_GpioSendCommand(inst, param);
    switch (inst)
    {
    case RTC_INSTRUCTION_READ:
        RTCi_GpioReceiveData(buf, size);
        break;
    case RTC_INSTRUCTION_WRITE:
        RTCi_GpioSendData(buf, size);
        break;
    }
    RTCi_GpioEnd();
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
