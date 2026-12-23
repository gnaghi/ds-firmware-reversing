/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     wmsp_indicate.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: wmsp_indicate.c,v $
  Revision 1.145  2006/08/17 11:18:45  kitase_hirotake
  WEP 設定の初期化の追加

  Revision 1.144  2006/07/06 11:09:08  okubata_ryoma
  undo

  Revision 1.142  2006/06/13 08:30:48  seiki_masashi
  08bf の通知に対する workaround を削除

  Revision 1.141  2006/06/07 07:58:51  seiki_masashi
  08bf の通知に対する workaround

  Revision 1.140  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.139  2005/12/09 07:26:32  seiki_masashi
  txop から childSize の変換の間違いを修正

  Revision 1.138  2005/12/06 02:11:59  seiki_masashi
  親機の受信処理時の不具合を修正

  Revision 1.137  2005/12/01 15:05:15  seiki_masashi
  WMPortSend/RecvCallback 構造体に maxSend/RecvDataSize フィールドを追加

  Revision 1.136  2005/12/01 14:01:04  seiki_masashi
  送受信サイズ関連の処理の整理
  Resume 関連のコードの整理
  親機の TXOP に子機の childSize を追従させるように変更
  NullAck を返した子機は受信失敗と見なすように変更

  Revision 1.135  2005/11/29 03:02:03  seiki_masashi
  Alarm 設定前に Cancel するように修正

  Revision 1.134  2005/11/25 13:06:20  seiki_masashi
  mp_intervalAlarm による MP 通信の起動間隔制御の実装

  Revision 1.133  2005/11/25 11:36:45  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.132  2005/11/25 09:54:07  seiki_masashi
  WMSP_CancelAllAlarms 関数の追加

  Revision 1.131  2005/11/25 03:01:40  seiki_masashi
  mp_ackAlarm の定義場所を WMStatus から WMSPWork 構造体内に移動
  WM_VALARM_VARIABLE_ON_WRAM の追加

  Revision 1.130  2005/11/25 02:33:43  seiki_masashi
  VAlarm 構造体の参照場所を wmsp_valarm.c にまとめる変更
  VAlarm 構造体の定義場所を WMSPWork 構造体内に移動

  Revision 1.129  2005/11/16 06:51:27  seiki_masashi
  WMSP_LINK_LEVEL_TREAT_ABSENCE_AS_ERROR において送信エラーを無視に変更

  Revision 1.128  2005/10/28 11:12:00  seiki_masashi
  WMi_DISCONNECT_REASON_～ を WM_～ に変更
  切断処理の排他を強化
  WMStartConnectCallback に macAddress を返すように変更

  Revision 1.127  2005/09/16 02:32:20  terui
  デバッグ用にMA-DATA受信時にダンプをprintする機能を追加

  Revision 1.126  2005/08/05 08:38:23  seiki_masashi
  small fix

  Revision 1.125  2005/07/30 14:46:12  seiki_masashi
  mp_setDataFlag の判定条件の修正

  Revision 1.124  2005/07/30 13:05:48  seiki_masashi
  自分が反応していない MP フレームに関しては通知を返さないように変更

  Revision 1.123  2005/07/29 04:00:21  seiki_masashi
  small fix.

  Revision 1.122  2005/07/28 00:23:06  seiki_masashi
  WM_STATECODE_INFORMATION 定数を使用するように変更

  Revision 1.121  2005/07/27 07:48:19  seiki_masashi
  WMSP_AddRssiToRandomPool の追加

  Revision 1.120  2005/07/25 07:46:23  seiki_masashi
  ignore fatal error オプションが有効な場合の不具合を修正

  Revision 1.119  2005/06/30 01:32:39  terui
  MA-Data.indicate 受信時に、1508バイトを超えるデータフレームを破棄する仕様を追加。

  Revision 1.118  2005/06/08 08:43:16  seiki_masashi
  WMStatus.mp_limitCount によるフレームあたりの MP 通信回数制限の追加

  Revision 1.117  2005/03/15 04:37:38  seiki_masashi
  親機でMP開始前に子機が切断した場合の処理を修正

  Revision 1.116  2005/03/04 03:58:22  seiki_masashi
  デバッグ出力の変更

  Revision 1.115  2005/03/03 15:04:11  seiki_masashi
  親機 Fatal Error で再送が発生した場合の不具合を修正
  DCF 受信時に dcf_flag を見ていなかった不具合を修正
  通信切断時のフラグ処理をきちんと行うように修正

  Revision 1.114  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.113  2005/02/24 14:26:28  seiki_masashi
  AutoDisconnect 時に要因別に reason を変えるように変更

  Revision 1.112  2005/02/23 12:48:02  seiki_masashi
  ハードウェア resume 周りの使用していないコードを削除
  デバッグ表示の整理

  Revision 1.111  2005/02/22 06:20:40  seiki_masashi
  aid のチェックを追加

  Revision 1.110  2005/02/22 05:47:08  seiki_masashi
  SDK_ASSERT を WM_ASSERT に変更

  Revision 1.109  2005/02/18 12:27:45  seiki_masashi
  デバッグ用スイッチの判定文を #if から #ifdef に変更

  Revision 1.108  2005/02/18 07:52:53  seiki_masashi
  warning 対策

  Revision 1.107  2005/02/16 00:38:11  seiki_masashi
  #if WM_CLEAN_SEND_QUEUE を #ifdef に変更

  Revision 1.106  2005/02/16 00:34:15  seiki_masashi
  child_bitmap の操作を atomic に変更
  WMSP_CleanSendQueue の処理を変更

  Revision 1.105  2005/02/07 07:52:24  terui
  ビーコン関連indicateをフラグにより通知抑制するように修正。

  Revision 1.104  2005/01/31 00:46:47  seiki_masashi
  WM_DEBUG_INDICATE_QUEUE と WM_DEBUG_REQUEST_QUEUE の追加

  Revision 1.103  2005/01/21 04:58:27  terui
  切断時のMP関連停止処理を排他的に行うように修正。

  Revision 1.102  2005/01/18 07:38:40  seiki_masashi
  small fix

  Revision 1.101  2005/01/17 00:44:36  ooe
  MaData時の転送サイズ指定に、定数WM_SIZE_MADATA_HEADERを使用するようにした。

  Revision 1.100  2005/01/11 07:45:38  takano_makoto
  fix copyright header.

  Revision 1.99  2005/01/07 11:11:57  terui
  リクエストスレッドに要求を発行する際、static なバッファを用いず排他を考慮したメインメモリ上のバッファを用いるように改造。

  Revision 1.98  2005/01/07 04:51:34  seiki_masashi
  /1000 を /1024 に変更

  Revision 1.97  2005/01/05 05:34:45  seiki_masashi
  デバッグ表示の変更

  Revision 1.96  2004/12/20 01:31:00  terui
  スレッドを終了させる機能の追加。

  Revision 1.95  2004/11/19 11:22:48  terui
  MP.ind受信時に子機におけるmpLifeTimeのカウンタを更新する機能を追加。

  Revision 1.94  2004/11/09 02:43:57  seiki_masashi
  同じ子機相手に複数回 Null 応答タイムアウトが発生しないよう変更

  Revision 1.93  2004/11/09 00:02:51  seiki_masashi
  Null 応答によるタイムアウトを実装

  Revision 1.92  2004/11/05 05:35:33  terui
  子機が切断された際に、MP用VAlarmを停止してCLASS1状態に遷移するよう修正。

  Revision 1.91  2004/11/01 09:32:23  seiki_masashi
  デバッグ表示の修正
  MPACK.indのTIMEOUTを1.5msから2msへ変更

  Revision 1.90  2004/10/22 09:34:13  seiki_masashi
  親機側 Fatal Error 時に resume をするように変更

  Revision 1.89  2004/10/08 09:13:20  seiki_masashi
  受信フレームをバッファにコピーする際のサイズを受信データサイズきっかりに変更

  Revision 1.88  2004/10/05 09:45:28  terui
  MACアドレスをu8型の配列に統一。

  Revision 1.87  2004/10/05 02:58:36  seiki_masashi
  small fix

  Revision 1.86  2004/10/05 00:31:48  ooe
  WMSP_CopyMacAddressSwapを削除。small fix含む。

  Revision 1.85  2004/10/04 02:05:45  terui
  CpuCopyのアラインを調整

  Revision 1.84  2004/10/04 01:37:21  seiki_masashi
  一部の MI_CpuCopyFast を MI_CpuCopy16 に変更

  Revision 1.83  2004/10/03 08:03:16  ooe
  small fix

  Revision 1.82  2004/10/03 07:35:31  ooe
  ipl_branchとマージ。 ignoreFatalErrorに対応。

  Revision 1.81  2004/10/01 13:10:24  seiki_masashi
  LinkLevel の計算処理を変更

  Revision 1.80  2004/10/01 05:35:55  seiki_masashi
  LinkLevel の仕様を変更

  Revision 1.79  2004/10/01 04:04:55  terui
  DMAコピーをCPUコピーに変更。

  Revision 1.78  2004/09/29 10:07:24  terui
  無線関連スレッドの優先度を高低２段階に変更可能にする仕様への対応。

  Revision 1.77  2004/09/28 10:12:53  seiki_masashi
  minPollBmpMode 時の LinkLevel 計算の調整

  Revision 1.76  2004/09/28 05:14:25  ooe
  ipl_branchとマージ(AutoDisconnectの仕様変更に対応)

  Revision 1.75  2004/09/28 01:28:53  seiki_masashi
  CleanSendQueue を一時的に無効に変更

  Revision 1.74  2004/09/27 03:14:16  seiki_masashi
  small fix.

  Revision 1.73  2004/09/25 15:03:54  seiki_masashi
  WMSP_CleanSendQueue の追加

  Revision 1.72  2004/09/25 08:28:29  ooe
  接続前にDeAuthが発生したときは、ARM9に通知しないようにした

  Revision 1.71  2004/09/25 08:11:10  ooe
  small fix

  Revision 1.70  2004/09/25 04:52:19  ooe
  子機から切断された時にMACアドレスリスト消去するようにした。

  Revision 1.69  2004/09/24 08:42:02  ooe
  fatalError時にAutoDisconnectを実行するようにした

  Revision 1.68  2004/09/24 05:13:59  ooe
  small fix

  Revision 1.67  2004/09/24 04:54:20  seiki_masashi
  対応 API のない WM_ERRCODE_FIFO_ERROR を WM_APIID_INDICATION として通知

  Revision 1.66  2004/09/24 01:21:22  ooe
  WmspIndicateMaFatalErrを追加(WL-2.05.00以降)

  Revision 1.65  2004/09/23 12:20:28  ooe
  BeaconRecv.Indで、TGIDチェックを追加。

  Revision 1.64  2004/09/23 09:44:16  seiki_masashi
  デバッグ出力を OS_Printf から OS_TPrintf に変更

  Revision 1.63  2004/09/21 09:39:46  ooe
  BeaconRecvInd発生条件を追加。
  今までは、Join後Associate前でも発生していたので、WM_STATE_CHILD
  またはWM_STATE_MP_CHILD時にのみ発行するようにした。

  Revision 1.62  2004/09/17 06:33:25  seiki_masashi
  子機のWM_STATECODE_DISCONNECTEDでもaidフィールドを有効に

  Revision 1.61  2004/09/15 08:10:23  seiki_masashi
  SDK_VERSION_WL >= 19800 への対応

  Revision 1.60  2004/09/15 07:33:11  seiki_masashi
  WMStatus.mp_bufferEmptyFlag の追加

  Revision 1.59  2004/09/15 07:05:30  seiki_masashi
  small fix

  Revision 1.58  2004/09/15 07:04:21  seiki_masashi
  small fix

  Revision 1.57  2004/09/15 06:27:10  seiki_masashi
  Null応答判定方法の修正

  Revision 1.56  2004/09/15 05:39:11  ooe
  WmspIndicateMlmeBeaconRecvのコールバックの引数に、
  gameInfoを追加。

  Revision 1.55  2004/09/03 04:45:16  seiki_masashi
  送信失敗の errcode を WM_ERRCODE_SEND_FAILED に変更
  WMStatus.mp_readyBitmap の追加

  Revision 1.54  2004/09/02 06:12:29  seiki_masashi
  small fix

  Revision 1.53  2004/09/02 02:11:16  seiki_masashi
  親機側のコールバック処理を port 受信通知→送信完了通知→MPEND_IND に変更

  Revision 1.52  2004/09/01 07:58:35  seiki_masashi
  MAC 関係の定数を wmsp_mac.h へ移動

  Revision 1.51  2004/09/01 05:50:19  seiki_masashi
  場合よりに MP.ind が WM_ERRCODE_INVALID_POLLBITMAP, NO_DATA を返すように変更

  Revision 1.50  2004/09/01 03:01:56  seiki_masashi
  子機データ送信判定条件の変更
  子機 MPACK の timeout 処理の変更

  Revision 1.49  2004/08/31 09:25:07  seiki_masashi
  排他制御の調整

  Revision 1.48  2004/08/30 08:35:58  seiki_masashi
  Marionea1.77.00 対応
  自分宛ではない MP.ind の処理

  Revision 1.47  2004/08/30 04:42:27  seiki_masashi
  WM_STATECODE_CHILD_CONNECTED を WM_STATECODE_CONNECTED に統一

  Revision 1.46  2004/08/30 00:57:58  terui
  リンク強度をARM7側で一元管理するように修正。

  Revision 1.45  2004/08/27 08:16:17  seiki_masashi
  新しいフレームに入ると再送モードから通常通信に復帰するよう変更

  Revision 1.44  2004/08/27 06:47:11  seiki_masashi
  再送処理の変更

  Revision 1.43  2004/08/26 09:41:26  ooe
  BeaconRecvのコールバックに引数追加

  Revision 1.42  2004/08/26 07:15:38  seiki_masashi
  親機受信データの処理の効率化

  Revision 1.41  2004/08/25 05:53:55  terui
  受信時の電波強度退避機能を親機側ロジックにも追加。

  Revision 1.40  2004/08/24 13:22:52  terui
  子機でのデータ受信時に受信強度を退避する機能を追加。

  Revision 1.39  2004/08/23 04:41:31  ooe
  WM_StartConnect()の仕様変更に対応。

  Revision 1.38  2004/08/21 06:11:08  ooe
  Associate.IndでSSID(子機情報)を通知するようにした。

  Revision 1.37  2004/08/19 06:26:49  seiki_masashi
  子機がMP通信中に SendMaKeyData() を呼び出すと送信データが消える不具合の解消

  Revision 1.36  2004/08/19 02:53:10  seiki_masashi
  mp_count の処理でも排他を取ることに

  Revision 1.35  2004/08/19 02:51:26  terui
  エントリー可否による自動切断仕様の導入に伴う改造。

  Revision 1.34  2004/08/19 02:17:07  seiki_masashi
  受信コールバック時、ARM9 の処理の終了を待つように変更
  残りMP回数が2以上の時も、pollBitmap を減らしながら再送するように変更

  Revision 1.33  2004/08/17 12:46:04  seiki_masashi
  status->maxReceiveSize の追加

  Revision 1.32  2004/08/16 06:52:20  ooe
  BeaconRecvInd時の処理を修正

  Revision 1.31  2004/08/16 05:58:18  seiki_masashi
  SendMaMp() の引数 pollbmp の意味の変更（基本的に 0xffff を渡すように）

  Revision 1.30  2004/08/16 00:02:49  seiki_masashi
  MPACK.ind のタイムアウトを 1ms から 2ms に変更

  Revision 1.29  2004/08/12 14:25:29  seiki_masashi
  親機側の MP 駆動処理を、子機からの通信回数を保証するように修正
  WMStatus.mp_vsyncFlag から mp_vsyncOrderedFlag を分離

  Revision 1.28  2004/08/12 01:06:52  seiki_masashi
  indicate queue が溢れた場合に ARM9 にエラーを投げるように変更

  Revision 1.27  2004/08/09 10:10:08  seiki_masashi
  requestQ が一杯だったら ARM9 に通知するように修正
  MP.ind 受信による timeout 時に送信 Queue の掃き出し処理を行うよう修正

  Revision 1.26  2004/08/07 14:15:29  seiki_masashi
  連続した WMSP_SendMaMP, SendMaKeyData の起動処理関数を追加

  Revision 1.25  2004/08/07 06:50:02  seiki_masashi
  受信データがなかった場合の処理を場合分け

  Revision 1.24  2004/08/07 04:10:56  seiki_masashi
  timeout の補正時間を一時的に 10 倍に
  再送時の mp の kick を一時的に valarm_SetMpData に委託
  古い KeySharing のコードを削除

  Revision 1.23  2004/08/06 13:13:28  seiki_masashi
  KeySharing の処理を WM9 に移動

  Revision 1.22  2004/08/05 12:42:49  seiki_masashi
  WL 1.67.00 の変更に対応

  Revision 1.21  2004/08/05 11:56:45  seiki_masashi
  再送時の処理の bug fix

  Revision 1.20  2004/08/05 11:06:18  seiki_masashi
  KS の再送処理を修正しました

  Revision 1.19  2004/08/05 09:59:56  seiki_masashi
  連続転送モードの実装変更

  Revision 1.18  2004/08/05 08:25:54  seiki_masashi
  sendQueue の実装に伴う変更

  Revision 1.17  2004/08/04 13:58:14  seiki_masashi
  MP.ind に対して必ず1回の MPACK.ind が来るように timeout 処理の実装
  MP.ind とペアになっていない MPACK.ind は ARM9 に通知しないように変更

  Revision 1.16  2004/08/04 07:21:48  seiki_masashi
  small fix

  Revision 1.15  2004/08/04 07:12:10  seiki_masashi
  portSeqNo の初期化処理

  Revision 1.14  2004/08/04 05:16:14  seiki_masashi
  受信時の port 振り分け処理

  Revision 1.13  2004/08/04 01:32:41  seiki_masashi
  p->status => status

  Revision 1.12  2004/08/02 05:23:38  ooe
  MPACK.Indに対応

  Revision 1.11  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.10  2004/07/29 07:55:08  ikedae
  切断時のreasonCode追加

  Revision 1.9  2004/07/27 09:01:31  ooe
  small fix

  Revision 1.8  2004/07/23 14:25:51  terui
  callback用バッファ取得関数を呼び出す位置を変更

  Revision 1.7  2004/07/20 00:49:31  terui
  コメント整理、体裁整理、WM未初期化時のindicateの例外対策
  未実装のindicateについてAPI_ID_INDICATEとしてARM9に通達するようコードを追加

  Revision 1.6  2004/07/13 13:16:29  yasu
  fix to avoid warning

  Revision 1.5  2004/07/12 06:33:16  yasu
  Avoid warnings

  Revision 1.4  2004/07/11 03:27:20  miya
  必要な関数ひととおり完成

  Revision 1.3  2004/07/11 01:59:10  miya
  修正途中だけど他の人も触るのでとりあえずUP

  Revision 1.2  2004/07/10 12:53:19  miya
  ビーコン系追加

  Revision 1.1  2004/07/08 10:10:16  terui
  WM7改造開始に伴う追加

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"

