/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     wmsp_private.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: wmsp_private.h,v $
  Revision 1.112  2006/07/14 00:50:06  kitase_hirotake
  DS <-> Wii 間でのリンクレベルの閾値を変更

  Revision 1.111  2006/07/06 12:55:23  seiki_masashi
  small fix

  Revision 1.110  2006/07/06 12:38:01  kitase_hirotake
  DS と Wii でのリンクレベルの閾値を変更

  Revision 1.109  2006/07/06 11:11:31  okubata_ryoma
  undo

  Revision 1.107  2006/02/07 01:20:26  seiki_masashi
  コンパイルスイッチ WMSP_MP_FORCE_DISABLE_NULL_ACK を無効状態で追加

  Revision 1.106  2006/01/18 02:12:40  kitase_hirotake
  do-indent

  Revision 1.105  2005/12/01 14:38:48  seiki_masashi
  parentSize, childSize への getter をコメントアウト状態で用意

  Revision 1.104  2005/12/01 14:02:24  seiki_masashi
  送受信サイズ関連の処理の整理
  Resume 関連のコードの整理

  Revision 1.103  2005/11/29 07:54:23  seiki_masashi
  WMSP_GetMPSendBufferSize, WMSP_GetMPReceiveBufferSize 関数の追加

  Revision 1.102  2005/11/25 13:05:48  seiki_masashi
  WMSPWork.mp_intervalAlarm の追加

  Revision 1.101  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.100  2005/11/25 09:53:44  seiki_masashi
  small fix

  Revision 1.99  2005/11/25 03:54:37  seiki_masashi
  WMStatus 構造体へのポインタを WMArm7Buf 構造体に追加

  Revision 1.98  2005/11/25 03:01:40  seiki_masashi
  mp_ackAlarm の定義場所を WMStatus から WMSPWork 構造体内に移動
  WM_VALARM_VARIABLE_ON_WRAM の追加

  Revision 1.97  2005/11/25 02:38:29  seiki_masashi
  WM_VALARM_VARIABLE_ON_WRAM の追加

  Revision 1.96  2005/11/25 02:33:43  seiki_masashi
  VAlarm 構造体の参照場所を wmsp_valarm.c にまとめる変更
  VAlarm 構造体の定義場所を WMSPWork 構造体内に移動

  Revision 1.95  2005/11/25 00:45:31  seiki_masashi
  mask を WMMPParam 構造体内に移動

  Revision 1.94  2005/11/24 03:08:02  seiki_masashi
  SetMPFrequency を削除し、SetMPParameter を追加

  Revision 1.93  2005/11/16 06:52:37  seiki_masashi
  WMSP_RSSI_ERROR を 6 から 4 へ変更
  WMSP_RSSI_COUNT を 2 フレームから 1 フレームへ変更
  WMSP_RSSI_HISTORY_MAX を 16 から 32 へ変更

  Revision 1.92  2005/11/16 03:06:33  seiki_masashi
  WMSP_RSSI_ERROR を 4 から 6 へ変更
  WMSP_RSSI_COUNT を 4 フレームから 2 フレームへ変更

  Revision 1.91  2005/11/16 03:04:15  seiki_masashi
  WMSP_LINK_LEVEL_TREAT_ABSENCE_AS_ERROR フラグを追加

  Revision 1.90  2005/11/02 02:09:19  ooe
  WMSP_WL_DevTestRxの定義をSDK_VERSION_WL >= 26600のときのみに修正。

  Revision 1.89  2005/11/02 01:19:48  ooe
  WMSP_StartTestRxMode, WMSP_StopTestRxMode, WMSP_WL_DevTestRxを追加。

  Revision 1.88  2005/10/28 11:12:20  seiki_masashi
  WM_STATECODE_DISCONNECTED_FROM_MYSELF の実装

  Revision 1.87  2005/09/16 02:33:15  terui
  WM_DEBUG_DUMP_RECV_MA_DATA定数定義を追加し、コメントアウト

  Revision 1.86  2005/07/29 13:48:20  seiki_masashi
  WL 2.57.00 に対応

  Revision 1.85  2005/07/27 07:49:13  seiki_masashi
  WMSP_AddRssiToRandomPool の追加

  Revision 1.84  2005/07/27 06:58:07  ooe
  WMSP_SetPowerSaveModeを追加。
  WL_RATE_1MBPSとWL_RATE_2MBPSの定義を追加。

  Revision 1.83  2005/05/09 01:09:30  terui
  CCAモードに関する関数定義をWLのバージョンにより切り分け

  Revision 1.82  2005/05/06 08:12:15  ooe
  WL-2.49.00での変更に対応するため、
  WMSP_WL_ParamSetCCAModeEDThreshold及び
  WMSP_WL_ParamGetCCAModeEDThresholdを変更。

  Revision 1.81  2005/04/07 04:44:34  terui
  WMSP_DEAUTH_RETRY_MAXを 4 -> 2に変更。

  Revision 1.80  2005/04/04 12:35:08  terui
  明示的なDeAuthenticateの失敗をリトライするための改造

  Revision 1.79  2005/03/04 04:00:32  seiki_masashi
  WMSP_PutSendQueue の引数に childBitmap を追加

  Revision 1.78  2005/02/28 05:26:35  yosizaki
  do-indent.

  Revision 1.77  2005/02/23 12:48:14  seiki_masashi
  デバッグ表示の整理

  Revision 1.76  2005/02/18 12:27:45  seiki_masashi
  デバッグ用スイッチの判定文を #if から #ifdef に変更

  Revision 1.75  2005/02/16 00:39:43  seiki_masashi
  WM_CLEAN_SEND_QUEUE の定義を追加

  Revision 1.74  2005/02/03 11:32:44  ooe
  WMSP_SetWEPKeyExを追加。

  Revision 1.73  2005/01/17 01:01:09  ooe
  WMSP_StartConnectを、WMSP_StartConnectExに差し替え。

  Revision 1.72  2005/01/11 07:44:33  takano_makoto
  fix copyright header.

  Revision 1.71  2005/01/07 11:05:56  terui
  WMSP_GetInternalRequestBuf関数を追加。

  Revision 1.70  2004/12/20 01:29:18  terui
  スレッド管理変数を取得する関数を追加。

  Revision 1.69  2004/11/09 00:02:16  seiki_masashi
  Null 応答によるタイムアウトを実装

  Revision 1.68  2004/11/05 05:16:12  seiki_masashi
  WMSP_CheckWLHeap と WM_DEBUG_HEAP の追加

  Revision 1.67  2004/10/26 08:21:16  ooe
  WM_StartScanExを追加

  Revision 1.66  2004/10/26 00:49:38  terui
  WMSP_Disconnect_Core関数に引数追加。

  Revision 1.65  2004/10/22 09:32:24  seiki_masashi
  Resume 用関数の追加

  Revision 1.64  2004/10/05 09:45:28  terui
  MACアドレスをu8型の配列に統一。

  Revision 1.63  2004/10/05 00:34:46  ooe
  WMSP_CopyMacAddressSwapを削除。

  Revision 1.62  2004/10/04 11:08:45  terui
  使用許可チャンネルに関する定義を追加。

  Revision 1.61  2004/10/04 02:43:19  seiki_masashi
  WMSP_FillRssiIntoList の追加

  Revision 1.60  2004/10/01 13:10:24  seiki_masashi
  LinkLevel の計算処理を変更

  Revision 1.59  2004/09/29 10:07:24  terui
  無線関連スレッドの優先度を高低２段階に変更可能にする仕様への対応。

  Revision 1.58  2004/09/28 05:19:23  ooe
  WMSP_DisconnectCoreを追加

  Revision 1.57  2004/09/25 15:03:54  seiki_masashi
  WMSP_CleanSendQueue の追加

  Revision 1.56  2004/09/23 12:18:56  ooe
  WMSP_AutoDisconnectを追加。

  Revision 1.55  2004/09/20 10:26:54  ooe
  WMSP_SetBeaconPeriodを追加。

  Revision 1.54  2004/09/15 10:37:29  seiki_masashi
  WMSP_WL_MaClearData の追加

  Revision 1.53  2004/09/15 06:29:19  seiki_masashi
  WMSP_MP_PING_COUNT の追加

  Revision 1.52  2004/09/13 04:10:08  seiki_masashi
  WM_SetMPFrequency の追加

  Revision 1.51  2004/09/10 09:47:10  yada
  change LED pattern definition

  Revision 1.50  2004/09/09 08:12:11  seiki_masashi
  WMSP_PutSendQueue に arg 引数を追加

  Revision 1.49  2004/09/09 01:51:48  terui
  LED点滅に関する定義を追加。
  Enable,Disable,PowerOn,PowerOff各関数のプロトタイプ宣言追加。

  Revision 1.47  2004/08/31 09:23:28  seiki_masashi
  wmsp_mac.h の追加

  Revision 1.46  2004/08/30 00:55:10  terui
  Add definition about LinkLevel

  Revision 1.45  2004/08/24 01:30:33  terui
  スレッド制御変数の配置場所をコンパイルスイッチにて変更可能な状態へ。

  Revision 1.44  2004/08/19 02:43:16  terui
  WMSP_SetEntry , WMSP_AutoDeAuthを追加。

  Revision 1.43  2004/08/19 02:15:39  seiki_masashi
  WMSP_Wait4Wm9 の追加

  Revision 1.42  2004/08/18 06:17:38  terui
  WMSP_GetAllowedChannel関数を追加

  Revision 1.41  2004/08/12 01:08:39  seiki_masashi
  古い KeySharing 用関数を削除

  Revision 1.40  2004/08/10 12:46:11  yosiokat
  WMSP_REQUEST_MSGQ_COUNTを32に変更。

  Revision 1.39  2004/08/09 10:21:32  seiki_masashi
  small fix

  Revision 1.38  2004/08/09 10:19:15  seiki_masashi
  resuestQ の長さを 4 から 16 に変更
  PutSendQueue の第一引数を priority に変更

  Revision 1.37  2004/08/07 14:15:29  seiki_masashi
  連続した WMSP_SendMaMP, SendMaKeyData の起動処理関数を追加

  Revision 1.36  2004/08/07 09:05:59  seiki_masashi
  WMSP_StartKeySharing, WMSP_EndKeySharing, WMSP_GetKeySet の削除

  Revision 1.35  2004/08/06 05:12:48  seiki_masashi
  WMSP_CheckSendQueue() の追加（デバッグ用）

  Revision 1.34  2004/08/05 11:56:45  seiki_masashi
  再送時の処理の bug fix

  Revision 1.33  2004/08/04 06:19:52  ooe
  InitWirelessCounter及びGetWirelessCounterを追加

  Revision 1.32  2004/08/04 02:27:19  seiki_masashi
  port 導入の準備

  Revision 1.31  2004/08/03 00:52:01  yosiokat
  スキャン時のSSIDフィルタリング処理ON,OFFをコンパイルスイッチWM_SCAN_SSID_FILTER_ONで切り替えられるよう変更。

  Revision 1.30  2004/08/02 02:53:53  terui
  構造体名を命名規約に基づき統一

  Revision 1.29  2004/07/29 12:09:36  ooe
  WMSP_MeasureChannelを追加

  Revision 1.28  2004/07/29 07:25:25  miya
  add function

  Revision 1.27  2004/07/29 04:21:20  miya
  add SetLifeTime function

  Revision 1.26  2004/07/22 07:09:10  terui
  WM9への返信用FIFOバッファの排他制御用mutexを追加

  Revision 1.25  2004/07/20 00:40:26  terui
  スタックサイズに関する定義ミスを修正

  Revision 1.24  2004/07/16 02:21:32  seiki_masashi
  WMSP_SetAllParams の追加

  Revision 1.23  2004/07/12 10:38:04  terui
  Marionea ver.1.56.00未満でも正常にビルドされるよう修正

  Revision 1.22  2004/07/12 06:31:32  yasu
  add prototypes WMSP_SendMaMP and WMSP_SendMaKeyData

  Revision 1.21  2004/07/11 05:46:22  miya
  WMSP_SetBeaconTxRxInd追加

  Revision 1.20  2004/07/11 04:29:58  ooe
  WMSP_REQUEST_KIND_COUNTを25に(WM_APIID_SET_BEACON_IND)

  Revision 1.19  2004/07/11 03:25:08  miya
  add utility functions

  Revision 1.18  2004/07/11 02:39:07  miya
  add utility functions

  Revision 1.17  2004/07/10 13:08:22  terui
  WLのバージョン管理方法変更に伴う修正

  Revision 1.16  2004/07/10 11:49:24  terui
  Marioneaインストール場所変更に伴う修正

  Revision 1.15  2004/07/10 09:33:36  ooe
  WMSP_VAlarmSetMPData()を追加、それに伴い
  WMSP_REQUEST_LIND_COUNTも1増やした

  Revision 1.14  2004/07/10 05:47:48  terui
  MY_VALARMをdefine

  Revision 1.13  2004/07/10 05:34:39  ooe
  VAlarm関係の関数プロトタイプを追加

  Revision 1.12  2004/07/09 11:56:46  miya
  add WMSP_CopyParentParam

  Revision 1.11  2004/07/09 11:18:28  seiki_masashi
  WMSP_WL_MlmeScan が bufSize を引数で取るように

  Revision 1.10  2004/07/09 10:32:38  yosizaki
  add WMSP_CopyMacAddressSwap.

  Revision 1.9  2004/07/09 08:05:46  seiki_masashi
  fix bugs

  Revision 1.8  2004/07/09 07:15:17  seiki_masashi
  fix bugs

  Revision 1.7  2004/07/09 06:34:50  terui
  リクエスト処理関数プロトタイプにて関数名を統一

  Revision 1.5  2004/07/09 05:51:05  seiki_masashi
  rsv の引数からの除去

  Revision 1.4  2004/07/09 05:38:03  seiki_masashi
  WMSP_WL_* の書き直し

  Revision 1.3  2004/07/09 02:23:17  terui
  WM9へのコールバック時のバッファ取得関数を追加。

  Revision 1.2  2004/07/08 12:44:54  miya
  とりあえず関数定義だけ。

  Revision 1.1  2004/07/08 10:09:34  terui
  WM7改造開始に伴う追加

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef LIBRARIES_WM_ARM7_WMSP_PRIVATE_H__
#define LIBRARIES_WM_ARM7_WMSP_PRIVATE_H__

