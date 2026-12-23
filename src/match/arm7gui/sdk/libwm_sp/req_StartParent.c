/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_StartParent.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_StartParent.c,v $
  Revision 1.54  2006/07/06 11:09:08  okubata_ryoma
  undo

  Revision 1.52  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.51  2005/12/01 15:05:14  seiki_masashi
  WMPortSend/RecvCallback 構造体に maxSend/RecvDataSize フィールドを追加

  Revision 1.50  2005/12/01 13:56:31  seiki_masashi
  送受信サイズ関連の処理の整理

  Revision 1.49  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.48  2005/04/11 01:17:28  seiki_masashi
  WMi_StartParentEx 関数を追加

  Revision 1.47  2005/03/30 02:50:57  ooe
  PreambleTypeを強制的にSHORTにする処理を追加。

  Revision 1.46  2005/03/08 06:46:45  terui
  パワーセーブモード変更時に状態を退避するよう機能追加。

  Revision 1.45  2005/03/04 04:46:46  seiki_masashi
  状態チェックを強化

  Revision 1.44  2005/03/03 15:02:40  seiki_masashi
  念のため、初期化時も排他を取るように修正

  Revision 1.43  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.42  2005/02/18 12:27:45  seiki_masashi
  デバッグ用スイッチの判定文を #if から #ifdef に変更

  Revision 1.41  2005/02/14 12:34:44  seiki_masashi
  エラー時のstateを明記

  Revision 1.40  2005/02/08 01:48:07  terui
  Copyright を更新。

  Revision 1.39  2005/02/07 07:54:40  terui
  ビーコン関連indicateフラグをARM9への通知完了後にセットするように変更。

  Revision 1.38  2004/11/05 05:16:12  seiki_masashi
  WMSP_CheckWLHeap と WM_DEBUG_HEAP の追加

  Revision 1.37  2004/10/04 13:40:24  terui
  ゲームグループIDをu32型に統一。

  Revision 1.36  2004/10/04 11:10:09  terui
  使用許可チャンネルに関するチェックを強化。

  Revision 1.35  2004/09/14 09:52:26  seiki_masashi
  ssid の 7, 8 バイト目を予約領域として 0 に固定

  Revision 1.34  2004/09/13 02:14:35  seiki_masashi
  StartParent 時に child_bitmap を初期化するように変更

  Revision 1.33  2004/09/10 12:05:40  seiki_masashi
  キーシェアリングの送信バイト数をライブラリ内で隠蔽するように変更

  Revision 1.32  2004/08/21 06:12:18  ooe
  SSIDに子機情報を含めるために、ssidLengthを32Byte(固定値)とした。

  Revision 1.31  2004/08/17 12:46:50  seiki_masashi
  status->maxReceiveSize の追加

  Revision 1.30  2004/08/17 09:29:46  terui
  コールバックにStateCodeを指定していなかった不具合を修正。

  Revision 1.29  2004/08/12 14:18:08  seiki_masashi
  WMStatus.maxSendSize の追加

  Revision 1.28  2004/08/05 12:42:10  seiki_masashi
  親機のときは status->aid == 0 となるように

  Revision 1.27  2004/08/03 00:52:11  yosiokat
  スキャン時のSSIDフィルタリング処理ON,OFFをコンパイルスイッチWM_SCAN_SSID_FILTER_ONで切り替えられるよう変更。

  Revision 1.26  2004/08/02 05:30:42  ooe
  SSIDフィルタリングテスト用のコードを追加

  Revision 1.25  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.24  2004/07/27 02:26:25  ooe
  MLME_START_DTIM_PERIODを2に変更(Beacon安定化対策)

  Revision 1.23  2004/07/20 00:55:44  terui
  コンパイルスイッチ・コメントの整理、定数定義位置を整理

  Revision 1.22  2004/07/17 12:37:36  seiki_masashi
  デバッグ用の定数 SSID をスイッチで切り替え可能に

  Revision 1.21  2004/07/16 02:21:09  seiki_masashi
  WMSP_SetAllParams の追加

  Revision 1.20  2004/07/13 01:47:16  terui
  リクエストバッファの実体を4バイトアライン

  Revision 1.19  2004/07/12 09:05:12  terui
  コンパイル時に警告が出ていた部分を修正

  Revision 1.18  2004/07/12 06:33:35  yasu
  Avoid warnings

  Revision 1.17  2004/07/12 02:52:28  ooe
  small fix

  Revision 1.16  2004/07/11 09:42:30  miya
  small fix.

  Revision 1.15  2004/07/11 08:25:00  miya
  small fix.

  Revision 1.14  2004/07/11 07:19:00  miya
  small fix.

  Revision 1.13  2004/07/11 05:47:09  miya
  small fix.

  Revision 1.12  2004/07/10 13:08:22  terui
  WLのバージョン管理方法変更に伴う修正

  Revision 1.11  2004/07/10 07:41:51  terui
  コメント修正

  Revision 1.10  2004/07/10 06:29:32  terui
  使用するWL操作関数名を修正

  Revision 1.9  2004/07/10 05:09:26  terui
  コード各所を微修正

  Revision 1.8  2004/07/10 01:44:44  miya
  バグ直しとコメント追加

  Revision 1.5  2004/07/09 11:57:49  miya
  delete WmspCopyParentParam

  Revision 1.4  2004/07/09 11:37:06  miya
  バグ直し

  Revision 1.3  2004/07/09 11:30:58  miya
  ｗｍｓｐ統一規格変更による変更

  Revision 1.2  2004/07/09 02:26:12  miya
  バグ直し

  Revision 1.1  2004/07/09 01:11:03  miya
  WM7改造開始に伴う追加

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    定数定義
 *---------------------------------------------------------------------------*/
