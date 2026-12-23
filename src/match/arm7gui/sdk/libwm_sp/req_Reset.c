/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_Reset.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_Reset.c,v $
  Revision 1.34  2006/08/17 11:24:32  kitase_hirotake
  送受信可能バイト数のリセット処理の追加

  Revision 1.33  2006/08/17 10:58:30  kitase_hirotake
  IDLE 状態になった際に、WMStatus.wep_flag を FALSE にするよう変更

  Revision 1.32  2006/07/24 05:47:40  seiki_masashi
  終了処理中は新規の接続を禁止するように変更

  Revision 1.31  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.30  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.29  2005/11/25 02:33:43  seiki_masashi
  VAlarm 構造体の参照場所を wmsp_valarm.c にまとめる変更
  VAlarm 構造体の定義場所を WMSPWork 構造体内に移動

  Revision 1.28  2005/10/28 11:10:01  seiki_masashi
  WM_STATECODE_DISCONNECTED_FROM_MYSELF の実装

  Revision 1.27  2005/04/04 12:35:08  terui
  明示的なDeAuthenticateの失敗をリトライするための改造

  Revision 1.26  2005/03/30 02:51:46  ooe
  LONGプリアンブルになっていた場合は、SHORTに戻しておく処理を追加。

  Revision 1.25  2005/03/03 14:53:59  seiki_masashi
  通信切断時のフラグ処理をきちんと行うように修正

  Revision 1.24  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.23  2005/02/16 00:38:11  seiki_masashi
  #if WM_CLEAN_SEND_QUEUE を #ifdef に変更

  Revision 1.22  2005/02/16 00:31:08  seiki_masashi
  WMSP_CleanSendQueue を追加

  Revision 1.21  2005/02/07 07:58:20  terui
  ビーコン関連indicateフラグもリセットするように機能追加。

  Revision 1.20  2005/01/21 05:02:09  terui
  MP関連停止処理を排他的に行うように修正。

  Revision 1.19  2004/11/08 09:23:23  terui
  リセット時の処理を一部改造。

  Revision 1.18  2004/11/05 05:37:06  terui
  リセット処理の途中で失敗した時の為に、途中にCLASS1状態に遷移するように修正。

  Revision 1.17  2004/11/01 02:48:01  terui
  MP通信駆動用VAlarmを明示的に停止するように修正。

  Revision 1.16  2004/10/05 00:32:46  ooe
  WMSP_CopyMacAddressSwapを削除。

  Revision 1.15  2004/09/29 10:07:24  terui
  無線関連スレッドの優先度を高低２段階に変更可能にする仕様への対応。

  Revision 1.14  2004/08/24 10:53:47  ooe
  small fix

  Revision 1.13  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.12  2004/07/26 05:54:54  terui
  切断時にDeAuthenticateを行うように暫定対策を解除

  Revision 1.11  2004/07/22 12:46:20  ooe
  OS_Printfを削除

  Revision 1.10  2004/07/22 07:06:19  terui
  CLASS1のときにDeAuthコマンドを発行しないように修正。
  (現状は暫定対策のため、CLASS2/3時にDeAuthコマンドを実行しないようにしている。)

  Revision 1.9  2004/07/22 06:19:34  ooe
  WL_STA_CLASS1のときもResetコマンドを発行するように修正

  Revision 1.8  2004/07/20 01:04:14  terui
  DeAuthenticateを行うとWLから帰ってこない件に対する暫定対策

  Revision 1.7  2004/07/13 01:47:16  terui
  リクエストバッファの実体を4バイトアライン

  Revision 1.6  2004/07/10 04:20:21  terui
  TestMode時にテスト送信を停止する機能を追加

  Revision 1.5  2004/07/10 00:56:40  terui
  small fix

  Revision 1.4  2004/07/10 00:37:50  terui
  関数名が間違っていたので修正

  Revision 1.3  2004/07/09 12:17:15  terui
  コード各所を整理。

  Revision 1.2  2004/07/09 11:59:04  miya
  バグ直し

  Revision 1.1  2004/07/09 08:04:21  miya
  ｗｍｓｐ統一規格変更による変更

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_Reset

  Description:  ワイヤレスマネージャを再初期化

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_Reset(OSMessage msg)
{
#pragma unused( msg )
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;
    u32     wlBuf[128];
    u16    *buf = (u16 *)wlBuf;
    WMCallback *cb;
    WlCmdCfm *pConfirm;
    u16     station;
    u16     mode;

    p->status->mp_flag = FALSE;
    p->status->ks_flag = FALSE;
    p->status->dcf_flag = FALSE;

    /* get the state of the wireless hardware */
    pConfirm = (WlCmdCfm *)WMSP_WL_DevGetStationState(buf);
    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        WmspError(WL_CMDCODE_DEV_GET_STATE, pConfirm->resultCode);
        return;
    }
    station = pConfirm->buf[0];

    pConfirm = (WlCmdCfm *)WMSP_WL_ParamGetMode(buf);
    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        /* the firmware WM reports the station state command here */
        WmspError(WL_CMDCODE_DEV_GET_STATE, pConfirm->resultCode);
        return;
    }
    mode = pConfirm->buf[0];

    switch (station)
    {
    case WL_STA_CLASS3:
    case WL_STA_CLASS2:
        if ((mode == WL_CMDLABEL_MODE_CHILD) || (mode == WL_CMDLABEL_MODE_HOTSPOT))
        {
            u16     wMac[WM_SIZE_MACADDR / sizeof(u16)];

            WMSP_CopyMacAddressSwap(wMac, (u16 *)p->status->parentMacAddress);
            (void)WMSP_WL_MlmeDeAuthenticate(buf, wMac, WL_CMDLABEL_RSN_DEAUTH_LEAVING);
        }
    case WL_STA_CLASS1:
        pConfirm = (WlCmdCfm *)WMSP_WL_MlmeReset(buf, WL_CMDLABEL_RST_MIB_CLR);
        if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            WmspError(WL_CMDCODE_MLME_RESET, pConfirm->resultCode);
            return;
        }
    case WL_STA_SHUTDOWN:
        pConfirm = (WlCmdCfm *)WMSP_WL_DevIdle(buf);
        if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            WmspError(WL_CMDCODE_DEV_IDLE, pConfirm->resultCode);
            return;
        }
    case WL_STA_IDLE:
        if (mode == WL_CMDLABEL_MODE_TEST)
        {
            pConfirm = (WlCmdCfm *)WMSP_WL_DevTestSignal(buf, WL_CMDLABEL_TEST_SIGNAL_OFF, 0,
                                                         WL_CMDLABEL_TEST_SIGNAL_2M, 1);
            if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
            {
                WmspError(WL_CMDCODE_DEV_TEST_SIGNAL, pConfirm->resultCode);
                return;
            }
        }
    }

    p->status->state = WM_STATE_IDLE;

    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_RESET;
    cb->errcode = WM_ERRCODE_SUCCESS;
    WMSP_ReturnResult2Wm9((void *)cb);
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
    cb->apiid = WM_APIID_RESET;
    cb->errcode = WM_ERRCODE_FAILED;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
