//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library コマンド定義ファイル
//   _____________________________________________________________________
//  |                                                                     |
//  |  Copyright (C) 2003 Mitsumi electric co,. ltd. All Rights Reserved. |
//  |  This software contains the valuable trade secrets of Mitsumi.      |
//  |  The software is protected under copyright laws as an unpublished   |
//  |  work of Mitsumi. Notice is for informational purposes only and     |
//  |  does not imply publication. The user of this software may make     |
//  |  copies of the software for use with parts manufactured by Mitsumi  |
//  |  or under license from Mitsumi and for no other use.                |
//  |_____________________________________________________________________|
//
//  Manually generated revision history:
//  DATE:       NAME:    WHAT CHANGED:
//  08/27/2003	Seyama   first
//	09/08/2003	Seto	 Add WMTst Code 
//  09/12/2003  Seyama   MA.Confirm、MA.Indicateのcode値を修正
//  09/19/2003	Seyama   MA-MpEnd構造体追加
//  10/22/2003  Seyama   MLME-Start.RequestにRateSetを追加
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__WLCMD_H_
#define	__WLCMD_H_


//-------------------------------------------------
//  Need Include files
//-------------------------------------------------
#include "WlFrame.h"
#include "WlBuf.h"

//-------------------------------------------------
//  Confirmのポインタ計算マクロ
//-------------------------------------------------
#define	WL_CalcHeaderLength(_len_)	((_len_+1)/2)
#define	WL_CalcConfirmPointer(_p_)	((u32)_p_ + ((WlCmdReq*)_p_)->header.length*2 + 12+4)

//-------------------------------------------------
//  Wireless Library 予約領域サイズ
//-------------------------------------------------
#define	WL_RSV	(12/2)

//-------------------------------------------------
//  Wireless Library コマンド用構造体の定義
//-------------------------------------------------
//+++++++++++++++++++++++++++++++++
//  共通構造体
//+++++++++++++++++++++++++++++++++
// ヘッダ情報
typedef	struct
{
	u16		code;
	u16		length;
} WlCmdHeader;

// BSSDescription
typedef	struct
{
	u16		length;
	u16		rssi;
	u16		bssid[3];
	u16		ssidLength;
	u8		ssid[32];
	u16		capaInfo;
	struct
	{
		u16	basic;
		u16	support;
	} rateSet;
	u16		beaconPeriod;
	u16		dtimPeriod;
	u16		channel;
	u16		cfpPeriod;
	u16		cfpMaxDuration;
	u16		gameInfoLength;
	u16		otherElementCount;
	union _element
	{
		u8		gameInfo[4];
		u8		otherElement[4];
	};
} WlBssDesc;

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//  MLMEグループ
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//  MLME-Requestグループ
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//---------------------------------
// MLME-Reset.Request/Confirm
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				mib;
} WlMlmeResetReq;

// MLME-Reset.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlMlmeResetCfm;


//---------------------------------
// MLME-PowerManagement.Request/Confirm
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				pwrMgtMode;
	u16				wakeUp;
	u16				recieveDtims;
} WlMlmePowerMgtReq;

// MLME-PowerManagement.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlMlmePowerMgtCfm;


//---------------------------------
// MLME-Scan.Request/Confirm
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				bssid[3];
	u16				ssidLength;
	u8				ssid[32];
	u16				scanType;
	u8				channelList[16];
	u16				maxChannelTime;
	u16				bssidMaskCount;
	u16				bssidMask[3];
} WlMlmeScanReq;

// MLME-Scan.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
	u16				foundMap;
	u16				bssDescCount;
	WlBssDesc		bssDescList[1];

} WlMlmeScanCfm;


//---------------------------------
// MLME-Join.Request/Confirm
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				timeOut;
	u16				rsv;
	WlBssDesc		bssDesc;
} WlMlmeJoinReq;

// MLME-Join.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
	u16				statusCode;
	u16				peerMacAdrs[3];
} WlMlmeJoinCfm;


//---------------------------------
// MLME-Authenticate.Request/Confirm
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				peerMacAdrs[3];
	u16				algorithm;
	u16				timeOut;
} WlMlmeAuthReq;

// MLME-Authenticate.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
	u16				statusCode;
	u16				peerMacAdrs[3];
	u16				algorithm;
} WlMlmeAuthCfm;


//---------------------------------
// MLME-DeAuthenticate.Request/Confirm
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				peerMacAdrs[3];
	u16				reasonCode;
} WlMlmeDeAuthReq;

