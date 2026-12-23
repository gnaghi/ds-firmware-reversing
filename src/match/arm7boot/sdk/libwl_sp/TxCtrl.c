/* nioufw: Marionea 2.60 source. */
//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library 送信コントロール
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
//  09/08/2003	Seyama	 first
//
//======================== END OF FILE DESCRIPTION =============================
#define	__TXCTRL_C_
#define	__INSYSROM__

#include "WlSys.h"
#include "TaskMan.h"

#include "WlLib.h"
#include "TxCtrl.h"
#include "MAC.h"
#include "CAM.h"
#include "MA.h"
#include "Compati.h"
#include "WlOpe.h"
#include "WlIntrTask.h"

#if	(DEBUG)
#include "DbgChar.h"
#endif

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                       Normal TXQ Functions
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: TxqPri
// Description: 通常キューの送信
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/09/2003  Seyama  Procedure created
// 09/18/2003  Seyama  パワー状態検出追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void TxqPri(u32 pri)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPTX_CTRL		pTxCtrl = &wlMan->TxCtrl;
	LPTXQ			pTxq    = &pTxCtrl->Txq[pri];
	LPHEAPBUF_MAN	pBufMan = &wlMan->HeapMan.TxPri[pri];
	WlMaDataReq		*pTxReq,*pNextTxReq;
	LPTXFRM			pTxFrm;
	LPTXFRM_MAC		pMacTxFrm;
	u16*			pMREG;
	u32	x,fc,cam_adrs,adrs;
	u16	delt;

	// バッファ数チェック
	if( GetHeapBufCount(pBufMan) == 0 )
	{
		DbgPrint("TxQ[%u] count is 0.\r\n",pri);
		return;
	}

	// Disable Interrupt
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// MACバッファ状態チェック
	if( pTxq->Busy )
	{
		// Enable Interrupt
		OS_EnableIrqMask(x);

//		DbgPrint("TxQ[%u] is busy.\r\n",pri);
		return;
	}

	#if	(DEBUG)
	if( *(vu16*)(MREG_TXQ+pri*4) & TXQ_ENABLE )
	{
		DbgSetDDO(DDO_WL_RESET_TXQ,DDO_WL_RESET_TXQ_QED);
		DbgPrint("TxQ already enabled.(%u)\r\n",pri);
		DbgClrDDO(DDO_WL_RESET_TXQ,DDO_WL_RESET_TXQ_QED);
	}
	#endif

	// フレームポインタ取得
	pNextTxReq   = (WlMaDataReq*)GetHeapBufHeadAdrs(pBufMan);
next_TxqFrm:
	if( (u32)pNextTxReq == HEAPBUF_HEAD_NONE )
	{
		// Enable Interrupt
		OS_EnableIrqMask(x);
		return;
	}

	pTxReq = pNextTxReq;
	pNextTxReq = (WlMaDataReq*)GetHeapBufNextAdrs(pTxReq);
	pTxFrm   = (LPTXFRM)&pTxReq->frame;
	cam_adrs = pTxFrm->FirmHeader.CamAdrs;

	// フレームライフタイムチェック
	// Management フレームは8倍の時間までOK
	delt = pWork->IntervalCount - pTxFrm->FirmHeader.FrameTime;
/* nioufw: older WL, one lifetime for every frame type */
	if( delt > pWork->FrameLifeTime )
	{
//		DbgPrint("TxFrm TO-1[%u][%04x-%04x=%u]\r\n",pri,wlMan->Work.IntervalCount,pTxFrm->FirmHeader.FrameTime,delt);
		pTxCtrl->TimeOutFrm++;

		// Status 設定
		pTxFrm->MacHeader.Tx.Status = 2;
//		DbgPrint("[TO-1]");

		// 送信後処理
		pTxq->OutCount++;
		(*pTxq->pEndFunc)(pTxFrm,FALSE);

		goto next_TxqFrm;
	}

	// 優先度１、２の場合はSTAのPS状態を検出しません
	// 優先度０のフレームはステートチェック
	if( (pri == 0) || 
	    ((pri == 1) && (CAM_GetStaState(cam_adrs) == STA_CLASS3)) )
	{
		// Active状態？
		if( !CAM_IsActive(cam_adrs) ) goto next_TxqFrm;

		if( CAM_GetStaState(cam_adrs) != STA_CLASS3 )
		{
			DbgPuts("[NotCl3]\r");
			// フレームの削除
			pTxFrm->MacHeader.Tx.Status = 2;
			IssueMaDataConfirm( pBufMan, CalcReqAdrsFromFrame(pTxFrm) );
			CAM_DecFrameCount(pTxFrm);

			goto next_TxqFrm;
		}
	}

	// Flag on
	pTxq->Busy = TRUE;
	pTxq->InCount++;

	pTxq->pFrm = pTxFrm;
	pMacTxFrm  = pTxq->pMacFrm;

	// Decriment SeqNum Test
	#if	(DEBUG)
	if( wlMan->WlDbgLevel & B_WL_DBG_DECSEQCTRL )
	{
		pTxFrm->Dot11Header.SeqCtrl.Data = pWork->DbgSeqNum;
		pWork->DbgSeqNum -= 0x10;
	}
	#endif

	// Sleep状態のときはActiveにする
	if( pWork->PowerState == (PWRSTS_PS>>1) )
	{
		WSetPowerState(PWRSTS_ACT);
	}

	// DMA転送
	CopyTxFrmToMacBuf( pMacTxFrm, pTxReq );

	// MoreData セット?
	if( pWork->Mode == WL_CMDLABEL_MODE_PARENT )
	{
		if( CAM_GetFrameCount(cam_adrs) > 1 ) pMacTxFrm->Dot11Header.FrameCtrl.Data |= B_FC_MOREDATA;
	}

	// MACに登録
	DbgSetDDO(DDO_WL_PS2,DDO_WL_PS2_TXQ0<<pri);
	DbgSetDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_TXQ0<<pri);
	fc = pTxFrm->Dot11Header.FrameCtrl.Data;
	pMREG = (u16*)(MREG_TXQ+pri*4);
	adrs  = (u32)SetMacTxAdrs(pMacTxFrm);
	if( (fc & BM_FC_TYPE) == (TYPE_CONTROL * B_FC_TYPE) )
	{
		*pMREG = TXQ_ENABLE | TXQ_CTRL | (u16)adrs;
	}
	else if( (fc & (BM_FC_TYPE|BM_FC_SUBTYPE)) == FC_PRBRES )
	{
		*pMREG = TXQ_ENABLE | TXQ_PRBRES | (u16)adrs;
	}
	else
	{
		*pMREG = TXQ_ENABLE | (u16)adrs;
	}

	// Enable Interrupt
	OS_EnableIrqMask(x);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: TxqBroadCast
// Description: ブロードキャスト宛キューの送信(親機のみ)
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
/* nioufw: commented out in 2.60, still used by the firmware WL (2.47) */
void TxqBroadCast(void)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPTXQ			pTxq    = &wlMan->TxCtrl.Txq[QID_BROADCAST];
	LPHEAPBUF_MAN	pBufMan = &wlMan->HeapMan.TxPri[QID_BROADCAST];
	LPTXFRM			pTxFrm;
	LPTXFRM_MAC		pMacTxFrm;
	WlMaDataReq*	pTxReq;
	u32	cnt,x;

	// バッファ数チェック
	cnt = GetHeapBufCount(pBufMan);
	if( cnt == 0 )
	{
		DbgPuts("TxQ BC count is 0.\r");
		return;
	}

	// Disable Interrupt
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// MACバッファ状態チェック
	if( pTxq->Busy )
	{
		// Enable Interrupt
		OS_EnableIrqMask(x);

//		DbgPrint("TxQ BC is busy.\r");
		return;
	}

	// Flag on
	pTxq->Busy = TRUE;
	pTxq->InCount++;

	// フレームポインタ取得
	pTxReq     = (WlMaDataReq*)GetHeapBufHeadAdrs(pBufMan);
	pTxFrm     = (LPTXFRM)&pTxReq->frame;
	pMacTxFrm  = pTxq->pMacFrm;
	pTxq->pFrm = pTxFrm;

	// DMA転送
	CopyTxFrmToMacBuf( pMacTxFrm, pTxReq );

	// MoreData セット?
	if( cnt > 1 ) pMacTxFrm->Dot11Header.FrameCtrl.Data |= B_FC_MOREDATA;

	// MACに登録
	DbgSetDDO(DDO_WL_PS2,DDO_WL_PS2_TXQ2);
	*(vu16*)(MREG_TXQ_BROADCAST) = TXQ_ENABLE | SetMacTxAdrs(pMacTxFrm);

	// Enable Interrupt
	OS_EnableIrqMask(x);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CopyTxFrmToMacBuf
