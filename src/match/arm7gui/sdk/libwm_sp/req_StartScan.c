/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_StartScan.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_StartScan.c,v $
  Revision 1.63  2006/07/06 11:09:08  okubata_ryoma
  undo

  Revision 1.61  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.60  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.59  2005/11/01 08:49:38  seiki_masashi
  SDK_ASSERT_ON_COMPILE の定義をヘッダファイルに移動

  Revision 1.58  2005/09/08 02:55:38  terui
  WMScanExParam,WMStartScanExReq 構造体内のメンバの型の変更に対応

  Revision 1.57  2005/09/08 02:27:37  terui
  SSIDのマスク設定を変更可能な機能を追加

  Revision 1.56  2005/07/27 07:47:57  seiki_masashi
  WMSP_AddRssiToRandomPool の追加

  Revision 1.55  2005/06/02 11:23:12  terui
  ステルス AP 対応箇所にて、SSID の有効性を判断する部分を関数化して切り出し

  Revision 1.54  2005/05/25 04:05:46  terui
  WMSP_StartScanExにおいて、ステルスSSIDのAP情報にSSIDを埋めて返すように改良

  Revision 1.53  2005/04/21 07:05:16  terui
  MLME-Scan時にWLに与えるバッファサイズを2バイト増やす改造。

  Revision 1.52  2005/03/30 02:45:14  ooe
  ScanExにPreamble設定処理を追加。

  Revision 1.51  2005/03/16 06:20:38  terui
  ARM9への通知時のAPIIDが通常SCANとSCAN_EXで別のIDになるように修正。

  Revision 1.50  2005/03/08 06:46:45  terui
  パワーセーブモード変更時に状態を退避するよう機能追加。

  Revision 1.49  2005/03/04 10:36:40  terui
  複数スキャン結果の格納先バッファが4バイトアライン位置になるように改造。

  Revision 1.48  2005/03/04 04:48:18  seiki_masashi
  状態チェックを強化

  Revision 1.47  2005/03/01 10:55:27  terui
  WMSP_StartScanExにおいてコールバックで返すスキャンしたchannelListを指定時の形式に戻すよう修正。

  Revision 1.46  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.45  2005/02/25 06:25:52  terui
  ScanEx時にクリアするバッファのサイズを最大値から指定値に修正。

  Revision 1.44  2005/02/18 12:27:45  seiki_masashi
  デバッグ用スイッチの判定文を #if から #ifdef に変更

  Revision 1.43  2005/02/18 07:52:53  seiki_masashi
  warning 対策

  Revision 1.42  2005/02/15 12:44:51  seiki_masashi
  エラー時の state を WM_STATECODE_PARENT_NOT_FOUND に変更

  Revision 1.41  2005/02/14 12:42:35  seiki_masashi
  エラー時のstateを明記

  Revision 1.40  2005/02/08 09:38:07  ooe
  copyright 年表記修正.

  Revision 1.39  2005/02/08 06:48:46  ooe
  WM_StartScanExを仕様変更。

  Revision 1.38  2004/11/25 02:22:04  ooe
  親機情報バッファへのコピーサイズを適切な値に修正。

  Revision 1.37  2004/11/09 02:42:48  seiki_masashi
  small fix

  Revision 1.36  2004/11/08 04:18:00  terui
  StartScanExにlinkLevelを計算する機能を追加。

  Revision 1.35  2004/11/05 05:16:12  seiki_masashi
  WMSP_CheckWLHeap と WM_DEBUG_HEAP の追加

  Revision 1.34  2004/11/04 12:12:05  terui
  StartScanExでもStartScan同様にスキャンしたチャンネルをコールバックに返すように改造。

  Revision 1.33  2004/10/27 04:26:48  ooe
  StartScanExのコールバック引数に親機情報先頭アドレスを追加。
  WLへのコマンドバッファサイズを親機情報格納バッファサイズに合わせるように修正。

  Revision 1.32  2004/10/26 08:20:54  ooe
  WM_StartScanExを追加

  Revision 1.31  2004/10/05 00:30:12  ooe
  WMSP_CopyMacAddressSwapを削除。

  Revision 1.30  2004/10/04 07:15:57  ooe
  Bssid指定時にSwapコピーするように変更(他との整合性を持たせるため)。
  マルチキャストアドレスを指定するビットが立っていたら、警告を出してビットを落とすようにした。

  Revision 1.29  2004/10/04 03:01:47  seiki_masashi
  直前の修正を取り消し

  Revision 1.28  2004/10/04 02:45:05  seiki_masashi
  最後の Scan 時の LinkLevel を現在の LinkLevel に設定

  Revision 1.27  2004/10/04 02:06:01  terui
  CpuCopyのアラインを調整

  Revision 1.26  2004/10/01 13:10:24  seiki_masashi
  LinkLevel の計算処理を変更

  Revision 1.25  2004/10/01 04:01:43  terui
  DMA使用箇所をCPUで行うように変更。

  Revision 1.24  2004/09/27 13:32:48  terui
  Scan時に直前のスキャンのGameInfoが残っている場合への対処

  Revision 1.23  2004/08/30 01:45:28  terui
  リンク強度を平均化しないよう修正。

  Revision 1.22  2004/08/30 01:02:24  terui
  ビーコン電波強度をリンク強度としてコールバックのパラメータで返すように改造。

  Revision 1.21  2004/08/21 11:08:05  ooe
  WL-1.71.00対応

  Revision 1.20  2004/08/19 02:45:24  terui
  通信チャンネル確認後、異常な場合はシーケンスを中断するよう修正。

  Revision 1.19  2004/08/18 08:13:54  terui
  チャンネルチェックをallowedChannelからenableChannelに緩和。

  Revision 1.18  2004/08/18 06:23:44  terui
  使用許可チャンネルによるパラメータチェックを追加。

  Revision 1.17  2004/08/03 00:52:11  yosiokat
  スキャン時のSSIDフィルタリング処理ON,OFFをコンパイルスイッチWM_SCAN_SSID_FILTER_ONで切り替えられるよう変更。

  Revision 1.16  2004/08/02 05:26:30  ooe
  SSIDフィルタリングテスト用のコードを追加

  Revision 1.15  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.14  2004/07/20 00:53:45  terui
  スキャンは単発で行う仕様に本決まりにつき、冗長なコードを整理

  Revision 1.13  2004/07/16 02:21:09  seiki_masashi
  WMSP_SetAllParams の追加

  Revision 1.12  2004/07/14 09:41:03  ooe
  ARM9からの引数を追加

  Revision 1.11  2004/07/13 01:47:16  terui
  リクエストバッファの実体を4バイトアライン

  Revision 1.10  2004/07/12 09:05:12  terui
  コンパイル時に警告が出ていた部分を修正

  Revision 1.9  2004/07/12 07:08:48  seiki_masashi
  Scan の bufSize の修正

  Revision 1.8  2004/07/11 07:16:38  miya
  small fix.

  Revision 1.7  2004/07/11 05:50:53  miya
  small fix.

  Revision 1.6  2004/07/10 13:08:22  terui
  WLのバージョン管理方法変更に伴う修正

  Revision 1.5  2004/07/10 08:55:15  yosizaki
  add parameter check. (scan_channels != 0)

  Revision 1.4  2004/07/10 08:21:08  terui
  システムに合わせて微修正

  Revision 1.3  2004/07/10 06:36:43  terui
  関数名を修正

  Revision 1.2  2004/07/10 06:14:13  yosizaki
  change scan-routine. (always use LSB-channel only)

  Revision 1.1  2004/07/10 05:32:13  yosizaki
  (none)

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"