// MLME-DeAuthenticate.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				peerMacAdrs[3];
} WlMlmeDeAuthCfm;


//---------------------------------
// MLME-Associate.Request/Confirm
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				peerMacAdrs[3];
	u16				listenInterval;
	u16				timeOut;
} WlMlmeAssReq;

// MLME-Associate.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				statusCode;
	u16				aid;
} WlMlmeAssCfm;


//---------------------------------
// MLME-ReAssociate.Request/Confirm
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				newApMacAdrs[3];
	u16				listenInterval;
	u16				timeOut;
} WlMlmeReAssReq;

// MLME-ReAssociate.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				statusCode;
	u16				aid;
} WlMlmeReAssCfm;


//---------------------------------
// MLME-DisAssociate.Request/Confirm
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				peerMacAdrs[3];
	u16				reasonCode;
} WlMlmeDisAssReq;

// MLME-DisAssociate.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlMlmeDisAssCfm;


//---------------------------------
// MLME-Start.Request/Confirm
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				ssidLength;
	u8				ssid[32];
	u16				beaconPeriod;
	u16				dtimPeriod;
	u16				channel;
	u16				basicRateSet;
	u16				supportRateSet;
	u16				gameInfoLength;
	u8				gameInfo[2];
} WlMlmeStartReq;

// MLME-Start.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlMlmeStartCfm;


//---------------------------------
// MLME-MeasureChannel.Request/Confirm
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				rsv;
	u16				ccaMode;
	u16				edThreshold;
	u16				measureTime;
	u8				channelList[16];
} WlMlmeMeasChanReq;

// MLME-MeasureChannel.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				reserved;
	u16				ccaBusyInfo[16];
} WlMlmeMeasChanCfm;




//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//  MLME-Indicationグループ
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//---------------------------------
// MLME-Authenticate.Indication
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				peerMacAdrs[3];
	u16				algorithm;
} WlMlmeAuthInd;

//---------------------------------
// MLME-DeAuthenticate.Indication
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				peerMacAdrs[3];
	u16				reasonCode;
} WlMlmeDeAuthInd;

//---------------------------------
// MLME-Associate.Indication
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				peerMacAdrs[3];
	u16				aid;
	u16				ssidLength;
	u8				ssid[32];
} WlMlmeAssInd;

//---------------------------------
// MLME-ReAssociate.Indication
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				peerMacAdrs[3];
	u16				aid;
	u16				ssidLength;
	u8				ssid[32];
} WlMlmeReAssInd;

//---------------------------------
// MLME-DisAssociate.Indication
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				peerMacAdrs[3];
	u16				reasonCode;
} WlMlmeDisAssInd;

//---------------------------------
// MLME-BeaconLost.Indication
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				apMacAdrs[3];
} WlMlmeBeaconLostInd;

//---------------------------------
// MLME-BeaconSend.Indication
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;
} WlMlmeBeaconSendInd;

//---------------------------------
// MLME-BeaconRecv.Indication
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				reserved1[3];
	u16				gameInfoLength;

	u16				reserved2[3];
	u8				rate;
	u8				rssi;

	u16				reserved3[4];
	u16				reserved4[3];

	u16				srcMacAdrs[3];
	u16				reserved5[4];

	u16				gameInfo[1];
} WlMlmeBeaconRecvInd;




//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//  MAグループ
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//  MA-Requestグループ
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//---------------------------------
// MA-Data.Request
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	WlTxFrame		frame;
} WlMaDataReq;

// MA-Data.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
	u16				txStatus;
} WlMaDataCfm;


//---------------------------------
// MA-KeyData.Request
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				length;
	u16				wmHeader;
	u16*			keyDatap;
} WlMaKeyDataReq;

// MA-KeyData.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlMaKeyDataCfm;


//---------------------------------
// MA-MP.Request
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				resume;
	u16				retryLimit;
	u16				txop;
	u16				pollBitmap;
	u16				tmptt;
	u16				currTsf;
	u16				dataLength;
	u16				wmHeader;
	u16*			datap;
} WlMaMpReq;

// MA-MP.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlMaMpCfm;

//---------------------------------
// MA-TestData.Request
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	WlTestFrame		frame;
} WlMaTestDataReq;

// MA-TestData.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlMaTestDataCfm;


//---------------------------------
// MA-ClrData.Request
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				flag;
} WlMaClrDataReq;

// MA-ClrData.Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlMaClrDataCfm;

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//  MA-Indicationグループ
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//---------------------------------
// MA-Data.Indication
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	WlRxFrame		frame;
} WlMaDataInd;