/*---------------------------------------------------------------------------*
    nioufw: firmware WM indications (NITRO SDK ipl_branch, September 2004: between the 2.0RC3
    mongoose component and the 2004/10/05 SDK changes), rebuilt from the firmware code.
    - MAC addresses are u16[3] copied with WMSP_CopyMacAddressSwap,
    - WL frames are copied with MI_DmaCopy16 on the WM DMA channel,
    - requests to the WM thread are static words (no internal request buffer pool),
    - the MPACK timeout alarm lives in WMStatus,
    - no beacon indication flag, MP interval alarms, MP life time nor fatal error filter.
 *---------------------------------------------------------------------------*/

/* Special API IDs of the firmware WM: no WM_APIID_START_SCAN_EX yet and one ID fewer before
   WM_APIID_AUTO_DISCONNECT than in the 2.0RC3 wm.h (values read from the firmware). */
#define WMSP_APIID_AUTO_DEAUTH          34
#define WMSP_APIID_AUTO_DISCONNECT      36
#define WMSP_APIID_KICK_MP_PARENT       37
#define WMSP_APIID_KICK_MP_CHILD        38
#define WMSP_APIID_KICK_MP_RESUME       39

/* the firmware WMStatus still has the u16[3] MAC addresses: childMacAddress[i][n] as u16 */
#define WMSP_CHILD_MAC16(status, i, n)     (*(u16 *)((u8 *)(status) + (i) * WM_SIZE_MACADDR + (offsetof(WMStatus, childMacAddress) + (n) * 2)))

