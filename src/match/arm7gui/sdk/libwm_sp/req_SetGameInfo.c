/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_SetGameInfo.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_SetGameInfo.c,v $
  Revision 1.13  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.12  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.11  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.10  2004/10/04 13:40:24  terui
  ゲームグループIDをu32型に統一。

  Revision 1.9  2004/08/19 15:24:55  miya
  modified SetGameInfo function.

  Revision 1.8  2004/08/02 06:30:19  terui
  WMstatus -> WMStatusに統一

  Revision 1.7  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.6  2004/07/28 04:21:00  miya
  add functions about ggid & tgid

  Revision 1.5  2004/07/20 01:01:56  terui
  ユーザーGameInfoのみを更新できるような仕様に変更。
  接続完了後に制御フラグ等を含む親機情報を自由に書き換えられると非常に困るため。

  Revision 1.4  2004/07/13 01:47:16  terui
  リクエストバッファの実体を4バイトアライン

  Revision 1.3  2004/07/12 09:05:12  terui
  コンパイル時に警告が出ていた部分を修正

  Revision 1.2  2004/07/10 10:15:07  terui
  small fix

  Revision 1.1  2004/07/10 04:48:26  yada
  renewal.  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include        "wmsp_private.h"

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetGameInfo

  Description:

  Arguments:    msg : WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_SetGameInfo(OSMessage msg)
{
    u32    *buf = (u32 *)msg;
    WMStatus *status = WMSP_GetStatusStructure();
    u8      attribute;
    u16     length;
    u32     wlBuf[128];
    WlParamSetCfm *wlResult;

    status->pparam.userGameInfo = (u16 *)(buf[1]);
    status->pparam.userGameInfoLength = (u16)(buf[2]);
    status->pparam.ggid[0] = (u16)(buf[3]);
    status->pparam.ggid[1] = (u16)(buf[4]);
    status->pparam.tgid = (u16)(buf[5]);
    attribute = (u8)(buf[6]);
    status->pparam.entryFlag = (u16)((attribute & WM_ATTR_FLAG_ENTRY) ? 1 : 0);
    status->pparam.multiBootFlag = (u16)((attribute & WM_ATTR_FLAG_MB) ? 1 : 0);
    status->pparam.KS_Flag = (u16)((attribute & WM_ATTR_FLAG_KS) ? 1 : 0);
    status->pparam.CS_Flag = (u16)((attribute & WM_ATTR_FLAG_CS) ? 1 : 0);

    {
        WMGameInfo GameInfo;

        WMSP_CopyParentParam(&GameInfo, &(status->pparam));
        length = (u16)(WM_SIZE_SYSTEM_GAMEINFO + status->pparam.userGameInfoLength);
        wlResult = WMSP_WL_ParamSetGameInfo((u16 *)wlBuf, length, (u16 *)(&GameInfo));
    }

    {
        WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = WM_APIID_SET_GAMEINFO;
        cb->errcode = (wlResult->resultCode == WL_CMDRES_SUCCESS) ?
            WM_ERRCODE_SUCCESS : WM_ERRCODE_FAILED;
        if (wlResult->resultCode != WL_CMDRES_SUCCESS)
        {
            cb->wlCmdID = WL_CMDCODE_PARAM_SET_GAME_INFO;
            cb->wlResult = wlResult->resultCode;
        }
        WMSP_ReturnResult2Wm9((void *)cb);
    }
}