//---------------------------------
// MA-MP.Indication
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	WlRxMpFrame		frame;
} WlMaMpInd;

//---------------------------------
// MA-MPEND.Indication
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	WlMpKey			mpKey;
} WlMaMpEndInd;

//---------------------------------
// MA-MPACK.Indication
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	WlRxMpAckFrame	ack;
} WlMaMpAckInd;

//---------------------------------
// MA-FATALERR.Indication
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				errCode;
} WlMaFatalErrInd;



//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//  パラメータグループ
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//  設定グループ (要求)
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//---------------------------------
// 全パラメータ設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				staMacAdrs[3];
	u16				retryLimit;
	u16				enableChannel;
	u16				rsv;
	u16				mode;
	u16				rate;
	u16				wepMode;
	u16				wepKeyId;
	u16				wepKey[4][10];
	u16				beaconType;
	u16				probeRes;
	u16				beaconLostTh;
	u16				activeZoneTime;
	u8				ssidMask[32];
	u16				preambleType;
	u16				authAlgo;
} WlParamSetAllReq;

//---------------------------------
// MACアドレス設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				staMacAdrs[3];
} WlParamSetMacAdrsReq;

//---------------------------------
// リトライ数設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				retryLimit;
} WlParamSetRetryLimitReq;

//---------------------------------
// 利用可能チャンネル設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				enableChannel;
} WlParamSetEnableChannelReq;

//---------------------------------
// 動作モード設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				mode;
} WlParamSetModeReq;

//---------------------------------
// 通信速度設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				rate;
} WlParamSetRateReq;

//---------------------------------
// 暗号モード設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				wepMode;
} WlParamSetWepModeReq;

//---------------------------------
// 暗号デフォルトKeyID設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;
	
	u16				wepKeyId;
} WlParamSetWepKeyIdReq;

//---------------------------------
// 暗号キー設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				wepKey[4][10];
} WlParamSetWepKeyReq;

//---------------------------------
// ビーコンタイプ設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				beaconType;
} WlParamSetBeaconTypeReq;

//---------------------------------
// プローブレスポンス設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				probeRes;
} WlParamSetProbeResReq;

//---------------------------------
// ビーコンロスト閾値設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				beaconLostTh;
} WlParamSetBeaconLostThReq;

//---------------------------------
// ActiveZone設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				activeZoneTime;
} WlParamSetActiveZoneReq;

//---------------------------------
// SSIDマスク設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u8				mask[32];
} WlParamSetSsidMaskReq;

//---------------------------------
// Preambleタイプ設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				type;
} WlParamSetPreambleTypeReq;

//---------------------------------
// Authentication Algorithm設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				type;
} WlParamSetAuthAlgoReq;

//---------------------------------
// CCA Mode and ED Threshold設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				ccaMode;
	u16				edThreshold;
	u16				agcLimit;
} WlParamSetCCAModeEDThReq;

//---------------------------------
// LifeTime設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				tableNumber;
	u16				camLifeTime;
	u16				frameLifeTime;
} WlParamSetLifeTimeReq;

//---------------------------------
// Max Connectable Child設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				count;
} WlParamSetMaxConnReq;

//---------------------------------
// Main Antenna設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				mainAntenna;
} WlParamSetMainAntennaReq;

//---------------------------------
// Diversity設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				diversity;
	u16				useAntenna;
} WlParamSetDiversityReq;

//---------------------------------
// BeaconSend/Recv.ind設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				enableMessage;
} WlParamSetBeaconSendRecvIndReq;

//---------------------------------
// NullKeyResponseモード設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				mode;
} WlParamSetNullKeyModeReq;

//---------------------------------
// BSSID設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				bssid[3];
} WlParamSetBssidReq;

//---------------------------------
// SSID設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				ssidLength;
	u8				ssid[32];
} WlParamSetSsidReq;

//---------------------------------
// Beacon Period設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				beaconPeriod;
} WlParamSetBeaconPeriodReq;

//---------------------------------
// DTIM Period設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				dtimPeriod;
} WlParamSetDtimPeriodReq;

//---------------------------------
// Listen Interval設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				listenInterval;
} WlParamSetIntervalReq;

//---------------------------------
// Game Info設定
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				gameInfoLength;
	u16				gameInfo[1];
} WlParamSetGameInfoReq;

//---------------------------------
// 設定コマンド結果(全設定コマンド共通)
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlParamSetCfm;