// Description: 送信フレームをMACのバッファに格納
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
void CopyTxFrmToMacBuf( LPTXFRM_MAC pMacTxFrm, WlMaDataReq* pTxReq )
{
	LPTXFRM	pTxFrm = (LPTXFRM)&pTxReq->frame;

	// 暗号？
	if( pTxFrm->Dot11Header.FrameCtrl.Data & B_FC_WEP )
	{
		#if(DEBUG)
		*(vu16*)&pMacTxFrm->Body[0] = 0x1234;
		*(vu16*)&pMacTxFrm->Body[2] = 0x5678;
		#endif

		if( pTxReq->header.code == CONTINUOUS_DATA_MODE )
		{
			// 連続データ
			DMA_WepWriteHeaderData( pMacTxFrm, &pTxFrm->MacHeader, pTxFrm->Data.Body, pTxFrm->FirmHeader.Length );
		}
		else
		{
			// データはポインタ
			// Headerとデータの転送
			DMA_WepWriteHeaderData( pMacTxFrm, &pTxFrm->MacHeader, pTxFrm->Data.Pointer, pTxFrm->FirmHeader.Length );
		}
		#if(DEBUG)
		if( (*(vu16*)&pMacTxFrm->Body[0] != 0x1234) || (*(vu16*)&pMacTxFrm->Body[2] != 0x5678) )
		{
			DbgPuts("Jump DMA err\r");
		}
		#endif
		*(vu16*)&pMacTxFrm->Body[0] = *(vu16*)MREG_MSEQ16 + (*(vu16*)MREG_MSEQ16 << 8);
		*(vu16*)&pMacTxFrm->Body[2] = (*(vu16*)MREG_MSEQ16 & 0x00FF) | ((u32)wlMan->Config.WepKeyId * B_IV_KEYID);

		// 暗号停止バグ対策
		if( wlMan->WlOperation & MAC_BUG_WEP )
		{
			u16* pIcv = (u16*)( ((u32)&pMacTxFrm->Dot11Header + pTxFrm->MacHeader.Tx.MPDU - 8 + 1) & 0xFFFFFFFE );

			*pIcv++ = 0;
			*pIcv   = 0;
		}
	}
	else
	{
		if( pTxReq->header.code == CONTINUOUS_DATA_MODE )
		{
			// 連続データ
			DMA_Write( pMacTxFrm, &pTxFrm->MacHeader, pTxFrm->FirmHeader.Length + sizeof(MAC_HEADER) + sizeof(DATA_HEADER) );
		}
		else
		{
			// データはポインタ
			// Headerとデータの転送
			DMA_WriteHeaderData( pMacTxFrm, &pTxFrm->MacHeader, pTxFrm->Data.Pointer, pTxFrm->FirmHeader.Length );
		}
	}

	if( wlMan->WlOperation & MAC_BUG_DESTROY_TXBUF )
	{
		u16	*pId = (u16*)( ((u32)&pMacTxFrm->Dot11Header + pTxFrm->MacHeader.Tx.MPDU - 1) & 0xFFFFFFFC );
		*pId++   = DESTROY_TXBUF_ID0;
		*pId     = DESTROY_TXBUF_ID1;
	}
}






