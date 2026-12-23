//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library MA コマンド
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
//
//======================== END OF FILE DESCRIPTION =============================
#define	__MA_C_
#define	__INSYSROM__

#include "WlSys.h"

#include "WlLib.h"
#include "MAC.h"
#include "MA.h"
#include "WlOpe.h"

#if	(DEBUG)
#include "DbgChar.h"
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MA_DataReqCmd
// Description: データ送信要求コマンド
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
/* nioufw: Marionea 2.47 form */
u16 MA_DataReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pCfmt)
	WlMaDataReq*	pReq = (WlMaDataReq*)pReqt;
	LPWORK_PARAM	pWork = &wlMan->Work;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;
	LPHEAP_MAN		pHeapMan = &wlMan->HeapMan;
	LPTXFRM			pFrm;
	u32				camAdrs;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MA,(WL_DBG_MA_DATA_REQ));

	pFrm = (LPTXFRM)&pReq->frame;

	// FrameBody Length チェック
	if( pReq->frame.length > MAX_DATA_LENGTH )
	{
		DbgPrint("[Data.req Len overflow(%u)]\r\n",pReq->frame.length);
		return WL_CMDRES_INVALID_PARAM;
	}

	// CamAdrsの検索
	switch(pConfig->Mode)
	{
	case	WL_CMDLABEL_MODE_PARENT:
		camAdrs = CAM_Search(pFrm->Dot11Header.Adrs1);
		if( (camAdrs == CAM_NOT_FOUND) || (CAM_GetStaState(camAdrs) != STA_CLASS3) )
		{
			return WL_CMDRES_NOT_CLASS3_STA_FRAME;
		}
		break;

	default:
		// CamAdrsは接続先親機のCamAdrs
		camAdrs = pWork->APCamAdrs;
		break;
	}
	pFrm->FirmHeader.CamAdrs = camAdrs;

	// FrameTime
	pFrm->FirmHeader.FrameTime = wlMan->Work.IntervalCount;

	//------------------
	// MacHeader
	//------------------
	// Statusはゼロ
	// Reserved
	// RetryCountはゼロ
	// 送信速度
	if( LoadLow(&pFrm->MacHeader.Tx.rsv_AppRate) == 0 )
	{
		pFrm->MacHeader.Tx.Service_Rate = CAM_GetTxRate(camAdrs);
	}
	else
	{
		pFrm->MacHeader.Tx.Service_Rate = pFrm->MacHeader.Tx.rsv_AppRate;
		pFrm->MacHeader.Tx.rsv_AppRate  = 0;
	}

	//------------------
	// Dot11Header
	//------------------
	// FrameCtrl
	if( pFrm->FirmHeader.Length == 0 )
	{
		pFrm->Dot11Header.FrameCtrl.Data = (pWork->FrameCtrl | B_FC_NULL) & ~B_FC_WEP;
		// MPDU
		pFrm->MacHeader.Tx.MPDU = sizeof(pFrm->Dot11Header) + 4;	// 4:FCS
	}
	else
	{
		pFrm->Dot11Header.FrameCtrl.Data = pWork->FrameCtrl;
		// MPDU
		if( pConfig->WepMode == WL_CMDLABEL_WEP_NO )
		{
			pFrm->MacHeader.Tx.MPDU = sizeof(pFrm->Dot11Header) + pFrm->FirmHeader.Length + 4;	// 4:FCS
		}
		else
		{
			pFrm->MacHeader.Tx.MPDU = sizeof(pFrm->Dot11Header) + pFrm->FirmHeader.Length + 4 + 4 + 4;	// 4:FCS,4:IV,4:ICV
		}
	}

	switch(pConfig->Mode)
	{
	case	WL_CMDLABEL_MODE_PARENT:

		// Lengthはそのまま

		// Duration
		// SAをAdrs3へ
		WSetMacAdrs1(pFrm->Dot11Header.Adrs3,pFrm->Dot11Header.Adrs2);

		// BSSIDをAdrs2へ
		WSetMacAdrs1(pFrm->Dot11Header.Adrs2,pWork->BSSID);

		// Adrs1はそのまま

		// SeqCtrl

		// 送信へ
		if( camAdrs == 0 )
		{
			CAM_AddBcFrame( &pHeapMan->RequestCmd, pReq );

			// PSな子機があるとき、BCの送信はDTIM後
			if( (wlMan->CamMan.PowerMgtMode & ~wlMan->CamMan.NotClass3) == 0 )
			{
				TxqBroadCast();
			}
		}
		else
		{
			CAM_IncFrameCount(pFrm);
			MoveHeapBuf( &pHeapMan->RequestCmd, &pHeapMan->TxPri[QID_DATA], pReq );
			TxqPri(QID_DATA);
		}
		break;


	case	WL_CMDLABEL_MODE_CHILD:
	case	WL_CMDLABEL_MODE_HOTSPOT:
		//------------------
		// FirmHeader
		//------------------

		// Lengthはそのまま

		//------------------
		// Dot11Header
		//------------------

		// Duration
		// DAをAdrs3へ
		WSetMacAdrs1(pFrm->Dot11Header.Adrs3,pFrm->Dot11Header.Adrs1);

		// BSSIDをAdrs1へ
		WSetMacAdrs1(pFrm->Dot11Header.Adrs1,pWork->BSSID);

		// Adrs2はそのまま

		// SeqCtrl

		// 送信へ
		CAM_IncFrameCount(pFrm);
		MoveHeapBuf( &pHeapMan->RequestCmd, &pHeapMan->TxPri[QID_DATA], pReq );
		// Power-Save動作テスト用
		#if	(DEBUG)	
		if( DBG_TEST_OFF(TEST_WL_PS_8) )
		#endif
		{
			TxqPri(QID_DATA);
		}
		break;
	}

	return WL_CMDRES_OPERATING_MA;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MA_KeyDataReqCmd
