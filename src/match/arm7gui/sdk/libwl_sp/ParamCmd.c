//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library パラメータコマンド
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
//  09/03/2003	Seyama	 first
//  09/12/2003  Seyama   CfmのCodeセットを削除(WlCmdIfにて設定)
//  09/19/2003  Seyama   Preambleタイプコマンド追加
//  12/03/2003  Seyama   CCAモード,ED閾値コマンド追加
//
//======================== END OF FILE DESCRIPTION =============================
#define	__PARAMCMD_C_
#define	__INSYSROM__

#include "WlSys.h"

#include "WlLib.h"
#include "WlNic.h"
#include "WlCmdIf.h"
#include "Param.h"
#include "ParamCmd.h"

#include "MAC.h"

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                  パラメータ設定コマンド関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_AllReqCmd
// Description: 全パラメータ設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
// 09/12/2003  Seyama  CfmのCodeセットを削除(WlCmdIfにて設定)
// 09/22/2003  Seyama  SSIDMask、PreambleType追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 PARAMSET_AllReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	u16	ret;
	WlParamSetAllReq*	pReq = (WlParamSetAllReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック
	if( wlMan->Work.STA != STA_IDLE ) return WL_CMDRES_STATE_WRONG;

	ret  = WSetMacAdrs(pReq->staMacAdrs);
	ret |= WSetRetryLimit(pReq->retryLimit);
	ret |= WSetEnableChannel(pReq->enableChannel);
	ret |= WSetMode(pReq->mode);
	ret |= WSetRate(pReq->rate);
	ret |= WSetWepMode(pReq->wepMode);
	ret |= WSetWepKeyId(pReq->wepKeyId);
	ret |= WSetWepKey((u16*)pReq->wepKey);
	ret |= WSetBeaconType(pReq->beaconType);
	ret |= WSetBcSsidResponse(pReq->probeRes);
	ret |= WSetBeaconLostThreshold(pReq->beaconLostTh);
	ret |= WSetActiveZoneTime(pReq->activeZoneTime,FALSE);
	ret |= WSetSsidMask((u16*)pReq->ssidMask);
	ret |= WSetPreambleType(pReq->preambleType);
	ret |= WSetAuthAlgo(pReq->authAlgo);

	return ret;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_MacAdrsReqCmd
// Description: 無線MACアドレス設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_MacAdrsReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetMacAdrsReq*	pReq = (WlParamSetMacAdrsReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック
	if( wlMan->Work.STA != STA_IDLE ) return WL_CMDRES_STATE_WRONG;

	return WSetMacAdrs(pReq->staMacAdrs);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_RetryReqCmd
// Description: 送信リトライ上限数の設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_RetryReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetRetryLimitReq*	pReq = (WlParamSetRetryLimitReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	return WSetRetryLimit(pReq->retryLimit);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_EnableChannelReqCmd
// Description: 利用可能チャンネル設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_EnableChannelReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetEnableChannelReq*	pReq = (WlParamSetEnableChannelReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック
	if( wlMan->Work.STA != STA_IDLE ) return WL_CMDRES_STATE_WRONG;

	return WSetEnableChannel(pReq->enableChannel);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_ModeReqCmd
// Description: 動作モード設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 PARAMSET_ModeReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetModeReq*	pReq = (WlParamSetModeReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック
	if(  wlMan->Work.STA > STA_CLASS1 ) return WL_CMDRES_STATE_WRONG;
	if( (wlMan->Work.STA == STA_CLASS1) && (wlMan->Work.bSynchro) ) return WL_CMDRES_STATE_WRONG;

	return WSetMode(pReq->mode);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_RateReqCmd
// Description: 通信速度設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_RateReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetRateReq*	pReq = (WlParamSetRateReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック

	return WSetRate(pReq->rate);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_WepModeReqCmd
// Description: 暗号モード設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_WepModeReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetWepModeReq*	pReq = (WlParamSetWepModeReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック

	return WSetWepMode(pReq->wepMode);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_WepKeyIdReqCmd
// Description: 暗号デフォルトKEY IDの設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_WepKeyIdReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetWepKeyIdReq*	pReq = (WlParamSetWepKeyIdReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック

	return WSetWepKeyId(pReq->wepKeyId);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_WepKeyReqCmd
// Description: 暗号キー設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_WepKeyReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetWepKeyReq*	pReq = (WlParamSetWepKeyReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック

	return WSetWepKey((u16*)pReq->wepKey);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_BeaconTypeReqCmd
// Description: ビーコンタイプ設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_BeaconTypeReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetBeaconTypeReq*	pReq = (WlParamSetBeaconTypeReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック
	if( wlMan->Work.STA > STA_CLASS1 ) return WL_CMDRES_STATE_WRONG;

	return WSetBeaconType(pReq->beaconType);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_ResBcSsidReqCmd
// Description: ブロードキャストSSIDに応答/非応答設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_ResBcSsidReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetProbeResReq*	pReq = (WlParamSetProbeResReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	return WSetBcSsidResponse(pReq->probeRes);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_BeaconLostThReqCmd
// Description: ビーコンロスト閾値設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_BeaconLostThReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetBeaconLostThReq*	pReq = (WlParamSetBeaconLostThReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	return WSetBeaconLostThreshold(pReq->beaconLostTh);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_ActiveZoneReqCmd
// Description: ActiveZone設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_ActiveZoneReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetActiveZoneReq*	pReq = (WlParamSetActiveZoneReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	return WSetActiveZoneTime(pReq->activeZoneTime,FALSE);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_SSIDMaskReqCmd
// Description: SSID マスク設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_SSIDMaskReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetSsidMaskReq*	pReq = (WlParamSetSsidMaskReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	return WSetSsidMask((u16*)pReq->mask);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_PreambleTypeReqCmd
// Description: Preamble タイプ設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/19/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_PreambleTypeReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetPreambleTypeReq*	pReq = (WlParamSetPreambleTypeReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	return WSetPreambleType(pReq->type);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_AuthAlgoReqCmd
// Description: Authentication Algorithタイプ設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/14/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_AuthAlgoReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetAuthAlgoReq*	pReq = (WlParamSetAuthAlgoReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	return WSetAuthAlgo(pReq->type);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_CCAModeEDThReqCmd
// Description: CCAモード、ED閾値設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_CCAModeEDThReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetCCAModeEDThReq*	pReq = (WlParamSetCCAModeEDThReq*)pReqt;
	u16	ret;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	if( pReq->agcLimit > MAX_AGC_LIMIT ) return WL_CMDRES_INVALID_PARAM;

	// CCA,ED設定
	ret = WSetCCA_ED(pReq->ccaMode,pReq->edThreshold);

	if( ret == WL_CMDRES_SUCCESS )
	{
		// AGC Limit設定
		BBP_Write( 0x2E, pReq->agcLimit );
	}

	return ret;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_LifeTimeReqCmd
// Description: CAMテーブルLifeTime設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 PARAMSET_LifeTimeReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetLifeTimeReq*	pReq = (WlParamSetLifeTimeReq*)pReqt;
	LPCAM_ELEMENT			pCAM = wlMan->Config.pCAM;
	u32	i;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// パラメータチェック
	if( (pReq->tableNumber   >= wlMan->Config.MaxStaNum) && (pReq->tableNumber   != 0xFFFF) ) return WL_CMDRES_INVALID_PARAM;
	if( (pReq->frameLifeTime >  MAX_FRM_LIFETIME)        && (pReq->frameLifeTime != 0xFFFF) ) return WL_CMDRES_INVALID_PARAM;

	// 全テーブル変更？
	if( pReq->tableNumber == 0xFFFF )
	{
		for( i = 1 ; i < wlMan->Config.MaxStaNum ; i++ )
		{
			// 最大設定値更新
			pCAM[i].maxLifeTime = pReq->camLifeTime;

			// 動作中のテーブルは現在の値を最大値に更新
			if( pCAM[i].lifeTime != 0 )
			{
				pCAM[i].lifeTime = pReq->camLifeTime;
			}
		}
	}
	else if( pReq->tableNumber != 0 )
	{
		// 最大設定値更新
		pCAM[pReq->tableNumber].maxLifeTime = pReq->camLifeTime;

		// 動作中のテーブルは現在の値を最大値に更新
		if( pCAM[pReq->tableNumber].lifeTime != 0 )
		{
			pCAM[pReq->tableNumber].lifeTime = pReq->camLifeTime;
		}
	}

	if( pReq->frameLifeTime != 0 )
	{
		WSetFrameLifeTime(pReq->frameLifeTime);
	}

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_MaxConnReqCmd
// Description: 最大接続許容台数設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/04/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 PARAMSET_MaxConnReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetMaxConnReq*	pReq = (WlParamSetMaxConnReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック
	if( wlMan->Work.STA > STA_CLASS1 ) return WL_CMDRES_STATE_WRONG;

	// 
	pReq->count++;
	if( pReq->count > wlMan->Config.CamMaxStaNum ) return WL_CMDRES_INVALID_PARAM;

	wlMan->Config.MaxStaNum = pReq->count;

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_MainAntennaReqCmd
// Description: メインアンテナ設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 02/09/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_MainAntennaReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetMainAntennaReq*	pReq = (WlParamSetMainAntennaReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック
	if( wlMan->Work.STA < STA_IDLE ) return WL_CMDRES_STATE_WRONG;

	// メインアンテナ設定
	return WSetMainAntenna(pReq->mainAntenna);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_DiversityReqCmd
// Description: ダイバシティ設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 02/09/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_DiversityReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetDiversityReq*	pReq = (WlParamSetDiversityReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック
	if( wlMan->Work.STA < STA_IDLE ) return WL_CMDRES_STATE_WRONG;

	// ダイバシティ設定
	return WSetDiversity(pReq->diversity,pReq->useAntenna);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_BcnSendRecvIndReqCmd
// Description: ビーコン送受信メッセージ設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 06/02/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 PARAMSET_BcnSendRecvIndReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetBeaconSendRecvIndReq*	pReq = (WlParamSetBeaconSendRecvIndReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック
	if( wlMan->Work.STA < STA_IDLE ) return WL_CMDRES_STATE_WRONG;

	// メッセージ設定
	return WSetBeaconSendRecvIndicate(pReq->enableMessage);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_NullKeyModeReqCmd
// Description: NULL Key応答モード設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 07/28/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 PARAMSET_NullKeyModeReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetNullKeyModeReq*	pReq = (WlParamSetNullKeyModeReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// ステートチェック
	if( wlMan->Work.STA < STA_IDLE ) return WL_CMDRES_STATE_WRONG;

	// メッセージ設定
	return WSetNullKeyMode(pReq->mode);
}



