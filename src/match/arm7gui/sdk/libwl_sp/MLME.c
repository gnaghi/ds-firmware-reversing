//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library MLME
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
//  09/02/2003	Seyama	 first
//  09/08/2003  Seyama   タスク実体追加
//  09/12/2003  Seyama   CfmのCodeセットを削除(WlCmdIfにて設定)
//  09/12/2003  Seyama   DeAuth.Confirm,DisAss.Confirmのタスクを削除
//
//======================== END OF FILE DESCRIPTION =============================
#define	__MLME_C_
#define	__INSYSROM__

#include "WlSys.h"
#include "TaskMan.h"

#include "WlLib.h"
#include "Param.h"
#include "WlNic.h"
#include "WlCmdIf.h"
#include "MLME.h"
#include "MAC.h"
#include "Flash.h"

#include "TxCtrl.h"

#if	(DEBUG)
#include "DbgChar.h"
#endif

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                       MLME コマンド関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_ResetReq
// Description: MLME-Reset.Request
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/02/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 MLME_ResetReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlMlmeResetReq* pReq = (WlMlmeResetReq*)pReqt;

	// Confirmヘッダ作成
	pCfmt->header.length = CalcCfmMsgLength(WlMlmeResetCfm);

	// ステートチェック
//	if( wlMan->Config.Mode != WL_CMDLABEL_MODE_PARENT ) return WL_CMDRES_REFUSE;
//	if( wlMan->Work.STA    != STA_CLASS3              ) return WL_CMDRES_STATE_WRONG;

	// パラメータチェック
	if( pReq->mib > MAX_DEFAULT_MIB ) return WL_CMDRES_INVALID_PARAM;

	// リセット処理
	WStop();

	if( pReq->mib == WL_CMDLABEL_RST_MIB_CLR ) WInitCounter();
	//
	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_PwrMgtReqCmd
// Description: MLME-PowerManagement.Request
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/02/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 MLME_PwrMgtReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlMlmePowerMgtReq* pReq = (WlMlmePowerMgtReq*)pReqt;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_PWRMGT));

	// Confirmヘッダ作成
	pCfmt->header.length = CalcCfmMsgLength(WlMlmePowerMgtReq);

	// ステートチェック

	// パラメータチェック
	if( pReq->pwrMgtMode   > MAX_PWRMGT_MODE    ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->wakeUp       > MAX_PWRMGT_WAVEUP  ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->recieveDtims > MAX_PWRMGT_RXDTIMS ) return WL_CMDRES_INVALID_PARAM;

	// Set Power Save Mode
	WSetPowerMgtMode(pReq->pwrMgtMode);
	if( pReq->pwrMgtMode == WL_CMDLABEL_PMG_PS )
	{
		// Force Wake Up/Down at soon?
		if( pReq->wakeUp == WL_CMDLABEL_WAKEUP_CONT_SLEEP )
		{
			WSetForcePowerState(FPWR_STS_SLEEP);
		}
		else
		{
			WSetForcePowerState(FPWR_STS_DISABLE);
		}

		// Listen all DTIM?
		wlMan->Work.RxDtims = pReq->recieveDtims;
	}
	else
	{
		// Force Wake Up/Down at soon?
		WSetForcePowerState(FPWR_STS_ACTIVE);

		// パワー状態設定
		WSetPowerState(PWRSTS_ACT);
	}

	//
	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_ScanReqCmd
// Description: MLME-Scan.Request
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/02/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 MLME_ScanReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	u32	i,ch;
	WlMlmeScanReq* pReq = (WlMlmeScanReq*)pReqt;
	LPMLME_MAN	pMLME = &wlMan->MLME;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_SCAN));

	// Set Max Confirm Length
	pMLME->Work.Scan.MaxConfirmLength = pCfmt->header.length - 2;

	// Confirmヘッダ作成
	pCfmt->header.length = CalcCfmMsgLength(WlMlmeScanCfm) - sizeof(WlBssDesc)/2;

	// Check Operation Mode
	if( (pConfig->Mode != WL_CMDLABEL_MODE_PARENT ) &&
		(pConfig->Mode != WL_CMDLABEL_MODE_HOTSPOT) &&
		(pConfig->Mode != WL_CMDLABEL_MODE_CHILD)   )
	{
		return WL_CMDRES_ILLEGAL_MODE;
	}

	// Check Station STATUS
	if( wlMan->Work.STA < STA_CLASS1 )
	{
		return WL_CMDRES_STATE_WRONG;
	}
//	WSetStaState(STA_CLASS1);

	// Check Parameters
	if( pReq->ssidLength     >  MAX_SSID_LENGTH      ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->scanType       >  MAX_SCAN_TYPE        ) return WL_CMDRES_INVALID_PARAM;
	if( WL_ReadByte(&pReq->channelList[0]) == 0      ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->maxChannelTime >  MAX_CHANNEL_TIME     ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->maxChannelTime <  MIN_CHANNEL_TIME     ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->bssidMaskCount >  MAX_BSSIDMASK_NUM	 ) return WL_CMDRES_INVALID_PARAM;
	for( i = 0 ; i < sizeof(pReq->channelList) ; i++ )
	{
		ch = WL_ReadByte(&pReq->channelList[i]);

		if( ch == 0 ) break;

		// チャンネル番号をチェック
		if( CheckEnableChannel(ch) == 0 ) return WL_CMDRES_INVALID_PARAM;
	}

	// Set Parameters
	WSetBssid(pReq->bssid);
	WSetSsid(pReq->ssidLength, pReq->ssid);

	// Save buffer pointer
	pMLME->pReq.Scan = (WlMlmeScanReq*)pReqt;
	pMLME->pCfm.Scan = (WlMlmeScanCfm*)pCfmt;

	// Set State
	pMLME->State = MLME_STATE_SCAN_STARTUP;

	// Execute TASK
	AddTask(TASK_NORMAL_PRIORITY,MLME_SCAN_TASK_ID);

	return WL_CMDRES_OPERATING_MLME;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_JoinReqCmd
// Description: MLME-Join.Request
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/02/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 MLME_JoinReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;
	LPMLME_MAN		pMLME = &wlMan->MLME;
	WlMlmeJoinReq* pReq = (WlMlmeJoinReq*)pReqt;
