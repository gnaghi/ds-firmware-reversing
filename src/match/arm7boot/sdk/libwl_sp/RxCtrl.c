/* nioufw: Marionea 2.60 source; InitRxCtrl without the final register resets (NIOUFW_WL_OLD). */
//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library 受信コントロール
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
//  09/19/2003  Seyama   データ,MP,MPACK,KeyData受信処理追加
//                       デフラグメント処理追加
//
//======================== END OF FILE DESCRIPTION =============================
#define	__RXCTRL_C_
#define	__INSYSROM__

#include "WlSys.h"
#include "TaskMan.h"

#include "WlLib.h"
#include "RxCtrl.h"
#include "MAC.h"
#include "CAM.h"
#include "MA.h"
#include "WlOpe.h"

#if	(DEBUG)
#include "DbgChar.h"
//#include "scmdif.h"
#include "scmd.h"
//#include "wlTest.h"
#endif


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                       Data Frame Functions
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxDataTask
// Description: データフレーム受信タスク			(RXDATA_TASK_ID)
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
void RxDataFrameTask(void)
{
	LPDEAUTH_FRAME	pDeAuth;
	WlMaDataInd*	pInd;
	LPRXFRM			pFrm;
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPHEAP_MAN		pHeapMan = &wlMan->HeapMan;
	WlCounter*		pCounter = &wlMan->Counter;
	u32	camAdrs,err;

	// バッファポインタの取得
	pInd = (WlMaDataInd*)GetHeapBufHeadAdrs(&pHeapMan->RxData);
	if( (u32)pInd == HEAPBUF_HEAD_NONE ) return;

	// Stateチェック
	if( pWork->STA != STA_CLASS3 )
	{
		ReleaseHeapBuf(&pHeapMan->RxData,pInd);
		return;
	}

	// フレームアドレス設定
	pFrm = (LPRXFRM)&pInd->frame;

	// カウンタ
	if( pFrm->Dot11Header.FrameCtrl.Bit.ToDS )
	{
		if( pFrm->Dot11Header.Adrs3[0] & 0x0001 )
		{
			pCounter->rx.multicast++;
		}
		else
		{
			pCounter->rx.unicast++;
		}
	}
	else
	{
		if( pFrm->Dot11Header.Adrs1[0] & 0x0001 )
		{
			pCounter->rx.multicast++;
		}
		else
		{
			pCounter->rx.unicast++;
		}
	}
//	if( pFrm->Dot11Header.FrameCtrl.Bit.WEP )
//	{
//		pCounter->rx.wep++;
//	}
	pCounter->rx.fragment += (GetFragCount(pFrm->MacHeader.Rx.Status)-1);

	err = 1;
	switch(pWork->Mode)
	{
	case	WL_CMDLABEL_MODE_PARENT:

		// To/From DSチェック
		if( pFrm->Dot11Header.FrameCtrl.Data & (B_FC_TODS | B_FC_FROMDS) != B_FC_TODS )
		{
			DbgPuts(("fc tods err\r"));
			break;	// エラー
		}

		// Find cam ?
		camAdrs = CAM_Search(pFrm->Dot11Header.Adrs2);
		if( (camAdrs == CAM_NOT_FOUND) || (CAM_GetStaState(camAdrs) != STA_CLASS3) )
		{
			if( CAM_GetStaState(camAdrs) == STA_CLASS2 )
			{
				pDeAuth = (LPDEAUTH_FRAME)MakeDisAssFrame(pFrm->Dot11Header.Adrs2,WL_CMDLABEL_RSN_RX_CLASS3_FROM_NONASS_STA);
			}
			else
			{
				pDeAuth = MakeDeAuthFrame(pFrm->Dot11Header.Adrs2,WL_CMDLABEL_RSN_RX_CLASS3_FROM_NONASS_STA);
			}
			if( (u32)pDeAuth != HEAPBUF_NOT_ENOUGH_MEMORY )
			{
				TxManCtrlFrame((LPTXFRM)pDeAuth); 
			}
			break;	// エラー
		}

		// パワーマネージメント設定
		CAM_SetPowerMgtMode(camAdrs, pFrm->Dot11Header.FrameCtrl.Bit.PowerMan);

		// 重複チェック
		if( pFrm->Dot11Header.SeqCtrl.Data == CAM_GetLastSeqCtrl(camAdrs) )
		{
			pCounter->rx.duplicateErr++;
			break;	// エラー
		}

		// PowerStateをActiveへ
		//CAM_SetAwake(camAdrs);

		// DA設定
		WSetMacAdrs1(pFrm->Dot11Header.Adrs1, pFrm->Dot11Header.Adrs3);

		// OK
		err = 0;
		break;

	case	WL_CMDLABEL_MODE_CHILD:
	case	WL_CMDLABEL_MODE_HOTSPOT:

		// To/From DSチェック
		if( pFrm->Dot11Header.FrameCtrl.Data & (B_FC_TODS | B_FC_FROMDS) != B_FC_TODS )
		{
			DbgPuts("fc tods err\r");
			break;	// エラー
		}

		// Power-Save
		if( pWork->PowerMgtMode != PWRMODE_ACT )
		{
			#if	(DEBUG)
			if( pWork->PowerState != (PWRSTS_ACT>>1) )
			{
//				DbgPrint("[RxData in Ps sts]");
			}
			#endif

			if( (pFrm->Dot11Header.FrameCtrl.Data & B_FC_MOREDATA) == 0 )
			{
				if( pFrm->Dot11Header.Adrs1[0] & 0x0001 )
				{
					// BC frame
					pWork->bExistTIM &= ~TIM_BC;
				}
				else
				{
					// UC frame
					#if(WL_NOTPS_VMAP1)
					if( pWork->Mode != WL_CMDLABEL_MODE_HOTSPOT )
					{
						pWork->bExistTIM &= ~TIM_UC;
					}
					#else
					{
						pWork->bExistTIM &= ~TIM_UC;
					}
					#endif
				}

				// No more active?
				if( (pWork->bExistTIM == TIM_FREE) &&
					(GetHeapBufCount(&pHeapMan->TxPri[QID_DATA]) == 0) &&
					(GetHeapBufCount(&pHeapMan->TxPri[QID_MANCTRL]) == 0) )	// 送信するフレームが無い？
				{
					#if	(DEBUG)
					if( DBG_TEST_OFF(TEST_WL_PS_6) )
					#endif
					{
						WSetPowerState(PWRSTS_PS);
					}
				}
			}
		}

		// Find cam ?
		camAdrs = pWork->APCamAdrs;

		// 重複チェック
		if( pFrm->Dot11Header.SeqCtrl.Data == CAM_GetLastSeqCtrl(camAdrs) )
		{
			pCounter->rx.duplicateErr++;
			break;	// エラー
		}

		// SA設定
		WSetMacAdrs1(pFrm->Dot11Header.Adrs2,pFrm->Dot11Header.Adrs3);

		// OK
		err = 0;
		break;
	}

	if( err == 0 )
	{
		// For Debug
		DbgWlPutchar(B_WL_DBG_MA,(WL_DBG_MA_DATA_IND));

		// CAMアドレス設定
		pFrm->FirmHeader.CamAdrs = camAdrs;

		#if	(DEBUG)
		{
			static u16 bkseq,bkcam;

			if( (bkseq == pFrm->Dot11Header.SeqCtrl.Data) && (bkcam == camAdrs) )
			{
				DbgPrint("Dup err[%04x:%04x=%u:%u]\r\n",bkseq,CAM_GetLastSeqCtrl(camAdrs),bkcam,camAdrs);
			}
			bkseq = pFrm->Dot11Header.SeqCtrl.Data;
			bkcam = camAdrs;
		}
		#endif

		// Set RSSI
		CAM_SetRSSI(camAdrs,LoadLow(&pFrm->MacHeader.Rx.rsv_RSSI));
		CAM_SetLastSeqCtrl(camAdrs,pFrm->Dot11Header.SeqCtrl.Data);

		// LifeTime更新
		CAM_UpdateLifeTime(camAdrs);

		// FirmHeader設定
		pFrm->FirmHeader.Length  = pFrm->MacHeader.Rx.MPDU - 24;

		// ヘッダ作成
		pInd->header.code    = WL_CMDCODE_MA_DATA_IND;
		pInd->header.length  = WL_CalcHeaderLength(pFrm->FirmHeader.Length + sizeof(WlRxFrame) - 4);

/*		{
			void DumpMemory(u8*,u32,u32);
			Print("[Rx]\r\n");
			DumpMemory((u8*)pInd,0x100,'W');
		}*/

		// MA-Data.Indicateの発行
		DbgSetDDO(DDO_WL_PS,DDO_WL_PS_MADATA_IND);
		SendMessageToWmDirect( &pHeapMan->RxData, pInd );
		DbgClrDDO(DDO_WL_PS,DDO_WL_PS_MADATA_IND);
	}
	else
	{
		// エラー
		ReleaseHeapBuf(&pHeapMan->RxData,pInd);
	}

	// More Data
	if( GetHeapBufCount(&pHeapMan->RxData) != 0 )
	{
		AddTask( TASK_NORMAL_PRIORITY, RXDATA_TASK_ID );
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxMpFrame
// Description: MPフレーム受信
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
//u16	mpTimeStamp,ackTimeStamp;
u32 RxMpFrame(LPRXFRM pFrm)
{
	LPWORK_PARAM	pWork = &wlMan->Work;
	LPRX_CTRL		pRxCtrl = &wlMan->RxCtrl;
	WlMaMpInd*	pInd;
	u32	cnt;
	u16	bitmap,out;

	// ステートチェック
	if( pWork->STA != STA_CLASS3 ) return 1;

	// Duplicate check (2.47)
	if( pRxCtrl->LastMpSeq == pFrm->Dot11Header.SeqCtrl.Data )
	{
		wlMan->Counter.rx.mpDuplicateErr++;
		return 1;
	}
	pRxCtrl->LastMpSeq = pFrm->Dot11Header.SeqCtrl.Data;

	// Check BSSID, SA
//	if(	((pFrm->MacHeader.Rx.Status & RXSTS_MATCHBSSID) == 0) ||
	if( (MatchMacAdrs(pFrm->Dot11Header.Adrs2,pWork->BSSID) == 0) ||
		(MatchMacAdrs(pFrm->Dot11Header.Adrs3,pWork->LinkAdrs) == 0 ) )
	{
		#if	(DEBUG)
		DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_RX_MISBSSID);
		DbgPrint("[RxBuf MP Bssid missmatch]\r\n");
		DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_RX_MISBSSID);
		DumpMemory((u8*)pFrm,0x40,'W');
		return 2;
		#else
		return 1;
		#endif
	}

	// Debug Signal
	DbgWlPutchar(B_WL_DBG_MP, (WL_DBG_RX_MP));
	DbgSetDDO(DDO_WL_TSF, DDO_WL_TSF_RXMP);

	// Polled check
	bitmap = 0x0001 << pWork->AID;
	if( (bitmap & ((WlRxMpFrame*)pFrm)->bitmap) == 0 )
	{
//		DbgPrint("[np(%04x)]\r\n",((WlRxMpFrame*)pFrm)->bitmap);
		DbgSetDDO(DDO_WL_MP,DDO_WL_MP_RX_NP);
		pRxCtrl->TxKeyReg = 0;
		DbgClrDDO(DDO_WL_MP,DDO_WL_MP_RX_NP);
	//return FALSE;
	}
	else
	{
		// Polled
		pRxCtrl->TxKeyReg = RXSTS_POLLED_MP;
	}

	// KEY送信レジスタ保存
	out = *(vu16*)MREG_KEYOUT_ADRS;
	if( (out & 0x8000) &&
		(((LPRXFRM_MAC)GetMacRxAdrs(out & 0x7FFF))->MacHeader.Tx.rsv_RetryCount != 0) )
	{
		pRxCtrl->TxKeyReg |= RXSTS_TX_KEY;
	}

	// LifeTime更新
	CAM_UpdateLifeTime(pWork->APCamAdrs);

	// Dataサイズ設定
	pFrm->FirmHeader.Length = pFrm->MacHeader.Rx.MPDU - 24 - 2 - 2;	// 24:Dot11Header, 2:TXOP, 2:Bitmap

	// RSSI設定(そのまま)
	// Rate設定(そのまま)
	// DAをBCにする
	// DA,SA(そのまま)
	// SeqNumber(そのまま)
	// TXOP(そのまま)
	// Bitmap(そのまま)
	// Data(そのまま)

	// MA-MP.indicateメッセージアドレス算出
	pInd = (WlMaMpInd*)CalcReqAdrsFromFrame(pFrm);

	// ヘッダ作成
	pInd->header.code    = WL_CMDCODE_MA_MP_IND;
	pInd->header.length  = WL_CalcHeaderLength(pFrm->FirmHeader.Length + sizeof(WlRxMpFrame) - 2);

	// Poll数計算
	bitmap = pInd->frame.bitmap;
	for( cnt = 0 ; bitmap != 0 ; bitmap >>=1 )
	{
		if( bitmap & 1 ) cnt++;
	}

	// Key送信ステータス
	pInd->frame.txKeySts  |= (pRxCtrl->TxKeyReg | ((*(vu16*)MREG_KEYOUT_ADRS & 0x8000) >> 4) | ((*(vu16*)MREG_KEYIN_ADRS & 0x8000) >> 3));

	// ACK受信時間計算
	pInd->frame.ackTimeStamp = pInd->frame.timeStamp + 
		((cnt * (pInd->frame.txop + 10) + (TIME_SIFS + TIME_PREAMBLE_SHORT + 32*TIME_BYTE_2M + 3 + 15)) >> 4);	// 3-MACのディレイ分, 15-切り捨て補正

//	DbgPrint("[Delt:%x]\r\n",(cnt * (pInd->frame.txop + 10) + (TIME_SIFS + TIME_PREAMBLE_SHORT + 32*TIME_BYTE_2M+3)));
//	DbgPrint("[MP=%04x:%04x]\r\n", pInd->frame.timeStamp, pInd->frame.ackTimeStamp);
//	mpTimeStamp  = pInd->frame.timeStamp;
//	ackTimeStamp = pInd->frame.ackTimeStamp;

	// 発行
	SendMessageToWmDirect( &wlMan->HeapMan.TmpBuf, pInd );

	DbgClrDDO(DDO_WL_TSF, DDO_WL_TSF_RXMP);

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxKeyData
// Description: KeyDataフレーム受信
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/19/2003  Seyama  Procedure created
// 10/16/2003  Seyama  NULLデータ時にデータをDMAコピーしていた
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void RxKeyDataFrame(LPRXFRM pFrm)
{
	LPTX_CTRL		pTxCtrl = &wlMan->TxCtrl;
	WlMpKey*		pMpKey  = &pTxCtrl->pMpEndInd->mpKey;
	WlMpKeyData*	pKeyData;
	u32	camAdrs,aid;
	u16	/*ksid,*/bitmap;
/*
	#ifndef	ONLY_WL
	#if	(DEBUG)
	{
		extern u16 PTstMaTxMode;
		if(PTstMaTxMode)
		{
			//---MAC RAM内部
			//重複パラメータのクリア
			*(vu16*)(MAC_REG_RBASE+0x5f76)= 0x000f;
			DbgPuts(("Rx KeyData\r"));
			MaTstCmd(); 
			return;
		}
	}
	#endif
	#endif
*/
	if( pTxCtrl->Mp.Busy == FALSE )
	{
		#if	(DEBUG)
		DbgSetDDO(DDO_WL_MAC, DDO_WL_MAC_NOT_MPSEQ);
		DbgPuts("Rx KeyData, but not MP sequence\r");
		DbgClrDDO(DDO_WL_MAC, DDO_WL_MAC_NOT_MPSEQ);
		DumpMemory((u8*)pFrm,0x40,'W');
		#endif
		return;
	}

	// Check BSSID, SA
	if( !MatchMacAdrs(pFrm->Dot11Header.Adrs1,wlMan->Work.BSSID)  )
	{
		DbgPuts("KeyData BSSID err\r");
		return;
	}

	// Debug Signal
	#if (DEBUG)
	if( wlMan->WlDbgLevel & B_WL_DBG_MP )
	{
		if( pFrm->Dot11Header.FrameCtrl.Data & B_FC_NULL )
		{
			DbgPutchar(WL_DBG_RX_MP_NULL);
		}
		else
		{
			DbgPutchar(WL_DBG_RX_MP_KEY);
		}
	}
	#endif

	// Length Check
	if( pFrm->MacHeader.Rx.MPDU - 24 > pMpKey->length - 8 )
	{
		DbgPuts("KeyData OverLength\r");
		return;
	}

	// 送信元のCAMアドレス取得
	camAdrs = CAM_Search(pFrm->Dot11Header.Adrs2);
	if( (camAdrs == CAM_NOT_FOUND) || (camAdrs == 0) )
	{
		return;
	}

	// CLASS3チェック
	if( CAM_GetStaState(camAdrs) != STA_CLASS3 )
	{
		LPDEAUTH_FRAME	pTxDeAuthFrm;
	
		DbgPuts("RxKey NotCL3 sta\r");

		// DeAuthの送信
		pTxDeAuthFrm = MakeDeAuthFrame(pFrm->Dot11Header.Adrs2,MAN_RSN_RX_CLASS3_FROM_NONASS_STA);
		if( (u32)pTxDeAuthFrm != HEAPBUF_NOT_ENOUGH_MEMORY )
		{
			TxManCtrlFrame((LPTXFRM)pTxDeAuthFrm);
		}
		return;
	}

	// パワーマネージメント設定
	CAM_SetPowerMgtMode(camAdrs, pFrm->Dot11Header.FrameCtrl.Bit.PowerMan);

	// LifeTime更新
	CAM_UpdateLifeTime(camAdrs);

	// 受信元AID取得
	aid = CAM_GetAID(camAdrs);

	// 重複チェック
	bitmap = 0x0001 << aid;
	if( bitmap & pTxCtrl->GetKeyMap )
	{
		DbgPrint("Rx KeyData dup err[GetedMap=%x:Rx=%x]\r\n",pTxCtrl->GetKeyMap,bitmap);
		return;
	}

	// 応答要求チェック
	if( (bitmap & pTxCtrl->SetKeyMap) == 0 )
	{
		DbgPrint("Rx KeyData not poll sta[%04x-%04x-%04x][SetMap=%x:Rx=%x]\r\n",pFrm->Dot11Header.Adrs2[0],pFrm->Dot11Header.Adrs2[1],pFrm->Dot11Header.Adrs2[2],pTxCtrl->SetKeyMap,bitmap);
		return;
	}

	// 取得Bitmap更新
	pTxCtrl->GetKeyMap |=  bitmap;
	pMpKey->bitmap     &= ~bitmap;

	// 格納先計算
	pKeyData = (WlMpKeyData*)pMpKey->data;
	for( bitmap >>= 1 ; bitmap != 0x0001 ; bitmap >>=1 )
	{
		if( bitmap & pTxCtrl->SetKeyMap )
		{
			pKeyData = (WlMpKeyData*)( (u32)pKeyData + (u32)pMpKey->length );
		}
	}

	#if	(DEBUG)
	if( pKeyData->aid != aid )
	{
//		DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_MP_AID_MISSMATCH);
		DbgPrint("KeyData Buf aid missmatch[%u:%u]\r\n",pKeyData->aid,aid);
//		DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_MP_AID_MISSMATCH);
		return;
	}
	#endif

	// データセット
	pKeyData->length = pFrm->MacHeader.Rx.MPDU - 24;
	WL_WriteByte(&pKeyData->rssi, LoadLow(&pFrm->MacHeader.Rx.rsv_RSSI));
	WL_WriteByte(&pKeyData->rate, LoadLow(&pFrm->MacHeader.Rx.Service_Rate));
//	pKeyData->aid    = aid;
//	DMA_Read( pKeyData->cdata, pMFrm->Body, pKeyData->length );
	#if	(DEBUG)
	if( (pKeyData->length + 6) > pMpKey->length )
	{
		DbgPuts(("Rx KeyData length err\r"));
		DbgPrint("[RxKey:%d MpKey:%d]\r\n", pKeyData->length, pMpKey->length );
		DbgPrint("[pKeyData:%08x Base:%08x Cnt:%u]\r\n", (u32)pKeyData, (u32)pMpKey->data, pMpKey->count);
	}
	else if( pKeyData->length == 1 )
	{
		DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_RXKEYLEN_ERR);
		DbgPrint("[RxKeyLen Err:1]\r\n");
		DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_RXKEYLEN_ERR);
	}
	else
	#endif

	if( pKeyData->length != 0 )
	{
		WLLIB_DmaCopy16((u32)pFrm->Body, (u32)pKeyData->cdata, pKeyData->length+1);
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxMpAckFrame
// Description: MP-ACKフレーム受信
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/19/2003  Seyama  Procedure created
// 10/28/2003  Seyama  MA-ACK.Indicationは必要！！。
// 03/02/2003  Seyama  削除
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 RxMpAckFrame(LPRXFRM pFrm)
{
	LPWORK_PARAM	pWork = &wlMan->Work;
	WlMaMpAckInd	*pInd;

	// ステートチェック
	if( wlMan->Work.STA != STA_CLASS3 ) return 1;

	// Check BSSID, SA
//	if(	((pFrm->MacHeader.Rx.Status & RXSTS_MATCHBSSID) == 0) ||
	if( (MatchMacAdrs(pFrm->Dot11Header.Adrs2,pWork->BSSID) == 0) ||
		(MatchMacAdrs(pFrm->Dot11Header.Adrs3,pWork->LinkAdrs) == 0 ) )
	{
//		DumpMemory((u8*)pFrm,0x80,'W');
		DbgPrint(("[mpack not for me]"));
		return 1;
	}

	DbgSetDDO(DDO_WL_TSF, DDO_WL_TSF_RXMPACK);

	// Dataサイズ設定
	pFrm->FirmHeader.Length = pFrm->MacHeader.Rx.MPDU - 24 - 2 - 2;	// 24:Dot11Header, 2:TXOP, 2:Bitmap

	// RSSI設定(そのまま)
	// Rate設定(そのまま)
	// DAをBCにする
	// DA,SA(そのまま)
	// SeqNumber(そのまま)
	// TXOP(そのまま)
	// Bitmap(そのまま)
	// Data(そのまま)

	// MA-MP.indicateメッセージアドレス算出
	pInd = (WlMaMpAckInd*)CalcReqAdrsFromFrame(pFrm);

	// ヘッダ作成
	pInd->header.code    = WL_CMDCODE_MA_MPACK_IND;
	pInd->header.length  = WL_CalcHeaderLength(sizeof(WlRxMpAckFrame));

	// Key送信ステータス
	pInd->ack.txKeySts  |= (wlMan->RxCtrl.TxKeyReg | ((*(vu16*)MREG_KEYOUT_ADRS & 0x8000) >> 4) | ((*(vu16*)MREG_KEYIN_ADRS & 0x8000) >> 3));

	/*
	{
		u32	delt;

		delt = pInd->ack.timeStamp - ackTimeStamp;
		if( (delt > 0) && (delt < 20) )
		{
			DbgSetDDO(DDO_WL_TSF, DDO_WL_TSF_OVRTSF);
			DbgPrint("[MPACK=%04x:%04x/%04x]%u\r\n", mpTimeStamp,ackTimeStamp,pInd->ack.timeStamp,delt);
			DbgClrDDO(DDO_WL_INT, DDO_WL_INT_TSF_ACKERR);
		}
	}
*/
/*	{
		void DumpMemory(u8*,u32,u32);
		DumpMemory((u8*)pInd,0x80,'W');
	}
*/
//	Print("[%04x]\r\n",pInd->ack.txKeySts);
	// 発行
	SendMessageToWmDirect( &wlMan->HeapMan.TmpBuf, pInd );

	// DEBUG
	DbgClrDDO(DDO_WL_TSF, DDO_WL_TSF_RXMPACK);

	return 0;
}



//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                    Management Frame Functions
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxBeaconFrame
// Description: Beacon frame の受信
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
void RxBeaconFrame(LPBEACON_FRAME pFrm)
{
	LPBEACON_BODY			pBeacon;
	LPWORK_PARAM			pWork = &wlMan->Work;
	LPMLME_MAN				pMLME = &wlMan->MLME;
	LPCONFIG_PARAM			pConfig = &wlMan->Config;
	LPHEAP_MAN				pHeapMan = &wlMan->HeapMan;
	ELEMENT_CHECKER			elementCheck;
	u32		n,n1,n2,ofst,bit,bp;
	u32		BodyLen,cam_adrs;
	u64		lltsf;//,lltsf_l,lltsf_h;
	u16		t1[4],t2[4];
	u16*	ptsf;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_BEACON,(WL_DBG_RX_BEACON));

	// カウンタ
	wlMan->Counter.rx.beacon++;

	// Find cam ?
	cam_adrs = CAM_SearchAdd(pFrm->Dot11Header.SA);
	pFrm->FirmHeader.CamAdrs = cam_adrs;
	if( cam_adrs == CAM_NOT_FOUND ) return;

	// Set RSSI
	CAM_SetRSSI(cam_adrs,pFrm->MacHeader.Rx.rsv_RSSI);

	pBeacon  = &pFrm->Body;
	BodyLen  = pFrm->FirmHeader.Length;

	// Check Length
	if( BodyLen <=  8+2+2 )	// 8:TimeStamp, 2:BeaconInterval, 2:Capability
	{
		#if	(DEBUG)
		DbgPrint("RxBcnLen err(%x)\r\n",BodyLen);
		DumpMemory((u8*)pFrm,0x40,'W');
		#endif
		return;
	}

	//-------------------
	// Check Elements
	//-------------------
	// SSID と DS は無くてもよい
	MI_CpuClear32( &elementCheck, sizeof(elementCheck) );
	elementCheck.pElement   = pBeacon->Buf;
	elementCheck.bodyLength = BodyLen - (8+2+2);
	elementCheck.matchFlag  = B_MATCH_CHANNEL;
	if( pWork->SSIDLength == 0 )
	{
		elementCheck.matchFlag |= B_MATCH_SSID;
	}
	elementCheck.foundFlag  = B_FOUND_BSSID | B_FOUND_CAPA;
	elementCheck.rxStatus   = pFrm->MacHeader.Rx.Status;
	elementCheck.capability = pBeacon->CapaInfo.Data;
	ElementChecker(&elementCheck);
//	DbgPrint("[BcnMatch:%x/%x]",elementCheck.matchFlag,elementCheck.foundFlag);

	DbgWlPrint(B_WL_DBG_MLME,"[BcnMatch:%x/%x]",elementCheck.matchFlag,elementCheck.foundFlag);

	// CFがあればNAVを設定する
	if( (elementCheck.pCFP != NULL) && (pFrm->Dot11Header.Duration & 0x8000) )
	{
		*(vu16*)MREG_NAV = (u16)WL_ReadByte(&elementCheck.pCFP->CFPDurRemain.u8[0]) + ((u16)WL_ReadByte(&elementCheck.pCFP->CFPDurRemain.u8[1]) << 8);
	}

	// Passive SCAN.Request?
	if( (pMLME->State == MLME_STATE_SCAN_ING) && (pMLME->pReq.Scan->scanType == WL_CMDLABEL_SCAN_PASSIVE) )
	{
		DbgWlPrint(B_WL_DBG_MLME,"[SBcnMatch:%x]",elementCheck.matchFlag);
		// BSSID,SSIDが一致？
		if( (elementCheck.matchFlag & (B_MATCH_SSID|B_MATCH_BSSID)) == (B_MATCH_SSID|B_MATCH_BSSID) )
		{
			// Add Found ESS/BSS
//			DbgPrint("goto RxProbeResFrame\r\n");
			RxProbeResFrame((LPPRBRES_FRAME)pFrm,&elementCheck);
		}
	}

	// BSSIDマッチを受信？
	else if( elementCheck.matchFlag & B_MATCH_BSSID )
	{
		// SSIDマッチを受信(SSIDが無い場合はOK)
		if( ((elementCheck.foundFlag & B_FOUND_SSID) == 0 ) || 
			((elementCheck.foundFlag & B_FOUND_SSID) && (elementCheck.matchFlag & B_MATCH_SSID)) )
		{
			DbgSetDDO(DDO_WL_LSTN_INT,DDO_WL_LSTN_INT_RX_MYBEACON);

			// Join-Request中？
			if( pMLME->State == MLME_STATE_JOIN_ING )
			{
				// Clear Join Time Out
				ClearTimeOut();

				// For Debug
				DbgWlPrint(B_WL_DBG_MLME,"[JoinMatch:%x]",elementCheck.matchFlag);

				// Capability Infomationがエラー?
				if( (elementCheck.matchFlag & (B_MATCH_CAPA_ESS|B_MATCH_CAPA_WEP)) != (B_MATCH_CAPA_ESS|B_MATCH_CAPA_WEP) )
				{
					pMLME->Work.Join.Result = WL_CMDRES_FAILURE;
					pMLME->Work.Join.Status = WL_CMDLABEL_STS_NOT_SUPPORT_CAPABILITY;
					DbgWlPrint(B_WL_DBG_MLME,"[Join:CAPA_ERR]");
				}
				// RateSetがエラー?
				else if( (elementCheck.matchFlag & B_MATCH_RATESET) == 0 )
				{
					pMLME->Work.Join.Result = WL_CMDRES_FAILURE;
					pMLME->Work.Join.Status = WL_CMDLABEL_STS_INVALID_BASICRATESET;
					DbgWlPrint(B_WL_DBG_MLME,"[Join:BRS_ERR]");
				}
				// BeaconPeriodが大きい？
				else if( pFrm->Body.BeaconInterval > MAX_BEACON_PERIOD )
				{
					pMLME->Work.Join.Result = WL_CMDRES_FAILURE;
					pMLME->Work.Join.Status = WL_CMDLABEL_STS_UNSPECIFIED;
					DbgWlPrint(B_WL_DBG_MLME,"[Join:BCN_ERR]");
				}

				// Join OK
				else
				{
					pMLME->Work.Join.Result = WL_CMDRES_SUCCESS;
					//pMLME->Work.Join.Status = WL_CMDLABEL_STS_SUCCESS;

					// Channelがエラー
					if( (elementCheck.foundFlag & B_FOUND_CHANNEL) &&
						!(elementCheck.matchFlag & B_MATCH_CHANNEL) )
					{
						// チャンネル変更
						DbgPrint("[JoinChErr:%u->%u]\r\n",pWork->CurrChannel,elementCheck.channel);
						WSetChannel(elementCheck.channel,FALSE);
					}

					// Set Support RateSet
					CAM_SetSupRate(cam_adrs,elementCheck.rateSet.Support);

					// 同期処理
					if( pWork->Mode == WL_CMDLABEL_MODE_CHILD )
					{
						if( elementCheck.pGMIF != NULL )
						{
							// Active Zone Timeの設定
							u32 actZone = (u32)WL_ReadByte(&elementCheck.pGMIF->ActZone[0]) + ((u32)WL_ReadByte(&elementCheck.pGMIF->ActZone[1]) << 8);
							WSetActiveZoneTime( actZone, TRUE );

							// V_TSFの設定
							*(u16*)V_TSF = (u16)WL_ReadByte(&elementCheck.pGMIF->VTSF[0]) + ((u16)WL_ReadByte(&elementCheck.pGMIF->VTSF[1]) << 8);
						}
						else
						{
							WSetActiveZoneTime(0xFFFF,TRUE);
							*(u16*)V_TSF = 0;
						}
					}

					// DTIM 設定
					WSetDTIMPeriod(WL_ReadByte(&elementCheck.pTIM->DTIMPeriod));
					pWork->DTIMCount = WL_ReadByte(&elementCheck.pTIM->DTIMCount);

					// Beacon Period 設定
					WSetBeaconPeriod(pFrm->Body.BeaconInterval);

					// フラグ設定
					pWork->bSynchro   = 1;
					pWork->bFirstTbtt = 1;

					// 最初のTBTT時までSleepになってしまう問題の対策
					if( pWork->Mode == WL_CMDLABEL_MODE_CHILD )
					{
						*(vu16*)MREG_MP_POWER_SEQ = 3;
					}
					*(vu16*)MREG_WAKEUP_CTRL |= WAKEUP_CTRL_WAKEUP_TBTT;
				}

				// MLME-Join.Confirmの発行
				WSetMacAdrs1(pMLME->pCfm.Join->peerMacAdrs,pFrm->Dot11Header.SA);

				// Set State
				pMLME->State = MLME_STATE_JOIN_FIN;

				// Execute TASK
				AddTask(TASK_NORMAL_PRIORITY,MLME_JOIN_TASK_ID);
			}

			// 各モードの動作
			switch(pWork->Mode)
			{
//			case	WL_CMDLABEL_MODE_PARENT :
//				break;

			case	WL_CMDLABEL_MODE_CHILD :
				// GameInfoのコピー
				if( elementCheck.pGMIF != NULL )
				{
					// Active Zone Timeの設定
					WSetActiveZoneTime( (u16)WL_ReadByte(&elementCheck.pGMIF->ActZone[0]) + ((u16)WL_ReadByte(&elementCheck.pGMIF->ActZone[1]) << 8) , FALSE);

					// V_TSFの設定
					*(u16*)V_TSF = (u16)WL_ReadByte(&elementCheck.pGMIF->VTSF[0]) + ((u16)WL_ReadByte(&elementCheck.pGMIF->VTSF[1]) << 8);

					// GameInfo Length
					pWork->GameInfoLength = WL_ReadByte(&elementCheck.pGMIF->Length) - 3-1-4;	// 3:OUI, 1:SubType, 4:ActZone+V_TSF

					if( pWork->GameInfoLength != 0 )
					{
						if( (u32)elementCheck.pGMIF & 1 )
						{
							WLLIB_DmaCopy16((u32)&elementCheck.pGMIF->VTSF[1], (u32)pWork->GameInfoAdrs, pWork->GameInfoLength+2);
							pWork->GameInfoAlign = 1;
						}
						else
						{
							WLLIB_DmaCopy16((u32)elementCheck.pGMIF->GameInfo, (u32)pWork->GameInfoAdrs, pWork->GameInfoLength+1);
							pWork->GameInfoAlign = 0;
						}
					}
				}
				// breakしないでさらに処理

			case	WL_CMDLABEL_MODE_HOTSPOT :

				// Beacon Lost Counterをクリア
				pWork->BeaconLostCnt = 0;

				// LifeTime更新
				CAM_UpdateLifeTime(cam_adrs);

				// Next TBTT設定
				lltsf  = *(u64*)pFrm->Body.TimeStamp;
				bp     = (u32)pWork->BeaconPeriod * 1024;
				lltsf /= bp;
				lltsf++;
				lltsf *= bp;
				ptsf   = (u16*)&lltsf;
				// 現在のTSFより小さくなる場合は設定しない必要あり?
				*(vu16*)MREG_NEXT_TBTT_TSF3 = ptsf[3];
				*(vu16*)MREG_NEXT_TBTT_TSF2 = ptsf[2];
				*(vu16*)MREG_NEXT_TBTT_TSF1 = ptsf[1];
				*(vu16*)MREG_NEXT_TBTT_TSF0 = ptsf[0] | 0x0001;

				// 最初のActiveZone設定は、TBTTからの経過時間をTSFから計算する必要あり
				if( (pWork->Mode == WL_CMDLABEL_MODE_CHILD) && (pWork->bFirstTbtt) )
				{
					// 直前のTBTT時間計算
					lltsf -= (u64)bp;

					// 現在のTSF取得(時間が関係する部分のため全割り込み禁止)
					n = OS_DisableInterrupts();
					t1[0]  = *(vu16*)MREG_TSF0;
					t1[1]  = *(vu16*)MREG_TSF1;
					t1[2]  = *(vu16*)MREG_TSF2;
					t1[3]  = *(vu16*)MREG_TSF3;
					t2[0]  = *(vu16*)MREG_TSF0;
					t2[1]  = *(vu16*)MREG_TSF1;
					t2[2]  = *(vu16*)MREG_TSF2;
					t2[3]  = *(vu16*)MREG_TSF3;
					OS_RestoreInterrupts(n);

					if( t1[0] < t2[0] )
					{
						n = (u32)((*(u64*)t1 - lltsf) / 1024);
					}
					else
					{
						n = (u32)((*(u64*)t2 - lltsf) / 1024);
					}
					if( n < pConfig->ActiveZone )
					{
						*(vu16*)MREG_ACTZONE = pConfig->ActiveZone - n;
					}
					else
					{
						*(vu16*)MREG_ACTZONE = 0;
						#if	(DEBUG)
						if( (*(vu16*)MREG_TXQ_MAP & 0x0D) != 0 )
						{
							DbgPrint("ActSet0:MREG_TXQ Close err(%x)\r\n",*(vu16*)MREG_TXQ_MAP & 0x0D);
						}
						#endif
					}
				}

				// Power-Save Mode
				if( (pWork->STA == STA_CLASS3) && (elementCheck.pTIM != NULL) && (pWork->PowerMgtMode == WL_CMDLABEL_PMG_PS) )
				{
					// Debug signal
		//			DbgWlPutchar(B_WL_DBG_BEACON,(CHR_WBEACON_RX_TIM));
					u16	dtimCnt = WL_ReadByte(&elementCheck.pTIM->DTIMCount);

					if( pWork->DTIMCount != dtimCnt )
					{
						DbgPrint("Diff TIMCnt:%u/%u\r\n",pWork->DTIMCount,dtimCnt);

						pWork->DTIMCount = dtimCnt;
					}

					// Check TIM
					pWork->bExistTIM = TIM_FREE;

					// DTIM のビーコン？
					if( dtimCnt == 0 )
					{
						if( WL_ReadByte(&elementCheck.pTIM->BitmapCtrl) & 0x01 )
						{
							// BCのフレームがある
							pWork->bExistTIM |= TIM_BC;
						}
					}

					// Check My UC
					// AID範囲計算
					n  = WL_ReadByte(&elementCheck.pTIM->BitmapCtrl) & 0x00FEUL;		// *2
					n1 = n*8;
					n2 = (n + WL_ReadByte(&elementCheck.pTIM->Length) - 3)*8;
					if( (n1 <= pWork->AID) && (pWork->AID <= n2) )
					{
						// AID位置計算
						ofst = pWork->AID - n1;
						bit  = ofst & 0x07;
						ofst = ofst / 8;

						if( WL_ReadByte(&elementCheck.pTIM->VitrualBitmap[ofst]) & (0x01 << bit) )
						{
							// 自局宛フレームがある
							pWork->bExistTIM |= TIM_UC;

							// PS-Pollを送信
							TxPsPollFrame();
	//						pTxFrm = MakePsPollFrame(pWork->AID);
	//						if((u32)pTxFrm != HEAPBUF_NOT_ENOUGH_MEMORY )
	//						{
	//							TxPsPollFrame((LPTXFRM)pTxFrm);
	//						}
						}
					}

					// Power Mode
					if( (pHeapMan->TxPri[QID_DATA   ].Count == 0) && 
						(pHeapMan->TxPri[QID_MANCTRL].Count == 0) && 
						(pWork->bExistTIM == TIM_FREE) )
					{
						#if	(DEBUG)
						if( DBG_TEST_OFF(TEST_WL_PS_6) )
						#endif
						{
							// Set Doze
							WSetPowerState(PWRSTS_PS);
						}
					}
				}
			}

			// MLME-BeaconRecv.indの発行
			if( pConfig->BcnTxRxIndMsg )
			{
				MLME_IssueBeaconRecvIndication(pFrm);
			}

			DbgClrDDO(DDO_WL_LSTN_INT,DDO_WL_LSTN_INT_RX_MYBEACON);
		}
	}

	// Update AP Lists
	if( elementCheck.pSSID != NULL )
	{
		UpdateApList( elementCheck.channel, pFrm, elementCheck.pSSID );
	}
	#if	(DEBUG)
	else
	{
//		extern u32	bk_bnry;
//		DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_NULL_SSID);
//		DbgPrint("Null SSID[%04x %04x %04x]\r\n",SwapEndianWord(pFrm->Dot11Header.SA[0]),SwapEndianWord(pFrm->Dot11Header.SA[1]),SwapEndianWord(pFrm->Dot11Header.SA[2]));
//		DumpMemory((u8*)pFrm,0x80,'W');
//		DumpMemory((u8*)GetMacRxAdrs(bk_bnry), 0x80, 'W');
//		DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_NULL_SSID);
	}
	#endif
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxDisAssFrame
// Description: Dis-Association Frameの受信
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
static void RxDisAssFrame(LPDISASS_FRAME pFrm)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPDEAUTH_FRAME	pDeAuth;
	u32	st,cam_adrs;
	// Set Pointer and length

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_DISASS));

	cam_adrs = pFrm->FirmHeader.CamAdrs;
	// Check Operation Mode
	switch(pWork->Mode)
	{
	case	WL_CMDLABEL_MODE_PARENT:

		// Check Station State
		st = CAM_GetStaState(cam_adrs);
		if( st == STA_CLASS3 )
		{
			// Set State
			CAM_SetStaState(cam_adrs,STA_CLASS2);

			// MLME-DisAssociate.Indication の発行
			MLME_IssueDisAssIndication(pFrm->Dot11Header.SA,pFrm->Body.ReasonCode);

			// 送信フレームの削除
			DeleteTxFrames(cam_adrs);
		}
		else
		{
			if( st == STA_CLASS2 )
			{
				pDeAuth = (LPDEAUTH_FRAME)MakeDisAssFrame(pFrm->Dot11Header.SA,WL_CMDLABEL_RSN_RX_CLASS3_FROM_NONASS_STA);
			}
			else
			{
				pDeAuth = MakeDeAuthFrame(pFrm->Dot11Header.SA,WL_CMDLABEL_RSN_RX_CLASS3_FROM_NONASS_STA);
			}
			if( (u32)pDeAuth != HEAPBUF_NOT_ENOUGH_MEMORY )
			{
				TxManCtrlFrame((LPTXFRM)pDeAuth); 
			}
		}
		break;

	case	WL_CMDLABEL_MODE_CHILD:
	case	WL_CMDLABEL_MODE_HOTSPOT:

		// Check Station State
		if( (pWork->STA == STA_CLASS3) &&
			(MatchMacAdrs(pFrm->Dot11Header.SA,pWork->LinkAdrs)) )
		{
			// Set State
			WSetStaState(STA_CLASS2);

			// Clear AIDs
			WClearAids();

			// MLME-DisAssociate.Indication の発行
			MLME_IssueDisAssIndication(pFrm->Dot11Header.SA,pFrm->Body.ReasonCode);
		}
		break;
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxAssReqFrame
// Description: Association Request Frame の受信
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
// 11/17/2003  Seyama  Fix DeAuth Tx Pointer err.
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
/* nioufw: Marionea 2.47 form */
static void RxAssReqFrame(LPASSREQ_FRAME pFrm)
{
	LPCONFIG_PARAM	pConfig = &wlMan->Config;
	LPASSREQ_BODY	pAssReq;
	LPDEAUTH_FRAME	pTxDeAuthFrm;
	LPASSRES_FRAME	pTxFrm;
	u32				bodyLen;
	u16				stsCode,aid,cam_adrs;
	ELEMENT_CHECKER	elementCheck;

	// Set Pointer and length
	bodyLen = pFrm->FirmHeader.Length;
	pAssReq = &(pFrm->Body);
	aid     = 0;

	// Check Length
	if( bodyLen <= 2+2 )
	{
		#if	(DEBUG)
		DbgPrint("RxAssReqLen err(%x)\r\n",bodyLen);
		DumpMemory((u8*)pFrm,0x40,'W');
		#endif
		return;
	}

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_ASSREQ));

	// Check Operation Mode
	// (only WL_CMDLABEL_MODE_PARENT)
	if( wlMan->Work.Mode != WL_CMDLABEL_MODE_PARENT )
	{
		DbgPrint("RxErr AssReq(Mode:%u)\r\n",wlMan->Work.Mode);
		return;
	}

	// cam
	cam_adrs = pFrm->FirmHeader.CamAdrs;
	do
	{
		// Check Station State
		if( (cam_adrs == 0) ||
			(CAM_GetStaState(cam_adrs) < STA_CLASS2) )
		{
			// Tx Deauthication Frame
			pTxDeAuthFrm = MakeDeAuthFrame( pFrm->Dot11Header.SA,WL_CMDLABEL_RSN_RX_CLASS2_FROM_NONAUTH_STA);
			if( (u32)pTxDeAuthFrm != HEAPBUF_NOT_ENOUGH_MEMORY )
			{
				TxManCtrlFrame((LPTXFRM)pTxDeAuthFrm);
			}
			return;
		}

		// Set STATE
		if( CAM_GetStaState(cam_adrs) == STA_CLASS3 )
		{
			// CLASS2にDown
			CAM_SetStaState(cam_adrs, STA_CLASS2);

			// MLME-DisAssociate.Indicateの発行
			MLME_IssueDisAssIndication(pFrm->Dot11Header.SA,MAN_STS_UNSPECIFIED);
		}

		//-------------------
		// Check Elements
		//-------------------
		MI_CpuClear32( &elementCheck, sizeof(elementCheck) );
		elementCheck.pElement   = pAssReq->Buf;
		elementCheck.bodyLength = bodyLen - (2+2);
		ElementChecker(&elementCheck);

		// Check Capability information
		if( (pAssReq->CapaInfo.Data & BM_CAPA_NG_MASK_AP) ||
			(pAssReq->CapaInfo.Bit.ESS == 0) ||
			((pConfig->WepMode == WL_CMDLABEL_WEP_NO) && (pAssReq->CapaInfo.Bit.Privacy == 1)) ||
			((pConfig->WepMode != WL_CMDLABEL_WEP_NO) && (pAssReq->CapaInfo.Bit.Privacy == 0)) ||
			((pConfig->PreambleType == WL_CMDLABEL_PREAMBLE_SHORT) && (pAssReq->CapaInfo.Bit.ShortPreamble == 0))
			)
		{
			// Error (10) = "Cannot support all requested capabilities in
			//				 the Capability Information field."
			stsCode = MAN_STS_NOT_SUPPORT_CAPABILITY;
			break;
		}
		// Set Capability
		CAM_SetCapaInfo(cam_adrs,pAssReq->CapaInfo.Data);

		// Check SSID
		if( (elementCheck.matchFlag & B_MATCH_SSID) == 0 )
		{
			// Error (?)
			stsCode = MAN_STS_UNSPECIFIED;
			break;
		}

		// Check SupportRateSet
		if( (elementCheck.matchFlag & B_MATCH_RATESET) == 0 )
		{
			// Error (18) = "Association denied due to requesting station
			//				 not supporting all of the data rates in the
			//				 BSSBasicRateSet parameter."
			stsCode = MAN_STS_INVALID_BASICRATESET;
			break;
		}

		// Set Support RateSet
		CAM_SetSupRate(cam_adrs,elementCheck.rateSet.Support);

		// SUCCESS
		stsCode = MAN_STS_SUCCESSFUL;
	} while(FALSE);

	// Tx Association Response
	// 正常送信後にMLME-Associate.Indicateを発行する
	pTxFrm = MakeAssResFrame( cam_adrs, stsCode, elementCheck.pSSID );
	if( (u32)pTxFrm != HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		TxManCtrlFrame((LPTXFRM)pTxFrm);
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxAssResFrame
// Description: Rx Association Response Frame の受信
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
static void RxAssResFrame(LPASSRES_FRAME pFrm)
{
	LPWORK_PARAM		pWork   = &wlMan->Work;
	LPMLME_MAN			pMLME = &wlMan->MLME;
	LPASSRES_BODY		pAssRes;
	u32					bodyLen;

	// Set Pointer and length
	bodyLen  = pFrm->FirmHeader.Length;
	pAssRes  = &pFrm->Body;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_ASSRES));

	// Check State
	// only WL_CMDLABEL_MODE_CHILD
	if( (pWork->Mode != WL_CMDLABEL_MODE_CHILD) &&
		(pWork->Mode != WL_CMDLABEL_MODE_HOTSPOT) )
	{
		DbgPrint("RxErr AssRes(Mode:%u)\r\n",wlMan->Work.Mode);
		return;
	}

	if( pMLME->State == MLME_STATE_ASS_ING )
	{
		if( MatchMacAdrs(pMLME->pReq.Ass->peerMacAdrs,pFrm->Dot11Header.SA) )
		{
			// Clear TimeOut
			ClearTimeOut();

			// Check Status Code
			if( pAssRes->StatusCode == MAN_STS_SUCCESSFUL )
			{
				// Save my AID
				WSetAids(pAssRes->AID & 0x0FFF);

				// PS-Poll作成
				MakePsPollFrame(pWork->AID);

				// Save AP MacAdrs
				WSetMacAdrs1(pWork->LinkAdrs,pFrm->Dot11Header.SA);

				// Set AP cam adrs
				pWork->APCamAdrs = CAM_Search(pFrm->Dot11Header.SA);
				CAM_SetStaState(pWork->APCamAdrs,STA_CLASS3);
				#if	(DEBUG)
				if( pWork->APCamAdrs == CAM_NOT_FOUND )
				{
					DbgPuts("Cam error ass\r");
				}
				#endif
			}

			// Confirm Result格納
			if( pAssRes->StatusCode == WL_CMDRES_SUCCESS )
			{
				pMLME->pCfm.Ass->resultCode = WL_CMDRES_SUCCESS;
				pMLME->pCfm.Ass->statusCode = WL_CMDRES_SUCCESS;
				// Set State
				WSetStaState(STA_CLASS3);
			}
			else
			{
				pMLME->pCfm.Ass->resultCode = WL_CMDRES_FAILURE;
				pMLME->pCfm.Ass->statusCode = pAssRes->StatusCode;
			}
			pMLME->pCfm.Ass->aid        = pWork->AID;

			// MLME-Associate.Confirmの発行
			pMLME->State = MLME_STATE_ASS_FIN;
			AddTask(TASK_NORMAL_PRIORITY,MLME_ASS_TASK_ID);
		}
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxReAssReqFrame
// Description: Re-Association Request Frame の受信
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
static void RxReAssReqFrame(LPREASSREQ_FRAME pFrm)
{
	LPWL_MAN	pWlMan = (LPWL_MAN)&wlMan->TaskMan;
	LPREASSREQ_BODY			pReAssReq;
	LPDEAUTH_FRAME			pTxDeAuthFrm;
	LPREASSRES_FRAME		pTxFrm;
	u32						bodyLen;
	u16						stsCode,aid,cam_adrs;
	ELEMENT_CHECKER	elementCheck;

	// Set Pointer and length
	bodyLen    = pFrm->FirmHeader.Length;
	pReAssReq  = &pFrm->Body;
	aid        = 0;

	// Check Length
	if( bodyLen <= 2+2+6 )		// 2:Capability, 2:ListenInterval, 6:CurrAPMac
	{
		#if	(DEBUG)
		DbgPrint("RxReAssReqLen err(%x)\r\n",bodyLen);
		DumpMemory((u8*)pFrm,0x40,'W');
		#endif
		return;
	}

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_REASSREQ));

	// Check Operation Mode
	// (only WL_CMDLABEL_MODE_PARENT)
	if( pWlMan->Work.Mode != WL_CMDLABEL_MODE_PARENT )
	{
		DbgPrint("RxErr ReAssReq(Mode:%u)\r\n",wlMan->Work.Mode);
		return;
	}

	// 送信中？

	// cam
	cam_adrs = pFrm->FirmHeader.CamAdrs;
	do
	{
		// Check Station State
		if( CAM_GetStaState(cam_adrs) < STA_CLASS2 )
		{
			// Tx Deauthication Frame
			pTxDeAuthFrm = MakeDeAuthFrame( pFrm->Dot11Header.SA,MAN_RSN_RX_CLASS2_FROM_NONAUTH_STA);
			if( (u32)pTxDeAuthFrm != HEAPBUF_NOT_ENOUGH_MEMORY )
			{
				TxManCtrlFrame((LPTXFRM)pTxDeAuthFrm);
			}
			return;
		}

		// Set STATE
		if( CAM_GetStaState(cam_adrs) == STA_CLASS3 )
		{
			// CLASS2にDown
			CAM_SetStaState(cam_adrs, STA_CLASS2);

			// MLME-DisAssociate.Indicateの発行
			MLME_IssueDisAssIndication(pFrm->Dot11Header.SA,MAN_STS_UNSPECIFIED);
		}
		/// CLASS3じゃないのにAIDがあるときは、AssRes送信中のため何もしない

		//-------------------
		// Check Elements
		//-------------------
		MI_CpuClear32( &elementCheck, sizeof(elementCheck) );
		elementCheck.pElement   = pReAssReq->Buf;
		elementCheck.bodyLength = bodyLen - (2+2+6);
		// SSIDは無くてもよい
		elementCheck.foundFlag  = B_FOUND_BCSSID;
		ElementChecker(&elementCheck);

		// Check Capability information
		if( (pReAssReq->CapaInfo.Data & BM_CAPA_NG_MASK_AP) ||
			((pWlMan->Config.WepMode == WL_CMDLABEL_WEP_NO) && (pReAssReq->CapaInfo.Bit.Privacy == 1)) ||
			((pWlMan->Config.WepMode != WL_CMDLABEL_WEP_NO) && (pReAssReq->CapaInfo.Bit.Privacy == 0)) )
		{
			// Error (10) = "Cannot support all requested capabilities in
			//				 the Capability Information field."
			stsCode = MAN_STS_NOT_SUPPORT_CAPABILITY;
			break;
		}
		// Set Capability
		CAM_SetCapaInfo(cam_adrs,pReAssReq->CapaInfo.Data);

		// Check SSID
		if( (elementCheck.matchFlag & B_MATCH_SSID) == 0 )
		{
			// Error (?)
			stsCode = MAN_STS_UNSPECIFIED;
			break;
		}

		// Check SupportRateSet
		if( (elementCheck.matchFlag & B_MATCH_RATESET) == 0 )
		{
			// Error (18) = "Association denied due to requesting station
			//				 not supporting all of the data rates in the
			//				 BSSBasicRateSet parameter."
			stsCode = MAN_STS_INVALID_BASICRATESET;
			break;
		}


		// Set Support RateSet
		CAM_SetSupRate(cam_adrs,elementCheck.rateSet.Support);

		// SUCCESS
		stsCode = MAN_STS_SUCCESSFUL;

	} while(FALSE);

	// Tx ReAssociation Response
	pTxFrm = MakeReAssResFrame( cam_adrs, stsCode, elementCheck.pSSID );
	if( (u32)pTxFrm != HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		TxManCtrlFrame((LPTXFRM)pTxFrm);
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxReAssResFrame
// Description: ReAssociation Response Frame の受信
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
static void RxReAssResFrame(LPREASSRES_FRAME pFrm)
{
	LPWORK_PARAM		pWork   = &wlMan->Work;
	LPMLME_MAN			pMLME = &wlMan->MLME;
	LPREASSRES_BODY		pReAssRes;
	u32					bodyLen;

	// Set Pointer and length
	bodyLen   = pFrm->FirmHeader.Length;
	pReAssRes = &pFrm->Body;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_REASSRES));

	// Check State
	// only WL_CMDLABEL_MODE_CHILD
	if( (pWork->Mode != WL_CMDLABEL_MODE_CHILD) &&
		(pWork->Mode != WL_CMDLABEL_MODE_HOTSPOT) )
	{
		DbgPrint("RxErr AssRes(Mode:%u)\r\n",pWork->Mode);
		return;
	}

	if( pMLME->State == MLME_STATE_REASS_ING )
	{
		if( MatchMacAdrs(pMLME->pReq.ReAss->newApMacAdrs, pFrm->Dot11Header.SA) )
		{
			// Clear TimeOut
			ClearTimeOut();

			// Check Status Code
			if( pReAssRes->StatusCode == MAN_STS_SUCCESSFUL )
			{
				// Save my AID
				WSetAids(pReAssRes->AID & 0x0FFF);

				// PS-Poll作成
				MakePsPollFrame(pWork->AID);

				// Save AP MacAdrs
				WSetMacAdrs1(pWork->LinkAdrs,pFrm->Dot11Header.SA);

				// Set AP cam adrs
				pWork->APCamAdrs = CAM_Search(pFrm->Dot11Header.SA);

				// Set AP State
				CAM_SetStaState(pWork->APCamAdrs,STA_CLASS3);

				// Set State
				WSetStaState(STA_CLASS3);
			}

			// Confirm Result格納
			if( pReAssRes->StatusCode == WL_CMDRES_SUCCESS )
			{
				pMLME->pCfm.ReAss->resultCode = WL_CMDRES_SUCCESS;
				pMLME->pCfm.ReAss->statusCode = WL_CMDRES_SUCCESS;
				// Set State
				WSetStaState(STA_CLASS3);
			}
			else
			{
				pMLME->pCfm.ReAss->resultCode = WL_CMDRES_FAILURE;
				pMLME->pCfm.ReAss->statusCode = pReAssRes->StatusCode;
			}
			pMLME->pCfm.ReAss->aid            = pWork->AID;

			// MLME-ReAssociate.Confirmの発行
			pMLME->State = MLME_STATE_REASS_FIN;
			AddTask(TASK_NORMAL_PRIORITY,MLME_REASS_TASK_ID);
		}
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxProbeReqFrame
// Description: Probe Request Frameの受信
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
// 10/09/2003  Seyama  SupportRateSetのチェック削除
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
/* nioufw: Marionea 2.47 form */
static void RxProbeReqFrame(LPPRBREQ_FRAME pFrm)
{
	LPPRBRES_FRAME	pTxFrm;
	ELEMENT_CHECKER	elementCheck;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_PRBREQ));

	// BSSIDチェック
	if( (pFrm->Dot11Header.BSSID[0] & 0x0001) ||
		(pFrm->MacHeader.Rx.Status & RXSTS_MATCHBSSID) )
	{
		//-------------------
		// Check Elements
		//-------------------
		MI_CpuClear32( &elementCheck, sizeof(elementCheck) );
		elementCheck.pElement   = pFrm->Body.Buf;
		elementCheck.bodyLength = pFrm->FirmHeader.Length;
		if( wlMan->Config.BcSsidResponse == WL_CMDLABEL_RESPONSE_BC_PRBREQ )
		{
			// SSIDは無くてもよい
			elementCheck.foundFlag  = B_FOUND_BCSSID;
		}
		ElementChecker(&elementCheck);

		// Tx Probe Response ?
		if( (elementCheck.matchFlag & B_MATCH_SSID) == B_MATCH_SSID )
		{
			pTxFrm = MakeProbeResFrame(pFrm->Dot11Header.SA);
			if( (u32)pTxFrm != HEAPBUF_NOT_ENOUGH_MEMORY )
			{
				TxManCtrlFrame((LPTXFRM)pTxFrm);
			}
		}
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxProbeResFrame
// Description: Probe Response Frame の受信
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2002  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void RxProbeResFrame(LPPRBRES_FRAME pFrm,LPELEMENT_CHECKER pChk)
{
	LPMLME_MAN	pMLME = &wlMan->MLME;
	WlMlmeScanCfm*		pCfm;
	LPPRBRES_BODY		pPrbRes;
	WlBssDesc*			pDesc;
	u32					bodyLen,i,j,id,len;
	ELEMENT_CHECKER		elementCheck;
	u16*				pBssidMask;
	u8					*pSrc,*pDst;

	// Debug signal
//	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_PRBRES));

	if( pMLME->State != MLME_STATE_SCAN_ING ) return;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_PRBRES));

	pCfm     = pMLME->pCfm.Scan;
	pPrbRes  = &pFrm->Body;

	// Check BSSID MASK
	pBssidMask = pMLME->pReq.Scan->bssidMask;
	for( i = 0 ; i < pMLME->pReq.Scan->bssidMaskCount ; i++ )
	{
		//DbgPrint("[%04x:%04x:%04x]\r\n",pBssidMask[0],pBssidMask[1],pBssidMask[2]);
		// Check  Same BSS ?
		if( MatchMacAdrs(pBssidMask, pFrm->Dot11Header.BSSID) )
		{
			pCfm->foundMap |= (1L<<i);
			return;
		}
		pBssidMask += 3;
	}

	// Calc Next BSS Description Set Pointer
	pDesc = &pCfm->bssDescList[0];
	for( i = 0 ; i < pCfm->bssDescCount ; i++ )
	{
		// Check  Same BSS ?
		if( MatchMacAdrs(pFrm->Dot11Header.BSSID, pDesc->bssid) ) return;
		pDesc = (WlBssDesc*)( (u32)pDesc + pDesc->length*2 );
	}

	// Clear DESC
	WLLIB_DmaClear16((u32)pDesc, sizeof(WlBssDesc));