//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                         送信終了処理
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: TxqEndData
// Description: 通常データの送信終了処理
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
void TxqEndData(LPTXFRM pFrm,u32 flag)
{
	LPHEAPBUF_MAN	pBufMan = &wlMan->HeapMan.TxPri[QID_DATA];
	LPWORK_PARAM	pWork   = &wlMan->Work;
	WlCounter*	pCounter = &wlMan->Counter;
	void*		pReq     = (void*)CalcReqAdrsFromFrame(pFrm);

	// 開放
	CAM_DecFrameCount(pFrm);

	// カウンタ
	if( (pFrm->MacHeader.Tx.Status & TXSTS_RETRY_ERR) == 0 )
	{
		pCounter->tx.success++;
		if( pFrm->Dot11Header.FrameCtrl.Bit.ToDS )
		{
			if( pFrm->Dot11Header.Adrs3[0] & 0x0001 )
			{
				pCounter->tx.multicast++;
			}
			else
			{
				pCounter->tx.unicast++;
			}
		}
		else
		{
			if( pFrm->Dot11Header.Adrs1[0] & 0x0001 )
			{
				pCounter->tx.multicast++;
			}
			else
			{
				pCounter->tx.unicast++;
			}
		}
	}
	else
	{
		pCounter->tx.failed++;
	}
	if( pFrm->Dot11Header.FrameCtrl.Bit.WEP )
	{
		pCounter->tx.wep++;
	}
	pCounter += LoadHigh(&pFrm->MacHeader.Tx.rsv_RetryCount);

	// MA-MaData.Confirmの発行
	IssueMaDataConfirm(pBufMan,pReq);

	// Flag off
	wlMan->TxCtrl.Txq[QID_DATA].Busy = FALSE;

	// Power Save(親機のみ)
	if( CAM_GetPowerMgtMode(pFrm->FirmHeader.CamAdrs) )
	{
		if( (pFrm->Dot11Header.FrameCtrl.Data & B_FC_MOREDATA) == 0 )
		{
			CAM_SetDoze(pFrm->FirmHeader.CamAdrs);
		}
	}

	// バッファがあればキューイング
	if(flag)
	{
		if( GetHeapBufCount(pBufMan) )
		{
			TxqPri(QID_DATA);
		}
		// 子機、ホットスポットは送信するフレームが無くなったらPS
		else if( (pWork->Mode == WL_CMDLABEL_MODE_CHILD) || 
				 (pWork->Mode == WL_CMDLABEL_MODE_HOTSPOT) )
		{
			if( (pWork->STA == STA_CLASS3) &&
				(pWork->PowerMgtMode) &&
				(CAM_GetFrameCount(pWork->APCamAdrs) == 0) &&
				(pWork->bExistTIM == TIM_FREE) )					// 受信するフレームが無い？
			{
				WSetPowerState(PWRSTS_PS);
			}
		}
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: TxEndManCtrl
// Description: 通常マネージメントの送信終了処理
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
// 10/27/2003  Seyama  親機の時、DeAuthを送信するとCLASS1になるバグを修正
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void TxqEndManCtrl(LPTXFRM pFrm,u32 flag)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPMLME_MAN		pMLME = &wlMan->MLME;
	WlCounter*		pCounter = &wlMan->Counter;
	LPHEAPBUF_MAN	pBufMan = &wlMan->HeapMan.TxPri[QID_MANCTRL];
	LPAUTH_FRAME	pAuth;
	LPASSRES_FRAME	pAssRes;
	LPDISASS_FRAME	pDisAss;
	LPDEAUTH_FRAME	pDeAuth;
	u32	bRelease = TRUE;
	u32	i,type,cam_adrs;

	// cam
	cam_adrs = pFrm->FirmHeader.CamAdrs;

	// カウンタ
	if( (pFrm->MacHeader.Tx.Status & TXSTS_RETRY_ERR) == 0 )
	{
		pCounter->tx.success++;
		if( pFrm->Dot11Header.Adrs1[0] & 0x0001 )
		{
			pCounter->tx.multicast++;
		}
		else
		{
			pCounter->tx.unicast++;
		}

		// Power Save(親機のみ)
		if( CAM_GetPowerMgtMode(cam_adrs) )
		{
			if( (pFrm->Dot11Header.FrameCtrl.Data & B_FC_MOREDATA) == 0 )
			{
				CAM_SetDoze(cam_adrs);
			}
		}
	}
	else
	{
		pCounter->tx.failed++;
	}
	if( pFrm->Dot11Header.FrameCtrl.Bit.WEP )
	{
		pCounter->tx.wep++;
	}
	pCounter->tx.retry += LoadLow(&pFrm->MacHeader.Tx.rsv_RetryCount);

	type = pFrm->Dot11Header.FrameCtrl.Data & (BM_FC_SUBTYPE|BM_FC_TYPE);
	switch(type)
	{
	//------------------------
	//    Authentication
	//------------------------
	case	FC_AUTH:

		// 送信成功時
		if( (pFrm->MacHeader.Tx.Status & TXSTS_RETRY_ERR) == 0 )
		{
			pAuth = (LPAUTH_FRAME)pFrm;

			if( (pAuth->Body.AlgoType   == WL_CMDLABEL_AUTH_OPEN_SYSTEM) &&
				(pAuth->Body.SeqNum     == 2) &&
				(pAuth->Body.StatusCode == WL_CMDLABEL_STS_SUCCESSFUL) )
			{
				// ステートを設定
				CAM_SetStaState(cam_adrs,STA_CLASS2);

				// MLME-Auth.Indicate発行
				MLME_IssueAuthIndication(pAuth->Dot11Header.DA,pAuth->Body.AlgoType);
			}
			else if( (pAuth->Body.AlgoType   == WL_CMDLABEL_AUTH_SHARED_KEY) &&
					 (pAuth->Body.SeqNum     == 4) &&
					 (pAuth->Body.StatusCode == WL_CMDLABEL_STS_SUCCESSFUL) )
			{
				// ステートを設定
				CAM_SetStaState(cam_adrs,STA_CLASS2);

				// MLME-Auth.Indicate発行
				MLME_IssueAuthIndication(pAuth->Dot11Header.DA,pAuth->Body.AlgoType);
			}
		}

		// 送信失敗時
		else
		{
		}
		break;

	//------------------------
	//  (Re)Association Request
	//------------------------
//	case	FC_ASSREQ:
//	case	FC_REASSREQ:

		// 送信成功時
		// 送信失敗時
		// Association Responseに応答しないテスト用コード
//		WSetForcePowerState(FPWR_STS_SLEEP);
//		{
//			vu32 c;
//			for( c = 1000000 ; c > 0 ; c-- ){}
//		}
//		WSetForcePowerState(FPWR_STS_DISABLE);
//		break;

	//------------------------
	//  (Re)Association Response
	//------------------------
	case	FC_ASSRES:
	case	FC_REASSRES:

		pAssRes = (LPASSRES_FRAME)pFrm;

		// 送信成功時
		if( (pFrm->MacHeader.Tx.Status & TXSTS_RETRY_ERR) == 0 )
		{
			if( pAssRes->Body.StatusCode == WL_CMDLABEL_STS_SUCCESSFUL )
			{
				// ステートを設定
				CAM_SetStaState(cam_adrs,STA_CLASS3);

				if( type == FC_ASSRES )
				{
					// MLME-Ass.Indication発行
					MLME_IssueAssIndication(pAssRes->Dot11Header.DA,pAssRes->Body.AID,
						(LPSSID_ELEMENT)((u32)&pFrm->Dot11Header + pFrm->MacHeader.Tx.MPDU) );
				}
				else
				{
					// MLME-ReAss.Indication発行
					MLME_IssueReAssIndication(pAssRes->Dot11Header.DA,pAssRes->Body.AID,
						(LPSSID_ELEMENT)((u32)&pFrm->Dot11Header + pFrm->MacHeader.Tx.MPDU) );
				}
			}
		}

		// 送信失敗時
		else
		{
			// AIDの開放
			CAM_ReleaseAID(cam_adrs);
		}
		break;

	//------------------------
	//    DisAssociate
	//------------------------
	case	FC_DISASS:

		// ステートDown
		if( pWork->Mode == WL_CMDLABEL_MODE_PARENT )
		{
			if( cam_adrs != 0 )
			{
				if( CAM_GetStaState(cam_adrs) > STA_CLASS2 )
				{
					CAM_SetStaState(cam_adrs,STA_CLASS2);
				}
			}
			else if( pFrm->Dot11Header.Adrs1[0] & 0x0001 )
			{
				// BC DisAssociate
				for( i = 1 ; i < wlMan->Config.MaxStaNum ; i++ )
				{
					if( CAM_GetStaState(i) > STA_CLASS2 )
					{
						CAM_SetStaState(i,STA_CLASS2);
					}
				}
			}
		}
		else
		{
			if( pWork->STA > STA_CLASS2 )
			{
				WSetStaState(STA_CLASS2);
				WClearAids();
			}
		}

		if( pMLME->State == MLME_STATE_DISASS_ING )
		{
			pDisAss = (LPDISASS_FRAME)pFrm;

			// 送信成功時
			pMLME->pCfm.DisAss->resultCode = WL_CMDRES_SUCCESS;
			pMLME->State = MLME_STATE_IDLE;

			// MLME-DisAssociate.Confirmの発行
			IssueMlmeConfirm();
		}
		break;

	//------------------------
	//    DeAuthentication
	//------------------------
	case	FC_DEAUTH:

		// ステートDown
		if( pWork->Mode == WL_CMDLABEL_MODE_PARENT )
		{
			if( cam_adrs != 0 )
			{
				if( CAM_GetStaState(cam_adrs) > STA_CLASS1 )
				{
					CAM_SetStaState(cam_adrs,STA_CLASS1);
				}
			}
			else if( pFrm->Dot11Header.Adrs1[0] & 0x0001 )
			{
				// BC DeAuthentication
				for( i = 1 ; i < wlMan->Config.MaxStaNum ; i++ )
				{
					if( CAM_GetStaState(i) > STA_CLASS1 )
					{
						CAM_SetStaState(i,STA_CLASS1);
					}
				}
			}
		}
		else
		{
			if( pWork->STA > STA_CLASS1 )
			{
				WSetStaState(STA_CLASS1);
				WClearAids();
			}
		}


		if( pMLME->State == MLME_STATE_DEAUTH_ING )
		{
			pDeAuth = (LPDEAUTH_FRAME)pFrm;

			// 送信成功時
			pMLME->pCfm.DeAuth->resultCode = WL_CMDRES_SUCCESS;
			pMLME->State = MLME_STATE_IDLE;

			// MLME-DeAuthenticate.Confirmの発行
			IssueMlmeConfirm();
		}

		break;

	default:
		break;
	}

	// 開放
	if(bRelease)
	{
		CAM_DecFrameCount(pFrm);
		ReleaseHeapBuf(pBufMan, CalcReqAdrsFromFrame(pFrm));
	}

	// Flag off
	wlMan->TxCtrl.Txq[QID_MANCTRL].Busy = FALSE;

	// バッファがあればキューイング
	if( flag && GetHeapBufCount(pBufMan) )
	{
		TxqPri(QID_MANCTRL);
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: TxEndPsPoll
// Description: PS-Pollの送信終了処理
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
// 10/20/2003  Seyama  Bufferの開放追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void TxqEndPsPoll(LPTXFRM pFrm, u32 flag)
{
#pragma	unused(flag)
	WlCounter*		pCounter = &wlMan->Counter;
	LPTXFRM_MAC		pMFrm    = (LPTXFRM_MAC)pFrm;

	// カウンタ
	pCounter->tx.retry += LoadLow(&pMFrm->MacHeader.Tx.rsv_RetryCount);

	#if	(DEBUG)
	if( pFrm->MacHeader.Tx.Status == 0 )
	{
		DbgPrint("TxqEndPsPoll called TxStatus=0\r\n");
	}
	#endif

	if( (pMFrm->MacHeader.Tx.Status & TXSTS_RETRY_ERR) == 0 )
	{
		// 送信成功
		pCounter->tx.success++;
		pCounter->tx.unicast++;
	}
	else
	{
		// 送信失敗
		pCounter->tx.failed++;
	}

	// Flag off
	wlMan->TxCtrl.Txq[QID_PSPOLL].Busy = FALSE;
	
	DbgClrDDO(DDO_WL_PSPOLL,DDO_WL_PSPOLL_BUSY);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: TxEndBroadCast
// Description: BroadCast宛の送信終了処理
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/18/2003  Seyama  Procedure created
// 10/16/2003  Seyama  TIM設定
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void TxqEndBroadCast(LPTXFRM pFrm, u32 flag)
{
	LPHEAP_MAN		pHeapMan = &wlMan->HeapMan;
	LPHEAPBUF_MAN	pBufMan = &pHeapMan->TxPri[QID_BROADCAST];
	LPTXFRM_MAC	pMacFrm;

	wlMan->Counter.tx.multicast++;

	// 開放
//	CAM_DelBcFrame(pFrm);

	#if	(DEBUG)
	if( pFrm->MacHeader.Tx.Status == 0 )
	{
		DbgPrint("TxqEndBroadCast called TxStatus=0\r\n");
	}
	#endif

	if( pFrm->Dot11Header.FrameCtrl.Bit.Type == 0 )
	{
		// Management
		CAM_IncFrameCount(pFrm);
		MoveHeapBuf( pBufMan, &pHeapMan->TxPri[QID_MANCTRL], CalcReqAdrsFromFrame(pFrm) );
		TxqEndManCtrl(pFrm,FALSE);
	}
	else
	{
		// Data
		// MA-Data.Confirmの発行
		IssueMaDataConfirm(pBufMan,CalcReqAdrsFromFrame(pFrm));
	}

	// Flag off
	wlMan->TxCtrl.Txq[QID_BROADCAST].Busy = FALSE;

	// MoreDataが0を送信したらブロック
	pMacFrm = wlMan->TxCtrl.Txq[QID_BROADCAST].pMacFrm;
	if( pMacFrm->Dot11Header.FrameCtrl.Bit.MoreData == 0 )
	{
		TxqClose(TXQ_CLOSE_TXQ2);
		TxqOpen(TXQ_OPEN_TXQ1|TXQ_OPEN_TXQ0);

		if(flag)
		{
			if( GetHeapBufCount(&pHeapMan->TxPri[QID_MANCTRL]) != 0 ) TxqPri(QID_MANCTRL);
			if( GetHeapBufCount(&pHeapMan->TxPri[QID_DATA   ]) != 0 ) TxqPri(QID_DATA);
		}
	}

	// バッファがあればキューイング
	if(GetHeapBufCount(pBufMan))
	{
		if(flag)
		{
			TxqPri(QID_BROADCAST);
		}
	}
	else
	{
		// TIM 設定
		CAM_ClrTIMElementBitmap(0);
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: TxEndKeyData
// Description: KeyData送信終了処理
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/20/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void TxEndKeyData(LPTXQ pTxq)
{
	u32	retrycnt = LoadLow(&pTxq->pMacFrm->MacHeader.Tx.rsv_RetryCount);
	WlCounter*		pCounter = &wlMan->Counter;
#if	(DEBUG)
	if( pTxq->Busy == FALSE )
	{
		DbgPuts("TxEndKey err\r");
	}
#endif

	// 未送信確認
	if( retrycnt == 0 )
	{
		// Null Key送信
		DbgWlPutchar(B_WL_DBG_MP, (WL_DBG_TX_MP_NULL));
		pCounter->multiPoll.txNull++;
	}
	else
	{
		// Null Key送信
		DbgWlPutchar(B_WL_DBG_MP, (WL_DBG_TX_MP_KEY));
		pCounter->multiPoll.txKey += retrycnt;
	}

	pTxq->OutCount++;

	// Flag off
	pTxq->Busy = FALSE;
}



//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                         送信クリア処理
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ClearTxKeyData
// Description: KeyDataフレームの削除
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/14/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void ClearTxKeyData(void)
{
	LPTX_CTRL	pTxCtrl = &wlMan->TxCtrl;
	u32	x;

	// 割り込み禁止
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// Null応答無しのときはKSIDをクリア

	// MACレジスタのキューをクリア
	*(vu16*)MREG_TXQ_RESET = TXQ_RST_KEYIN|TXQ_RST_KEYOUT;

	// ファームのキュー状態をクリア
	pTxCtrl->Key[0].Busy   = FALSE;
	pTxCtrl->Key[1].Busy   = FALSE;

	// 割り込み許可
	OS_EnableIrqMask(x);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ClearTxMp
// Description: MPフレームの削除
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/14/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void ClearTxMp(void)
{
	LPTX_CTRL	pTxCtrl = &wlMan->TxCtrl;
	u32	x;

	// 割り込み禁止
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// MACレジスタのキューをクリア
	*(vu16*)MREG_TXQ_RESET = TXQ_RST_MP;

	// MP終了処理
	if( pTxCtrl->Mp.Busy )
	{
		WlIntrMpEndTask();
	}

	// 割り込み許可
	OS_EnableIrqMask(x);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ClearTxData
// Description: Dataフレームの削除
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/14/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void ClearTxData(void)
{
	LPTX_CTRL	pTxCtrl = &wlMan->TxCtrl;
	u32	x;

	// 割り込み禁止
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// MACレジスタのキューをクリア
	switch(wlMan->Work.Mode)
	{
	case	WL_CMDLABEL_MODE_PARENT:
		// DataとBroadCast
		*(vu16*)MREG_TXQ_RESET = TXQ_RST_TXQ0 | TXQ_RST_TXQ2;

		// BCの後処理
		if( pTxCtrl->Txq[QID_BROADCAST].Busy )
		{
			ClearQueuedPri(QID_BROADCAST);
		}

		// バッファ済みを削除
		MessageDeleteTx(QID_BROADCAST,TRUE);
		break;

	default:
		// Data
		*(vu16*)MREG_TXQ_RESET = TXQ_RST_TXQ0;
		break;
	}

	// Dataの後処理
	if( pTxCtrl->Txq[QID_DATA].Busy )
	{
		ClearQueuedPri(QID_DATA);
	}

	// バッファ済みを削除
	MessageDeleteTx(QID_DATA,TRUE);

	// 割り込み許可
	OS_EnableIrqMask(x);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ClearQueuedPri
// Description: キューイング済みDataフレームの削除
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/14/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void ClearQueuedPri(u32 pri)
{
	LPTXQ	pTxq = &wlMan->TxCtrl.Txq[pri];

	if( !pTxq->Busy )
	{
//		DbgPrint("ClearQueuedData called not Q[%u]\r\n",pri);
		return;
	}

	// TxStatus設定
	if( pTxq->pMacFrm->MacHeader.Tx.Status == 0 )
	{
		pTxq->pFrm->MacHeader.Tx.Status = 2;
	}
	else
	{
		pTxq->pFrm->MacHeader.Tx.Status = pTxq->pMacFrm->MacHeader.Tx.Status;
	}

	// 後処理(追加キューイング無し)
	(*pTxq->pEndFunc)(pTxq->pFrm,FALSE);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ResetTxqPri
// Description: キューのリセット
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
static const u16 Pri2QBit[] = { 0x01, 0x04, 0x08 };
void ResetTxqPri(u32 pri)
{
	u32	x;
	LPTXQ	pTxq = &wlMan->TxCtrl.Txq[pri];

	// Disable Interrupt
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// Reset実行
	*(vu16*)MREG_TXQ_RESET = Pri2QBit[pri];

	// キューイング中?
	if( pTxq->Busy )
	{
		// とりあえずRetryを0にする
		// 本来は暗号データをコピーする
		if( (pTxq->pFrm->Dot11Header.FrameCtrl.Data & B_FC_WEP) == 0 )
		{
			// Save RetryCount
			pTxq->pFrm->MacHeader.Tx.rsv_RetryCount = pTxq->pMacFrm->MacHeader.Tx.rsv_RetryCount;
		}

		// Save SeqCtrl
		pTxq->pFrm->Dot11Header.SeqCtrl.Data = pTxq->pMacFrm->Dot11Header.SeqCtrl.Data;

		// Debug
		DbgClrDDO(DDO_WL_PS2,DDO_WL_PS2_TXQ0<<pri);
		DbgClrDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_TXQ0<<pri);
	}

	// Enable Interrupt
	OS_EnableIrqMask(x);

	#if	(DEBUG)
	if( *(vu16*)(MREG_TXQ+pri*4) & TXQ_ENABLE )
	{
		DbgSetDDO(DDO_WL_RESET_TXQ,DDO_WL_RESET_TXQ_ERR);
		DbgPrint("TxQ Reset err.\r\n");
		DbgClrDDO(DDO_WL_RESET_TXQ,DDO_WL_RESET_TXQ_ERR);
	}
	#endif
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DeleteTxFrames
// Description: 送信せずにバッファから削除
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/05/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void DeleteTxFrames(u32 camAdrs)
{
	WlMaDataReq	*pReq,*pNextReq;
	LPTXFRM		pFrm;
	u32	bTask = FALSE;
	u32	i;

	// フレームはあるか？
	if( CAM_GetFrameCount(camAdrs) == 0 ) return;

	for( i = 0 ; i < 3 ; i+=2 )
	{
		pReq = (WlMaDataReq*)GetHeapBufHeadAdrs(&wlMan->HeapMan.TxPri[i]);
		if( (u32)pReq == HEAPBUF_HEAD_NONE ) continue;

		do
		{
			// 次のフレームアドレス設定
			pNextReq = (WlMaDataReq*)GetHeapBufNextAdrs(pReq);
			pFrm     = (LPTXFRM)&pReq->frame;

			// Targetフレーム?
			if( pFrm->FirmHeader.CamAdrs == camAdrs )
			{
				// 送信中？
				if( pFrm != wlMan->TxCtrl.Txq[i].pFrm )
				{
					pFrm->MacHeader.Tx.Status = 2;
					CAM_DecFrameCount(pFrm);
					// MA-Data.Confirmの発行
					IssueMaDataConfirm(&wlMan->HeapMan.TxPri[i],pReq);
					if(bTask==FALSE)
					{
//						AddTask( TASK_NORMAL_PRIORITY, DEQUEUE_TASK_ID );
						bTask = TRUE;
					}
				}
				else
				{
					DbgPrint("not delete frm(%u)\r\n",i);
				}
			}

			// 次のフレームポインタ設定
			pReq = pNextReq;
		
		} while( (u32)pReq != HEAPBUF_HEAD_NONE );
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DeleteTxFramesByAdrs
// Description: 送信せずにバッファから削除
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/05/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void DeleteTxFrameByAdrs( u16* pMacAdrs )
{
	LPCAM_ELEMENT pCAM = (LPCAM_ELEMENT)wlMan->Config.pCAM;
	u32	i;

	// BC Adrs
	if( pMacAdrs[0] & 0x0001 )
	{
		for( i = 1, pCAM++ ; i < wlMan->Config.MaxStaNum ; i++,pCAM++ )
		{
			DeleteTxFrames(i);
		}
	}

	// UC
	else
	{
		i = CAM_Search(pMacAdrs);
		if( i != CAM_NOT_FOUND )
		{
			DeleteTxFrames(i);
		}
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DeleteTxFramesByAdrs
// Description: 送信せずにバッファから削除
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/05/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void DeleteAllTxFrames(void)
{
	LPTX_CTRL	pTxCtrl = &wlMan->TxCtrl;

	switch(wlMan->Work.Mode)
	{
	case	WL_CMDLABEL_MODE_PARENT:
		MessageDeleteTx(0,TRUE);
		MessageDeleteTx(1,FALSE);
		MessageDeleteTx(2,TRUE);
		// MP中の場合、MPEndIndメモリを開放する
		if( pTxCtrl->Mp.Busy )
		{
			DbgPrint("Release MPEndInd\r\n");
			// フラグクリア
			pTxCtrl->Mp.Busy = 0;
			pTxCtrl->Mp.InCount--;

			// メモリの開放
			ReleaseHeapBuf( &wlMan->HeapMan.TmpBuf, pTxCtrl->pMpEndInd );
		}
		break;

	case	WL_CMDLABEL_MODE_CHILD:
	case	WL_CMDLABEL_MODE_HOTSPOT:
		MessageDeleteTx(0,TRUE);
		MessageDeleteTx(1,FALSE);
		MessageDeleteTx(2,FALSE);
		break;

	default:
		MessageDeleteTx(0,FALSE);
		MessageDeleteTx(1,FALSE);
		MessageDeleteTx(2,FALSE);
		break;
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: NonMessageDeleteTx
// Description: メッセージ無し削除
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/05/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void MessageDeleteTx(u32 pri,u32 bMsg)
{
	WlMaDataReq	*pReq,*pNextReq;
	LPTXFRM		pFrm;

	pReq = (WlMaDataReq*)GetHeapBufHeadAdrs(&wlMan->HeapMan.TxPri[pri]);
	if( (u32)pReq == HEAPBUF_HEAD_NONE ) return;
	
	do
	{
		// 次のフレームアドレス設定
		pNextReq = (WlMaDataReq*)GetHeapBufNextAdrs(pReq);
		pFrm     = (LPTXFRM)&pReq->frame;

		// 優先度２は親機のみ
		if( pri != QID_BROADCAST )
		{
			CAM_DecFrameCount(pFrm);
		}

		// 送信ステータス
		pFrm->MacHeader.Tx.Status = 2;
		
		// MA-Data.Confirmの発行
		if(bMsg)
		{
			IssueMaDataConfirm(&wlMan->HeapMan.TxPri[pri],pReq);
		}

		// 次のフレームポインタ設定
		pReq = pNextReq;
	
	} while( (u32)pReq != HEAPBUF_HEAD_NONE );
}

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                      Management 送信関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: TxManCtrlFrame
// Description: マネージメントフレーム送信
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/09/2003  Seyama  Procedure created
// 04/05/2005  Seyama  フレームの設定と送信キューイングに分離
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SetManCtrlFrame
// Description: マネージメントフレーム設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 04/05/2005  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void SetManCtrlFrame(LPTXFRM pFrm)
{
	// 送信先CAM アドレスの設定
	pFrm->FirmHeader.CamAdrs = CAM_Search(pFrm->Dot11Header.Adrs1);
	if( pFrm->FirmHeader.CamAdrs == CAM_NOT_FOUND )
	{
		pFrm->FirmHeader.CamAdrs = 0;
	}

	// FrameTime
	pFrm->FirmHeader.FrameTime = wlMan->Work.IntervalCount;

	// 暗号時はLengthを+8する
	if( pFrm->Dot11Header.FrameCtrl.Data & B_FC_WEP ) pFrm->MacHeader.Tx.MPDU += 8;

	// フレームをCAMに登録&TxPri1に移動さらに送信
	CAM_IncFrameCount(pFrm);
	MoveHeapBuf( &wlMan->HeapMan.TmpBuf, &wlMan->HeapMan.TxPri[QID_MANCTRL], CalcReqAdrsFromFrame(pFrm) );
/* nioufw: the firmware WL starts the queue at once */
	TxqPri(QID_MANCTRL);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: TxPsPollFrame
// Description: PS-Pollフレーム送信
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/09/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void TxPsPollFrame(void)
{
	LPTXQ	pTxq = &wlMan->TxCtrl.Txq[QID_PSPOLL];

	// カウント
	pTxq->InCount++;
	DbgSetDDO(DDO_WL_PSPOLL,DDO_WL_PSPOLL_BUSY);

	if( pTxq->Busy )
	{
		// Init Mac Header
		pTxq->pMacFrm->MacHeader.Tx.rsv_RetryCount = 0;
	}
	else
	{
		// Set Flag
		pTxq->Busy = TRUE;

		// Init Mac Header
		pTxq->pMacFrm->MacHeader.Tx.Status         = 0;
		pTxq->pMacFrm->MacHeader.Tx.rsv_RetryCount = 0;
		pTxq->pMacFrm->MacHeader.Tx.Service_Rate   = WCalcManRate();

		// Set MAC Reg.
		*(vu16*)(MREG_TXQ+QID_PSPOLL*4) = TXQ_ENABLE | (u16)SetMacTxAdrs(pTxq->pMacFrm);
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: StartBeaconFrame
// Description: Beaconフレーム送信の開始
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
void StartBeaconFrame(void)
{
	LPTXQ	pTxq = &wlMan->TxCtrl.Beacon;

	#if	(DEBUG)
	if( pTxq->Busy )
	{
		DbgPuts("Dup start Beacon\r");
		return;
	}
	#endif

	pTxq->Busy = TRUE;

	*(vu16*)MREG_BCN_ADRS = TXQ_ENABLE | SetMacTxAdrs(pTxq->pMacFrm);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: StopBeaconFrame
// Description: Beaconフレーム送信の停止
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
void StopBeaconFrame(void)
{
	LPTXQ	pTxq = &wlMan->TxCtrl.Beacon;

	*(vu16*)MREG_BCN_ADRS = 0;

	pTxq->Busy = FALSE;
}







//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                    Management フレーム作成関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MakeBeaconFrame
// Description: ビーコンフレーム生成
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/08/2003  Seyama  Procedure created
// 09/18/2003  Seyama  実体作成
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void MakeBeaconFrame(void)
{
	LPTXFRM_MAC		pFrm  = wlMan->TxCtrl.Beacon.pMacFrm;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPBEACON_BODY	pBody;
	u8*	pBuf;
	u8*	p;
	u32	i,vtsf;
	u16*	p16;

	//------------------
	// MAC ヘッダ
	//------------------
	p16 = (u16*)&pFrm->MacHeader.Tx;
	*p16++ = 0;
	*p16++ = 0;
	*p16++ = 0;
	*p16++ = 0;
	*p16++ = WCalcManRate();
//	*p16++ = RF_RATE_2M;
//	pFrm->MacHeader.Tx.Status        = 0;
//	pFrm->MacHeader.Tx.rsv0			 = 0;
//	pFrm->MacHeader.Tx.rsv1			 = 0;
//	pFrm->MacHeader.Tx.Rate          = WCalcManRate();
//	pFrm->MacHeader.Tx.MPDU			 = ;

	//------------------
	// Dot11 ヘッダ
	//------------------
	pFrm->Dot11Header.FrameCtrl.Data = FC_BEACON;
	pFrm->Dot11Header.DurationID     = 0;
	WSetMacAdrs3(pFrm->Dot11Header.Adrs1,(u16*)BC_ADRS,pConfig->MacAdrs,pConfig->MacAdrs);
	pFrm->Dot11Header.SeqCtrl.Data   = 0;

	//------------------
	// フレームボディ
	//------------------
	pBody = (LPBEACON_BODY)pFrm->Body;
	
	pBody->TimeStamp[0]              = 0;
	pBody->TimeStamp[1]              = 0;
	pBody->BeaconInterval            = pWork->BeaconPeriod;
	pBody->CapaInfo.Data             = pWork->CapaInfo;

	pBuf = pBody->Buf;
	// SSID
	if( pConfig->BeaconType == WL_CMDLABEL_INCLUDE_SSID )
	{
		pWork->Ofst.Beacon.SSID = (u16)( (u32)pBuf - (u32)pFrm->Body );
		WL_WriteByte(pBuf++,ID_SSID_ELEMENT);
		WL_WriteByte(pBuf++,pWork->SSIDLength);
		for( i = 0 ; i < pWork->SSIDLength ; i++ )
		{
			WL_WriteByte(pBuf++,WL_ReadByte(&pWork->SSID[i]));
		}
		// Length上書き
		WL_WriteByte(&pBuf[-i-1],i);
	}
	else
	{
		pWork->Ofst.Beacon.SSID = 0;
	}

	// Support Rate Set
	pBuf += SetSupRateSet(pBuf);

	// DS Parameter Set
	WL_WriteByte(pBuf++,ID_DS_PARAM_ELEMENT);
	WL_WriteByte(pBuf++,1);
	WL_WriteByte(pBuf++,pWork->CurrChannel);

	// TIM
	pWork->Ofst.Beacon.TIM = (u16)( (u32)pBuf - (u32)pBody );
	*(u16*)MREG_BCN_DTIM_OFST  = pWork->Ofst.Beacon.TIM + 2;
	WL_WriteByte(pBuf++,ID_TIM_ELEMENT);								// ID
	WL_WriteByte(pBuf++,3 + 2);										// Length
	WL_WriteByte(pBuf++,0);											// DTIMCount
	WL_WriteByte(pBuf++,pWork->DTIMPeriod);						// DTIMPeriod
	WL_WriteByte(pBuf++,0);											// BitmapCount
	WL_WriteByte(pBuf++,0);											// Virtual Bitmap[0]
	WL_WriteByte(pBuf++,0);											// Virtual Bitmap[1]

	// Game Info
	pWork->Ofst.Beacon.GameInfo = (u16)( (u32)pBuf - (u32)pBody );
	pWork->GameInfoAlign = pWork->Ofst.Beacon.GameInfo & 1;
	WL_WriteByte(pBuf++,ID_GAME_INFO_ELEMENT);							// ID
	WL_WriteByte(pBuf++,3+1+4+pWork->GameInfoLength);				// Length
	WL_WriteByte(pBuf++,GAME_INFO_OUI_0);								// OUI[0]
	WL_WriteByte(pBuf++,GAME_INFO_OUI_1);								// OUI[1]
	WL_WriteByte(pBuf++,GAME_INFO_OUI_2);								// OUI[2]
	WL_WriteByte(pBuf++,GAME_INFO_SUBTYPE);							// SubType
	if(pWork->PowerMgtMode == WL_CMDLABEL_PMG_PS )
	{
		WL_WriteByte(pBuf++,pConfig->ActiveZone);					// ActZone[0]
		WL_WriteByte(pBuf++,(pConfig->ActiveZone >> 8));			// ActZone[1]
	}
	else
	{
		WL_WriteByte(pBuf++,0xFF);										// ActZone[0]
		WL_WriteByte(pBuf++,0xFF);										// ActZone[1]
	}
	vtsf = *(u16*)V_TSF;
	WL_WriteByte(pBuf++,vtsf & 0x00FF);									// VTSF[0]
	WL_WriteByte(pBuf++,vtsf >> 8);										// VTSF[1]
	p = (u8*)pWork->GameInfoAdrs;
	for( i = 0 ; i < pWork->GameInfoLength ; i++ )
	{
		WL_WriteByte(pBuf++,WL_ReadByte(p));							// GameInfo
		p++;
	}
	// Game Info Align調整[Get GameInfo用]
	if( pWork->GameInfoAlign )
	{
		// 奇数配置
		p = (u8*)((u32)pWork->GameInfoAdrs + pWork->GameInfoLength - 1);
		for( i = 0 ; i < pWork->GameInfoLength ; i++,p-- )
		{
			WL_WriteByte(p+1,WL_ReadByte(p));
		}
	}

	if ( wlMan->WlOperation & MAC_BUG_DESTROY_TXBUF )
	{
		u16 *pId = (u16*)( ((u32)pBuf + 3) & 0xFFFFFFFC );
		pId[0]   = DESTROY_TXBUF_ID0;
		pId[1]   = DESTROY_TXBUF_ID1;
	}

	// GameInfo更新フラグOFF
	pWork->bUpdateGameInfo = FALSE;

	// 長さ設定
	pFrm->MacHeader.Tx.MPDU = 24+ (u32)pBuf - (u32)pBody + 4;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: UpdateBeaconGameInfoElement
// Description: GameInfoElementの更新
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
void UpdateGameInfoElement(void)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPGAME_INFO_ELEMENT	pGMIF = (LPGAME_INFO_ELEMENT)((u32)wlMan->TxCtrl.Beacon.pMacFrm->Body + pWork->Ofst.Beacon.GameInfo);
	//u8	*dest;

	// GameInfoのコピー
	if( pWork->GameInfoLength != 0 )
	{
		if( (u32)pWork->GameInfoAlign & 1 )
		{
//			DbgPrint("{%08lx<-%08x}",(u32)&pGMIF->OUI[2], wlMan->Work.GameInfoAdrs);
			// GameInfoは奇数配置
			DMA_Write( (void*)((u32)pGMIF->GameInfo - 1), pWork->GameInfoAdrs, pWork->GameInfoLength+2 );
			WL_WriteByte(&pGMIF->VTSF[1],*(vu16*)V_TSF >> 8);	// VTSF[1]
		}
		else
		{
//			DbgPrint("[%08lx<-%08x]",(u32)pGMIF->GameInfo, wlMan->Work.GameInfoAdrs);
			// GameInfoは偶数配置
			DMA_Write( pGMIF->GameInfo, pWork->GameInfoAdrs, pWork->GameInfoLength+1 );
		}
	}

	// Beaconフレーム長設定
	wlMan->TxCtrl.Beacon.pMacFrm->MacHeader.Tx.MPDU = 24+ pWork->Ofst.Beacon.GameInfo + 2+3+1+4 + pWork->GameInfoLength + 4;	// 2+3+1+4=ElementID,Length+OUI+SubTypeActZone,V_TSF

	// Element長設定
	WL_WriteByte(&pGMIF->Length , 3+1+4 + pWork->GameInfoLength);

	if( wlMan->WlOperation & MAC_BUG_DESTROY_TXBUF )
	{
		u16* pId = (u16*)( ((u32)pGMIF + 1+1+3+1+4 + pWork->GameInfoLength + 3) & 0xFFFFFFFC );	// 1:ID, 1:Length, 3:OUI, 1:SubType, 4:AZT+VTSF
		pId[0]   = DESTROY_TXBUF_ID0;
		pId[1]   = DESTROY_TXBUF_ID1;
	}

	// 更新終了
	pWork->bUpdateGameInfo = FALSE;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MakeDisAssFrame
// Description: Dis-Associationフレーム生成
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
LPDISASS_FRAME MakeDisAssFrame( u16* pDA, u16 reasonCode )
{
	WlMaDataReq*	pReq;
	LPDISASS_FRAME	pFrm;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_TX_DISASS));

	// メモリ確保
	pReq = (WlMaDataReq*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, DISASS_PACKET_SIZE );
	if( (u32)pReq == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY_MANCTRL);
		return (LPDISASS_FRAME)pReq;
	}
	pReq->header.code = CONTINUOUS_DATA_MODE;
	pFrm = (LPDISASS_FRAME)&pReq->frame;

	// Firm/MAC/Frame ヘッダ初期化
	InitManHeader((LPTXFRM)pFrm,pDA);

	// Frame Body作成
	pFrm->Body.ReasonCode            = reasonCode;

	// Frame Header作成
	pFrm->FirmHeader.Length          = 2;	// 2:ReasonCode
	pFrm->MacHeader.Tx.MPDU          = pFrm->FirmHeader.Length + sizeof(MAN_HEADER) + 4;
	pFrm->Dot11Header.FrameCtrl.Data = FC_DISASS;

	return pFrm;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MakeAssReqFrame
// Description: Association Requestフレーム生成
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
LPASSREQ_FRAME MakeAssReqFrame( u16* pDA )
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	WlMaDataReq*	pReq;
	LPASSREQ_FRAME	pFrm;
	u32	ofst;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_TX_ASSREQ));

	// メモリ確保
	pReq = (WlMaDataReq*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, ASSREQ_PACKET_SIZE );
	if( (u32)pReq == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY_MANCTRL);
		return (LPASSREQ_FRAME)pReq;
	}
	pReq->header.code = CONTINUOUS_DATA_MODE;
	pFrm = (LPASSREQ_FRAME)&pReq->frame;

	// Firm/MAC/Frame ヘッダ初期化
	InitManHeader((LPTXFRM)pFrm,pDA);

	// Frame Body作成
	pFrm->Body.CapaInfo.Data  = pWork->CapaInfo;
	pFrm->Body.ListenInterval = pWork->ListenInterval;
	ofst  = SetSSIDElement(&pFrm->Body.Buf[0]);
	ofst += SetSupRateSet(&pFrm->Body.Buf[ofst]);

	// Frame Header作成
	pFrm->FirmHeader.Length          = ofst + 2 + 2;		// 2:CapaInfo, 2:ListenInterval
	pFrm->MacHeader.Tx.MPDU          = pFrm->FirmHeader.Length + sizeof(MAN_HEADER) + 4;
	pFrm->Dot11Header.FrameCtrl.Data = FC_ASSREQ;

	return pFrm;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MakeReAssReqFrame
// Description: ReAssociation Requestフレーム生成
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
LPREASSREQ_FRAME MakeReAssReqFrame( u16* pDA )
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	WlMaDataReq*	pReq;
	LPREASSREQ_FRAME	pFrm;
	u32	ofst;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_TX_REASSREQ));

	// メモリ確保
	pReq = (WlMaDataReq*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, REASSREQ_PACKET_SIZE );
	if( (u32)pReq == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY_MANCTRL);
		return (LPREASSREQ_FRAME)pReq;
	}
	pReq->header.code = CONTINUOUS_DATA_MODE;
	pFrm = (LPREASSREQ_FRAME)&pReq->frame;

	// Firm/MAC/Frame ヘッダ初期化
	InitManHeader((LPTXFRM)pFrm,pDA);

	// Frame Body作成
	pFrm->Body.CapaInfo.Data    = pWork->CapaInfo;
	pFrm->Body.ListenInterval   = pWork->ListenInterval;
	WSetMacAdrs1(pFrm->Body.CurrAPMacAdrs, pWork->LinkAdrs);
	ofst  = SetSSIDElement(&pFrm->Body.Buf[0]);
	ofst += SetSupRateSet(&pFrm->Body.Buf[ofst]);

	// Frame Header作成
	pFrm->FirmHeader.Length          = ofst + 2 + 2 + 6;		// 2:CapaInfo, 2:ListenInterval, 6:CurrAPAdrs
	pFrm->MacHeader.Tx.MPDU          = pFrm->FirmHeader.Length + sizeof(MAN_HEADER) + 4;
	pFrm->Dot11Header.FrameCtrl.Data = FC_REASSREQ;

	return pFrm;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MakeAssResFrame
// Description: Association Responseフレーム生成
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
LPASSRES_FRAME MakeAssResFrame( u16 camAdrs, u16 statusCode, LPSSID_ELEMENT pSSID )
{
	WlMaDataReq*	pReq;
	LPASSRES_FRAME	pFrm;
	u32		ofst,i,aid;
	u8*		p;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_TX_ASSRES));

	// メモリ確保
	pReq = (WlMaDataReq*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, ASSRES_PACKET_SIZE + 34 ); // 34:SSID Field
	if( (u32)pReq == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY_MANCTRL);
		return (LPASSRES_FRAME)pReq;
	}
	pReq->header.code = CONTINUOUS_DATA_MODE;
	pFrm = (LPASSRES_FRAME)&pReq->frame;

	// AIDの割り当て
	if( statusCode == MAN_STS_SUCCESSFUL )
	{
		aid = CAM_AllocateAID(camAdrs);

		// AIDが割り当てられない時は、NO_ENTRY
		if( aid == 0 )
		{
			statusCode = MAN_STS_NO_ENTRY;
		}
	}
	else
	{
		aid = 0;
	}

	// Firm/MAC/Frame ヘッダ初期化
	InitManHeader((LPTXFRM)pFrm,CAM_GetMacAdrs(camAdrs));

	// Frame Body作成
	pFrm->Body.CapaInfo.Data    = wlMan->Work.CapaInfo;
	pFrm->Body.StatusCode       = statusCode;
	pFrm->Body.AID              = aid;
	if(aid)	pFrm->Body.AID     |= 0xC000;
	ofst = SetSupRateSet(&pFrm->Body.Buf[0]);

	// Frame Header作成
	pFrm->FirmHeader.Length          = ofst + 2 + 2 + 2;		// 2:CapaInfo, 2:StatusCode, 2:AID
	pFrm->MacHeader.Tx.MPDU          = pFrm->FirmHeader.Length + sizeof(MAN_HEADER) + 4;
	pFrm->Dot11Header.FrameCtrl.Data = FC_ASSRES;

	// For MLME-Ass.ind message
	p = (u8*)( (u32)&pFrm->Dot11Header + pFrm->MacHeader.Tx.MPDU );
	if( pSSID != NULL )
	{
		u32	len = WL_ReadByte(&pSSID->Length);
		WL_WriteByte(p++, WL_ReadByte(&pSSID->ID));
		WL_WriteByte(p++, len);
		for( i = 0 ; i < len ; i++,p++ ) WL_WriteByte(p, WL_ReadByte(&pSSID->SSID[i]));
	}
	else
	{
		WL_WriteByte(p++, ID_SSID_ELEMENT);
		WL_WriteByte(p, 0);
	}

	return pFrm;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MakeReAssResFrame
// Description: ReAssociation Responseフレーム生成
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
LPREASSRES_FRAME MakeReAssResFrame( u16 camAdrs, u16 statusCode, LPSSID_ELEMENT pSSID )
{
	WlMaDataReq*	pReq;
	LPREASSRES_FRAME	pFrm;
	u32		ofst,i,aid;
	u8*		p;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_TX_REASSRES));

	// メモリ確保
	pReq = (WlMaDataReq*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, ASSRES_PACKET_SIZE + 34 ); // 34:SSID Field
	if( (u32)pReq == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY_MANCTRL);
		return (LPREASSRES_FRAME)pReq;
	}
	pReq->header.code = CONTINUOUS_DATA_MODE;
	pFrm = (LPREASSRES_FRAME)&pReq->frame;

	// AIDの割り当て
	if( statusCode == MAN_STS_SUCCESSFUL )
	{
		aid = CAM_AllocateAID(camAdrs);

		// AIDが割り当てられない時は、NO_ENTRY
		if( aid == 0 )
		{
			statusCode = MAN_STS_NO_ENTRY;
		}
	}
	else
	{
		aid = 0;
	}

	// Firm/MAC/Frame ヘッダ初期化
	InitManHeader((LPTXFRM)pFrm,CAM_GetMacAdrs(camAdrs));

	// Frame Body作成
	pFrm->Body.CapaInfo.Data    = wlMan->Work.CapaInfo;
	pFrm->Body.StatusCode       = statusCode;
	pFrm->Body.AID              = aid | 0xC000;
	ofst = SetSupRateSet(&pFrm->Body.Buf[0]);

	// Frame Header作成
	pFrm->FirmHeader.Length          = ofst + 2 + 2 + 2;		// 2:CapaInfo, 2:StatusCode, 2:AID
	pFrm->MacHeader.Tx.MPDU          = pFrm->FirmHeader.Length + sizeof(MAN_HEADER) + 4;
	pFrm->Dot11Header.FrameCtrl.Data = FC_REASSRES;

	// For MLME-ReAss.ind message
	p = (u8*)( (u32)&pFrm->Dot11Header + pFrm->MacHeader.Tx.MPDU );
	if( pSSID != NULL )
	{
		u32	len = WL_ReadByte(&pSSID->Length);
		WL_WriteByte(p, WL_ReadByte(&pSSID->ID));		p++;
		WL_WriteByte(p, len);	p++;
		for( i = 0 ; i < len ; i++ )
		{
			WL_WriteByte(p, WL_ReadByte(&pSSID->SSID[i]));
			p++;
		}
	}
	else
	{
		WL_WriteByte( p, ID_SSID_ELEMENT );
		p++;
		WL_WriteByte( p, 0 );
	}


	return pFrm;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MakeProbeReqFrame
// Description: Probe Requestフレーム生成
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
LPPRBREQ_FRAME MakeProbeReqFrame( u16* pDA )
{
	WlMaDataReq*	pReq;
	LPPRBREQ_FRAME	pFrm;
	u32		ofst;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_TX_PRBREQ));

	// メモリ確保
	pReq = (WlMaDataReq*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, PRBREQ_PACKET_SIZE );
	if( (u32)pReq == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY_MANCTRL);
		return (LPPRBREQ_FRAME)pReq;
	}
	pReq->header.code = CONTINUOUS_DATA_MODE;
	pFrm = (LPPRBREQ_FRAME)&pReq->frame;

	// Firm/MAC/Frame ヘッダ初期化
	InitManHeader((LPTXFRM)pFrm,pDA);

	// Frame Body作成
	ofst  = SetSSIDElement(&pFrm->Body.Buf[0]);
	ofst += SetSupRateSet(&pFrm->Body.Buf[ofst]);

	// Frame Header作成
	pFrm->FirmHeader.Length          = ofst;
	pFrm->MacHeader.Tx.MPDU          = ofst + sizeof(MAN_HEADER) + 4;		//4:FCS
	pFrm->Dot11Header.FrameCtrl.Data = FC_PRBREQ;

	return pFrm;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MakeProbeResFrame
// Description: Probe Responseフレーム生成
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/08/2003  Seyama  Procedure created
// 10/10/2003  Seyama  BeaconInterval,Capainfo設定追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
LPPRBRES_FRAME MakeProbeResFrame( u16* pDA )
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	WlMaDataReq*	pReq;
	LPPRBRES_FRAME	pFrm;
	u32		ofst;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_TX_PRBRES));

	// メモリ確保
	pReq = (WlMaDataReq*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, PRBRES_PACKET_SIZE+pWork->GameInfoLength );
	if( (u32)pReq == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY_MANCTRL);
		return (LPPRBRES_FRAME)pReq;
	}
	pReq->header.code = CONTINUOUS_DATA_MODE;
	pFrm = (LPPRBRES_FRAME)&pReq->frame;

	// Firm/MAC/Frame ヘッダ初期化
	InitManHeader((LPTXFRM)pFrm,pDA);

	// Frame Body作成
	pFrm->Body.BeaconInterval = pWork->BeaconPeriod;
	pFrm->Body.CapaInfo.Data  = pWork->CapaInfo;
	ofst  = SetSSIDElement(&pFrm->Body.Buf[0]);
	ofst += SetSupRateSet(&pFrm->Body.Buf[ofst]);
	ofst += SetDSParamSet(&pFrm->Body.Buf[ofst]);
	ofst += SetGameInfoElement(&pFrm->Body.Buf[ofst]);

	// Frame Header作成
	pFrm->FirmHeader.Length          = ofst + 8+2+2;		// 8:TimeStamp, 2:BeaconInterval, 2:CapaInfo
	pFrm->MacHeader.Tx.MPDU          = pFrm->FirmHeader.Length + sizeof(MAN_HEADER) + 4;
	pFrm->Dot11Header.FrameCtrl.Data = FC_PRBRES;

	return pFrm;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MakeAuthFrame
// Description: Authenticationフレーム生成
//              この関数ではFrameBodyの設定は行いません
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
LPAUTH_FRAME MakeAuthFrame( u16* pDA, u16 txtLen )
{
	WlMaDataReq*	pReq;
	LPAUTH_FRAME	pFrm;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_TX_AUTH));

	// メモリ確保
	pReq = (WlMaDataReq*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, AUTH_PACKET_SIZE + txtLen );
	if( (u32)pReq == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY_MANCTRL);
		return (LPAUTH_FRAME)pReq;
	}
	pReq->header.code = CONTINUOUS_DATA_MODE;
	pFrm = (LPAUTH_FRAME)&pReq->frame;

	// Firm/MAC/Frame ヘッダ初期化
	InitManHeader((LPTXFRM)pFrm,pDA);

	// Frame Body作成
//	pFrm->Body.AlgoType   = algoType;
//	pFrm->Body.SeqNum     = seqNum;
//	pFrm->Body.StatusCode = statusCode;
	if( txtLen != 0 )
	{
		WL_WriteByte(&pFrm->Body.ChallengeText.ID    , ID_CHALLENGE_ELEMENT);
		WL_WriteByte(&pFrm->Body.ChallengeText.Length, txtLen);
		txtLen += 2;	// ID,Length
	}

	// Frame Header作成
	pFrm->FirmHeader.Length          = 2 + 2 + 2 + txtLen;		// 2:AlgoType, 2:Seqnum, 2:StatusCode
	pFrm->MacHeader.Tx.MPDU          = pFrm->FirmHeader.Length + sizeof(MAN_HEADER) + 4; // 4:FCS
	pFrm->Dot11Header.FrameCtrl.Data = FC_AUTH;

	return pFrm;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MakeDeAuthFrame
// Description: DeAuthenticationフレーム生成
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
LPDEAUTH_FRAME MakeDeAuthFrame( u16* pDA, u16 reasonCode )
{
	WlMaDataReq*	pReq;
	LPDEAUTH_FRAME	pFrm;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_TX_DEAUTH));

	// メモリ確保
	pReq = (WlMaDataReq*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, DEAUTH_PACKET_SIZE );
	if( (u32)pReq == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY_MANCTRL);
		return (LPDEAUTH_FRAME)pReq;
	}
	pReq->header.code = CONTINUOUS_DATA_MODE;
	pFrm = (LPDEAUTH_FRAME)&pReq->frame;

	// Firm/MAC/Frame ヘッダ初期化
	InitManHeader((LPTXFRM)pFrm,pDA);

	// Frame Body作成
	pFrm->Body.ReasonCode = reasonCode;

	// Frame Header作成
	pFrm->FirmHeader.Length          = 2;		// 2:ReasonCode
	pFrm->MacHeader.Tx.MPDU          = pFrm->FirmHeader.Length + sizeof(MAN_HEADER) + 4;
	pFrm->Dot11Header.FrameCtrl.Data = FC_DEAUTH;

	return pFrm;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MakePsPollFrame