//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//  取得グループ
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//---------------------------------
// 取得コマンド要求(全取得コマンド共通)
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;
} WlParamGetReq;

//---------------------------------
// 全パラメータ取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				staMacAdrs[3];
	u16				retryLimit;
	u16				enableChannel;
	u16				channel;
	u16				mode;
	u16				rate;
	u16				wepMode;
	u16				wepKeyId;
	u16				beaconType;
	u16				probeRes;
	u16				beaconLostTh;
	u16				activeZoneTime;
	u8				ssidMask[32];
	u16				preambleType;
	u16				authAlgo;
} WlParamGetAllCfm;

//---------------------------------
// MACアドレス取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				staMacAdrs[3];
} WlParamGetMacAdrsCfm;

//---------------------------------
// リトライ数取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				retryLimit;
} WlParamGetRetryLimitCfm;

//---------------------------------
// 利用可能チャンネル取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				enableChannel;
	u16				channel;
} WlParamGetEnableChannelCfm;

//---------------------------------
// 動作モード取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				mode;
} WlParamGetModeCfm;

//---------------------------------
// 通信速度取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				rate;
} WlParamGetRateCfm;

//---------------------------------
// 暗号モード取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				wepMode;
} WlParamGetWepModeCfm;

//---------------------------------
// 暗号デフォルトKeyID取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
	
	u16				wepKeyId;
} WlParamGetWepKeyIdCfm;

//---------------------------------
// ビーコンタイプ取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				beaconType;
} WlParamGetBeaconTypeCfm;

//---------------------------------
// プローブレスポンス取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				probe;
} WlParamGetProbeResCfm;

//---------------------------------
// ビーコンロスト閾値取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				beaconLostTh;
} WlParamGetBeaconLostThCfm;

//---------------------------------
// ActiveZone取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				activeZoneTime;
} WlParamGetActiveZoneCfm;

//---------------------------------
// SSIDマスク取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u8				mask[32];
} WlParamGetSsidMaskCfm;

//---------------------------------
// Preambleタイプ取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				type;
} WlParamGetPreambleTypeCfm;

//---------------------------------
// Authentication Algorithm取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				type;
} WlParamGetAuthAlgoCfm;

//---------------------------------
// CCA Mode and ED Threshold取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				ccaMode;
	u16				edThreshold;
	u16				agcLimit;
} WlParamGetCCAModeEDThCfm;

//---------------------------------
// Max Connectable Child取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				count;
} WlParamGetMaxConnCfm;

//---------------------------------
// Main Antenna取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				mainAntenna;
} WlParamGetMainAntennaCfm;

//---------------------------------
// Diversity取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				diversity;
	u16				useAntenna;
} WlParamGetDiversityCfm;

//---------------------------------
// BeaconSend/Recv.ind取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				enableMessage;
} WlParamGetBeaconSendRecvIndCfm;

//---------------------------------
// NullKeyResponseモード取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				mode;
} WlParamGetNullKeyModeCfm;

//---------------------------------
// BSSID取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				bssid[3];
} WlParamGetBssidCfm;

//---------------------------------
// SSID取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				ssidLength;
	u8				ssid[32];
} WlParamGetSsidCfm;

//---------------------------------
// Beacon Period取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				beaconPeriod;
} WlParamGetBeaconPeriodCfm;

//---------------------------------
// DTIM Period取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				dtimPeriond;
} WlParamGetDtimPeriodCfm;

//---------------------------------
// Listen Interval取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				listenInterval;
} WlParamGetIntervalCfm;

//---------------------------------
// Game Info取得結果
//---------------------------------
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				gameInfoLength;
	u16				gameInfo[1];
} WlParamGetGameInfoCfm;




//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//  デバイスグループ
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//  要求
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//---------------------------------
// SHUTDOWNデバイス要求
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;
} WlDevShutdownReq;

// SHUTDOWNデバイス結果
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlDevShutdownCfm;

//---------------------------------
// IDLEデバイス要求
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;
} WlDevIdleReq;

// IDLEデバイス要求結果
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlDevIdleCfm;


//---------------------------------
// CLASS1デバイス要求
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;
} WlDevClass1Req;

// CLASS1デバイス結果
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlDevClass1Cfm;


//---------------------------------
// Rebootデバイス要求
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;
} WlDevRebootReq;

// Rebootデバイス結果
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlDevRebootCfm;


//---------------------------------
// 情報初期化要求
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;
} WlDevClrInfoReq;

// 情報初期化結果
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlDevClrInfoCfm;


