/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_StartConnect.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_StartConnect.c,v $
  Revision 1.75  2006/08/17 10:57:41  kitase_hirotake
  親機のビーコンの privacy ビットを見て wep_flag の ON/OFF にしないよう変更

  Revision 1.74  2006/07/06 11:09:07  okubata_ryoma
  undo

  Revision 1.72  2006/02/20 02:25:27  seiki_masashi
  WMGameInfo.gameNameCount_attribute を attribute に名前変更

  Revision 1.71  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.70  2005/12/01 15:05:14  seiki_masashi
  WMPortSend/RecvCallback 構造体に maxSend/RecvDataSize フィールドを追加

  Revision 1.69  2005/12/01 13:55:06  seiki_masashi
  送受信サイズ関連の処理の整理

  Revision 1.68  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.67  2005/11/07 01:10:52  okubata_ryoma
  SDK_ASSERT_ON_COMPILEからSDK_COMPILER_ASSERTに変更

  Revision 1.66  2005/11/01 08:49:38  seiki_masashi
  SDK_ASSERT_ON_COMPILE の定義をヘッダファイルに移動

  Revision 1.65  2005/10/28 11:10:37  seiki_masashi
  WMStartConnectCallback に macAddress を返すように変更

  Revision 1.64  2005/09/19 23:56:30  terui
  ビーコン間隔が不正に大きい場合にビーコンロスト閾値が1になるように修正

  Revision 1.63  2005/09/19 16:02:14  yasu
  warning 修正

  Revision 1.62  2005/09/17 11:58:55  terui
  ビーコンロスト閾値が固定で10秒となるように改良

  Revision 1.61  2005/09/15 04:46:12  terui
  接続先が NITRO ではなく AP の場合、ビーコンロスト閾値を最大に変更

  Revision 1.60  2005/09/01 01:14:11  ooe
  WmspErrorに引数wlStatusを追加し、コールバックでこれを返すように修正。

  Revision 1.59  2005/07/30 13:04:46  seiki_masashi
  small fix

  Revision 1.58  2005/07/29 13:50:04  seiki_masashi
  WL 2.57.00 に対応

  Revision 1.57  2005/03/08 06:46:45  terui
  パワーセーブモード変更時に状態を退避するよう機能追加。

  Revision 1.56  2005/03/04 04:46:23  seiki_masashi
  状態チェックを強化

  Revision 1.55  2005/03/03 14:57:46  seiki_masashi
  子機も child_bitmap と mp_readyBitmap を使用するように変更

  Revision 1.54  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.53  2005/02/18 12:27:45  seiki_masashi
  デバッグ用スイッチの判定文を #if から #ifdef に変更

  Revision 1.52  2005/02/16 00:35:53  seiki_masashi
  WMSP_CleanSendQueue を行う場合は InitSendQueue をしないように変更

  Revision 1.51  2005/02/14 12:29:57  seiki_masashi
  WM_ERRCODE_OVER_MAX_ENTRY が返るときに state 値が不定だったのを修正

  Revision 1.50  2005/02/07 07:55:41  terui
  ビーコン関連indicateフラグをARM9への通知完了時にセットするように変更。

  Revision 1.49  2005/01/25 01:56:52  yasu
  Copyright 表記の修正

  Revision 1.48  2005/01/21 10:19:27  terui
  Associate後、ARM9に応答を返すまでの間を割込み禁止するよう改造。

  Revision 1.47  2005/01/18 07:38:40  seiki_masashi
  small fix

  Revision 1.46  2005/01/17 00:42:30  ooe
  引数にpowerSave及びauthModeを追加したStartConnectExに差し替え。

  Revision 1.45  2004/11/19 11:22:08  terui
  子機におけるmpLifeTimeのカウンタを初期化する機能を追加。

  Revision 1.44  2004/11/10 10:31:56  terui
  Associate時にエントリーエラーとなった場合のエラーコードを修正。

  Revision 1.43  2004/11/10 10:27:58  terui
  シーケンスの途中でCLASS1になった際、内部ステート管理変数もCLASS1にするよう修正。

  Revision 1.42  2004/11/09 02:41:48  seiki_masashi
  small fix

  Revision 1.41  2004/11/05 05:16:12  seiki_masashi
  WMSP_CheckWLHeap と WM_DEBUG_HEAP の追加

  Revision 1.40  2004/10/05 01:03:53  seiki_masashi
  StartConnect 時の bssDesc.rssi を LinkLevel の初期値に設定するよう変更

  Revision 1.39  2004/10/05 00:32:12  ooe
  WMSP_CopyMacAddressSwapを削除。

  Revision 1.38  2004/10/04 13:40:24  terui
  ゲームグループIDをu32型に統一。

  Revision 1.37  2004/10/04 11:10:09  terui
  使用許可チャンネルに関するチェックを強化。

  Revision 1.36  2004/10/04 02:06:25  terui
  CpuCopyのアラインを調整

  Revision 1.35  2004/10/03 07:39:29  ooe
  ipl_branchとマージ。 JOINとAUTHのタイムアウト時間を延ばした。

  Revision 1.34  2004/10/01 04:00:33  terui
  DMAコピーをCPUコピーに変更。

  Revision 1.33  2004/09/23 12:20:59  ooe
  接続完了時に、親機TGIDを保存するようにした。

  Revision 1.32  2004/09/14 09:52:26  seiki_masashi
  ssid の 7, 8 バイト目を予約領域として 0 に固定

  Revision 1.31  2004/09/11 04:57:45  terui
  Bug fix ( KS判定条件 )

  Revision 1.30  2004/09/10 12:05:40  seiki_masashi
  キーシェアリングの送信バイト数をライブラリ内で隠蔽するように変更

  Revision 1.29  2004/08/23 04:42:19  ooe
  WM_StartConnect()の仕様変更に対応。

  Revision 1.28  2004/08/21 11:08:14  ooe
  WL-1.71.00対応

  Revision 1.27  2004/08/21 06:56:37  ooe
  WMStartConnectReq型を使用するように変更

  Revision 1.26  2004/08/21 06:13:40  ooe
  SSIDに子機情報を含めるために、ssidLengthを32Byte(固定値)とした。

  Revision 1.25  2004/08/20 04:31:11  terui
  最大接続子機台数を超えた場合のエラーコードを変更。

  Revision 1.24  2004/08/19 02:46:52  terui
  エントリーによる接続制御仕様の導入に伴う改造。

  Revision 1.23  2004/08/18 08:13:54  terui
  チャンネルチェックをallowedChannelからenableChannelに緩和。

  Revision 1.22  2004/08/18 06:23:27  terui
  使用許可チャンネルによるパラメータチェックを追加。

  Revision 1.21  2004/08/17 12:47:15  seiki_masashi
  status->maxReceiveSize の追加

  Revision 1.20  2004/08/12 14:17:47  seiki_masashi
  WMStatus.maxSendSize の追加

  Revision 1.19  2004/08/04 07:19:10  seiki_masashi
  sendQueue の初期化処理

  Revision 1.18  2004/08/04 07:00:13  seiki_masashi
  portSeqNo の初期化処理

  Revision 1.17  2004/08/04 01:46:20  seiki_masashi
  status->childMaxSize の保存

  Revision 1.16  2004/08/03 00:52:11  yosiokat
  スキャン時のSSIDフィルタリング処理ON,OFFをコンパイルスイッチWM_SCAN_SSID_FILTER_ONで切り替えられるよう変更。

  Revision 1.15  2004/08/02 05:31:20  ooe
  SSIDフィルタリングテスト用のコードを追加

  Revision 1.14  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.13  2004/07/28 11:12:10  ooe
  接続時のSSID処理を、ゲームモードのときだけ行うように修正

  Revision 1.12  2004/07/20 00:57:15  terui
  マジックナンバーを極力定数定義し、定義位置を整理

  Revision 1.11  2004/07/17 12:37:36  seiki_masashi
  デバッグ用の定数 SSID をスイッチで切り替え可能に

  Revision 1.10  2004/07/16 02:21:09  seiki_masashi
  WMSP_SetAllParams の追加

  Revision 1.9  2004/07/13 01:47:16  terui
  リクエストバッファの実体を4バイトアライン

  Revision 1.8  2004/07/11 07:16:43  miya
  small fix.

  Revision 1.7  2004/07/11 05:49:52  miya
  tgid

  Revision 1.6  2004/07/10 13:08:22  terui
  WLのバージョン管理方法変更に伴う修正

  Revision 1.5  2004/07/10 09:35:44  terui
  small fix

  Revision 1.4  2004/07/10 08:56:17  yosizaki
  fix argument pointer bug. (msg->ptr to msg)

  Revision 1.3  2004/07/10 06:40:31  terui
  MACアドレススワップ関数を置換

  Revision 1.2  2004/07/10 06:35:55  terui
  関数名を修正

  Revision 1.1  2004/07/10 01:59:52  yosizaki
  (none)

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    定数定義
 *---------------------------------------------------------------------------*/