// Description: Keyデータ送信関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
// 09/18/2003  Seyama  実体作成
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 MA_KeyDataReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlMaKeyDataReq*	pReq = (WlMaKeyDataReq*)pReqt;
	LPWORK_PARAM	pWork = &wlMan->Work;
	LPCONFIG_PARAM	pConfig  = &wlMan->Config;
	LPTX_CTRL		pTxCtrl = &wlMan->TxCtrl;
	u32				wlOperation = wlMan->WlOperation;
	LPTXFRM_MAC     pFrm;
	u32	pos;
	
	// For Debug
	DbgWlPutchar(B_WL_DBG_MA,(WL_DBG_MA_KEYDATA_REQ));
	DbgSetDDO(DDO_WL_MP,DDO_WL_MP_KEYDATA_REQ);

	// Confirmレングス設定
	pCfmt->header.length = 1;

	// モードチェック
	if( pConfig->Mode != WL_CMDLABEL_MODE_CHILD )
	{
		DbgClrDDO(DDO_WL_MP,DDO_WL_MP_KEYDATA_REQ);
		return WL_CMDRES_ILLEGAL_MODE;
	}
	
	// keyLength チェック
	if( pReq->length > MAX_KEYDATA_LENGTH )
	{
		DbgPrint("[C:KeyLen overflow(%u)]\r\n", pReq->length);
//		DumpMemory((u8*)pReqt,0x80,'W');
		DbgClrDDO(DDO_WL_MP,DDO_WL_MP_KEYDATA_REQ);
		return WL_CMDRES_INVALID_PARAM;
	}

	// 空き場所を探す
	if( pTxCtrl->Key[0].Busy   ) pos = 1;
	else							  pos = 0;
	if( pTxCtrl->Key[pos].Busy )
	{
		// Debug
		DbgWlPutchar(B_WL_DBG_MP, (WL_DBG_MA_KEY_NM));
		
		DbgSetDDO(DDO_WL_MP,DDO_WL_MP_KEYBUF_ERR_1);
		//DbgPutDDO(DDO_HOST_IF,DDO_ERR_K1);
		DbgWlPutchar(B_WL_DBG_WARNMSG, (WL_DBG_WARNMSG_K1));
		//DbgPutDDO(DDO_HOST_IF,DDO_0x0000);
		
		DbgClrDDO(DDO_WL_MP,DDO_WL_MP_KEYDATA_REQ|DDO_WL_MP_KEYBUF_ERR_1);
		return WL_CMDRES_NOT_ENOUGH_MEM;
	}
	
	if( *(vu16*)MREG_KEYIN_ADRS & TXQ_ENABLE )
	{
		DbgSetDDO(DDO_WL_MP,DDO_WL_MP_KEYBUF_ERR_2);
		//DbgPutDDO(DDO_HOST_IF,DDO_ERR_K2);
		DbgWlPutchar(B_WL_DBG_WARNMSG, (WL_DBG_WARNMSG_K2));
		//DbgPutDDO(DDO_HOST_IF,DDO_0x0000);
		
		DbgClrDDO(DDO_WL_MP,DDO_WL_MP_KEYDATA_REQ|DDO_WL_MP_KEYBUF_ERR_2);
		return WL_CMDRES_NOT_ENOUGH_MEM;
	}

	#if	(DEBUG)
	DbgSetDDO(DDO_WL_MP,DDO_WL_MP_KEYBUF_0<<pos);
	#endif

	// MACヘッダの初期化
	pFrm = (LPTXFRM_MAC)pTxCtrl->Key[pos].pMacFrm;
	pFrm->MacHeader.Tx.Status         = 0;
	pFrm->MacHeader.Tx.rsv_RetryCount = 0;
	pFrm->MacHeader.Tx.Service_Rate   = RF_RATE_2M;
	pFrm->MacHeader.Tx.MPDU           = sizeof(pFrm->Dot11Header) + pReq->length + 2 + 4;	// 2-wmHeader,4-FCS

	// 802.11ヘッダ初期化
	// Duration
	// FrameCtrl
	pFrm->Dot11Header.FrameCtrl.Data = FC_MPKEY;
	// BSSIDをAdrs1へ
	// SAをAdrs2
	// KeyDataAdrsをAdrs3へ
	WSetMacAdrs3(pFrm->Dot11Header.Adrs1,pWork->BSSID,pConfig->MacAdrs,(u16*)MPKEY_ADRS);

	// SeqCtrl

	// データ転送
	*(u16*)&pFrm->Body[0] = pReq->wmHeader;
	if( pReq->length != 0 )
	{
		DMA_Write( &pFrm->Body[2], pReq->keyDatap, pReq->length );
	}

	// MACバグ対策
	if( wlOperation & MAC_BUG_DESTROY_TXBUF )
	{
		u16	*pId = (u16*)( ((u32)&pFrm->Body[pReq->length+2] + 3) & 0xFFFFFFFC );
		*pId++   = DESTROY_TXBUF_ID0;
		*pId     = DESTROY_TXBUF_ID1;
	}

	// Flag on
	pTxCtrl->Key[pos].Busy = TRUE;
	pTxCtrl->Key[pos].InCount++;

	// 登録
	*(vu16*)MREG_KEYIN_ADRS = TXQ_ENABLE | SetMacTxAdrs(pFrm);


	DbgClrDDO(DDO_WL_MP,DDO_WL_MP_KEYDATA_REQ);

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MA_MpReqCmd
// Description: マルチポール開始関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
// 09/18/2003  Seyama  実体作成
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 MA_MpReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlMaMpReq*		pReq = (WlMaMpReq*)pReqt;
	WlMpKeyData*	pKeyData;
	LPTXMPFRM_MAC	pFrm;
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;
	LPHEAP_MAN		pHeapMan = &wlMan->HeapMan;
	LPTX_CTRL		pTxCtrl = (LPTX_CTRL)&wlMan->TxCtrl;
	u32				wlOperation = wlMan->WlOperation;
	u16	i,resume;
	u32	oneLen,x,pollCnt,delt,aid;
	u32 bDataUp = 1;
	u32	mp_time;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MA,(WL_DBG_MA_MP_REQ));

	// Confirmレングス設定
	pCfmt->header.length = 1;

	// モードチェック
	if( pConfig->Mode != WL_CMDLABEL_MODE_PARENT )
	{
		return WL_CMDRES_ILLEGAL_MODE;
	}

	// keyLength チェック
	#if	(DEBUG)
	if( (pReq->txop & 0x7FFF) > 4000 )
	{
		DbgPrint("[P:TXOP overflow(%04x)]\r\n",pReq->txop);
		return WL_CMDRES_INVALID_PARAM;
	}
	#endif

	// バッファは空いているか？
	if( pTxCtrl->Mp.Busy )
	{
//		*(vu16*)(MAC_REG_RBASE + 0x254)=0xFFFF;
		DbgPuts("[FlagBusy err]\r");
//		*(vu16*)(MAC_REG_RBASE + 0x254)=0x0000;
		return WL_CMDRES_NOT_ENOUGH_MEM;
	}

	#if	(DEBUG)
	if( *(vu16*)MREG_MP_ADRS & TXQ_ENABLE )
	{
		DbgPuts("MP Busy err\r");
		return WL_CMDRES_NOT_ENOUGH_MEM;
	}
	#endif

	// MACヘッダの初期化
	pFrm = (LPTXMPFRM_MAC)pTxCtrl->Mp.pMacFrm;

	// Rate固定
	//pReq->rate = RF_RATE_2M;

	// Resume対応
	if( pReq->resume & WL_CMDLABEL_MP_RESUME_EN )
	{
//		DbgPrint("[R:%x]",pReq->resume);
//		if( (pReq->resume & WL_CMDLABEL_MP_RESUME_RATE  ) == 0 ) pReq->rate       = pFrm->MacHeader.Tx.Rate;
		if( (pReq->resume & WL_CMDLABEL_MP_RESUME_TXOP  ) == 0 ) pReq->txop       = pTxCtrl->TXOP;
		if( (pReq->resume & WL_CMDLABEL_MP_RESUME_BITMAP) == 0 ) pReq->pollBitmap = pTxCtrl->RestBitmap;
		if( (pReq->resume & WL_CMDLABEL_MP_RESUME_TMPTT ) == 0 ) pReq->tmptt      = pTxCtrl->TMPTT;
		if( (pReq->resume & WL_CMDLABEL_MP_RESUME_DATA  ) == 0 )
		{
			pReq->dataLength = pTxCtrl->DataLength;
			bDataUp = 0;
		}
	}

	// FrameBody Length チェック
	if( pReq->dataLength > MAX_KEYDATA_LENGTH )
	{
		DbgPrint("[MP Data Len overflow(%u)]\r\n",pReq->dataLength);
		return WL_CMDRES_INVALID_PARAM;
	}

	#if	(DEBUG)
	if( DBG_TEST_ON(TEST_WL_MP_RESUME) )
	{
		if( pReq->resume & WL_CMDLABEL_MP_RESUME_EN )
		{
			DbgPutchar('R');
		}
		else
		{
			DbgPutchar('N');
		}
	}
	#endif

	// KeyData収集用バッファのサイズ計算
	// Pollする子機の数を数える
	for( i = 2, pollCnt = 0 ; i != 0 ; i <<= 1 )
	{
		if( pReq->pollBitmap & i ) pollCnt++;
	}

	// 1台当りの受信可能バイト数
	pTxCtrl->TXOP = pReq->txop;
	if( pReq->txop & WL_CMDLABEL_MP_TXOP_TIME )
	{
		// 時間指定
		pReq->txop &= 0x7FFF;
		
		// SHORT,2M
		oneLen = ((u32)pReq->txop - TXOP_NULL_2M_S) / 4;
		pFrm->Dot11Header.DurationID = MPACK_2M_S;

		// TXOPが足りない
		if( oneLen > 0x10000 )
		{
			return WL_CMDRES_INVALID_PARAM;
		}
	}
	else
	{
		u32	macBug_byte,macBug_us,macBug_dur;

		// MACバグ対策
		if( wlOperation & MAC_BUG_TXOP_REV )
		{
			macBug_byte = MACBUG_MP_DELT_TXOP_BYTE;
			macBug_us   = MACBUG_MP_DELT_TXOP_US;
			macBug_dur  = MACBUG_MP_DELT_DUR;
		}
		else
		{
			macBug_byte = 0;
			macBug_us   = 0;
			macBug_dur  = 0;
		}

		// データサイズ指定
		oneLen = pReq->txop + macBug_byte;

		// keyLength チェック
		if( oneLen > MAX_KEYDATA_LENGTH + MAX_WMHEADER_LENGTH + macBug_byte )
		{
			DbgPrint("[P:KeyLen overflow(%04x:%u)]\r\n",pReq->txop,oneLen);
			return WL_CMDRES_INVALID_PARAM;
		}

		// SHORT,2M
		pReq->txop = TXOP_NULL_2M_S + oneLen * TIME_BYTE_2M + macBug_us;
		pFrm->Dot11Header.DurationID = MPACK_2M_S + macBug_dur;
	}
	// SHORT,2M
	oneLen  = ((oneLen + 8 + 1)/2)*2;

	// MA-MPEND.Indicationバッファの確保
	pTxCtrl->pMpEndInd = (WlMaMpEndInd*)AllocateHeapBuf( &pHeapMan->TmpBuf,
		sizeof(WlMaMpEndInd) - sizeof(WlMpKey) + 10 + oneLen*pollCnt );
	//DbgPrint("[S:%u(%u:%u)]",sizeof(WlMaMpEndInd) - sizeof(WlMpKey) + 10 + oneLen*pollCnt,oneLen,pollCnt);
	if( (u32)pTxCtrl->pMpEndInd == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		DbgPuts("[MemEndInd err]\r");
		return WL_CMDRES_NOT_ENOUGH_MEM;
	}

	// Clear KeyBuffer
	#if	(DEBUG)
	WLLIB_DmaClear32((u32)&pTxCtrl->pMpEndInd->mpKey, 8+oneLen*pollCnt);
	#endif

	// Flag on
	pTxCtrl->Mp.Busy = TRUE;
	pTxCtrl->Mp.InCount++;

	// RxEnable