//	WlMlmeJoinCfm* pCfm = (WlMlmeJoinCfm*)pCfmt;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_JOIN));

	// Confirmヘッダ作成
	pCfmt->header.length = CalcCfmMsgLength(WlMlmeJoinCfm);

	// Check Operation Mode
	if( (pConfig->Mode != WL_CMDLABEL_MODE_HOTSPOT) &&
		(pConfig->Mode != WL_CMDLABEL_MODE_CHILD)   )
	{
		return WL_CMDRES_ILLEGAL_MODE;
	}

	// Check Station STATUS
	if( pWork->STA < STA_CLASS1 )
	{
		return WL_CMDRES_STATE_WRONG;
	}
	WSetStaState(STA_CLASS1);

	// Check Parameters
	if( pReq->bssDesc.bssid[0] & 0x0001                             		) return WL_CMDRES_INVALID_PARAM;
	if( pReq->bssDesc.ssidLength        == 0                    		    ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->bssDesc.ssidLength        >  MAX_SSID_LENGTH       		    ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->bssDesc.beaconPeriod      <  MIN_BEACON_PERIOD      			) return WL_CMDRES_INVALID_PARAM;
	if( pReq->bssDesc.beaconPeriod      >  MAX_BEACON_PERIOD     		    ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->bssDesc.dtimPeriod        >  MAX_DTIM_PERIOD         			) return WL_CMDRES_INVALID_PARAM;
	if( pReq->bssDesc.channel & 0xFFF0										) return WL_CMDRES_INVALID_PARAM;
	if( CheckEnableChannel(pReq->bssDesc.channel) == 0     		    	    ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->bssDesc.rateSet.basic   & ~MASK_BRS							) return WL_CMDRES_INVALID_PARAM;
	if( pReq->bssDesc.rateSet.support & ~MASK_SRS							) return WL_CMDRES_INVALID_PARAM;
	if( pReq->bssDesc.rateSet.basic   == 0									) return WL_CMDRES_INVALID_PARAM;
	if( (pReq->bssDesc.rateSet.support | pReq->bssDesc.rateSet.basic) == 0	) return WL_CMDRES_INVALID_PARAM;
	if( pReq->timeOut                   > MAX_JOIN_TIMEOUT					) return WL_CMDRES_INVALID_PARAM;

	// チェックサム確認
	#ifndef	SDK_NOCHK_ERR_WL
	if( FLASH_VerifyCheckSum(NULL) != 0 ) return WL_CMDRES_FLASH_ERR;
	#endif

	// Set Parameters
	if((pReq->bssDesc.capaInfo & B_CAPA_SHORTPREAMBLE)==0)
	{
		WSetPreambleType(WL_CMDLABEL_PREAMBLE_LONG);
	}
	WSetBssid(pReq->bssDesc.bssid);
	WSetSsid(pReq->bssDesc.ssidLength, pReq->bssDesc.ssid);
	WSetBeaconPeriod(pReq->bssDesc.beaconPeriod);
	WSetChannel(pReq->bssDesc.channel,FALSE);
	WSetRateSet((LPRATE_SET)&pReq->bssDesc.rateSet);

	// Save Confirm buffer pointer
	pMLME->pReq.Join = (WlMlmeJoinReq*)pReqt;
	pMLME->pCfm.Join = (WlMlmeJoinCfm*)pCfmt;

	// Set State
	pMLME->State = MLME_STATE_JOIN_STARTUP;

	// Execute TASK
	AddTask(TASK_NORMAL_PRIORITY,MLME_JOIN_TASK_ID);

	return WL_CMDRES_OPERATING_MLME;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_AuthReqCmd
// Description: MLME-Authenticate.Request
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/02/2003  Seyama  Procedure created
// 09/24/2003  Seyama  Confirm初期化をRequestのBackupの後に修正
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 MLME_AuthReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;
	LPMLME_MAN		pMLME = &wlMan->MLME;
	WlMlmeAuthReq* pReq = (WlMlmeAuthReq*)pReqt;
	WlMlmeAuthCfm* pCfm = (WlMlmeAuthCfm*)pCfmt;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_AUTH));

	// Confirmヘッダ作成
	pCfmt->header.length = CalcCfmMsgLength(WlMlmeAuthCfm);

	// Check Operation Mode
	if( (pConfig->Mode != WL_CMDLABEL_MODE_HOTSPOT) &&
		(pConfig->Mode != WL_CMDLABEL_MODE_CHILD) )
	{
		return WL_CMDRES_ILLEGAL_MODE;
	}

	// Check Station STATUS
	if( pWork->STA < STA_CLASS1 )
	{
		return WL_CMDRES_STATE_WRONG;
	}

	// Check Parameters
	if( pReq->peerMacAdrs[0] & 0x0001                     ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->algorithm                > MAX_AUTHTYPE     ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->timeOut                  > MAX_AUTH_TIMEOUT ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->timeOut                  < MIN_AUTH_TIMEOUT ) return WL_CMDRES_INVALID_PARAM;

	// ステート設定
	WSetStaState(STA_CLASS1);

	// Save buffer pointer
	pMLME->pReq.Auth = pReq;
	pMLME->pCfm.Auth = pCfm;

	// Set State
	pMLME->State = MLME_STATE_AUTH_STARTUP;

	// Confirm初期化
	pCfm->algorithm      = pMLME->pReq.Auth->algorithm;
	WSetMacAdrs1(pCfm->peerMacAdrs,pMLME->pReq.Auth->peerMacAdrs);

	// Execute Task directly
	MLME_AuthTask();

	return WL_CMDRES_OPERATING_MLME;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_DeAuthReqCmd
// Description: MLME-DeAuthenticate.Request
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/02/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 MLME_DeAuthReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlMlmeDeAuthReq* pReq = (WlMlmeDeAuthReq*)pReqt;
	WlMlmeDeAuthCfm* pCfm = (WlMlmeDeAuthCfm*)pCfmt;
	LPTXFRM			pFrm;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_DEAUTH));

	// Confirmヘッダ作成
	pCfmt->header.length  = CalcCfmMsgLength(WlMlmeDeAuthCfm);

	// Check Operation Mode
	if( (wlMan->Config.Mode != WL_CMDLABEL_MODE_HOTSPOT) &&
		(wlMan->Config.Mode != WL_CMDLABEL_MODE_CHILD) &&
		(wlMan->Config.Mode != WL_CMDLABEL_MODE_PARENT)     )
	{
		return WL_CMDRES_ILLEGAL_MODE;
	}

	// Check Station STATUS
	if( wlMan->Work.STA < STA_CLASS2 )
	{
		return WL_CMDRES_STATE_WRONG;
	}

	// Check Parameters
	if( ((wlMan->Config.Mode == WL_CMDLABEL_MODE_HOTSPOT) ||
		 (wlMan->Config.Mode == WL_CMDLABEL_MODE_CHILD) )&&
		(pReq->peerMacAdrs[0] & 0x0001) ) 
//	if(wlMan->Config.Mode == WL_CMDLABEL_MODE_HOTSPOT) 	
	{
		return WL_CMDRES_INVALID_PARAM;
	}

	// Confirm初期化
	WSetMacAdrs1(pCfm->peerMacAdrs,pReq->peerMacAdrs);

	// DeAuthフレーム準備
	pFrm = (LPTXFRM)MakeDeAuthFrame( pCfm->peerMacAdrs, pReq->reasonCode );
	if( (u32)pFrm == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		// メモリ不足
		return WL_CMDRES_NOT_ENOUGH_MEM;
	}

	// Save buffer pointer
	wlMan->MLME.pReq.DeAuth = pReq;
	wlMan->MLME.pCfm.DeAuth = pCfm;

	// DeAuth送信中
	wlMan->MLME.State = MLME_STATE_DEAUTH_ING;

	if( pReq->peerMacAdrs[0] & 0x0001 )
	{

		CAM_AddBcFrame( &wlMan->HeapMan.TmpBuf, CalcReqAdrsFromFrame(pFrm) );

		// PSな子機があるとき、BCの送信はDTIM後
		if( (wlMan->CamMan.PowerMgtMode & ~wlMan->CamMan.NotClass3) == 0 )
		{
			TxqBroadCast();
		}
	}
	else
	{
		// データフレームの削除
		DeleteTxFrameByAdrs(pReq->peerMacAdrs);

		// DeAuthフレーム送信
		TxManCtrlFrame((LPTXFRM)pFrm);
	}

	return WL_CMDRES_OPERATING_MLME;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_AssReqCmd
// Description: MLME-Associate.Request
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/02/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 MLME_AssReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlMlmeAssReq* pReq = (WlMlmeAssReq*)pReqt;
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;
	LPMLME_MAN		pMLME = &wlMan->MLME;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_ASS));

	// Confirmヘッダ作成
	pCfmt->header.length = CalcCfmMsgLength(WlMlmeAssCfm);

	// Check Operation Mode
	if( (pConfig->Mode != WL_CMDLABEL_MODE_HOTSPOT) &&
		(pConfig->Mode != WL_CMDLABEL_MODE_CHILD) )
	{
		return WL_CMDRES_ILLEGAL_MODE;
	}

	// Check Station STATUS
	if( pWork->STA < STA_CLASS2 )
	{
		return WL_CMDRES_STATE_WRONG;
	}

	// Check Parameters
	if( pReq->peerMacAdrs[0] & 0x0001 != 0                ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->listenInterval == 0                         ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->listenInterval >  MAX_LISTEN_INTERVAL       ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->timeOut        > MAX_ASS_TIMEOUT            ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->timeOut        < MIN_ASS_TIMEOUT            ) return WL_CMDRES_INVALID_PARAM;

	// Clear my AID
	WSetStaState(STA_CLASS2);
	WClearAids();

	// Set Parameters
	pWork->ListenInterval      = pReq->listenInterval;
	pWork->CurrListenInterval  = pReq->listenInterval;

	// Save buffer pointer
	pMLME->pReq.Ass = (WlMlmeAssReq*)pReqt;
	pMLME->pCfm.Ass = (WlMlmeAssCfm*)pCfmt;

	// Set State
	pMLME->State = MLME_STATE_ASS_STARTUP;

	// Execute Ass Task directly
	MLME_AssTask();

	return WL_CMDRES_OPERATING_MLME;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_ReAssReqCmd
