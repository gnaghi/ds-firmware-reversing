/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     wmsp_wl_control.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: wmsp_wl_control.c,v $
  Revision 1.32  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.31  2005/11/02 02:11:42  ooe
  WMSP_WL_DevTestRxをSDK_VERSION_WL >= 26600のでくくる修正。

  Revision 1.30  2005/11/02 01:20:10  ooe
  WMSP_WL_DevTestRxを追加。

  Revision 1.29  2005/07/29 13:49:52  seiki_masashi
  WL 2.57.00 に対応

  Revision 1.28  2005/05/09 01:08:23  terui
  WMSP_WL_ParamSetCCAModeEDThreshold関数をWLのバージョンによって切り分け

  Revision 1.27  2005/05/06 08:11:54  ooe
  WL-2.49.00での変更に対応するため、
  WMSP_WL_ParamSetCCAModeEDThreshold及び
  WMSP_WL_ParamGetCCAModeEDThresholdを変更。

  Revision 1.26  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.25  2004/09/23 06:50:43  ooe
  small fix

  Revision 1.24  2004/09/23 05:52:21  ooe
  WL2.03.00以降に対応

  Revision 1.23  2004/09/15 10:37:08  seiki_masashi
  WMSP_WL_MaClearData の追加

  Revision 1.22  2004/08/21 11:07:57  ooe
  WL-1.71.00対応

  Revision 1.21  2004/08/07 05:42:24  ooe
  GetWirelessCounter WLのバージョン違いに対応

  Revision 1.20  2004/08/05 11:58:30  ooe
  GetWirelessCounterの項目数増加に対応

  Revision 1.19  2004/08/04 06:16:46  ooe
  WL_CMDCODE_DEV_GET_INFOのバッファサイズを変更
  (仕様書どおりだとLengthエラーになる)

  Revision 1.18  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.17  2004/07/20 00:42:06  terui
  MACアドレスのスワップはWLこの関数群内では行わない仕様に統一

  Revision 1.16  2004/07/12 10:38:04  terui
  Marionea ver.1.56.00未満でも正常にビルドされるよう修正

  Revision 1.15  2004/07/12 09:05:12  terui
  コンパイル時に警告が出ていた部分を修正

  Revision 1.14  2004/07/12 07:08:27  seiki_masashi
  MlmeScan の cfm.length の修正

  Revision 1.13  2004/07/12 06:32:52  yasu
  Add (void) for result of WMSP_WlRequest() to avoid warnings

  Revision 1.12  2004/07/12 02:11:13  ooe
  WmspCopyParentParamを削除

  Revision 1.11  2004/07/11 11:57:41  ooe
  SetGameInfo部分を修正

  Revision 1.10  2004/07/10 13:08:22  terui
  WLのバージョン管理方法変更に伴う修正

  Revision 1.9  2004/07/09 11:18:34  seiki_masashi
  WMSP_WL_MlmeScan が bufSize を引数で取るように

  Revision 1.8  2004/07/09 10:37:16  yosizaki
  change WMSP_WL_MlmeDeAuthenticate( to use WMSP_CopyMacAddressSwap)

  Revision 1.7  2004/07/09 09:31:40  seiki_masashi
  cfm->header をきちんと埋めるように変更

  Revision 1.6  2004/07/09 08:06:19  seiki_masashi
  req->header.length を正しい値に

  Revision 1.5  2004/07/09 07:13:28  seiki_masashi
  fix bugs

  Revision 1.4  2004/07/09 05:51:17  seiki_masashi
  rsv の引数からの除去

  Revision 1.3  2004/07/09 05:36:43  seiki_masashi
  全てを書き直し

  Revision 1.2  2004/07/08 13:03:14  yada
  add Device Commands

  Revision 1.1  2004/07/08 10:10:16  terui
  WM7改造開始に伴う追加

  $NoKeywords: $
 *---------------------------------------------------------------------------*/


#include    "wmsp_private.h"

#define WMSPi_FillReserved6( buf )  \
                  do{               \
                        buf[0]=0;   \
                        buf[1]=0;   \
                        buf[2]=0;   \
                        buf[3]=0;   \
                        buf[4]=0;   \
                        buf[5]=0;   \
                  } while(0)

static WlCmdCfm *WMSPi_WL_NoArg(u16 *buf, u16 code, u16 cfmLength);

