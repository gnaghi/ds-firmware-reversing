/* nioufw: NitroSDK 3.2 rtc/ARM7 control.c adapted to the firmware's older RTC library (SDK_VERSION_MAJOR < 3):
   RtcReturnResult sends the result once (no retry loop); RtcInitialize neither clears the alarms nor fixes the
   day of week; RTC_Init has no re-entry guard and uses the polling thread (no SIO alarm interrupt); the
   READ/WRITE DATE, TIME and PULSE commands do not exist, and WRITE_DATETIME is accepted in FINALROM.
   All 7 functions byte-exact (0x0380216C..0x03802610). */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - RTC - libraries
  File:     control.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: control.c,v $
  Revision 1.21  2006/01/18 02:11:20  kitase_hirotake
  do-indent

  Revision 1.20  2005/07/21 09:39:43  terui
  初期化時に読み出した日付・時刻をARM9との共有メモリに書いておくよう改造。

  Revision 1.19  2005/07/05 07:42:56  kitase_hirotake
  FINALROMでは日時情報を変更できないようにした

  Revision 1.18  2005/03/22 07:09:00  terui
  RTC_WriteDate関数が想定通り動作しないのでこれを別方法による書き込みに変更。

  Revision 1.17  2005/02/28 05:26:03  yosizaki
  do-indent.

  Revision 1.16  2005/02/18 12:42:10  seiki_masashi
  warning 対策

  Revision 1.15  2004/10/06 05:49:22  terui
  RTC_Init内で日付と曜日の整合性確認を行う仕様を追加。

  Revision 1.14  2004/10/06 00:09:02  terui
  アラーム割込みの方式を本当の割込みを用いた方式に統一。

  Revision 1.13  2004/09/16 05:44:44  terui
  FINALROM版とそれ以外とでアラーム割込みのキャッチ方法を切り替えるよう改造。

  Revision 1.12  2004/08/20 10:15:46  terui
  アラーム割込みのキャッチ方法を追加し、コンパイルスイッチで選択可能なように改造。

  Revision 1.11  2004/08/19 10:47:58  terui
  初期化時に確実に24時間表記モードとなるように修正。

  Revision 1.10  2004/06/23 05:07:54  terui
  PXIコールバック内でのOS_SendMessageをNOBLOCKに変更。

  Revision 1.9  2004/06/06 23:57:33  terui
  オーバーレイロード時にbssがクリアされない不具合に暫定対応。

  Revision 1.8  2004/05/31 08:43:54  terui
  アラーム割込み時の応答を変更。

  Revision 1.7  2004/05/21 10:45:15  terui
  Delete checking OS_Thread already running.

  Revision 1.6  2004/05/19 09:14:09  terui
  デバッグ用に一部変更

  Revision 1.5  2004/05/17 11:03:45  terui
  メッセージ発行に失敗した場合FATAL_ERRORを返すよう修正

  Revision 1.4  2004/05/17 08:44:23  terui
  排他エラーをBUSYで返すよう変更

  Revision 1.3  2004/05/17 02:10:13  terui
  スレッド内の応答返信時の処理を変更

  Revision 1.2  2004/05/12 11:02:19  terui
  スレッド優先度のASSERTを削除

  Revision 1.1  2004/05/12 02:36:59  terui
  initial upload

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    <nitro/rtc/ARM7/control.h>
#include    <nitro/rtc/ARM7/instruction.h>
#include    <nitro/rtc/common/fifo.h>
#include    <nitro/pxi.h>
#include    <nitro/exi/ARM7/genPort.h>

/*---------------------------------------------------------------------------*
    定数定義
 *---------------------------------------------------------------------------*/
/*  RTCアラームを割込みで検出するスイッチ。
    defineされていないとポーリングスレッドによる方式となる。
    2004/10/06現在、IS-NITRO-DEBUGGERソフトウェアにてRTCの割込み線の
    競合問題に対する対策が施されたので、本当の割込みを使用した方式に
    統一する。  */
/* nioufw: the 2.0 firmware library polls the alarm */

/*---------------------------------------------------------------------------*
    静的変数定義
 *---------------------------------------------------------------------------*/