// Description: MLME-ReAssociate.Request
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/02/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 MLME_ReAssReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlMlmeReAssReq* pReq = (WlMlmeReAssReq*)pReqt;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPMLME_MAN		pMLME = &wlMan->MLME;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_REASS));

	// Confirmヘッダ作成
	pCfmt->header.length = CalcCfmMsgLength(WlMlmeReAssCfm);

	// Check Operation Mode
	if( (pConfig->Mode != WL_CMDLABEL_MODE_HOTSPOT) &&
		(pConfig->Mode != WL_CMDLABEL_MODE_CHILD) )
	{
		return WL_CMDRES_ILLEGAL_MODE;
	}

	// Check Station STATUS
	if( pWork->STA < STA_CLASS2 )
	{
		return WL_CMDRES_STATE_WRONG;
	}

	// Check Parameters
	if( pReq->newApMacAdrs[0] & 0x0001                    ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->listenInterval <  MIN_LISTEN_INTERVAL       ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->listenInterval >  MAX_LISTEN_INTERVAL       ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->timeOut        > MAX_REASS_TIMEOUT          ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->timeOut        < MIN_REASS_TIMEOUT          ) return WL_CMDRES_INVALID_PARAM;

	// Set Parameters
	pWork->ListenInterval      = pReq->listenInterval;
	pWork->CurrListenInterval  = pReq->listenInterval;

	// Save Confirm buffer pointer
	pMLME->pReq.ReAss = (WlMlmeReAssReq*)pReqt;
	pMLME->pCfm.ReAss = (WlMlmeReAssCfm*)pCfmt;

	// Set State
	pMLME->State = MLME_STATE_REASS_STARTUP;

	// Execute ReAss Task directly
	MLME_ReAssTask();

	return WL_CMDRES_OPERATING_MLME;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_DisAssReqCmd
// Description: MLME-DisAssociate.Request
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/02/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
u16 MLME_DisAssReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlMlmeDisAssReq* pReq = (WlMlmeDisAssReq*)pReqt;
	LPMLME_MAN		pMLME = &wlMan->MLME;
	LPTXFRM			pFrm;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_DISASS));

	// Confirmヘッダ作成
	pCfmt->header.length = CalcCfmMsgLength(WlMlmeDisAssCfm);

	// Check Operation Mode
	if( wlMan->Config.Mode == WL_CMDLABEL_MODE_TEST )
	{
		return WL_CMDRES_ILLEGAL_MODE;
	}

	// Check Parameters
	if( (wlMan->Config.Mode != WL_CMDLABEL_MODE_PARENT) &&
		(pReq->peerMacAdrs[0] & 0x0001) )
	{
		return WL_CMDRES_INVALID_PARAM;
	}

	// Check Station STATUS
	if( wlMan->Work.STA != STA_CLASS3 )
	{
		return WL_CMDRES_STATE_WRONG;
	}

	// DisAssフレーム準備
	pFrm = (LPTXFRM)MakeDisAssFrame(pReq->peerMacAdrs, pReq->reasonCode);
	if( (u32)pFrm == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		// メモリ不足
		return WL_CMDRES_NOT_ENOUGH_MEM;
	}

	// Save buffer pointer
	pMLME->pReq.DisAss = (WlMlmeDisAssReq*)pReqt;
	pMLME->pCfm.DisAss = (WlMlmeDisAssCfm*)pCfmt;

	// DisAss送信中
	pMLME->State = MLME_STATE_DISASS_ING;

	if( pReq->peerMacAdrs[0] & 0x0001 )
	{
		// FrameTime
		pFrm->FirmHeader.FrameTime = wlMan->Work.IntervalCount;

		CAM_AddBcFrame( &wlMan->HeapMan.TmpBuf, CalcReqAdrsFromFrame(pFrm) );

		// PSな子機があるとき、BCの送信はDTIM後
		if( (wlMan->CamMan.PowerMgtMode & ~wlMan->CamMan.NotClass3) == 0 )
		{
			TxqPri(QID_BROADCAST);
		}
	}
	else
	{
		// データフレームの削除
		DeleteTxFrameByAdrs(pReq->peerMacAdrs);

		// DisAssフレーム送信
		TxManCtrlFrame((LPTXFRM)pFrm);
	}

	return WL_CMDRES_OPERATING_MLME;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_StartReqCmd
// Description: MLME-Start.Request
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/02/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 MLME_StartReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlMlmeStartReq* pReq = (WlMlmeStartReq*)pReqt;
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_START));

	// Confirmヘッダ作成
	pCfmt->header.length = CalcCfmMsgLength(WlMlmeStartCfm);

	// Check Operation Mode
	if( (pConfig->Mode != WL_CMDLABEL_MODE_PARENT) &&
		(pConfig->Mode != WL_CMDLABEL_MODE_TEST) )
	{
		return WL_CMDRES_ILLEGAL_MODE;
	}

	// Check Station STATUS
	if( pWork->STA != STA_CLASS1 )
	{
		return WL_CMDRES_STATE_WRONG;
	}

	// Check Parameters
	if( pReq->ssidLength          >  MAX_SSID_LENGTH                ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->ssidLength          == 0								) return WL_CMDRES_INVALID_PARAM;
	if( pReq->beaconPeriod        <  MIN_BEACON_PERIOD			    ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->beaconPeriod        >  MAX_BEACON_PERIOD			    ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->dtimPeriod          == 0							    ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->dtimPeriod          >  MAX_DTIM_PERIOD			    ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->channel             &  0xFFF0							) return WL_CMDRES_INVALID_PARAM;
	if( CheckEnableChannel(pReq->channel) == 0                      ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->basicRateSet        == 0                              ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->basicRateSet        &  ~MASK_BRS                      ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->supportRateSet      == 0                              ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->supportRateSet      &  ~MASK_SRS                      ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->gameInfoLength      >  MAX_GAMEINFO_LENGTH            ) return WL_CMDRES_INVALID_PARAM;

	// チェックサム確認
	#ifndef	SDK_NOCHK_ERR_WL
	if( FLASH_VerifyCheckSum(NULL) != 0 ) return WL_CMDRES_FLASH_ERR;
	#endif

	// Set Parameters
	if( pConfig->Mode == WL_CMDLABEL_MODE_TEST )
	{
		WSetBssid((u16*)BC_ADRS);
	}
	else
	{
		WSetBssid(pConfig->MacAdrs);
	}
	WSetSsid(pReq->ssidLength, pReq->ssid);
	WSetBeaconPeriod(pReq->beaconPeriod);
	WSetDTIMPeriod(pReq->dtimPeriod);
	WSetChannel(pReq->channel,FALSE);
	WSetRateSet((LPRATE_SET)&pReq->basicRateSet);
	WInitGameInfo( pReq->gameInfoLength, pReq->gameInfo );

	// GameInfo更新フラグOFF
	pWork->bUpdateGameInfo = FALSE;

	// Start
	WStart();

	return	WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_MeasChannelReqCmd
// Description: MLME-MeasureChannel.Request
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/02/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 MLME_MeasChanReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	LPMLME_MAN	pMLME = &wlMan->MLME;
	WlMlmeMeasChanReq* pReq = (WlMlmeMeasChanReq*)pReqt;
