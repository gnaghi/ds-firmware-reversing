/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     wmsp_system.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: wmsp_system.c,v $
  Revision 1.86  2006/07/06 12:59:38  seiki_masashi
  small fix

  Revision 1.85  2006/07/06 12:55:36  seiki_masashi
  small fix

  Revision 1.84  2006/07/06 12:38:01  kitase_hirotake
  DS と Wii でのリンクレベルの閾値を変更

  Revision 1.83  2006/07/06 11:09:08  okubata_ryoma
  undo

  Revision 1.81  2006/02/20 02:25:51  seiki_masashi
  WMGameInfo.version を廃止し、magicNumber と ver を追加
  WMGameInfo.gameNameCount_attribute を attribute に名前変更
  WM_GAMEINFO_TYPE_OLD のサポートを廃止

  Revision 1.80  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.79  2005/12/01 14:38:48  seiki_masashi
  parentSize, childSize への getter をコメントアウト状態で用意

  Revision 1.78  2005/12/01 14:02:50  seiki_masashi
  送受信サイズ関連の処理の整理

  Revision 1.77  2005/11/25 13:55:55  terui
  OS_InitVAlarmが行われていない場合には明示的に初期化するように修正

  Revision 1.76  2005/11/25 11:36:45  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.75  2005/09/03 05:20:34  terui
  StartScanEx を行う際にはSSIDマスクについて32バイト全てをマスクしないように修正

  Revision 1.74  2005/07/27 07:48:41  seiki_masashi
  WMSP_AddRssiToRandomPool の追加

  Revision 1.73  2005/06/30 01:31:16  terui
  Fix comment

  Revision 1.72  2005/03/07 07:10:32  terui
  セキュリティの都合上、ビーコンにはSSIDを含めない設定に戻しました。

  Revision 1.71  2005/03/04 10:30:45  terui
  ビーコンに「SSIDを必ず含める」設定に変更。

  Revision 1.70  2005/03/02 13:26:07  terui
  gameInfo内のフラグマップ編集ロジックを修正。

  Revision 1.69  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.68  2005/02/23 12:48:14  seiki_masashi
  デバッグ表示の整理

  Revision 1.67  2005/02/22 05:48:18  seiki_masashi
  SDK_ASSERT を WM_ASSERT に変更

  Revision 1.66  2005/02/18 12:27:45  seiki_masashi
  デバッグ用スイッチの判定文を #if から #ifdef に変更

  Revision 1.65  2005/02/18 07:52:53  seiki_masashi
  warning 対策

  Revision 1.64  2005/02/14 13:39:13  seiki_masashi
  WM_ERRCODE_FLASH_ERRORのstateを明記

  Revision 1.63  2005/02/03 11:31:47  ooe
  wepKeyIdの設定行を追加。

  Revision 1.62  2005/01/31 00:46:47  seiki_masashi
  WM_DEBUG_INDICATE_QUEUE と WM_DEBUG_REQUEST_QUEUE の追加

  Revision 1.61  2005/01/21 04:56:00  terui
  スレッド優先度変更時にリスケジュールが発生しないように修正。

  Revision 1.60  2005/01/11 07:45:38  takano_makoto
  fix copyright header.

  Revision 1.59  2005/01/07 11:06:28  terui
  WMSP_GetInternalRequestBuf関数を追加。

  Revision 1.58  2004/12/20 01:29:34  terui
  スレッド管理変数を取得する関数を追加。

  Revision 1.57  2004/12/06 09:21:42  terui
  WMSP_GetAllowedChannel関数を明示的にWRAMに配置するように改造。

  Revision 1.56  2004/11/09 02:44:16  seiki_masashi
  コメントの修正

  Revision 1.55  2004/11/08 00:34:00  takano_makoto
  ビルド時のwarning除去

  Revision 1.54  2004/11/05 05:16:12  seiki_masashi
  WMSP_CheckWLHeap と WM_DEBUG_HEAP の追加

  Revision 1.53  2004/10/05 11:12:27  terui
  WMSP_GetAllowedChannelのチャンネル決定ロジックをFIX。

  Revision 1.52  2004/10/05 09:45:28  terui
  MACアドレスをu8型の配列に統一。

  Revision 1.51  2004/10/05 00:34:20  ooe
  WMSP_CopyMacAddressSwapを削除。

  Revision 1.50  2004/10/04 13:40:24  terui
  ゲームグループIDをu32型に統一。

  Revision 1.49  2004/10/04 11:06:11  terui
  使用許可チャンネルに関する定義を追加。

  Revision 1.48  2004/10/04 07:50:40  ooe
  Swapコピー関数を、単にコピーする関数に変更。

  Revision 1.47  2004/10/04 02:43:19  seiki_masashi
  WMSP_FillRssiIntoList の追加

  Revision 1.46  2004/10/04 01:54:31  terui
  MI_CpuCopyFast -> MI_CpuCopy8

  Revision 1.45  2004/10/03 07:16:39  ooe
  ipl_branchとマージ。 Flashエラー時にフリーズさせる処理を追加。

  Revision 1.44  2004/10/01 13:10:24  seiki_masashi
  LinkLevel の計算処理を変更

  Revision 1.43  2004/10/01 04:07:26  terui
  DMAコピーをCPUコピーに変更。

  Revision 1.42  2004/09/29 10:07:24  terui
  無線関連スレッドの優先度を高低２段階に変更可能にする仕様への対応。

  Revision 1.41  2004/09/17 07:12:42  ooe
  電波強度判定閾値をさらに変更

  Revision 1.40  2004/09/16 09:31:38  ooe
  電波強度判定閾値を変更

  Revision 1.39  2004/09/14 09:52:26  seiki_masashi
  ssid の 7, 8 バイト目を予約領域として 0 に固定

  Revision 1.38  2004/08/31 11:24:09  ooe
  WMSP_GetRssi8 の論理を反転。

  Revision 1.37  2004/08/30 00:55:34  terui
  Add subroutines about LinkLevel

  Revision 1.36  2004/08/26 23:50:23  terui
  Marioneaのバージョンに従い、使用DMA番号をWLに与えるか否かを切り分け。

  Revision 1.35  2004/08/26 11:54:08  ooe
  dmaチャンネル指定を追加

  Revision 1.34  2004/08/26 05:20:04  ooe
  small fix

  Revision 1.33  2004/08/24 01:29:40  terui
  wmsp_system.cをひとつのライブラリに再統合。
  スレッド制御変数の配置場所をコンパイルスイッチにて変更可能な状態へ。
  余分なWM_GetSystemWork関数呼び出しを修正。

  Revision 1.32  2004/08/23 13:44:20  yasu
  wmsp_system.c を別ライブラリに分ける

  Revision 1.31  2004/08/21 06:10:00  ooe
  SSIDマスクの設定を変更。
  先頭6バイト(GGID, TGID)が一致していなければ接続できないように。

  Revision 1.30  2004/08/19 14:53:42  miya
  bug fix.

  Revision 1.29  2004/08/19 11:16:53  miya
  add GAMEINFO_VERSION

  Revision 1.28  2004/08/19 02:15:24  seiki_masashi
  WMSP_Wait4Wm9 の追加

  Revision 1.27  2004/08/18 09:07:12  miya
  modified WMGameInfo format

  Revision 1.26  2004/08/18 06:17:23  terui
  WMSP_GetAllowedChannel関数を追加

  Revision 1.25  2004/08/12 01:08:46  seiki_masashi
  古い KeySharing 用関数を削除

  Revision 1.24  2004/08/09 11:59:34  yasu
  Use section .wram only when TS build

  Revision 1.23  2004/08/07 12:00:19  terui
  CW のInternal error対策

  Revision 1.22  2004/08/07 09:25:43  terui
  WM9の処理完了を待つ関数をWRAMに配置するよう改造

  Revision 1.21  2004/08/07 02:56:48  terui
  コールバック排他制御フラグををshared領域に移動

  Revision 1.20  2004/08/03 00:52:11  yosiokat
  スキャン時のSSIDフィルタリング処理ON,OFFをコンパイルスイッチWM_SCAN_SSID_FILTER_ONで切り替えられるよう変更。

  Revision 1.19  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.18  2004/07/29 12:32:07  miya
  move SetLifeTime Command from WMSP_SetAllParams to WMSP_Initialize

  Revision 1.17  2004/07/23 14:24:02  terui
  ARM7へのCallback排他制御を統一するため、修正

  Revision 1.16  2004/07/22 07:09:53  terui
  WM9への返信用FIFOバッファの排他制御機能を追加

  Revision 1.15  2004/07/20 00:44:55  terui
  コメント整理、体裁整理、余分なコードの削除、マジックナンバーを定数定義

  Revision 1.14  2004/07/17 12:32:46  seiki_masashi
  ActiveZoneTime = 1000

  Revision 1.13  2004/07/16 11:25:22  terui
  Add OS_Printf for debug.

  Revision 1.12  2004/07/16 02:21:09  seiki_masashi
  WMSP_SetAllParams の追加

  Revision 1.11  2004/07/11 03:25:14  miya
  add utility functions

  Revision 1.10  2004/07/11 02:39:02  miya
  add utility functions

  Revision 1.9  2004/07/10 11:48:14  miya
  small fix.

  Revision 1.8  2004/07/10 11:30:57  ooe
  WMSP_InitVAlarm()を削除

  Revision 1.7  2004/07/10 05:33:51  ooe
  WMSP_InitVAlarm() 組み込み

  Revision 1.6  2004/07/09 12:08:56  terui
  WMSP_ReturnResult2Wm9から余分なコードを削除

  Revision 1.5  2004/07/09 11:57:10  miya
  add WMSP_CopyParentParam

  Revision 1.4  2004/07/09 10:33:24  yosizaki
  add WMSP_CopyMacAddressSwap.

  Revision 1.3  2004/07/09 02:22:13  terui
  WM9へのコールバック時のバッファ取得関数を追加。

  Revision 1.1  2004/07/08 10:10:16  terui
  WM7改造開始に伴う追加

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    内部変数定義
 *---------------------------------------------------------------------------*/