//	WLLIB_DmaWait();

	// Check Length
	bodyLen = pFrm->FirmHeader.Length;
	if( bodyLen <= 8+2+2 )	// 8:Timestamp, 2:BeaconIntercal, 2:Capa
	{
		#if	(DEBUG)
		DbgPrint("RxPrbResLen err(%x)\r\n",bodyLen);
		DumpMemory((u8*)pFrm,0x40,'W');
		#endif
		return;
	}

	if( pChk == NULL )
	{
		//-------------------
		// Check Elements
		//-------------------
		// SSID と DS は無くてもよい
		MI_CpuClear32( &elementCheck, sizeof(elementCheck) );
		elementCheck.pElement   = pPrbRes->Buf;
		elementCheck.bodyLength = bodyLen - (8+2+2);
		elementCheck.matchFlag  = B_MATCH_SSID  | B_MATCH_CHANNEL;
		elementCheck.foundFlag  = B_FOUND_BSSID | B_FOUND_CAPA;
		elementCheck.rxStatus   = pFrm->MacHeader.Rx.Status;
		elementCheck.capability = pPrbRes->CapaInfo.Data;
		ElementChecker(&elementCheck);

		pChk = &elementCheck;
	}

//	DbgPrint("[SPrbMatch:%x]",pChk->matchFlag);
	DbgWlPrint(B_WL_DBG_MLME,"[SPrbMatch:%x]",pChk->matchFlag);

	// Set GameInfo/Desc Length
	if( pChk->pGMIF != NULL )
	{
		pDesc->gameInfoLength = WL_ReadByte(&pChk->pGMIF->Length)-3-1-4;	// 3:OUI,1:SubType,4:ActZone+V_TSF
	}

	// OK?
	if( ((pChk->matchFlag & B_MATCH_SSID) == B_MATCH_SSID) && 
		(wlMan->MLME.Work.Scan.MaxConfirmLength >= (MIN_BSSDESC_LENGTH + pDesc->gameInfoLength + 1)/2 ) )
	{
		// Set CAPA_INFO
		pDesc->capaInfo = pPrbRes->CapaInfo.Data;

		// Set BSSID
		WSetMacAdrs1(pDesc->bssid,pFrm->Dot11Header.BSSID);

		// Set Beacon Period
		pDesc->beaconPeriod = pPrbRes->BeaconInterval;

		// Set RSSI
		pDesc->rssi = LoadLow(&pFrm->MacHeader.Rx.rsv_RSSI);

		// Copy GameInfo
		if( pChk->pGMIF != NULL )
		{
			for( j = 0 ; j < pDesc->gameInfoLength ; j++ )
			{
				WL_WriteByte(&pDesc->gameInfo[j], WL_ReadByte(&pChk->pGMIF->GameInfo[j]));
			}
		}

		// Copy SSID
		if( pChk->pSSID != NULL )
		{
			pDesc->ssidLength = WL_ReadByte(&pChk->pSSID->Length);
			for( j = 0 ; j < pDesc->ssidLength ; j++ )
			{
				WL_WriteByte(&pDesc->ssid[j], WL_ReadByte(&pChk->pSSID->SSID[j]));
			}
		}
		else
		{
			pDesc->ssidLength = 0;
			for( j = 0 ; j < MAX_SSID_LENGTH ; j++ )
			{
				WL_WriteByte(&pDesc->ssid[j], 0);
			}
		}

		// Copy RateSet
		pDesc->rateSet.basic   = pChk->rateSet.Basic;
		pDesc->rateSet.support = pChk->rateSet.Support;

		// Copy Channel
		pDesc->channel = pChk->channel;

		// Copy CFP Period
		if( pChk->pCFP != NULL )
		{
			pDesc->cfpPeriod  = WL_ReadByte(&pChk->pCFP->CFPPeriod);
		}

		// Copy DTIM Period
		if( pChk->pTIM != NULL )
		{
			pDesc->dtimPeriod = WL_ReadByte(&pChk->pTIM->DTIMPeriod);
		}

		pDesc->length = (MIN_BSSDESC_LENGTH + pDesc->gameInfoLength + 1)/2;
		pCfm->header.length += pDesc->length;
		pCfm->bssDescCount++;
		pMLME->Work.Scan.MaxConfirmLength -= pDesc->length;
		#if	(DEBUG)
		if( pMLME->Work.Scan.MaxConfirmLength & 0x8000)
		{
			DbgPrint("ScanCfm Fatal buffer err(%u:%x)\r\n",pDesc->length,pMLME->Work.Scan.MaxConfirmLength);
		}
//		DbgPrint("[%08x:%u]",(u32)pDesc,pDesc->length);
		#endif

		// More Bufferable?
		if( pMLME->Work.Scan.MaxConfirmLength < MIN_BSSDESC_LENGTH/2 )
		{
			// Clear TimeOut
			ClearTimeOut();

			// End of Scan
			pMLME->State = MLME_STATE_SCAN_FIN;
			
			// Execute Task
			AddTask(TASK_NORMAL_PRIORITY,MLME_SCAN_TASK_ID);
		}
	}
	else
	{
		// Clear BSSID
		WSetMacAdrs1(pDesc->bssid,(u16*)NULL_ADRS);
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxAuthFrame
// Description: Authenticate Frame の受信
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
#if	(DEBUG)
u32	wlRxAuthResetCnt;
u32	wlRxNoWepAuthCnt;
#endif
static void RxAuthFrame(LPAUTH_FRAME pFrm)
{
	LPWORK_PARAM	pWork = &wlMan->Work;
	LPMLME_MAN		pMLME = &wlMan->MLME;
	LPAUTH_BODY		pAuth;
	LPAUTH_FRAME	pTxFrm;
	u32				bodyLen,cam_adrs;
	u32				bTxAuth;
	u16				seqNum,txtLen,stsCode;

	// Set Pointer and length
	bodyLen = pFrm->FirmHeader.Length;
	pAuth   = &pFrm->Body;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_AUTH));

	// MACバグ対策
	if( wlMan->WlOperation & MAC_BUG_WEP )
	{
		LPTXQ	pTxq = wlMan->TxCtrl.Txq;
		u16		map = *(vu16*)MREG_TXQ_MAP;

		if( (((map & TXQ_NBLOCK_TXQ0) == 0) || (pTxq[0].Busy == 0)) &&
			(((map & TXQ_NBLOCK_TXQ1) == 0) || (pTxq[1].Busy == 0)) &&
			(((map & TXQ_NBLOCK_TXQ2) == 0) || (pTxq[2].Busy == 0)) &&
			((*(vu16*)MREG_SIGNAL_STATE & SIGNAL_STATE_CCA) == 0)   )
		{
			// 暗号ブロックリセット
			*(vu16*)MREG_WEP_CONFIG = 0x0000;
			*(vu16*)MREG_WEP_CONFIG = 0x8000;

			// カウントクリア
			wlMan->RxCtrl.IcvOkCntFlag = 0;

			#if	(DEBUG)
			wlRxAuthResetCnt++;
			#endif
		}
	}

	// 送信中？

	// Init param
	bTxAuth = FALSE;
	txtLen  = 0;
	seqNum  = pAuth->SeqNum+1;

	// デバッグ
	#if(DEBUG)
	if( pFrm->Dot11Header.FrameCtrl.Bit.WEP == 0 )
	{
		wlRxNoWepAuthCnt++;
	}
	#endif

	// CAMテーブルに登録されていない
	cam_adrs = pFrm->FirmHeader.CamAdrs;
	if( cam_adrs == 0 )
	{
		// Error (19) = "No Entry."
		stsCode = MAN_STS_NO_ENTRY;
		bTxAuth = TRUE;
	}
	else
	{
		if( pWork->Mode == WL_CMDLABEL_MODE_PARENT )
		{
			if( CAM_GetStaState(cam_adrs) > STA_CLASS1 )
			{
				// Down State
				CAM_SetStaState(cam_adrs,STA_CLASS1);

				// MLME-DeAuth.Indの発行
				MLME_IssueDeAuthIndication(pFrm->Dot11Header.SA,MAN_STS_UNSPECIFIED);
			}

			// ICVエラー受信
			if( (pFrm->MacHeader.Rx.Status & RXSTS_ICV_ERR) && (CAM_GetAuthSeed(cam_adrs) != 0) )
			{
				// Error (15) = "Authentication rejected 
				//				 because of challenge failure."
				pAuth->AlgoType = WL_CMDLABEL_AUTH_SHARED_KEY;
				stsCode = MAN_STS_CHALLENGE_FAILURE;
				seqNum  = 4;
				bTxAuth = TRUE;

				// Set STA state
				CAM_SetAuthSeed(cam_adrs,0);
				goto tx_auth;
			}
		}

		// Check Auth Algorithm
		switch(pAuth->AlgoType)
		{
		case	WL_CMDLABEL_AUTH_OPEN_SYSTEM :

			// Enable Open System ?
			if( (pWork->Mode == WL_CMDLABEL_MODE_PARENT) && (wlMan->Config.AuthAlgo == WL_CMDLABEL_AUTH_SHARED_KEY) )
			{
				// Error(13) = "Responding station does not support
				//              the specified authentication algorithm"
				stsCode = MAN_STS_NOT_SUPPORT_AUTH_ALGORITHM;
				bTxAuth = TRUE;
				break;
			}

			// Check Auth Sequence Number
			if( pWork->Mode == WL_CMDLABEL_MODE_PARENT )
			{
				if( pAuth->SeqNum == 1 )
				{
					// Debug signal
					DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_AUTH1));

					// Tx Response
					stsCode = MAN_STS_SUCCESSFUL;
					bTxAuth = TRUE;
				}
				else
				{
					// Error(14) = "Received an Authentication frame
					//				with authentication transaction
					//				sequence number out of expected
					//				sequence."
					stsCode = MAN_STS_OUT_OF_AUTH_SEQ_NUM;
					seqNum  = 2;
					bTxAuth = TRUE;
				}
			}

			else if( (pWork->Mode != WL_CMDLABEL_MODE_PARENT) && (pAuth->SeqNum == 2) )
			{
				// Debug signal
				DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_AUTH2));

				if( (pMLME->pReq.Auth->algorithm == WL_CMDLABEL_AUTH_OPEN_SYSTEM) &&
					MatchMacAdrs(pMLME->pReq.Auth->peerMacAdrs,pFrm->Dot11Header.SA) )
				{
					// Check state
					if( pMLME->State == MLME_STATE_AUTH_ING )
					{
						// Clear Time Out
						ClearTimeOut();

						// Confirm Result格納
						if( pAuth->StatusCode == WL_CMDRES_SUCCESS )
						{
							// ステートUP
							WSetStaState(STA_CLASS2);

							pMLME->pCfm.Auth->resultCode = WL_CMDRES_SUCCESS;
							pMLME->pCfm.Auth->statusCode = WL_CMDRES_SUCCESS;
						}
						else
						{
							pMLME->pCfm.Auth->resultCode = WL_CMDRES_FAILURE;
							pMLME->pCfm.Auth->statusCode = pAuth->StatusCode;
						}

						// MLME-Auth.Confirm の発行
						pMLME->State = MLME_STATE_AUTH_FIN;
						AddTask(TASK_NORMAL_PRIORITY,MLME_AUTH_TASK_ID);
					}
				}
				else
				{
					// Error (1) = "Unspecified failure."

//					stsCode = MAN_STS_UNSPECIFIED;
//					bTxAuth = TRUE;

				}
			}
			break;

		
		case	WL_CMDLABEL_AUTH_SHARED_KEY	:

			// 親機の場合、受信するSeqNumは1 or 3
			if( pWork->Mode == WL_CMDLABEL_MODE_PARENT )
			{
				// Set STA state
				CAM_SetStaState(cam_adrs,STA_CLASS1);

				// Check Auth Sequence Number
				if( pAuth->SeqNum == 1 )
				{
					// Debug signal
					DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_AUTH1));

					pTxFrm = MakeAuthFrame( pFrm->Dot11Header.SA, CHALLENGE_TXT_LENGTH );
					if( (u32)pTxFrm != HEAPBUF_NOT_ENOUGH_MEMORY )
					{
						// Set Bodies
						pTxFrm->Body.AlgoType   = pAuth->AlgoType;
						pTxFrm->Body.SeqNum     = seqNum;
						pTxFrm->Body.StatusCode = 0;
						SetChallengeText(cam_adrs,pTxFrm);

						// Tx SeqNum=2 Auth
						TxManCtrlFrame((LPTXFRM)pTxFrm);
					}
				}

				else if( pAuth->SeqNum == 3 )
				{
					// Debug signal
					DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_AUTH3));

					// Check State
					if( (CAM_GetStaState(cam_adrs) != STA_CLASS1) || (CAM_GetAuthSeed(cam_adrs) == 0) )
					{
						// Error (1) = "Unspecified failure."
						stsCode = MAN_STS_UNSPECIFIED;
						bTxAuth = TRUE;
						break;
					}

					// Check Challenge Text
					if( CheckChallengeText(pFrm) == FALSE )
					{
						// Error (15) = "Authentication rejected 
						//				 because of challenge failure."
						stsCode = MAN_STS_CHALLENGE_FAILURE;
						bTxAuth = TRUE;

						// Set STA state
						CAM_SetAuthSeed(cam_adrs,0);
						break;
					}

					// Set STA state
					CAM_SetAuthSeed(cam_adrs,0);
					// 送信成功後CLASS2にする
					//CAM_SetStaState(cam_adrs,STA_CLASS2);

					// Tx Response
					stsCode = MAN_STS_SUCCESSFUL;
					bTxAuth = TRUE;

				}

				else
				{
					// Set STA state
					CAM_SetAuthSeed(cam_adrs,0);

					// Error(14) = "Received an Authentication frame
					//				with authentication transaction
					//				sequence number out of expected
					//				sequence."
					stsCode = MAN_STS_OUT_OF_AUTH_SEQ_NUM;
					seqNum  = 2;
					bTxAuth = TRUE;
				}
				break;
			}

			// 子機、Hotspotの場合、受信するSeqNumは ２or４
			else
			{
				// ターゲットチェック
				if( (pMLME->pReq.Auth->algorithm != WL_CMDLABEL_AUTH_SHARED_KEY) ||
					(MatchMacAdrs(pMLME->pReq.Auth->peerMacAdrs,pFrm->Dot11Header.SA) == 0) ) break;

				if( pAuth->SeqNum == 2 )
				{
					// Debug signal
					DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_AUTH2));

					// Check state
					if( pMLME->State == MLME_STATE_AUTH_ING )
					{					
						// Check Status Code
						if( pAuth->StatusCode != MAN_STS_SUCCESSFUL )
						{
							// Clear Time Out
							ClearTimeOut();

							// MLME-Auth.Confirmの発行
							pMLME->State                 = MLME_STATE_AUTH_FIN;
							pMLME->pCfm.Auth->resultCode = WL_CMDRES_FAILURE;
							pMLME->pCfm.Auth->statusCode = pAuth->StatusCode;

							// Execute Task
							AddTask(TASK_NORMAL_PRIORITY,MLME_AUTH_TASK_ID);

							// Set State
							WSetStaState(STA_CLASS1);
						}
						else
						{
							// Set WLME State
							pMLME->State = MLME_STATE_AUTH_ING2;

							// SeqNumが３のAuthフレームを送信する
							// Make Auth Frame
							pTxFrm = MakeAuthFrame( pFrm->Dot11Header.SA, WL_ReadByte(&pFrm->Body.ChallengeText.Length) );
							if( (u32)pTxFrm != HEAPBUF_NOT_ENOUGH_MEMORY )
							{
								// 暗号送信
								pTxFrm->Dot11Header.FrameCtrl.Bit.WEP = 1;

								// Copy FrameBody
								WLLIB_DmaCopy16( (u32)&pFrm->Body, (u32)&pTxFrm->Body, pFrm->FirmHeader.Length+1 );

								// Set Bodies
								pTxFrm->Body.AlgoType   = pAuth->AlgoType;
								pTxFrm->Body.SeqNum     = 3;
								pTxFrm->Body.StatusCode = 0;

								// Tx 
								TxManCtrlFrame((LPTXFRM)pTxFrm);
							}
						}
					}
				}

				else if( pAuth->SeqNum == 4 )
				{
					// Debug signal
					DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_AUTH4));

					// Check state
					if( pMLME->State == MLME_STATE_AUTH_ING2 )
					{
						// Clear Time Out
						ClearTimeOut();

						// Set Status Code
						if( pAuth->StatusCode == WL_CMDRES_SUCCESS )
						{
							// ステートUP
							WSetStaState(STA_CLASS2);

							pMLME->pCfm.Auth->resultCode = WL_CMDRES_SUCCESS;
							pMLME->pCfm.Auth->statusCode = WL_CMDRES_SUCCESS;
						}
						else
						{
							pMLME->pCfm.Auth->resultCode = WL_CMDRES_FAILURE;
							pMLME->pCfm.Auth->statusCode = pAuth->StatusCode;
						}

						// Set MLME State
						pMLME->State = MLME_STATE_AUTH_FIN;

						// Execute Task
						AddTask(TASK_NORMAL_PRIORITY,MLME_AUTH_TASK_ID);
					}
				}

				else
				{
					// Error(14) = "Received an Authentication frame
					//				with authentication transaction
					//				sequence number out of expected
					//				sequence."
					// 子機モードのときは応答する必要なし？
					//stsCode = MAN_STS_OUT_OF_AUTH_SEQ_NUM;
					//bTxAuth = TRUE;
				}
			}
			break;

		default:
			// Debug signal
			DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_AUTHX));

			if( pWork->Mode == WL_CMDLABEL_MODE_PARENT )
			{
				// Error(13) = "Responding station does not support
				//              the specified authentication algorithm"
				stsCode = MAN_STS_NOT_SUPPORT_AUTH_ALGORITHM;
				bTxAuth = TRUE;
			}
			break;
		}
	}

	// Tx Auth farme
