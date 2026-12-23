/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_End.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_End.c,v $
  Revision 1.12  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.11  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.10  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.9  2004/09/09 01:49:40  terui
  共通処理を関数化して別ファイルへ切り出し。

  Revision 1.8  2004/08/24 05:33:55  ooe
  LEDの点滅処理を追加。

  Revision 1.7  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.6  2004/07/20 01:09:14  terui
  small fix

  Revision 1.5  2004/07/13 01:47:16  terui
  リクエストバッファの実体を4バイトアライン

  Revision 1.4  2004/07/10 00:56:40  terui
  small fix

  Revision 1.3  2004/07/09 12:34:40  terui
  コード各所を微修正

  Revision 1.2  2004/07/09 07:53:17  miya
  ｗｍｓｐ統一規格変更による変更

  Revision 1.1  2004/07/09 04:50:31  miya
  WM7改造開始に伴う追加

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"

/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_End

  Description:  無線ドライバ終了

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_End(OSMessage msg)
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
        cb->apiid = WM_APIID_END;
        cb->errcode = WM_ERRCODE_ILLEGAL_STATE;
        WMSP_ReturnResult2Wm9((void *)cb);
        return;
    }

    // WLへデバイスシャットダウン( 0301h )コマンドを発行
    pConfirm = (WlCmdCfm *)WMSP_WL_DevShutdown((u16 *)wlBuf);

    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        // コマンドに失敗
        WmspError(WL_CMDCODE_DEV_SHUTDOWN, pConfirm->resultCode);
        return;
    }

    // ステート更新
    p->status->state = WM_STATE_STOP;

    // LED点滅停止(点灯に戻す)
    PM_SetLEDPattern(WMSP_LED_BLINK_DISABLE);

    // ステート更新
    p->status->state = WM_STATE_READY;

    // 正常終了
    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_END;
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
    cb->apiid = WM_APIID_END;
    cb->errcode = WM_ERRCODE_FAILED;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
