/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_EndMP.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_EndMP.c,v $
  Revision 1.20  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.19  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.18  2005/11/25 02:33:43  seiki_masashi
  VAlarm 構造体の参照場所を wmsp_valarm.c にまとめる変更
  VAlarm 構造体の定義場所を WMSPWork 構造体内に移動

  Revision 1.17  2005/07/30 13:04:29  seiki_masashi
  MP 状態と Null 応答を返すかどうかの状態が同期するように変更

  Revision 1.16  2005/03/04 04:45:13  seiki_masashi
  状態チェックを強化

  Revision 1.15  2005/02/28 23:58:42  seiki_masashi
  CleanSendQueue をする前に mp_flag で初期化済みなのを確認するように変更

  Revision 1.14  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.13  2005/02/16 00:38:11  seiki_masashi
  #if WM_CLEAN_SEND_QUEUE を #ifdef に変更

  Revision 1.12  2005/02/16 00:30:38  seiki_masashi
  WMSP_CleanSendQueue の位置を変更

  Revision 1.11  2005/01/21 05:00:45  terui
  MP関連停止処理を排他的に行うように修正。

  Revision 1.10  2004/10/15 08:31:00  yasu
  Cancel VALARM for EndMP

  Revision 1.9  2004/09/29 10:07:24  terui
  無線関連スレッドの優先度を高低２段階に変更可能にする仕様への対応。

  Revision 1.8  2004/09/28 01:28:53  seiki_masashi
  CleanSendQueue を一時的に無効に変更

  Revision 1.7  2004/09/25 15:03:54  seiki_masashi
  WMSP_CleanSendQueue の追加

  Revision 1.6  2004/09/17 06:32:33  seiki_masashi
  WM_EndMP 時に WL のレベルでも送信バッファをクリアするように変更

  Revision 1.5  2004/08/02 06:30:19  terui
  WMstatus -> WMStatusに統一

  Revision 1.4  2004/07/20 01:07:22  terui
  コメント整理

  Revision 1.3  2004/07/14 07:43:15  seiki_masashi
  status->state: WM_STATE_MP_* -> WM__STATE_*

  Revision 1.2  2004/07/10 10:15:24  terui
  small fix

  Revision 1.1  2004/07/10 04:48:26  yada
  renewal.  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include        "wmsp_private.h"

/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         WMSP_EndMP

  Description:  MP接続を終了する

  Arguments:    msg : WM9からFIFO経由で受信したデータ。
                      not used

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_EndMP(OSMessage msg)
{
#pragma unused( msg )
    WMStatus *status = WMSP_GetStatusStructure();

    status->mp_flag = FALSE;
    if (status->state == WM_STATE_MP_CHILD)
    {
        status->state = WM_STATE_CHILD;
    }
    else if (status->state == WM_STATE_MP_PARENT)
    {
        status->state = WM_STATE_PARENT;
    }

    {
        WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = WM_APIID_END_MP;
        cb->errcode = WM_ERRCODE_SUCCESS;
        WMSP_ReturnResult2Wm9((void *)cb);
    }
}

/*---------------------------------------------------------------------------*
  Name:         WmspError

  Description:  WL操作関数に失敗した場合にWM9にエラーを返す。

  Arguments:    wlCommand - 失敗したWL操作関数ID。
                wlResult  - 失敗した時の Result Sts Code。

  Returns:      None.
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
    End of file
 *---------------------------------------------------------------------------*/
