/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */

/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_SetLifeTime.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_SetLifeTime.c,v $
  Revision 1.8  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.7  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.6  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.5  2004/11/09 02:41:19  seiki_masashi
  small fix

  Revision 1.4  2004/11/09 00:01:58  seiki_masashi
  Null 応答によるタイムアウトを実装

  Revision 1.3  2004/09/20 10:26:07  ooe
  small fix

  Revision 1.2  2004/08/02 06:30:19  terui
  WMstatus -> WMStatusに統一

  Revision 1.1  2004/07/29 04:21:09  miya
  add SetLifeTime function

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_SetLifeTime

  Description:  ライフタイムの設定

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_SetLifeTime(OSMessage msg)
{
    u32    *buf = (u32 *)msg;
    u32     wlBuf[128];
    WMSPWork *sys = WMSP_GetSystemWork();
    WlParamSetCfm *pConfirm;

    pConfirm = WMSP_WL_ParamSetLifeTime((u16 *)wlBuf, (u16)(buf[1]), (u16)(buf[2]), (u16)(buf[3]));
    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        WmspError(WL_CMDCODE_PARAM_SET_LIFETIME, pConfirm->resultCode);
        return;
    }

    {
        WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = WM_APIID_SET_LIFETIME;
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
static void WmspError(u16 wlCommand, u16 wlResult)
{
    WMCallback *cb;

    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_SET_P_PARAM;  /* sic: the firmware WM reports the SetParentParameter API */
    cb->errcode = WM_ERRCODE_FAILED;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