// Description: PsPollフレーム生成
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
void MakePsPollFrame(u16 aid)
{
	LPTXFRM_MAC	pMFrm = wlMan->TxCtrl.Txq[QID_PSPOLL].pMacFrm;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_TX_PSPOLL));

	// MacHeader
	pMFrm->MacHeader.Tx.Status         = 0;
	pMFrm->MacHeader.Tx.Status2        = 0;
	pMFrm->MacHeader.Tx.rsv_RetryCount = 0;
//	pMFrm->MacHeader.Tx.Rate           = WCalcManRate();
	pMFrm->MacHeader.Tx.MPDU           = 28-6-2;

	// Dot11Header
	pMFrm->Dot11Header.FrameCtrl.Data = FC_PSPOLL;
	pMFrm->Dot11Header.DurationID     = 0xC000 | aid;
	WSetMacAdrs2(pMFrm->Dot11Header.Adrs1,wlMan->Work.BSSID,wlMan->Config.MacAdrs);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitManHeader
// Description: Management Frame ヘッダの初期化
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/18/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitManHeader(LPTXFRM pFrm,u16* pDA)
{
	MI_CpuClear16( pFrm, MAN_ALL_HEADER_SIZE );

	pFrm->MacHeader.Tx.Service_Rate = WCalcManRate();

	WSetMacAdrs3(pFrm->Dot11Header.Adrs1, pDA, wlMan->Config.MacAdrs, wlMan->Work.BSSID);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: IsExistManFrame
// Description: 指定フレームが既に送信予約されているか？
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 07/29/2005  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 IsExistManFrame( u16* pDA, u16 frameCtrl )
{
	WlMaDataReq	*pReq;
	LPTXFRM		pFrm;

	pReq = (WlMaDataReq*)GetHeapBufHeadAdrs(&wlMan->HeapMan.TxPri[1]);

	while( (u32)pReq != HEAPBUF_HEAD_NONE )
	{
		pFrm = (LPTXFRM)&pReq->frame;

		if( (pFrm->Dot11Header.FrameCtrl.Data == frameCtrl) &&
			 MatchMacAdrs(pFrm->Dot11Header.Adrs1, pDA) ) 
		{
			DbgPrint("[MatchMan:%04x%04x%04x:%04x]\r\n", SwapEndianWord(pDA[0]), SwapEndianWord(pDA[1]), SwapEndianWord(pDA[2]), frameCtrl);
			return TRUE;
		}

		// 次
		pReq = (WlMaDataReq*)GetHeapBufNextAdrs(pReq);
	}

	return FALSE;
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                   Management Element Functions
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SetSSIDElement
// Description: SSID Elementの設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:		Elementの長さ
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/09/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static u32 SetSSIDElement(u8* pBuf)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	u32	len = 0,ssid_len = pWork->SSIDLength;
	u32	i;

	// Element ID
	WL_WriteByte( &pBuf[len], ID_SSID_ELEMENT );
	len++;

	// Length
	WL_WriteByte( &pBuf[len], ssid_len );
	len++;

	// Copy SSID
	for( i = 0 ; i < ssid_len ; i++ )
	{
		WL_WriteByte( &pBuf[len], WL_ReadByte(&pWork->SSID[i]) );
		len++;
	}

	return len;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SetSupRateSet
// Description: Support Rate Setの設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:		Elementの長さ
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/09/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static u32 SetSupRateSet(u8* pBuf)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	u8*	pBase = pBuf;
	u32	len   = 0;
	u32	i;

	// Element ID
	WL_WriteByte(&pBuf[0],ID_SUPRATE_ELEMENT);
	len++;

	// Length
	len++;

	// Set Rate Set
	for( i = 0 ; i < sizeof(pWork->RateSet.Basic)*8 ; i++ )
	{
		if( pWork->RateSet.Support & (0x01 << i) )
		{
			if( pWork->RateSet.Basic & (0x01 << i) )
			{
				WL_WriteByte(&pBuf[len],(RateBit2Element[i] | 0x80));
			}
			else
			{
				WL_WriteByte(&pBuf[len],RateBit2Element[i]);
			}
			len++;
		}
	}

	// Length
	WL_WriteByte(&pBase[1], (len-2));

	return len;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SetDSParamSet
// Description: DS Parameter Setの設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:		Elementの長さ
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/09/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static u32 SetDSParamSet(u8* pBuf)
{
	// Element ID
	WL_WriteByte(&pBuf[0],ID_DS_PARAM_ELEMENT);

	// Length
	WL_WriteByte(&pBuf[1],1);

	// Channel
	WL_WriteByte(&pBuf[2],wlMan->Work.CurrChannel);

	return 3;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SetGameInfoElement
// Description: GameInfo Elementの設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:		Elementの長さ
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/09/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static u32 SetGameInfoElement(u8* pBuf)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;
	u32	i,j,vtsf;
	u8	*p;

	i = 0;

	// Element ID
	WL_WriteByte( &pBuf[i], ID_GAME_INFO_ELEMENT );
	i++;

	// Length
	WL_WriteByte( &pBuf[i], wlMan->Work.GameInfoLength + 3+1+4);	// 3:OUI, 1:SubType, 4:ActZone+V_TSF
	i++;

	// OUI
	WL_WriteByte( &pBuf[i], GAME_INFO_OUI_0 );	i++;
	WL_WriteByte( &pBuf[i], GAME_INFO_OUI_1 );	i++;
	WL_WriteByte( &pBuf[i], GAME_INFO_OUI_2 );	i++;

	// SubType
	WL_WriteByte( &pBuf[i], GAME_INFO_SUBTYPE );	i++;

	// ActZone
	WL_WriteByte( &pBuf[i], pConfig->ActiveZone	  );	i++;
	WL_WriteByte( &pBuf[i], pConfig->ActiveZone >> 8 );	i++;

	// V_TSF
	vtsf = *(vu16*)V_TSF;
	WL_WriteByte( &pBuf[i], vtsf & 0x00FF );	i++;
	WL_WriteByte( &pBuf[i], vtsf >> 8     );	i++;

	// GameInfo
	if( pWork->GameInfoLength != 0 )
	{
		p = (u8*)pWork->GameInfoAdrs;
		if( pWork->GameInfoAlign & 1 )	p++;

		for( j = 0 ; j < pWork->GameInfoLength ; j++ )
		{
			WL_WriteByte( &pBuf[i], WL_ReadByte(p) );
			i++;
			p++;
		}
	}

	return i;
}

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                  送信キューOPEN/CLOSE
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: TxqOpen
// Description: 送信キューのオープン
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 02/06/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
/*
void TxqOpen(u32 map)
{
	u32	x;

	#if	(EMU_MACREG)
	*(vu16*)MREG_TXQ_MAP |= map;
	#else

	// 割り込み禁止
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// 送信キューが一時停止の場合はRestore時にオープンするように設定
	if( (map & (TXQ_OPEN_TXQ2 | TXQ_OPEN_TXQ1 | TXQ_OPEN_TXQ0)) )
	{
		if( *(vu16*)MREG_ACTZONE == 0 )
		{
			// Doze期間ではOPENしない
			// 本来はOPEN出来ない筈では？MACバグ!!
			map &= ~(TXQ_OPEN_TXQ2 | TXQ_OPEN_TXQ1 | TXQ_OPEN_TXQ0);
		}
	}

	*(vu16*)MREG_TXQ_OPEN  = map;

	// 割り込み許可
	OS_EnableIrqMask(x);

	#endif	// EMU_MACREG
}
*/

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                          初期化関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitTxCtrl
// Description: TxCtrlの初期化
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
// 09/29/2003  Seyama  テストモードのメモリマップ追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitTxCtrl(void)
{
	LPTX_CTRL		pTxCtrl = &wlMan->TxCtrl;
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;

	WLLIB_DmaClear32((u32)pTxCtrl, sizeof(TX_CTRL));

	// Priority-0
	pTxCtrl->Txq[0].Busy     = FALSE;
	pTxCtrl->Txq[0].pFrm     = (LPTXFRM)NULL;

	// Priority-1
	pTxCtrl->Txq[1].Busy     = FALSE;
	pTxCtrl->Txq[1].pFrm     = (LPTXFRM)NULL;

	// Priority-2
	pTxCtrl->Txq[2].Busy     = FALSE;
	pTxCtrl->Txq[2].pFrm     = (LPTXFRM)NULL;

	// MACバグ対策(いつも実行)[MAC_BUG_TXBUG_RXNOTPOLL]
 	pTxCtrl->BkKeyIn         = 0xFFFF;
 	pTxCtrl->BkKeyOut        = 0xFFFF;

	switch(pWork->Mode)
	{
	// テストモード
	case	WL_CMDLABEL_MODE_TEST:
		pTxCtrl->Txq[QID_DATA   ].pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_TEST_PRI0);
		pTxCtrl->Txq[QID_MANCTRL].pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_TEST_PRI1);
		pTxCtrl->Txq[QID_PSPOLL ].pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_TEST_PRI2);
		pTxCtrl->Txq[QID_DATA   ].pEndFunc = TxqEndData;
		pTxCtrl->Txq[QID_MANCTRL].pEndFunc = TxqEndManCtrl;
		pTxCtrl->Txq[QID_PSPOLL ].pEndFunc = TxqEndPsPoll;

		// MACバグ対策(いつも実行)
		*(u16*)(MAC_MEM_BASE + MBUF_TEST_PRI1 - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_TEST_PRI1 - 2) = DESTROY_TXBUF_ID1;
		*(u16*)(MAC_MEM_BASE + MBUF_TEST_PRI0 - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_TEST_PRI0 - 2) = DESTROY_TXBUF_ID1;
		*(u16*)(MAC_MEM_BASE + MBUF_TEST_RX   - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_TEST_RX   - 2) = DESTROY_TXBUF_ID1;

		// Data用FrameCtrl
		pWork->FrameCtrl = FC_DATA;

		//Queue Open
		TxqOpen(TXQ_OPEN_TXQ0);
		break;

	// ゲームモード(親機)
	case	WL_CMDLABEL_MODE_PARENT:
		pTxCtrl->Txq[QID_DATA     ].pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_PARENT_PRI0);
		pTxCtrl->Txq[QID_MANCTRL  ].pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_PARENT_PRI1);
		pTxCtrl->Txq[QID_BROADCAST].pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_PARENT_PRI2);
		pTxCtrl->Txq[QID_DATA     ].pEndFunc = TxqEndData;
		pTxCtrl->Txq[QID_MANCTRL  ].pEndFunc = TxqEndManCtrl;
		pTxCtrl->Txq[QID_BROADCAST].pEndFunc = TxqEndBroadCast;

		pTxCtrl->Beacon.pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_PARENT_BEACON);
		pTxCtrl->Mp.pMacFrm      = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_PARENT_MP);

		// MACバグ対策(いつも実行)
		*(u16*)(MAC_MEM_BASE + MBUF_PARENT_BEACON - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_PARENT_BEACON - 2) = DESTROY_TXBUF_ID1;
		*(u16*)(MAC_MEM_BASE + MBUF_PARENT_PRI2   - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_PARENT_PRI2   - 2) = DESTROY_TXBUF_ID1;
		*(u16*)(MAC_MEM_BASE + MBUF_PARENT_PRI1   - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_PARENT_PRI1   - 2) = DESTROY_TXBUF_ID1;
		*(u16*)(MAC_MEM_BASE + MBUF_PARENT_PRI0   - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_PARENT_PRI0   - 2) = DESTROY_TXBUF_ID1;
		*(u16*)(MAC_MEM_BASE + MBUF_PARENT_RX     - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_PARENT_RX     - 2) = DESTROY_TXBUF_ID1;

		// Data用FrameCtrl
		pWork->FrameCtrl = FC_DATA | B_FC_FROMDS;

		// Beacon設定
		pTxCtrl->Beacon.pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_PARENT_BEACON);