//	WlMlmeMeasChanCfm* pCfm = (WlMlmeMeasChanCfm*)pCfmt;
	u32	i,ch;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_MSCH));

	// Confirmヘッダ作成
	pCfmt->header.length = CalcCfmMsgLength(WlMlmeMeasChanCfm);

	// Check Station STATUS
	if( wlMan->Work.STA != STA_CLASS1 )
	{
		return WL_CMDRES_STATE_WRONG;
	}

	// Check Parameters
	if( pReq->ccaMode     > MAX_CCA_MODE              ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->edThreshold > MAX_ED_THRESHOLD          ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->measureTime == 0                        ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->measureTime > MAX_MEASURE_TIME          ) return WL_CMDRES_INVALID_PARAM;
	for( i = 0 ; i < sizeof(pReq->channelList) ; i++ )
	{
		ch = WL_ReadByte(&pReq->channelList[i]);

		if( ch == 0 ) break;

		// チャンネル番号をチェック
		if( CheckEnableChannel(ch) == 0 ) return WL_CMDRES_INVALID_PARAM;
	}
	if( i == 0 ) return WL_CMDRES_INVALID_PARAM;

	// Save Confirm buffer pointer
	pMLME->pReq.MeasChannel = (WlMlmeMeasChanReq*)pReqt;
	pMLME->pCfm.MeasChannel = (WlMlmeMeasChanCfm*)pCfmt;

	// Set State
	pMLME->State = MLME_STATE_MEAS_STARTUP;

	// Confirmメッセージ生成
	pCfmt->resultCode = WL_CMDRES_OPERATING_MLME;

	// Execute TASK
	MLME_MeasChannelTask();

	return WL_CMDRES_OPERATING_MLME;
}

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                       MLME タスク関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//    SCAN タスク
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_ScanTask
// Description: スキャンタスク						(MLME_SCAN_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/04/2003  Seyama  Procedure created
// 09/08/2003  Seyama  実体追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void MLME_ScanTask(void)
{
	LPMLME_MAN	pMLME = &wlMan->MLME;
	LPWORK_PARAM	pWork   = &wlMan->Work;
	void* pFrm;
	u32	bTask;
	u16	ch;

	// ステートチェック
	#if	(DEBUG)
	if( (pMLME->State & MLME_STATE_MAIN_MASK) != MLME_STATE_SCAN )
	{
		DbgPuts("Not Scan State!!\r");
		return;
	}
	#endif

	// Not Execute Scan Task
	bTask = FALSE;

	// Check State Task
	switch(pMLME->State)
	{
	case	MLME_STATE_SCAN_STARTUP:

		// For Debug
		DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_SCAN_IN));

		// Set State
		WSetStaState(STA_CLASS1);

		// Set Mode
		pWork->Mode = WL_CMDLABEL_MODE_CHILD;

		// 変数の初期化
		pMLME->pCfm.Scan->bssDescCount = 0;
		pMLME->pCfm.Scan->foundMap     = 0;
		pMLME->Work.Scan.ChannelCount  = 0;
		pMLME->Work.Scan.bFound        = 0;
		if( pMLME->pReq.Scan->scanType == WL_CMDLABEL_SCAN_ACTIVE )
		{
			pMLME->Work.Scan.TxPeriod      = (pMLME->pReq.Scan->maxChannelTime+3) / 4;
			if( pMLME->Work.Scan.TxPeriod < MIN_CHANNEL_TIME )
			{
				pMLME->Work.Scan.TxPeriod = MIN_CHANNEL_TIME;
			}
		}
		else
		{
			pMLME->Work.Scan.TxPeriod      = pMLME->pReq.Scan->maxChannelTime;
		}
		#if	(EMU_MACREG)
		pMLME->Work.Scan.TxPeriod = pMLME->pReq.Scan->maxChannelTime;
		#endif

		// Confirmメッセージ生成
		pMLME->pCfm.Scan->resultCode = WL_CMDRES_SUCCESS;

		// breakなし
		//break;

	case	MLME_STATE_SCAN_SETCHANNEL:
		
		// For Debug
		DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_SCAN_CH));

		// チャンネル読み出し
		ch = WL_ReadByte(&pMLME->pReq.Scan->channelList[pMLME->Work.Scan.ChannelCount]);
		if( ch == 0 )
		{
			// Scan終了
			pMLME->State = MLME_STATE_SCAN_FIN;
			bTask = TRUE;
			break;
		}
		pMLME->Work.Scan.ChannelCount++;

		// 変数初期化
		pMLME->Work.Scan.ElapseTime = 0;

		// チェックサム確認
		#ifndef	SDK_NOCHK_ERR_WL
		if( FLASH_VerifyCheckSum(NULL) != 0 )
		{
			// Confirmメッセージ生成
			pMLME->pCfm.Scan->resultCode = WL_CMDRES_FLASH_ERR;

			// End of Scan
			pMLME->State = MLME_STATE_SCAN_FIN;
			
			// Execute Task
			bTask = TRUE;
			break;
		}
		#endif

		// 初めの場合は無線開始処理を行う
		if( pMLME->State == MLME_STATE_SCAN_STARTUP )
		{
			#if	(BBP_RF_REGCHK)
			u32 CheckBbpRfRegs(u16* p);

			// チャンネル設定
			WSetChannel(ch,FALSE);

			// BBP,RFレジスタ確認
			if( CheckBbpRfRegs(&pMLME->pCfm.Scan->foundMap) != 0 )
			{
				// Error
				// Confirmメッセージ生成
				pMLME->pCfm.Scan->resultCode = WL_CMDRES_FAILURE;

				// ステートクリア
				pMLME->State = MLME_STATE_IDLE;	

				// Restore Mode
				pWork->Mode = wlMan->Config.Mode;

				// MLME-Scan.Confirmの発行
				IssueMlmeConfirm();
				break;
			}
			#else
			// チャンネル設定
			WSetChannel(ch,FALSE);
			#endif
			
			// 無線開始
			WStart();
		}
		else
		{
			// チャンネル設定
			WSetChannel(ch,FALSE);

			// PLL Lock Wait
			//WWaitus(1500);
			// RFの起動時間はMACにより待たれるのでそれまで送信しない
		}

		#if	(DEBUG)
		// PLL ロック確認
		WWaitus(1500);

		if( !CheckPllLock() )
		{
			Print("PLL Err(%u)\r\n",ch);
		}
		#endif

		// Scan開始
		pMLME->State = MLME_STATE_SCAN_START;
