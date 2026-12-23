/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_Disconnect.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_Disconnect.c,v $
  Revision 1.44  2006/08/17 11:45:00  kitase_hirotake
  wepMode の初期化処理の追加

  Revision 1.43  2006/08/17 10:58:30  kitase_hirotake
  IDLE 状態になった際に、WMStatus.wep_flag を FALSE にするよう変更

  Revision 1.42  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.41  2005/12/01 15:05:14  seiki_masashi
  WMPortSend/RecvCallback 構造体に maxSend/RecvDataSize フィールドを追加

  Revision 1.40  2005/12/01 13:54:26  seiki_masashi
  ignoreSizePrecheckMode の追加
  maxFrequency の追加
  送受信サイズ関連の処理の整理

  Revision 1.39  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.38  2005/11/25 02:33:43  seiki_masashi
  VAlarm 構造体の参照場所を wmsp_valarm.c にまとめる変更
  VAlarm 構造体の定義場所を WMSPWork 構造体内に移動

  Revision 1.37  2005/10/28 11:57:24  seiki_masashi
  small fix

  Revision 1.36  2005/10/28 11:08:55  seiki_masashi
  WM_STATECODE_DISCONNECTED_FROM_MYSELF の実装
  子機側の切断処理の排他を強化

  Revision 1.35  2005/07/21 10:20:06  terui
  子機が親機に DeAuth を発行する際のエラーハンドリングを修正。

  Revision 1.34  2005/07/12 08:39:16  terui
  タイムアウトのタイミング次第では、子機から切断された場合の処理が２重に実行されてしまう現象への対策

  Revision 1.33  2005/04/04 12:35:08  terui
  明示的なDeAuthenticateの失敗をリトライするための改造

  Revision 1.32  2005/03/29 02:40:07  seiki_masashi
  DeAuth に失敗しても処理を継続するように修正

  Revision 1.31  2005/03/03 14:48:24  seiki_masashi
  通信切断時のフラグ処理をきちんと行うように修正

  Revision 1.30  2005/02/28 23:58:42  seiki_masashi
  CleanSendQueue をする前に mp_flag で初期化済みなのを確認するように変更

  Revision 1.29  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.28  2005/02/24 14:26:28  seiki_masashi
  AutoDisconnect 時に要因別に reason を変えるように変更

  Revision 1.27  2005/02/16 00:38:11  seiki_masashi
  #if WM_CLEAN_SEND_QUEUE を #ifdef に変更

  Revision 1.26  2005/02/16 00:29:57  seiki_masashi
  child_bitmap の操作を atomic に変更
  WMSP_CleanSendQueue の位置を変更

  Revision 1.25  2005/02/07 08:00:42  terui
  ビーコン関連indicateフラグをリセットするように機能追加。

  Revision 1.24  2005/01/21 05:09:51  terui
  MP関連停止処理を排他的に行うように修正。

  Revision 1.23  2004/11/19 11:27:18  terui
  indicateからWMSP_DisconnectCoreが呼び出された場合のエラー処理を変更。

  Revision 1.22  2004/11/09 02:39:40  seiki_masashi
  Null 応答によるタイムアウトを実装

  Revision 1.21  2004/11/05 05:41:14  terui
  子機が通信切断する際、念のためVAlarmを明示的に停止(動いていたら)するよう変更。

  Revision 1.20  2004/10/26 01:39:19  terui
  エラー処理の修正。

  Revision 1.19  2004/10/26 00:52:19  terui
  切断要求及び結果のAIDビットマップをコールバックに付加するように改造。

  Revision 1.18  2004/10/05 09:45:28  terui
  MACアドレスをu8型の配列に統一。

  Revision 1.17  2004/10/05 00:33:30  ooe
  WMSP_CopyMacAddressSwapを削除。

  Revision 1.16  2004/10/03 07:45:07  ooe
  ipl_branchとマージ。 切断時のreasonコードを変更。

  Revision 1.15  2004/09/29 10:07:24  terui
  無線関連スレッドの優先度を高低２段階に変更可能にする仕様への対応。

  Revision 1.14  2004/09/28 05:28:15  ooe
  AutoDisconnect仕様変更に対応

  Revision 1.13.4.1  2004/09/28 03:02:19  ooe
  実際の処理を、WMSP_DisconnectCoreで行なうように変更。

  Revision 1.13  2004/09/03 04:45:37  seiki_masashi
  WMStatus.mp_readyBitmap の追加

  Revision 1.12  2004/08/20 06:49:10  terui
  親機の場合に複数子機を一括切断できるように改造。

  Revision 1.11  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.10  2004/07/27 00:08:22  terui
  切断完了時にフラグ群をリセットするよう変更

  Revision 1.9  2004/07/26 05:54:54  terui
  切断時にDeAuthenticateを行うように暫定対策を解除

  Revision 1.8  2004/07/20 01:11:06  terui
  切断処理を親機と子機とで完全に切り分け。
  子機の切断時、DeAuthenticateするとWLから帰ってこない件への暫定対策。

  Revision 1.7  2004/07/13 01:47:16  terui
  リクエストバッファの実体を4バイトアライン

  Revision 1.6  2004/07/10 09:35:44  terui
  small fix

  Revision 1.5  2004/07/10 08:56:22  yosizaki
  fix argument pointer bug. (msg->ptr to msg)

  Revision 1.4  2004/07/10 06:31:26  terui
  関数名を修正

  Revision 1.3  2004/07/10 01:58:11  yosizaki
  bug fix (WM7_SendCmdToWM9 -> WMSP_ReturnResult2Wm9).

  Revision 1.2  2004/07/09 13:10:37  yosizaki
  fix around WMSP_GetBuffer4Callback2Wm9()

  Revision 1.1  2004/07/09 11:25:59  yosizaki
  (none)

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/* 親 / 子の判定 */
static inline BOOL WMSPi_IsChild(u32 stat)
{
    return (stat == WM_STATE_MP_CHILD) || (stat == WM_STATE_CHILD);
}

