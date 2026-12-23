/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_InitWirelessCounter.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_InitWirelessCounter.c,v $
  Revision 1.4  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.3  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.2  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.1  2004/08/04 06:18:34  ooe
  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_InitWirelessCounter

  Description:  WirelessCounterを初期化する。

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_InitWirelessCounter(OSMessage msg)
{

#pragma unused( msg )

    WMStatus *status = WMSP_GetStatusStructure();       /* unused in the firmware WM too */
    u32     wlBuf[128];
    WMCallback *cb;
    WlCmdCfm *pConfirm;

    pConfirm = (WlCmdCfm *)WMSP_WL_DevSetInitializeWirelessCounter((u16 *)wlBuf);
    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        // コマンドに失敗
        WmspError(WL_CMDCODE_DEV_INIT_INFO, pConfirm->resultCode);
        return;
    }

    // 正常終了
    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_INIT_W_COUNTER;
    cb->errcode = WM_ERRCODE_SUCCESS;
    WMSP_ReturnResult2Wm9((void *)cb);
    return;
}

/*---------------------------------------------------------------------------*
  Name:         WmspError

  Description:  WL操作関数に失敗した場合にWM9にエラーを返す。

  Arguments:    wlCommand - 失敗したWL操作関数ID。
                wlResult  - 失敗した時の Result Sts Code。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult)
{
    WMCallback *cb;

    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_INIT_W_COUNTER;
    cb->errcode = WM_ERRCODE_FAILED;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