//		bTask = TRUE;
//		break;

	case	MLME_STATE_SCAN_START:
	case	MLME_STATE_SCAN_ING:

		// For Debug
		DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_SCAN_ST));

		// スキャン中に設定
		pMLME->State = MLME_STATE_SCAN_ING;

		// スキャンタイプ選択
		if( pMLME->pReq.Scan->scanType == WL_CMDLABEL_SCAN_ACTIVE )
		{
			// Probe Requestの準備
			pFrm = MakeProbeReqFrame( pMLME->pReq.Scan->bssid );
			if( (u32)pFrm == HEAPBUF_NOT_ENOUGH_MEMORY )
			{
				// メモリ不足
				pMLME->pCfm.Scan->resultCode = WL_CMDRES_NOT_ENOUGH_MEM;

				// ステートクリア
				pMLME->State = MLME_STATE_SCAN_FIN;
				bTask = TRUE;
				break;
			}

			// Probe Requestの送信
			TxManCtrlFrame((LPTXFRM)pFrm);
		}

		// タイマスタート
		SetupTimeOut( pMLME->Work.Scan.TxPeriod, MLME_ScanTimeOut );
		break;


	case	MLME_STATE_SCAN_FIN:
		
		// For Debug
		DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_SCAN_FIN));

		// ステートクリア
		pMLME->State = MLME_STATE_IDLE;	

		// 無線停止
		WStop();

		// Restore Mode
		pWork->Mode = wlMan->Config.Mode;

		// MLME-Scan.Confirmの発行
		IssueMlmeConfirm();
		break;
	}

	if(bTask)
	{
		AddTask( TASK_NORMAL_PRIORITY, MLME_SCAN_TASK_ID );
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_ScanTimeOut
// Description: Scan Timeout関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/08/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void MLME_ScanTimeOut(void* arg)
{
#pragma	unused(arg)
	LPMLME_MAN	pMLME = &wlMan->MLME;

	#if	(DEBUG)
	if( pMLME->State != MLME_STATE_SCAN_ING )
	{
		DbgPuts("ScanTimeout Err\r");
		return;
	}
	#endif

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_SCAN_TO));

	// More?
	pMLME->Work.Scan.ElapseTime += pMLME->Work.Scan.TxPeriod;
	if( pMLME->Work.Scan.ElapseTime >= pMLME->pReq.Scan->maxChannelTime )
	{
		// 次のステート設定
		if( pMLME->Work.Scan.ChannelCount < 16 )
		{
			pMLME->State = MLME_STATE_SCAN_SETCHANNEL;
		}
		else
		{
			pMLME->State = MLME_STATE_SCAN_FIN;
		}
	}
	else
	{
		// More Tx
	}

	// Scanタスクのキューイング
	AddTask( TASK_NORMAL_PRIORITY, MLME_SCAN_TASK_ID );
}

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//    JOIN タスク
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_JoinTask
// Description: Joinタスク							(MLME_JOIN_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/04/2003  Seyama  Procedure created
// 09/08/2003  Seyama  実体追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void MLME_JoinTask(void)
{
	LPMLME_MAN	pMLME = &wlMan->MLME;

	// ステートチェック
	#if	(DEBUG)
	if( (pMLME->State & MLME_STATE_MAIN_MASK) != MLME_STATE_JOIN )
	{
		DbgPuts("Not Join State!!\r");
		return;
	}
	#endif

	switch(pMLME->State)
	{
	case	MLME_STATE_JOIN_STARTUP:

		// For Debug
		DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_JOIN_IN));
		DbgSetDDO(DDO_WL_CONNECT,DDO_WL_CONNECT_JOIN);

		// 無線開始
		WStart();

		// 変数初期化
		pMLME->Work.Join.Result = FALSE;
		pMLME->Work.Join.Status = WL_CMDLABEL_STS_SUCCESSFUL;

		// 次のステート
		pMLME->State = MLME_STATE_JOIN_ING;

		// タイマスタート
		SetupTimeOut( pMLME->pReq.Join->timeOut, MLME_JoinTimeOut );
		break;


//	case	MLME_STATE_JOIN_ING:
//		break;


	case	MLME_STATE_JOIN_FIN:

		// For Debug
		DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_JOIN_FIN));
		DbgClrDDO(DDO_WL_CONNECT,DDO_WL_CONNECT_JOIN);

		// 結果
		pMLME->pCfm.Join->resultCode = pMLME->Work.Join.Result;
		pMLME->pCfm.Join->statusCode = pMLME->Work.Join.Status;

		// 失敗なら無線停止
		if( pMLME->Work.Join.Result != WL_CMDRES_SUCCESS ) WStop();

		// ステートクリア
		pMLME->State = MLME_STATE_IDLE;	

		// MLME-Join.Confirmの発行
		IssueMlmeConfirm();
		break;
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_JoinTimeOut
// Description: Join Timeout関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/08/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void MLME_JoinTimeOut(void* arg)
{
#pragma	unused(arg)
	LPMLME_MAN	pMLME = &wlMan->MLME;

	#if	(DEBUG)
	if( pMLME->State != MLME_STATE_JOIN_ING )
	{
		DbgPuts("JoinTimeout Err\r");
		return;
	}
	#endif

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_JOIN_TO));

	// 結果
	pMLME->Work.Join.Result = WL_CMDRES_TIMEOUT;

	// 次のステート設定
	pMLME->State = MLME_STATE_JOIN_FIN;

	// Joinタスクのキューイング
	AddTask( TASK_NORMAL_PRIORITY, MLME_JOIN_TASK_ID );
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//    AUTH タスク
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_AuthTask
// Description: Authenticatinoタスク				(MLME_AUTH_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/04/2003  Seyama  Procedure created
// 09/08/2003  Seyama  実体追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void MLME_AuthTask(void)
{
	LPMLME_MAN	pMLME = &wlMan->MLME;
	LPAUTH_FRAME	pFrm;

	// ステートチェック
	#if	(DEBUG)
	if( (pMLME->State & MLME_STATE_MAIN_MASK) != MLME_STATE_AUTH )
	{
		DbgPuts("Not Auth State!!\r");
		return;
	}
	#endif

	switch(pMLME->State)
	{
	case	MLME_STATE_AUTH_STARTUP:

		// For Debug
		DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_AUTH_IN));
		DbgSetDDO(DDO_WL_CONNECT,DDO_WL_CONNECT_AUTH);

		// Authフレーム準備
		pFrm = MakeAuthFrame( pMLME->pReq.Auth->peerMacAdrs, 0 );
		if( (u32)pFrm == HEAPBUF_NOT_ENOUGH_MEMORY )
		{
			// メモリ不足
			pMLME->pCfm.Auth->resultCode = WL_CMDRES_NOT_ENOUGH_MEM;

			// ステートクリア
			pMLME->State = MLME_STATE_AUTH_FIN;

			// Authタスクのキューイング
			AddTask( TASK_NORMAL_PRIORITY, MLME_AUTH_TASK_ID );
		}
		else
		{
			// Authフレームのフィールド設定
			pFrm->Body.AlgoType   = pMLME->pReq.Auth->algorithm;
			pFrm->Body.SeqNum     = 1;
			pFrm->Body.StatusCode = 0;

			// 次のステート
			pMLME->State = MLME_STATE_AUTH_ING;

			// Authフレーム送信
			TxManCtrlFrame((LPTXFRM)pFrm);

			// タイマスタート
			SetupTimeOut( pMLME->pReq.Auth->timeOut, MLME_AuthTimeOut );
		}
		break;


//	case	MLME_STATE_AUTH_ING:
//		break;


	case	MLME_STATE_AUTH_FIN:

		// For Debug
		DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_AUTH_FIN));
		DbgClrDDO(DDO_WL_CONNECT,DDO_WL_CONNECT_AUTH);

		// 未送信フレームを削除
		ResetTxqPri(QID_MANCTRL);
		ClearQueuedPri(QID_MANCTRL);
		MessageDeleteTx(QID_MANCTRL,FALSE);

		// ステートクリア
		pMLME->State = MLME_STATE_IDLE;	

		// MLME-Auth.Confirmの発行
		IssueMlmeConfirm();
		break;
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_AuthTimeOut
// Description: Auth Timeout関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/08/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void MLME_AuthTimeOut(void* arg)
{
#pragma	unused(arg)
	LPMLME_MAN	pMLME = &wlMan->MLME;

	#if	(DEBUG)
	if( (pMLME->State != MLME_STATE_AUTH_ING) &&
		(pMLME->State != MLME_STATE_AUTH_ING2) )
	{
		DbgPuts("AuthTimeout Err\r");
		return;
	}
	#endif

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_AUTH_TO));

	// Confirm Result格納
	pMLME->pCfm.Auth->resultCode = WL_CMDRES_TIMEOUT;

	// 次のステート設定
	pMLME->State = MLME_STATE_AUTH_FIN;

	// Authタスクのキューイング
	AddTask( TASK_NORMAL_PRIORITY, MLME_AUTH_TASK_ID );
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//    ASS タスク
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_AssTask
// Description: Associationタスク					(MLME_ASS_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/04/2003  Seyama  Procedure created
// 09/08/2003  Seyama  実体追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void MLME_AssTask(void)
{
	LPMLME_MAN	pMLME = &wlMan->MLME;
	void*	pFrm;

	// ステートチェック
	#if	(DEBUG)
	if( (pMLME->State & MLME_STATE_MAIN_MASK) != MLME_STATE_ASS )
	{
		DbgPuts("Not Ass State!!\r");
		return;
	}
	#endif

	switch(pMLME->State)
	{
	case	MLME_STATE_ASS_STARTUP:

		// For Debug
		DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_ASS_IN));
		DbgSetDDO(DDO_WL_CONNECT,DDO_WL_CONNECT_ASS);

		// AssReqフレーム準備
		pFrm = MakeAssReqFrame(pMLME->pReq.Ass->peerMacAdrs);
		if( (u32)pFrm == HEAPBUF_NOT_ENOUGH_MEMORY )
		{
			// メモリ不足
			pMLME->pCfm.Ass->resultCode = WL_CMDRES_NOT_ENOUGH_MEM;

			// ステートクリア
			pMLME->State = MLME_STATE_ASS_FIN;	

			// Assタスクのキューイング
			AddTask( TASK_NORMAL_PRIORITY, MLME_ASS_TASK_ID );
		}
		else
		{
			// 次のステート
			pMLME->State = MLME_STATE_ASS_ING;

			// Assフレーム送信
			TxManCtrlFrame((LPTXFRM)pFrm);

			// タイマスタート
			SetupTimeOut( pMLME->pReq.Ass->timeOut, MLME_AssTimeOut );
		}
		break;