//ワーク変数
WMSPWork wmspW;

#ifdef  WM_THREAD_VARIABLE_ON_WRAM
#include <nitro/wram_begin.h>

static OSThread wmspRequestThread;
static OSThread wmspIndicateThread;

#include <nitro/wram_end.h>
#endif

/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspPxiCallback(PXIFifoTag tag, u32 data, BOOL err);
static void WmspError(u16 wmApiID, u16 wlCommand, u16 wlResult);
//static void     WmspSetThreadPriority( OSThread* thread , u32 prio );

/*---------------------------------------------------------------------------*
  Name:         WM_sp_init

  Description:  WMライブラリを初期化する。

  Arguments:    wlInit - WLライブラリの初期化変数。
                wmInit - WMライブラリの初期化変数。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WM_sp_init(WlInit *wlInit, WmInit *wmInit)
{
    // 初期化設定を退避
    wmspW.dmaNo = wmInit->dmaNo;
    wmspW.arenaId = wlInit->heapFunc.os.id;
    wmspW.heapHandle = wlInit->heapFunc.os.heapHandle;

    // 変数初期化
    wmspW.wm7buf = NULL;
    wmspW.status = NULL;

#ifdef WM_DEBUG_HEAP
    WMSP_CheckWLHeap("WM_sp_init");
#endif

    // メッセージキューの初期化
    OS_InitMessageQueue(&(wmspW.toWLmsgQ), wmspW.toWLmsg, WMSP_TO_WL_MSGQ_COUNT);
    OS_InitMessageQueue(&(wmspW.fromWLmsgQ), wmspW.fromWLmsg, WMSP_FROM_WL_MSGQ_COUNT);
    OS_InitMessageQueue(&(wmspW.confirmQ), wmspW.confirm, WMSP_FROM_WL_MSGQ_COUNT);
    OS_InitMessageQueue(&(wmspW.requestQ), wmspW.request, WMSP_REQUEST_MSGQ_COUNT);
    wlInit->sendMsgQueuep = &(wmspW.toWLmsgQ);
    wlInit->recvMsgQueuep = &(wmspW.fromWLmsgQ);

#if ( SDK_VERSION_WL >= 20900 )
    // スレッド優先度の退避
    wmspW.indPrio_high = wmInit->indPrio_high;
    wmspW.wlPrio_high = wmInit->wlPrio_high;
    wmspW.reqPrio_high = wmInit->reqPrio_high;
    wmspW.indPrio_low = wmInit->indPrio_low;
    wmspW.wlPrio_low = wmInit->wlPrio_low;
    wmspW.reqPrio_low = wmInit->reqPrio_low;
#endif

    // 7to9FIFOの排他制御用mutex初期化
    OS_InitMutex(&(wmspW.fifoExclusive));

    // 作動状態通知の解析スレッドの作成と起動
    OS_CreateThread(
#ifdef  WM_THREAD_VARIABLE_ON_WRAM
                       &wmspIndicateThread,
#else
                       &(wmspW.indicateThread),
#endif
                       WMSP_IndicateThread,
                       NULL,
                       (void *)(wmspW.indicateStack + (WMSP_INDICATE_STACK_SIZE / sizeof(u32))),
                       WMSP_INDICATE_STACK_SIZE,
#if ( SDK_VERSION_WL >= 20900 )
                       wmInit->indPrio_low
#else
                       wmInit->indPrio
#endif
        );

#ifdef  WM_THREAD_VARIABLE_ON_WRAM
    OS_WakeupThreadDirect(&wmspIndicateThread);
#else
    OS_WakeupThreadDirect(&(wmspW.indicateThread));
#endif

    // WM9からの要求実行スレッドの作成と起動
    OS_CreateThread(
#ifdef  WM_THREAD_VARIABLE_ON_WRAM
                       &wmspRequestThread,
#else
                       &(wmspW.requestThread),
#endif
                       WMSP_RequestThread,
                       NULL,
                       (void *)(wmspW.requestStack + (WMSP_REQUEST_STACK_SIZE / sizeof(u32))),
                       WMSP_REQUEST_STACK_SIZE,
#if ( SDK_VERSION_WL >= 20900 )
                       wmInit->reqPrio_low
#else
                       wmInit->reqPrio
#endif
        );

#ifdef  WM_THREAD_VARIABLE_ON_WRAM
    OS_WakeupThreadDirect(&wmspRequestThread);
#else
    OS_WakeupThreadDirect(&(wmspW.requestThread));
#endif

    // RSSI履歴を初期化
    {
        s32     i;

        for (i = 0; i < WMSP_RSSI_HISTORY_MAX; i++)
        {
            wmspW.rssiHistory[i] = 0;
        }
        wmspW.rssiIndex = 0;
    }

    // Vカウントアラームを初期化
    if (!OS_IsVAlarmAvailable())
    {
        OS_InitVAlarm();
    }

    // PXI初期化
    PXI_Init();
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_WM, WmspPxiCallback);

    // WLが使用するDMAチャンネルの指定
#if ( SDK_VERSION_WL >= 17500 )
    wlInit->dmaChannel = WM_SP_WL_DMA_NO;
#endif
#if ( SDK_VERSION_WL >= 20900 )
    wlInit->priority = wmInit->wlPrio_low;
#endif

    (void)WL_InitDriver(wlInit);
}

#include <nitro/wram_begin.h>
/*---------------------------------------------------------------------------*
  Name:         WMSP_ReturnResult2Wm9

  Description:  WM9にFIFO経由で応答を返す。

  Arguments:    ptr - PXIで送信するコールバック構造体へのポインタ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_ReturnResult2Wm9(void *ptr)
{
    while (0 > PXI_SendWordByFifo(PXI_FIFO_TAG_WM, (u32)ptr, FALSE))
    {
        SVC_WaitByLoop(256);
    }
    // mutexを解放
    OS_UnlockMutex(&(wmspW.fifoExclusive));
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_Wait4Wm9

  Description:  7→9へのFIFOバッファ使用中フラグが下がるのを待つ。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_Wait4Wm9(void)
{
    // mutexを取得できるまで他のスレッドにリソースを解放
    OS_LockMutex(&(wmspW.fifoExclusive));
    // ARM9へのコールバックがARM9側で処理完了するまで待つ
    while (OS_GetSystemWork()->wm_callback_control & WM_EXCEPTION_CB_MASK)
    {
        SVC_WaitByLoop(256);
    }
    // mutexを解放
    OS_UnlockMutex(&(wmspW.fifoExclusive));
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetBuffer4Callback2Wm9

  Description:  WM9にFIFO経由で応答を返す際に使用するバッファを取得する。
                内部的には7→9へのFIFOバッファ使用中フラグが下がるのを待ち、
                使用中フラグを上げてFIFOバッファ先頭へのポインタを返す。
                複数の応答をキューに溜めておけるような仕様に変更する際は
                このルーチンを改造することで対応する予定。

  Arguments:    None.

  Returns:      使用すべきバッファへのポインタ。
 *---------------------------------------------------------------------------*/