static u16 rtcInitialized;             // 初期化確認フラグ
static RTCWork rtcWork;                // ワーク変数をまとめた構造体


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void RtcPxiCallback(PXIFifoTag tag, u32 data, BOOL err);
static void RtcReturnResult(u16 command, RTCPxiResult result);
static void RtcThread(void *arg);
#ifdef  RTC_ALARM_CATCH_BY_INTR
static void RtcAlarmIntr(void);
#else
static void RtcPollingThread(void *arg);
static void RtcPollingAlarm(void *arg);
#endif
static void RtcInitialize(void);
static u32 RtcGetDayOfWeek(u32 year, u32 month, u32 day);
static u32 RtcBCD2HEX(u32 bcd);


/*---------------------------------------------------------------------------*
  Name:         RTC_Init

  Description:  RTCライブラリを初期化する。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void RTC_Init(u32 priority)
{
    // 初期化済みを確認
    rtcInitialized = 1;

    // RTCデバイスのイニシャライズ処理を行う
    rtcWork.busy = TRUE;
    RtcInitialize();
    rtcWork.busy = FALSE;

    // PXI関連を初期化
    PXI_Init();
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_RTC, RtcPxiCallback);

    // 実処理を行うスレッドを作成
    OS_InitMessageQueue(&(rtcWork.msgQ), rtcWork.msgArray, RTC_MESSAGE_ARRAY_MAX);
    OS_CreateThread(&(rtcWork.thread),
                    RtcThread,
                    0,
                    (void *)(rtcWork.stack + (RTC_THREAD_STACK_SIZE / sizeof(u64))),
                    RTC_THREAD_STACK_SIZE, priority);
    OS_WakeupThreadDirect(&(rtcWork.thread));

#ifdef  RTC_ALARM_CATCH_BY_INTR
    {
        OSIntrMode enabled;

        // 割込み設定前準備
        EXIi_SelectRcnt(EXI_GPIOIF_GPIO);
        EXIi_SetBitRcnt0L(REG_EXI_RCNT0_L_DIR_SI_MASK, 0x0000);
        EXIi_SetBitRcnt0L(REG_EXI_RCNT0_L_I_MASK, REG_EXI_RCNT0_L_I_MASK);
        /* 他のライブラリなどにGPIO以外のモードに切り替えられてしまうと破綻する。 */

        // SIO割込みを設定
        enabled = OS_DisableInterrupts();
        (void)OS_SetIrqFunction(OS_IE_SIO, RtcAlarmIntr);
        (void)OS_EnableIrqMask(OS_IE_SIO);
        (void)OS_RestoreInterrupts(enabled);
    }
#else
    // ポーリング用スレッドを作成
    OS_InitThreadQueue(&(rtcWork.pollingQ));
    OS_CreateThread(&(rtcWork.polling),
                    RtcPollingThread,
                    0,
                    (void *)(rtcWork.pollingStack + (RTC_POLLING_STACK_SIZE / sizeof(u64))),
                    RTC_POLLING_STACK_SIZE, priority - 1);
    OS_WakeupThreadDirect(&(rtcWork.polling));

    // ポーリング用スレッドを定期的に起こすタイマーを開始
    if (!OS_IsAlarmAvailable())
    {
        OS_InitAlarm();
    }
    OS_CreateAlarm(&(rtcWork.pollingAlarm));
    OS_SetPeriodicAlarm(&(rtcWork.pollingAlarm), OS_GetTick(), RTC_POLLING_SPAN_TICK,   // アラーム間隔をTickで指定
                        RtcPollingAlarm, NULL);
#endif
}

/*---------------------------------------------------------------------------*
  Name:         RtcPxiCallback

  Description:  PXI経由で受信したデータを解析する。

  Arguments:    tag -  PXI種別を示すタグ。
                data - 受信したデータ。下位26bitが有効。
                err -  PXI通信におけるエラーフラグ。
                       ARM9側にて同種別のPXIが初期化されていないことを示す。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void RtcPxiCallback(PXIFifoTag tag, u32 data, BOOL err)
{
#pragma unused( tag )

    u16     command;

    // PXI通信エラーをチェック
    if (err)
    {
        return;
    }

    // 受信したコマンドを解析
    command = (u16)((data & RTC_PXI_COMMAND_MASK) >> RTC_PXI_COMMAND_SHIFT);
    switch (command)
    {
        // 既知のコマンド群
    case RTC_PXI_COMMAND_RESET:
    case RTC_PXI_COMMAND_SET_HOUR_FORMAT:
    case RTC_PXI_COMMAND_READ_DATETIME:
/* nioufw: not handled by the 2.0 firmware library */
    case RTC_PXI_COMMAND_READ_ALARM1:
    case RTC_PXI_COMMAND_READ_ALARM2:
    case RTC_PXI_COMMAND_READ_STATUS1:
    case RTC_PXI_COMMAND_READ_STATUS2:
    case RTC_PXI_COMMAND_READ_ADJUST:
    case RTC_PXI_COMMAND_READ_FREE:
/* nioufw: the 2.0 library accepts WRITE_DATETIME even in FINALROM */
    case RTC_PXI_COMMAND_WRITE_DATETIME:
    case RTC_PXI_COMMAND_WRITE_ALARM1:
    case RTC_PXI_COMMAND_WRITE_ALARM2:
    case RTC_PXI_COMMAND_WRITE_STATUS1:
    case RTC_PXI_COMMAND_WRITE_STATUS2:
    case RTC_PXI_COMMAND_WRITE_ADJUST:
    case RTC_PXI_COMMAND_WRITE_FREE:
        // 排他状態を確認
        if (rtcWork.busy)
        {
            RtcReturnResult(command, RTC_PXI_RESULT_BUSY);
        }
        else
        {
            // 排他ロック施錠
            rtcWork.busy = TRUE;
            rtcWork.command = command;
            // スレッドを再開
            if (!OS_SendMessage(&(rtcWork.msgQ), NULL, OS_MESSAGE_NOBLOCK))
            {
                RtcReturnResult(command, RTC_PXI_RESULT_FATAL_ERROR);
            }
        }
        break;

        // 未知のコマンド
    default:
        RtcReturnResult(command, RTC_PXI_RESULT_INVALID_COMMAND);
    }
}

/*---------------------------------------------------------------------------*
  Name:         RtcReturnResult

  Description:  PXI経由で処理結果をARM9に送信する。

  Arguments:    command - 処理したコマンド。
                result -  処理結果。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void RtcReturnResult(u16 command, RTCPxiResult result)
{
    (void)PXI_SendWordByFifo(PXI_FIFO_TAG_RTC,
                             (u32)(RTC_PXI_RESULT_BIT_MASK |
                                   ((command << RTC_PXI_COMMAND_SHIFT) & RTC_PXI_COMMAND_MASK)
                                   | ((result << RTC_PXI_RESULT_SHIFT) & RTC_PXI_RESULT_MASK)), 0);
}

/*---------------------------------------------------------------------------*
  Name:         RtcThread

  Description:  RTC操作の実処理を行うスレッド。

  Arguments:    arg - 使用しない。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void RtcThread(void *arg)
{
#pragma unused( arg )

    OSMessage msg;
    RTCRawData *prd;

    prd = (RTCRawData *)(OS_GetSystemWork()->real_time_clock);
    while (TRUE)
    {
        // メッセージが発行されるまで寝る
        (void)OS_ReceiveMessage(&(rtcWork.msgQ), &msg, OS_MESSAGE_BLOCK);

        // コマンドに従って各種処理を実行
        switch (rtcWork.command)
        {
            // リセット
        case RTC_PXI_COMMAND_RESET:
            RTC_Reset();
            rtcWork.busy = FALSE;      // 排他ロック開錠
            RtcReturnResult(RTC_PXI_COMMAND_RESET, RTC_PXI_RESULT_SUCCESS);     // ARM9に処理の成功を通達
            break;

            // 時間フォーマット設定
        case RTC_PXI_COMMAND_SET_HOUR_FORMAT:
            RTC_SetHourFormat((u16)(prd->a.status1.format));
            rtcWork.busy = FALSE;      // 排他ロック開錠
            RtcReturnResult(RTC_PXI_COMMAND_SET_HOUR_FORMAT, RTC_PXI_RESULT_SUCCESS);   // ARM9に処理の成功を通達
            break;

            // 日付・時刻読み出し
        case RTC_PXI_COMMAND_READ_DATETIME:
            RTC_ReadDateTime(prd);
            rtcWork.busy = FALSE;      // 排他ロック開錠
            RtcReturnResult(RTC_PXI_COMMAND_READ_DATETIME, RTC_PXI_RESULT_SUCCESS);     // ARM9に処理の成功を通達
            break;

            // 日付読み出し
/* nioufw: not handled by the 2.0 firmware library */

            // 時刻読み出し