#define WMSP_SIZE_MADATA_HEADER         44  // WlRxFrame header in front of the data


static u32 wmspAssReqBuf[3];            // AUTO_DEAUTH + peer MAC address
static u32 wmspFatalErrReqBuf[2];       // AUTO_DISCONNECT + aid bitmap
static u32 wmspMPResumeReqBuf[2];       // KICK_MP_RESUME + poll bitmap
static u32 wmspMPParentReqBuf[2];       // KICK_MP_PARENT + poll bitmap
static u32 wmspBeaconRecvReqBuf[2];     // AUTO_DISCONNECT + aid bitmap
static u32 wmspMPChildReqBuf;           // KICK_MP_CHILD

static void WmspIndicate(WlCmdReq *req);
static void WmspFreeBufOfWL(WlCmdReq *buf);
static void WmspIndicateFuncDummy(WlCmdReq *req);
static void WmspIndicateMlmeBeaconSend(WlCmdReq *req);
static void WmspIndicateMlmeBeaconRecv(WlCmdReq *req);
static void WmspIndicateMlmeBeaconLost(WlCmdReq *req);
static void WmspIndicateMaMultiPollEnd(WlCmdReq *req);
static void WmspSetRssi(WlMaMpEndInd *pInd, u16 pollBitmap, BOOL minPollBmpMode);
static void WmspIndicateMaMultiPoll(WlCmdReq *req);
static void WmspMaMultiPollAckAlarmCallback(void *arg);
static void WmspIndicateMaMultiPollAck(WlCmdReq *req);
static void WmspIndicateMaData(WlCmdReq *req);
static void WmspIndicateMaFatalErr(WlCmdReq *req);
static void WmspIndicateMlmeDisAssociate(WlCmdReq *req);
static void WmspIndicateMlmeReAssociate(WlCmdReq *req);
static void WmspIndicateMlmeAssociate(WlCmdReq *req);
static void WmspIndicateMlmeDeAuthenticate(WlCmdReq *req);
static void WmspIndicateMlmeAuthenticate(WlCmdReq *req);