static inline BOOL WMSPi_IsParent(u32 stat)
{
    return (stat == WM_STATE_MP_PARENT) || (stat == WM_STATE_PARENT);
}


/*---------------------------------------------------------------------------*
  Name:         WMSP_Disconnect

  Description:  切断コマンドの処理

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_Disconnect(OSMessage msg)
{
    if (WMSP_DisconnectCore(msg, FALSE) == TRUE)
    {
        WMCallback *callback = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        callback->apiid = WM_APIID_DISCONNECT;
        callback->errcode = WM_ERRCODE_SUCCESS;
        WMSP_ReturnResult2Wm9(callback);
    }
    else
    {
        WMCallback *callback = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        callback->apiid = WM_APIID_DISCONNECT;
        callback->errcode = WM_ERRCODE_FAILED;
        WMSP_ReturnResult2Wm9(callback);
    }
}


/*---------------------------------------------------------------------------*
  Name:         WMSP_DisconnectCore

  Description:  切断処理のコア部分。WMSP_Disconnect及びWMSP_AutoDisconnectから
                呼ばれる。

  Arguments:    args        : 切断相手のビットマップ
                indicateFlag: 切断完了をIndicateするかどうか 
                disconnected: 切断された機器のAIDビットマップを格納

  Returns:      BOOL    -   処理正否を返す。
 *---------------------------------------------------------------------------*/