/* nioufw: not handled by the 2.0 firmware library */

            // パルス読み出し
/* nioufw: not handled by the 2.0 firmware library */

            // アラーム１読み出し
        case RTC_PXI_COMMAND_READ_ALARM1:
            if (!RTC_ReadAlarm1(&(prd->a.alarm)))
            {
                rtcWork.busy = FALSE;  // 排他ロック開錠
                RtcReturnResult(RTC_PXI_COMMAND_READ_ALARM1, RTC_PXI_RESULT_ILLEGAL_STATUS);    // ARM9に処理の失敗を通達
            }
            else
            {
                rtcWork.busy = FALSE;  // 排他ロック開錠
                RtcReturnResult(RTC_PXI_COMMAND_READ_ALARM1, RTC_PXI_RESULT_SUCCESS);   // ARM9に処理の成功を通達
            }
            break;
            // アラーム２読み出し
        case RTC_PXI_COMMAND_READ_ALARM2:
            if (!RTC_ReadAlarm2(&(prd->a.alarm)))
            {
                rtcWork.busy = FALSE;  // 排他ロック開錠
                RtcReturnResult(RTC_PXI_COMMAND_READ_ALARM2, RTC_PXI_RESULT_ILLEGAL_STATUS);    // ARM9に処理の失敗を通達
            }
            else
            {
                rtcWork.busy = FALSE;  // 排他ロック開錠
                RtcReturnResult(RTC_PXI_COMMAND_READ_ALARM2, RTC_PXI_RESULT_SUCCESS);   // ARM9に処理の成功を通達
            }
            break;

            // ステータス１レジスタ読み出し
        case RTC_PXI_COMMAND_READ_STATUS1:
            RTC_ReadStatus1(&(prd->a.status1));
            rtcWork.busy = FALSE;      // 排他ロック開錠
            RtcReturnResult(RTC_PXI_COMMAND_READ_STATUS1, RTC_PXI_RESULT_SUCCESS);      // ARM9に処理の成功を通達
            break;

            // ステータス２レジスタ読み出し
        case RTC_PXI_COMMAND_READ_STATUS2:
            RTC_ReadStatus2(&(prd->a.status2));
            rtcWork.busy = FALSE;      // 排他ロック開錠
            RtcReturnResult(RTC_PXI_COMMAND_READ_STATUS2, RTC_PXI_RESULT_SUCCESS);      // ARM9に処理の成功を通達
            break;

            // クロック調整用レジスタ読み出し
        case RTC_PXI_COMMAND_READ_ADJUST:
            RTC_ReadAdjust(&(prd->a.adjust));
            rtcWork.busy = FALSE;      // 排他ロック開錠
            RtcReturnResult(RTC_PXI_COMMAND_READ_ADJUST, RTC_PXI_RESULT_SUCCESS);       // ARM9に処理の成功を通達
            break;

            // フリーレジスタ読み出し
        case RTC_PXI_COMMAND_READ_FREE:
            RTC_ReadFree(&(prd->a.free));
            rtcWork.busy = FALSE;      // 排他ロック開錠
            RtcReturnResult(RTC_PXI_COMMAND_READ_FREE, RTC_PXI_RESULT_SUCCESS); // ARM9に処理の成功を通達
            break;

            // 日付・時刻書き込み
        case RTC_PXI_COMMAND_WRITE_DATETIME:
            RTC_WriteDateTime(prd);
            rtcWork.busy = FALSE;      // 排他ロック開錠
            RtcReturnResult(RTC_PXI_COMMAND_WRITE_DATETIME, RTC_PXI_RESULT_SUCCESS);    // ARM9に処理の成功を通達
            break;

            // 日付書き込み
/* nioufw: not handled by the 2.0 firmware library */

            // 時刻書き込み
/* nioufw: not handled by the 2.0 firmware library */

            // パルス書き込み