static void WmspIndicateMlmeAuthenticate(WlCmdReq *req)
{
#pragma unused( req )

    WMIndCallback *callback = (WMIndCallback *)WMSP_GetBuffer4Callback2Wm9();
    callback->apiid = WM_APIID_INDICATION;
    callback->errcode = WM_ERRCODE_SUCCESS;
    callback->state = WM_STATECODE_AUTHENTICATE;
    WMSP_ReturnResult2Wm9(callback);
}

static void WmspIndicateMlmeDeAuthenticate(WlCmdReq *req)
{
    int     i;
    WMStatus *status = WMSP_GetStatusStructure();
    WlMlmeDeAuthInd *pInd = (WlMlmeDeAuthInd *)req;
    u16     tmpMacAddress[3];
    u16     tmpAID;

    if (WM_STATE_PARENT == status->state || WM_STATE_MP_PARENT == status->state)
    {
        WMSP_CopyMacAddressSwap(tmpMacAddress, pInd->peerMacAdrs);

        tmpAID = 0;
        for (i = 0; i < WM_NUM_MAX_CHILD; ++i)
        {
            if (tmpMacAddress[0] == WMSP_CHILD_MAC16(status, i, 0) &&
                tmpMacAddress[1] == WMSP_CHILD_MAC16(status, i, 1) &&
                tmpMacAddress[2] == WMSP_CHILD_MAC16(status, i, 2))
            {
                tmpAID = (u16)(i + 1);
                status->child_bitmap &= ~(0x0001 << tmpAID);
                status->mp_readyBitmap &= ~(0x0001 << tmpAID);
                WMSP_CHILD_MAC16(status, i, 0) = 0;
                WMSP_CHILD_MAC16(status, i, 1) = 0;
                WMSP_CHILD_MAC16(status, i, 2) = 0;
                break;
            }
        }

        if (tmpAID != 0)
        {
            WMStartParentCallback *callback =
                (WMStartParentCallback *)WMSP_GetBuffer4Callback2Wm9();

            callback->apiid = WM_APIID_START_PARENT;
            callback->errcode = WM_ERRCODE_SUCCESS;
            callback->state = WM_STATECODE_DISCONNECTED;
            callback->reason = pInd->reasonCode;
            callback->aid = tmpAID;
            WMSP_CopyMacAddressSwap((u16 *)callback->macAddress, pInd->peerMacAdrs);
            WMSP_ReturnResult2Wm9(callback);
        }
    }
    else
    {
        WMStartConnectCallback *callback =
            (WMStartConnectCallback *)WMSP_GetBuffer4Callback2Wm9();

        callback->apiid = WM_APIID_START_CONNECT;
        callback->errcode = WM_ERRCODE_SUCCESS;
        callback->state = WM_STATECODE_DISCONNECTED;
        callback->reason = pInd->reasonCode;
        callback->aid = status->aid;
        status->maxSendSize = 0;
        status->maxReceiveSize = 0;
        WMSP_ReturnResult2Wm9(callback);
    }
}

static void WmspIndicateMlmeAssociate(WlCmdReq *req)
{
    WlMlmeAssInd *pInd = (WlMlmeAssInd *)req;
    WMStatus *status = WMSP_GetSystemWork()->wm7buf->status;
    WMStartParentCallback *callback;
    u16     aid;

    aid = pInd->aid;
    if (aid != 0 && aid < (WM_NUM_MAX_CHILD + 1))
    {
        if (!status->pparam.entryFlag)
        {
            wmspAssReqBuf[0] = WMSP_APIID_AUTO_DEAUTH;
            MI_CpuCopy8(pInd->peerMacAdrs, &wmspAssReqBuf[1], 6);
            if (!OS_SendMessage(&(WMSP_GetSystemWork()->requestQ),
                                (OSMessage)wmspAssReqBuf, OS_MESSAGE_NOBLOCK))
            {
                WMIndCallback *cb = (WMIndCallback *)WMSP_GetBuffer4Callback2Wm9();

                cb->apiid = WM_APIID_INDICATION;
                cb->errcode = WM_ERRCODE_FIFO_ERROR;
                cb->state = WM_STATECODE_FIFO_ERROR;
                cb->reason = WMSP_APIID_AUTO_DEAUTH;
                WMSP_ReturnResult2Wm9(cb);
            }
        }
        else
        {
            WMSP_CopyMacAddressSwap((u16 *)status->childMacAddress[aid - 1], pInd->peerMacAdrs);
            status->child_bitmap |= (0x0001 << aid);
            MI_CpuFill16(status->portSeqNo[aid], 0x0001, sizeof(status->portSeqNo[0]));

            callback = (WMStartParentCallback *)WMSP_GetBuffer4Callback2Wm9();
            callback->apiid = WM_APIID_START_PARENT;
            callback->errcode = WM_ERRCODE_SUCCESS;
            callback->state = WM_STATECODE_CONNECTED;
            WMSP_CopyMacAddressSwap((u16 *)callback->macAddress, pInd->peerMacAdrs);
            callback->aid = aid;
            MI_CpuCopy16(&(pInd->ssid[8]), callback->ssid, WM_SIZE_CHILD_SSID);
            WMSP_ReturnResult2Wm9(callback);
        }
    }
}