tx_auth:
	if( bTxAuth )
	{
		// Make Auth Frame
		pTxFrm = MakeAuthFrame( pFrm->Dot11Header.SA, txtLen );
		if( (u32)pTxFrm != HEAPBUF_NOT_ENOUGH_MEMORY )
		{
			// Set Bodies
			pTxFrm->Body.AlgoType   = pAuth->AlgoType;
			pTxFrm->Body.SeqNum     = seqNum;
			pTxFrm->Body.StatusCode = stsCode;

			// Tx 
			TxManCtrlFrame((LPTXFRM)pTxFrm);
		}
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxDeAuthFrame
// Description: DeAuthenticate Frame の受信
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
static void RxDeAuthFrame(LPDEAUTH_FRAME pFrm)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPDEAUTH_BODY	pDeAuth;
	u32				bodyLen,cam_adrs;

	// Set Pointer and length
	bodyLen     = pFrm->FirmHeader.Length;
	pDeAuth     = &pFrm->Body;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_DEAUTH));

	// cam
	cam_adrs = pFrm->FirmHeader.CamAdrs;

	// Check Operation Mode
	switch(pWork->Mode)
	{
	case	WL_CMDLABEL_MODE_PARENT	:

		if( CAM_GetStaState(cam_adrs) > STA_CLASS1 )
		{
			// Set State
			CAM_SetStaState(cam_adrs,STA_CLASS1);

			// MLME-DeAuth.Indicate の発行
			MLME_IssueDeAuthIndication(pFrm->Dot11Header.SA,pFrm->Body.ReasonCode);

			// 送信フレームの削除
			DeleteTxFrames(cam_adrs);
		}
		break;

	case	WL_CMDLABEL_MODE_CHILD	:
	case	WL_CMDLABEL_MODE_HOTSPOT:

		// Check Station State
		if( (pWork->STA > STA_CLASS1) &&
			(MatchMacAdrs(pFrm->Dot11Header.SA,pWork->LinkAdrs)) )
		{
			// Set State
			WSetStaState(STA_CLASS1);

			// Clear AID
			WClearAids();

			// MLME-DeAuth.Indicate の発行
			MLME_IssueDeAuthIndication(pFrm->Dot11Header.SA,pFrm->Body.ReasonCode);
			break;
		}
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxPsPollFrame
// Description: PS-Poll Frame の受信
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
static void RxPsPollFrame(LPPSPOLL_FRAME pFrm)
{
	LPHEAP_MAN	pHeapMan = &wlMan->HeapMan;
	u32		cam_adrs;

	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_PSPOLL));

	// Check Operation Mode
	#if(DEBUG)
	if( wlMan->Work.Mode != WL_CMDLABEL_MODE_PARENT )
	{
		DbgPuts(("Not support PS-Poll in this mode.\r"));
		return;
	}
	#endif

	// Get cam adrs
	cam_adrs = pFrm->FirmHeader.CamAdrs;

	// Check State
	if( CAM_GetStaState(cam_adrs) == STA_CLASS3 )
	{
		// Set WakeUp state
		CAM_SetAwake(cam_adrs);

		// 送信データのキューイング
		if( GetHeapBufCount(&pHeapMan->TxPri[QID_MANCTRL]) != 0 ) TxqPri(QID_MANCTRL);
		if( GetHeapBufCount(&pHeapMan->TxPri[QID_DATA   ]) != 0 ) TxqPri(QID_DATA);
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxCfEndFrame
// Description: CF-End Frame の受信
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
static void RxCfEndFrame(LPCFEND_FRAME pFrm)
{
#pragma	unused(pFrm)
	// Debug signal
	DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_CFEND));

	// Check Operation Mode
	#if(DEBUG)
	if( wlMan->Work.Mode != WL_CMDLABEL_MODE_CHILD )
	{
		DbgPuts(("Not support CF-END in this mode.\r"));
		return;
	}
	#endif
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ElementChecker
// Description: Elementを確認する
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 04/13/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void ElementChecker( LPELEMENT_CHECKER p )
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	u8	*pBuf;
	s32	i;
	u32	j,id,len,bStealth;

	pBuf = p->pElement;
	p->channel = pWork->CurrChannel;

	// BC SSIDをOKとする
	if( p->foundFlag & B_FOUND_BCSSID ) p->matchFlag |=  B_MATCH_SSID;

	//-------------------
	// Check Elements
	//-------------------
	for( i = p->bodyLength ; i > 0 ; )
	{
		// Element ID & Length
		id  = WL_ReadByte(pBuf++);
		len = WL_ReadByte(pBuf++);

		switch(id)
		{

		// Check SSID
		case	ID_SSID_ELEMENT:
			// ステルス確認
			if( len <= MAX_SSID_LENGTH )
			{
				p->foundFlag |= B_FOUND_SSID;
				p->pSSID      = (LPSSID_ELEMENT)&pBuf[-2];
				if( (len == 0) && (p->foundFlag & B_FOUND_BCSSID) )
				{
					p->matchFlag |=  B_MATCH_SSID;
				}
				else
				{
					p->matchFlag &= ~B_MATCH_SSID;
					if( WCheckSSID( len, pBuf ) ) p->matchFlag |= B_MATCH_SSID;
				}
			}
			else
			{
				p->foundFlag &= ~B_FOUND_SSID;
				p->pSSID      = NULL;
			}
			break;

		// Check DS PARAMETER SET
		case	ID_DS_PARAM_ELEMENT:
			if( len < 1 ) break;
			p->foundFlag   |= B_FOUND_CHANNEL;
			p->channel      = WL_ReadByte(&pBuf[0]);
			if( p->channel == wlMan->MLME.pReq.Join->bssDesc.channel )
			{
				p->matchFlag |= B_MATCH_CHANNEL;
			}
			else
			{
				p->matchFlag &= ~B_MATCH_CHANNEL;
			}
			break;

		// Check SUPPORT RATE ELEMENT
		case	ID_SUPRATE_ELEMENT:
			if( len < 1 ) break;
			p->foundFlag |= B_FOUND_RATESET;
			WElement2RateSet( (LPSUP_RATE_ELEMENT)&pBuf[-2], &p->rateSet );
			// Check SupRate
			if( ( (p->rateSet.Basic & ~(pWork->RateSet.Basic|pWork->RateSet.Support)) == 0 ) &&
				( ((p->rateSet.Basic | p->rateSet.Support) & pWork->RateSet.Basic) == pWork->RateSet.Basic ) )
			{
				p->matchFlag |= B_MATCH_RATESET;
			}
			else
			{
				p->matchFlag &= ~B_MATCH_RATESET;
			}
			break;

		// Check FH ELEMENT
		case	ID_FH_PARAM_ELEMENT:
			break;

		// Search TIM ELEMENT
		case	ID_TIM_ELEMENT:
			if( len < 3 ) break;
			p->foundFlag |= B_FOUND_TIM;
			p->pTIM       = (LPTIM_ELEMENT)&pBuf[-2];
			break;

		// Search CFP ELEMENT
		case	ID_CF_PARAM_ELEMENT:
			if( len < 6 ) break;
			p->foundFlag |= B_FOUND_CFP;
			p->pCFP       = (LPCF_PARAM_ELEMENT)&pBuf[-2];
			break;


		// Search GameInfo ELEMENT
		case	ID_GAME_INFO_ELEMENT:
			if( (len < 3+1+4) || (WL_ReadByte(&pBuf[0]) != GAME_INFO_OUI_0) || (WL_ReadByte(&pBuf[1]) != GAME_INFO_OUI_1) || (WL_ReadByte(&pBuf[2]) != GAME_INFO_OUI_2) || (WL_ReadByte(&pBuf[3]) != GAME_INFO_SUBTYPE))
			{
			}
			else
			{
				p->foundFlag |= B_FOUND_GAMEINFO;
				p->pGMIF      = (LPGAME_INFO_ELEMENT)&pBuf[-2];
			}
			break;

		// Other Element
		default:
			;
		}

		pBuf += len;
		i    -= (len+2);
	}

	// Check BSSID?
	if( p->foundFlag & B_FOUND_BSSID )
	{
		if( (pWork->BSSID[0] & 0x0001) ||
			(p->rxStatus & RXSTS_MATCHBSSID) ) p->matchFlag |= B_MATCH_BSSID;
	}

	// Check Capability?
	if( p->foundFlag & B_FOUND_CAPA )
	{
		// Check Capability-ESS/IBSS
		if( (p->capability & (B_CAPA_ESS | B_CAPA_IBSS)) == (pWork->CapaInfo & (B_CAPA_ESS | B_CAPA_IBSS)) ) p->matchFlag |= B_MATCH_CAPA_ESS;
		// Check Capability
		if( (p->capability & B_CAPA_PRIVACY) == (pWork->CapaInfo & B_CAPA_PRIVACY) ) p->matchFlag |= B_MATCH_CAPA_WEP;
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RxManCtrlTask
// Description: マネージメント/コントロールフレーム受信タスク	(RXMANCTRL_TASK_ID)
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
/* nioufw: Marionea 2.47 form */
void RxManCtrlTask(void)
{
	LPHEAP_MAN		pHeapMan = &wlMan->HeapMan;
	WlCounter*		pCounter = &wlMan->Counter;
	u32				mode     = wlMan->Work.Mode;
	LPRXFRM			pFrm;
	LPRXPACKET		pPacket;
	LPMAN_HEADER	pDot11Header;
	u32	cam_adrs,type,subtype;

	// バッファポインタの取得
	pPacket = (LPRXPACKET)GetHeapBufHeadAdrs(&pHeapMan->RxManCtrl);
	if( (u32)pPacket == HEAPBUF_HEAD_NONE )
	{
		return;
	}
	pFrm = &pPacket->frame;
	pDot11Header = (LPMAN_HEADER)&pFrm->Dot11Header;

	// カウンタ
	if( pFrm->Dot11Header.Adrs1[0] & 0x0001 )
	{
		pCounter->rx.multicast++;
	}
	else
	{
		pCounter->rx.unicast++;
	}
//	if( pFrm->Dot11Header.FrameCtrl.Bit.WEP )
//	{
//		pCounter->rx.wep++;
//	}
	pCounter->rx.fragment += (GetFragCount(pFrm->MacHeader.Rx.Status)-1);

	// FC
	type    = pDot11Header->FrameCtrl.Bit.Type;
	subtype = pDot11Header->FrameCtrl.Bit.SubType;

	// Find cam ?
	cam_adrs = CAM_SearchAdd( pDot11Header->SA );
	pFrm->FirmHeader.CamAdrs = cam_adrs;
	switch( cam_adrs )
	{
	case	CAM_NOT_FOUND:
		cam_adrs = 0;
		pFrm->FirmHeader.CamAdrs = 0;

		// Overflow
		switch(mode)
		{
		case	WL_CMDLABEL_MODE_PARENT:
			if( type == TYPE_MANAGEMENT )
			{
				switch(subtype)
				{
				case	SUBTYPE_AUTH	:	RxAuthFrame((LPAUTH_FRAME)pFrm);		break;
				case	SUBTYPE_PRBREQ	:	RxProbeReqFrame((LPPRBREQ_FRAME)pFrm);	break;
				case	SUBTYPE_ASSREQ	:	RxAssReqFrame((LPASSREQ_FRAME)pFrm);	break;
				}
			}
		}
		break;

	// CAMのテーブルにある場合
	default:
		// Set RSSI
		CAM_SetRSSI(cam_adrs,LoadLow(&pFrm->MacHeader.Rx.rsv_RSSI));

		// 重複チェック
		if( type == TYPE_MANAGEMENT )
		{
			u32	seqctrl = pFrm->Dot11Header.SeqCtrl.Data;

			if( seqctrl == CAM_GetLastSeqCtrl(cam_adrs) )
			{
				// Debug signal
				DbgWlPutchar(B_WL_DBG_MANCTRL,(WL_DBG_RX_DUP));

				pCounter->rx.duplicateErr++;
				break;
			}
			CAM_SetLastSeqCtrl(cam_adrs,seqctrl);
		}


		switch(mode)
		{
		case	WL_CMDLABEL_MODE_PARENT:

				// Set Power Save Mode
//				if( CAM_GetStaState(pFrm->FirmHeader.CamAdrs) == STA_CLASS3 )
				{
					CAM_SetPowerMgtMode(cam_adrs, pDot11Header->FrameCtrl.Bit.PowerMan);
				}

				if( type == TYPE_MANAGEMENT )
				{
					switch(subtype)
					{
					case	SUBTYPE_BEACON	:	RxBeaconFrame((LPBEACON_FRAME)pFrm);		break;
					case	SUBTYPE_ASSREQ	:	RxAssReqFrame((LPASSREQ_FRAME)pFrm);		break;
					//case	SUBTYPE_ASSRES	:	RxAssResFrame((LPASSRES_FRAME)pFrm);		break;
					case	SUBTYPE_REASSREQ:	RxReAssReqFrame((LPREASSREQ_FRAME)pFrm);	break;
					//case	SUBTYPE_REASSRES:	RxReAssResFrame((LPREASSRES_FRAME)pFrm);	break;
					case	SUBTYPE_PRBREQ	:	RxProbeReqFrame((LPPRBREQ_FRAME)pFrm);		break;
					case	SUBTYPE_PRBRES	:	RxProbeResFrame((LPPRBRES_FRAME)pFrm,NULL);	break;
					case	SUBTYPE_DISASS	:	RxDisAssFrame((LPDISASS_FRAME)pFrm);		break;
					case	SUBTYPE_AUTH	:	RxAuthFrame((LPAUTH_FRAME)pFrm);			break;
					case	SUBTYPE_DEAUTH	:	RxDeAuthFrame((LPDEAUTH_FRAME)pFrm);		break;
					default:	DbgPrint("Unknown Subtype(MAN):%x\r\n",subtype);
					}
				}
				else if( type == TYPE_CONTROL )
				{
					switch(subtype)
					{
					case	SUBTYPE_PSPOLL	:	RxPsPollFrame((LPPSPOLL_FRAME)pFrm);	break;
					default:	DbgPrint("Unknown Subtype(CTRL):%x\r\n",subtype);
					}
				}
				else
				{
					DbgPrint("Unknown FC Type Frame(%08x)\r\n", (u32)pFrm);
				}
				break;



		case	WL_CMDLABEL_MODE_CHILD:
		case	WL_CMDLABEL_MODE_HOTSPOT:

				if( type == TYPE_MANAGEMENT )
				{
					switch(subtype)
					{
					case	SUBTYPE_BEACON	:	RxBeaconFrame((LPBEACON_FRAME)pFrm);		break;
					case	SUBTYPE_ASSRES	:	RxAssResFrame((LPASSRES_FRAME)pFrm);		break;
					case	SUBTYPE_REASSRES:	RxReAssResFrame((LPREASSRES_FRAME)pFrm);	break;
					case	SUBTYPE_PRBREQ	:	break;
					case	SUBTYPE_PRBRES	:	RxProbeResFrame((LPPRBRES_FRAME)pFrm,NULL);	break;
					case	SUBTYPE_DISASS	:	RxDisAssFrame((LPDISASS_FRAME)pFrm);		break;
					case	SUBTYPE_AUTH	:	RxAuthFrame((LPAUTH_FRAME)pFrm);			break;
					case	SUBTYPE_DEAUTH	:	RxDeAuthFrame((LPDEAUTH_FRAME)pFrm);		break;
					default:	DbgPrint("Unknown Subtype(MAN):%x\r\n",subtype);
					}
				}
				else if( type == TYPE_CONTROL )
				{
					switch(subtype)
					{
					case	SUBTYPE_CFEND		:
					case	SUBTYPE_CFEND_CFACK	:	RxCfEndFrame((LPCFEND_FRAME)pFrm);	break;
					default:	DbgPrint("Unknown Subtype(CTRL):%x\r\n",subtype);
					}
				}
				else
				{
					DbgPrint("FC Err[%08x:%04x]\r\n",(u32)pFrm, pDot11Header->FrameCtrl.Data);
//					DumpMemory((u8*)pFrm,0x80,'W');
//					ASSERT((TRUE));
				}
				break;
		}
	}

	// Release Rx Frame
	ReleaseHeapBuf(&pHeapMan->RxManCtrl, pPacket);

	// More Frame ?
	if( GetHeapBufCount(&pHeapMan->RxManCtrl) != 0 )
	{
		AddTask(TASK_HIGH_PRIORITY,RXMANCTRL_TASK_ID);
	}
}




//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                    Challenge Text Functions
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SetChallengeText
// Description: ChallengeTextを書き込みます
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
static void SetChallengeText(u32 camAdrs, LPAUTH_FRAME pFrm)
{
	u32		i,txtLen;
	u16*	pText;
	u16		rnd;

	ASSERT((camAdrs == 0xFFFF));

	// ランダムシード生成と保存
	rnd = *(vu16*)MREG_MSEQ16 + (*(vu16*)MREG_MSEQ16 << 8);
	if( rnd == 0 ) rnd = 1;
	RND_seed(rnd);
	CAM_SetAuthSeed(camAdrs, rnd);

	// Text設定
	pText  = (u16*)pFrm->Body.ChallengeText.Text;
	txtLen = WL_ReadByte(&pFrm->Body.ChallengeText.Length);
	for( i = 0 ; i < txtLen ; i+=2 )
	{
		*pText++ = RND_rand();
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CheckChallengeText
// Description: ChallengeTextの正当性を確認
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
static u32 CheckChallengeText(LPAUTH_FRAME pFrm)
{
	u32		i,txtLen;
	u16*	pText;

	// ランダムシード取得
	RND_seed( CAM_GetAuthSeed(pFrm->FirmHeader.CamAdrs) );

	// Textチェック
	pText  = (u16*)pFrm->Body.ChallengeText.Text;
	txtLen = WL_ReadByte(&pFrm->Body.ChallengeText.Length);
	for( i = 0 ; i < txtLen/2 ; i++ )
	{
		if( *pText++ != RND_rand() ) return FALSE;
	}

	// 最後の1バイト？
	if( txtLen & 1 )
	{
		if( (*pText & 0x00FF) != (RND_rand() & 0x00FF) ) return FALSE;
	}

	return TRUE;
}





//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                        Defragment 関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DefragTask
// Description: デフラグメントのタスク			(DEFRAG_TASK_ID)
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
void DefragTask(void)
{
	LPHEAP_MAN	pHeapMan = &wlMan->HeapMan;
	LPRXPACKET	pPacket;
	LPRXFRM		pFrm;
	DEFRAG_TBL	defragTbl;
	u32	fc;

	// バッファポインタの取得
	pPacket = (LPRXPACKET)GetHeapBufHeadAdrs(&pHeapMan->Defrag);
	if( (u32)pPacket == HEAPBUF_HEAD_NONE ) return;
//	DbgPrint("(%08x)",(u32)pFrm);
	pFrm = &pPacket->frame;

	// Stateチェック
	if( wlMan->Work.STA != STA_CLASS3 )
	{
		goto defrag_task_exit;
	}

	// Debug
	DbgWlPutchar(B_WL_DBG_DEFRAG, (WL_DBG_DEFRAG_IN));

	// Length制限
	if( pFrm->MacHeader.Rx.MPDU > 24+MAX_DEFRAG_DATASIZE )
	{
		DbgPuts(("Defrag Limit Len\r"));
		goto defrag_task_exit;
	}

	// Load FC
	fc = pFrm->Dot11Header.FrameCtrl.Data;

	// Defragテーブルの作成
	if( fc & B_FC_TODS )
	{
		WSetMacAdrs1(defragTbl.DA,pFrm->Dot11Header.Adrs3);
		if( fc & B_FC_FROMDS )
		{
			DbgPuts(("defrag from/to ds err\r"));
			goto defrag_task_exit;
		}
		else
		{
			WSetMacAdrs1(defragTbl.SA,pFrm->Dot11Header.Adrs2);
		}
	}
	else
	{
		WSetMacAdrs1(defragTbl.DA,pFrm->Dot11Header.Adrs1);
		if( fc & B_FC_FROMDS )
		{
			WSetMacAdrs1(defragTbl.SA,pFrm->Dot11Header.Adrs3);
		}
		else
		{
			WSetMacAdrs1(defragTbl.SA,pFrm->Dot11Header.Adrs2);
		}
	}
	defragTbl.SeqCtrl.Data = pFrm->Dot11Header.SeqCtrl.Data;

	if( (fc & B_FC_MOREFRAG) &&
		(pFrm->Dot11Header.SeqCtrl.Bit.FragNum    == 0) )
	{
		//---------------
		// NewDefrag
		//---------------
		NewDefragment((LPRXFRM_MAC)&pFrm->MacHeader,&defragTbl);
	}
	else
	{
		//---------------
		// NextDefrag
		//---------------
		MoreDefragment((LPRXFRM_MAC)&pFrm->MacHeader,&defragTbl);
	}

defrag_task_exit:
	// 開放
	ReleaseHeapBuf( &pHeapMan->Defrag, pPacket );

	// More Data
	if( GetHeapBufCount(&pHeapMan->Defrag) != 0 )
	{
		AddTask( TASK_NORMAL_PRIORITY, DEFRAG_TASK_ID );
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: NewDefragment
// Description: 新規デフラグメント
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
static void NewDefragment( LPRXFRM_MAC pMFrm, LPDEFRAG_TBL pDefragTbl )
{
	LPDEFRAG_LIST	pList = wlMan->RxCtrl.DefragList;
	LPRXPACKET	pPacket;
	LPRXFRM		pFrm;
	u32	i,pos,fragCnt,SrcOfst,WSize,OvrCnt;

	// Debug
	DbgWlPutchar(B_WL_DBG_DEFRAG, (WL_DBG_DEFRAG_NEW));

	// 空き場所と重複チェック
	pos = -1;
	for( i = 0 ; i < MAX_DEFRAG_NUM ; i++ )
	{
		if( pList[i].RestTime != 0 )
		{
			// 重複チェック
			if( (MatchMacAdrs(pList[i].DefragTbl.DA, pDefragTbl->DA)) &&
				(MatchMacAdrs(pList[i].DefragTbl.SA, pDefragTbl->SA)) &&
				(pList[i].DefragTbl.SeqCtrl.Bit.SeqNum == pDefragTbl->SeqCtrl.Bit.SeqNum) )
			{
				// Debug
				DbgWlPutchar(B_WL_DBG_DEFRAG, (WL_DBG_DEFRAG_DUP));

				// Overdatas
				fragCnt = GetFragCount(pMFrm->MacHeader.Rx.Status);
				OvrCnt  = fragCnt - pList[i].DefragTbl.SeqCtrl.Bit.FragNum;
				if( (OvrCnt != 0) && (OvrCnt & 0x80000000) == 0 )	// Check Skip
				{
					pFrm = &pList[i].pPacket->frame;

					SrcOfst = pFrm->MacHeader.Rx.MPDU;
					WSize   = pMFrm->MacHeader.Rx.MPDU - SrcOfst - 24;
					if( (WSize != 0) && ((WSize & 0x80000000) == 0) )  // Short Length Check
					{
						// フレームコピー
						WLLIB_DmaCopy16((u32)&pMFrm->Body[SrcOfst], (u32)&pFrm->Body[pFrm->MacHeader.Rx.MPDU], WSize);

						// データのサイズを設定
						pFrm->MacHeader.Rx.MPDU += WSize;

						// 次のSeqCtrlを設定
						pList[i].DefragTbl.SeqCtrl.Bit.FragNum  = fragCnt;
						wlMan->Counter.rx.fragment             += fragCnt;
					}
				}

				return;	// err
			}
		}
		else
		{
			// 空き場所設定
			pos = i;
		}
	}

	// 空きある？
	if( pos != -1 )
	{
		pPacket = (LPRXPACKET)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, MAX_DEFRAG_PACKETSIZE );
		if( (u32)pPacket != HEAPBUF_NOT_ENOUGH_MEMORY )
		{
			// Debug
			DbgWlPutchar(B_WL_DBG_DEFRAG, (WL_DBG_DEFRAG_ADD));

			// テーブル設定
			WLLIB_DmaCopy16((u32)pDefragTbl, (u32)&pList[pos].DefragTbl, sizeof(DEFRAG_TBL));
			pList[pos].RestTime = MAX_DEFRAG_LIFETIME;
			pList[pos].pPacket  = pPacket;

			// フレームポインタ設定
			pFrm = &pPacket->frame;

			// フレームコピー
//			DMA_Read( &pFrm->MacHeader, pMFrm, pMFrm->MacHeader.Rx.MPDU + sizeof(MAC_HEADER) );
			WLLIB_DmaCopy16((u32)pMFrm, (u32)&pFrm->MacHeader, pMFrm->MacHeader.Rx.MPDU + sizeof(MAC_HEADER));
			WLLIB_DmaWait();

			// 次のSeqCtrlを設定
			fragCnt = GetFragCount(pFrm->MacHeader.Rx.Status);
			pList[pos].DefragTbl.SeqCtrl.Bit.FragNum = fragCnt;
			wlMan->Counter.rx.fragment              += fragCnt;

			// データのサイズを設定
			pFrm->MacHeader.Rx.MPDU = pMFrm->MacHeader.Rx.MPDU - 24;
			pList[pos].UnitLength   = pFrm->MacHeader.Rx.MPDU / fragCnt;
		}
		else
		{
			SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY_DEFRAG);
		}
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MoreDefragment
// Description: デフラグメントフレームの追加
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
static void MoreDefragment( LPRXFRM_MAC pMFrm, LPDEFRAG_TBL pDefragTbl )
{
	LPHEAP_MAN		pHeapMan = &wlMan->HeapMan;
	LPDEFRAG_LIST	pList = wlMan->RxCtrl.DefragList;
	LPRXFRM	pFrm;
	u32	i,fragCnt,length,OvrCnt,SrcOfst,WSize;

	// Debug
	DbgWlPutchar(B_WL_DBG_DEFRAG, (WL_DBG_DEFRAG_MORE));

	// DataLength設定
	pMFrm->MacHeader.Rx.MPDU -= 24;

	// 一致場所の検索
	for( i = 0 ; i < MAX_DEFRAG_NUM ; i++ )
	{
		if( pList[i].RestTime != 0 )
		{
			// 重複チェック
			if( (MatchMacAdrs(pList[i].DefragTbl.DA, pDefragTbl->DA)) &&
				(MatchMacAdrs(pList[i].DefragTbl.SA, pDefragTbl->SA)) &&
				(pList[i].DefragTbl.SeqCtrl.Bit.SeqNum == pDefragTbl->SeqCtrl.Bit.SeqNum) )
			{
				OvrCnt = pList[i].DefragTbl.SeqCtrl.Data - pDefragTbl->SeqCtrl.Data;

				if( (OvrCnt & 0x80000000) == 0 )	// Check Skip
				{
					SrcOfst = OvrCnt * pList[i].UnitLength;
					WSize   = pMFrm->MacHeader.Rx.MPDU - SrcOfst;
					if( (WSize != 0) && ((WSize & 0x80000000) == 0) ) break; // Short Length Check
				}

				return;	// err
			}
		}
	}

	// 見つかった？
	if( i != MAX_DEFRAG_NUM )
	{
		// Debug
		DbgWlPutchar(B_WL_DBG_DEFRAG, (WL_DBG_DEFRAG_FOUND));

		pFrm = &pList[i].pPacket->frame;

		// 長さ制限チェック
		length = pFrm->MacHeader.Rx.MPDU + WSize;
		if( length > MAX_DEFRAG_DATASIZE )
		{
			DbgPuts(("DefragOvrLen\r"));

			// 開放
			ReleaseHeapBuf( &pHeapMan->TmpBuf, CalcReqAdrsFromFrame(pFrm) );

			// テーブルから削除
			pList[i].RestTime = 0;
			return;
		}

		// フレームコピー
//		DMA_Read( &pFrm->Body[pFrm->MacHeader.Rx.MPDU], &pMFrm->Body, pMFrm->MacHeader.Rx.MPDU + sizeof(MAC_HEADER) );
		WLLIB_DmaCopy16( (u32)&pMFrm->Body[SrcOfst], (u32)&pFrm->Body[pFrm->MacHeader.Rx.MPDU], WSize+1 );

		// データのサイズを設定
		pFrm->MacHeader.Rx.MPDU = length;

		// 次のSeqCtrlを設定
		fragCnt = GetFragCount(pMFrm->MacHeader.Rx.Status);
		pList[i].DefragTbl.SeqCtrl.Bit.FragNum += (fragCnt - OvrCnt);
		wlMan->Counter.rx.fragment             += fragCnt;

		// 最後のDefrag？
		if( (pMFrm->MacHeader.Rx.Status & RXSTS_MOREFRAG) == 0 )
		{
			// Debug
			DbgWlPutchar(B_WL_DBG_DEFRAG, (WL_DBG_DEFRAG_LAST));

			// DefragTableのクリア
			pList[i].RestTime = 0;

			// カウンタ用補正
			pFrm->MacHeader.Rx.Status = (pFrm->MacHeader.Rx.Status & ~RXSTS_FRAGCNT_MASK) + (1 * RXSTS_FRAGCNT);

			// Lengthフィールド補正
			pFrm->MacHeader.Rx.MPDU += 24;

			//------------------------------------
			// MP関連フレームはフラグメントされない
			//------------------------------------
			switch(pFrm->MacHeader.Rx.Status & RXSTS_FRAME_TYPE_MASK)
			{
			// 通常データ
			case	RXSTS_DATA:
				MoveHeapBuf( &pHeapMan->TmpBuf, &pHeapMan->RxData, CalcReqAdrsFromFrame(pFrm) );
				AddTask( TASK_NORMAL_PRIORITY, RXDATA_TASK_ID );
				break;

			// Man/Ctrl
			case	RXSTS_MAN:
				MoveHeapBuf( &pHeapMan->TmpBuf, &pHeapMan->RxManCtrl, CalcReqAdrsFromFrame(pFrm) );
				AddTask( TASK_HIGH_PRIORITY, RXMANCTRL_TASK_ID );
				break;

			// その他
			default:
				ReleaseHeapBuf( &pHeapMan->TmpBuf, CalcReqAdrsFromFrame(pFrm) );
				break;
			}
		}
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DefragTimerTask
// Description: Defragのタイムアウト		(DEFRAG_TIMER_TASK_ID)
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
void DefragTimerTask(void)
{
	LPDEFRAG_LIST	pList = wlMan->RxCtrl.DefragList;
	u32	i;
//	extern u32 rxLength;

	for( i = 0 ; i < MAX_DEFRAG_NUM ; i++ )
	{
		if( pList[i].RestTime != 0 ) 
		{
//			DbgPrint("[%u]",rxLength);
			if( --pList[i].RestTime == 0 )
			{
				// Debug
				DbgWlPutchar(B_WL_DBG_DEFRAG, (WL_DBG_DEFRAG_TIMEOUT));

				ReleaseHeapBuf( &wlMan->HeapMan.TmpBuf, pList[i].pPacket );
			}
		}
	}
}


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
// Name: InitRxCtrl
// Description: RxCtrlの初期化
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
// 09/29/2003  Seyama  テストモードの初期化追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitRxCtrl(void)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPRX_CTRL		pRxCtrl = &wlMan->RxCtrl;
	u32	str_madrs;

	WLLIB_DmaClear32((u32)pRxCtrl, sizeof(RX_CTRL));

	//MDP Program RAM書き込み禁止
	*(u16 *)MREG_MDP_CONFIG = 0x8000;

	switch(wlMan->Work.Mode)
	{
	// テストモード
	case	WL_CMDLABEL_MODE_TEST:
		str_madrs = MBUF_TEST_RX;
		break;

	// ゲームモード(親機)
	case	WL_CMDLABEL_MODE_PARENT:
		str_madrs = MBUF_PARENT_RX;
		break;

	// ゲームモード(子機)
	case	WL_CMDLABEL_MODE_CHILD:
		str_madrs = MBUF_CHILD_RX;
		break;

	// ホットスポットモード
	case	WL_CMDLABEL_MODE_HOTSPOT:
		str_madrs = MBUF_HOTSPOT_RX;
		break;
	}

	*(vu16*)MREG_RXBUF_STR      = (u16)(MAC_MEM_BASE + str_madrs);
	*(vu16*)MREG_RXBUF_WCUR     = str_madrs/2;
	*(vu16*)MREG_RXBUF_END      = (u16)(MAC_MEM_BASE + MBUF_MAC_RX_END);
	*(vu16*)MREG_RXBUF_BNR      = str_madrs/2;

	pRxCtrl->wlCurr        = str_madrs/2;
	pRxCtrl->LastMpSeq     = 0xFFFF;
	pWork->Ofst.RxBuf.Size = MBUF_MAC_RX_END - str_madrs;

	#if	(EMU_MACREG)
	*(vu16*)MREG_RXBUF_CUR = *(vu16*)MREG_RXBUF_WCUR;
	#endif

	//受信ﾊﾞｯﾌｧｱﾄﾞﾚｽ内に設定
	*(vu16*)MREG_RDMA_JUMP	= (u16)(MAC_MEM_BASE+MBUF_MAC_RX_END-2);

	*(u16 *)MREG_MDP_CONFIG = 0x8001;
//	DbgPrint("%x[%x]]", *(vu16*)MREG_RXBUF_STR, *(vu16*)MREG_RXBUF_BNR );


}

