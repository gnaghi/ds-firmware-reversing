/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_Initialize.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_Initialize.c,v $
  Revision 1.40  2006/08/17 11:25:15  kitase_hirotake
  undo

  Revision 1.39  2006/08/17 10:58:30  kitase_hirotake
  IDLE 状態になった際に、WMStatus.wep_flag を FALSE にするよう変更

  Revision 1.38  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.37  2005/11/25 03:54:37  seiki_masashi
  WMStatus 構造体へのポインタを WMArm7Buf 構造体に追加

  Revision 1.36  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.35  2004/09/09 01:49:40  terui
  共通処理を関数化して別ファイルへ切り出し。

  Revision 1.34  2004/09/01 07:56:06  seiki_masashi
  MAC 関係の定数を wmsp_mac.h へ移動

  Revision 1.33  2004/08/27 06:40:40  seiki_masashi
  fixFreqMode の追加

  Revision 1.32  2004/08/25 08:16:45  seiki_masashi
  status->mp_minPollBmpMode と mp_singlePacketMode の追加

  Revision 1.31  2004/08/24 05:33:15  ooe
  LEDの点滅処理を追加。

  Revision 1.30  2004/08/18 06:21:11  terui
  使用許可チャンネルの抽出機能を追加。

  Revision 1.29  2004/08/17 12:47:28  seiki_masashi
  status->maxReceiveSize の追加

  Revision 1.28  2004/08/12 14:17:33  seiki_masashi
  WMStatus.maxSendSize の追加

  Revision 1.27  2004/08/07 02:59:02  terui
  コールバック排他制御フラグををshared領域に移動

  Revision 1.26  2004/08/07 01:22:16  seiki_masashi
  sendQueue の操作時には Mutex を取るように

  Revision 1.25  2004/08/04 07:03:54  seiki_masashi
  portSeqNo の初期化処理

  Revision 1.24  2004/08/04 01:46:50  seiki_masashi
  status->mp_ackAlarm の初期化

  Revision 1.23  2004/08/02 06:30:19  terui
  WMstatus -> WMStatusに統一

  Revision 1.22  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.21  2004/07/29 12:32:02  miya
  move SetLifeTime Command from WMSP_SetAllParams to WMSP_Initialize

  Revision 1.20  2004/07/27 08:37:04  ooe
  PREAMBLEをSHORTに。MREG_TMPTT_ACT_TIMEを200に。(Beacon安定化対策)

  Revision 1.19  2004/07/26 07:18:04  terui
  ビーコン安定化対策を追加

  Revision 1.18  2004/07/20 01:04:52  terui
  small fix

  Revision 1.17  2004/07/17 12:41:20  seiki_masashi
  デバッグのためのコードをコメント内に記述

  Revision 1.16  2004/07/16 02:46:14  seiki_masashi
  preamble の初期化し忘れに対処

  Revision 1.15  2004/07/16 02:21:09  seiki_masashi
  WMSP_SetAllParams の追加

  Revision 1.14  2004/07/14 08:20:31  seiki_masashi
  TS でも enableChannel を固定値にしてみる

  Revision 1.13  2004/07/13 01:45:41  terui
  初期化時に再起動処理を追加(Marionea-1.56以降)

  Revision 1.12  2004/07/12 10:38:04  terui
  Marionea ver.1.56.00未満でも正常にビルドされるよう修正

  Revision 1.11  2004/07/12 06:55:01  seiki_masashi
  enableChannel のデフォルト値を 0x7ffe へ変更

  Revision 1.10  2004/07/12 06:33:35  yasu
  Avoid warnings

  Revision 1.9  2004/07/10 13:08:22  terui
  WLのバージョン管理方法変更に伴う修正

  Revision 1.8  2004/07/10 11:31:18  ooe
  WMSP_InitVAlarm()を追加

  Revision 1.7  2004/07/10 00:38:18  terui
  送信レートをデフォルトで2Mbpsに設定

  Revision 1.6  2004/07/09 12:38:57  terui
  関数が呼ばれた時点での状態はSHUTDOWNであるという
  前提でステート判断するロジックを削除。

  Revision 1.5  2004/07/09 12:12:38  terui
  不要なコードの削除。
  MACアドレスのスワップ仕様を追加。

  Revision 1.4  2004/07/09 07:19:46  terui
  取得した情報を退避する部分を実装、VAlarm以外は一旦完成。

  Revision 1.2  2004/07/09 02:21:32  terui
  WM9へのコールバック時の処理を変更。

  Revision 1.1  2004/07/08 10:10:16  terui
  WM7改造開始に伴う追加

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    参照関数定義
 *---------------------------------------------------------------------------*/
extern void WMSPi_CommonInit(void);
extern BOOL WMSPi_CommonWlIdle(u16 *pWlCommand, u16 *pWlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_Initialize

  Description:  ワイヤレスマネージャの初期化処理を行う。

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_Initialize(OSMessage msg)
{
    u32    *reqBuf = (u32 *)msg;
    WMSPWork *sys = WMSP_GetSystemWork();
    WMArm7Buf *p;
    WMCallback *cb;

    // 初期化処理開始
    sys->wm7buf = (WMArm7Buf *)(reqBuf[1]);
    p = sys->wm7buf;
    p->status = (WMStatus *)(reqBuf[2]);
    p->fifo7to9 = (u32 *)(reqBuf[3]);

    // WM各種初期化(関数定義はreq_Enable内)
    WMSPi_CommonInit();

    // LED点滅開始
    PM_SetLEDPattern(WMSP_LED_BLINK_ENABLE);

    // ステート更新
    p->status->state = WM_STATE_STOP;

    // WL各種初期化(関数定義はreq_PowerOn内)
    {
        u16     wlcom;
        u16     wlres;

        if (!WMSPi_CommonWlIdle(&wlcom, &wlres))
        {
            cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
            cb->apiid = WM_APIID_INITIALIZE;
            cb->errcode = WM_ERRCODE_FAILED;
            cb->wlCmdID = wlcom;
            cb->wlResult = wlres;
            WMSP_ReturnResult2Wm9((void *)cb);
            return;
        }
    }

    // ステート更新
    p->status->state = WM_STATE_IDLE;

    // 正常終了
    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_INITIALIZE;
    cb->errcode = WM_ERRCODE_SUCCESS;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