//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                パラメータ設定コマンド関数 第２部 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_BSSIDReqCmd
// Description: BSSID設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_BSSIDReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetBssidReq*	pReq = (WlParamSetBssidReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	return WSetBssid(pReq->bssid);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_SSIDReqCmd
// Description: SSID設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_SSIDReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetSsidReq*	pReq = (WlParamSetSsidReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	return WSetSsid(pReq->ssidLength,pReq->ssid);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_BeaconPeriodReqCmd
// Description: ビーコン間隔設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_BeaconPeriodReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetBeaconPeriodReq*	pReq = (WlParamSetBeaconPeriodReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// モード確認
	if( wlMan->Config.Mode != WL_CMDLABEL_MODE_PARENT ) return WL_CMDRES_ILLEGAL_MODE;

	return WSetBeaconPeriod(pReq->beaconPeriod);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_DTIMPeriodReqCmd
// Description: DTIM間隔設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_DTIMPeriodReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetDtimPeriodReq*	pReq = (WlParamSetDtimPeriodReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// モード確認
	if( wlMan->Config.Mode != WL_CMDLABEL_MODE_PARENT ) return WL_CMDRES_ILLEGAL_MODE;

	return WSetDTIMPeriod(pReq->dtimPeriod);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_ListenIntervalReqCmd
