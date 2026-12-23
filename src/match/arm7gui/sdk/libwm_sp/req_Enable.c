/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_Enable.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_Enable.c,v $
  Revision 1.29  2006/08/17 11:44:45  kitase_hirotake
  wepMode の初期化処理の追加

  Revision 1.28  2006/07/06 11:09:07  okubata_ryoma
  undo

  Revision 1.26  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.25  2005/12/01 13:54:26  seiki_masashi
  ignoreSizePrecheckMode の追加
  maxFrequency の追加
  送受信サイズ関連の処理の整理

  Revision 1.24  2005/11/25 13:05:26  seiki_masashi
  WMStatus.mp_parentInterval, mp_childInterval, mp_parentSize, mp_childSize の追加

  Revision 1.23  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.22  2005/11/25 03:54:37  seiki_masashi
  WMStatus 構造体へのポインタを WMArm7Buf 構造体に追加

  Revision 1.21  2005/11/25 03:01:40  seiki_masashi
  mp_ackAlarm の定義場所を WMStatus から WMSPWork 構造体内に移動
  WM_VALARM_VARIABLE_ON_WRAM の追加

  Revision 1.20  2005/11/25 02:33:43  seiki_masashi
  VAlarm 構造体の参照場所を wmsp_valarm.c にまとめる変更
  VAlarm 構造体の定義場所を WMSPWork 構造体内に移動

  Revision 1.19  2005/11/24 03:57:49  seiki_masashi
  WMStatus.mp_parentVCount, mp_childVCount フィールドを追加

  Revision 1.18  2005/11/24 03:06:27  seiki_masashi
  WM_SetMPParameter 関数の導入に伴い、初期化するフィールドを追加

  Revision 1.17  2005/03/30 02:52:44  ooe
  プリアンブル設定をSHORTにする処理を追加。

  Revision 1.16  2005/03/08 06:47:16  terui
  パワーセーブモード変数の初期化を追加。

  Revision 1.15  2005/03/03 14:48:47  seiki_masashi
  初期化時のフラグ処理をきちんと行うように修正

  Revision 1.14  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.13  2005/02/18 12:27:45  seiki_masashi
  デバッグ用スイッチの判定文を #if から #ifdef に変更

  Revision 1.12  2005/02/16 00:38:11  seiki_masashi
  #if WM_CLEAN_SEND_QUEUE を #ifdef に変更

  Revision 1.11  2005/02/16 00:30:16  seiki_masashi
  WMSP_CleanSendQueue を追加

  Revision 1.10  2005/02/07 08:00:03  terui
  ビーコン関連indicateフラグをリセットするように機能追加。

  Revision 1.9  2005/01/21 05:10:23  terui
  MP関連初期化処理を排他的に行うように修正。

  Revision 1.8  2005/01/18 07:38:40  seiki_masashi
  small fix

  Revision 1.7  2005/01/11 07:45:38  takano_makoto
  fix copyright header.

  Revision 1.6  2005/01/07 11:07:20  terui
  内部用リクエストバッファを初期化する機能を追加。

  Revision 1.5  2004/11/09 02:40:51  seiki_masashi
  無線の実行キューでの VAlarm 処理待ちが同時に複数溜まらないように変更

  Revision 1.4  2004/11/05 05:39:46  terui
  念のため初期化時に明示的にVAlarmを停止(もし動いていたら)するよう変更。

  Revision 1.3  2004/11/05 05:16:12  seiki_masashi
  WMSP_CheckWLHeap と WM_DEBUG_HEAP の追加

  Revision 1.2  2004/09/10 11:02:30  terui
  内部ステートチェックを削除。

  Revision 1.1  2004/09/09 01:49:06  terui
  Initial upload.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
void    WMSPi_CommonInit(void);


/*---------------------------------------------------------------------------*
  Name:         WMSP_Enable

  Description:  ワイヤレスマネージャのARM7側ライブラリの初期化を行う。
                また、無線ハードウェアを使用可能な状態にする。
                但しこれは建前で、実際にはLEDの点滅を開始するのみ。

  Arguments:    msg : WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_Enable(OSMessage msg)
{
    u32    *reqBuf = (u32 *)msg;
    WMCallback *cb;
    WMSPWork *sys = WMSP_GetSystemWork();
    WMArm7Buf *p;

    // 初期化処理開始
    sys->wm7buf = (WMArm7Buf *)(reqBuf[1]);
    p = sys->wm7buf;
    p->status = (WMStatus *)(reqBuf[2]);
    p->fifo7to9 = (u32 *)(reqBuf[3]);

    // 各種初期化
    WMSPi_CommonInit();

    // LED点滅開始
    PM_SetLEDPattern(WMSP_LED_BLINK_ENABLE);

    // ステート更新
    p->status->state = WM_STATE_STOP;

    // 正常終了
    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_ENABLE;
    cb->errcode = WM_ERRCODE_SUCCESS;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  Name:         WMSPi_CommonInit

  Description:  ステート管理構造体の各変数の初期化を行う。
                WMSP_Initialize、WMSP_Enableから呼び出される共通関数。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSPi_CommonInit(void)
{
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    /* flags */
    p->status->mp_flag = FALSE;
    p->status->ks_flag = FALSE;
    p->status->dcf_flag = FALSE;

    /* MP communication modes */
    p->status->mp_minPollBmpMode = FALSE;
    p->status->mp_singlePacketMode = FALSE;
    p->status->mp_fixFreqMode = FALSE;

    /* sendable / receivable sizes */
    p->status->maxSendSize = 0;
    p->status->maxReceiveSize = 0;

    /* port sequence numbers */
    /* nioufw: the firmware fills 0x200 bytes (twice the array, spilling into sendQueueData) */
    MI_CpuFill16(p->status->portSeqNo, 0x0001, sizeof(p->status->portSeqNo) * 2);

    OS_CreateAlarm(&(p->status->mp_ackAlarm));
    OS_InitMutex(&(p->status->sendQueueMutex));
    WMSP_InitVAlarm();
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
