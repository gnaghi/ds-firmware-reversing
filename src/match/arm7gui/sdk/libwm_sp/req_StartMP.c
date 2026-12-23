/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_StartMP.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_StartMP.c,v $
  Revision 1.49  2006/02/07 01:19:46  seiki_masashi
  Null 応答を返すように仕様を変更

  Revision 1.48  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.47  2005/12/01 13:56:18  seiki_masashi
  送受信サイズ関連の処理の整理

  Revision 1.46  2005/11/29 08:00:06  seiki_masashi
  small fix

  Revision 1.45  2005/11/29 07:53:40  seiki_masashi
  ARM7 側でも送受信バッファのサイズをチェックするように修正

  Revision 1.44  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.43  2005/11/25 00:44:49  seiki_masashi
  mask を WMMPParam 構造体内に移動

  Revision 1.42  2005/11/24 03:06:49  seiki_masashi
  WM_StartMP(Ex) 関数を WMMPParam 構造体を使用するように変更

  Revision 1.41  2005/08/09 11:25:26  seiki_masashi
  動作が安定したため、Null 応答を出さないように変更

  Revision 1.40  2005/08/06 11:35:55  seiki_masashi
  Null 応答をするように変更

  Revision 1.39  2005/08/05 08:36:33  seiki_masashi
  Null 応答を出さないように変更

  Revision 1.38  2005/07/30 13:05:04  seiki_masashi
  MP 状態と Null 応答を返すかどうかの状態が同期するように変更

  Revision 1.37  2005/06/08 08:42:53  seiki_masashi
  WMStatus.mp_limitCount によるフレームあたりの MP 通信回数制限の追加

  Revision 1.36  2005/03/03 15:02:14  seiki_masashi
  WMStatus にレジューム関連の mp_resumeFlag を追加

  Revision 1.35  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.34  2005/02/18 12:27:45  seiki_masashi
  デバッグ用スイッチの判定文を #if から #ifdef に変更

  Revision 1.33  2005/02/16 00:38:11  seiki_masashi
  #if WM_CLEAN_SEND_QUEUE を #ifdef に変更

  Revision 1.32  2005/02/16 00:32:51  seiki_masashi
  WMSP_CleanSendQueue を追加

  Revision 1.31  2005/01/21 04:59:47  terui
  MP関連開始処理を排他的に連続して行うように修正。

  Revision 1.30  2005/01/19 11:24:56  yosizaki
  fix around mp_flag. (set TRUE after all of intializations)

  Revision 1.29  2004/11/09 02:42:07  seiki_masashi
  無線の実行キューでの VAlarm 処理待ちが同時に複数溜まらないように変更

  Revision 1.28  2004/11/09 00:02:41  seiki_masashi
  Null 応答によるタイムアウトを実装

  Revision 1.27  2004/10/22 09:32:43  seiki_masashi
  Resume 用変数の追加

  Revision 1.26  2004/10/04 11:10:09  terui
  使用許可チャンネルに関するチェックを強化。

  Revision 1.25  2004/10/03 07:37:36  ooe
  ipl_branchとマージ。 ignoreFatalErrorに対応。

  Revision 1.24  2004/10/01 13:10:24  seiki_masashi
  LinkLevel の計算処理を変更

  Revision 1.23  2004/09/29 10:07:24  terui
  無線関連スレッドの優先度を高低２段階に変更可能にする仕様への対応。

  Revision 1.22  2004/09/15 07:33:25  seiki_masashi
  WMStatus.mp_bufferEmptyFlag の追加

  Revision 1.21  2004/09/15 06:24:57  seiki_masashi
  WMStatus.mp_ping* の追加 (logの修正)

  Revision 1.19  2004/08/31 09:25:12  seiki_masashi
  排他制御の調整

  Revision 1.18  2004/08/30 08:36:54  seiki_masashi
  WMStatus.mp_dataSettingFlag, mp_isPolledFlag の追加

  Revision 1.17  2004/08/27 06:41:41  seiki_masashi
  newFrameFlag, fixFreqMode, defaultRetryCount の追加

  Revision 1.16  2004/08/25 08:17:05  seiki_masashi
  status->mp_minPollBmpMode と mp_singlePacketMode の追加

  Revision 1.15  2004/08/17 12:48:04  seiki_masashi
  WM_StartMP の引数に送信バッファを指定するように変更

  Revision 1.14  2004/08/12 14:19:00  seiki_masashi
  WMStatus.mp_vsyncFlag から mp_vsyncOrderedFlag を分離

  Revision 1.13  2004/08/09 10:18:37  seiki_masashi
  送信が終わるまで senqQueue の再設定をできないように排他制御を実装

  Revision 1.12  2004/08/05 09:59:14  seiki_masashi
  連続転送モードの実装変更

  Revision 1.11  2004/08/05 08:25:54  seiki_masashi
  sendQueue の実装に伴う変更

  Revision 1.10  2004/08/04 07:13:12  seiki_masashi
  sendQueue の初期化処理

  Revision 1.9  2004/08/02 06:30:19  terui
  WMstatus -> WMStatusに統一

  Revision 1.8  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.7  2004/07/20 00:56:09  terui
  small fix

  Revision 1.6  2004/07/10 13:07:32  terui
  Vアラーム関連定義を削除

  Revision 1.5  2004/07/10 11:45:24  yada
  delete unused static function WM7_VAlarmIntr()

  Revision 1.4  2004/07/10 10:14:40  terui
  small fix

  Revision 1.3  2004/07/10 06:47:42  terui
  WMSP_SerVAlarm -> WMSP_SetVAlarm

  Revision 1.2  2004/07/10 05:34:10  ooe
  WMSP_SerVAlarm() 組み込み

  Revision 1.1  2004/07/10 04:48:26  yada
  renewal.  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
  Name:         WMSP_StartMP

  Description:

  Arguments:    msg : WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_StartMP(OSMessage msg)
{
    u32    *buf = (u32 *)msg;
    WMStatus *status = WMSP_GetStatusStructure();
    WMMpRecvBuf *recvBuf = (WMMpRecvBuf *)buf[1];
    u16     recvBufSize = (u16)buf[2];
    OSIntrMode e;

    status->mp_flag = FALSE;
    status->resume_flag = FALSE;
    status->mp_waitAckFlag = FALSE;
    status->mp_vsyncOrderedFlag = FALSE;
    status->mp_vsyncFlag = TRUE;
    status->mp_newFrameFlag = FALSE;
    status->mp_pingFlag = FALSE;
    status->mp_pingCounter = WMSP_MP_PING_COUNT;
    status->sendQueueInUse = FALSE;
    status->mp_setDataFlag = FALSE;
    status->mp_sentDataFlag = FALSE;
    status->mp_bufferEmptyFlag = FALSE;
    status->mp_isPolledFlag = FALSE;

    /* receive buffers (double buffering) */
    status->mp_recvBuf[0] = recvBuf;
    status->mp_recvBufSize = recvBufSize;
    status->mp_recvBuf[1] = (WMMpRecvBuf *)((u8 *)recvBuf + recvBufSize);
    status->mp_recvBufSel = 0;

    /* send buffer */
    status->mp_sendBuf = (u32 *)buf[3];
    status->mp_sendBufSize = (u16)buf[4];

    /* MP parameters */
    status->mp_freq = (u16)buf[5];
    if (status->mp_freq == 0)
    {
        status->mp_freq = 16;
    }
    status->mp_defaultRetryCount = (u16)buf[6];
    status->mp_minPollBmpMode = (u16)(buf[7] ? TRUE : FALSE);
    status->mp_singlePacketMode = (u16)(buf[8] ? TRUE : FALSE);
    status->mp_fixFreqMode = (u16)(buf[9] ? TRUE : FALSE);
    status->mp_count = 0;
    status->mp_prevPollBitmap = 0;
    status->mp_prevWmHeader = 0;
    status->mp_ignoreFatalError = (u16)(buf[10] ? TRUE : FALSE);

    WMSP_InitSendQueue();
    WMSP_SetVAlarm();

    if (status->state == WM_STATE_CHILD)
    {
        status->state = WM_STATE_MP_CHILD;
    }
    else if (status->state == WM_STATE_PARENT)
    {
        status->state = WM_STATE_MP_PARENT;
    }

    e = OS_DisableInterrupts();
    status->mp_flag = TRUE;
    {
        WMStartMPCallback *cb = (WMStartMPCallback *)WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = WM_APIID_START_MP;
        cb->errcode = WM_ERRCODE_SUCCESS;
        cb->state = WM_STATECODE_MP_START;
        WMSP_ReturnResult2Wm9((void *)cb);
    }
    (void)OS_RestoreInterrupts(e);
}