// Description: ビーコン受信間隔設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMSET_ListenIntervalReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetIntervalReq*	pReq = (WlParamSetIntervalReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// モード確認
	if( (wlMan->Config.Mode != WL_CMDLABEL_MODE_CHILD) && 
		(wlMan->Config.Mode != WL_CMDLABEL_MODE_HOTSPOT)) return WL_CMDRES_ILLEGAL_MODE;

	return WSetListenInterval(pReq->listenInterval);
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_GameInfoReqCmd
// Description: ゲーム情報設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 11/17/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 PARAMSET_GameInfoReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlParamSetGameInfoReq*	pReq = (WlParamSetGameInfoReq*)pReqt;

	// Confirmメッセージの作成
	pCfmt->header.length = 1;

	// 動作モードチェック
	if( wlMan->Config.Mode != WL_CMDLABEL_MODE_PARENT ) return WL_CMDRES_ILLEGAL_MODE;

	// Lengthチェック
	if( pReq->header.length < (1 + (pReq->gameInfoLength+1)/2) ) return WL_CMDRES_LENGTH_ERR;

	return WSetGameInfo(pReq->gameInfoLength,(u8*)pReq->gameInfo);
}



//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                    パラメータ取得コマンド関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_AllReqCmd
// Description: 全パラメータ取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_AllReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetAllCfm*	pCfm = (WlParamGetAllCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length  = CalcCfmMsgLength(WlParamGetAllCfm);

	// パラメータ取得
	WSetMacAdrs1(pCfm->staMacAdrs, wlMan->Config.MacAdrs);
	pCfm->retryLimit     = wlMan->Config.RetryLimit;
	pCfm->enableChannel  = wlMan->Config.EnableChannel;
	pCfm->channel        = wlMan->Work.CurrChannel;
	pCfm->mode           = wlMan->Config.Mode;
	pCfm->rate           = wlMan->Config.Rate;
	pCfm->wepMode        = wlMan->Config.WepMode;
	pCfm->wepKeyId       = wlMan->Config.WepKeyId;
	// 暗号キー取得なし
	pCfm->beaconType     = wlMan->Config.BeaconType;
	pCfm->probeRes       = wlMan->Config.BcSsidResponse;
	pCfm->beaconLostTh   = wlMan->Work.BeaconLostTh;
	pCfm->activeZoneTime = wlMan->Config.ActiveZone;
	WLLIB_DmaCopy16((u32)wlMan->Work.SSIDMask, (u32)pCfm->ssidMask, 32);
	pCfm->preambleType   = wlMan->Config.PreambleType;
	pCfm->authAlgo       = wlMan->Config.AuthAlgo;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_MacAdrsReqCmd