#define WMSP_JOIN_TIMEOUT           2000        // ミリ秒
#define WMSP_AUTHENTICATE_TIMEOUT   2000        // ミリ秒
#define WMSP_ASSOCIATE_TIMEOUT      2000        // ミリ秒
#define DEBUG_MLME_START_CONST_SSID   0 // req_StartParent.c の同名マクロも忘れずに変えること

#if DEBUG_MLME_START_CONST_SSID
static const u8 c_ssid[32] = "TEST0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0";
#endif


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);

/*---------------------------------------------------------------------------*
  Name:         WMSP_StartConnectEx

  Description:  接続コマンドの処理

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_StartConnect(OSMessage msg)
{
    WMStartConnectReq *args = (WMStartConnectReq *)msg;
    u32     wlBuf[128];
    u16    *buf = (u16 *)wlBuf;
    WMSPWork *sys = WMSP_GetSystemWork();
    WMArm7Buf *p = sys->wm7buf;
    WlMlmeAssociateCfm *assConfirm;

    /* copy the parent information sent through the FIFO (used from Join on) */
    MI_DmaCopy16(sys->dmaNo, (void *)(args->pInfo), &(p->connectPInfo), WM_BSS_DESC_SIZE);

    if (p->connectPInfo.gameInfoLength >= 16)
    {
        if (!(p->connectPInfo.gameInfo.gameNameCount_attribute & WM_ATTR_FLAG_ENTRY))
        {
            WMStartConnectCallback *cb = (WMStartConnectCallback *)WMSP_GetBuffer4Callback2Wm9();
            cb->apiid = WM_APIID_START_CONNECT;
            cb->errcode = WM_ERRCODE_NO_ENTRY;
            cb->state = WM_STATECODE_CONNECT_START;
            WMSP_ReturnResult2Wm9(cb);
            return;
        }
    }

    if (!((0x0001 << p->connectPInfo.channel) & p->status->enableChannel))
    {
        WMStartConnectCallback *cb = (WMStartConnectCallback *)WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = WM_APIID_START_CONNECT;
        cb->errcode = WM_ERRCODE_INVALID_PARAM;
        cb->state = WM_STATECODE_CONNECT_START;
        WMSP_ReturnResult2Wm9(cb);
        return;
    }

    {
        WMStartConnectCallback *callback = (WMStartConnectCallback *)WMSP_GetBuffer4Callback2Wm9();
        callback->apiid = WM_APIID_START_CONNECT;
        callback->errcode = WM_ERRCODE_SUCCESS;
        callback->state = WM_STATECODE_CONNECT_START;
        WMSP_ReturnResult2Wm9((void *)callback);
    }

    /* follow the rate, preamble and privacy of the parent */
    if (p->status->rate == WL_CMDLABEL_RATE_1M)
    {
        if (p->connectPInfo.rateSet.basic & 0x0001)
            p->status->rate = WL_CMDLABEL_RATE_1M;
        else
            p->status->rate = WL_CMDLABEL_RATE_2M;
    }
    else
    {
        if (p->connectPInfo.rateSet.basic & 0x0002)
            p->status->rate = WL_CMDLABEL_RATE_2M;
        else
            p->status->rate = WL_CMDLABEL_RATE_1M;
    }
    if (p->connectPInfo.capaInfo & 0x0020)
        p->status->preamble = WL_CMDLABEL_PREAMBLE_SHORT;
    else
        p->status->preamble = WL_CMDLABEL_PREAMBLE_LONG;
    if (p->connectPInfo.capaInfo & 0x0010)
        p->status->wep_flag = TRUE;
    else
        p->status->wep_flag = FALSE;

    if (p->connectPInfo.gameInfoLength == 0)
        p->status->mode = WL_CMDLABEL_MODE_HOTSPOT;
    else
        p->status->mode = WL_CMDLABEL_MODE_CHILD;

    if (!WMSP_SetAllParams(WM_APIID_START_CONNECT, buf))
        return;

    {
        WlDevClass1Cfm *p_confirm;

        p_confirm = WMSP_WL_DevClass1(buf);
        if (p_confirm->resultCode != WL_CMDRES_SUCCESS)
        {
            WmspError(WL_CMDCODE_DEV_CLASS1, p_confirm->resultCode);
            return;
        }
    }

    {
        WlMlmeJoinCfm *p_confirm;
        WlBssDesc bss_desc;

        MI_DmaCopy16(sys->dmaNo, &p->connectPInfo, &bss_desc, 64);
        if (p->status->mode == WL_CMDLABEL_MODE_CHILD)
        {
            bss_desc.ssidLength = 32;
            *(u16 *)&(bss_desc.ssid[0]) = ((u16 *)&p->connectPInfo.gameInfo.ggid)[0];
            *(u16 *)&(bss_desc.ssid[2]) = ((u16 *)&p->connectPInfo.gameInfo.ggid)[1];
            *(u16 *)&(bss_desc.ssid[4]) = p->connectPInfo.gameInfo.tgid;
            *(u16 *)&(bss_desc.ssid[6]) = 0;
            MI_CpuCopy8(args->ssid, &(bss_desc.ssid[8]), WM_SIZE_CHILD_SSID);
        }

        p_confirm = WMSP_WL_MlmeJoin(buf, WMSP_JOIN_TIMEOUT, &bss_desc);
        if ((p_confirm->resultCode != WL_CMDRES_SUCCESS) ||
            (p_confirm->statusCode != WL_CMDLABEL_STS_SUCCESSFUL))
        {
            WmspError(WL_CMDCODE_MLME_JOIN, p_confirm->resultCode);
            return;
        }
        WMSP_CopyMacAddressSwap((u16 *)p->status->parentMacAddress, (u16 *)p_confirm->peerMacAdrs);
    }

    p->status->maxSendSize = (u16)(p->connectPInfo.gameInfo.childMaxSize + WM_HEADER_CHILD_MAX_SIZE
                                   + ((p->connectPInfo.gameInfo.gameNameCount_attribute & WM_ATTR_FLAG_KS)
                                      ? WM_SIZE_KS_CHILD_DATA + WM_SIZE_MP_CHILD_PADDING : 0));
    p->status->maxReceiveSize = (u16)(p->connectPInfo.gameInfo.parentMaxSize + WM_HEADER_PARENT_MAX_SIZE
                                      + ((p->connectPInfo.gameInfo.gameNameCount_attribute & WM_ATTR_FLAG_KS)
                                         ? WM_SIZE_KS_PARENT_DATA + WM_SIZE_MP_PARENT_PADDING : 0));

    {
        WlMlmeAuthenticateCfm *p_confirm;
        u16     mac[3];

        WMSP_CopyMacAddressSwap(mac, (u16 *)p->status->parentMacAddress);
        p_confirm = WMSP_WL_MlmeAuthenticate(buf, mac, WL_CMDLABEL_AUTH_OPEN_SYSTEM,
                                             WMSP_AUTHENTICATE_TIMEOUT);
        if ((p_confirm->resultCode == WL_CMDRES_FAILURE) &&
            (p_confirm->statusCode == WL_CMDLABEL_STS_NO_ENTRY))
        {
            WMStartConnectCallback *callback =
                (WMStartConnectCallback *)WMSP_GetBuffer4Callback2Wm9();
            callback->apiid = WM_APIID_START_CONNECT;
            callback->errcode = WM_ERRCODE_OVER_MAX_ENTRY;
            WMSP_ReturnResult2Wm9((void *)callback);
            return;
        }
        if ((p_confirm->resultCode != WL_CMDRES_SUCCESS) ||
            (p_confirm->statusCode != WL_CMDLABEL_STS_SUCCESSFUL))
        {
            WmspError(WL_CMDCODE_MLME_AUTH, p_confirm->resultCode);
            return;
        }
    }

    {
        u16     mac[3];

        WMSP_CopyMacAddressSwap(mac, (u16 *)p->status->parentMacAddress);
        assConfirm = WMSP_WL_MlmeAssociate(buf, mac, 1, WMSP_ASSOCIATE_TIMEOUT);
    }
    if ((assConfirm->resultCode == WL_CMDRES_FAILURE) &&
        (assConfirm->statusCode == WL_CMDLABEL_STS_NO_ENTRY))
    {
        WMStartConnectCallback *callback = (WMStartConnectCallback *)WMSP_GetBuffer4Callback2Wm9();
        callback->apiid = WM_APIID_START_CONNECT;
        callback->errcode = WM_ERRCODE_NO_ENTRY;
        WMSP_ReturnResult2Wm9((void *)callback);
        return;
    }
    if ((assConfirm->resultCode != WL_CMDRES_SUCCESS) ||
        (assConfirm->statusCode != WL_CMDLABEL_STS_SUCCESSFUL))
    {
        WmspError(WL_CMDCODE_MLME_ASS, assConfirm->resultCode);
        return;
    }

    p->status->aid = assConfirm->aid;
    p->status->curr_tgid = p->connectPInfo.gameInfo.tgid;
    MI_CpuFill16(p->status->portSeqNo[0], 0x0001, 32);     /* the firmware clears 32 bytes */
    WMSP_InitSendQueue();
    {
        u8      tempRssi8;

        tempRssi8 = WMSP_GetRssi8((u8)p->connectPInfo.rssi);
        p->status->linkLevel = WMSP_GetLinkLevel(tempRssi8);
        WMSP_FillRssiIntoList(tempRssi8);
    }
    p->status->state = WM_STATE_CHILD;

    {
        WMStartConnectCallback *callback = (WMStartConnectCallback *)WMSP_GetBuffer4Callback2Wm9();
        callback->apiid = WM_APIID_START_CONNECT;
        callback->errcode = WM_ERRCODE_SUCCESS;
        callback->state = WM_STATECODE_CONNECTED;
        callback->aid = p->status->aid;
        WMSP_ReturnResult2Wm9((void *)callback);
    }
}

/*---------------------------------------------------------------------------*
  Name:         WmspError

  Description:  WL操作関数に失敗した場合にWM9にエラーを返す。

  Arguments:    wlCommand - 失敗したWL操作関数ID
                wlResult  - 失敗した時の Result Sts Code 。
                wlStatus  - 失敗した時の Status Code 。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult)
{
    WMStartConnectCallback *callback = (WMStartConnectCallback *)WMSP_GetBuffer4Callback2Wm9();

    callback->apiid = WM_APIID_START_CONNECT;
    callback->errcode = WM_ERRCODE_FAILED;
    callback->wlCmdID = wlCommand;
    callback->wlResult = wlResult;
    WMSP_ReturnResult2Wm9(callback);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