#define MLME_START_SS_ID_LENGTH       6
#define MLME_START_BEACON_PERIOD    200
#define MLME_START_DTIM_PERIOD        2
#define MLME_START_BASIC_RATE_SET     3
#define MLME_START_SUPPORT_RATE_SET   3
#define DEBUG_MLME_START_CONST_SSID   0 // req_StartConnect.c の同名マクロも忘れずに変えること

#if DEBUG_MLME_START_CONST_SSID
static const u8 c_ssid[32] = "TEST0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0";
#endif


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_StartParent

  Description:  ワイヤレスマネージャ親機として動作開始。

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_StartParent(OSMessage msg)
{
#pragma unused( msg )
    u32     wlBuf[128];
    u16    *buf = (u16 *)wlBuf;
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;
    WMStartParentCallback *cb;
    WlCmdCfm *pConfirm;

    p->status->mode = WL_CMDLABEL_MODE_PARENT;
    p->status->aid = 0;
    p->status->child_bitmap = 0;
    p->status->mp_readyBitmap = 0;

    if (!WMSP_SetAllParams(WM_APIID_START_PARENT, buf))
        return;

    pConfirm = (WlCmdCfm *)WMSP_WL_DevClass1(buf);
    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        WmspError(WL_CMDCODE_DEV_CLASS1, pConfirm->resultCode);
        return;
    }

    pConfirm = (WlCmdCfm *)WMSP_WL_MlmePowerManagement(buf,
                                                       WL_CMDLABEL_PMG_PS,
                                                       WL_CMDLABEL_WAKEUP_NORMAL,
                                                       WL_CMDLABEL_RX_ALL_DTIM);
    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        WmspError(WL_CMDCODE_MLME_PWRMGT, pConfirm->resultCode);
        return;
    }

    {
        u16     ssid[WM_SIZE_SSID / sizeof(u16)];
        WMParentParam *pparam;
        WMGameInfo GameInfo;

        pparam = &(p->status->pparam);

        MI_CpuClear16(&GameInfo, sizeof(WMGameInfo));
        WMSP_CopyParentParam(&GameInfo, pparam);

        MI_CpuClear16(ssid, sizeof(u8) * WM_SIZE_SSID);
        ssid[0] = pparam->ggid[0];
        ssid[1] = pparam->ggid[1];
        ssid[2] = pparam->tgid;
        ssid[3] = 0;

        pConfirm = (WlCmdCfm *)WMSP_WL_MlmeStart(buf,
                                                 WM_SIZE_SSID, (u8 *)ssid,
                                                 pparam->beaconPeriod,
                                                 MLME_START_DTIM_PERIOD,
                                                 pparam->channel,
                                                 MLME_START_BASIC_RATE_SET,
                                                 MLME_START_SUPPORT_RATE_SET,
                                                 (u16)(WM_SIZE_SYSTEM_GAMEINFO
                                                       + pparam->userGameInfoLength), &GameInfo);
        if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            WmspError(WL_CMDCODE_MLME_START, pConfirm->resultCode);
            return;
        }

        p->status->maxSendSize = (u16)(pparam->parentMaxSize + WM_HEADER_PARENT_MAX_SIZE
                                       + ((pparam->KS_Flag)
                                          ? WM_SIZE_KS_PARENT_DATA + WM_SIZE_MP_PARENT_PADDING : 0));
        p->status->maxReceiveSize = (u16)(pparam->childMaxSize + WM_HEADER_CHILD_MAX_SIZE
                                          + ((pparam->KS_Flag)
                                             ? WM_SIZE_KS_CHILD_DATA + WM_SIZE_MP_CHILD_PADDING : 0));
    }

    cb = (WMStartParentCallback *)WMSP_GetBuffer4Callback2Wm9();
    p->status->state = WM_STATE_PARENT;
    cb->apiid = WM_APIID_START_PARENT;
    cb->errcode = WM_ERRCODE_SUCCESS;
    cb->state = WM_STATECODE_PARENT_START;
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
    WMStartParentCallback *cb;

    cb = (WMStartParentCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_START_PARENT;
    cb->errcode = WM_ERRCODE_FAILED;
    cb->state = WM_STATECODE_PARENT_START;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