// Description: 無線MACアドレス取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 PARAMGET_MacAdrsReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetMacAdrsCfm*	pCfm = (WlParamGetMacAdrsCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetMacAdrsCfm);

	// パラメータ取得
//	pCfm->staMacAdrs[0] = wlMan->Config.MacAdrs[0];
//	pCfm->staMacAdrs[1] = wlMan->Config.MacAdrs[1];
//	pCfm->staMacAdrs[2] = wlMan->Config.MacAdrs[2];
	WSetMacAdrs1(pCfm->staMacAdrs, wlMan->Config.MacAdrs);

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_RetryReqCmd
// Description: 無線MACアドレス取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_RetryReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetRetryLimitCfm*	pCfm = (WlParamGetRetryLimitCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetRetryLimitCfm);

	// パラメータ取得
	pCfm->retryLimit = wlMan->Config.RetryLimit;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_EnableChannelReqCmd
// Description: 利用可能チャンネル取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 PARAMGET_EnableChannelReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetEnableChannelCfm*	pCfm = (WlParamGetEnableChannelCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetEnableChannelCfm);

	// パラメータ取得
	pCfm->enableChannel = wlMan->Config.EnableChannel;
	pCfm->channel       = wlMan->Work.CurrChannel;

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_ModeReqCmd
// Description: 無線動作モード取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 PARAMGET_ModeReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetModeCfm*	pCfm = (WlParamGetModeCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetModeCfm);

	// パラメータ取得
	pCfm->mode = wlMan->Config.Mode;

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_RateReqCmd
// Description: 送信速度取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_RateReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetRateCfm*	pCfm = (WlParamGetRateCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetRateCfm);

	// パラメータ取得
	pCfm->rate = wlMan->Config.Rate;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_WepModeReqCmd