/* 移植時の暫定 define */
enum
{
    SCAN_CHANNEL_MAX = 16
};


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_StartScan

  Description:  スキャン開始コマンドの処理

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_StartScan(OSMessage msg)
{
    WMStartScanReq *args = (WMStartScanReq *)msg;
    WMSPWork *sys = WMSP_GetSystemWork();
    WMArm7Buf *p = sys->wm7buf;
    u32     wlBuf[128];
    u16    *buf = (u16 *)wlBuf;
    u16     scanChannel;
    u16     scanBssid[3];
    u16     scanMaxChannelTime;

    p->status->pInfoBuf = args->scanBuf;
    p->status->scan_channel = scanChannel = args->channel;
    scanMaxChannelTime = args->maxChannelTime;
    scanBssid[0] = ((u16 *)args->bssid)[0];
    scanBssid[1] = ((u16 *)args->bssid)[1];
    scanBssid[2] = ((u16 *)args->bssid)[2];

    /* the firmware WM reports a channel 0 but goes on */
    if (!scanChannel)
    {
        WMCallback *callback = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        callback->apiid = WM_APIID_START_SCAN;
        callback->errcode = WM_ERRCODE_INVALID_PARAM;
        WMSP_ReturnResult2Wm9(callback);
    }

    if (!((0x0001 << scanChannel) & p->status->enableChannel))
    {
        WMCallback *callback = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        callback->apiid = WM_APIID_START_SCAN;
        callback->errcode = WM_ERRCODE_INVALID_PARAM;
        WMSP_ReturnResult2Wm9(callback);
        return;
    }

    p->status->mode = WL_CMDLABEL_MODE_CHILD;

    {
        WlDevGetStationStateCfm *p_confirm;

        p_confirm = WMSP_WL_DevGetStationState(buf);
        if (p_confirm->resultCode != WL_CMDRES_SUCCESS)
        {
            WmspError(WL_CMDCODE_DEV_GET_STATE, p_confirm->resultCode);
            return;
        }
        if (p_confirm->state == WL_STA_IDLE)
        {
            if (!WMSP_SetAllParams(WM_APIID_START_SCAN, buf))
                return;

            {
                WlDevClass1Cfm *pc1;

                pc1 = WMSP_WL_DevClass1(buf);
                if (pc1->resultCode != WL_CMDRES_SUCCESS)
                {
                    WmspError(WL_CMDCODE_DEV_CLASS1, pc1->resultCode);
                    return;
                }
            }
            p->status->state = WM_STATE_CLASS1;

            {
                WlMlmePowerManagementCfm *ppm;

                ppm = WMSP_WL_MlmePowerManagement(buf, WL_CMDLABEL_PMG_PS,
                                                  WL_CMDLABEL_WAKEUP_NORMAL,
                                                  WL_CMDLABEL_RX_ALL_DTIM);
                if (ppm->resultCode != WL_CMDRES_SUCCESS)
                {
                    WmspError(WL_CMDCODE_MLME_PWRMGT, ppm->resultCode);
                    return;
                }
            }
        }
    }

    p->status->state = WM_STATE_SCAN;

    {
        WlMlmeScanCfm *p_confirm;
        u16     ssid[WM_SIZE_SSID / sizeof(u16)];
        u8      channelList[SCAN_CHANNEL_MAX];

        MI_CpuFill16(ssid, 0xffff, WM_SIZE_SSID);
        channelList[0] = (u8)scanChannel;
        MI_CpuFill8(&channelList[1], 0, sizeof(*channelList) * (SCAN_CHANNEL_MAX - 1));

        p_confirm = WMSP_WL_MlmeScan(buf,
                                     (((sizeof(WlMlmeScanReq) + 1) / 2 * 2) +
/* the firmware WL scan confirm has no BSS descriptor count */
                                      ((sizeof(WlCmdHeader) + 1) / 2 * 2) + 4 +
                                      ((64 + (WM_SIZE_GAMEINFO + 1) / 2 * 2) * 1)),
                                     scanBssid, 0, (u8 *)ssid, WL_CMDLABEL_SCAN_PASSIVE,
                                     channelList, scanMaxChannelTime);
        if (p_confirm->resultCode != WL_CMDRES_SUCCESS)
        {
            WmspError(WL_CMDCODE_MLME_SCAN, p_confirm->resultCode);
            return;
        }
        else
        {
            WMStartScanCallback *callback = (WMStartScanCallback *)WMSP_GetBuffer4Callback2Wm9();

            if (p_confirm->bssDescCount == 0)
            {
                callback->apiid = WM_APIID_START_SCAN;
                callback->errcode = WM_ERRCODE_SUCCESS;
                callback->state = WM_STATECODE_PARENT_NOT_FOUND;
                callback->channel = scanChannel;
                callback->linkLevel = WM_LINK_LEVEL_0;
            }
            else
            {
                MI_DmaClear16(sys->dmaNo, &(p->status->pInfoBuf->gameInfo), sizeof(WMGameInfo));
                MI_DmaCopy16(sys->dmaNo, &(p_confirm->bssDescList[0]),
                             p->status->pInfoBuf, p_confirm->bssDescList[0].length * 2U);
                callback->apiid = WM_APIID_START_SCAN;
                callback->errcode = WM_ERRCODE_SUCCESS;
                callback->state = WM_STATECODE_PARENT_FOUND;
                callback->channel = p_confirm->bssDescList[0].channel;
                callback->linkLevel =
                    WMSP_GetLinkLevel(WMSP_GetRssi8((u8)p_confirm->bssDescList[0].rssi));
                callback->ssidLength = p_confirm->bssDescList[0].ssidLength;
                WMSP_CopyMacAddressSwap((u16 *)callback->macAddress,
                                        (u16 *)p_confirm->bssDescList[0].bssid);
                MI_DmaCopy16(sys->dmaNo, &(p_confirm->bssDescList[0].ssid), &(callback->ssid), 32);
                callback->gameInfoLength = p_confirm->bssDescList[0].gameInfoLength;
                if (callback->gameInfoLength > 128)
                {
                    callback->apiid = WM_APIID_START_SCAN;
                    callback->errcode = WM_ERRCODE_SUCCESS;
                    callback->state = WM_STATECODE_PARENT_NOT_FOUND;
                    callback->channel = scanChannel;
                    callback->linkLevel = WM_LINK_LEVEL_0;
                }
                else
                {
                    MI_DmaClear16(sys->dmaNo, &(callback->gameInfo), sizeof(WMGameInfo));
                    MI_DmaCopy16(sys->dmaNo, &(p_confirm->bssDescList[0].gameInfo),
                                 &(callback->gameInfo), ((callback->gameInfoLength + 1U) & ~1U));
                }
            }
            WMSP_ReturnResult2Wm9(callback);
        }
    }
}

/* StartScanEx appeared after the firmware WM */

/*---------------------------------------------------------------------------*
  Name:         WmspError

  Description:  WL操作関数に失敗した場合にWM9にエラーを返す。

  Arguments:    wlCommand - 失敗したWL操作関数ID。
                wlResult  - 失敗した時の Result Sts Code 。
                exFlag    - リクエストがScanExであるか否かを示す。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult)
{
    WMCallback *callback = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();

    callback->apiid = WM_APIID_START_SCAN;
    callback->errcode = WM_ERRCODE_FAILED;
    callback->wlCmdID = wlCommand;
    callback->wlResult = wlResult;
    WMSP_ReturnResult2Wm9(callback);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