//	*(vu16*)MREG_MP_POWER_SEQ = 3;
//	DbgSetDDO(DDO_WL_MP,DDO_WL_MP_RXEN_WAIT);
//	WWaitus(1000);
//	DbgClrDDO(DDO_WL_MP,DDO_WL_MP_RXEN_WAIT);

	// MPのオープンチェック
	#if	(DEBUG)
	if( (*(vu16*)MREG_TXQ_MAP & TXQ_NBLOCK_MP) == 0 )
	{
		DbgSetDDO(DDO_WL_MP,DDO_WL_MP_BLOCK_ERR);
		DbgPuts(("MP Block err\r"));
		DbgClrDDO(DDO_WL_MP,DDO_WL_MP_BLOCK_ERR);
		*(vu16*)MREG_TXQ_OPEN = TXQ_OPEN_MP;
	}
	#endif

//	#if	(DEBUG)
//	if( pReq->pollBitmap == 0 )
//	{
//		DbgPrint("[NullPoll(%x)]",pReq->resume);
//	}
//	#endif

	// MP変数初期化
	pTxCtrl->TMPTT      = pReq->tmptt;
	pTxCtrl->SetKeyMap  = pReq->pollBitmap;
	pTxCtrl->GetKeyMap  = 0;
	pTxCtrl->DataLength = pReq->dataLength;
	pTxCtrl->RetryLimit = pReq->retryLimit;

	// MACヘッダの初期化
	pFrm->MacHeader.Tx.Status         = 0;
	pFrm->MacHeader.Tx.Status2        = pReq->pollBitmap;
	pFrm->MacHeader.Tx.rsv_RetryCount = 0;
	pFrm->MacHeader.Tx.Service_Rate   = RF_RATE_2M;
	pFrm->MacHeader.Tx.MPDU           = 24 + 2+2+ pReq->dataLength + 2 + 4;	// 24-Dot11,2-TXOP,2-Bitmap,2-wmHeader,4-FCS

	// Dot11ヘッダの初期化
	pFrm->Dot11Header.FrameCtrl.Data = FC_MP;
	pFrm->Dot11Header.DurationID    += (10+pReq->txop)*pollCnt;
	WSetMacAdrs3(pFrm->Dot11Header.Adrs1, (u16*)MP_ADRS, pWork->BSSID, pConfig->MacAdrs );

	// SeqCtrl
	if( (pReq->resume & WL_CMDLABEL_MP_RESUME_EN) && (pFrm->Dot11Header.SeqCtrl.Data != 0xFFFF) )
	{
		resume = TXQ_RESUME;
	}
	else
	{
		resume = 0;
		pFrm->Dot11Header.SeqCtrl.Data = 0xFFFF;
	}

	// FB
	pFrm->TXOP   = pReq->txop;
	pFrm->Bitmap = pReq->pollBitmap;
	
	// データ転送
	*(u16*)&pFrm->Body[0] = pReq->wmHeader;
	if( bDataUp )
	{
		if( pReq->dataLength != 0 )
		{
			DMA_Write( &pFrm->Body[2], pReq->datap, pReq->dataLength );
		}
	}

	// MACバグ対策
	if( wlOperation & MAC_BUG_DESTROY_TXBUF )
	{
		u16	*pId = (u16*)( ((u32)&pFrm->Body[pReq->dataLength+2] + 3) & 0xFFFFFFFC );
		*pId++   = DESTROY_TXBUF_ID0;
		*pId     = DESTROY_TXBUF_ID1;
	}

	// MA-MPEND.Indicationの内容設定
	pTxCtrl->pMpEndInd->header.code    = WL_CMDCODE_MA_MPEND_IND;
	pTxCtrl->pMpEndInd->header.length  = CalcIndMsgLength2(WlMaMpEndInd,(oneLen*pollCnt-sizeof(WlMpKeyData)));

	// ACKデータの初期化
	pTxCtrl->pMpEndInd->mpKey.bitmap  = pReq->pollBitmap;
	pTxCtrl->pMpEndInd->mpKey.count   = pollCnt;
	pTxCtrl->pMpEndInd->mpKey.length  = oneLen;
	pTxCtrl->pMpEndInd->mpKey.txCount = 0;

	// KeyData格納領域の初期化
	pKeyData = (WlMpKeyData*)pTxCtrl->pMpEndInd->mpKey.data;
	aid      = 1;
	for( i = 2 ; i != 0 ; i <<= 1,aid++ )
	{
		if( pReq->pollBitmap & i )
		{
			// カウンタクリア
			//pTxCtrl->NoResCnt[aid-1] = 0;

			// データ初期化
			pKeyData->length       = 0xFFFF;
			*(u16*)&pKeyData->rate = 0;
			ASSERT((u32)&pKeyData->rate & 1);
			//pKeyData->rate       = 0;
			pKeyData->noResponse   = 0;
			pKeyData->aid          = aid;

			// 次のアドレス設定
			pKeyData = (WlMpKeyData*)( (u32)pKeyData + oneLen );
		}
	}

	// TXOP設定
	*(vu16*)MREG_MP_TXOP = pReq->txop;

	// Durationの設定
	*(vu16*)MREG_MP_DUR  = pFrm->Dot11Header.DurationID;