void   *WMSP_GetBuffer4Callback2Wm9(void)
{
    // mutexを取得できるまで他のスレッドにリソースを解放
    OS_LockMutex(&(wmspW.fifoExclusive));

    // 直前のARM9へのコールバックがARM9側で処理完了するまで待つ
    while (OS_GetSystemWork()->wm_callback_control & WM_EXCEPTION_CB_MASK)
    {
        SVC_WaitByLoop(256);
    }
    // コールバック排他フラグを立てる(ARM9での処理が完了するまで下がらない)
    OS_GetSystemWork()->wm_callback_control |= WM_EXCEPTION_CB_MASK;

    return (void *)(wmspW.wm7buf->fifo7to9);
}

#include <nitro/wram_end.h>

/*---------------------------------------------------------------------------*
  Name:         WMSP_WlRequest

  Description:  WLライブラリにRequestを発行し、Confirmが返されるのを待つ。

  Arguments:    request - WL用リクエストが編集されたバッファへのポインタ。

  Returns:      u16*    - WLから返されたリクエストバッファのポインタ。
 *---------------------------------------------------------------------------*/
u16    *WMSP_WlRequest(u16 *request)
{
    OSMessage msg;

    (void)OS_SendMessage(&(wmspW.toWLmsgQ), (OSMessage)request, OS_MESSAGE_BLOCK);
    (void)OS_ReceiveMessage(&(wmspW.confirmQ), &msg, OS_MESSAGE_BLOCK);
    WM_ASSERT(request == msg);

#if SDK_VERSION_WL >= 21000
    {
        // FlashErrorチェック
        WlCmdCfm *cfm = (WlCmdCfm *)WL_CalcConfirmPointer(msg);
        if (cfm->resultCode == WL_CMDRES_FLASH_ERR)
        {
            // ARM9へフラッシュエラーを通知
            WMIndCallback *callback = (WMIndCallback *)WMSP_GetBuffer4Callback2Wm9();
            callback->apiid = WM_APIID_INDICATION;
            callback->errcode = WM_ERRCODE_FLASH_ERROR;
            callback->state = WM_STATECODE_UNKNOWN;
            WMSP_ReturnResult2Wm9(callback);
            // サウンド停止
            SND_BeginSleep();
            // ARM7フリーズ
            OS_Terminate();            // 返ってこない。
        }
    }
#endif

    return (u16 *)msg;
}