//---------------------------------
// バージョン情報取得要求
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;
} WlDevGetVerInfoReq;

// バージョン情報取得結果
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u8				wlVersion[8];
	u16				macVersion;
	u16				bbpVersion[2];
	u16				rfVersion;
} WlDevGetVerInfoCfm;


//---------------------------------
// 情報取得要求
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;
} WlDevGetInfoReq;

// 情報取得結果
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				rsv1;
	WlCounter		counter;
} WlDevGetInfoCfm;


//---------------------------------
// ステート取得要求
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;
} WlDevGetStateReq;

// ステート取得結果
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;

	u16				state;
} WlDevGetStateCfm;


//---------------------------------
// テスト信号コマンド
//---------------------------------
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;

	u16				control;
	u16				signal;
	u16				rate;
	u16				channel;
} WlDevTestSignalReq;

// テスト信号結果
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
} WlDevTestSignalCfm;





//+++++++++++++++++++++++++++++++++
//  コマンド関数用構造体
//+++++++++++++++++++++++++++++++++
// Request
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;
	u16				buf[2];
} WlCmdReq;

// Confirm
typedef	struct
{
	WlCmdHeader		header;
	u16				resultCode;
	u16				buf[2];
} WlCmdCfm;

// Indication
typedef	struct
{
	u16				wlRsv[WL_RSV];
	WlCmdHeader		header;
	u16				buf[2];
} WlCmdInd;


//-------------------------------------------------
//  コマンドコード一覧
//-------------------------------------------------
//+++++++++++++++++++++++++++++++++
//  MLMEグループ
//+++++++++++++++++++++++++++++++++
//@@@@@@@@@@@@@@@@@@@@@@@@@@
//  MLME-Requestグループ
//@@@@@@@@@@@@@@@@@@@@@@@@@@
#define	WL_CMDCODE_MLME_RESET				(WL_CMDGCODE_MLME  | 0x00)
#define	WL_CMDCODE_MLME_PWRMGT				(WL_CMDGCODE_MLME  | 0x01)
#define	WL_CMDCODE_MLME_SCAN				(WL_CMDGCODE_MLME  | 0x02)
#define	WL_CMDCODE_MLME_JOIN				(WL_CMDGCODE_MLME  | 0x03)
#define	WL_CMDCODE_MLME_AUTH				(WL_CMDGCODE_MLME  | 0x04)
#define	WL_CMDCODE_MLME_DEAUTH				(WL_CMDGCODE_MLME  | 0x05)
#define	WL_CMDCODE_MLME_ASS					(WL_CMDGCODE_MLME  | 0x06)
#define	WL_CMDCODE_MLME_REASS				(WL_CMDGCODE_MLME  | 0x07)
#define	WL_CMDCODE_MLME_DISASS				(WL_CMDGCODE_MLME  | 0x08)
#define	WL_CMDCODE_MLME_START				(WL_CMDGCODE_MLME  | 0x09)
#define	WL_CMDCODE_MLME_MEASCH				(WL_CMDGCODE_MLME  | 0x0A)
//#define	WL_CMDCODE_MLME_BCLOST			(WL_CMDGCODE_MLME  | 0x0B)

//@@@@@@@@@@@@@@@@@@@@@@@@@@
//  MLME-Indicationグループ
//@@@@@@@@@@@@@@@@@@@@@@@@@@
//#define	WL_CMDCODE_MLME_RESET_IND		(WL_CMDGCODE_MLME  | 0x80)
//#define	WL_CMDCODE_MLME_PWRMGT_IND		(WL_CMDGCODE_MLME  | 0x81)
//#define	WL_CMDCODE_MLME_SCAN_IND		(WL_CMDGCODE_MLME  | 0x82)
//#define	WL_CMDCODE_MLME_JOIN_IND		(WL_CMDGCODE_MLME  | 0x83)
#define	WL_CMDCODE_MLME_AUTH_IND			(WL_CMDGCODE_MLME  | 0x84)
#define	WL_CMDCODE_MLME_DEAUTH_IND			(WL_CMDGCODE_MLME  | 0x85)
#define	WL_CMDCODE_MLME_ASS_IND				(WL_CMDGCODE_MLME  | 0x86)
#define	WL_CMDCODE_MLME_REASS_IND			(WL_CMDGCODE_MLME  | 0x87)
#define	WL_CMDCODE_MLME_DISASS_IND			(WL_CMDGCODE_MLME  | 0x88)
//#define	WL_CMDCODE_MLME_MEASCH_IND		(WL_CMDGCODE_MLME  | 0x89)
#define	WL_CMDCODE_MLME_BCLOST_IND			(WL_CMDGCODE_MLME  | 0x8B)
#define	WL_CMDCODE_MLME_BCSEND_IND			(WL_CMDGCODE_MLME  | 0x8C)
#define	WL_CMDCODE_MLME_BCRECV_IND			(WL_CMDGCODE_MLME  | 0x8D)