//	DbgPrint("[Dur:%u]\r\n",pFrm->Dot11Header.DurationID);

	// TMPTT補正
	delt  = 0x10000ul - (u32)pReq->currTsf;

	#if	(DEBUG)
	i=*(vu16*)MREG_MP_TMPTT;
	if(i != 0 )
	{
		//DbgPutchar(('T'));
		DbgPutDDO(DDO_HOST_IF,DDO_ERR_TMPTT);
		DbgPrint("T %d\r\n",i);
		DbgPutDDO(DDO_HOST_IF,DDO_0x0000);
	}
	#endif

	// 1シーケンス時間送信モード?
	if( pReq->tmptt == 0 )
	{
		// MP-Sequence時間の計算
		mp_time  = TIME_PREAMBLE_SHORT + (28+4+pReq->dataLength+2) * TIME_BYTE_2M;	// MPフレームの時間
		mp_time += TIME_MAX_MP_BACKOFF + pReq->txop * pollCnt + MPACK_2M_S;			// バックオフとTXOPとMPACKの時間
		mp_time  = (mp_time + TIME_DELT_MP) / 10;									// MP補正と単位変換

		// Debug Signal
		DbgSetDDO(DDO_WL_PS,DDO_WL_PS_MPING);
		DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_MPING);
		DbgSetDDO(DDO_WL_MP,DDO_WL_MP_MPING);