//		pTxCtrl->Beacon.pEndFunc = ;
		MakeBeaconFrame();
		break;

	// ゲームモード(子機)
	case	WL_CMDLABEL_MODE_CHILD:
		pTxCtrl->Txq[QID_DATA   ].pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_CHILD_PRI0);
		pTxCtrl->Txq[QID_MANCTRL].pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_CHILD_PRI1);
		pTxCtrl->Txq[QID_PSPOLL ].pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_CHILD_PRI2);
		pTxCtrl->Txq[QID_DATA   ].pEndFunc = TxqEndData;
		pTxCtrl->Txq[QID_MANCTRL].pEndFunc = TxqEndManCtrl;
		pTxCtrl->Txq[QID_PSPOLL ].pEndFunc = TxqEndPsPoll;

		// KeyData
		pTxCtrl->Key[0].pMacFrm = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_CHILD_CDATA0);
		pTxCtrl->Key[1].pMacFrm = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_CHILD_CDATA1);
		
		// MACバグ対策(いつも実行)
		*(u16*)(MAC_MEM_BASE + MBUF_CHILD_CDATA1 - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_CHILD_CDATA1 - 2) = DESTROY_TXBUF_ID1;
		*(u16*)(MAC_MEM_BASE + MBUF_CHILD_PRI2   - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_CHILD_PRI2   - 2) = DESTROY_TXBUF_ID1;
		*(u16*)(MAC_MEM_BASE + MBUF_CHILD_PRI1   - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_CHILD_PRI1   - 2) = DESTROY_TXBUF_ID1;
		*(u16*)(MAC_MEM_BASE + MBUF_CHILD_PRI0   - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_CHILD_PRI0   - 2) = DESTROY_TXBUF_ID1;
		*(u16*)(MAC_MEM_BASE + MBUF_CHILD_RX     - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_CHILD_RX     - 2) = DESTROY_TXBUF_ID1;

		// Data用FrameCtrl
		pWork->FrameCtrl = FC_DATA | B_FC_TODS;

		//Queue Open
		TxqOpen(TXQ_OPEN_TXQ0 | TXQ_OPEN_TXQ1 | TXQ_OPEN_TXQ2);

		break;

	// ホットスポットモード
	case	WL_CMDLABEL_MODE_HOTSPOT:
		pTxCtrl->Txq[QID_DATA   ].pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_HOTSPOT_PRI0);
		pTxCtrl->Txq[QID_MANCTRL].pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_HOTSPOT_PRI1);
		pTxCtrl->Txq[QID_PSPOLL ].pMacFrm  = (LPTXFRM_MAC)(MAC_MEM_BASE + MBUF_HOTSPOT_PRI2);
		pTxCtrl->Txq[QID_DATA   ].pEndFunc = TxqEndData;
		pTxCtrl->Txq[QID_MANCTRL].pEndFunc = TxqEndManCtrl;
		pTxCtrl->Txq[QID_PSPOLL ].pEndFunc = TxqEndPsPoll;

		#if	(MAC_BUG_DESTROY_TXBUF)
		*(u16*)(MAC_MEM_BASE + MBUF_HOTSPOT_PRI1 - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_HOTSPOT_PRI1 - 2) = DESTROY_TXBUF_ID1;
		*(u16*)(MAC_MEM_BASE + MBUF_HOTSPOT_PRI0 - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_HOTSPOT_PRI0 - 2) = DESTROY_TXBUF_ID1;
		*(u16*)(MAC_MEM_BASE + MBUF_HOTSPOT_RX   - 4) = DESTROY_TXBUF_ID0;
		*(u16*)(MAC_MEM_BASE + MBUF_HOTSPOT_RX   - 2) = DESTROY_TXBUF_ID1;
		#endif

		// Data用FrameCtrl
		pWork->FrameCtrl = FC_DATA | B_FC_TODS;

		//Queue Open
		TxqOpen(TXQ_OPEN_TXQ0 | TXQ_OPEN_TXQ1 | TXQ_OPEN_TXQ2);
		break;
	}

	// Data用FrameCtrl
	if( pConfig->WepMode != WL_CMDLABEL_WEP_NO )
	{
		pWork->FrameCtrl |= B_FC_WEP;
	}
}