// Description: 暗号モード取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 PARAMGET_WepModeReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetWepModeCfm*	pCfm = (WlParamGetWepModeCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetWepModeCfm);

	// パラメータ取得
	pCfm->wepMode = wlMan->Config.WepMode;

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_WepKeyIdReqCmd
// Description: 暗号KEYID取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_WepKeyIdReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetWepKeyIdCfm*	pCfm = (WlParamGetWepKeyIdCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetWepKeyIdCfm);

	// パラメータ取得
	pCfm->wepKeyId = wlMan->Config.WepKeyId;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_BeaconTypeReqCmd
// Description: ビーコンタイプ取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_BeaconTypeReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetBeaconTypeCfm*	pCfm = (WlParamGetBeaconTypeCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetBeaconTypeCfm);

	// パラメータ取得
	pCfm->beaconType = wlMan->Config.BeaconType;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_ResBcSsidReqCmd
// Description: ブロードキャストSSIDに応答/非応答取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_ResBcSsidReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetProbeResCfm*	pCfm = (WlParamGetProbeResCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetProbeResCfm);

	// パラメータ取得
	pCfm->probe = wlMan->Config.BcSsidResponse;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_BeaconLostThReqCmd
// Description: ビーコンロスト閾値取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_BeaconLostThReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetBeaconLostThCfm*	pCfm = (WlParamGetBeaconLostThCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetBeaconLostThCfm);

	// パラメータ取得
	pCfm->beaconLostTh = wlMan->Work.BeaconLostTh;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_ActiveZoneReqCmd
// Description: Active Zone時間取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_ActiveZoneReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetActiveZoneCfm*	pCfm = (WlParamGetActiveZoneCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetActiveZoneCfm);

	// パラメータ取得
	pCfm->activeZoneTime = wlMan->Config.ActiveZone;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_SSIDMaskReqCmd
// Description: SSIDマスク取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
// 10/28/2003  Seyama  取得バグ修正
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_SSIDMaskReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	u32	i;
	WlParamGetSsidMaskCfm*	pCfm = (WlParamGetSsidMaskCfm*)pCfmt;
	u16	*p1,*p2;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetSsidMaskCfm);

	// パラメータ取得
	p1 = (u16*)&pCfm->mask[0];
	p2 = (u16*)&wlMan->Work.SSIDMask[0];
	for( i = 0 ; i < MAX_SSID_LENGTH/2 ; i++ ) *p1++ = *p2++;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMSET_PreambleTypeReqCmd
// Description: Preamble タイプ取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/19/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_PreambleTypeReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetPreambleTypeCfm*	pCfm = (WlParamGetPreambleTypeCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetPreambleTypeCfm);

	// パラメータ取得
	pCfm->type = wlMan->Config.PreambleType;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_AuthAlgoReqCmd
