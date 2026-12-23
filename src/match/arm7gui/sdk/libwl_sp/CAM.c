//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library CAM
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
//  09/16/2003	Seyama	 first
//  09/29/2003  Seyama   関数名InitialzieCAMをInitCAMに変更
//  12/15/2003  Seyama   camAdrsチェック追加
//
//======================== END OF FILE DESCRIPTION =============================
#define	__CAM_C_
#define	__INSYSROM__

#include "WlSys.h"
#include "WlLib.h"

#include "WlCmdLabel.h"
#include "Dot11Frm.h"
#include "TxCtrl.h"
#include "WlNic.h"
#include "MAC.h"
#include "Compati.h"

#include "CAM.h"

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                      CAM登録/削除 関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_Search
// Description: MACアドレスから検索テーブルを検索する
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 CAM_Search(u16* pMacAdrs)
{
	LPCAM_ELEMENT	pCAM;
	u32	pos,i;

	// Multi-Cast チェック
	if( pMacAdrs[0] & 0x0001 ) return 0;

	// 使用テーブルはあるか
	if( wlMan->CamMan.Count > 1 )
	{
		pCAM = &wlMan->Config.pCAM[1];

		// 検索
		for( i = 0, pos = 1 ; pos < wlMan->Config.MaxStaNum ; pos++, pCAM++ )
		{
			// 使用テーブル?
			if( pCAM->state != CAM_FREE )
			{
				// MACアドレスチェック
				if( MatchMacAdrs(pCAM->macAdrs,pMacAdrs) ) return pos;

				// すべての使用テーブルをチェックしたか
				if( ++i >= wlMan->CamMan.Count ) break;
			}
		}
	}

	return CAM_NOT_FOUND;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_SearchAdd
// Description: MACアドレスからCAMテーブルを検索して見つからなかったら
//              新規登録する
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 CAM_SearchAdd(u16* pMacAdrs)
{
	LPCONFIG_PARAM	pConfig = &wlMan->Config;
	LPCAM_ELEMENT	pCAM;
	u32	pos,i,free,lifeTime;

	// Multi-Cast チェック
	if( pMacAdrs[0] & 0x0001 ) return 0;

	// 使用テーブルはあるか
	if( wlMan->CamMan.Count > 1 )
	{
		pCAM = &pConfig->pCAM[1];

		// 検索
		for( i = free = 0, pos = 1 ; pos < pConfig->MaxStaNum ; pos++, pCAM++ )
		{
			// 使用テーブル?
			if( pCAM->state != CAM_FREE )
			{
				// MACアドレスチェック
				if( MatchMacAdrs(pCAM->macAdrs,pMacAdrs) ) return pos;

				// すべての使用テーブルをチェックしたか
				if( ++i >= wlMan->CamMan.Count ) break;
			}

			// 最初の未使用テーブルの位置保存
			else if( free == 0 ) free = pos;
		}

		// 登録位置設定
		if( free != 0 ) pos = free;
	}
	else
	{
		pos = 1;
	}

	// テーブルが一杯のときは未接続且つLifeTimeの小さいテーブルに設定
	if( pos >=  wlMan->Config.MaxStaNum )
	{
		pCAM = &pConfig->pCAM[0];
		lifeTime = 0x010000;
		// 検索
		for( i = 1, pos = 0 ; i < pConfig->MaxStaNum ; i++ )
		{
			// 未接続テーブル && 送信フレームなし?
			if( (pCAM[i].state < STA_CLASS2) && (pCAM[i].frameCount == 0) )
			{
				if( lifeTime > pCAM[i].lifeTime )
				{
					lifeTime = pCAM[i].lifeTime;
					pos      = i;
				}
			}
		}

		// 登録できません
		if( pos == 0 ) return CAM_NOT_FOUND;

//		DbgPrint("[OvW:%u]",pos);
	}

	// 登録
	CAM_InitElement(pos,pMacAdrs);

	return pos;
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                      CAMフレーム管理関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_AddBcFrame
// Description: BroadCast送信フレームの登録
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/18/2003  Seyama  Procedure created
// 10/16/2003  Seyama  MoreData設定追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_AddBcFrame(LPHEAPBUF_MAN pBufMan, void* pBuf)
{
	LPHEAPBUF_MAN	pBufManBc = &wlMan->HeapMan.TxPri[QID_BROADCAST];
	u32	x;

	// Disable Interrupt
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// TIM 設定
	if( GetHeapBufCount(pBufManBc) == 0 )
	{
		CAM_SetTIMElementBitmap(0);
	}

	// Move Buffer
	MoveHeapBuf( pBufMan, pBufManBc, pBuf );

	// Enable interrupt
	OS_EnableIrqMask(x);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_DelBcFrame
// Description: BroadCast送信フレームをCAMから削除
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/18/2003  Seyama  Procedure created
// 10/16/2003  Seyama  削除
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
/*
void CAM_DelBcFrame(LPTXFRM pFrm)
{
	LPCAM_MAN	pCamMan = &wlMan->CamMan;
	u32	x;

	#if	(DEBUG)
	if( pCamMan->BcEnP != pFrm )
	{
		DbgPrint("not top adrs(0x%08x)\r\n",(u32)pFrm);
		DbgPrint("CAM has 0x%08x\r\n",(u32)pCamMan->BcEnP);
		ASSERT((TRUE));
	}
	#endif

	// Disable interrupt
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	pCamMan->BcCount--;
	#if	(DEBUG)
	if( pCamMan->BcCount == 0 )
	{
		DbgPuts("BC CAM packet underrun\r");
		ASSERT((TRUE));
	}
	#endif

	// Set enrty pointer
	pCamMan->BcEnP = (LPTXFRM)pFrm->FirmHeader.pLinkFrm;

	// Enable interrupt
	OS_EnableIrqMask(x);
}
*/

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_IncFrameCount
// Description: 送信フレームの数を増やす
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_IncFrameCount(LPTXFRM pFrm)
{
	LPCAM_ELEMENT pCAM;
	u32	x,cam_adrs;

	cam_adrs = pFrm->FirmHeader.CamAdrs;
	pCAM     = CAM_GetTbl(cam_adrs);

	// 無線割り込み禁止
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	if( wlMan->Work.Mode == WL_CMDLABEL_MODE_PARENT )
	{
		if( pCAM->frameCount == 0 )
		{
			CAM_SetTIMElementBitmap(cam_adrs);
		}
	}

	pCAM->frameCount++;

	// 無線割り込み許可
	OS_EnableIrqMask(x);

	// Reset LifeTime
	pCAM->lifeTime = pCAM->maxLifeTime;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_DecFrameCount
// Description: 送信フレームの数を減らす
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_DecFrameCount(LPTXFRM pFrm)
{
	LPCAM_ELEMENT pCAM;
	u32	x,cam_adrs;

	cam_adrs = pFrm->FirmHeader.CamAdrs;
	pCAM     = CAM_GetTbl(cam_adrs);

	// 無線割り込み禁止
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	if( wlMan->Work.Mode == WL_CMDLABEL_MODE_PARENT )
	{
		if( pCAM->frameCount == 1 )
		{
			CAM_ClrTIMElementBitmap(cam_adrs);
		}
	}

	pCAM->frameCount--;

	#if	(DEBUG)
	if( pCAM->frameCount > 65500 )
	{
		pCAM->frameCount = 0;
		DbgPrint("CamCnt err[%u]\r\n",cam_adrs);
	}
	#endif

	// 無線割り込み許可
	OS_EnableIrqMask(x);
}



//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                          CAM設定関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_SetStaState
// Description: STAステートの設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_SetStaState(u16 camAdrs, u16 state)
{
	u32	x;

	CAM_CheckCAM(camAdrs);

	// Disable Interrupt
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// CLASS2以下はActiveステート
	if(state < STA_CLASS3)
	{
		CAM_SetAwake(camAdrs);
		wlMan->CamMan.NotClass3 |= (1<<camAdrs);

		if( (wlMan->Work.Mode == WL_CMDLABEL_MODE_PARENT) &&
			(CAM_GetStaState(camAdrs) == STA_CLASS3) )
		{
			CAM_ReleaseAID(camAdrs);
		}
	}
	else
	{
		// CLASS3になったとき、PowerMgtモードならPowerSaveに設定
		wlMan->CamMan.NotClass3 &= ~(1<<camAdrs);

		if(CAM_GetPowerMgtMode(camAdrs))
		{
			CAM_SetDoze(camAdrs);
		}
	}

	CAM_GetTbl(camAdrs)->state = state;

	// Enable Interrupt
	OS_EnableIrqMask(x);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_SetRSSI
// Description: 信号強度の設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/17/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_SetRSSI(u16 camAdrs, u16 rssi)
{
	LPCAM_ELEMENT	pCAM = CAM_GetTbl(camAdrs);

	CAM_CheckCAM(camAdrs);
//	pCAM->rssi[pCAM->rssiPos] = rssi;
//	pCAM->rssiPos = (pCAM->rssiPos+1) & (MAX_RSSI_COUNT-1);
	pCAM->rssi = rssi;
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_SetPowerMgtMode
// Description: 子機のパワーセーブモードの設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 02/19/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_SetPowerMgtMode(u16 camAdrs, u16 pmtMode)
{
	LPCAM_MAN	pCamMan = &wlMan->CamMan;

	CAM_CheckCAM(camAdrs);

	pCamMan->PowerMgtMode = (pCamMan->PowerMgtMode & ~(1<<camAdrs)) | (pmtMode<<camAdrs);

	if( pCamMan->PowerMgtMode & ~pCamMan->NotClass3 )
	{
		*(vu16*)MREG_TXQ_CLOSE = TXQ_CLOSE_TXQ2;
	}
	else
	{
		*(vu16*)MREG_TXQ_OPEN = TXQ_OPEN_TXQ2;
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_SetDoze
// Description: Dozeに設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_SetDoze(u32 camAdrs)
{
	CAM_CheckCAM(camAdrs);

	if(CAM_GetStaState(camAdrs) == STA_CLASS3)
	{
		wlMan->CamMan.PowerState &= ~(1<<camAdrs);
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_SetAwake
// Description: Awakeに設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_SetAwake(u32 camAdrs)
{
	CAM_CheckCAM(camAdrs);
	
	wlMan->CamMan.PowerState |= (1<<camAdrs);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_SetCapaInfo
// Description: CapaInfoの保存
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_SetCapaInfo(u32 camAdrs, u32 capInfo)
{
	CAM_CheckCAM(camAdrs);
	
	CAM_GetTbl(camAdrs)->capaInfo   = capInfo;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_SetSupRate
// Description: SupportRateSetの保存
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_SetSupRate(u32 camAdrs,u32 SupRate)
{
	CAM_CheckCAM(camAdrs);
	
	CAM_GetTbl(camAdrs)->supRateSet = SupRate;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_SetLastSeqCtrl
// Description: 重複チェック用SeqCtrlの保存
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_SetLastSeqCtrl(u32 camAdrs, u32 seqCtrl)
{
	CAM_CheckCAM(camAdrs);

	CAM_GetTbl(camAdrs)->lastSeqCtrl = seqCtrl;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_SetAuthSeed
// Description: Challenge Textの種を保存
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_SetAuthSeed(u32 camAdrs, u32 seed)
{
	CAM_CheckCAM(camAdrs);
	CAM_GetTbl(camAdrs)->authSeed = seed;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_UpdateLifeTime
// Description: LifeTimeをリセット
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_UpdateLifeTime(u32 camAdrs)
{
	CAM_CheckCAM(camAdrs);

	wlMan->Config.pCAM[camAdrs].lifeTime = wlMan->Config.pCAM[camAdrs].maxLifeTime;
}

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                          AID関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_AllocateAID
// Description: AIDの割り当て
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 01/21/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 CAM_AllocateAID(u16 camAdrs)
{
	LPCAM_MAN	pCamMan = &wlMan->CamMan;
	u32	i,map,x;

	CAM_CheckCAM(camAdrs);

	#if	(DEBUG)
	if( CAM_GetStaState(camAdrs) != STA_CLASS2 )
	{
		DbgPuts(("Can't alloc AID for not CLASS2-STA\r"));
	}
	if( CAM_GetAID(camAdrs) != 0 )
	{
		DbgPrint("CAMAID ERR:Overwrite AID[%u]\r\n",camAdrs);
	}
	#endif

	// Disable Interrupt
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// 未使用AID検索
	for( i = 1, map = 2 ; i < 16 ; i++, map<<=1 )
	{
		// 未使用AID？
		if( (pCamMan->UseAidMap & map) == 0 )
		{
			// AIDの割り当て
			pCamMan->UseAidMap |= map;

			// 接続台数＋１
			pCamMan->ConnectSta++;

			// 接続台数が1になったら、「TMPTTのPS」にする
			if( pCamMan->ConnectSta == 1 )
			{
				WEnableTmpttPowerSave();
			}

			// Set AID
			CAM_GetTbl(camAdrs)->aid = i;

			// Enable Interrupt
			OS_EnableIrqMask(x);

			return i;
		}
	}

	DbgPuts("Alloc AID overflow err\r");

	// Enable Interrupt
	OS_EnableIrqMask(x);

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_ReleaseAID
// Description: AIDの開放
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 01/21/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
/* nioufw: Marionea 2.47 form */
void CAM_ReleaseAID(u16 camAdrs)
{
	LPWL_MAN	pWlMan = (LPWL_MAN)&wlMan->TaskMan;

	u32	aid,map;

	CAM_CheckCAM(camAdrs);

	#if	(DEBUG)
	if( pWlMan->Work.Mode != WL_CMDLABEL_MODE_PARENT )
	{
		DbgPuts(("WorkMode err(CAM_ReleaseAID)\r"));
		return;
	}

	if( (CAM_GetStaState(camAdrs) != STA_CLASS2) &&
		(CAM_GetStaState(camAdrs) != STA_CLASS3) )
	{
		DbgPrint("Can't Release AID for not CLASS2 and CLASS3-STA(%u)\r\n",camAdrs);
		return;
	}
	#endif

	// TIMのクリア
	CAM_ClrTIMElementBitmap(camAdrs);

	// AID取得
	aid = CAM_GetAID(camAdrs);
	map = 0x0001 << aid;

	#if	(DEBUG)
	if( (pWlMan->CamMan.UseAidMap & map) == 0 )
	{
		DbgPuts(("Can't release aid, because of ot allocated aid\r"));
		return;
	}
	#endif

	// Clr AID
	CAM_GetTbl(camAdrs)->aid = 0;

	// 開放
	pWlMan->CamMan.UseAidMap &= ~map;

	// 接続台数-１
	pWlMan->CamMan.ConnectSta--;

	// 接続台数が0になったら、「ActiveZoneのPS」にする
	if( pWlMan->CamMan.ConnectSta == 0 )
	{
		WDisableTmpttPowerSave();
	}
}




//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                          CAM取得関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_GetStaState
// Description: STAステートの取得
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 CAM_GetStaState(u32 camAdrs)
{
	return CAM_GetTbl(camAdrs)->state;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_IsActive
// Description: Active状態か？
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 CAM_IsActive(u32 camAdrs)
{
	return (wlMan->CamMan.PowerState >> camAdrs) & 1;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_GetPowerMgtMode
// Description: パワーマネージメントモードの取得
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 CAM_GetPowerMgtMode(u32 camAdrs)
{
	return (wlMan->CamMan.PowerMgtMode >> camAdrs) & 1;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_GetMacAdrs
// Description: MACアドレスへのポインタ取得
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16* CAM_GetMacAdrs(u32 camAdrs)
{
	return CAM_GetTbl(camAdrs)->macAdrs;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_GetAuthSeed
// Description: ChallengeText用種取得
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 CAM_GetAuthSeed(u32 camAdrs)
{
	return CAM_GetTbl(camAdrs)->authSeed;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_GetLastSeqCtrl
// Description: 最後に受信したフレームのSeqCtrlを取得
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 CAM_GetLastSeqCtrl(u32 camAdrs)
{
	return CAM_GetTbl(camAdrs)->lastSeqCtrl;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_GetTxRate
// Description: 送信レートの取得
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 CAM_GetTxRate(u32 camAdrs)
{
	if( CAM_GetTbl(camAdrs)->supRateSet & 2 ) return RF_RATE_2M;

	return RF_RATE_1M;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_GetAID
// Description: AIDの取得
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 CAM_GetAID(u32 camAdrs)
{
	return CAM_GetTbl(camAdrs)->aid;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_GetFrameCount
// Description: フレーム数取得
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 CAM_GetFrameCount(u32 camAdrs)
{
	return CAM_GetTbl(camAdrs)->frameCount;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_GetFrameCount
// Description: フレーム数取得
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
WlStaElement* CAM_GetTbl(u32 camAdrs)
{
	return &wlMan->Config.pCAM[camAdrs];
}

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                        TIM Element設定関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_SetTIMElementBitmap
// Description: TIM ElemenetのBitmap設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
// 10/16/2003  Seyama  バイト書き込み非対応処理
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_SetTIMElementBitmap(u32 camAdrs)
{
	LPTIM_ELEMENT pTIM;
	u32	ofst,bit,tmp,x,aid;

	// For Debug
	CAM_CheckCAM(camAdrs);

	// CLASS3のみ
	if( CAM_GetStaState(camAdrs) != STA_CLASS3 ) return;

	// NotSet TIM?

	// Set pointer
	pTIM = (LPTIM_ELEMENT)( MAC_MEM_BASE + MBUF_PARENT_BEACON + 12+24+ (u32)wlMan->Work.Ofst.Beacon.TIM );

	// 無線割り込み禁止
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	if( camAdrs == 0 )
	{
//		pTIM->BitmapCtrl |= 0x01;
		tmp = WL_ReadByte(&pTIM->BitmapCtrl) | 0x01;
		WL_WriteByte( &pTIM->BitmapCtrl, tmp );
	}
	else
	{
		aid = CAM_GetAID(camAdrs);

		// calc position
		ofst = aid / 8;
		bit  = aid & 7;

		// set bit
		tmp = WL_ReadByte(&pTIM->VitrualBitmap[ofst]) | (0x01 << bit);
		WL_WriteByte( &pTIM->VitrualBitmap[ofst], tmp );
	}

	// 無線割り込み許可
	OS_EnableIrqMask(x);
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ClrTIMElementBitmap
// Description: Clear Virtual bitmap 
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
// 10/16/2003  Seyama  バイト書き込み非対応処理
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_ClrTIMElementBitmap(u32 camAdrs)
{
	LPTIM_ELEMENT pTIM;
	u32	ofst,bit,tmp,x,aid;

	// For Debug
	CAM_CheckCAM(camAdrs);

	// CLASS3のみ
	if( CAM_GetStaState(camAdrs) != STA_CLASS3 ) return;

	// Set pointer
	pTIM = (LPTIM_ELEMENT)( MAC_MEM_BASE + MBUF_PARENT_BEACON + 12+24+ (u32)wlMan->Work.Ofst.Beacon.TIM );

	// 無線割り込み禁止
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	if( camAdrs == 0 )
	{
//		pTIM->BitmapCtrl &= 0xFE;
		tmp = WL_ReadByte(&pTIM->BitmapCtrl) & 0xFE;
		WL_WriteByte( &pTIM->BitmapCtrl, tmp );
	}
	else
	{
		aid = CAM_GetAID(camAdrs);

		// calc position
		ofst = aid / 8;
		bit  = aid & 7;

		// set bit
		tmp = WL_ReadByte(&pTIM->VitrualBitmap[ofst]) & ~(0x01 << bit);
		WL_WriteByte( &pTIM->VitrualBitmap[ofst], tmp );
	}

	// 無線割り込み許可
	OS_EnableIrqMask(x);
}




//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                        CAMタイマ 関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_TimerTask
// Description: LifeTimeの更新
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 04/06/2004  Seyama  Procedure created
// 05/07/2004  Seyama  CLASS1のときDeAuth.indを発行しないように修正
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
/* nioufw: pre-2.47 form (no DeAuth frame on lifetime expiry) */
void CAM_TimerTask(void)
{
	LPWL_MAN	pWlMan = (LPWL_MAN)&wlMan->TaskMan;
	LPCAM_ELEMENT	pCAM = &pWlMan->Config.pCAM[1];
	u32	pos,i;
	u32	cnt;

	cnt = pWlMan->CamMan.Count;
	for( i = 0, pos = 1 ; pos < pWlMan->Config.MaxStaNum ; pos++,pCAM++ )
	{
		if( (pCAM->state != CAM_FREE) )
		{
			// LifeTime check
			if( (pCAM->lifeTime != 0) && (pCAM->lifeTime != 0xFFFF) &&
				( --pCAM->lifeTime == 0 ) )
			{
				if( pCAM->state >= STA_CLASS1 )
				{
					DeleteTxFrames(pos);

					if( pWlMan->Work.Mode == WL_CMDLABEL_MODE_PARENT )
					{
						if( pCAM->state > STA_CLASS1 )
						{
							MLME_IssueDeAuthIndication(pCAM->macAdrs,MAN_STS_UNSPECIFIED);
						}
					}
					else if( pos == pWlMan->Work.APCamAdrs )
					{
						WSetStaState(STA_CLASS1);
						WClearAids();
						MLME_IssueDeAuthIndication(pCAM->macAdrs,MAN_STS_UNSPECIFIED);
					}
					CAM_SetStaState(pos,STA_CLASS1);
				}
				pCAM->state = CAM_FREE;
				pWlMan->CamMan.Count--;
			}
			if( ++i >= cnt ) break;
		}
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_Delete
// Description: CAMテーブルの削除
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 04/01/2005  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void CAM_Delete(u16 camAdrs)
{
	#if(DEBUG)
	if( wlMan->Config.pCAM[camAdrs].aid != 0 )
	{
		DbgPrint("CAMAID ERR: not release delete:%u\r\n",camAdrs);
	}
	#endif

	DeleteTxFrames(camAdrs);
	wlMan->Config.pCAM[camAdrs].state = CAM_FREE;
	wlMan->CamMan.Count--;
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                        CAM初期化 関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitializeCAM
// Description: Initialize CAM Table
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitializeCAM(void)
{
	LPCAM_ELEMENT	pCAM = wlMan->Config.pCAM;
	u32	i,max;

	max = wlMan->Config.MaxStaNum;

	// clear CAM
    WLLIB_DmaClear16((u32)pCAM, sizeof(CAM_ELEMENT)*max);  // 作業領域 クリア

	// clear CamMan
    WLLIB_DmaClear16((u32)&wlMan->CamMan, sizeof(CAM_MAN));

	// Set MaxLifeTime
	pCAM[0].maxLifeTime = 0xFFFF;
	for( i = 1 ; i < max ; i++ )
	{
		pCAM[i].maxLifeTime = MAX_STA_LIFETIME;
	}

	// Set BroadCast CAM
	CAM_InitElement(0,(u16*)BC_ADRS);
	CAM_SetStaState(0,STA_CLASS3);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitCAM
// Description: Initialize CAM Table
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitCAM(void)
{
	LPCAM_ELEMENT	pCAM = wlMan->Config.pCAM;
	LPCAM_MAN	pCamMan = &wlMan->CamMan;
	u32	i,max;

	max = wlMan->Config.MaxStaNum;

	// clear CAM
	for( i = 1 ; i < max ; i++ )
	{
		WLLIB_DmaClear16((u32)&pCAM[i], sizeof(CAM_ELEMENT)-2);  // 作業領域 クリア
	}

	// clear CamMan
	pCamMan->Count        = 1;
	pCamMan->PowerMgtMode = 0;					// 0-Active,1-PowerSave
	pCamMan->PowerState   = 1;					// 0-Doze,1-Awake
	pCamMan->NotClass3    = 0xFFFE;			// 1-non-CLASS3-STA
	pCamMan->ConnectSta   = 0;
	pCamMan->UseAidMap    = 1;
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CAM_InitElement
// Description: Initialize CAM Element
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void CAM_InitElement(u32 camAdrs, u16* pMacAdrs)
{
	LPCAM_ELEMENT	pCAM = &wlMan->Config.pCAM[camAdrs];
//	s32	i;

	// For Debug
	CAM_CheckCAM(camAdrs);

	#if	(DEBUG)
	if( pCAM->aid != 0 )
	{
		DbgPrint("CAMAID ERR: not release Init:%u\r\n",camAdrs);
	}
	#endif

	if( pCAM->state == CAM_FREE )
	{
		wlMan->CamMan.Count++;
	}

	WLLIB_DmaClear16((u32)pCAM, sizeof(CAM_ELEMENT)-2);

	CAM_SetPowerMgtMode(camAdrs,0);
	CAM_SetAwake(camAdrs);
	WSetMacAdrs1(pCAM->macAdrs,pMacAdrs);
//	pCAM->authSeed         = 0;
//	pCAM->capaInfo         = 0;
	pCAM->lastSeqCtrl      = 0xFFFF;
	pCAM->supRateSet       = wlMan->Work.RateSet.Support;
//	pCAM->lastRate         = wlMan->Work.CurrRate;
//	pCAM->frameCount       = 0;
	pCAM->lifeTime         = pCAM->maxLifeTime;
//	pCAM->rssiPos          = 0;
//	for( i = MAX_RSSI_COUNT-1 ; i >= 0 ; i-- )
//	{
//		pCAM->rssi[i] = 0;
//	}

	CAM_SetStaState(camAdrs,STA_CLASS1);
}

