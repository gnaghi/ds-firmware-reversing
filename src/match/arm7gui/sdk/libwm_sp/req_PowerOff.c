/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_PowerOff.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_PowerOff.c,v $
  Revision 1.4  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.3  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.2  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.1  2004/09/09 01:49:06  terui
  Initial upload.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
  Name:         WMSP_PowerOff

  Description:  無線ハードウェアをIDLE状態からSHUTDOWN状態にする。

  Arguments:    msg : WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_PowerOff(OSMessage msg)
{
#pragma unused( msg )

    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;
    u32     wlBuf[128];
    WMCallback *cb;
    WlCmdCfm *pConfirm;

    // ステートがIDLEでない場合はエラー
    if (p->status->state != WM_STATE_IDLE)
    {
        cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = WM_APIID_POWER_OFF;
        cb->errcode = WM_ERRCODE_ILLEGAL_STATE;
        WMSP_ReturnResult2Wm9((void *)cb);
        return;
    }

    // WLへデバイスシャットダウン( 0301h )コマンドを発行
    pConfirm = (WlCmdCfm *)WMSP_WL_DevShutdown((u16 *)wlBuf);

    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = WM_APIID_POWER_OFF;
        cb->errcode = WM_ERRCODE_FAILED;
        cb->wlCmdID = WL_CMDCODE_DEV_SHUTDOWN;
        cb->wlResult = pConfirm->resultCode;
        WMSP_ReturnResult2Wm9((void *)cb);
        return;
    }

    // ステート更新
    p->status->state = WM_STATE_STOP;

    // 正常終了
    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_POWER_OFF;
    cb->errcode = WM_ERRCODE_SUCCESS;
    WMSP_ReturnResult2Wm9((void *)cb);
    return;
}


/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