#ifdef  __cplusplus
extern "C" {
#endif

/*===========================================================================*/

#include    <nitro/types.h>
#include    <nitro/os.h>
#include    <nitro/wm.h>
#include    "wm_private.h"

#include    "wmsp_mac.h"


/*---------------------------------------------------------------------------*
    コンパイルスイッチ
 *---------------------------------------------------------------------------*/

//#define WM_DEBUG_INDICATES      // 各種 indicate の表示フラグ(ARM7)
//#define WM_DEBUG_PORT_SENDRECV  // Port の送受信パケットの表示フラグ(ARM7)
//#define WM_DEBUG_PORT_SEND_QUEUE // Port の送信キューへの出入りの表示フラグ(ARM7)
//#define WM_DEBUG_LINKLEVEL      // Link Level 関係のデバッグ表示フラグ(ARM7)
//#define WM_DEBUG_VALARM         // VAlarm 関係のデバッグ表示フラグ(ARM7)
//#define WM_DEBUG_HEAP           // WL が用いる Heap のデバッグフラグ(ARM7)
//#define WM_DEBUG_REQUEST_QUEUE  // requestQ に対する put, get を表示(ARM7)
//#define WM_DEBUG_INDICATE_QUEUE // indicateQ からの get を表示(ARM7)
//#define WM_DEBUG_DUMP_RECV_MA_DATA


//#define WM_SCAN_SSID_FILTER_ON                        // 接続時にSSIDによるフィルタリングを行うようにする。（無線マルチブート用）

/*  割込みハンドラ終了直前にスレッドの再スケジューリングが行われるが、
    この際の全スレッドリスト検索時のメインメモリへのアクセスを防ぐ。    */
#define     WM_THREAD_VARIABLE_ON_WRAM // スレッド制御変数をWRAMに配置
#define     WM_VALARM_VARIABLE_ON_WRAM // OSVAlarm 変数をWRAMに配置
#define     WM_ALARM_VARIABLE_ON_WRAM  // OSAlarm 変数をWRAMに配置

#define     WM_CLEAN_SEND_QUEUE        // MP 終了時に送信キューを初期化する

#define     WMSP_UPDATE_LINK_LEVEL_PER_FRAME    // WMSP_RSSI_COUNT フレームごとにリンクレベル値を更新する
#define     WMSP_LINK_LEVEL_TREAT_ABSENCE_AS_ERROR      // WMSP_RSSI_COUNT 中に1回も受信しなかったらエラーと見なす

#define     WMSP_MP_DETECT_FATAL_ERROR_STRICTLY // Null 応答をエラーとみなし、Fatal Error を漏れなく検出する
//#define     WMSP_MP_FORCE_DISABLE_NULL_ACK    // Null 応答を返さないようにする
//#define     WMSP_MP_WAIT_FOR_ARM9      // MP の処理時に毎回 ARM9 のコールバック処理が終わるのを待つ

/*---------------------------------------------------------------------------*
    定数定義
 *---------------------------------------------------------------------------*/

#define     WMSP_TO_WL_MSGQ_COUNT       2
#define     WMSP_FROM_WL_MSGQ_COUNT     4
#define     WMSP_REQUEST_MSGQ_COUNT     32      // 16 // ToDo: 足りないとうまく動きません
#define     WMSP_INDICATE_STACK_SIZE    1024
#define     WMSP_REQUEST_STACK_SIZE     4096

#define     WMSP_ENABLE_CHANNEL_MASK    0x1fff
#define     WMSP_ENABLE_CHANNEL_PERIOD  5
#define     WMSP_ALLOWED_CHANNEL_MASK   0x1041

#define     WMSP_RSSI_HISTORY_MAX       16      /* nioufw: older WM (NITRO SDK 2.0RC3 era) */
#define     WMSP_RSSI_COUNT             1
#define     WMSP_RSSI_ERROR             4
#define     WMSP_MP_PING_COUNT          60

#define     WMSP_RSSI_NITRO_LINK_LEVEL_1   8
#define     WMSP_RSSI_NITRO_LINK_LEVEL_2   14
#define     WMSP_RSSI_NITRO_LINK_LEVEL_3   20

#define     WMSP_RSSI_REVOLUTION_LINK_LEVEL_1  22
#define     WMSP_RSSI_REVOLUTION_LINK_LEVEL_2  28
#define     WMSP_RSSI_REVOLUTION_LINK_LEVEL_3  34

#define     WMSP_LED_BLINK_ENABLE       PM_LED_PATTERN_WIRELESS
#define     WMSP_LED_BLINK_DISABLE      PM_LED_PATTERN_ON

#define     WMSP_DEFAULT_CAM_LIFE_TIME      40
#define     WMSP_DEFAULT_FRAME_LIFE_TIME    5
#define     WMSP_DEFAULT_MP_LIFE_TIME       40

#define     WMSP_DEAUTH_RETRY_MAX       2


/*---------------------------------------------------------------------------*
    マクロ定義
 *---------------------------------------------------------------------------*/

#ifdef WM_DEBUG_INDICATES
#define WM_DPRINTF_INDICATES           WMi_Printf
#else
#define WM_DPRINTF_INDICATES(...)      ((void) 0)
#endif
#ifdef WM_DEBUG_PORT_SENDRECV
#define WM_DPRINTF_PORT_SENDRECV       WMi_Printf
#else
#define WM_DPRINTF_PORT_SENDRECV(...)  ((void) 0)
#endif
#ifdef WM_DEBUG_PORT_SEND_QUEUE
#define WM_DPRINTF_PORT_SEND_QUEUE     WMi_Printf
#else
#define WM_DPRINTF_PORT_SEND_QUEUE(...) ((void) 0)
#endif
#ifdef WM_DEBUG_LINKLEVEL
#define WM_DPRINTF_LINKLEVEL           WMi_Printf
#else
#define WM_DPRINTF_LINKLEVEL(...)      ((void) 0)
#endif
#ifdef WM_DEBUG_VALARM
#define WM_DPRINTF_VALARM              WMi_Printf
#else
#define WM_DPRINTF_VALARM(...)         ((void) 0)
#endif
#ifdef WM_DEBUG_HEAP
#define WM_DPRINTF_HEAP                WMi_Printf
#else
#define WM_DPRINTF_HEAP(...)           ((void) 0)
#endif
#ifdef WM_DEBUG_REQUEST_QUEUE
#define WM_DPRINTF_REQUEST_QUEUE       WMi_Printf
#else
#define WM_DPRINTF_REQUEST_QUEUE(...)  ((void) 0)
#endif
#ifdef WM_DEBUG_INDICATE_QUEUE
#define WM_DPRINTF_INDICATE_QUEUE      WMi_Printf
#else
#define WM_DPRINTF_INDICATE_QUEUE(...) ((void) 0)
#endif

#define WMSPi_LOG(cat, msg) \
    do { s32 _SDK_WM_vcount = GX_GetVCount(); (void)WMi_Printf( "%02x:%03d$ " cat msg "\n", ((OS_GetVBlankCount()+(_SDK_WM_vcount<192))&0xff), _SDK_WM_vcount );} while ( FALSE )

#define WMSPi_LOGF(cat, msg, ...) \
    do { s32 _SDK_WM_vcount = GX_GetVCount(); (void)WMi_Printf( "%02x:%03d$ " cat msg "\n", ((OS_GetVBlankCount()+(_SDK_WM_vcount<192))&0xff), _SDK_WM_vcount, __VA_ARGS__ );} while ( FALSE )

#define WMSP_LOG(msg) WMSPi_LOG("", msg)
#define WMSP_LOGF(msg, ...) WMSPi_LOGF("", msg, __VA_ARGS__)

#ifdef WM_DEBUG
#define WMSP_DLOG  WMSP_LOG
#define WMSP_DLOGF WMSP_LOGF
#else
#define WMSP_DLOG(...)  ((void) 0)
#define WMSP_DLOGF(...) ((void) 0)
#endif

#ifdef WM_DEBUG_INDICATES
#define WMSP_DLOG_INDICATES  WMSP_LOG
#define WMSP_DLOGF_INDICATES WMSP_LOGF
#else
#define WMSP_DLOG_INDICATES(...)  ((void) 0)
#define WMSP_DLOGF_INDICATES(...) ((void) 0)
#endif

#ifdef WM_DEBUG_PORT_SENDRECV
#define WMSP_DLOG_PORT_SENDRECV  WMSP_LOG
#define WMSP_DLOGF_PORT_SENDRECV WMSP_LOGF
#else
#define WMSP_DLOG_PORT_SENDRECV(...)  ((void) 0)
#define WMSP_DLOGF_PORT_SENDRECV(...) ((void) 0)
#endif

#ifdef WM_DEBUG_PORT_SEND_QUEUE
#define WMSP_DLOG_PORT_SEND_QUEUE  WMSP_LOG
#define WMSP_DLOGF_PORT_SEND_QUEUE WMSP_LOGF
#else
#define WMSP_DLOG_PORT_SEND_QUEUE(...)  ((void) 0)
#define WMSP_DLOGF_PORT_SEND_QUEUE(...) ((void) 0)
#endif

#ifdef WM_DEBUG_LINKLEVEL
#define WMSP_DLOG_LINKLEVEL  WMSP_LOG
#define WMSP_DLOGF_LINKLEVEL WMSP_LOGF
#else
#define WMSP_DLOG_LINKLEVEL(...)  ((void) 0)
#define WMSP_DLOGF_LINKLEVEL(...) ((void) 0)
#endif

#ifdef WM_DEBUG_VALARM
#define WMSP_DLOG_VALARM  WMSP_LOG
#define WMSP_DLOGF_VALARM WMSP_LOGF
#else
#define WMSP_DLOG_VALARM(...)  ((void) 0)
#define WMSP_DLOGF_VALARM(...) ((void) 0)
#endif

#ifdef WM_DEBUG_HEAP
#define WMSP_DLOG_HEAP  WMSP_LOG
#define WMSP_DLOGF_HEAP WMSP_LOGF
#else
#define WMSP_DLOG_HEAP(...)  ((void) 0)
#define WMSP_DLOGF_HEAP(...) ((void) 0)
#endif

#ifdef WM_DEBUG_REQUEST_QUEUE
#define WMSP_DLOG_REQUEST_QUEUE  WMSP_LOG
#define WMSP_DLOGF_REQUEST_QUEUE WMSP_LOGF
#else
#define WMSP_DLOG_REQUEST_QUEUE(...)  ((void) 0)
#define WMSP_DLOGF_REQUEST_QUEUE(...) ((void) 0)
#endif

#ifdef WM_DEBUG_INDICATE_QUEUE
#define WMSP_DLOG_INDICATE_QUEUE  WMSP_LOG
#define WMSP_DLOGF_INDICATE_QUEUE WMSP_LOGF
#else
#define WMSP_DLOG_INDICATE_QUEUE(...)  ((void) 0)
#define WMSP_DLOGF_INDICATE_QUEUE(...) ((void) 0)
#endif



/*---------------------------------------------------------------------------*
    構造体定義
 *---------------------------------------------------------------------------*/
// ワーク用
/* nioufw: the ARM7 GUI WM is of the NITRO SDK 2.0RC3 era (layout from the DWARF of
   components/mongoose mongoose_sub.nef): no thread/alarm members, no status pointer
   (WMStatus is reached through wm7buf), WMSP_GetSystemWork is a real function. */
/* (WM_*_VARIABLE_ON_WRAM are already set by the configuration above) */
typedef struct WMSPWork
{
    // WMからWLへの要求メッセージキュー
    OSMessageQueue toWLmsgQ;
    OSMessage toWLmsg[WMSP_TO_WL_MSGQ_COUNT];
    // WLからWMへの応答メッセージキュー
    OSMessageQueue fromWLmsgQ;
    OSMessage fromWLmsg[WMSP_FROM_WL_MSGQ_COUNT];
    // WLからのconfirmのみ抽出するメッセージキュー
    OSMessageQueue confirmQ;
    OSMessage confirm[WMSP_FROM_WL_MSGQ_COUNT];
    // WM9からの要求を予約するメッセージキュー
    OSMessageQueue requestQ;
    OSMessage request[WMSP_REQUEST_MSGQ_COUNT];

    // WM9からの要求実行スレッド
#ifndef WM_THREAD_VARIABLE_ON_WRAM
    OSThread requestThread;
#endif
    u32     requestStack[WMSP_REQUEST_STACK_SIZE / sizeof(u32)];
    // 作動状態通知(indicate)の解析スレッド
#ifndef WM_THREAD_VARIABLE_ON_WRAM
    OSThread indicateThread;
#endif

    u32     indicateStack[WMSP_INDICATE_STACK_SIZE / sizeof(u32)];

    // WM9への発行メッセージ用FIFOの排他制御用
    OSMutex fifoExclusive;

    // 初期化時の設定保存
    u32     dmaNo;
    OSArenaId arenaId;
    OSHeapHandle heapHandle;

    // WM9とのやり取りバッファへのポインタ保存
    WMArm7Buf *wm7buf;

    u8      rssiHistory[WMSP_RSSI_HISTORY_MAX];
    u32     rssiIndex;

#if ( SDK_VERSION_WL >= 20900 )
    u32     indPrio_high;
    u32     wlPrio_high;
    u32     reqPrio_high;
    u32     indPrio_low;
    u32     wlPrio_low;
    u32     reqPrio_low;
#endif

#ifndef WM_VALARM_VARIABLE_ON_WRAM
    OSVAlarm VAlarm;                   // V-Alarm構造体
#endif

#ifndef WM_ALARM_VARIABLE_ON_WRAM
    OSAlarm mp_intervalAlarm;          // MP 通信間隔の制御用アラーム (44bytes)
    OSAlarm mp_ackAlarm;               // MPACK の timeout 検知用アラーム (44bytes)
#endif
}
WMSPWork;

extern WMSPWork wmspW;

// WM9からの要求処理関数の型
typedef void (*WMSPRequestFunc) (OSMessage msg);

/*---------------------------------------------------------------------------*
    構造体名再定義
 *---------------------------------------------------------------------------*/
typedef WlMlmePowerMgtReq WlMlmePowerManagementReq;
typedef WlMlmePowerMgtCfm WlMlmePowerManagementCfm;
typedef WlMlmeAuthReq WlMlmeAuthenticateReq;
typedef WlMlmeAuthCfm WlMlmeAuthenticateCfm;
typedef WlMlmeDeAuthReq WlMlmeDeAuthenticateReq;
typedef WlMlmeDeAuthCfm WlMlmeDeAuthenticateCfm;
typedef WlMlmeAssReq WlMlmeAssociateReq;
typedef WlMlmeAssCfm WlMlmeAssociateCfm;
typedef WlMlmeReAssReq WlMlmeReAssociateReq;
typedef WlMlmeReAssCfm WlMlmeReAssociateCfm;
typedef WlMlmeDisAssReq WlMlmeDisAssociateReq;
typedef WlMlmeDisAssCfm WlMlmeDisAssociateCfm;
typedef WlMlmeMeasChanReq WlMlmeMeasureChannelReq;
typedef WlMlmeMeasChanCfm WlMlmeMeasureChannelCfm;
typedef WlMlmeAuthInd WlMlmeAuthenticateInd;
typedef WlMlmeDeAuthInd WlMlmeDeAuthenticateInd;
typedef WlMlmeAssInd WlMlmeAssociateInd;
typedef WlMlmeReAssInd WlMlmeReAssociateInd;
typedef WlMlmeDisAssInd WlMlmeDisAssociateInd;
typedef WlMaClrDataReq WlMaClearDataReq;
typedef WlMaClrDataCfm WlMaClearDataCfm;
typedef WlParamSetMacAdrsReq WlParamSetMacAddressReq;
typedef WlParamSetProbeResReq WlParamSetProbeResponseReq;
typedef WlParamSetBeaconLostThReq WlParamSetBeaconLostThresholdReq;
typedef WlParamSetAuthAlgoReq WlParamSetAuthenticationAlgorithmReq;
typedef WlParamSetCCAModeEDThReq WlParamSetCCAModeEDThresholdReq;
typedef WlParamSetMaxConnReq WlParamSetMaxConnectableChildReq;
typedef WlParamGetMacAdrsCfm WlParamGetMacAddressCfm;
typedef WlParamGetProbeResCfm WlParamGetProbeResponseCfm;
typedef WlParamGetBeaconLostThCfm WlParamGetBeaconLostThresholdCfm;
typedef WlParamGetAuthAlgoCfm WlParamGetAuthenticationAlgorithmCfm;
typedef WlParamGetCCAModeEDThCfm WlParamGetCCAModeEDThresholdCfm;
typedef WlParamGetMaxConnCfm WlParamGetMaxConnectableChildCfm;
typedef WlDevRebootReq WlDevRestartReq;
typedef WlDevRebootCfm WlDevRestartCfm;
typedef WlDevClrInfoReq WlDevSetInitializeWirelessCounterReq;
typedef WlDevClrInfoCfm WlDevSetInitializeWirelessCounterCfm;
typedef WlDevGetVerInfoReq WlDevGetVersionReq;
typedef WlDevGetVerInfoCfm WlDevGetVersionCfm;
typedef WlDevGetInfoReq WlDevGetWirelessCounterReq;
typedef WlDevGetInfoCfm WlDevGetWirelessCounterCfm;
typedef WlDevGetStateReq WlDevGetStationStateReq;
typedef WlDevGetStateCfm WlDevGetStationStateCfm;

/*---------------------------------------------------------------------------*
    関数定義
 *---------------------------------------------------------------------------*/
// 共通ユーティリティ
void    WMSP_ReturnResult2Wm9(void *ptr);
void    WMSP_Wait4Wm9(void);
void   *WMSP_GetBuffer4Callback2Wm9(void);
u16    *WMSP_WlRequest(u16 *request);
BOOL    WMSP_CheckMacAddress(const u8 *macAdr);
void    WMSP_CopyMacAddressSwap(u16 *dst, const u16 *src);    /* nioufw: firmware WM (removed from the SDK on 2004/10/05) */
void    WMSP_CopyParentParam(WMGameInfo *gameInfop, WMParentParam *pparamp);
BOOL    WMSP_SetAllParams(u16 wmApiID, u16 *buf);
WMMpRecvData *WMSP_GetKeyDataAdr(WMMpRecvHeader *header, u16 aid);
void    WMSP_SendMaMP(u16 pollBitmap);
void    WMSP_ResumeMaMP(u16 pollBitmap);
void    WMSP_SendMaKeyData(void);
void    WMSP_InitSendQueue(void);
/* nioufw: firmware WM (2004/09): no childBitmap argument, 16-bit destination bitmap */
int     WMSP_PutSendQueue(u16 priority, u16 port, u16 destBitmap, const u16 *sendData,
                          u16 sendDataSize, WMCallbackFunc callback, void *arg);
BOOL    WMSP_FlushSendQueue(BOOL timeout, u16 pollBitmap);
void    WMSP_CleanSendQueue(u16 aidBitmap);
void    WMSP_ParsePortPacket(u16 aid, u16 wmHeader, u16 *data, u16 length, WMMpRecvBuf *recvBuf);
u16     WMSP_GetAllowedChannel(u16 bitField);
void    WMSP_AddRssiToList(u8 rssi8);
void    WMSP_FillRssiIntoList(u8 rssi8);
u16     WMSP_GetAverageLinkLevel(void);
u16     WMSP_GetLinkLevel(u32 rssi);
BOOL    WMSP_DisconnectCore(u32 *args, BOOL indicateFlag);    /* nioufw: firmware WM */
void    WMSP_IndicateDisconnectionFromMyself(BOOL parent, u16 aid, void *mac);
#if ( SDK_VERSION_WL >= 20900 )
void    WMSP_SetThreadPriorityLow(void);
void    WMSP_SetThreadPriorityHigh(void);
#endif
OSThread *WMSP_GetRequestThread(void);
OSThread *WMSP_GetIndicateThread(void);
void    WMSP_InitAlarm(void);
void    WMSP_CancelAllAlarms(void);
void    WMSP_ResetSizeVars(void);
void    WMSP_SetParentMaxSize(u16 parentMaxSize);
void    WMSP_SetChildMaxSize(u16 childMaxSize);
void    WMSP_SetParentSize(u16 parentMaxSize);
void    WMSP_SetChildSize(u16 childMaxSize);
#if 0
u16     WMSP_GetParentMaxSize(void);
u16     WMSP_GetChildMaxSize(void);
u16     WMSP_GetParentSize(void);
u16     WMSP_GetChildSize(void);
#endif
void    WMSP_RequestResumeMP(void);

// for debug
void    WMSP_CheckSendQueue(char *name);
void    WMSP_CheckWLHeap(char *name);

// スレッド
void    WMSP_IndicateThread(void *arg);
void    WMSP_RequestThread(void *arg);

// 内部リクエスト用バッファ取得
u32    *WMSP_GetInternalRequestBuf(void);

// リクエスト処理関数プロトタイプ
void    WMSP_Initialize(OSMessage msg); // ARM7側 WM_Initialize()
void    WMSP_Reset(OSMessage msg);     // ARM7側 WM_Reset()
void    WMSP_End(OSMessage msg);       // ARM7側 WM_End()
void    WMSP_Enable(OSMessage msg);    // ARM7側 WM_Enable()
void    WMSP_Disable(OSMessage msg);   // ARM7側 WM_Disable()
void    WMSP_PowerOn(OSMessage msg);   // ARM7側 WM_PowerOn()
void    WMSP_PowerOff(OSMessage msg);  // ARM7側 WM_PowerOff()
void    WMSP_SetParentParam(OSMessage msg);     // ARM7側 WM_SetParentParameter()
void    WMSP_StartParent(OSMessage msg);        // ARM7側 WM_StartParent()
void    WMSP_EndParent(OSMessage msg); // ARM7側 WM_EndParent()
void    WMSP_StartScan(OSMessage msg); // ARM7側 WM_StartScan()
void    WMSP_EndScan(OSMessage msg);   // ARM7側 WM_EndScan()
void    WMSP_StartConnectEx(OSMessage msg);     // ARM7側 WM_StartConnectEx()
void    WMSP_Disconnect(OSMessage msg); // ARM7側 WM_Disconnect()
void    WMSP_StartMP(OSMessage msg);   // ARM7側 WM_StartMP()
void    WMSP_SetMPData(OSMessage msg); // ARM7側 WM_SetMPData()
void    WMSP_EndMP(OSMessage msg);     // ARM7側 WM_EndMP()
void    WMSP_StartDCF(OSMessage msg);  // ARM7側 WM_StartDCF()
void    WMSP_SetDCFData(OSMessage msg); // ARM7側 WM_SetDCFData()
void    WMSP_EndDCF(OSMessage msg);    // ARM7側 WM_EndDCF()
void    WMSP_SetWEPKey(OSMessage msg); // ARM7側 WM_SetWEPKey()
void    WMSP_SetGameInfo(OSMessage msg);        // ARM7側 WM_SetGameInfo()
void    WMSP_SetBeaconTxRxInd(OSMessage msg);   // ARM7側 WM_SetBeaconTxRxInd()
void    WMSP_StartTestMode(OSMessage msg);      // ARM7側 WM_StartTestMode()
void    WMSP_StopTestMode(OSMessage msg);       // ARM7側 WM_StopTestMode()
void    WMSP_VAlarmSetMPData(OSMessage msg);    // VAlarmによって起動されるSetMPData
void    WMSP_SetLifeTime(OSMessage msg);        // ARM7側 WM_SetLifeTime()
void    WMSP_MeasureChannel(OSMessage msg);     // ARM7側 WM_MeasureChannel()
void    WMSP_InitWirelessCounter(OSMessage msg);        // ARM7側 WM_InitWirelessCounter()
void    WMSP_GetWirelessCounter(OSMessage msg); // ARM7側 WM_GetWirelessCounter()
void    WMSP_SetEntry(OSMessage msg);  // ARM7側 WM_SetEntry()
void    WMSP_AutoDeAuth(OSMessage msg); // indicateによって起動される自動DeAuth
void    WMSP_SetMPParameter(OSMessage msg);     // ARM7側 WM_SetMPParameter()
void    WMSP_AutoDisconnect(OSMessage msg);     // indicateによって起動される自動Disconnect
void    WMSP_KickNextMP_Parent(OSMessage msg);  // ARM7内から起動される SendMaMP()
void    WMSP_KickNextMP_Child(OSMessage msg);   // ARM7内から起動される SendMaKeyData()
void    WMSP_KickNextMP_Resume(OSMessage msg);  // ARM7内から起動される ResumeMaMP()
void    WMSP_SetBeaconPeriod(OSMessage msg);    // ARM7側 WM_SetBeaconPeriod()
void    WMSP_StartScanEx(OSMessage msg);        // ARM7側 WM_StartScanEx()
void    WMSP_SetWEPKeyEx(OSMessage msg);        // ARM7側 WM_SetWEPKeyEx()
void    WMSP_SetPowerSaveMode(OSMessage msg);   // ARM7側 WM_SetPowerSaveMode()
void    WMSP_StartTestRxMode(OSMessage msg);    // ARM7側 WM_StartTestRxMode()
void    WMSP_StopTestRxMode(OSMessage msg);     // ARM7側 WM_StopTestRxMode()

// VAlarm関係の関数プロトタイプ
void    WMSP_InitVAlarm(void);         // VAlarm初期化
void    WMSP_SetVAlarm(void);          // VAlarm割り込みをセット
void    WMSP_CancelVAlarm(void);       // VAlarmをキャンセル

// WL操作関数プロトタイプ
WlMlmeResetCfm *WMSP_WL_MlmeReset(u16 *buf, u16 mib);
WlMlmePowerManagementCfm *WMSP_WL_MlmePowerManagement(u16 *buf, u16 pwrMgtMode, u16 wakeUp,
                                                      u16 recieveDtims);
WlMlmeScanCfm *WMSP_WL_MlmeScan(u16 *buf, u32 bufSize, u16 *bssid, u16 ssidLength, u8 *ssid,
                                u16 scanType, u8 *channelList, u16 maxChannelTime);
WlMlmeJoinCfm *WMSP_WL_MlmeJoin(u16 *buf, u16 timeOut, WlBssDesc *bssDesc);
WlMlmeAuthenticateCfm *WMSP_WL_MlmeAuthenticate(u16 *buf, u16 *peerMacAdrs, u16 algorithm,
                                                u16 timeOut);
WlMlmeDeAuthenticateCfm *WMSP_WL_MlmeDeAuthenticate(u16 *buf, u16 *peerMacAdrs, u16 reasonCode);
WlMlmeAssociateCfm *WMSP_WL_MlmeAssociate(u16 *buf, u16 *peerMacAdrs, u16 listenInterval,
                                          u16 timeOut);
WlMlmeReAssociateCfm *WMSP_WL_MlmeReAssociate(u16 *buf, u16 *newApMacAdrs, u16 listenInterval,
                                              u16 timeOut);
WlMlmeDisAssociateCfm *WMSP_WL_MlmeDisAssociate(u16 *buf, u16 *peerMacAdrs, u16 reasonCode);
WlMlmeStartCfm *WMSP_WL_MlmeStart(u16 *buf, u16 ssidLength, u8 *ssid, u16 beaconPeriod,
                                  u16 dtimPeriod, u16 channel, u16 basicRateSet, u16 supportRateSet,
                                  u16 gameInfoLength, WMGameInfo *gameInfo);
WlMlmeMeasureChannelCfm *WMSP_WL_MlmeMeasureChannel(u16 *buf, u16 ccaMode, u16 edThreshold,
                                                    u16 measureTime, u8 *channelList);
WlMaDataCfm *WMSP_WL_MaData(u16 *buf, WlTxFrame *frame);
WlMaKeyDataCfm *WMSP_WL_MaKeyData(u16 *buf, u16 length, u16 wmHeader, u16 *keyDatap);
WlMaMpCfm *WMSP_WL_MaMp(u16 *buf, u16 resume, u16 retryLimit, u16 txop, u16 pollBitmap, u16 tmptt,
                        u16 currTsf, u16 dataLength, u16 wmHeader, u16 *datap);
WlMaTestDataCfm *WMSP_WL_MaTestData(u16 *buf, WlTestFrame *frame);
#if SDK_VERSION_WL >= 19600
WlMaClearDataCfm *WMSP_WL_MaClearData(u16 *buf, u16 flag);
#endif
WlParamSetCfm *WMSP_WL_ParamSetAll(WlParamSetAllReq *req);
WlParamSetCfm *WMSP_WL_ParamSetMacAddress(u16 *buf, u16 *staMacAdrs);
WlParamSetCfm *WMSP_WL_ParamSetRetryLimit(u16 *buf, u16 retryLimit);
#if SDK_VERSION_WL >= 15600
WlParamSetCfm *WMSP_WL_ParamSetEnableChannel(u16 *buf, u16 enableChannel);
#endif
WlParamSetCfm *WMSP_WL_ParamSetMode(u16 *buf, u16 mode);
WlParamSetCfm *WMSP_WL_ParamSetRate(u16 *buf, u16 rate);
WlParamSetCfm *WMSP_WL_ParamSetWepMode(u16 *buf, u16 wepMode);
WlParamSetCfm *WMSP_WL_ParamSetWepKeyId(u16 *buf, u16 wepKeyId);
WlParamSetCfm *WMSP_WL_ParamSetWepKey(u16 *buf, u8 *wepKey);
WlParamSetCfm *WMSP_WL_ParamSetBeaconType(u16 *buf, u16 beaconType);
WlParamSetCfm *WMSP_WL_ParamSetProbeResponse(u16 *buf, u16 probeRes);
WlParamSetCfm *WMSP_WL_ParamSetBeaconLostThreshold(u16 *buf, u16 beaconLostTh);
WlParamSetCfm *WMSP_WL_ParamSetActiveZone(u16 *buf, u16 activeZoneTime);
WlParamSetCfm *WMSP_WL_ParamSetSsidMask(u16 *buf, u8 *mask);
WlParamSetCfm *WMSP_WL_ParamSetPreambleType(u16 *buf, u16 type);
WlParamSetCfm *WMSP_WL_ParamSetAuthenticationAlgorithm(u16 *buf, u16 type);
#if SDK_VERSION_WL >= 24900
WlParamSetCfm *WMSP_WL_ParamSetCCAModeEDThreshold(u16 *buf, u16 ccaMode, u16 edThreshold,
                                                  u16 agcLimit);
#else
WlParamSetCfm *WMSP_WL_ParamSetCCAModeEDThreshold(u16 *buf, u16 ccaMode, u16 edThreshold);
#endif
WlParamSetCfm *WMSP_WL_ParamSetLifeTime(u16 *buf, u16 tableNumber, u16 camLifeTime,
                                        u16 frameLifeTime);
WlParamSetCfm *WMSP_WL_ParamSetMaxConnectableChild(u16 *buf, u16 count);
WlParamSetCfm *WMSP_WL_ParamSetMainAntenna(u16 *buf, u16 mainAntenna);
WlParamSetCfm *WMSP_WL_ParamSetDiversity(u16 *buf, u16 diversity, u16 useAntenna);
WlParamSetCfm *WMSP_WL_ParamSetBeaconSendRecvInd(u16 *buf, u16 enableMessage);
#if SDK_VERSION_WL >= 25700
WlParamSetCfm *WMSP_WL_ParamSetNullKeyResponseMode(u16 *buf, u16 mode);
#endif
WlParamSetCfm *WMSP_WL_ParamSetBssid(u16 *buf, u16 *bssid);
WlParamSetCfm *WMSP_WL_ParamSetSsid(u16 *buf, u16 ssidLength, u8 *ssid);
WlParamSetCfm *WMSP_WL_ParamSetBeaconPeriod(u16 *buf, u16 beaconPeriod);
WlParamSetCfm *WMSP_WL_ParamSetDtimPeriod(u16 *buf, u16 dtimPeriod);
WlParamSetCfm *WMSP_WL_ParamSetInterval(u16 *buf, u16 listenInterval);
WlParamSetCfm *WMSP_WL_ParamSetGameInfo(u16 *buf, u16 gameInfoLength, u16 *gameInfo);
WlParamGetAllCfm *WMSP_WL_ParamGetAll(u16 *buf);
WlParamGetMacAddressCfm *WMSP_WL_ParamGetMacAddress(u16 *buf);
WlParamGetRetryLimitCfm *WMSP_WL_ParamGetRetryLimit(u16 *buf);
#if SDK_VERSION_WL >= 15600
WlParamGetEnableChannelCfm *WMSP_WL_ParamGetEnableChannel(u16 *buf);
#endif
WlParamGetModeCfm *WMSP_WL_ParamGetMode(u16 *buf);
WlParamGetRateCfm *WMSP_WL_ParamGetRate(u16 *buf);
WlParamGetWepModeCfm *WMSP_WL_ParamGetWepMode(u16 *buf);
WlParamGetWepKeyIdCfm *WMSP_WL_ParamGetWepKeyId(u16 *buf);
WlParamGetBeaconTypeCfm *WMSP_WL_ParamGetBeaconType(u16 *buf);
WlParamGetProbeResponseCfm *WMSP_WL_ParamGetProbeResponse(u16 *buf);
WlParamGetBeaconLostThresholdCfm *WMSP_WL_ParamGetBeaconLostThreshold(u16 *buf);
WlParamGetActiveZoneCfm *WMSP_WL_ParamGetActiveZone(u16 *buf);
WlParamGetSsidMaskCfm *WMSP_WL_ParamGetSsidMask(u16 *buf);
WlParamGetPreambleTypeCfm *WMSP_WL_ParamGetPreambleType(u16 *buf);
WlParamGetAuthenticationAlgorithmCfm *WMSP_WL_ParamGetAuthenticationAlgorithm(u16 *buf);
#if SDK_VERSION_WL >= 24900
WlParamGetCCAModeEDThCfm *WMSP_WL_ParamGetCCAModeEDThreshold(u16 *buf);
#else
WlParamGetCCAModeEDThresholdCfm *WMSP_WL_ParamGetCCAModeEDThreshold(u16 *buf);
#endif
WlParamGetMaxConnectableChildCfm *WMSP_WL_ParamGetMaxConnectableChild(u16 *buf);
WlParamGetMainAntennaCfm *WMSP_WL_ParamGetMainAntenna(u16 *buf);
WlParamGetDiversityCfm *WMSP_WL_ParamGetDiversity(u16 *buf);
WlParamGetBeaconSendRecvIndCfm *WMSP_WL_ParamGetBeaconSendRecvInd(u16 *buf);
#if SDK_VERSION_WL >= 25700
WlParamGetNullKeyModeCfm *WMSP_WL_ParamGetNullKeyModeCfm(u16 *buf);
#endif
WlParamGetBssidCfm *WMSP_WL_ParamGetBssid(u16 *buf);
WlParamGetSsidCfm *WMSP_WL_ParamGetSsid(u16 *buf);
WlParamGetBeaconPeriodCfm *WMSP_WL_ParamGetBeaconPeriod(u16 *buf);
WlParamGetDtimPeriodCfm *WMSP_WL_ParamGetDtimPeriod(u16 *buf);
WlParamGetIntervalCfm *WMSP_WL_ParamGetInterval(u16 *buf);
WlParamGetGameInfoCfm *WMSP_WL_ParamGetGameInfo(u16 *buf);
WlDevShutdownCfm *WMSP_WL_DevShutdown(u16 *buf);
WlDevIdleCfm *WMSP_WL_DevIdle(u16 *buf);
WlDevClass1Cfm *WMSP_WL_DevClass1(u16 *buf);
#if SDK_VERSION_WL < 15600
WlDevIfcCfm *WMSP_WL_DevIfc(u16 *buf);
#else
WlDevRestartCfm *WMSP_WL_DevRestart(u16 *buf);
#endif
WlDevSetInitializeWirelessCounterCfm *WMSP_WL_DevSetInitializeWirelessCounter(u16 *buf);
WlDevGetVersionCfm *WMSP_WL_DevGetVersion(u16 *buf);
WlDevGetWirelessCounterCfm *WMSP_WL_DevGetWirelessCounter(u16 *buf);
WlDevGetStationStateCfm *WMSP_WL_DevGetStationState(u16 *buf);
WlDevTestSignalCfm *WMSP_WL_DevTestSignal(u16 *buf, u16 control, u16 signal, u16 rate, u16 channel);

#if SDK_VERSION_WL >= 26600
WlDevTestRxCfm *WMSP_WL_DevTestRx(u16 *buf, u16 control, u16 channel);
#endif

#if SDK_VERSION_WL >= 19600
#define WMSP_WL_MaClrData                   WMSP_WL_MaClearData
#endif
#define WMSP_WL_MlmePowerMgt                WMSP_WL_MlmePowerManagement
#define WMSP_WL_MlmeAuth                    WMSP_WL_MlmeAuthenticate
#define WMSP_WL_MlmeDeAuth                  WMSP_WL_MlmeDeAuthenticate
#define WMSP_WL_MlmeAss                     WMSP_WL_MlmeAssociate
#define WMSP_WL_MlmeReAss                   WMSP_WL_MlmeReAssociate
#define WMSP_WL_MlmeDisAss                  WMSP_WL_MlmeDisAssociate
#define WMSP_WL_MlmeMeasChan                WMSP_WL_MlmeMeasureChannel
#define WMSP_WL_ParamSetMacAdrs             WMSP_WL_ParamSetMacAddress
#define WMSP_WL_ParamSetProbeRes            WMSP_WL_ParamSetProbeResponse
#define WMSP_WL_ParamSetBeaconLostTh        WMSP_WL_ParamSetBeaconLostThreshold
#define WMSP_WL_ParamSetAuthAlgo            WMSP_WL_ParamSetAuthenticationAlgorithm
#define WMSP_WL_ParamSetCCAModeEDTh         WMSP_WL_ParamSetCCAModeEDThreshold
#define WMSP_WL_ParamSetMaxConn             WMSP_WL_ParamSetMaxConnectableChild
#define WMSP_WL_ParamGetMacAdrs             WMSP_WL_ParamGetMacAddress
#define WMSP_WL_ParamGetProbeRes            WMSP_WL_ParamGetProbeResponse
#define WMSP_WL_ParamGetBeaconLostTh        WMSP_WL_ParamGetBeaconLostThreshold
#define WMSP_WL_ParamGetAuthAlgo            WMSP_WL_ParamGetAuthenticationAlgorithm
#define WMSP_WL_ParamGetCCAModeEDTh         WMSP_WL_ParamGetCCAModeEDThreshold
#define WMSP_WL_ParamGetMaxConn             WMSP_WL_ParamGetMaxConnectableChild
#if SDK_VERSION_WL >= 15600
#define WMSP_WL_DevReboot                   WMSP_WL_DevRestart
#endif
#define WMSP_WL_DevClrInfo                  WMSP_WL_DevSetInitializeWirelessCounter
#define WMSP_WL_DevGetVerInfo               WMSP_WL_DevGetVersion
#define WMSP_WL_DevGetInfo                  WMSP_WL_DevGetWirelessCounter
#define WMSP_WL_DevGetState                 WMSP_WL_DevGetStationState

// WLの通信レート指定用定数
#define WL_RATE_1MBPS    0xa           // 1Mbps 用設定
#define WL_RATE_2MBPS    0x14          // 2Mbps 用設定

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetSystemWork

  Description:  システム共通ワーク変数へのポインタを取得する。

  Arguments:    None.

  Returns:      システム共通ワーク変数へのポインタを返す。
 *---------------------------------------------------------------------------*/
WMSPWork *WMSP_GetSystemWork(void);

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetStatusStructure

  Description:  WMStatus 構造体へのポインタを取得する。

  Arguments:    None.

  Returns:      WMStatus 構造体へのポインタを返す。
 *---------------------------------------------------------------------------*/
static inline WMStatus *WMSP_GetStatusStructure(void)
{
    return WMSP_GetSystemWork()->wm7buf->status;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetRssi8

  Description:  WLのRSSIのフォーマットから8ビット値に変換する。

  Arguments:    rssi - WLフォーマットのRSSI。

  Returns:      8ビット値に変換されたRSSIを返す。
 *---------------------------------------------------------------------------*/
u8      WMSP_GetRssi8(u16 rssi);    /* a real function in the firmware WM (wmsp_system.c) */

/*---------------------------------------------------------------------------*
  Name:         WMSP_AddRssiToRandomPool

  Description:  8ビットRSSI を乱数源に混ぜる

  Arguments:    rssi8 - 8ビットRSSI。

  Returns:      None.
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetMPSendBufferSize

  Description:  MP 通信の送信バッファのサイズを計算する。
                StartParent, StartConnect が終わっている必要がある。

  Arguments:    None.

  Returns:      int     -   WM_StartMP に渡す必要がある送信バッファのサイズ。
 *---------------------------------------------------------------------------*/
static inline int WMSP_GetMPSendBufferSize(int sendSize)
{
    return ((sendSize + 31) & ~0x1f);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetMPOneReceiveBufferSizeParent

  Description:  MP 通信の受信バッファのサイズを計算する。
                ダブルバッファのうちの一つ分のサイズを返す。
                StartParent, StartConnect が終わっている必要がある。

  Arguments:    None.

  Returns:      int     -   WM_StartMP に渡す必要がある受信バッファのサイズ。
 *---------------------------------------------------------------------------*/
static inline int WMSP_GetMPOneReceiveBufferSizeParent(int recvSize, int nChildlen)
{
    return (int)((sizeof(WMmpRecvHeader) - sizeof(WMmpRecvData) +
                  ((sizeof(WMmpRecvData) + recvSize - 2 + 2 /*MACBUG*/) * nChildlen) + 31) & ~0x1f);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_GetMPOneReceiveBufferSizeChild

  Description:  MP 通信の受信バッファのサイズを計算する。
                ダブルバッファのうちの一つ分のサイズを返す。
                StartParent, StartConnect が終わっている必要がある。

  Arguments:    None.

  Returns:      int     -   WM_StartMP に渡す必要がある受信バッファのサイズ。
 *---------------------------------------------------------------------------*/
static inline int WMSP_GetMPOneReceiveBufferSizeChild(int recvSize)
{
    return (int)((sizeof(WMMpRecvBuf) + recvSize - 4 + 31) & ~0x1f);
}


/*===========================================================================*/

#ifdef  __cplusplus
}       /* extern "C" */
#endif

#endif /* LIBRARIES_WM_ARM7_WMSP_PRIVATE_H__ */

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