//================================================================================
//      MLME-REQUESTコマンド
//================================================================================

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MlmeReset

  Description:  MlmeReset コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                mib - ex: WL_CMDLABEL_RST_MIB_CLR

  Returns:      WlMlmeResetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlMlmeResetCfm *WMSP_WL_MlmeReset(u16 *buf, u16 mib)
{
    WlMlmeResetReq *req;
    WlMlmeResetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMlmeResetReq *)buf;

    req->header.code = WL_CMDCODE_MLME_RESET;
    req->header.length = 1;

    req->mib = mib;

    cfm = (WlMlmeResetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MlmePowerManagement

  Description:  MlmePowerManagement コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                pwrMgtMode - ex: WL_CMDLABEL_PMG_PS
                wakeUp - ex: WL_CMDLABEL_WAKEUP_NORMAL
                recieveDtims - ex: WL_CMDLABEL_RX_ALL_DTIM

  Returns:      WlMlmePowerManagementCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlMlmePowerManagementCfm *WMSP_WL_MlmePowerManagement(u16 *buf, u16 pwrMgtMode, u16 wakeUp,
                                                      u16 recieveDtims)
{
    WlMlmePowerManagementReq *req;
    WlMlmePowerManagementCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMlmePowerManagementReq *) buf;

    req->header.code = WL_CMDCODE_MLME_PWRMGT;
    req->header.length = 3;

    req->pwrMgtMode = pwrMgtMode;
    req->wakeUp = wakeUp;
    req->recieveDtims = recieveDtims;

    cfm = (WlMlmePowerManagementCfm *) WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MlmeScan

  Description:  MlmeScan コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                bufSize - buf のサイズ
                bssid[3] - ex: 0xffff, 0xffff, 0xffff (全BSSIDが対象)
                ssidLength - ex: 0 (全SSIDが対象)
                ssid[32] -
                scanType - ex: WL_CMDLABEL_SCAN_PASSIVE
                channelList[16] - スキャンするチャンネルのリスト, 使わない部分は 0 で埋めること
                maxChannelTime - ex: 200 = 200ms

  Returns:      WlMlmeScanCfm*
                ->resultCode
                ->bssDescCount
                ->bssDescList
 *---------------------------------------------------------------------------*/
WlMlmeScanCfm *WMSP_WL_MlmeScan(u16 *buf, u32 bufSize, u16 *bssid, u16 ssidLength, u8 *ssid,
                                u16 scanType, u8 *channelList, u16 maxChannelTime)
{
    WlMlmeScanReq *req;
    WlMlmeScanCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMlmeScanReq *)buf;

    req->header.code = WL_CMDCODE_MLME_SCAN;

#if SDK_VERSION_WL >= 20300
    req->header.length = 31;
#else
    req->header.length = 30;           // 1.06 のドキュメントは記述間違い
#endif

    MI_CpuCopy16(bssid, req->bssid, sizeof(u16) * 3);
    req->ssidLength = ssidLength;
    MI_CpuCopy16(ssid, req->ssid, sizeof(u8) * 32);
    req->scanType = scanType;
    MI_CpuCopy16(channelList, req->channelList, sizeof(u8) * 16);
    req->maxChannelTime = maxChannelTime;

#if SDK_VERSION_WL >= 20300
    // WL=2.03.00以降、BSSIDマスク指定が追加になったが
    // まだ使用していない。
    req->bssidMaskCount = 0;
#endif

    cfm = (WlMlmeScanCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length =
        (u16)(bufSize / 2 - (sizeof(WlMlmeScanReq) + 1) / 2 - (sizeof(WlCmdHeader) + 1) / 2);
//    cfm->header.length = (u16)(2 + (31 + WL_CalcHeaderLength(128)) * 1); // GameInfoの最大長128バイト

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MlmeJoin

  Description:  MlmeJoin コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                timeOut - ex: 1000 = 1000ms
                bssDesc - 

  Returns:      WlMlmeJoinCfm*
                ->resultCode
                ->statusCode
                ->peerMacAdrs[3]
 *---------------------------------------------------------------------------*/
WlMlmeJoinCfm *WMSP_WL_MlmeJoin(u16 *buf, u16 timeOut, WlBssDesc *bssDesc)
{
    WlMlmeJoinReq *req;
    WlMlmeJoinCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMlmeJoinReq *)buf;

    req->header.code = WL_CMDCODE_MLME_JOIN;
#if SDK_VERSION_WL < 17100
    req->header.length = 33;
#else
    req->header.length = 34;
#endif

    req->timeOut = timeOut;
    req->rsv = 0;
    MI_CpuCopy16(bssDesc, &(req->bssDesc), sizeof(WlBssDesc));

    cfm = (WlMlmeJoinCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 5;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MlmeAuthenticate

  Description:  MlmeAuthenticate コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                peerMacAdrs[3] - ex: WM7->status->parentMacAddress
                algorithm - ex: WL_CMDLABEL_AUTH_OPEN_SYSTEM
                timeOut - ex: 1000 = 1000ms

  Returns:      WlMlmeAuthenticateCfm*
                ->resultCode
                ->statusCode
                ->peerMacAdrs[3]
                ->algorithm
 *---------------------------------------------------------------------------*/
WlMlmeAuthenticateCfm *WMSP_WL_MlmeAuthenticate(u16 *buf, u16 *peerMacAdrs, u16 algorithm,
                                                u16 timeOut)
{
    WlMlmeAuthenticateReq *req;
    WlMlmeAuthenticateCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMlmeAuthenticateReq *) buf;

    req->header.code = WL_CMDCODE_MLME_AUTH;
    req->header.length = 5;

    MI_CpuCopy16(peerMacAdrs, req->peerMacAdrs, sizeof(u16) * 3);
    req->algorithm = algorithm;
    req->timeOut = timeOut;

    cfm = (WlMlmeAuthenticateCfm *) WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 6;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MlmeDeAuthenticate

  Description:  MlmeDeAuthenticate コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                peerMacAdrs[3] - ex:
                  if ( aid == 0 ) WM7->status->parentMacAddress
                  else WM7->status->childMacAddress[aid-1]
                reasonCode - ex: WL_CMDLABEL_RSN_DEAUTH_LEAVING

  Returns:      WlMlmeDeAuthenticateCfm*
                ->resultCode
                ->peerMacAdrs[3]
 *---------------------------------------------------------------------------*/
WlMlmeDeAuthenticateCfm *WMSP_WL_MlmeDeAuthenticate(u16 *buf, u16 *peerMacAdrs, u16 reasonCode)
{
    WlMlmeDeAuthenticateReq *req;
    WlMlmeDeAuthenticateCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMlmeDeAuthenticateReq *) buf;

    req->header.code = WL_CMDCODE_MLME_DEAUTH;
    req->header.length = 4;

    MI_CpuCopy16(peerMacAdrs, req->peerMacAdrs, sizeof(u16) * 3);
    req->reasonCode = reasonCode;

    cfm = (WlMlmeDeAuthenticateCfm *) WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 4;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MlmeAssociate

  Description:  MlmeAssociate コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                peerMacAdrs[3] - ex: WM7->status->parentMacAddress
                listenInterval - ex: 1
                timeOut - ex: 2000 = 2000ms

  Returns:      WlMlmeAssociateCfm*
                ->resultCode
                ->statusCode
                ->aid
 *---------------------------------------------------------------------------*/
WlMlmeAssociateCfm *WMSP_WL_MlmeAssociate(u16 *buf, u16 *peerMacAdrs, u16 listenInterval,
                                          u16 timeOut)
{
    WlMlmeAssociateReq *req;
    WlMlmeAssociateCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMlmeAssociateReq *) buf;

    req->header.code = WL_CMDCODE_MLME_ASS;
    req->header.length = 5;

    MI_CpuCopy16(peerMacAdrs, req->peerMacAdrs, sizeof(u16) * 3);
    req->listenInterval = listenInterval;
    req->timeOut = timeOut;

    cfm = (WlMlmeAssociateCfm *) WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 3;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MlmeReAssociate

  Description:  MlmeReAssociate コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                newApMacAdrs[3] -
                listenInterval -
                timeOut -

  Returns:      WlMlmeReAssociateCfm*
                ->resultCode
                ->statusCode
                ->aid
 *---------------------------------------------------------------------------*/
WlMlmeReAssociateCfm *WMSP_WL_MlmeReAssociate(u16 *buf, u16 *newApMacAdrs, u16 listenInterval,
                                              u16 timeOut)
{
    WlMlmeReAssociateReq *req;
    WlMlmeReAssociateCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMlmeReAssociateReq *) buf;

    req->header.code = WL_CMDCODE_MLME_REASS;
    req->header.length = 5;

    MI_CpuCopy16(newApMacAdrs, req->newApMacAdrs, sizeof(u16) * 3);
    req->listenInterval = listenInterval;
    req->timeOut = timeOut;

    cfm = (WlMlmeReAssociateCfm *) WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 3;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MlmeDisAssociate

  Description:  MlmeDisAssociate コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                peerMacAdrs[3] -
                reasonCode -

  Returns:      WlMlmeDisAssociateCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlMlmeDisAssociateCfm *WMSP_WL_MlmeDisAssociate(u16 *buf, u16 *peerMacAdrs, u16 reasonCode)
{
    WlMlmeDisAssociateReq *req;
    WlMlmeDisAssociateCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMlmeDisAssociateReq *) buf;

    req->header.code = WL_CMDCODE_MLME_DISASS;
    req->header.length = 4;

    MI_CpuCopy16(peerMacAdrs, req->peerMacAdrs, sizeof(u16) * 3);
    req->reasonCode = reasonCode;

    cfm = (WlMlmeDisAssociateCfm *) WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MlmeStart

  Description:  MlmeStart コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                ssidLength -
                ssid[32] -
                beaconPeriod - ex: 200 = 200TU
                dtimPeriod - ex: 1
                channel - ex: WM7->status->pparam.channel
                basicRateSet - ex: 3 = 1M | 2M
                supportRateSet - ex: 3 = 1M | 2M
                gameInfoLength -
                gameInfo -

  Returns:      WlMlmeStartCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlMlmeStartCfm *WMSP_WL_MlmeStart(u16 *buf, u16 ssidLength, u8 *ssid, u16 beaconPeriod,
                                  u16 dtimPeriod, u16 channel, u16 basicRateSet, u16 supportRateSet,
                                  u16 gameInfoLength, WMGameInfo *gameInfo)
{
    WlMlmeStartReq *req;
    WlMlmeStartCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMlmeStartReq *)buf;

    req->header.code = WL_CMDCODE_MLME_START;
    req->header.length = (u16)(23 + WL_CalcHeaderLength(gameInfoLength));

    req->ssidLength = ssidLength;
    MI_CpuCopy16(ssid, req->ssid, sizeof(u8) * 32);
    req->beaconPeriod = beaconPeriod;
    req->dtimPeriod = dtimPeriod;
    req->channel = channel;
    req->basicRateSet = basicRateSet;
    req->supportRateSet = supportRateSet;
    req->gameInfoLength = gameInfoLength;
    MI_CpuCopy16(gameInfo, req->gameInfo, gameInfoLength);

    cfm = (WlMlmeStartCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MlmeMeasureChannel

  Description:  MlmeMeasureChannel コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                rsv -
                ccaMode -
                edThreshold -
                measureTime -
                channelList[16] -

  Returns:      WlMlmeMeasureChannelCfm*
                ->resultCode
                ->reserved
                ->ccaBusyInfo[16]
 *---------------------------------------------------------------------------*/
WlMlmeMeasureChannelCfm *WMSP_WL_MlmeMeasureChannel(u16 *buf, u16 ccaMode, u16 edThreshold,
                                                    u16 measureTime, u8 *channelList)
{
    WlMlmeMeasureChannelReq *req;
    WlMlmeMeasureChannelCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMlmeMeasureChannelReq *) buf;

    req->header.code = WL_CMDCODE_MLME_MEASCH;
    req->header.length = 12;

    req->rsv = 0;
    req->ccaMode = ccaMode;
    req->edThreshold = edThreshold;
    req->measureTime = measureTime;
    MI_CpuCopy16(channelList, req->channelList, sizeof(u8) * 16);

    cfm = (WlMlmeMeasureChannelCfm *) WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 18;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

//================================================================================
//      MA-REQUESTコマンド
//================================================================================

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MaData

  Description:  MaData コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                frame - 別名 WMDcfRecvBuf, 呼び出し元で作ってください

  Returns:      WlMaDataCfm*
                ->resultCode
                ->txStatus
 *---------------------------------------------------------------------------*/
WlMaDataCfm *WMSP_WL_MaData(u16 *buf, WlTxFrame *frame)
{
    WlMaDataReq *req;
    WlMaDataCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMaDataReq *)buf;

    req->header.code = WL_CMDCODE_MA_DATA;
    req->header.length = 24;

    MI_CpuCopy16(frame, &(req->frame), sizeof(WlTxFrame));
    {
        WMDcfRecvBuf *pFrame = (WMDcfRecvBuf *)frame;
        // Reserved領域を0でクリア
        pFrame->rsv1[0] = 0;
        pFrame->rsv1[1] = 0;
        pFrame->rsv2[0] = 0;
        pFrame->rsv2[1] = 0;
        pFrame->rsv2[2] = 0;
        pFrame->rsv3[0] = 0;
        pFrame->rsv3[1] = 0;
        pFrame->rsv3[2] = 0;
        pFrame->rsv3[3] = 0;
        pFrame->rsv4[0] = 0;
        pFrame->rsv4[1] = 0;
        pFrame->rsv4[2] = 0;
        pFrame->rsv4[3] = 0;
    }

    cfm = (WlMaDataCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 2;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MaKeyData

  Description:  MaKeyData コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                length - 
                wmHeader - 
                keyDatap - 

  Returns:      WlMaKeyDataCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlMaKeyDataCfm *WMSP_WL_MaKeyData(u16 *buf, u16 length, u16 wmHeader, u16 *keyDatap)
{
    WlMaKeyDataReq *req;
    WlMaKeyDataCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMaKeyDataReq *)buf;

    req->header.code = WL_CMDCODE_MA_KEY;
    req->header.length = 4;

    req->length = length;
    req->wmHeader = wmHeader;
    req->keyDatap = keyDatap;

    cfm = (WlMaKeyDataCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MaMp

  Description:  MaMp コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                resume -
                retryLimit -
                txop -
                pollBitmap -
                tmptt -
                currTsf -
                dataLength -
                wmHeader -
                datap -

  Returns:      WlMaMpCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlMaMpCfm *WMSP_WL_MaMp(u16 *buf, u16 resume, u16 retryLimit, u16 txop, u16 pollBitmap, u16 tmptt,
                        u16 currTsf, u16 dataLength, u16 wmHeader, u16 *datap)
{
    WlMaMpReq *req;
    WlMaMpCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMaMpReq *)buf;

    req->header.code = WL_CMDCODE_MA_MP;
    req->header.length = 10;

    req->resume = resume;
    req->retryLimit = retryLimit;
    req->txop = txop;
    req->pollBitmap = pollBitmap;
    req->tmptt = tmptt;
    req->currTsf = currTsf;
    req->dataLength = dataLength;
    req->wmHeader = wmHeader;
    req->datap = datap;

    cfm = (WlMaMpCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

#if 0                                  // 仕様が定かではないのでコメントアウト.
/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MaTestData

  Description:  MaTestData コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                frame -

  Returns:      WlMaTestDataCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlMaTestDataCfm *WMSP_WL_MaTestData(u16 *buf, WlTestFrame *frame)
{
    WlMaTestDataReq *req;
    WlMaTestDataCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMaTestDataReq *)buf;

    req->header.code = WL_CMDCODE_MA_TESTDATA;
    req->header.length = (u16)(10 + WL_CalcHeaderLength(frame->length));        // ←ここの仕様を確認する必要があり

    MI_CpuCopy16(frame, &(req->frame), frame->length);
    frame->rsv1[0] = frame->rsv1[1] = frame->rsv1[2] = frame->rsv1[3] = 0;
    frame->rsv1[4] = frame->rsv1[5] = frame->rsv2[0] = frame->rsv2[1] = 0;
    frame->rsv2[2] = frame->rsv2[3] = frame->rsv2[4] = frame->rsv2[5] = 0;
    frame->rsv3[0] = frame->rsv3[1] = frame->rsv3[2] = frame->rsv3[3] = 0;
    frame->rsv3[4] = 0;

    cfm = (WlMaTestDataCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}
#endif

#if SDK_VERSION_WL >= 19600
/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_MaClearData

  Description:  MaClearData コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                flag - 消去するデータの種類を指定するビットマップ
                  0: KeyData, 1: MP, 2: Data, 3-15: reserved

  Returns:      WlMaClrDataCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlMaClearDataCfm *WMSP_WL_MaClearData(u16 *buf, u16 flag)
{
    WlMaClearDataReq *req;
    WlMaClearDataCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlMaClrDataReq *)buf;

    req->header.code = WL_CMDCODE_MA_CLRDATA;
    req->header.length = 1;

    req->flag = flag;

    cfm = (WlMaClearDataCfm *) WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}
#endif

//================================================================================
//      パラメータ設定コマンド
//================================================================================

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetAll

  Description:  ParamSetAll コマンドを発行する。

  Arguments:    req - あらかじめ設定する値を埋めておいた WlParamSetAllReq 構造体へのポインタ

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetAll(WlParamSetAllReq *req)
{
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(((u16 *)req));

    req->header.code = WL_CMDCODE_PARAM_SET_ALL;
    req->header.length = 72;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(((u16 *)req));

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetMacAddress

  Description:  ParamSetMacAddress コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                staMacAdrs[3] -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetMacAddress(u16 *buf, u16 *staMacAdrs)
{
    WlParamSetMacAddressReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetMacAddressReq *) buf;

    req->header.code = WL_CMDCODE_PARAM_SET_MAC_ADRS;
    req->header.length = 3;

    MI_CpuCopy16(staMacAdrs, req->staMacAdrs, sizeof(u16) * 3);

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetRetryLimit

  Description:  ParamSetRetryLimit コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                retryLimit -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetRetryLimit(u16 *buf, u16 retryLimit)
{
    WlParamSetRetryLimitReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetRetryLimitReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_RETRY_LIMIT;
    req->header.length = 1;

    req->retryLimit = retryLimit;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

#if SDK_VERSION_WL >= 15600
/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetEnableChannel

  Description:  ParamSetEnableChannel コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                enableChannel -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetEnableChannel(u16 *buf, u16 enableChannel)
{
    WlParamSetEnableChannelReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetEnableChannelReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_ENABLECHANNEL;
    req->header.length = 1;

    req->enableChannel = enableChannel;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}
#endif

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetMode

  Description:  ParamSetMode コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                mode -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetMode(u16 *buf, u16 mode)
{
    WlParamSetModeReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetModeReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_MODE;
    req->header.length = 1;

    req->mode = mode;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetRate

  Description:  ParamSetRate コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                rate -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetRate(u16 *buf, u16 rate)
{
    WlParamSetRateReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetRateReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_RATE;
    req->header.length = 1;

    req->rate = rate;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetWepMode

  Description:  ParamSetWepMode コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                wepMode -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetWepMode(u16 *buf, u16 wepMode)
{
    WlParamSetWepModeReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetWepModeReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_WEP_MODE;
    req->header.length = 1;

    req->wepMode = wepMode;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetWepKeyId

  Description:  ParamSetWepKeyId コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                wepKeyId -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetWepKeyId(u16 *buf, u16 wepKeyId)
{
    WlParamSetWepKeyIdReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetWepKeyIdReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_WEP_KEYID;
    req->header.length = 1;

    req->wepKeyId = wepKeyId;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetWepKey

  Description:  ParamSetWepKey コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                wepKey[20*4] -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetWepKey(u16 *buf, u8 *wepKey)
{
    WlParamSetWepKeyReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetWepKeyReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_WEP_KEY;
    req->header.length = 40;

    MI_CpuCopy16(wepKey, req->wepKey, sizeof(u8) * 20 * 4);

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetBeaconType

  Description:  ParamSetBeaconType コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                beaconType -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetBeaconType(u16 *buf, u16 beaconType)
{
    WlParamSetBeaconTypeReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetBeaconTypeReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_BEACON_TYPE;
    req->header.length = 1;

    req->beaconType = beaconType;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetProbeResponse

  Description:  ParamSetProbeResponse コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                probeRes -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetProbeResponse(u16 *buf, u16 probeRes)
{
    WlParamSetProbeResponseReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetProbeResponseReq *) buf;

    req->header.code = WL_CMDCODE_PARAM_SET_PROBE_RES;
    req->header.length = 1;

    req->probeRes = probeRes;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetBeaconLostThreshold

  Description:  ParamSetBeaconLostThreshold コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                beaconLostTh -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetBeaconLostThreshold(u16 *buf, u16 beaconLostTh)
{
    WlParamSetBeaconLostThresholdReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetBeaconLostThresholdReq *) buf;

    req->header.code = WL_CMDCODE_PARAM_SET_BEACON_LOST;
    req->header.length = 1;

    req->beaconLostTh = beaconLostTh;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetActiveZone

  Description:  ParamSetActiveZone コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                activeZoneTime -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetActiveZone(u16 *buf, u16 activeZoneTime)
{
    WlParamSetActiveZoneReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetActiveZoneReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_ACTIVE_ZONE;
    req->header.length = 1;

    req->activeZoneTime = activeZoneTime;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetSsidMask

  Description:  ParamSetSsidMask コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                mask[32] - ex: 0xff x 32 = SSID のマッチングテストを行わない

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetSsidMask(u16 *buf, u8 *mask)
{
    WlParamSetSsidMaskReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetSsidMaskReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_SSID_MASK;
    req->header.length = 16;

    MI_CpuCopy16(mask, req->mask, sizeof(u8) * 32);

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetPreambleType

  Description:  ParamSetPreambleType コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                type -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetPreambleType(u16 *buf, u16 type)
{
    WlParamSetPreambleTypeReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetPreambleTypeReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_PREAMBLE_TYPE;
    req->header.length = 1;

    req->type = type;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetAuthenticationAlgorithm

  Description:  ParamSetAuthenticationAlgorithm コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                type -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetAuthenticationAlgorithm(u16 *buf, u16 type)
{
    WlParamSetAuthenticationAlgorithmReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetAuthenticationAlgorithmReq *) buf;

    req->header.code = WL_CMDCODE_PARAM_SET_AUTHALGO;
    req->header.length = 1;

    req->type = type;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetCCAModeEDThreshold

  Description:  ParamSetCCAModeEDThreshold コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                ccaMode -
                edThreshold -
                agcLimit -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
#if  ( SDK_VERSION_WL >= 24900 )
WlParamSetCfm *WMSP_WL_ParamSetCCAModeEDThreshold(u16 *buf, u16 ccaMode, u16 edThreshold,
                                                  u16 agcLimit)
{
    WlParamSetCCAModeEDThresholdReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetCCAModeEDThReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_CCAMODE;
    req->header.length = 3;

    req->ccaMode = ccaMode;
    req->edThreshold = edThreshold;

    req->agcLimit = agcLimit;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}
#else
WlParamSetCfm *WMSP_WL_ParamSetCCAModeEDThreshold(u16 *buf, u16 ccaMode, u16 edThreshold)
{
    WlParamSetCCAModeEDThresholdReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetCCAModeEDThReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_CCAMODE;
    req->header.length = 3;

    req->ccaMode = ccaMode;
    req->edThreshold = edThreshold;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}
#endif

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetLifeTime

  Description:  ParamSetLifeTime コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                tableNumber -
                camLifeTime -
                frameLifeTime -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetLifeTime(u16 *buf, u16 tableNumber, u16 camLifeTime,
                                        u16 frameLifeTime)
{
    WlParamSetLifeTimeReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetLifeTimeReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_LIFETIME;
    req->header.length = 3;

    req->tableNumber = tableNumber;
    req->camLifeTime = camLifeTime;
    req->frameLifeTime = frameLifeTime;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetMaxConnectableChild

  Description:  ParamSetMaxConnectableChild コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                count -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetMaxConnectableChild(u16 *buf, u16 count)
{
    WlParamSetMaxConnectableChildReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetMaxConnectableChildReq *) buf;

    req->header.code = WL_CMDCODE_PARAM_SET_MAXCONN;
    req->header.length = 1;

    req->count = count;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetMainAntenna

  Description:  ParamSetMainAntenna コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                mainAntenna -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetMainAntenna(u16 *buf, u16 mainAntenna)
{
    WlParamSetMainAntennaReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetMainAntennaReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_MAIN_ANTENNA;
    req->header.length = 1;

    req->mainAntenna = mainAntenna;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetDiversity

  Description:  ParamSetDiversity コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                diversity -
                useAntenna -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetDiversity(u16 *buf, u16 diversity, u16 useAntenna)
{
    WlParamSetDiversityReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetDiversityReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_DIVERSITY;
    req->header.length = 2;

    req->diversity = diversity;
    req->useAntenna = useAntenna;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetBeaconSendRecvInd

  Description:  ParamSetBeaconSendRecvInd コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                enableMessage -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetBeaconSendRecvInd(u16 *buf, u16 enableMessage)
{
    WlParamSetBeaconSendRecvIndReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetBeaconSendRecvIndReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_BCNTXRX_IND;
    req->header.length = 1;

    req->enableMessage = enableMessage;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

#if SDK_VERSION_WL >= 25700
/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetNullKeyResponseMode

  Description:  ParamSetNullKeyResponseMode コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                mode -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetNullKeyResponseMode(u16 *buf, u16 mode)
{
    WlParamSetNullKeyModeReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetNullKeyModeReq *) buf;

    req->header.code = WL_CMDCODE_PARAM_SET_NULLKEYMODE;
    req->header.length = 1;

    req->mode = mode;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}
#endif

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetBssid

  Description:  ParamSetBssid コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                bssid[3] -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetBssid(u16 *buf, u16 *bssid)
{
    WlParamSetBssidReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetBssidReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_BSSID;
    req->header.length = 3;

    MI_CpuCopy16(bssid, req->bssid, sizeof(u16) * 3);

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetSsid

  Description:  ParamSetSsid コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                ssidLength -
                ssid[32] -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetSsid(u16 *buf, u16 ssidLength, u8 *ssid)
{
    WlParamSetSsidReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetSsidReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_SSID;
    req->header.length = 17;

    req->ssidLength = ssidLength;
    MI_CpuCopy16(ssid, req->ssid, sizeof(u8) * 32);

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetBeaconPeriod

  Description:  ParamSetBeaconPeriod コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                beaconPeriod -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetBeaconPeriod(u16 *buf, u16 beaconPeriod)
{
    WlParamSetBeaconPeriodReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetBeaconPeriodReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_BEACON_PERIOD;
    req->header.length = 1;

    req->beaconPeriod = beaconPeriod;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetDtimPeriod

  Description:  ParamSetDtimPeriod コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                dtimPeriod -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetDtimPeriod(u16 *buf, u16 dtimPeriod)
{
    WlParamSetDtimPeriodReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetDtimPeriodReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_DTIM_PERIOD;
    req->header.length = 1;

    req->dtimPeriod = dtimPeriod;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetInterval

  Description:  ParamSetInterval コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                listenInterval -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetInterval(u16 *buf, u16 listenInterval)
{
    WlParamSetIntervalReq *req;
    WlParamSetCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetIntervalReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_LISTEN_INT;
    req->header.length = 1;

    req->listenInterval = listenInterval;

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamSetGameInfo

  Description:  ParamSetGameInfo コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                gameInfoLength -
                gameInfo[1] -

  Returns:      WlParamSetCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlParamSetCfm *WMSP_WL_ParamSetGameInfo(u16 *buf, u16 gameInfoLength, u16 *gameInfo)
{
    WlParamSetGameInfoReq *req;
    WlParamSetCfm *cfm;
    WMSPWork *sys = WMSP_GetSystemWork();

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlParamSetGameInfoReq *)buf;

    req->header.code = WL_CMDCODE_PARAM_SET_GAME_INFO;
    req->header.length = (u16)(1 + WL_CalcHeaderLength(gameInfoLength));
    req->gameInfoLength = gameInfoLength;
    MI_CpuCopy16(gameInfo, req->gameInfo, gameInfoLength);

    cfm = (WlParamSetCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

//================================================================================
//      パラメータ取得コマンド
//================================================================================

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetAll

  Description:  ParamGetAll コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetAllCfm*
                ->resultCode
                ->staMacAdrs[3]
                ->retryLimit
                ->enableChannel
                ->channel
                ->mode
                ->rate
                ->wepMode
                ->wepKeyId
                ->beaconType
                ->probeRes
                ->beaconLostTh
                ->activeZoneTime
                ->ssidMask[32]
                ->preambleType
                ->authAlgo
 *---------------------------------------------------------------------------*/
WlParamGetAllCfm *WMSP_WL_ParamGetAll(u16 *buf)
{
    return (WlParamGetAllCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_ALL, 33);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetMacAddress

  Description:  ParamGetMacAddress コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetMacAddressCfm*
                ->resultCode
                ->staMacAdrs[3]
 *---------------------------------------------------------------------------*/
WlParamGetMacAddressCfm *WMSP_WL_ParamGetMacAddress(u16 *buf)
{
    return (WlParamGetMacAddressCfm *) WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_MAC_ADRS, 4);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetRetryLimit

  Description:  ParamGetRetryLimit コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetRetryLimitCfm*
                ->resultCode
                ->retryLimit
 *---------------------------------------------------------------------------*/
WlParamGetRetryLimitCfm *WMSP_WL_ParamGetRetryLimit(u16 *buf)
{
    return (WlParamGetRetryLimitCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_RETRY_LIMIT, 2);
}

#if SDK_VERSION_WL >= 15600
/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetEnableChannel

  Description:  ParamGetEnableChannel コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetEnableChannelCfm*
                ->resultCode
                ->enableChannel
                ->channel
 *---------------------------------------------------------------------------*/
WlParamGetEnableChannelCfm *WMSP_WL_ParamGetEnableChannel(u16 *buf)
{
    return (WlParamGetEnableChannelCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_ENABLECHANNEL, 3);
}
#endif

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetMode

  Description:  ParamGetMode コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetModeCfm*
                ->resultCode
                ->mode
 *---------------------------------------------------------------------------*/
WlParamGetModeCfm *WMSP_WL_ParamGetMode(u16 *buf)
{
    return (WlParamGetModeCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_MODE, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetRate

  Description:  ParamGetRate コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetRateCfm*
                ->resultCode
                ->rate
 *---------------------------------------------------------------------------*/
WlParamGetRateCfm *WMSP_WL_ParamGetRate(u16 *buf)
{
    return (WlParamGetRateCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_RATE, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetWepMode

  Description:  ParamGetWepMode コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetWepModeCfm*
                ->resultCode
                ->wepMode
 *---------------------------------------------------------------------------*/
WlParamGetWepModeCfm *WMSP_WL_ParamGetWepMode(u16 *buf)
{
    return (WlParamGetWepModeCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_WEP_MODE, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetWepKeyId

  Description:  ParamGetWepKeyId コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetWepKeyIdCfm*
                ->resultCode
                ->wepKeyId
 *---------------------------------------------------------------------------*/
WlParamGetWepKeyIdCfm *WMSP_WL_ParamGetWepKeyId(u16 *buf)
{
    return (WlParamGetWepKeyIdCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_WEP_KEYID, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetBeaconType

  Description:  ParamGetBeaconType コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetBeaconTypeCfm*
                ->resultCode
                ->beaconType
 *---------------------------------------------------------------------------*/
WlParamGetBeaconTypeCfm *WMSP_WL_ParamGetBeaconType(u16 *buf)
{
    return (WlParamGetBeaconTypeCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_BEACON_TYPE, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetProbeResponse

  Description:  ParamGetProbeResponse コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetProbeResponseCfm*
                ->resultCode
                ->probe
 *---------------------------------------------------------------------------*/
WlParamGetProbeResponseCfm *WMSP_WL_ParamGetProbeResponse(u16 *buf)
{
    return (WlParamGetProbeResponseCfm *) WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_PROBE_RES, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetBeaconLostThreshold

  Description:  ParamGetBeaconLostThreshold コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetBeaconLostThresholdCfm*
                ->resultCode
                ->beaconLostTh
 *---------------------------------------------------------------------------*/
WlParamGetBeaconLostThresholdCfm *WMSP_WL_ParamGetBeaconLostThreshold(u16 *buf)
{
    return (WlParamGetBeaconLostThresholdCfm *) WMSPi_WL_NoArg(buf,
                                                               WL_CMDCODE_PARAM_GET_BEACON_LOST, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetActiveZone

  Description:  ParamGetActiveZone コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetActiveZoneCfm*
                ->resultCode
                ->activeZoneTime
 *---------------------------------------------------------------------------*/
WlParamGetActiveZoneCfm *WMSP_WL_ParamGetActiveZone(u16 *buf)
{
    return (WlParamGetActiveZoneCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_ACTIVE_ZONE, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetSsidMask

  Description:  ParamGetSsidMask コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetSsidMaskCfm*
                ->resultCode
                ->mask[32]
 *---------------------------------------------------------------------------*/
WlParamGetSsidMaskCfm *WMSP_WL_ParamGetSsidMask(u16 *buf)
{
    return (WlParamGetSsidMaskCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_SSID_MASK, 17);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetPreambleType

  Description:  ParamGetPreambleType コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetPreambleTypeCfm*
                ->resultCode
                ->type
 *---------------------------------------------------------------------------*/
WlParamGetPreambleTypeCfm *WMSP_WL_ParamGetPreambleType(u16 *buf)
{
    return (WlParamGetPreambleTypeCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_PREAMBLE_TYPE, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetAuthenticationAlgorithm

  Description:  ParamGetAuthenticationAlgorithm コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetAuthenticationAlgorithmCfm*
                ->resultCode
                ->type
 *---------------------------------------------------------------------------*/
WlParamGetAuthenticationAlgorithmCfm *WMSP_WL_ParamGetAuthenticationAlgorithm(u16 *buf)
{
    return (WlParamGetAuthenticationAlgorithmCfm *) WMSPi_WL_NoArg(buf,
                                                                   WL_CMDCODE_PARAM_GET_AUTHALGO,
                                                                   2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetCCAModeEDThreshold

  Description:  ParamGetCCAModeEDThreshold コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetCCAModeEDThresholdCfm*
                ->resultCode
                ->ccaMode
                ->edThreshold
                ->agcLimit
 *---------------------------------------------------------------------------*/
WlParamGetCCAModeEDThCfm *WMSP_WL_ParamGetCCAModeEDThreshold(u16 *buf)
{
    return (WlParamGetCCAModeEDThCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_CCAMODE, 4);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetMaxConnectableChild

  Description:  ParamGetMaxConnectableChild コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetMaxConnectableChildCfm*
                ->resultCode
                ->count
 *---------------------------------------------------------------------------*/
WlParamGetMaxConnectableChildCfm *WMSP_WL_ParamGetMaxConnectableChild(u16 *buf)
{
    return (WlParamGetMaxConnectableChildCfm *) WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_MAXCONN,
                                                               2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetMainAntenna

  Description:  ParamGetMainAntenna コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetMainAntennaCfm*
                ->resultCode
                ->mainAntenna
 *---------------------------------------------------------------------------*/
WlParamGetMainAntennaCfm *WMSP_WL_ParamGetMainAntenna(u16 *buf)
{
    return (WlParamGetMainAntennaCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_MAIN_ANTENNA, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetDiversity

  Description:  ParamGetDiversity コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetDiversityCfm*
                ->resultCode
                ->diversity
                ->useAntenna
 *---------------------------------------------------------------------------*/
WlParamGetDiversityCfm *WMSP_WL_ParamGetDiversity(u16 *buf)
{
    return (WlParamGetDiversityCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_DIVERSITY, 3);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetBeaconSendRecvInd

  Description:  ParamGetBeaconSendRecvInd コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetBeaconSendRecvIndCfm*
                ->resultCode
                ->enableMessage
 *---------------------------------------------------------------------------*/
WlParamGetBeaconSendRecvIndCfm *WMSP_WL_ParamGetBeaconSendRecvInd(u16 *buf)
{
    return (WlParamGetBeaconSendRecvIndCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_BCNTXRX_IND,
                                                            2);
}

#if SDK_VERSION_WL >= 25700
/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetNullKeyMode

  Description:  ParamGetNullKeyMode コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetNullKeyModeCfm*
                ->resultCode
                ->mode
 *---------------------------------------------------------------------------*/
WlParamGetNullKeyModeCfm *WMSP_WL_ParamGetNullKeyModeCfm(u16 *buf)
{
    return (WlParamGetNullKeyModeCfm *) WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_NULLKEYMODE, 2);
}
#endif

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetBssid

  Description:  ParamGetBssid コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetBssidCfm*
                ->resultCode
                ->bssid[3]
 *---------------------------------------------------------------------------*/
WlParamGetBssidCfm *WMSP_WL_ParamGetBssid(u16 *buf)
{
    return (WlParamGetBssidCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_BSSID, 4);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetSsid

  Description:  ParamGetSsid コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetSsidCfm*
                ->resultCode
                ->ssidLength
                ->ssid[32]
 *---------------------------------------------------------------------------*/
WlParamGetSsidCfm *WMSP_WL_ParamGetSsid(u16 *buf)
{
    return (WlParamGetSsidCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_SSID, 18);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetBeaconPeriod

  Description:  ParamGetBeaconPeriod コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetBeaconPeriodCfm*
                ->resultCode
                ->beaconPeriod
 *---------------------------------------------------------------------------*/
WlParamGetBeaconPeriodCfm *WMSP_WL_ParamGetBeaconPeriod(u16 *buf)
{
    return (WlParamGetBeaconPeriodCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_BEACON_PERIOD, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetDtimPeriod

  Description:  ParamGetDtimPeriod コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetDtimPeriodCfm*
                ->resultCode
                ->dtimPeriond
 *---------------------------------------------------------------------------*/
WlParamGetDtimPeriodCfm *WMSP_WL_ParamGetDtimPeriod(u16 *buf)
{
    return (WlParamGetDtimPeriodCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_DTIM_PERIOD, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetInterval

  Description:  ParamGetInterval コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetIntervalCfm*
                ->resultCode
                ->listenInterval
 *---------------------------------------------------------------------------*/
WlParamGetIntervalCfm *WMSP_WL_ParamGetInterval(u16 *buf)
{
    return (WlParamGetIntervalCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_LISTEN_INT, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_ParamGetGameInfo

  Description:  ParamGetGameInfo コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlParamGetGameInfoCfm*
                ->resultCode
                ->gameInfoLength
                ->gameInfo[1]
 *---------------------------------------------------------------------------*/
WlParamGetGameInfoCfm *WMSP_WL_ParamGetGameInfo(u16 *buf)
{
    return (WlParamGetGameInfoCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_PARAM_GET_GAME_INFO, 2 + WL_CalcHeaderLength(128));  // GameInfoの最大長128バイト
}

//================================================================================
//      デバイスコマンド
//================================================================================

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_DevShutdown

  Description:  DevShutdown コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlDevShutdownCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlDevShutdownCfm *WMSP_WL_DevShutdown(u16 *buf)
{
    return (WlDevShutdownCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_DEV_SHUTDOWN, 1);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_DevIdle

  Description:  DevIdle コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlDevIdleCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlDevIdleCfm *WMSP_WL_DevIdle(u16 *buf)
{
    return (WlDevIdleCfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_DEV_IDLE, 1);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_DevClass1

  Description:  DevClass1 コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlDevClass1Cfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlDevClass1Cfm *WMSP_WL_DevClass1(u16 *buf)
{
    return (WlDevClass1Cfm *)WMSPi_WL_NoArg(buf, WL_CMDCODE_DEV_CLASS1, 1);
}

#if SDK_VERSION_WL < 15600
/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_DevIfc

  Description:  DevIfc コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlDevIfcCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlDevIfcCfm *WMSP_WL_DevIfc(u16 *buf)
{
    WlDevIfcReq *req;
    WlDevIfcCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlDevIfcReq *) buf;

    req->header.code = WL_CMDCODE_DEV_IFC;
    req->header.length = 8;

    cfm = (WlDevIfcCfm *) WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}
#else
/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_DevRestart

  Description:  DevRestart コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlDevRestartCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlDevRestartCfm *WMSP_WL_DevRestart(u16 *buf)
{
    return (WlDevRestartCfm *) WMSPi_WL_NoArg(buf, WL_CMDCODE_DEV_REBOOT, 1);
}
#endif

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_DevSetInitializeWirelessCounter

  Description:  DevSetInitializeWirelessCounter コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlDevSetInitializeWirelessCounterCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlDevSetInitializeWirelessCounterCfm *WMSP_WL_DevSetInitializeWirelessCounter(u16 *buf)
{
    return (WlDevSetInitializeWirelessCounterCfm *) WMSPi_WL_NoArg(buf, WL_CMDCODE_DEV_INIT_INFO,
                                                                   1);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_DevGetVersion

  Description:  DevGetVersion コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlDevGetVersionCfm*
                ->resultCode
                ->wlVersion[8]
                ->macVersion
                ->bbpVersion[2]
                ->rfVersion
 *---------------------------------------------------------------------------*/
WlDevGetVersionCfm *WMSP_WL_DevGetVersion(u16 *buf)
{
    return (WlDevGetVersionCfm *) WMSPi_WL_NoArg(buf, WL_CMDCODE_DEV_GET_VERINFO, 9);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_DevGetWirelessCounter

  Description:  DevGetWirelessCounter コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlDevGetWirelessCounterCfm*
                ->resultCode
                ->rsv1
                ->counter
 *---------------------------------------------------------------------------*/
WlDevGetWirelessCounterCfm *WMSP_WL_DevGetWirelessCounter(u16 *buf)
{
#if SDK_VERSION_WL >= 16700
    return (WlDevGetWirelessCounterCfm *) WMSPi_WL_NoArg(buf, WL_CMDCODE_DEV_GET_INFO, 92);
#else
    return (WlDevGetWirelessCounterCfm *) WMSPi_WL_NoArg(buf, WL_CMDCODE_DEV_GET_INFO, 96);
#endif
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_DevGetStationState

  Description:  DevGetStationState コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。

  Returns:      WlDevGetStationStateCfm*
                ->resultCode
                ->state
 *---------------------------------------------------------------------------*/
WlDevGetStationStateCfm *WMSP_WL_DevGetStationState(u16 *buf)
{
    return (WlDevGetStationStateCfm *) WMSPi_WL_NoArg(buf, WL_CMDCODE_DEV_GET_STATE, 2);
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_DevTestSignal

  Description:  DevTestSignal コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                control -
                signal -
                rate -
                channel -

  Returns:      WlDevTestSignalCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlDevTestSignalCfm *WMSP_WL_DevTestSignal(u16 *buf, u16 control, u16 signal, u16 rate, u16 channel)
{
    WlDevTestSignalReq *req;
    WlDevTestSignalCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlDevTestSignalReq *)buf;

    req->header.code = WL_CMDCODE_DEV_TEST_SIGNAL;
    req->header.length = 4;

    req->control = control;
    req->signal = signal;
    req->rate = rate;
    req->channel = channel;

    cfm = (WlDevTestSignalCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

#if SDK_VERSION_WL >= 26600
/*---------------------------------------------------------------------------*
  Name:         WMSP_WL_DevTestRx

  Description:  DevTestRx コマンドを発行する。

  Arguments:    buf - コマンド編集用バッファのアドレス。
                control -
                channel -

  Returns:      WlDevTestSignalCfm*
                ->resultCode
 *---------------------------------------------------------------------------*/
WlDevTestRxCfm *WMSP_WL_DevTestRx(u16 *buf, u16 control, u16 channel)
{
    WlDevTestRxReq *req;
    WlDevTestRxCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlDevTestRxReq *) buf;

    req->header.code = WL_CMDCODE_DEV_TEST_RX;
    req->header.length = 2;

    req->control = control;
    req->channel = channel;

    cfm = (WlDevTestRxCfm *) WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = 1;

    (void)WMSP_WlRequest(buf);

    return cfm;
}
#endif






//================================================================================
//      ユーティリティ関数
//================================================================================

static WlCmdCfm *WMSPi_WL_NoArg(u16 *buf, u16 code, u16 cfmLength)
{
    WlCmdReq *req;
    WlCmdCfm *cfm;

    // fill reserved area
    WMSPi_FillReserved6(buf);

    req = (WlCmdReq *)buf;

    req->header.code = code;
    req->header.length = 0;

    cfm = (WlCmdCfm *)WL_CalcConfirmPointer(req);
    cfm->header.code = req->header.code;
    cfm->header.length = cfmLength;

    (void)WMSP_WlRequest(buf);

    return cfm;
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
