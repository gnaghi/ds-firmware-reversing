/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_SetBeaconTxRxInd.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_SetBeaconTxRxInd.c,v $
  Revision 1.10  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.9  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.8  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.7  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.6  2004/07/13 01:47:16  terui
  リクエストバッファの実体を4バイトアライン

  Revision 1.5  2004/07/11 11:37:17  ooe
  small fix

  Revision 1.4  2004/07/11 06:39:42  miya
  small fix.

  Revision 1.3  2004/07/11 06:02:13  miya
  small fix.

  Revision 1.2  2004/07/11 05:58:43  miya
  small fix.

  Revision 1.1  2004/07/11 05:45:40  miya
  WMSP_SetBeaconTxRxInd追加

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include        "wmsp_private.h"



/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_SetBeaconTxRxInd

  Description:  

  Arguments:    msg : WM9からFIFO経由で受信したデータ。
                      not used

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_SetBeaconTxRxInd(OSMessage msg)
{
#pragma unused( msg )

    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;    /* unused in the firmware WM too */
    u32     wlBuf[128];
    u16    *buf = (u16 *)wlBuf;
//    u16               buf[ 256 ];
    WlParamSetCfm *pConfirm;
    WMCallback *cb;
    u32    *reqBuf = (u32 *)msg;

    pConfirm = WMSP_WL_ParamSetBeaconSendRecvInd(buf, (u16)reqBuf[1]);

    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        // コマンドに失敗
        WmspError(WL_CMDCODE_PARAM_SET_BCNTXRX_IND, pConfirm->resultCode);
        return;
    }

    // 正常終了
    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_SET_BEACON_IND;        // APIID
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
    cb->apiid = WM_APIID_SET_BEACON_IND;
    cb->errcode = WM_ERRCODE_FAILED;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9((void *)cb);
}


/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