//+++++++++++++++++++++++++++++++++
//  MAグループ
//+++++++++++++++++++++++++++++++++
//@@@@@@@@@@@@@@@@@@@@@@@@@@
//  MA-Requestグループ
//@@@@@@@@@@@@@@@@@@@@@@@@@@
#define	WL_CMDCODE_MA_DATA					(WL_CMDGCODE_MA    | 0x00)
#define	WL_CMDCODE_MA_KEY					(WL_CMDGCODE_MA    | 0x01)
#define	WL_CMDCODE_MA_MP					(WL_CMDGCODE_MA    | 0x02)
#define	WL_CMDCODE_MA_TESTDATA				(WL_CMDGCODE_MA    | 0x03)
#define	WL_CMDCODE_MA_CLRDATA				(WL_CMDGCODE_MA    | 0x04)

//@@@@@@@@@@@@@@@@@@@@@@@@@@
//  MA-Indicateグループ
//@@@@@@@@@@@@@@@@@@@@@@@@@@
#define	WL_CMDCODE_MA_DATA_IND				(WL_CMDGCODE_MA    | 0x80)
//#define	WL_CMDCODE_MA_KEY_IND			(WL_CMDGCODE_MA    | 0x81)
#define	WL_CMDCODE_MA_MP_IND				(WL_CMDGCODE_MA    | 0x82)
//#define	WL_CMDCODE_MA_TESTDATA_IND		(WL_CMDGCODE_MA    | 0x83)
#define	WL_CMDCODE_MA_MPEND_IND				(WL_CMDGCODE_MA    | 0x84)
#define	WL_CMDCODE_MA_MPACK_IND				(WL_CMDGCODE_MA    | 0x85)
#define	WL_CMDCODE_MA_FATAL_ERR_IND			(WL_CMDGCODE_MA    | 0x86)

//+++++++++++++++++++++++++++++++++
//  パラメータグループ
//+++++++++++++++++++++++++++++++++
//@@@@@@@@@@@@@@@@@@@@@@@@@@
//  設定グループ
//@@@@@@@@@@@@@@@@@@@@@@@@@@
#define	WL_CMDCODE_PARAM_SET_ALL			(WL_CMDGCODE_PARAM | 0x00)
#define	WL_CMDCODE_PARAM_SET_MAC_ADRS		(WL_CMDGCODE_PARAM | 0x01)
#define	WL_CMDCODE_PARAM_SET_RETRY_LIMIT	(WL_CMDGCODE_PARAM | 0x02)
#define	WL_CMDCODE_PARAM_SET_ENABLECHANNEL	(WL_CMDGCODE_PARAM | 0x03)
#define	WL_CMDCODE_PARAM_SET_MODE			(WL_CMDGCODE_PARAM | 0x04)
#define	WL_CMDCODE_PARAM_SET_RATE			(WL_CMDGCODE_PARAM | 0x05)
#define	WL_CMDCODE_PARAM_SET_WEP_MODE		(WL_CMDGCODE_PARAM | 0x06)
#define	WL_CMDCODE_PARAM_SET_WEP_KEYID		(WL_CMDGCODE_PARAM | 0x07)
#define	WL_CMDCODE_PARAM_SET_WEP_KEY		(WL_CMDGCODE_PARAM | 0x08)
#define	WL_CMDCODE_PARAM_SET_BEACON_TYPE	(WL_CMDGCODE_PARAM | 0x09)
#define	WL_CMDCODE_PARAM_SET_PROBE_RES		(WL_CMDGCODE_PARAM | 0x0A)
#define	WL_CMDCODE_PARAM_SET_BEACON_LOST	(WL_CMDGCODE_PARAM | 0x0B)
#define	WL_CMDCODE_PARAM_SET_ACTIVE_ZONE	(WL_CMDGCODE_PARAM | 0x0C)
#define	WL_CMDCODE_PARAM_SET_SSID_MASK		(WL_CMDGCODE_PARAM | 0x0D)
#define	WL_CMDCODE_PARAM_SET_PREAMBLE_TYPE	(WL_CMDGCODE_PARAM | 0x0E)
#define	WL_CMDCODE_PARAM_SET_AUTHALGO		(WL_CMDGCODE_PARAM | 0x0F)
#define	WL_CMDCODE_PARAM_SET_CCAMODE		(WL_CMDGCODE_PARAM | 0x10)
#define	WL_CMDCODE_PARAM_SET_LIFETIME		(WL_CMDGCODE_PARAM | 0x11)
#define	WL_CMDCODE_PARAM_SET_MAXCONN		(WL_CMDGCODE_PARAM | 0x12)
#define	WL_CMDCODE_PARAM_SET_MAIN_ANTENNA	(WL_CMDGCODE_PARAM | 0x13)
#define	WL_CMDCODE_PARAM_SET_DIVERSITY		(WL_CMDGCODE_PARAM | 0x14)
#define	WL_CMDCODE_PARAM_SET_BCNTXRX_IND	(WL_CMDGCODE_PARAM | 0x15)
#define	WL_CMDCODE_PARAM_SET_NULLKEYMODE	(WL_CMDGCODE_PARAM | 0x16)