BOOL WMSP_DisconnectCore(u32 *args, BOOL indicateFlag)
{
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;
    u16     targetBitmap = (u16)args[1];
    u32     wlBuf[128];
    u16    *buf = (u16 *)wlBuf;
    WlCmdCfm *pConfirm;

    /* check the state */
    if ((p->status->state != WM_STATE_MP_PARENT) && (p->status->state != WM_STATE_PARENT))
    {
        if ((p->status->state == WM_STATE_MP_CHILD) || (p->status->state == WM_STATE_CHILD))
        {
            if (p->status->state == WM_STATE_MP_CHILD)
            {
                p->status->mp_flag = FALSE;
                p->status->ks_flag = FALSE;
                p->status->VSyncFlag = FALSE;
            }
        }
        else
        {
            return FALSE;
        }
    }

    if ((p->status->state == WM_STATE_MP_CHILD) || (p->status->state == WM_STATE_CHILD))
    {
        /* child: leave the parent */
        u16     wMac[3];

        WMSP_CopyMacAddressSwap(wMac, (u16 *)p->status->parentMacAddress);
        pConfirm = (WlCmdCfm *)WMSP_WL_MlmeDeAuthenticate(buf, wMac, WL_CMDLABEL_RSN_DEAUTH_LEAVING);
        if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            WmspError(WL_CMDCODE_MLME_DEAUTH, pConfirm->resultCode);
            return FALSE;
        }

        pConfirm = (WlCmdCfm *)WMSP_WL_MlmeReset(buf, WL_CMDLABEL_RST_MIB_CLR);
        if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            WmspError(WL_CMDCODE_MLME_RESET, pConfirm->resultCode);
            return FALSE;
        }
        p->status->state = WM_STATE_CLASS1;

        pConfirm = (WlCmdCfm *)WMSP_WL_DevIdle(buf);
        if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            WmspError(WL_CMDCODE_DEV_IDLE, pConfirm->resultCode);
            return FALSE;
        }
        p->status->state = WM_STATE_IDLE;
        p->status->mp_flag = FALSE;
        p->status->ks_flag = FALSE;
        p->status->dcf_flag = FALSE;

        if (indicateFlag == TRUE)
        {
            WMStartConnectCallback *cb = (WMStartConnectCallback *)WMSP_GetBuffer4Callback2Wm9();
            cb->apiid = WM_APIID_START_CONNECT;
            cb->errcode = WM_ERRCODE_SUCCESS;
            cb->state = WM_STATECODE_DISCONNECTED;
            cb->reason = 36;           /* disconnected from myself (firmware WM value) */
            cb->aid = p->status->aid;
            p->status->maxSendSize = 0;
            p->status->maxReceiveSize = 0;
            WMSP_ReturnResult2Wm9(cb);
        }
    }
    else
    {
        /* parent: deauthenticate the targeted children */
        s32     i;

        for (i = 1; i < (WM_NUM_MAX_CHILD + 1); i++)
        {
            if (p->status->child_bitmap & targetBitmap & (0x0001 << i))
            {
                u16     aid = (u16)i;
                u16     wMac[3];

                WMSP_CopyMacAddressSwap(wMac, (u16 *)p->status->childMacAddress[i - 1]);
                pConfirm =
                    (WlCmdCfm *)WMSP_WL_MlmeDeAuthenticate(buf, wMac, WL_CMDLABEL_RSN_DEAUTH_LEAVING);
                if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
                {
                    WmspError(WL_CMDCODE_MLME_DEAUTH, pConfirm->resultCode);
                    return FALSE;
                }

                p->status->child_bitmap &= ~(0x0001 << i);
                p->status->mp_readyBitmap &= ~(0x0001 << i);
                /* the firmware WMStatus kept the MAC addresses as u16[3] */
                ((u16 (*)[3])p->status->childMacAddress)[i - 1][0] = 0;
                ((u16 (*)[3])p->status->childMacAddress)[i - 1][1] = 0;
                ((u16 (*)[3])p->status->childMacAddress)[i - 1][2] = 0;

                if (indicateFlag == TRUE)
                {
                    WMStartParentCallback *cb =
                        (WMStartParentCallback *)WMSP_GetBuffer4Callback2Wm9();
                    cb->apiid = WM_APIID_START_PARENT;
                    cb->errcode = WM_ERRCODE_SUCCESS;
                    cb->state = WM_STATECODE_DISCONNECTED;
                    cb->reason = 36;   /* disconnected from myself (firmware WM value) */
                    cb->aid = aid;
                    WMSP_CopyMacAddressSwap((u16 *)cb->macAddress, wMac);
                    WMSP_ReturnResult2Wm9(cb);
                }
            }
        }
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_IndicateDisconnectionFromMyself

  Description:  WM 関数の呼び出しで切断したことを ARM9 に通知する。

  Arguments:    parent - 親機なら TRUE
                aid - 切断した相手の AID
                mac - 切断した相手の MAC アドレス

  Returns:      None.
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         WmspError

  Description:  WL操作関数に失敗した場合にWM9にエラーを返す。

  Arguments:    wlCommand - 失敗したWL操作関数ID
                wlResult  - 失敗した時の Result Sts Code 。
                tryBmp
                resBmp

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult)
{
    WMCallback *callback = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();

    callback->apiid = WM_APIID_DISCONNECT;
    callback->errcode = WM_ERRCODE_FAILED;
    callback->wlCmdID = wlCommand;
    callback->wlResult = wlResult;
    WMSP_ReturnResult2Wm9(callback);
}

/*---------------------------------------------------------------------------*
  Name:         WmspIndError

  Description:  自動切断の途中でWL操作関数に失敗した場合にWM9にエラーを送る。

  Arguments:    wlCommand - 失敗したWL操作関数ID
                wlResult  - 失敗した時の Result Sts Code 。
                tryBmp
                resBmp

  Returns:      None.
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
