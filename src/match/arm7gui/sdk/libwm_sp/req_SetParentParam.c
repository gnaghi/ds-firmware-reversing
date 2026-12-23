/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_SetParentParam.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_SetParentParam.c,v $
  Revision 1.13  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.12  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.11  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.10  2004/10/04 02:06:55  terui
  CpuCopyのアラインを調整

  Revision 1.9  2004/10/01 03:57:56  terui
  DMAコピーをCPUコピーに変更。

  Revision 1.8  2004/08/19 02:45:04  terui
  通信チャンネル確認後、異常な場合はシーケンスを中断するよう修正。

  Revision 1.7  2004/08/18 08:13:54  terui
  チャンネルチェックをallowedChannelからenableChannelに緩和。

  Revision 1.6  2004/08/18 06:21:46  terui
  使用許可チャンネルによるパラメータチェックを追加。

  Revision 1.5  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.4  2004/07/20 00:59:36  terui
  最大接続子機台数をWLに設定する機能を追加

  Revision 1.3  2004/07/09 12:58:10  terui
  コード各所を微修正

  Revision 1.2  2004/07/09 08:10:33  miya
  ｗｍｓｐ統一規格変更による変更

  Revision 1.1  2004/07/09 02:41:13  miya
  WM7改造開始に伴う追加

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_SetParentParam

  Description:  親機パラメータの設定

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_SetParentParam(OSMessage msg)
{
    u32    *reqBuf = (u32 *)msg;
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;
    u32     wlBuf[128];
    WMCallback *cb;
    WMParentParam *param;
    WlCmdCfm *pConfirm;

    // 親機パラメータ設定を開始
    param = (WMParentParam *)(reqBuf[1]);

    // CPUでパラメータをコピー
    MI_DmaCopy16(WMSP_GetSystemWork()->dmaNo, (void *)param, (void *)&(p->status->pparam), WM_PARENT_PARAM_SIZE);

    // 接続チャンネルが使用可能チャンネルに含まれるかをチェック
    {
        u16     parentChannel;

        parentChannel = p->status->pparam.channel;
        if (!((0x0001 << parentChannel) & p->status->enableChannel))
        {
            cb = WMSP_GetBuffer4Callback2Wm9();
            cb->apiid = WM_APIID_SET_P_PARAM;
            cb->errcode = WM_ERRCODE_INVALID_PARAM;
            WMSP_ReturnResult2Wm9(cb);
            return;
        }
    }

    // 最大接続可能子機台数を設定
    pConfirm = (WlCmdCfm *)WMSP_WL_ParamSetMaxConnectableChild((u16 *)wlBuf,
                                                               p->status->pparam.maxEntry);
    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        WmspError(WL_CMDCODE_PARAM_SET_MAXCONN, pConfirm->resultCode);
        return;
    }

    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_SET_P_PARAM;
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
    cb->apiid = WM_APIID_SET_P_PARAM;
    cb->errcode = WM_ERRCODE_FAILED;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
