/* nioufw: older WM of the firmware (NITRO SDK 2.0RC3 era), see wmsp_private.h */
#define NIOUFW_WM_OLD
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_SetEntry.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_SetEntry.c,v $
  Revision 1.4  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.3  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.2  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.1  2004/08/19 02:35:04  terui
  Initial upload.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include        "wmsp_private.h"

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetEntry

  Description:  エントリー受け付け可否を変更する。

  Arguments:    msg : WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_SetEntry(OSMessage msg)
{
    u32    *buf = (u32 *)msg;
    WMStatus *status = WMSP_GetStatusStructure();
    WlParamSetCfm *wlResult;
    u32     wlBuf[128];

    // エントリー受付フラグをコピー
    status->pparam.entryFlag = (u16)(buf[1]);

    // ゲーム情報を改めてWLに通知
    {
        WMGameInfo GameInfo ATTRIBUTE_ALIGN(32);
        u16     length;

        WMSP_CopyParentParam(&GameInfo, &(status->pparam));
        length = (u16)(WM_SIZE_SYSTEM_GAMEINFO + status->pparam.userGameInfoLength);
        wlResult = WMSP_WL_ParamSetGameInfo((u16 *)wlBuf, length, (u16 *)(&GameInfo));
    }

    // ARM9に応答
    {
        WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();

        cb->apiid = WM_APIID_SET_ENTRY;
        if (wlResult->resultCode == WL_CMDRES_SUCCESS)
        {
            cb->errcode = WM_ERRCODE_SUCCESS;
        }
        else
        {
            cb->errcode = WM_ERRCODE_FAILED;
            cb->wlCmdID = WL_CMDCODE_PARAM_SET_GAME_INFO;
            cb->wlResult = wlResult->resultCode;
        }
        WMSP_ReturnResult2Wm9(cb);
    }
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