//	case	MLME_STATE_ASS_ING:
//		break;


	case	MLME_STATE_ASS_FIN:

		// For Debug
		DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_ASS_FIN));
		DbgClrDDO(DDO_WL_CONNECT,DDO_WL_CONNECT_ASS);

		// 未送信フレームを削除
		ResetTxqPri(QID_MANCTRL);
		ClearQueuedPri(QID_MANCTRL);
		MessageDeleteTx(QID_MANCTRL,FALSE);

		// ステートクリア
		pMLME->State = MLME_STATE_IDLE;	

		// MLME-Associate.Confirmの発行
		IssueMlmeConfirm();
		break;
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_AssTimeOut
// Description: Ass Timeout関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/08/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void MLME_AssTimeOut(void* arg)
{
#pragma	unused(arg)
	LPMLME_MAN	pMLME = &wlMan->MLME;

	#if	(DEBUG)
	if( pMLME->State != MLME_STATE_ASS_ING )
	{
		DbgPuts("AssTimeout Err\r");
		return;
	}
	#endif

	// For Debug
	DbgWlPutchar(B_WL_DBG_MLME,(WL_DBG_MLME_ASS_TO));

	// Confirm Result格納
	pMLME->pCfm.Ass->resultCode = WL_CMDRES_TIMEOUT;

	// 次のステート設定
	pMLME->State = MLME_STATE_ASS_FIN;

	// Assタスクのキューイング
	AddTask( TASK_NORMAL_PRIORITY, MLME_ASS_TASK_ID );
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//    REASS タスク
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_ReAssTask
// Description: ReAssociationタスク					(MLME_REASS_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/04/2003  Seyama  Procedure created
// 09/08/2003  Seyama  実体追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void MLME_ReAssTask(void)
{
#ifndef	SDK_SMALL_BUILD_WL
	LPMLME_MAN	pMLME = &wlMan->MLME;
	void*	pFrm;

	// ステートチェック
	#if	(DEBUG)
	if( (pMLME->State & MLME_STATE_MAIN_MASK) != MLME_STATE_REASS )
	{
		DbgPuts("Not ReAss State!!\r");
		return;
	}
	#endif

	switch(pMLME->State)
	{
	case	MLME_STATE_REASS_STARTUP:

		// AssReqフレーム準備
		pFrm = MakeReAssReqFrame(pMLME->pReq.ReAss->newApMacAdrs);
		if( (u32)pFrm == HEAPBUF_NOT_ENOUGH_MEMORY )
		{
			// メモリ不足
			pMLME->pCfm.ReAss->resultCode = WL_CMDRES_NOT_ENOUGH_MEM;

			// ステートクリア
			pMLME->State = MLME_STATE_REASS_FIN;	

			// ReAssタスクのキューイング
			AddTask( TASK_NORMAL_PRIORITY, MLME_REASS_TASK_ID );
		}
		else
		{
			// 次のステート
			pMLME->State = MLME_STATE_REASS_ING;

			// ReAssフレーム送信
			TxManCtrlFrame((LPTXFRM)pFrm);

			// タイマスタート
			SetupTimeOut( pMLME->pReq.ReAss->timeOut, MLME_ReAssTimeOut );
		}
		break;


//	case	MLME_STATE_REASS_ING:
//		break;


	case	MLME_STATE_REASS_FIN:

		// 未送信フレームを削除
		ClearQueuedPri(QID_MANCTRL);
		MessageDeleteTx(QID_MANCTRL,FALSE);

		// ステートクリア
		pMLME->State = MLME_STATE_IDLE;	

		// MLME-ReAssociate.Confirmの発行
		IssueMlmeConfirm();
		break;
	}
#endif
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_ReAssTimeOut
// Description: ReAss Timeout関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/08/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
static void MLME_ReAssTimeOut(void* arg)
{
#pragma	unused(arg)
	LPMLME_MAN	pMLME = &wlMan->MLME;

	#if	(DEBUG)
	if( wlMan->MLME.State != MLME_STATE_REASS_ING )
	{
		DbgPrint("ReAssTimeout Err(%x)\r\n",wlMan->MLME.State);
		return;
	}
	#endif

	// Confirm Result格納
	pMLME->pCfm.ReAss->resultCode = WL_CMDRES_TIMEOUT;

	// 次のステート設定
	pMLME->State = MLME_STATE_REASS_FIN;

	// ReAssタスクのキューイング
	AddTask( TASK_NORMAL_PRIORITY, MLME_REASS_TASK_ID );
}
#endif


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//    Measure Channel タスク
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_MeasChannelTask
// Description: MeasureChannelタスク			(MLME_MEASCHAN_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/10/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void MLME_MeasChannelTask(void)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPMLME_MAN	pMLME = &wlMan->MLME;
	u32	ch,ratio;

	// ステートチェック
	#if	(DEBUG)
	if( (pMLME->State & MLME_STATE_MAIN_MASK) != MLME_STATE_MEAS )
	{
		DbgPuts("Not Meas State!!\r");
		return;
	}
	#endif

	switch(pMLME->State)
	{
	case	MLME_STATE_MEAS_STARTUP:
		// 条件設定
		pMLME->Work.Measure.Channel   = 0;
		pMLME->Work.Measure.bkCCAMode = BBP_Read(BBPREG_CCA_MODE);
		pMLME->Work.Measure.bkEdTh    = BBP_Read(BBPREG_ED_TH   );
		WSetCCA_ED( pMLME->pReq.MeasChannel->ccaMode, pMLME->pReq.MeasChannel->edThreshold );

		// モード設定
		pWork->Mode = WL_CMDLABEL_MODE_MEASCHAN;

		// Confirmメッセージ生成
		pMLME->Work.Measure.sts = WL_CMDRES_SUCCESS;

		// breakなし
		//break;

	case	MLME_STATE_MEAS_SETCHANNEL:

		// 変数クリア
		pMLME->Work.Measure.Counter = 0;
		pMLME->Work.Measure.CCA     = 0;

		// チャンネル設定
		ch = WL_ReadByte(&pMLME->pReq.MeasChannel->channelList[pMLME->Work.Measure.Channel]);
		if( (ch == 0) || (pMLME->Work.Measure.Channel >= sizeof(pMLME->pReq.MeasChannel->channelList)) )
		{
			pMLME->State = MLME_STATE_MEAS_FIN;
			break;
		}

		// チェックサム確認
		#ifndef	SDK_NOCHK_ERR_WL
		if( FLASH_VerifyCheckSum(NULL) != 0 )
		{
			// Confirmメッセージ生成
			pMLME->Work.Measure.sts = WL_CMDRES_FLASH_ERR;

			// End of Scan
			pMLME->State = MLME_STATE_MEAS_FIN;
			
			// Execute Task
			break;
		}
		#endif

		// 初めは無線開始処理を行う
		if( pMLME->State == MLME_STATE_MEAS_STARTUP )
		{
			WSetChannel(ch,FALSE);

			// 無線開始
			WStart();

			// パワーステート
			pMLME->Work.Measure.bkPowerMode = *(vu16*)MREG_SET_FORCE_POWER;
			WSetForcePowerState(FPWR_STS_ACTIVE);
		}
		else
		{
			WSetChannel(ch,FALSE);
		}

		// PLL ロック確認
/*		#if	(DEBUG)
		WWaitus(1500);

		if( !CheckPllLock() )
		{
			Print("PLL Err(%u)\r\n",ch);
		}
		#endif
*/
		// 次のステート
		pMLME->State = MLME_STATE_MEAS_MEASURE;

		// タイマ開始
		SetupTimeOut( pMLME->pReq.MeasChannel->measureTime, MLME_MeasChanTimeOut );
		
		// breakなし
		//break;

	case	MLME_STATE_MEAS_MEASURE:

		// 測定中
		pMLME->Work.Measure.Counter ++;
		if( *(vu16*)MREG_SIGNAL_STATE & SIGNAL_STATE_CCA )
		{
			pMLME->Work.Measure.CCA += 100;
		}
		break;

	case	MLME_STATE_MEAS_END:

		// 測定終了
		ch = WL_ReadByte(&pMLME->pReq.MeasChannel->channelList[pMLME->Work.Measure.Channel]);
//		DbgPrint("[%u=%u/%u]",ch,pMLME->Work.Measure.CCA,pMLME->Work.Measure.Counter);
		ratio = 0;
		if( pMLME->Work.Measure.Counter != 0 )
		{
			if( pMLME->Work.Measure.CCA )
			{
				ratio = (pMLME->Work.Measure.CCA / pMLME->Work.Measure.Counter) + 1;
				if( ratio > 100 ) ratio = 100;
			}
		}
		pMLME->pCfm.MeasChannel->ccaBusyInfo[pMLME->Work.Measure.Channel] = ch | (ratio << 8);

		// 次のチャンネル
		pMLME->Work.Measure.Channel++;
		pMLME->State = MLME_STATE_MEAS_SETCHANNEL;
		break;

	case	MLME_STATE_MEAS_FIN:

		// 無線停止
		WStop();
		pWork->Mode = wlMan->Config.Mode;
		BBP_Write(BBPREG_CCA_MODE, pMLME->Work.Measure.bkCCAMode);
		BBP_Write(BBPREG_ED_TH   , pMLME->Work.Measure.bkEdTh   );
		WSetForcePowerState(pMLME->Work.Measure.bkPowerMode);

		// Confirmメッセージ生成
		pMLME->pCfm.MeasChannel->resultCode = pMLME->Work.Measure.sts;

		// ステートクリア
		pMLME->State = MLME_STATE_IDLE;

		// NULL 設定
		for( ch = pMLME->Work.Measure.Channel ; ch < sizeof(pMLME->pReq.MeasChannel->channelList) ; ch++ )
		{
			pMLME->pCfm.MeasChannel->ccaBusyInfo[ch] = 0;
		}

		// MLME-MeasureChannel.Confirmの発行
		IssueMlmeConfirm();
		break;
	}

	// タスクのキューイング
	if( pMLME->State != MLME_STATE_IDLE )
	{
		AddTask( TASK_NORMAL_PRIORITY, MLME_MEASCHAN_TASK_ID );
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_MeasChanTimeOut
// Description: Measure Channel Timeout関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/10/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void MLME_MeasChanTimeOut(void* arg)
{
#pragma	unused(arg)
	// 測定終了
	wlMan->MLME.State = MLME_STATE_MEAS_END;

	// タスクのキューイング
	AddTask( TASK_NORMAL_PRIORITY, MLME_MEASCHAN_TASK_ID );
}




//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//    BeaconLost.ind タスク
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_BeaconLostTask
// Description: BeaconLost発生
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 04/02/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void MLME_BeaconLostTask(void)
{
	MLME_IssueBeaconLostIndication(wlMan->Work.LinkAdrs);
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                  MLME Confirm発行 関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: IssueMlmeConfirm
// Description: MLMEのConfirmを送信
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 03/01/2004  Seyama   Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void IssueMlmeConfirm(void)
{
	LPHEAP_MAN	pHeapMan = &wlMan->HeapMan;
	LPCMDIF_MAN pCmdIf   = &wlMan->CmdIf;
	
	// コマンドI/F Busyクリア
	pCmdIf->Busy &= ~CMDBUSY_MLME;

	// メッセージの送信
	SendMessageToWmDirect(&pHeapMan->RequestCmd,pCmdIf->pCmd);

	// 次のコマンドを実行
	if( GetHeapBufCount(&pHeapMan->RequestCmd) != 0 )
	{
		AddTask( TASK_NORMAL_PRIORITY, REQUEST_CMD_TASK_ID );
	}
}





//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                  MLME Indicate発行 関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_IssueAuthIndication
// Description: MLME-Authenticate.Indicationの発行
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
u32 MLME_IssueAuthIndication( u16* pMacAdrs, u16 algorithm )
{
	WlMlmeAuthInd* pInd;

	// メモリ確保
	pInd = (WlMlmeAuthInd*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, sizeof(WlMlmeAuthInd));
	if( (u32)pInd == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY);
		DbgPuts(("Auth Ind buf err\r"));
		return FALSE;
	}

	// ヘッダ作成
	pInd->header.code    = WL_CMDCODE_MLME_AUTH_IND;
	pInd->header.length  = CalcIndMsgLength(WlMlmeAuthInd);

	// 内容作成
	WSetMacAdrs1(pInd->peerMacAdrs, pMacAdrs);
	pInd->algorithm      = algorithm;

	// 発行
	IssueMlmeIndication( &wlMan->HeapMan.TmpBuf, pInd );
	
	return TRUE;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_IssueDeAuthIndication
// Description: MLME-DeAuthenticate.Indicationの発行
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
u32 MLME_IssueDeAuthIndication( u16* pMacAdrs, u16 reason )
{
	WlMlmeDeAuthInd* pInd;

	// メモリ確保
	pInd = (WlMlmeDeAuthInd*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, sizeof(WlMlmeDeAuthInd));
	if( (u32)pInd == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY);
		DbgPuts(("DeAuth Ind buf err\r"));
		return FALSE;
	}

	// ヘッダ作成
	pInd->header.code    = WL_CMDCODE_MLME_DEAUTH_IND;
	pInd->header.length  = CalcIndMsgLength(WlMlmeDeAuthInd);

	// 内容作成
	WSetMacAdrs1(pInd->peerMacAdrs, pMacAdrs);
	pInd->reasonCode     = reason;

	// 発行
	IssueMlmeIndication( &wlMan->HeapMan.TmpBuf, pInd );

	return TRUE;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_IssueAssIndication
// Description: MLME-Associate.Indicationの発行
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
u32 MLME_IssueAssIndication( u16* pMacAdrs, u16 aid, LPSSID_ELEMENT pSSID )
{
	WlMlmeAssInd* pInd;
	u32	i;

	#if	(DEBUG)
	if( WL_ReadByte(&pSSID->ID) != ID_SSID_ELEMENT )
	{
		DbgPuts("AssInd(not ssid pointer)\r");
		return FALSE;
	}
	#endif

	// メモリ確保
	pInd = (WlMlmeAssInd*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, sizeof(WlMlmeAssInd));
	if( (u32)pInd == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY);
		DbgPuts(("Ass Ind buf err\r"));
		return FALSE;
	}

	// ヘッダ作成
	pInd->header.code    = WL_CMDCODE_MLME_ASS_IND;
	pInd->header.length  = CalcIndMsgLength(WlMlmeAssInd);

	// 内容作成
	WSetMacAdrs1(pInd->peerMacAdrs, pMacAdrs);
	pInd->aid            = aid & 0x0FFF;
	pInd->ssidLength     = WL_ReadByte(&pSSID->Length);
	for( i = 0 ; i < pInd->ssidLength   ; i++ )
	{
		if( i >= MAX_SSID_LENGTH )
		{
			DbgPuts("AssInd(ssid Length err)\r");
			break;
		}
		WL_WriteByte(&pInd->ssid[i],WL_ReadByte(&pSSID->SSID[i]));
	}
	for(       ; i < MAX_SSID_LENGTH ; i++ ) WL_WriteByte(&pInd->ssid[i],0);

	// 発行
	IssueMlmeIndication( &wlMan->HeapMan.TmpBuf, pInd );

	return TRUE;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_IssueReAssIndication
// Description: MLME-ReAssociate.Indicationの発行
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
u32 MLME_IssueReAssIndication( u16* pMacAdrs, u16 aid, LPSSID_ELEMENT pSSID )
{
	WlMlmeReAssInd* pInd;
	u32	i;

	#if	(DEBUG)
	if( WL_ReadByte(&pSSID->ID) != ID_SSID_ELEMENT )
	{
		DbgPuts("ReAssInd(not ssid pointer)\r");
		return FALSE;
	}
	#endif

	// メモリ確保
	pInd = (WlMlmeReAssInd*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, sizeof(WlMlmeReAssInd));
	if( (u32)pInd == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY);
		DbgPuts("ReAss Ind buf err\r");
		return FALSE;
	}

	// ヘッダ作成
	pInd->header.code    = WL_CMDCODE_MLME_REASS_IND;
	pInd->header.length  = CalcIndMsgLength(WlMlmeReAssInd);

	// 内容作成
	WSetMacAdrs1(pInd->peerMacAdrs, pMacAdrs);
	pInd->aid            = aid;
	pInd->ssidLength     = WL_ReadByte(&pSSID->Length);
	for( i = 0 ; i < pInd->ssidLength   ; i++ )
	{
		if( i >= MAX_SSID_LENGTH )
		{
			DbgPuts("ReAssInd(ssid Length err)\r");
			break;
		}
		WL_WriteByte(&pInd->ssid[i],WL_ReadByte(&pSSID->SSID[i]));
	}
	for(       ; i < MAX_SSID_LENGTH ; i++ ) WL_WriteByte(&pInd->ssid[i],0);

	// 発行
	IssueMlmeIndication( &wlMan->HeapMan.TmpBuf, pInd );

	return TRUE;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_IssueDisAssIndication
// Description: MLME-DisAssociate.Indicationの発行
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
u32 MLME_IssueDisAssIndication( u16* pMacAdrs, u16 reason )
{
	WlMlmeDisAssInd* pInd;

	// メモリ確保
	pInd = (WlMlmeDisAssInd*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, sizeof(WlMlmeDisAssInd));
	if( (u32)pInd == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY);
		DbgPuts(("DisAss Ind buf err\r"));
		return FALSE;
	}

	// ヘッダ作成
	pInd->header.code    = WL_CMDCODE_MLME_DISASS_IND;
	pInd->header.length  = CalcIndMsgLength(WlMlmeDisAssInd);

	// 内容作成
	WSetMacAdrs1(pInd->peerMacAdrs, pMacAdrs);
	pInd->reasonCode     = reason;

	// 発行
	IssueMlmeIndication( &wlMan->HeapMan.TmpBuf, pInd );

	return TRUE;
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_IssueBeaconLostIndication
// Description: MLME-BeaconLost.Indicationの発行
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
u32 MLME_IssueBeaconLostIndication( u16* pMacAdrs )
{
	WlMlmeBeaconLostInd* pInd;

	// メモリ確保
	pInd = (WlMlmeBeaconLostInd*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, sizeof(WlMlmeBeaconLostInd));
	if( (u32)pInd == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY);
		DbgPuts(("BeaconLost Ind buf err\r"));
		return FALSE;
	}

	// ヘッダ作成
	pInd->header.code    = WL_CMDCODE_MLME_BCLOST_IND;
	pInd->header.length  = CalcIndMsgLength(WlMlmeBeaconLostInd);

	// 内容作成
	WSetMacAdrs1(pInd->apMacAdrs, pMacAdrs);

	// 発行
	IssueMlmeIndication( &wlMan->HeapMan.TmpBuf, pInd );

	return TRUE;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_IssueBeaconSendIndication
// Description: MLME-BeaconSend.Indicationの発行
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 06/04/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 MLME_IssueBeaconSendIndication(void)
{
	WlMlmeBeaconSendInd* pInd;

	// メモリ確保
	pInd = (WlMlmeBeaconSendInd*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, sizeof(WlMlmeBeaconSendInd));
	if( (u32)pInd == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY);
		//DbgPuts("BeaconSend Ind buf err\r");
		return FALSE;
	}

	// ヘッダ作成
	pInd->header.code    = WL_CMDCODE_MLME_BCSEND_IND;
	pInd->header.length  = CalcIndMsgLength(WlMlmeBeaconSendInd);

	// 発行
	IssueMlmeIndication( &wlMan->HeapMan.TmpBuf, pInd );

	return TRUE;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MLME_IssueBeaconRecvIndication
// Description: MLME-BeaconRecv.Indicationの発行
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 06/04/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 MLME_IssueBeaconRecvIndication(void* pRxFrm)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPRXFRM	pFrm = (LPRXFRM)pRxFrm;
	WlMlmeBeaconRecvInd* pInd;
	u32	i;
	u8	*p1,*p2;

	// メモリ確保
	pInd = (WlMlmeBeaconRecvInd*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, sizeof(WlMlmeBeaconRecvInd)+wlMan->Work.GameInfoLength);
	if( (u32)pInd == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY);
		DbgPuts("BeaconRecv Ind buf err\r");
		return FALSE;
	}

	// ヘッダ作成
	pInd->header.code    = WL_CMDCODE_MLME_BCRECV_IND;
	pInd->header.length  = CalcIndMsgLength(WlMlmeBeaconRecvInd)-1 + (pWork->GameInfoLength+1)/2;
	WL_WriteByte(&pInd->rssi, pFrm->MacHeader.Rx.rsv_RSSI);
	WL_WriteByte(&pInd->rate, pFrm->MacHeader.Rx.Service_Rate);
	WSetMacAdrs1(pInd->srcMacAdrs, pFrm->Dot11Header.Adrs2);

	// Copy GameInfo
	pInd->gameInfoLength = pWork->GameInfoLength;
	if( pInd->gameInfoLength != 0 )
	{
		if( pWork->GameInfoAlign & 1 )
		{
			p1 = (u8*)( (u32)pWork->GameInfoAdrs + 1 );
			p2 = (u8*)pInd->gameInfo;
			for( i = 0 ; i < pInd->gameInfoLength ; i++)
			{
				WL_WriteByte(p2, WL_ReadByte(p1));
				p1++;
				p2++;
			}
		}
		else
		{
			WLLIB_DmaCopy16((u32)pWork->GameInfoAdrs, (u32)pInd->gameInfo, pInd->gameInfoLength+1);
		}
	}

	// 発行
	IssueMlmeIndication( &wlMan->HeapMan.TmpBuf, pInd );

	return TRUE;
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                       MLME 初期化関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitializeMLME
// Description: MLMEの初期化
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/10/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitializeMLME(void)
{
    WLLIB_DmaClear16((u32)&wlMan->MLME, sizeof(MLME_MAN));  // 作業領域 クリア
}