/* nioufw: not handled by the 2.0 firmware library */

            // アラーム１書き込み
        case RTC_PXI_COMMAND_WRITE_ALARM1:
            if (!RTC_WriteAlarm1(&(prd->a.alarm)))
            {
                rtcWork.busy = FALSE;  // 排他ロック開錠
                RtcReturnResult(RTC_PXI_COMMAND_WRITE_ALARM1, RTC_PXI_RESULT_ILLEGAL_STATUS);   // ARM9に処理の失敗を通達
            }
            else
            {
                rtcWork.busy = FALSE;  // 排他ロック開錠
                RtcReturnResult(RTC_PXI_COMMAND_WRITE_ALARM1, RTC_PXI_RESULT_SUCCESS);  // ARM9に処理の成功を通達
            }
            break;

            // アラーム２書き込み
        case RTC_PXI_COMMAND_WRITE_ALARM2:
            if (!RTC_WriteAlarm2(&(prd->a.alarm)))
            {
                rtcWork.busy = FALSE;  // 排他ロック開錠
                RtcReturnResult(RTC_PXI_COMMAND_WRITE_ALARM2, RTC_PXI_RESULT_ILLEGAL_STATUS);   // ARM9に処理の失敗を通達
            }
            else
            {
                rtcWork.busy = FALSE;  // 排他ロック開錠
                RtcReturnResult(RTC_PXI_COMMAND_WRITE_ALARM2, RTC_PXI_RESULT_SUCCESS);  // ARM9に処理の失敗を通達
            }
            break;

            // ステータス１レジスタ書き込み
        case RTC_PXI_COMMAND_WRITE_STATUS1:
            RTC_WriteStatus1(&(prd->a.status1));
            rtcWork.busy = FALSE;      // 排他ロック開錠
            RtcReturnResult(RTC_PXI_COMMAND_WRITE_STATUS1, RTC_PXI_RESULT_SUCCESS);
            break;

            // ステータス２レジスタ書き込み
        case RTC_PXI_COMMAND_WRITE_STATUS2:
            RTC_WriteStatus2(&(prd->a.status2));
            rtcWork.busy = FALSE;      // 排他ロック開錠
            RtcReturnResult(RTC_PXI_COMMAND_WRITE_STATUS2, RTC_PXI_RESULT_SUCCESS);
            break;

            // クロック調整用レジスタ書き込み
        case RTC_PXI_COMMAND_WRITE_ADJUST:
            RTC_WriteAdjust(&(prd->a.adjust));
            rtcWork.busy = FALSE;      // 排他ロック開錠
            RtcReturnResult(RTC_PXI_COMMAND_WRITE_ADJUST, RTC_PXI_RESULT_SUCCESS);
            break;

            // フリーレジスタ書き込み
        case RTC_PXI_COMMAND_WRITE_FREE:
            RTC_WriteFree(&(prd->a.free));
            rtcWork.busy = FALSE;      // 排他ロック開錠
            RtcReturnResult(RTC_PXI_COMMAND_WRITE_FREE, RTC_PXI_RESULT_SUCCESS);
            break;

            // サポートしないコマンド
        default:
            {
                u16     comm;

                comm = rtcWork.command;
                rtcWork.busy = FALSE;  // 排他ロック開錠
                RtcReturnResult(comm, RTC_PXI_RESULT_INVALID_COMMAND);
            }
        }
    }
}