// Description: Authentication Algorithタイプ取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/14/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_AuthAlgoReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetAuthAlgoCfm*	pCfm = (WlParamGetAuthAlgoCfm*)pCfmt;

	// Confirmメッセージの作成
	pCfmt->header.length = CalcCfmMsgLength(WlParamGetAuthAlgoCfm);

	// パラメータ取得
	pCfm->type = wlMan->Config.AuthAlgo;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_CCAModeEDThReqCmd
// Description: CCAモード、ED閾値取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_CCAModeEDThReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetCCAModeEDThCfm*	pCfm = (WlParamGetCCAModeEDThCfm*)pCfmt;

	// Confirmメッセージの作成
	pCfmt->header.length = CalcCfmMsgLength(WlParamGetCCAModeEDThCfm);

	// パラメータ取得
	pCfm->ccaMode     = BBP_Read(BBPREG_CCA_MODE);
	pCfm->edThreshold = BBP_Read(BBPREG_ED_TH);
	pCfm->agcLimit    = BBP_Read(BBPREG_AGC_LIMIT);

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_MaxConnReqCmd
// Description: 最大接続許容台数取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/04/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_MaxConnReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetMaxConnCfm*	pCfm = (WlParamGetMaxConnCfm*)pCfmt;

	// Confirmメッセージの作成
	pCfmt->header.length = CalcCfmMsgLength(WlParamGetMaxConnCfm);

	pCfm->count = wlMan->Config.MaxStaNum - 1;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_MainAntennaReqCmd
// Description: メインアンテナ取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 02/09/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_MainAntennaReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetMainAntennaCfm*	pCfm = (WlParamGetMainAntennaCfm*)pCfmt;

	// Confirmメッセージの作成
	pCfmt->header.length = CalcCfmMsgLength(WlParamGetMainAntennaCfm);

	// ステートチェック
	if( wlMan->Work.STA < STA_IDLE ) return WL_CMDRES_STATE_WRONG;

	// メインアンテナ取得
	pCfm->mainAntenna = wlMan->Config.MainAntenna;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_DiversityReqCmd
// Description: ダイバシティ設定コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 02/09/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_DiversityReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetDiversityCfm*	pCfm = (WlParamGetDiversityCfm*)pCfmt;

	// Confirmメッセージの作成
	pCfmt->header.length = CalcCfmMsgLength(WlParamGetDiversityCfm);

	// ステートチェック
	if( wlMan->Work.STA < STA_IDLE ) return WL_CMDRES_STATE_WRONG;

	// ダイバシティ取得
	pCfm->diversity  = wlMan->Config.Diversity;
	pCfm->useAntenna = wlMan->Config.UseAntenna ^ wlMan->Config.MainAntenna;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_BcnSendRecvIndReqCmd
// Description: ビーコン送受信メッセージ取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 06/02/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_BcnSendRecvIndReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetBeaconSendRecvIndCfm*	pCfm = (WlParamGetBeaconSendRecvIndCfm*)pCfmt;

	// Confirmメッセージの作成
	pCfmt->header.length = 2;

	// ステートチェック
	if( wlMan->Work.STA < STA_IDLE ) return WL_CMDRES_STATE_WRONG;

	// メッセージ機能取得
	pCfm->enableMessage = wlMan->Config.BcnTxRxIndMsg;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_NullKeyModeReqCmd
// Description: NullKey応答モード取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 07/28/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_NullKeyModeReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetNullKeyModeCfm*	pCfm = (WlParamGetNullKeyModeCfm*)pCfmt;

	// Confirmメッセージの作成
	pCfmt->header.length = 2;

	// ステートチェック
	if( wlMan->Work.STA < STA_IDLE ) return WL_CMDRES_STATE_WRONG;

	// メッセージ機能取得
	pCfm->mode = wlMan->Config.NullKeyRes;

	return WL_CMDRES_SUCCESS;
}
#endif

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                 パラメータ取得コマンド関数 第２部
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_BSSIDReqCmd
// Description: BSSID取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_BSSIDReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetBssidCfm*	pCfm = (WlParamGetBssidCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetBssidCfm);

	// パラメータ取得