//		DbgSetDDO(DDO_WL_TASK,DDO_WL_TASK_TEMP);

		// MP Resume用
		#if	(DEBUG)
		if( pReq->resume & TXQ_FLAG_MP_RESUME )
		{
			DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_MP_RESUME);
		}
		#endif

		// 割り込み禁止(時間が関係する部分のため全割り込み禁止)
		x = OS_DisableInterrupts();

		// 登録
		*(vu16*)MREG_MP_TMPTT = mp_time;
		*(vu16*)MREG_MP_ADRS  = TXQ_ENABLE | SetMacTxAdrs(pFrm) | resume;

		// 割り込み許可
		OS_RestoreInterrupts(x);
	}
	else
	{
		// 割り込み禁止(時間が関係する部分のため全割り込み禁止)
		x = OS_DisableInterrupts();
		delt  = ((delt + *(vu16*)MREG_TSF0) & 0xFFFF) / 10;
		if( delt + 3 < pReq->tmptt ) 
		{
			// Debug Signal
			DbgSetDDO(DDO_WL_PS,DDO_WL_PS_MPING);
			DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_MPING);
			DbgSetDDO(DDO_WL_MP,DDO_WL_MP_MPING);
	//		DbgSetDDO(DDO_WL_TASK,DDO_WL_TASK_TEMP);

			// MP Resume用
			#if	(DEBUG)
			if( pReq->resume & TXQ_FLAG_MP_RESUME )
			{
				DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_MP_RESUME);
			}
			#endif

			*(vu16*)MREG_MP_TMPTT  = pReq->tmptt - delt - 1;

			// 登録
			*(vu16*)MREG_MP_ADRS = TXQ_ENABLE | SetMacTxAdrs(pFrm) | resume;

			//DbgPutDDO(DDO_HOST_IF,pReq->tmptt);
			//DbgPutDDO(DDO_HOST_IF,(delt>>16));
			//DbgPutDDO(DDO_HOST_IF,delt);
			//DbgPutDDO(DDO_HOST_IF,*(vu16*)MREG_MP_TMPTT);
			//DbgPutDDO(DDO_HOST_IF,DDO_0x0000);
			// 割り込み許可
			OS_RestoreInterrupts(x);
		}
		else
		{
			// 割り込み許可
			OS_RestoreInterrupts(x);

	//		DbgPrint("[TMPTT err=%04x:%04x:%04x]\r\n", pReq->currTsf, delt, pReq->tmptt);

			//------------------------
			// TMPTTが足りない
			//------------------------
			// メモリの開放
			ReleaseHeapBuf( &pHeapMan->TmpBuf, pTxCtrl->pMpEndInd );

			// Flag off
			pTxCtrl->Mp.Busy = FALSE;
			pTxCtrl->Mp.InCount--;

			return WL_CMDRES_INVALID_PARAM;
		}
	}

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MA_TestDataReqCmd
// Description: テストデータ送信要求コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/22/2003  Seyama  Procedure created
// 09/29/2003  Seyama  MACのMPDU設定
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 MA_TestDataReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	#ifndef	ONLY_WL
	#if	(DEBUG)
	extern u16 PTstMaTxMode;
	#endif
	#endif
	WlMaDataReq*	pReq = (WlMaDataReq*)pReqt;
	LPTXFRM			pFrm;
	
	// Confirmレングス設定
	pCfmt->header.length = 1;

	// 連続データモード
	pReqt->header.code = CONTINUOUS_DATA_MODE;

	pFrm = (LPTXFRM)&pReq->frame;

	//------------------
	// FirmHeader
	//------------------
	pFrm->FirmHeader.CamAdrs = 0;

	//------------------
	// MacHeader
	//------------------
	// Statusはゼロ
	// Reserved
	// RetryCountはゼロ
	// 送信速度
	// MPDU
	pFrm->MacHeader.Tx.MPDU = pFrm->FirmHeader.Length;

	//------------------
	// Dot11Header
	//------------------
	// FrameCtrl
	// Duration
	// Adrs1はそのまま
	// SeqCtrl

	// 送信へ
	CAM_IncFrameCount(pFrm);
	MoveHeapBuf( &wlMan->HeapMan.RequestCmd, &wlMan->HeapMan.TxPri[QID_DATA], pReq );
	TxqPri(QID_DATA);

	#ifndef	ONLY_WL
	#if	(DEBUG)
	if(PTstMaTxMode==1)
	{
		//---送信キューブオープンレジスタ
		//Priority0のブロック解除
		*(vu16*)(MAC_REG_RBASE+0x104)= 0x0001;
	}
	#endif
	#endif

	return WL_CMDRES_SUCCESS;
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MA_ClrFrmReqCmd
// Description: 送信フレームクリアコマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/13/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 MA_ClrDataReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pCfmt)
	WlMaClrDataReq*	pReq = (WlMaClrDataReq*)pReqt;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MA,(WL_DBG_MA_CLRDATA_REQ));

	// Confirmレングス設定
	pCfmt->header.length = 1;

	// Clear Frames
	if( pReq->flag & WL_CMDLABEL_CLRDATA_KEYDATA )
	{
		ClearTxKeyData();
	}
	if( pReq->flag & WL_CMDLABEL_CLRDATA_MP )
	{
		ClearTxMp();
	}
	if( pReq->flag & WL_CMDLABEL_CLRDATA_DATA )
	{
		ClearTxData();
	}

	return WL_CMDRES_SUCCESS;
}



