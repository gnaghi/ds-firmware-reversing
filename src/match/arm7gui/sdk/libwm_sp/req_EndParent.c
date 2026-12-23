/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_EndParent.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_EndParent.c,v $
  Revision 1.29  2006/08/17 11:44:32  kitase_hirotake
  wepMode の初期化処理の追加

  Revision 1.28  2006/08/17 10:58:30  kitase_hirotake
  IDLE 状態になった際に、WMStatus.wep_flag を FALSE にするよう変更

  Revision 1.27  2006/07/24 05:43:32  seiki_masashi
  終了処理中は新規の接続を禁止するように変更

  Revision 1.26  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.25  2005/12/01 13:54:26  seiki_masashi
  ignoreSizePrecheckMode の追加
  maxFrequency の追加
  送受信サイズ関連の処理の整理

  Revision 1.24  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.23  2005/10/28 11:09:35  seiki_masashi
  WM_STATECODE_DISCONNECTED_FROM_MYSELF の実装
  切断処理の排他を強化

  Revision 1.22  2005/04/04 12:35:08  terui
  明示的なDeAuthenticateの失敗をリトライするための改造

  Revision 1.21  2005/03/04 04:45:41  seiki_masashi
  状態チェックを強化

  Revision 1.20  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.19  2005/02/16 00:30:51  seiki_masashi
  child_bitmap の操作を atomic に変更

  Revision 1.18  2005/02/08 01:48:07  terui
  Copyright を更新。

  Revision 1.17  2005/02/07 07:59:21  terui
  ビーコン関連indicateフラグをリセットするように機能追加。

  Revision 1.16  2004/11/09 02:41:04  seiki_masashi
  Null 応答によるタイムアウトを実装

  Revision 1.15  2004/10/05 00:33:11  ooe
  WMSP_CopyMacAddressSwapを削除。

  Revision 1.14  2004/09/03 04:45:37  seiki_masashi
  WMStatus.mp_readyBitmap の追加

  Revision 1.13  2004/08/20 06:49:58  terui
  接続済み子機を個別に切断してから通信終了するよう改造。

  Revision 1.12  2004/08/17 12:47:40  seiki_masashi
  status->maxReceiveSize の追加

  Revision 1.11  2004/08/12 14:17:20  seiki_masashi
  WMStatus.maxSendSize の追加

  Revision 1.10  2004/08/11 08:32:36  terui
  型変換エラーを修正。

  Revision 1.9  2004/08/11 07:50:18  terui
  EndParent時、IDLEに明示的に移行するように修正

  Revision 1.8  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.7  2004/07/20 01:06:12  terui
  small fix

  Revision 1.6  2004/07/13 01:47:16  terui
  リクエストバッファの実体を4バイトアライン

  Revision 1.5  2004/07/10 00:56:25  terui
  コード各所を微修正

  Revision 1.4  2004/07/09 11:38:33  miya
  バグ直し

  Revision 1.3  2004/07/09 11:35:21  miya
  バグ直し

  Revision 1.2  2004/07/09 07:57:10  miya
  ｗｍｓｐ統一規格変更による変更

  Revision 1.1  2004/07/09 04:05:59  miya
  WM7改造開始に伴う追加

  Revision 1.2  2004/07/09 02:26:12  miya
  バグ直し

  Revision 1.1  2004/07/09 01:11:03  miya
  WM7改造開始に伴う追加

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_EndParent

  Description:  ワイヤレスマネージャ親機としての動作を停止する。

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_EndParent(OSMessage msg)
{
#pragma unused( msg )
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;
    u32     wlBuf[128];
    WMCallback *cb;
    WlCmdCfm *pConfirm;
    u16     wMac[3];
    s32     i;

    /* deauthenticate every connected child */
    for (i = 1; i < (WM_NUM_MAX_CHILD + 1); i++)
    {
        if (p->status->child_bitmap & (0x0001 << i))
        {
            WMSP_CopyMacAddressSwap(wMac, (u16 *)(p->status->childMacAddress[i - 1]));
            (void)WMSP_WL_MlmeDeAuthenticate((u16 *)wlBuf, wMac, WL_CMDLABEL_RSN_DEAUTH_LEAVING);
            p->status->child_bitmap &= ~(0x0001 << i);
            p->status->mp_readyBitmap &= ~(0x0001 << i);
        }
    }

    pConfirm = (WlCmdCfm *)WMSP_WL_MlmeReset((u16 *)wlBuf, WL_CMDLABEL_RST_MIB_CLR);
    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        WmspError(WL_CMDCODE_MLME_RESET, pConfirm->resultCode);
        return;
    }

    pConfirm = (WlCmdCfm *)WMSP_WL_DevIdle((u16 *)wlBuf);
    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        WmspError(WL_CMDCODE_DEV_IDLE, pConfirm->resultCode);
        return;
    }

    p->status->state = WM_STATE_IDLE;
    p->status->maxSendSize = 0;
    p->status->maxReceiveSize = 0;

    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_END_PARENT;
    cb->errcode = WM_ERRCODE_SUCCESS;
    WMSP_ReturnResult2Wm9((void *)cb);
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
    WMCallback *cb;

    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_END_PARENT;
    cb->errcode = WM_ERRCODE_FAILED;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