static void WmspIndicateMlmeReAssociate(WlCmdReq *req)
{
#pragma unused( req )

    WMIndCallback *callback = (WMIndCallback *)WMSP_GetBuffer4Callback2Wm9();
    callback->apiid = WM_APIID_INDICATION;
    callback->errcode = WM_ERRCODE_SUCCESS;
    callback->state = WM_STATECODE_REASSOCIATE;
    WMSP_ReturnResult2Wm9(callback);
}

static void WmspIndicateMlmeDisAssociate(WlCmdReq *req)
{
#pragma unused( req )

    WMIndCallback *callback = (WMIndCallback *)WMSP_GetBuffer4Callback2Wm9();
    callback->apiid = WM_APIID_INDICATION;
    callback->errcode = WM_ERRCODE_SUCCESS;
    callback->state = WM_STATECODE_DISASSOCIATE;
    WMSP_ReturnResult2Wm9(callback);
}

static void WmspIndicateMaFatalErr(WlCmdReq *req)
{
#pragma unused( req )
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    if (p->status->mp_ignoreFatalError == 1)
    {
        return;
    }

    wmspFatalErrReqBuf[0] = WMSP_APIID_AUTO_DISCONNECT;
    if (WM_STATE_MP_PARENT == p->status->state || WM_STATE_PARENT == p->status->state)
    {
        wmspFatalErrReqBuf[1] = 0x7ffe;
    }
    else if (WM_STATE_MP_CHILD == p->status->state || WM_STATE_CHILD == p->status->state)
    {
        wmspFatalErrReqBuf[1] = 0x0001;
    }

    if (!OS_SendMessage(&(WMSP_GetSystemWork()->requestQ),
                        (OSMessage)wmspFatalErrReqBuf, OS_MESSAGE_NOBLOCK))
    {
        WMIndCallback *cb = (WMIndCallback *)WMSP_GetBuffer4Callback2Wm9();

        cb->apiid = WM_APIID_INDICATION;
        cb->errcode = WM_ERRCODE_FIFO_ERROR;
        cb->state = WM_STATECODE_FIFO_ERROR;
        cb->reason = WMSP_APIID_AUTO_DISCONNECT;
        WMSP_ReturnResult2Wm9(cb);
    }
}

static void WmspIndicateMaData(WlCmdReq *req)
{
    WMStartDCFCallback *callback;
    WlMaDataInd *pInd = (WlMaDataInd *)req;
    WMStatus *status = WMSP_GetStatusStructure();
    WlRxFrame *pFrame;
    WMDcfRecvBuf *bufp;

    {
        WMSPWork *pw = WMSP_GetSystemWork();

        WMSP_AddRssiToList(WMSP_GetRssi8(pInd->frame.rssi));
        status->linkLevel = WMSP_GetAverageLinkLevel();
    }

    pFrame = (WlRxFrame *)&pInd->frame;

    if (TRUE == WMSP_CheckMacAddress((u8 *)(pFrame->srcAdrs)))
    {
        return;
    }

    status->dcf_recvBufSel ^= 1;
    bufp = status->dcf_recvBuf[status->dcf_recvBufSel];

    MI_DmaCopy16(WMSP_GetSystemWork()->dmaNo, pFrame, bufp,
                 (pFrame->length + WMSP_SIZE_MADATA_HEADER + 1) & ~1);

    WMSP_CopyMacAddressSwap((u16 *)bufp->destAdrs, pFrame->destAdrs);
    WMSP_CopyMacAddressSwap((u16 *)bufp->srcAdrs, pFrame->srcAdrs);

    callback = (WMStartDCFCallback *)WMSP_GetBuffer4Callback2Wm9();
    callback->apiid = WM_APIID_START_DCF;
    callback->errcode = WM_ERRCODE_SUCCESS;
    callback->state = WM_STATECODE_DCF_IND;
    callback->recvBuf = bufp;
    WMSP_ReturnResult2Wm9(callback);
}

