/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_EndScan.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_EndScan.c,v $
  Revision 1.13  2006/08/17 11:44:01  kitase_hirotake
  undo

  Revision 1.12  2006/08/17 10:58:30  kitase_hirotake
  IDLE 状態になった際に、WMStatus.wep_flag を FALSE にするよう変更

  Revision 1.11  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.10  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.9  2005/11/01 08:49:38  seiki_masashi
  SDK_ASSERT_ON_COMPILE の定義をヘッダファイルに移動

  Revision 1.8  2005/03/30 02:51:58  ooe
  LONGプリアンブルになっていた場合は、SHORTに戻しておく処理を追加。

  Revision 1.7  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.6  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.5  2004/07/20 01:05:44  terui
  scan_continueフラグ廃止に伴う変更

  Revision 1.4  2004/07/13 01:47:16  terui
  リクエストバッファの実体を4バイトアライン

  Revision 1.3  2004/07/10 09:22:24  terui
  small fix

  Revision 1.2  2004/07/10 06:32:44  terui
  関数名を修正

  Revision 1.1  2004/07/10 05:32:13  yosizaki
  (none)

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_EndScan

  Description:  スキャン停止コマンドの処理

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_EndScan(OSMessage msg)
{
#pragma unused( msg )
    u32     wlBuf[128];
    u16    *buf = (u16 *)wlBuf;
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    if (p->status->state != WM_STATE_SCAN)
    {
        WMCallback *callback = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        callback->apiid = WM_APIID_END_SCAN;
        callback->errcode = WM_ERRCODE_ILLEGAL_STATE;
        WMSP_ReturnResult2Wm9(callback);
        return;
    }

    {
        WlDevIdleCfm *p_confirm = WMSP_WL_DevIdle(buf);
        if (p_confirm->resultCode != WL_CMDRES_SUCCESS)
        {
            WmspError(WL_CMDCODE_DEV_IDLE, p_confirm->resultCode);
            return;
        }
    }

    p->status->state = WM_STATE_IDLE;

    {
        WMCallback *callback = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        callback->apiid = WM_APIID_END_SCAN;
        callback->errcode = WM_ERRCODE_SUCCESS;
        WMSP_ReturnResult2Wm9(callback);
    }
}


/*---------------------------------------------------------------------------*
  Name:         WmspError

  Description:  WL操作関数に失敗した場合にWM9にエラーを返す。

  Arguments:    wlCommand - 失敗したWL操作関数ID
                wlResult  - 失敗した時の Result Sts Code 。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult)
{
    WMCallback *callback = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    callback->apiid = WM_APIID_END_SCAN;
    callback->errcode = WM_ERRCODE_FAILED;
    callback->wlCmdID = wlCommand;
    callback->wlResult = wlResult;
    WMSP_ReturnResult2Wm9(callback);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