#define	WL_CMDCODE_PARAM_SET_BSSID			(WL_CMDGCODE_PARAM | 0x40)
#define	WL_CMDCODE_PARAM_SET_SSID			(WL_CMDGCODE_PARAM | 0x41)
#define	WL_CMDCODE_PARAM_SET_BEACON_PERIOD	(WL_CMDGCODE_PARAM | 0x42)
#define	WL_CMDCODE_PARAM_SET_DTIM_PERIOD	(WL_CMDGCODE_PARAM | 0x43)
#define	WL_CMDCODE_PARAM_SET_LISTEN_INT		(WL_CMDGCODE_PARAM | 0x44)
#define	WL_CMDCODE_PARAM_SET_GAME_INFO		(WL_CMDGCODE_PARAM | 0x45)

//@@@@@@@@@@@@@@@@@@@@@@@@@@
//  取得グループ
//@@@@@@@@@@@@@@@@@@@@@@@@@@
#define	WL_CMDCODE_PARAM_GET_ALL			(WL_CMDGCODE_PARAM | 0x80)
#define	WL_CMDCODE_PARAM_GET_MAC_ADRS		(WL_CMDGCODE_PARAM | 0x81)
#define	WL_CMDCODE_PARAM_GET_RETRY_LIMIT	(WL_CMDGCODE_PARAM | 0x82)
#define	WL_CMDCODE_PARAM_GET_ENABLECHANNEL	(WL_CMDGCODE_PARAM | 0x83)
#define	WL_CMDCODE_PARAM_GET_MODE			(WL_CMDGCODE_PARAM | 0x84)
#define	WL_CMDCODE_PARAM_GET_RATE			(WL_CMDGCODE_PARAM | 0x85)
#define	WL_CMDCODE_PARAM_GET_WEP_MODE		(WL_CMDGCODE_PARAM | 0x86)
#define	WL_CMDCODE_PARAM_GET_WEP_KEYID		(WL_CMDGCODE_PARAM | 0x87)
#define	WL_CMDCODE_PARAM_GET_WEP_KEY		(WL_CMDGCODE_PARAM | 0x88)
#define	WL_CMDCODE_PARAM_GET_BEACON_TYPE	(WL_CMDGCODE_PARAM | 0x89)
#define	WL_CMDCODE_PARAM_GET_PROBE_RES		(WL_CMDGCODE_PARAM | 0x8A)
#define	WL_CMDCODE_PARAM_GET_BEACON_LOST	(WL_CMDGCODE_PARAM | 0x8B)
#define	WL_CMDCODE_PARAM_GET_ACTIVE_ZONE	(WL_CMDGCODE_PARAM | 0x8C)
#define	WL_CMDCODE_PARAM_GET_SSID_MASK		(WL_CMDGCODE_PARAM | 0x8D)
#define	WL_CMDCODE_PARAM_GET_PREAMBLE_TYPE	(WL_CMDGCODE_PARAM | 0x8E)
#define	WL_CMDCODE_PARAM_GET_AUTHALGO		(WL_CMDGCODE_PARAM | 0x8F)
#define	WL_CMDCODE_PARAM_GET_CCAMODE		(WL_CMDGCODE_PARAM | 0x90)
//#define	WL_CMDCODE_PARAM_GET_LIFETIME	(WL_CMDGCODE_PARAM | 0x91)
#define	WL_CMDCODE_PARAM_GET_MAXCONN		(WL_CMDGCODE_PARAM | 0x92)
#define	WL_CMDCODE_PARAM_GET_MAIN_ANTENNA	(WL_CMDGCODE_PARAM | 0x93)
#define	WL_CMDCODE_PARAM_GET_DIVERSITY		(WL_CMDGCODE_PARAM | 0x94)
#define	WL_CMDCODE_PARAM_GET_BCNTXRX_IND	(WL_CMDGCODE_PARAM | 0x95)
#define	WL_CMDCODE_PARAM_GET_NULLKEYMODE	(WL_CMDGCODE_PARAM | 0x96)

