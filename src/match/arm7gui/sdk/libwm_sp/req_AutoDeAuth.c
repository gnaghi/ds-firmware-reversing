/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_AutoDeAuth.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_AutoDeAuth.c,v $
  Revision 1.5  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.4  2005/04/04 12:35:08  terui
  明示的なDeAuthenticateの失敗をリトライするための改造

  Revision 1.3  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.2  2004/10/04 02:07:09  terui
  CpuCopyのアラインを調整

  Revision 1.1  2004/08/19 02:35:04  terui
  Initial upload.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include        "wmsp_private.h"

/*---------------------------------------------------------------------------*
  Name:         WMSP_AutoDeAuth

  Description:  エントリー不可の場合に、自動的に切断する。

  Arguments:    msg : 子機接続時のindicateから受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_AutoDeAuth(OSMessage msg)
{
    u32     wlBuf[128];
    u32    *arg = (u32 *)msg;
    u16     wMac[3];
    WlCmdCfm *pConfirm;

    MI_CpuCopy8(&arg[1], wMac, 6);
    pConfirm = (WlCmdCfm *)WMSP_WL_MlmeDeAuthenticate((u16 *)wlBuf, wMac, WL_CMDLABEL_RSN_NO_ENTRY);

    {
        WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = WM_APIID_AUTO_DEAUTH;
        if (pConfirm->resultCode == WL_CMDRES_SUCCESS)
        {
            cb->errcode = WM_ERRCODE_SUCCESS;
        }
        else
        {
            cb->errcode = WM_ERRCODE_FAILED;
            cb->wlCmdID = WL_CMDCODE_MLME_DEAUTH;
            cb->wlResult = pConfirm->resultCode;
        }
        WMSP_ReturnResult2Wm9(cb);
    }
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