static void WmspIndicateMaMultiPollAck(WlCmdReq *req)
{
    WMStartMPCallback *callback;
    WlMaMpAckInd *pInd = (WlMaMpAckInd *)req;
    WlRxMpAckFrame *pFrame = (WlRxMpAckFrame *)&(pInd->ack);
    WMStatus *status = WMSP_GetStatusStructure();
    OSIntrMode enabled;
    BOOL    failed;
    BOOL    timeout;
    BOOL    retryFlag = FALSE;
    BOOL    sent;
    BOOL    polled;
    u16     timeStamp;

    if (status->mp_flag == FALSE)
    {
        return;
    }

    if (pInd->header.length == 0)
    {
        u16     lower0, lower1;
        u16     higher;

        timeout = TRUE;

        lower0 = *(vu16 *)MREG_TSF0;
        higher = *(vu16 *)MREG_TSF1;
        lower1 = *(vu16 *)MREG_TSF0;
        if (lower0 > lower1)
        {
            higher = *(vu16 *)MREG_TSF1;
        }
        timeStamp = (u16)((higher << (16 - 4)) | (lower1 >> 4));

        if (!((s16)(timeStamp - status->mp_ackTime) > 0))
        {
            return;
        }
    }
    else
    {
        timeout = FALSE;
    }

    enabled = OS_DisableInterrupts();
    if (status->mp_waitAckFlag == FALSE)
    {
        (void)OS_RestoreInterrupts(enabled);
        return;
    }
    status->mp_waitAckFlag = FALSE;
    polled = status->mp_isPolledFlag;
    (void)OS_CancelAlarm(&status->mp_ackAlarm);
    (void)OS_RestoreInterrupts(enabled);

    sent = status->mp_sentDataFlag;

    failed = !sent || (!timeout && (pFrame->bitmap & (1 << status->aid)));

    if (status->mp_sentDataFlag)
    {
        status->mp_sentDataFlag = FALSE;
    }
    if (status->mp_bufferEmptyFlag)
    {
        status->mp_bufferEmptyFlag = FALSE;
        retryFlag = WMSP_FlushSendQueue(timeout, (u16)((failed) ? 0x0001 : 0x0000));
    }

    callback = (WMStartMPCallback *)WMSP_GetBuffer4Callback2Wm9();
    callback->apiid = WM_APIID_START_MP;
    if (!polled)
    {
        callback->errcode = WM_ERRCODE_INVALID_POLLBITMAP;
    }
    else if (timeout)
    {
        callback->errcode = WM_ERRCODE_TIMEOUT;
    }
    else if (pFrame->bitmap & (1 << status->aid))
    {
        callback->errcode = WM_ERRCODE_SEND_FAILED;
    }
    else
    {
        callback->errcode = WM_ERRCODE_SUCCESS;
    }
    callback->state = WM_STATECODE_MPACK_IND;
    callback->recvBuf = NULL;

    if (!timeout)
    {
        callback->timeStamp = pFrame->timeStamp;
        callback->rate_rssi = *(u16 *)&(pFrame->rate);
        WMSP_CopyMacAddressSwap((u16 *)callback->destAdrs, pFrame->destAdrs);
        WMSP_CopyMacAddressSwap((u16 *)callback->srcAdrs, pFrame->srcAdrs);
        callback->seqNum = pFrame->seqCtrl;
        callback->tmptt = pFrame->tmptt;
        callback->pollbmp = pFrame->bitmap;
    }

    WMSP_ReturnResult2Wm9(callback);

    if (polled)
    {
        if (retryFlag == TRUE || status->mp_vsyncOrderedFlag == FALSE)
        {
            WMSPWork *sys = WMSP_GetSystemWork();

            wmspMPChildReqBuf = WMSP_APIID_KICK_MP_CHILD;
            status->mp_vsyncOrderedFlag = FALSE;
            status->mp_vsyncFlag = FALSE;
            status->mp_newFrameFlag = FALSE;
            if (!OS_SendMessage(&(sys->requestQ), (OSMessage)&wmspMPChildReqBuf,
                                OS_MESSAGE_NOBLOCK) && sys->wm7buf != NULL)
            {
                WMIndCallback *cb = (WMIndCallback *)WMSP_GetBuffer4Callback2Wm9();

                cb->apiid = WM_APIID_INDICATION;
                cb->errcode = WM_ERRCODE_FIFO_ERROR;
                cb->state = WM_STATECODE_FIFO_ERROR;
                cb->reason = WMSP_APIID_KICK_MP_CHILD;
                WMSP_ReturnResult2Wm9(cb);
            }
        }
        else
        {
            status->mp_vsyncOrderedFlag = FALSE;
            status->mp_vsyncFlag = TRUE;
            status->mp_newFrameFlag = FALSE;
        }
    }
}

static void WmspMaMultiPollAckAlarmCallback(void *arg)
{
#pragma unused( arg )
    WMSPWork *sys = WMSP_GetSystemWork();
    WlMaMpAckInd *pInd;

    pInd = (WlMaMpAckInd *)OS_AllocFromHeap(sys->arenaId, sys->heapHandle, sizeof(WlMaMpAckInd));
    pInd->header.code = WL_CMDCODE_MA_MPACK_IND;
    pInd->header.length = 0;

    if (!OS_SendMessage(&(sys->fromWLmsgQ), (OSMessage)pInd, OS_MESSAGE_NOBLOCK)
        && sys->wm7buf != NULL)
    {
        WMIndCallback *cb = (WMIndCallback *)WMSP_GetBuffer4Callback2Wm9();

        cb->apiid = WM_APIID_INDICATION;
        cb->errcode = WM_ERRCODE_FIFO_ERROR;
        cb->state = WM_STATECODE_FIFO_ERROR;
        cb->reason = WM_APIID_INDICATION;
        WMSP_ReturnResult2Wm9(cb);
    }
}

static void WmspIndicateMaMultiPoll(WlCmdReq *req)
{
    WMStartMPCallback *callback;
    WlMaMpInd *pInd = (WlMaMpInd *)req;
    WMStatus *status = WMSP_GetSystemWork()->wm7buf->status;
    WMMpRecvBuf *bufp;
    OSIntrMode enabled;
    BOOL    timeout;
    u16     oldEmptyFlag;
    BOOL    polled;

    WMSP_AddRssiToList(WMSP_GetRssi8(pInd->frame.rssi));
    status->linkLevel = WMSP_GetAverageLinkLevel();

    if (status->mp_flag == FALSE)
    {
        return;
    }

    if (status->mp_vsyncFlag == TRUE)
    {
        status->mp_vsyncFlag = FALSE;
    }

    oldEmptyFlag = status->mp_bufferEmptyFlag;

    status->mp_recvBufSel ^= 1;
    bufp = status->mp_recvBuf[status->mp_recvBufSel];
    MI_DmaCopy16(WMSP_GetSystemWork()->dmaNo, &(pInd->frame), bufp, status->mp_recvBufSize);

    enabled = OS_DisableInterrupts();
    timeout = FALSE;
    if (status->mp_waitAckFlag == TRUE)
    {
        timeout = TRUE;
        (void)OS_CancelAlarm(&status->mp_ackAlarm);
    }
    status->mp_waitAckFlag = TRUE;
    status->mp_ackTime = bufp->ackTimeStamp;
    polled = ((bufp->bitmap & (1 << status->aid)) ? TRUE : FALSE);
    status->mp_isPolledFlag = (u16)polled;

    OS_SetAlarm(&status->mp_ackAlarm,
                OS_MilliSecondsToTicks((((u16)(bufp->ackTimeStamp - bufp->timeStamp) + 96) << 4)) / 1000,
                WmspMaMultiPollAckAlarmCallback, NULL);

    {
        BOOL    sent, empty;
        u16     txKeySts = pInd->frame.txKeySts;

        empty = ((txKeySts & (RXSTS_POLLED_MP | RXSTS_KEY_OUT)) == (RXSTS_POLLED_MP | RXSTS_KEY_OUT));
        sent = ((txKeySts & (RXSTS_POLLED_MP | RXSTS_TX_KEY)) == (RXSTS_POLLED_MP | RXSTS_TX_KEY));

        if (empty)
        {
            status->mp_setDataFlag = FALSE;
        }
        status->mp_bufferEmptyFlag = (u16)((empty) ? TRUE : FALSE);
        status->mp_sentDataFlag = (u16)((sent) ? TRUE : FALSE);
    }

    (void)OS_RestoreInterrupts(enabled);

    if (timeout)
    {
        if (oldEmptyFlag == TRUE)
        {
            (void)WMSP_FlushSendQueue(timeout, 0x0000);
        }

        callback = (WMStartMPCallback *)WMSP_GetBuffer4Callback2Wm9();
        callback->apiid = WM_APIID_START_MP;
        callback->errcode = WM_ERRCODE_TIMEOUT;
        callback->state = WM_STATECODE_MPACK_IND;
        callback->recvBuf = NULL;
        WMSP_ReturnResult2Wm9(callback);
    }

    /* (sic) both addresses are copied to destAdrs in the firmware */
    WMSP_CopyMacAddressSwap((u16 *)bufp->destAdrs, pInd->frame.destAdrs);
    WMSP_CopyMacAddressSwap((u16 *)bufp->destAdrs, pInd->frame.srcAdrs);

    if (bufp->length >= 2)
    {
        bufp->length -= 2;
        status->mp_vsyncOrderedFlag = ((bufp->wmHeader & WM_HEADER_VSYNC) != 0);

        callback = (WMStartMPCallback *)WMSP_GetBuffer4Callback2Wm9();
        callback->apiid = WM_APIID_START_MP;
        if (polled)
        {
            callback->errcode = WM_ERRCODE_SUCCESS;
        }
        else
        {
            callback->errcode = WM_ERRCODE_INVALID_POLLBITMAP;
        }
        callback->state = WM_STATECODE_MP_IND;
        callback->recvBuf = bufp;
        WMSP_ReturnResult2Wm9(callback);

        if (bufp->length > 0)
        {
            WMSP_ParsePortPacket(0, bufp->wmHeader, bufp->data, bufp->length, bufp);
            WMSP_Wait4Wm9();
        }
    }
    else
    {
        bufp->length = 0;
        status->mp_vsyncOrderedFlag = FALSE;

        callback = (WMStartMPCallback *)WMSP_GetBuffer4Callback2Wm9();
        callback->apiid = WM_APIID_START_MP;
        if (polled)
        {
            callback->errcode = WM_ERRCODE_NO_DATA;
        }
        else
        {
            callback->errcode = WM_ERRCODE_INVALID_POLLBITMAP;
        }
        callback->state = WM_STATECODE_MP_IND;
        callback->recvBuf = bufp;
        WMSP_ReturnResult2Wm9(callback);
        WMSP_Wait4Wm9();
    }
}