#ifdef  RTC_ALARM_CATCH_BY_INTR
/*---------------------------------------------------------------------------*
  Name:         RtcAlarmIntr

  Description:  RTCアラーム用割込みハンドラ。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void RtcAlarmIntr(void)
{
    RTCRawStatus1 stat1;
    RTCRawStatus2 stat2;
    u32     intr_num;

    OS_Printf("ARM7: SIO interrupt!\n");
    // ステータス１レジスタを読み出し
    RTC_ReadStatus1(&stat1);
    if (stat1.intr1 || stat1.intr2)
    {
        // ステータス２レジスタを読み出し
        RTC_ReadStatus2(&stat2);
        intr_num = 0;
        // アラームを止める
        if (stat1.intr1)
        {
            intr_num |= 0x01;
            stat2.intr_mode = RTC_INTERRUPT_MODE_NONE;
        }
        if (stat1.intr2)
        {
            intr_num |= 0x02;
            stat2.intr2_mode = 0x0;
        }
        // ステータス２レジスタ書き込み
        RTC_WriteStatus2(&stat2);
        // PXI経由でARM9に割込みを通知
        RtcReturnResult(RTC_PXI_COMMAND_INTERRUPT, (RTCPxiResult)intr_num);
    }
}

#else
/*---------------------------------------------------------------------------*
  Name:         RtcPollingThread

  Description:  割込み状態を確認するポーリング用スレッド。
                PXI経由のリクエストを処理するスレッドより高い優先度で実行され、
                GPIOを操作するインストラクションが重ならないように処理。
                PXI経由のリクエストを処理中ならばそちらを優先させる。
                PXI経由のリクエストを処理でなければ処理の途中で割込まれても
                自分の処理が一旦完了するまでCPUリソースを離さない。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void RtcPollingThread(void *arg)
{
#pragma unused( arg )

    RTCRawStatus1 stat1, old;
    RTCRawStatus2 stat2;
    u32     intr_num;

    old.intr1 = 0;
    old.intr2 = 0;
    while (TRUE)
    {
        // タイマーに起こされるまで寝る
        OS_SleepThread(&(rtcWork.pollingQ));

        // PXIリクエスト処理スレッドの動作状況を排他フラグで確認
        if (!rtcWork.busy)
        {
            // ステータス１レジスタを読み出し
            RTC_ReadStatus1(&stat1);
            // 割込み判断
            if (((stat1.intr1 - old.intr1) == 1) || ((stat1.intr2 - old.intr2) == 1))
            {
                // ステータス２レジスタを読み出し
                RTC_ReadStatus2(&stat2);
                intr_num = 0x0000;
                // アラームを止める
                if (stat1.intr1)
                {
                    intr_num |= 0x0001;
                    stat2.intr_mode = RTC_INTERRUPT_MODE_NONE;
                }
                if (stat1.intr2)
                {
                    intr_num |= 0x0002;
                    stat2.intr2_mode = 0x0;
                }
                // ステータス２レジスタを書き込み
                RTC_WriteStatus2(&stat2);
                // PXI経由でARM9に割込みを通知
                RtcReturnResult(RTC_PXI_COMMAND_INTERRUPT, (RTCPxiResult)intr_num);
            }
            old = stat1;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         RtcPollingAlarm

  Description:  RTC割込みチェックのポーリング用タイマーハンドラ。

  Arguments:    arg  - 未使用。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void RtcPollingAlarm(void *arg)
{
#pragma unused( arg )

    // ポーリングスレッドを起こす
    OS_WakeupThread(&(rtcWork.pollingQ));

}

#endif

/*---------------------------------------------------------------------------*
  Name:         RtcInitialize

  Description:  必要に応じてRTCの初期化処理を行う。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void RtcInitialize(void)
{
    RTCRawStatus1 stat1;
    RTCRawStatus2 stat2;

    // ステータスレジスタ読み出し
    RTC_ReadStatus1(&stat1);
    RTC_ReadStatus2(&stat2);
    // 電源投入、電源電圧低下、ICテストの各フラグを確認
    if (stat1.poc || stat1.bld || stat2.test)
    {
        // リセット実行
        stat1.reset = 1;
        RTC_WriteStatus1(&stat1);
    }

    RTC_SetHourFormat(1);
}

/*---------------------------------------------------------------------------*
  Name:         RtcGetDayOfWeek

  Description:  年月日から曜日を計算する。

  Arguments:    year    -   年
                month   -   月
                day     -   日

  Returns:      u32     -   曜日を返す。
                            0: Sunday ～ 6: Saturday
 *---------------------------------------------------------------------------*/
static u32 RtcGetDayOfWeek(u32 year, u32 month, u32 day)
{
    if (month == 1 || month == 2)
    {
        year--;
        month += 12;
    }
    return (u32)((year + year / 4 - year / 100 + year / 400 + (13 * month + 8) / 5 + day) % 7);
}

/*---------------------------------------------------------------------------*
  Name:         RtcBCD2HEX

  Description:  BCD型で表現された数値を一般的なu32で表現した数値に変換する。

  Arguments:    bcd  - BCD型で表現された数値。

  Returns:      u32  - 一般的なu32で表現し直した数値。
                       入力パラメータがBCD型でない場合、0を返す。
 *---------------------------------------------------------------------------*/
static u32 RtcBCD2HEX(u32 bcd)
{
    u32     hex = 0;
    s32     i;
    s32     w;

    // 0xA ~ 0xF がどこの桁にも含まれていないことを確認
    for (i = 0; i < 8; i++)
    {
        if (((bcd >> (i * 4)) & 0x0000000f) >= 0x0a)
        {
            return hex;                // 変換を中断して強制的に"0"を返す
        }
    }

    // 変換ループ
    for (i = 0, w = 1; i < 8; i++, w *= 10)
    {
        hex += (((bcd >> (i * 4)) & 0x0000000f) * w);
    }
    return hex;
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