#define	WL_CMDCODE_PARAM_GET_BSSID			(WL_CMDGCODE_PARAM | 0xC0)
#define	WL_CMDCODE_PARAM_GET_SSID			(WL_CMDGCODE_PARAM | 0xC1)
#define	WL_CMDCODE_PARAM_GET_BEACON_PERIOD	(WL_CMDGCODE_PARAM | 0xC2)
#define	WL_CMDCODE_PARAM_GET_DTIM_PERIOD	(WL_CMDGCODE_PARAM | 0xC3)
#define	WL_CMDCODE_PARAM_GET_LISTEN_INT		(WL_CMDGCODE_PARAM | 0xC4)
#define	WL_CMDCODE_PARAM_GET_GAME_INFO		(WL_CMDGCODE_PARAM | 0xC5)


//+++++++++++++++++++++++++++++++++
//  デバイスグループ
//+++++++++++++++++++++++++++++++++
#define	WL_CMDCODE_DEV_SHUTDOWN				(WL_CMDGCODE_DEV   | 0x01)
#define	WL_CMDCODE_DEV_IDLE					(WL_CMDGCODE_DEV   | 0x02)
#define	WL_CMDCODE_DEV_CLASS1				(WL_CMDGCODE_DEV   | 0x03)
#define	WL_CMDCODE_DEV_REBOOT				(WL_CMDGCODE_DEV   | 0x04)
#define	WL_CMDCODE_DEV_INIT_INFO			(WL_CMDGCODE_DEV   | 0x05)
#define	WL_CMDCODE_DEV_GET_VERINFO			(WL_CMDGCODE_DEV   | 0x06)
#define	WL_CMDCODE_DEV_GET_INFO				(WL_CMDGCODE_DEV   | 0x07)
#define	WL_CMDCODE_DEV_GET_STATE			(WL_CMDGCODE_DEV   | 0x08)
#define	WL_CMDCODE_DEV_TEST_SIGNAL			(WL_CMDGCODE_DEV   | 0x09)



//+++++++++++++++++++++++++++++++++
//  グループコード
//+++++++++++++++++++++++++++++++++
#define	WL_CMDGCODE_MLME					0x0000
#define	WL_CMDGCODE_MA						0x0100
#define	WL_CMDGCODE_PARAM					0x0200
#define	WL_CMDGCODE_DEV						0x0300



//+++++++++++++++++++++++++++++++++
//  コードマスク
//+++++++++++++++++++++++++++++++++
#define	WL_CMDSCODE_MASK					0x00FF
#define	WL_CMDGCODE_MASK					0xFF00


//-------------------------------------------------
//  コマンド実行結果コード一覧
//-------------------------------------------------
#define	WL_CMDRES_SUCCESS					0x00
#define	WL_CMDRES_STATE_WRONG				0x01
#define	WL_CMDRES_REQUEST_BUSY				0x02
#define	WL_CMDRES_NOT_SUPPORT				0x03
#define	WL_CMDRES_LENGTH_ERR				0x04
#define	WL_CMDRES_INVALID_PARAM				0x05
#define	WL_CMDRES_REFUSE					0x06
#define	WL_CMDRES_TIMEOUT					0x07
#define	WL_CMDRES_NOT_ENOUGH_MEM			0x08
#define	WL_CMDRES_NOT_ENOUGH_PARAM			0x09
#define	WL_CMDRES_NOT_CLASS3_STA_FRAME		0x0A
#define	WL_CMDRES_ILLEGAL_MODE				0x0B
#define	WL_CMDRES_FAILURE					0x0C
#define	WL_CMDRES_CONFIRM_CODE_ERR			0x0D
#define	WL_CMDRES_FLASH_ERR					0x0E

// コマンド実行結果コードエラーマスク
#define	WL_CMDRES_ERR_MASK			0x7F


#endif	// __WLCMD_H_