static void WmspSetRssi(WlMaMpEndInd *pInd, u16 pollBitmap, BOOL minPollBmpMode)
{
#pragma unused( minPollBmpMode )
    WlMpKeyData *kd;
    s32     i;
    u16     temp;
    u16     min;
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    min = 0xff;

    if (pollBitmap != 0)
    {
        min = WMSP_RSSI_ERROR;
    }
    else if (pInd->mpKey.count < 1)
    {
        return;
    }
    else
    {
        for (i = 0; i < pInd->mpKey.count; i++)
        {
            kd = (WlMpKeyData *)((u32)pInd->mpKey.data + (pInd->mpKey.length * i));
            temp = WMSP_GetRssi8(kd->rssi);
            if (temp < min)
            {
                min = temp;
            }
        }
    }

    WMSP_AddRssiToList((u8)min);
}

static void WmspIndicateMaMultiPollEnd(WlCmdReq *req)
{
    u16     i;
    WMStatus *status = WMSP_GetStatusStructure();
    WMStartMPCallback *callback;
    WlMaMpEndInd *pInd = (WlMaMpEndInd *)req;
    WMMpRecvHeader *bufp;
    WMMpRecvData *datap;
    OSIntrMode enabled;
    BOOL    kick = FALSE;
    BOOL    next;

    if (status->mp_flag == FALSE)
    {
        return;
    }

    if (pInd->mpKey.errBitmap != 0)
    {
        wmspMPResumeReqBuf[0] = WMSP_APIID_KICK_MP_RESUME;
        wmspMPResumeReqBuf[1] = status->mp_prevPollBitmap;
        if (!OS_SendMessage(&(WMSP_GetSystemWork()->requestQ),
                            (OSMessage)wmspMPResumeReqBuf, OS_MESSAGE_NOBLOCK))
        {
            WMIndCallback *cb = (WMIndCallback *)WMSP_GetBuffer4Callback2Wm9();

            cb->apiid = WM_APIID_INDICATION;
            cb->errcode = WM_ERRCODE_FIFO_ERROR;
            cb->state = WM_STATECODE_FIFO_ERROR;
            cb->reason = WMSP_APIID_KICK_MP_RESUME;
            WMSP_ReturnResult2Wm9(cb);
        }
        return;
    }

    bufp = (WMMpRecvHeader *)status->mp_recvBuf[status->mp_recvBufSel];
    MI_DmaCopy16(WMSP_GetSystemWork()->dmaNo, &(pInd->mpKey), bufp, status->mp_recvBufSize);

    WmspSetRssi(pInd, bufp->bitmap, status->mp_minPollBmpMode);
    status->linkLevel = WMSP_GetAverageLinkLevel();

    datap = bufp->data;
    for (i = 0; i < bufp->count; ++i, datap = (WMMpRecvData *)(((u32)datap) + bufp->length))
    {
        if (datap->length >= 2 && datap->length != 0xffff)
        {
            datap->length -= 2;
            status->mp_readyBitmap |= (1 << datap->aid);
            if (datap->length != 0)
            {
                WMSP_ParsePortPacket(datap->aid, datap->wmHeader, datap->cdata, datap->length,
                                     (WMMpRecvBuf *)bufp);
            }
        }
    }

    (void)WMSP_FlushSendQueue(FALSE, bufp->bitmap);
    if (bufp->bitmap != 0 && status->mp_fixFreqMode == 0 && status->mp_freq != 0)
    {
        kick = TRUE;
    }

    callback = (WMStartMPCallback *)WMSP_GetBuffer4Callback2Wm9();
    callback->apiid = WM_APIID_START_MP;
    callback->errcode = WM_ERRCODE_SUCCESS;
    callback->state = WM_STATECODE_MPEND_IND;
    callback->recvBuf = (WMMpRecvBuf *)bufp;
    WMSP_ReturnResult2Wm9(callback);
    WMSP_Wait4Wm9();

    status->mp_recvBufSel ^= 1;

    enabled = OS_DisableInterrupts();
    if (!kick)
    {
        status->mp_count--;
    }
    next = (status->mp_count != 0);
    (void)OS_RestoreInterrupts(enabled);

    if (next)
    {
        WMSPWork *sys;
        u16     pollbmp;

        if (kick == TRUE)
        {
            pollbmp = pInd->mpKey.bitmap;
        }
        else
        {
            pollbmp = 0xffff;
        }
        sys = WMSP_GetSystemWork();
        wmspMPParentReqBuf[0] = WMSP_APIID_KICK_MP_PARENT;
        wmspMPParentReqBuf[1] = pollbmp;
        if (!OS_SendMessage(&(sys->requestQ), (OSMessage)wmspMPParentReqBuf, OS_MESSAGE_NOBLOCK)
            && sys->wm7buf != NULL)
        {
            WMIndCallback *cb = (WMIndCallback *)WMSP_GetBuffer4Callback2Wm9();

            cb->apiid = WM_APIID_INDICATION;
            cb->errcode = WM_ERRCODE_FIFO_ERROR;
            cb->state = WM_STATECODE_FIFO_ERROR;
            cb->reason = WMSP_APIID_KICK_MP_PARENT;
            WMSP_ReturnResult2Wm9(cb);
        }
    }
}

