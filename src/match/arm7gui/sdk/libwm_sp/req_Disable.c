/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_Disable.c

  Copyright 2003-2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_Disable.c,v $
  Revision 1.3  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.2  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.1  2004/09/09 01:49:06  terui
  Initial upload.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"

/*---------------------------------------------------------------------------*
  Name:         WMSP_Disable

  Description:  無線ハードウェアを使用禁止状態にする。
                但しこれは建前で、実際にはLEDの点滅を停止するのみ。

  Arguments:    msg : WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_Disable(OSMessage msg)
{
#pragma unused( msg )

    WMCallback *cb;
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    // ステートがSTOPでない場合はエラー
    if (p->status->state != WM_STATE_STOP)
    {
        cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = WM_APIID_DISABLE;
        cb->errcode = WM_ERRCODE_ILLEGAL_STATE;
        WMSP_ReturnResult2Wm9((void *)cb);
        return;
    }

    // LED点滅停止(点灯に戻す)
    PM_SetLEDPattern(WMSP_LED_BLINK_DISABLE);

    // ステート更新
    p->status->state = WM_STATE_READY;

    // 正常終了
    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_DISABLE;
    cb->errcode = WM_ERRCODE_SUCCESS;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