//	pCfm->bssid[0] = wlMan->Work.BSSID[0];
//	pCfm->bssid[1] = wlMan->Work.BSSID[1];
//	pCfm->bssid[2] = wlMan->Work.BSSID[2];
	WSetMacAdrs1(pCfm->bssid, wlMan->Work.BSSID);

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_SSIDReqCmd
// Description: SSID取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_SSIDReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	u32	i;

	WlParamGetSsidCfm*	pCfm = (WlParamGetSsidCfm*)pCfmt;
	u16	*p1,*p2;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetSsidCfm);

	// パラメータ取得
	pCfm->ssidLength = wlMan->Work.SSIDLength;
	p1 = (u16*)&pCfm->ssid[0];
	p2 = (u16*)&wlMan->Work.SSID[0];
	for( i = 0 ; i < MAX_SSID_LENGTH ; i+=2 ) *p1++ = *p2++;
		
	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_BeaconPeriodReqCmd
// Description: ビーコン間隔取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_BeaconPeriodReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetBeaconPeriodCfm*	pCfm = (WlParamGetBeaconPeriodCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetBeaconPeriodCfm);

	// パラメータ取得
	pCfm->beaconPeriod = wlMan->Work.BeaconPeriod;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_DTIMPeriodReqCmd
// Description: DTIM間隔取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_DTIMPeriodReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetDtimPeriodCfm*	pCfm = (WlParamGetDtimPeriodCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetDtimPeriodCfm);

	// パラメータ取得
	pCfm->dtimPeriond = wlMan->Work.DTIMPeriod;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_ListenIntervalReqCmd
// Description: ビーコン受信間隔取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_ListenIntervalReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetIntervalCfm*	pCfm = (WlParamGetIntervalCfm*)pCfmt;

	// Confirmメッセージヘッダの作成
	pCfm->header.length = CalcCfmMsgLength(WlParamGetIntervalCfm);

	// パラメータ取得
	pCfm->listenInterval = wlMan->Work.ListenInterval;

	return WL_CMDRES_SUCCESS;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: PARAMGET_GameInfoReqCmd
// Description: ゲーム情報取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 11/17/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 PARAMGET_GameInfoReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	WlParamGetGameInfoCfm*	pCfm = (WlParamGetGameInfoCfm*)pCfmt;
	u8	*p1,*p2;
	u32	i;

//	DbgPrint("[%u:%u]", wlMan->Work.GameInfoLength, pCfm->header.length);
	// Copy Length
	if( pCfm->header.length > 1 )
	{
		pCfm->gameInfoLength = wlMan->Work.GameInfoLength;
	}

	// 長さチェック
	if( wlMan->Work.GameInfoLength > (pCfm->header.length-2) * 2 ) return WL_CMDRES_LENGTH_ERR;

	// Copy GameInfo
	if( pCfm->gameInfoLength != 0 )
	{
		if( wlMan->Work.GameInfoAlign & 1 )
		{
			p1 = (u8*)( (u32)wlMan->Work.GameInfoAdrs + 1 );
			p2 = (u8*)pCfm->gameInfo;
			for( i = 0 ; i < pCfm->gameInfoLength ; i++)
			{
				WL_WriteByte(p2, WL_ReadByte(p1));
				p2++;
				p1++;
			}
		}
		else
		{
			WLLIB_DmaCopy16((u32)wlMan->Work.GameInfoAdrs, (u32)pCfm->gameInfo, pCfm->gameInfoLength+1);
		}
	}

	// Set Confirm Length
	pCfm->header.length = 2 + (pCfm->gameInfoLength+1)/2;

	return WL_CMDRES_SUCCESS;
}
#endif

