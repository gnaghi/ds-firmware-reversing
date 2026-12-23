/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_GetWirelessCounter.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_GetWirelessCounter.c,v $
  Revision 1.5  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.4  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.3  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.2  2004/08/05 11:57:35  ooe
  small fix

  Revision 1.1  2004/08/04 06:18:10  ooe
  initial release


  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_GetWirelessCounter

  Description:  Wireless NICの送受信フレーム数、送受信エラーフレーム数を取得する。

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_GetWirelessCounter(OSMessage msg)
{

#pragma unused( msg )

    WMStatus *status = WMSP_GetStatusStructure();       /* unused in the firmware WM too */
    u32     wlBuf[128];
    WMGetWirelessCounterCallback *cb;
    WlDevGetInfoCfm *pConfirm;

    pConfirm = (WlDevGetInfoCfm *)WMSP_WL_DevGetWirelessCounter((u16 *)wlBuf);
    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        // コマンドに失敗
        WmspError(WL_CMDCODE_DEV_GET_INFO, pConfirm->resultCode);
        return;
    }

    // 正常終了
    cb = (WMgetWirelessCounterCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_GET_W_COUNTER;
    cb->errcode = WM_ERRCODE_SUCCESS;
    MI_CpuCopy16(&(pConfirm->counter), &(cb->TX_Success), 180);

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
    WMgetWirelessCounterCallback *cb;

    cb = (WMgetWirelessCounterCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_GET_W_COUNTER;
    cb->errcode = WM_ERRCODE_FAILED;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