static void WmspIndicateMlmeBeaconLost(WlCmdReq *req)
{
#pragma unused ( req )
    WMStartConnectCallback *callback = (WMStartConnectCallback *)WMSP_GetBuffer4Callback2Wm9();
    callback->apiid = WM_APIID_START_CONNECT;
    callback->errcode = WM_ERRCODE_SUCCESS;
    callback->state = WM_STATECODE_BEACON_LOST;
    WMSP_ReturnResult2Wm9(callback);
}

static void WmspIndicateMlmeBeaconRecv(WlCmdReq *req)
{
    WMSPWork *const work = WMSP_GetSystemWork();
    WMArm7Buf *p = work->wm7buf;
    WlMlmeBeaconRecvInd *pInd = (WlMlmeBeaconRecvInd *)req;
    WMGameInfo *pGameInfo = (WMGameInfo *)&(pInd->gameInfo);

    if ((WM_STATE_CHILD != p->status->state) && (WM_STATE_MP_CHILD != p->status->state))
    {
        return;
    }

    if (p->status->curr_tgid != pGameInfo->tgid)
    {
        wmspBeaconRecvReqBuf[0] = WMSP_APIID_AUTO_DISCONNECT;
        wmspBeaconRecvReqBuf[1] = 0x0001;
        if (!OS_SendMessage(&(WMSP_GetSystemWork()->requestQ),
                            (OSMessage)wmspBeaconRecvReqBuf, OS_MESSAGE_NOBLOCK))
        {
            WMIndCallback *cb = (WMIndCallback *)WMSP_GetBuffer4Callback2Wm9();

            cb->apiid = WM_APIID_INDICATION;
            cb->errcode = WM_ERRCODE_FIFO_ERROR;
            cb->state = WM_STATECODE_FIFO_ERROR;
            cb->reason = WMSP_APIID_AUTO_DISCONNECT;
            WMSP_ReturnResult2Wm9(cb);
        }
    }
    else
    {
        WMBeaconRecvIndCallback *callback =
            (WMBeaconRecvIndCallback *)WMSP_GetBuffer4Callback2Wm9();

        callback->apiid = WM_APIID_INDICATION;
        callback->errcode = WM_ERRCODE_SUCCESS;
        callback->state = WM_STATECODE_BEACON_RECV;
        callback->tgid = pGameInfo->tgid;
        callback->wmstate = p->status->state;
        callback->gameInfoLength = pInd->gameInfoLength;
        if (callback->gameInfoLength <= 128)
        {
            MI_DmaCopy16(work->dmaNo, pGameInfo, &(callback->gameInfo),
                         ((callback->gameInfoLength + 1U) & ~1U));
        }
        WMSP_ReturnResult2Wm9(callback);
    }
}

static void WmspIndicateMlmeBeaconSend(WlCmdReq *req)
{
#pragma unused( req )
    WMStartParentCallback *callback = (WMStartParentCallback *)WMSP_GetBuffer4Callback2Wm9();
    callback->apiid = WM_APIID_START_PARENT;
    callback->errcode = WM_ERRCODE_SUCCESS;
    callback->state = WM_STATECODE_BEACON_SENT;
    WMSP_ReturnResult2Wm9(callback);
}

static void WmspIndicateFuncDummy(WlCmdReq *req)
{
#pragma unused( req )
}

static void WmspFreeBufOfWL(WlCmdReq *buf)
{
    OSIntrMode enabled;
    WMSPWork *sys = WMSP_GetSystemWork();

    enabled = OS_DisableInterrupts();
    OS_FreeToHeap(sys->arenaId, sys->heapHandle, buf);
    (void)OS_RestoreInterrupts(enabled);
}

static void WmspIndicate(WlCmdReq *req)
{
    if (NULL == WMSP_GetSystemWork()->wm7buf)
    {
        return;
    }
    if (WM_STATE_STOP == WMSP_GetStatusStructure()->state)
    {
        return;
    }

    switch (req->header.code)
    {
    case WL_CMDCODE_MLME_AUTH_IND:
        WmspIndicateMlmeAuthenticate(req);
        break;
    case WL_CMDCODE_MLME_DEAUTH_IND:
        WmspIndicateMlmeDeAuthenticate(req);
        break;
    case WL_CMDCODE_MLME_ASS_IND:
        WmspIndicateMlmeAssociate(req);
        break;
    case WL_CMDCODE_MLME_REASS_IND:
        WmspIndicateMlmeReAssociate(req);
        break;
    case WL_CMDCODE_MLME_DISASS_IND:
        WmspIndicateMlmeDisAssociate(req);
        break;
    case WL_CMDCODE_MLME_BCLOST_IND:
        WmspIndicateMlmeBeaconLost(req);
        break;
    case WL_CMDCODE_MLME_BCSEND_IND:
        WmspIndicateMlmeBeaconSend(req);
        break;
    case WL_CMDCODE_MLME_BCRECV_IND:
        WmspIndicateMlmeBeaconRecv(req);
        break;
    case WL_CMDCODE_MA_DATA_IND:
        WmspIndicateMaData(req);
        break;
    case WL_CMDCODE_MA_MP_IND:
        WmspIndicateMaMultiPoll(req);
        break;
    case WL_CMDCODE_MA_MPEND_IND:
        WmspIndicateMaMultiPollEnd(req);
        break;
    case WL_CMDCODE_MA_MPACK_IND:
        WmspIndicateMaMultiPollAck(req);
        break;
    case WL_CMDCODE_MA_FATAL_ERR_IND:
        WmspIndicateMaFatalErr(req);
        break;
    default:
        WmspIndicateFuncDummy(req);
    }

    WmspFreeBufOfWL(req);
}

void WMSP_IndicateThread(void *arg)
{
#pragma unused( arg )
    WMSPWork *sys = WMSP_GetSystemWork();
    OSMessage msg;
    u16     cmd_group;
    u16     cmd_id;

    while (TRUE)
    {
        (void)OS_ReceiveMessage(&(sys->fromWLmsgQ), &msg, OS_MESSAGE_BLOCK);

        cmd_group = (u16)(((WlCmdReq *)msg)->header.code & WL_CMDGCODE_MASK);
        cmd_id = (u16)(((WlCmdReq *)msg)->header.code & WL_CMDSCODE_MASK);
        switch (cmd_group)
        {
        case WL_CMDGCODE_MA:
        case WL_CMDGCODE_MLME:
            if (cmd_id & 0x80)
            {
                WmspIndicate((WlCmdReq *)msg);
                continue;
            }
            break;
        }

        (void)OS_SendMessage(&(sys->confirmQ), msg, OS_MESSAGE_BLOCK);
    }
}