/*---------------------------------------------------------------------------*
  Name:         WmspPxiCallback

  Description:  PXI経由でWM9からのリクエストを受け取るコールバック関数。

  Arguments:    tag  - PXI種別を示すタグ。
                data - データ内容。
                err  - PXI通信エラーフラグ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void WmspPxiCallback(PXIFifoTag tag, u32 data, BOOL err)
{
#pragma unused( tag )

    BOOL    result;

    // PXI通信エラー確認
    if (err)
    {
        return;
    }

    // WM9からの要求実行スレッドに要求を予約
    WMSP_DLOGF_REQUEST_QUEUE("[R]:=%d", *((u16 *)data) & ~WM_API_REQUEST_ACCEPTED);

    result = OS_SendMessage(&(wmspW.requestQ), (OSMessage)data, OS_MESSAGE_NOBLOCK);

    // 正常に要求を予約できなかった場合、その旨をWM9に通知
    if (!result)
    {
        if (wmspW.wm7buf != NULL)
        {
            WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();

            cb->apiid = *((u16 *)data);
            cb->errcode = WM_ERRCODE_FIFO_ERROR;
            cb->wlCmdID = 0;
            cb->wlResult = 0;
            WMSP_ReturnResult2Wm9((void *)cb);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_CheckMacAddress

  Description:  引数のMacAddressを自分のMacAddressと比較

  Arguments:    macAdr - 比較対照のMACアドレス情報へのポインタ

  Returns:      BOOL.
 *---------------------------------------------------------------------------*/