//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                      MA Confirm発行 関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: IssueMaDataConfirm
// Description: MA-Data.Confirmを送信
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 03/02/2004  Seyama   Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void IssueMaDataConfirm( LPHEAPBUF_MAN pBufMan, void* pBuf )
{
	WlMaDataReq*	pReq;
	WlMaDataCfm*	pCfm;

	// For Debug
	DbgWlPutchar(B_WL_DBG_MA,(WL_DBG_MA_DATA_CFM));

	// アドレス取得
	pReq = (WlMaDataReq*)pBuf;
	pCfm = (WlMaDataCfm*)WL_CalcConfirmPointer(pReq);

	#if(DEBUG)
	if( (pReq->header.code != pCfm->header.code) && (pReq->header.code != CONTINUOUS_DATA_MODE) )
	{
		DbgPrint("MaDataCfm code err(Req=%08x/%08x:%04x/%04x:%u)\r\n",pReq,pCfm,pReq->header.code, pCfm->header.code,pReq->header.length);
	}
	#endif

	// 連続データモード解除
	pReq->header.code   = pCfm->header.code;

	// メッセージ作成
	pCfm->header.length = CalcCfmMsgLength(WlMaDataCfm);
	pCfm->resultCode    = WL_CMDRES_SUCCESS;
	pCfm->txStatus      = pReq->frame.status;

	// 発行
	SendMessageToWmDirect( pBufMan, pReq );
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: IssueMaDataConfirm
// Description: MA-Data.Confirmを送信
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 03/02/2004  Seyama   Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#if	(DEBUG)
void* CalcReqAdrsFromFrame(void* pFrm)
{
	void* pBuf = (void*)((u32)pFrm - (sizeof(WlMaDataReq) - sizeof(WlTxFrame)));

	if( ((LPHEAPBUF_HEADER)pBuf)->BufID != HEAPBUF_ID )
	{
		DbgPrint("CalcReqAdrs err\r\n");
	}

	return pBuf;
}
#endif