BOOL WMSP_CheckMacAddress(const u8 *macAdr)
{
    WMStatus *status = WMSP_GetStatusStructure();
    u8     *myMacAddress = status->MacAddress;

    if ((macAdr[0] == myMacAddress[0]) &&
        (macAdr[1] == myMacAddress[1]) &&
        (macAdr[2] == myMacAddress[2]) &&
        (macAdr[3] == myMacAddress[3]) &&
        (macAdr[4] == myMacAddress[4]) && (macAdr[5] == myMacAddress[5]))
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetKeyDataAdr

  Description:  keySharing時の子機キーデータアドレス取得関数

  Arguments:    header - データ受信バッファへのポインタ
                aid    - 子機番号

  Returns:      子機キーデータアドレス
 *---------------------------------------------------------------------------*/
WMMpRecvData *WMSP_GetKeyDataAdr(WMMpRecvHeader *header, u16 aid)
{
    WMStatus *status = WMSP_GetStatusStructure();
    int     i;

    WMMpRecvData *recvdata_p[15];      // 各子機データの開始位置ポインタ配列(15台分)
    // そのaidの子機は存在するか？
    if (0 == (status->child_bitmap & (0x0001 << aid)))
    {
        return NULL;
    }

    // 受信データが存在するか？
    if (header->count == 0)
    {
        return NULL;
    }

    // 各子機データの開始位置を計算
    recvdata_p[0] = (WMMpRecvData *)(header->data);

    // 子機データ数だけループ
    for (i = 1; i < header->count; ++i)
    {
        recvdata_p[i] = (WMMpRecvData *)((u32)(recvdata_p[i - 1]) + header->length);
    }

    // 指定されたAIDのデータを探す
    for (i = 0; i < header->count; ++i)
    {
        if (recvdata_p[i]->aid == aid)
        {
            return recvdata_p[i];
        }
    }
    return NULL;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_CopyParentParam

  Description:  親機情報からゲームインフォメーション用のデータをコピー

  Arguments:    pGameInfo - ゲーム情報バッファへのポインタ
                pParam  - 親機情報へのポインタ

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_CopyParentParam(WMGameInfo *gameInfop, WMParentParam *pparamp)
{
    gameInfop->ggid = pparamp->ggid;
    gameInfop->tgid = pparamp->tgid;

    gameInfop->attribute = (u8)(
        ((pparamp->entryFlag) ? WM_ATTR_FLAG_ENTRY : 0)      // entryFlag 最下位ビット
        | ((pparamp->multiBootFlag) ? WM_ATTR_FLAG_MB : 0)   // multiBootFlag 第2ビット
        | ((pparamp->KS_Flag) ? WM_ATTR_FLAG_KS : 0)         // KS_Flag 第3ビット
        | 0 //((pparamp->CS_Flag) ? WM_ATTR_FLAG_CS : 0)     // CS_Flag 第4ビット
        );

    // ユーザー領域
    gameInfop->userGameInfoLength = (u8)pparamp->userGameInfoLength;
    gameInfop->magicNumber = WM_GAMEINFO_MAGIC_NUMBER;
    gameInfop->ver = WM_GAMEINFO_VERSION_NUMBER;
    gameInfop->platform = WM_GAMEINFO_PLATFORM_ID_NITRO;

    gameInfop->parentMaxSize = pparamp->parentMaxSize;
    gameInfop->childMaxSize = pparamp->childMaxSize;

    if (0 != gameInfop->userGameInfoLength)
    {
        MI_CpuCopy8(pparamp->userGameInfo, gameInfop->userGameInfo, (gameInfop->userGameInfoLength + 1U) & ~1U);        // 奇数バイト対策
    }
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetAllParams

  Description:  現在の設定情報で WMSP_WL_ParamSetAll 
                の呼び出しにより無線HWを設定する

  Arguments:    wmApiID - 呼び出し元の API ID (エラー報告に使用)
                buf - request の作成に使用するバッファ

  Returns:      成功したら TRUE, 失敗したら WM9 にエラーを返した上で FALSE
 *---------------------------------------------------------------------------*/
BOOL WMSP_SetAllParams(u16 wmApiID, u16 *buf)
{
#define WMSP_RETRY_LIMIT        7
#define WMSP_BEACONLOST_TH      16
#define WMSP_ACTIVEZONE_TIME    10

    WMStatus *status = WMSP_GetStatusStructure();
    WlParamSetCfm *pConfirm;

    /* ParamSetAll */
    {
        WlParamSetAllReq *pReq;
        pReq = (WlParamSetAllReq *)buf;

        /* 無線モジュールにＭＡＣアドレスをセット */
        MI_CpuCopy8(status->MacAddress, pReq->staMacAdrs, WM_SIZE_MACADDR);

        /* 送信再送回数制限 */
        pReq->retryLimit = WMSP_RETRY_LIMIT;

#if SDK_VERSION_WL >= 15600
        /* 利用可能チャンネル */
        pReq->enableChannel = status->enableChannel;
#else
        /* ドメイン */
        pReq->domain = WL_CMDLABEL_DOMAIN_MKK;
#endif

        /* フレーム送信レート */
        pReq->rate = status->rate;

        /* 動作モード */
        pReq->mode = status->mode;

        /* ＷＥＰキー */
        if (status->wep_flag == FALSE)
        {
            pReq->wepMode = WL_CMDLABEL_WEP_NO;
            pReq->wepKeyId = 0;
            MI_CpuFill16(pReq->wepKey, 0x0000, WM_SIZE_WEPKEY);

            pReq->authAlgo = WL_CMDLABEL_AUTH_OPEN_SYSTEM;
        }
        else
        {
            u32     dma_no = WMSP_GetSystemWork()->dmaNo;
            pReq->wepMode = status->wepMode;
            pReq->wepKeyId = status->wepKeyId;

            MI_CpuCopy8(status->wepKey, pReq->wepKey, WM_SIZE_WEPKEY);
            pReq->authAlgo = WL_CMDLABEL_AUTH_SHARED_KEY;
        }

        /* ビーコンタイプ（ＳＳＩＤを含めるかどうか）
           WL_CMDLABEL_INCLUDE_SSID    → beaconにSSIDを含める
           WL_CMDLABEL_NOT_INCLUDE_SSID→ beaconにSSIDを含めない
         */
        /*
         * ビーコンにはSSIDを含めず、接続してくる子機がgameInfoから正しいSSIDを
         * 作成した上で接続してくるかどうかを判断することで不正な接続を防ぐ。
         * このセキュリティの都合上、ビーコンにSSIDを含めてはいけない。
         */
#ifdef WM_SCAN_SSID_FILTER_ON
        pReq->beaconType = WL_CMDLABEL_INCLUDE_SSID;    // beaconにSSIDを含める
#else
        pReq->beaconType = WL_CMDLABEL_NOT_INCLUDE_SSID;        // beaconにSSIDを含めない
#endif

        /* ブロードキャストSSIDのProbeリクエストへの対応
           WL_CMDLABEL_RESPONSE_BC_PRBREQ     → 応答する
           WL_CMDLABEL_NOT_RESPONSE_BC_PRBREQ → 応答しない
         */
        pReq->probeRes = WL_CMDLABEL_NOT_RESPONSE_BC_PRBREQ;

        /* ビーコンLost閾値 */
        if (status->mode == WL_CMDLABEL_MODE_PARENT)
            pReq->beaconLostTh = 0;
        else
            pReq->beaconLostTh = WMSP_BEACONLOST_TH;

        /* ビーコン発信後のActive状態を保つ時間 */
        pReq->activeZoneTime = WMSP_ACTIVEZONE_TIME;

        /* SSIDマスク */
        if (wmApiID == WM_APIID_START_SCAN_EX)
        {
            MI_CpuFill16(&(pReq->ssidMask[0]), 0x0000, 32);     // 32Byte全てチェックする
        }
        else
        {
            MI_CpuFill16(&(pReq->ssidMask[0]), 0x0000, 8);      // 先頭8Byteのみチェックする
            MI_CpuFill16(&(pReq->ssidMask[8]), 0xffff, 24);     // 後半24Byteはチェックしない       
        }

        /* Preamble タイプ */
        pReq->preambleType = status->preamble;

        /* 全パラメータ設定コマンド発行 */
        pConfirm = WMSP_WL_ParamSetAll(pReq);
        if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            WmspError(wmApiID, WL_CMDCODE_PARAM_SET_ALL, pConfirm->resultCode);
            return FALSE;
        }
    }

    return TRUE;
}

#include <nitro/wram_begin.h>
/*---------------------------------------------------------------------------*
  Name:         WMSP_GetAllowedChannel

  Description:  指向地毎に使用可能なチャンネルからソフトウェアに使用を許可する
                チャンネルを最大３つ抽出する。

  Arguments:    bitField - 指向地毎に使用可能なチャンネルのビットフィールド。

  Returns:      u16      - 使用を許可するチャンネルのビットフィールドを返す。
 *---------------------------------------------------------------------------*/
u16 WMSP_GetAllowedChannel(u16 bitField)
{
    u16     temp;
    s32     max;
    s32     min;
    s32     center;

    temp = (u16)(bitField & WMSP_ENABLE_CHANNEL_MASK);
    if (temp == 0x0000)
    {
        // 使用許可するチャンネルなし
        return 0x0000;
    }

    // 最小チャンネルを計算
    for (min = 0; min < 16; min++)
    {
        if (temp & (0x0001 << min))
        {
            break;
        }
    }
    // 最大チャンネルを計算
    for (max = 15; max; max--)
    {
        if (temp & (0x0001 << max))
        {
            break;
        }
    }

    // 最大と最小の差分が所定間隔内ならば、最小チャンネルのみ許可
    if ((max - min) < WMSP_ENABLE_CHANNEL_PERIOD)
    {
        return (u16)(0x0001 << min);
    }

    // 中間チャンネルを計算
    {
        s32     i;

        center = (max + min) / 2;
        for (i = 0; i < (max - min); i++)
        {
            center = center + ((((i % 2) * 2) - 1) * i);
            if (temp & (0x0001 << center))
            {
                break;
            }
        }
    }

    // 最大と中間と最小の差分が所定間隔内ならば、最大・最小チャンネルのみ許可
    if (((max - center) < WMSP_ENABLE_CHANNEL_PERIOD) ||
        ((center - min) < WMSP_ENABLE_CHANNEL_PERIOD))
    {
        return (u16)((0x0001 << min) | (0x0001 << max));
    }

    // 最大・中間・最小チャンネルが許可
    return (u16)((0x0001 << max) | (0x0001 << center) | (0x0001 << min));
}

#include <nitro/wram_end.h>

/*---------------------------------------------------------------------------*
  Name:         WMSP_AddRssiToList

  Description:  8ビットRSSIの配列に RSSI をセットする

  Arguments:    rssi8 - 8ビットRSSI。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_AddRssiToList(u8 rssi8)
{
    wmspW.rssiHistory[wmspW.rssiIndex] = rssi8;
    wmspW.rssiIndex = (u32)((wmspW.rssiIndex + 1) % WMSP_RSSI_HISTORY_MAX);
    WMSP_AddRssiToRandomPool(rssi8);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_FillRssiIntoList

  Description:  8ビットRSSIの配列を特定の値で埋める

  Arguments:    rssi8 - 8ビットRSSI。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_FillRssiIntoList(u8 rssi8)
{
    int     i;
    for (i = 0; i < WMSP_RSSI_HISTORY_MAX; i++)
    {
        wmspW.rssiHistory[i] = rssi8;
    }
    wmspW.rssiIndex = 0;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetAverageLinkLevel

  Description:  8ビットRSSIの配列から平均を取る

  Arguments:    None.

  Returns:      u16       - 計算されたリンク強度を返す。
 *---------------------------------------------------------------------------*/
u16 WMSP_GetAverageLinkLevel()
{
    s32     i;
    u32     temp = 0;

    WM_DPRINTF_LINKLEVEL("L:");

    for (i = 0; i < WMSP_RSSI_HISTORY_MAX; i++)
    {
        WM_DPRINTF_LINKLEVEL(" %d", wmspW.rssiHistory[i]);

        temp += wmspW.rssiHistory[i];
    }

    temp /= WMSP_RSSI_HISTORY_MAX;

    WM_DPRINTF_LINKLEVEL("-> %d\n", temp);

    return WMSP_GetLinkLevel(temp);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetLinkLevel

  Description:  RSSIからリンク強度を計算する。

  Arguments:    rssi - RSSIの配列。

  Returns:      u16       - 計算されたリンク強度を返す。
 *---------------------------------------------------------------------------*/
u16 WMSP_GetLinkLevel(u32 rssi)
{
    WMSPWork *const work = WMSP_GetSystemWork();
    WMArm7Buf *const p = work->wm7buf;

    // DS と WII で LINK_LEVEL を決定する RSSI の閾値を変更する.
    if (p->connectPInfo.gameInfo.platform == WM_GAMEINFO_PLATFORM_ID_REVOLUTION)
    {
        // 4段階に評価
        if (rssi < WMSP_RSSI_REVOLUTION_LINK_LEVEL_1)
            return WM_LINK_LEVEL_0;
        if (rssi < WMSP_RSSI_REVOLUTION_LINK_LEVEL_2)
            return WM_LINK_LEVEL_1;
        if (rssi < WMSP_RSSI_REVOLUTION_LINK_LEVEL_3)
            return WM_LINK_LEVEL_2;

        return WM_LINK_LEVEL_3;
    }
    else
    {
        // 4段階に評価
        if (rssi < WMSP_RSSI_NITRO_LINK_LEVEL_1)
            return WM_LINK_LEVEL_0;
        if (rssi < WMSP_RSSI_NITRO_LINK_LEVEL_2)
            return WM_LINK_LEVEL_1;
        if (rssi < WMSP_RSSI_NITRO_LINK_LEVEL_3)
            return WM_LINK_LEVEL_2;

        return WM_LINK_LEVEL_3;
    }
}

#if ( SDK_VERSION_WL >= 20900 )

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetThreadPriorityLow

  Description:  無線関連スレッドの優先度を低い方の優先度に変更する。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_SetThreadPriorityLow(void)
{
    OSIntrMode e = OS_DisableInterrupts();

    (void)OS_DisableScheduler();

    // リクエスト処理スレッドの優先度を変更
#ifdef  WM_THREAD_VARIABLE_ON_WRAM
    (void)OS_SetThreadPriority(&wmspRequestThread, wmspW.reqPrio_low);
#else
    (void)OS_SetThreadPriority(&(wmspW.requestThread), wmspW.reqPrio_low);
#endif

    // WLライブラリ内スレッドの優先度を変更
    (void)OS_SetThreadPriority(WL_GetThreadStruct(), wmspW.wlPrio_low);

    // 途中状態通知取得用スレッドの優先度を変更
#ifdef  WM_THREAD_VARIABLE_ON_WRAM
    (void)OS_SetThreadPriority(&wmspIndicateThread, wmspW.indPrio_low);
#else
    (void)OS_SetThreadPriority(&(wmspW.indicateThread), wmspW.indPrio_low);
#endif

    (void)OS_EnableScheduler();
    (void)OS_RestoreInterrupts(e);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetThreadPriorityHigh

  Description:  無線関連スレッドの優先度を高い方の優先度に変更する。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_SetThreadPriorityHigh(void)
{
    OSIntrMode e = OS_DisableInterrupts();

    (void)OS_DisableScheduler();

    // 途中状態通知取得用スレッドの優先度を変更
#ifdef  WM_THREAD_VARIABLE_ON_WRAM
    (void)OS_SetThreadPriority(&wmspIndicateThread, wmspW.indPrio_high);
#else
    (void)OS_SetThreadPriority(&(wmspW.indicateThread), wmspW.indPrio_high);
#endif

    // WLライブラリ内スレッドの優先度を変更
    (void)OS_SetThreadPriority(WL_GetThreadStruct(), wmspW.wlPrio_high);

    // リクエスト処理スレッドの優先度を変更
#ifdef  WM_THREAD_VARIABLE_ON_WRAM
    (void)OS_SetThreadPriority(&wmspRequestThread, wmspW.reqPrio_high);
#else
    (void)OS_SetThreadPriority(&(wmspW.requestThread), wmspW.reqPrio_high);
#endif

    (void)OS_EnableScheduler();
    (void)OS_RestoreInterrupts(e);
}

#endif

/*---------------------------------------------------------------------------*
  Name:         WMSP_CheckWLHeap

  Description:  WL へ与えた heap の使用状況を出力する

  Arguments:    name - デバッグ出力用の名前

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_CheckWLHeap(char *name)
{
#pragma unused( name )
    WMSPWork *work = WMSP_GetSystemWork();
    long    freeSize;

    freeSize = OS_CheckHeap(OS_ARENA_WRAM_SUBPRIV, work->heapHandle);
    if (freeSize < 0)
    {
        OS_TWarning("CheckWLHeap: heap is corrupted !! in %s", name);
    }
    else
    {
        WM_DPRINTF_HEAP("CheckWLHeap: free size = %d in %s\n", freeSize, name);
    }
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetRequestThread

  Description:  リクエストスレッドの制御構造体を取得する。

  Arguments:    None.

  Returns:      OSThread    -   スレッド制御構造体へのポインタを返す。
 *---------------------------------------------------------------------------*/
OSThread *WMSP_GetRequestThread(void)
{
#ifdef  WM_THREAD_VARIABLE_ON_WRAM
    return &wmspRequestThread;
#else
    return &(wmspW.requestThread);
#endif
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetIndicateThread

  Description:  インジケートスレッドの制御構造体を取得する。

  Arguments:    None.

  Returns:      OSThread    -   スレッド制御構造体へのポインタを返す。
 *---------------------------------------------------------------------------*/
OSThread *WMSP_GetIndicateThread(void)
{
#ifdef  WM_THREAD_VARIABLE_ON_WRAM
    return &wmspIndicateThread;
#else
    return &(wmspW.indicateThread);
#endif
}

/*---------------------------------------------------------------------------*
  Name:         WmspError

  Description:  WL操作関数に失敗した場合にWM9にエラーを返す。

  Arguments:    wmApiID   - 失敗した API ID
                wlCommand - 失敗したWL操作関数IDdemos/wm/wmDEMOlib/src/
                wlResult  - 失敗した時の Result Sts Code 。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wmApiID, u16 wlCommand, u16 wlResult)
{
    WMStartConnectCallback *callback = (WMStartConnectCallback *)WMSP_GetBuffer4Callback2Wm9();
    callback->apiid = wmApiID;
    callback->errcode = WM_ERRCODE_FAILED;
    callback->wlCmdID = wlCommand;
    callback->wlResult = wlResult;
    WMSP_ReturnResult2Wm9(callback);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetInternalRequestBuf

  Description:  ARM7内部から発行するリクエスト用に使用可能なバッファを調査する。
                使用可能なバッファは一つにつき16バイト。

  Arguments:    None.

  Returns:      u32*    -   使用可能なバッファへのポインタを返す。
                            使用可能なバッファが見つからない場合はNULLを返す。
 *---------------------------------------------------------------------------*/
u32    *WMSP_GetInternalRequestBuf(void)
{
    s32     i;
    u32    *ret = NULL;
    OSIntrMode e;

    e = OS_DisableInterrupts();
    if (wmspW.wm7buf != NULL)
    {
        for (i = 0; i < 32; i++)
        {
            if (wmspW.wm7buf->requestBuf[i * 4] & WM_API_REQUEST_ACCEPTED)
            {
                ret = &(wmspW.wm7buf->requestBuf[i * 4]);
                *ret &= ~(WM_API_REQUEST_ACCEPTED);
                break;
            }
        }
    }
    (void)OS_RestoreInterrupts(e);
    return ret;
}


/*---------------------------------------------------------------------------*
  Name:         WMSP_ResetSizeVars

  Description:  送受信サイズ関連の変数を初期化する
 *---------------------------------------------------------------------------*/
void WMSP_ResetSizeVars(void)
{
    WMStatus *status = WMSP_GetStatusStructure();

    status->mp_sendSize = 0;
    status->mp_recvSize = 0;
    status->mp_parentSize = 0;
    status->mp_childSize = 0;
    status->mp_maxSendSize = 0;
    status->mp_maxRecvSize = 0;
    status->mp_parentMaxSize = 0;
    status->mp_childMaxSize = 0;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetParentMaxSize

  Description:  parentMaxSize を設定する
 *---------------------------------------------------------------------------*/
void WMSP_SetParentMaxSize(u16 parentMaxSize)
{
    WMStatus *status = WMSP_GetStatusStructure();

    status->mp_parentSize = parentMaxSize;
    status->mp_parentMaxSize = parentMaxSize;

    if (status->aid == 0)
    {
        // parent
        u16     maxSendSize = (u16)(parentMaxSize + WM_HEADER_PARENT_MAX_SIZE);
        status->mp_maxSendSize = maxSendSize;
        status->mp_sendSize = maxSendSize;
    }
    else
    {
        // child
        u16     maxRecvSize = (u16)(parentMaxSize + WM_HEADER_PARENT_MAX_SIZE);
        status->mp_maxRecvSize = maxRecvSize;
        status->mp_recvSize = maxRecvSize;
    }
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetChildMaxSize

  Description:  childMaxSize を設定する
 *---------------------------------------------------------------------------*/
void WMSP_SetChildMaxSize(u16 childMaxSize)
{
    WMStatus *status = WMSP_GetStatusStructure();

    status->mp_childMaxSize = childMaxSize;
    status->mp_childSize = childMaxSize;

    if (status->aid == 0)
    {
        // parent
        u16     maxRecvSize = (u16)(childMaxSize + WM_HEADER_CHILD_MAX_SIZE);
        status->mp_maxRecvSize = maxRecvSize;
        status->mp_recvSize = maxRecvSize;
    }
    else
    {
        // child
        u16     maxSendSize = (u16)(childMaxSize + WM_HEADER_CHILD_MAX_SIZE);
        status->mp_maxSendSize = maxSendSize;
        status->mp_sendSize = maxSendSize;
    }
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetParentSize

  Description:  parentSize を設定する
 *---------------------------------------------------------------------------*/
void WMSP_SetParentSize(u16 parentSize)
{
    WMStatus *status = WMSP_GetStatusStructure();

    status->mp_parentSize = parentSize;

    if (status->aid == 0)
    {
        // parent
        u16     sendSize = (u16)(parentSize + WM_HEADER_PARENT_MAX_SIZE);
        status->mp_sendSize = sendSize;
    }
    else
    {
        // child
        u16     recvSize = (u16)(parentSize + WM_HEADER_PARENT_MAX_SIZE);
        status->mp_recvSize = recvSize;
    }
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetChildSize

  Description:  childSize を設定する
 *---------------------------------------------------------------------------*/
void WMSP_SetChildSize(u16 childSize)
{
    WMStatus *status = WMSP_GetStatusStructure();

    status->mp_childSize = childSize;

    if (status->aid == 0)
    {
        // parent
        u16     recvSize = (u16)(childSize + WM_HEADER_CHILD_MAX_SIZE);
        status->mp_recvSize = recvSize;
    }
    else
    {
        // child
        u16     sendSize = (u16)(childSize + WM_HEADER_CHILD_MAX_SIZE);
        status->mp_sendSize = sendSize;
    }
}

#if 0
/*---------------------------------------------------------------------------*
  Name:         WMSP_GetParentMaxSize

  Description:  parentMaxSize を取得する
 *---------------------------------------------------------------------------*/
u16 WMSP_GetParentMaxSize(void)
{
    WMStatus *status = WMSP_GetStatusStructure();

    if (status->aid == 0)
    {
        // parent
        return (u16)(status->mp_maxSendSize - WM_HEADER_PARENT_MAX_SIZE);
    }
    else
    {
        // child
        return (u16)(status->mp_maxRecvSize - WM_HEADER_PARENT_MAX_SIZE);
    }
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetChildMaxSize

  Description:  childMaxSize を取得する
 *---------------------------------------------------------------------------*/
u16 WMSP_GetChildMaxSize(void)
{
    WMStatus *status = WMSP_GetStatusStructure();

    if (status->aid == 0)
    {
        // parent
        return (u16)(status->mp_maxRecvSize - WM_HEADER_CHILD_MAX_SIZE);
    }
    else
    {
        // child
        return (u16)(status->mp_maxSendSize - WM_HEADER_CHILD_MAX_SIZE);
    }
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetParentSize

  Description:  parentSize を取得する
 *---------------------------------------------------------------------------*/
u16 WMSP_GetParentSize(void)
{
    WMStatus *status = WMSP_GetStatusStructure();

    if (status->aid == 0)
    {
        // parent
        return (u16)(status->mp_sendSize - WM_HEADER_PARENT_MAX_SIZE);
    }
    else
    {
        // child
        return (u16)(status->mp_recvSize - WM_HEADER_PARENT_MAX_SIZE);
    }
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetChildSize

  Description:  childSize を取得する
 *---------------------------------------------------------------------------*/
u16 WMSP_GetChildSize(void)
{
    WMStatus *status = WMSP_GetStatusStructure();

    if (status->aid == 0)
    {
        // parent
        return (u16)(status->mp_recvSize - WM_HEADER_CHILD_MAX_SIZE);
    }
    else
    {
        // child
        return (u16)(status->mp_sendSize - WM_HEADER_CHILD_MAX_SIZE);
    }
}
#endif

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
