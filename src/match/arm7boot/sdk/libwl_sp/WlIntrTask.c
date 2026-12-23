//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library 割り込みタスク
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
//  04/02/2004	Seyama	 first
//
//======================== END OF FILE DESCRIPTION =============================
#define	__WLINTRTASK_C_
#define	__INSYSROM__

#include "WlSys.h"
#include "TaskMan.h"

#include "WlLib.h"
#include "MA.h"
#include "TxCtrl.h"
#include "RxCtrl.h"
#include "MAC.h"
#include "WlIntr.h"
#include "Compati.h"
#include "MA.h"
#include "WlIntrTask.h"
#include "WlOpe.h"

#if	(DEBUG)
//#include "Trace.h"
#include "DbgChar.h"
#include "SCmd.h"
#endif


#if	(DEBUG)
u32	bk_bnry;
u32	bk_length;
u16	bk_mpLastSeqCtrl;
#endif




//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                    割り込み関連タスク関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrTxBeaconTask
// Description: Beacon送信終了タスク			(INTR_TXBEACON_TASK_ID)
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
void WlIntrTxBeaconTask(void)
{
	// GameInfoの更新？
	if( wlMan->Work.bUpdateGameInfo )
	{
		UpdateGameInfoElement();
	}

	// MLME-BeaconSend.indの発行
	if( wlMan->Config.BcnTxRxIndMsg )
	{
		MLME_IssueBeaconSendIndication();
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrTxEndTask
// Description: 送信終了タスク				(INTR_TXEND_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/22/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WlIntrTxEndTask(void)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPTX_CTRL		pTxCtrl = &wlMan->TxCtrl;
	LPTXQ			pTxq;
	#if	(DEBUG)
	LPTXFRM		pFrm;
	#endif
	s32	i;

	for( i = 2 ; i >= 0 ; i-- )
	{
		pTxq = (LPTXQ)&pTxCtrl->Txq[i];

		if( ((*(vu16*)(MREG_TXQ + i*4) & TXQ_ENABLE) == 0) && (pTxq->Busy) )
		{
			#if	(DEBUG)
			pFrm = (LPTXFRM)GetMacTxAdrs(*(vu16*)(MREG_TXQ + i*4));
			if( (u32)pFrm != (u32)pTxq->pMacFrm )
			{
				DbgPrint("Missmatch TxEnd Pri %u[%08x:%08x]\r\n", i, (u32)pFrm, (u32)pTxq->pMacFrm);
				ASSERT((TRUE));
			}
			#endif

			if( pTxq->pFrm != NULL )
			{
				// Status 設定
				pTxq->pFrm->MacHeader.Tx.Status        = pTxq->pMacFrm->MacHeader.Tx.Status;
				pTxq->pFrm->Dot11Header.FrameCtrl.Data = pTxq->pMacFrm->Dot11Header.FrameCtrl.Data;

				if( pTxq->pMacFrm->Dot11Header.FrameCtrl.Data & B_FC_WEP )
				{
					// 暗号停止バグ対策
					#if(EMU_MACREG == 0)
					if( wlMan->WlOperation & MAC_BUG_WEP )
					{
						u16* pIcv = (u16*)( ((u32)&pTxq->pMacFrm->Dot11Header + pTxq->pMacFrm->MacHeader.Tx.MPDU - 8 + 1) & 0xFFFFFFFE );

						if( (pIcv[0] == 0) && (pIcv[1] == 0) )
						{
							u16		delt = pWork->IntervalCount - pTxq->pFrm->FirmHeader.FrameTime;
							DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_WEP_ERR);

							// 暗号ブロックリセット
							*(vu16*)MREG_WEP_CONFIG = 0x0000;
							*(vu16*)MREG_WEP_CONFIG = 0x8000;

							// カウンタ
							pWork->WepErrCount++;

							// LifeTime確認
							if( delt > pWork->FrameLifeTime )
							{
								// Queueのリセット
								//ResetTxqPri(i);

								// Status 設定
								pTxq->pFrm->MacHeader.Tx.Status = 2;
								DbgPrint("[TO-3]");

								// 送信後処理
								pTxq->OutCount++;
								pTxCtrl->TimeOutFrm++;
								(*pTxq->pEndFunc)(pTxq->pFrm,1);
							}
							else
							{
								// 再送
								pTxq->pFrm->MacHeader.Tx.rsv_RetryCount  = 0;
								*(vu16*)(MREG_TXQ + i*4) |= TXQ_ENABLE;
							}

							// Msg
//							DbgWlPrint(B_WL_DBG_ERRMSG,"Restart WEP(Tx)\r\n");
							DbgWlPutchar(B_WL_DBG_ERRMSG,'T');
							DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_WEP_ERR);

							// 次のキューへ
							continue;
						}
					}
					#endif	// EMU_MACREG == 0

					// Set RetryCount
					pTxq->pFrm->MacHeader.Tx.rsv_RetryCount += LoadLow(&pTxq->pMacFrm->MacHeader.Tx.rsv_RetryCount);
				}
				else
				{
					// Set RetryCount
					pTxq->pFrm->MacHeader.Tx.rsv_RetryCount  = LoadLow(&pTxq->pMacFrm->MacHeader.Tx.rsv_RetryCount);
				}

				#if	(DEBUG)
				if( pTxq->pFrm->MacHeader.Tx.Status == 0 )
				{
					DbgPrint("TxStatus == 0\r\n");
//					void DumpMemory2(u8*,u32,u32,u32);
//					DumpMemory2((u8*)pTxq->pMacFrm, 0x80, 'W', 16);
//					DumpMemory2((u8*)pTxq->pFrm, 0x80, 'W', 16);
				}
				#endif

				// 送信後処理
				pTxq->OutCount++;
				(*pTxq->pEndFunc)(pTxq->pFrm,2);
			}
			else
			{
				// 送信後処理
				pTxq->OutCount++;
				(*pTxq->pEndFunc)((LPTXFRM)pTxq->pMacFrm,3);
			}


			DbgClrDDO(DDO_WL_PS2,DDO_WL_PS2_TXQ0<<i);
			DbgClrDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_TXQ0<<i);
		}
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrRxEndTask
// Description: 受信終了タスク			(INTR_RXEND_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/22/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WlIntrRxEndTask(void)
{
	LPRX_CTRL	pRxCtrl = &wlMan->RxCtrl;
	LPHEAP_MAN	pHeapMan = &wlMan->HeapMan;
	LPRXFRM_MAC	pMFrm;
	LPRXFRM		pFrm;
	u32			bnry,curr,length,status,i,bRelease,next_bnry;

	for(i=0 ; ; i++)
	{
		bnry = *(vu16*)MREG_RXBUF_BNR;
		curr = pRxCtrl->wlCurr;

		// 空チェック
		if( bnry == curr ) break;

		// Curr エラー
		#if	(DEBUG)
		if( (curr >= (*(vu16*)MREG_RXBUF_END-(MAC_MEM_BASE&0xFFFF))/2) ||
			(curr <  (*(vu16*)MREG_RXBUF_STR-(MAC_MEM_BASE&0xFFFF))/2) )
		{
			DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_CURROVRRING);
			DbgPrint("CURR over ring.(%x->%x->%x:%x)\r\n",(*(vu16*)MREG_RXBUF_STR-(MAC_MEM_BASE&0xFFFF))/2,curr,(*(vu16*)MREG_RXBUF_END-(MAC_MEM_BASE&0xFFFF))/2,*(vu16*)MREG_RXBUF_CUR);
			DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_CURROVRRING);
			DbgTerminateMac(TERMINATE_MAC_MACSTOP);
		}
		#endif

		// フレームアドレス計算
		pMFrm  = (LPRXFRM_MAC)GetMacRxAdrs(bnry);

		// 次のBNRY取得
		next_bnry = *(u16*)AdjustRingPointer(&pMFrm->MacHeader.Rx.NextBnry);

		// エラーフレーム？
		if( pMFrm->MacHeader.Rx.Status == 0xFFFF )
		{
			DbgPrint("Skip[%x]\r\n",bnry);

			*(vu16*)MREG_RXBUF_BNR = next_bnry;
			continue;
		}

		// Length取得
		length = *(u16*)AdjustRingPointer(&pMFrm->MacHeader.Rx.MPDU);

		// フレームの取り出し
		pFrm = TakeoutRxFrame(pMFrm,length);
//		UpdateRxBufBnry(bnry,length);
		*(vu16*)MREG_RXBUF_BNR = next_bnry;

		// メモリアロケーションエラー
		if( (u32)pFrm == HEAPBUF_NOT_ENOUGH_MEMORY )
		{
			#if	(DEBUG)
			DbgSetDDO(DDO_WL_INT,DDO_WL_INT_RXHEAPOVF);
			DbgPrint("RxIntrAllocErr[%u:%04x:%04x:%04x]\r\n",length,curr,bnry,next_bnry);
			DbgClrDDO(DDO_WL_INT,DDO_WL_INT_RXHEAPOVF);
//			DbgTerminateMac(TERMINATE_MAC_SNAPSHOT);
			#endif
			if( (pMFrm->MacHeader.Rx.Status & RXSTS_FRAME_TYPE_MASK) == RXSTS_MP )
			{
				SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY_RXMP);
			}
			else
			{
				SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY_RXFRM);
			}
			continue;
		}

		if( wlMan->WlOperation & MAC_BUG_WEP )
		{
			if( pFrm->Dot11Header.FrameCtrl.Data & B_FC_WEP )
			{
				// Clear Flag
				pRxCtrl->IcvOkCntFlag = 0;
			}
		}

		// ステータスの読み込み
		status = pFrm->MacHeader.Rx.Status;

		//-----------------------------------
		// 取り出した受信フレームに対する処理
		//-----------------------------------
		bRelease = TRUE;
		// Defragment ?
		if( status & RXSTS_INCOMPLETE )
		{
			if( (pFrm->Dot11Header.FrameCtrl.Bit.MoreFrag == 1) ||
				(pFrm->Dot11Header.SeqCtrl.Bit.FragNum != 0) )
			{
				bRelease = FALSE;
				MoveHeapBuf( &pHeapMan->TmpBuf, &pHeapMan->Defrag, CalcReqAdrsFromFrame(pFrm) );
				AddTask( TASK_NORMAL_PRIORITY, DEFRAG_TASK_ID );
			}
			#if	(DEBUG)
			else
			{
				DbgPrint("Rx Fragment err\r\n");
			}
			#endif
		}
		else
		{
//			DbgSetDDO(DDO_WL_INT, (status & RXSTS_FRAME_TYPE_MASK)<<8);
			switch(status & RXSTS_FRAME_TYPE_MASK)
			{
			case	RXSTS_DATA:
				// 通常データ
				if( (pFrm->Dot11Header.FrameCtrl.Data & (BM_FC_PROTVER | BM_FC_TYPE)) == TYPE_DATA*B_FC_TYPE )
				{
					bRelease = FALSE;
					MoveHeapBuf( &pHeapMan->TmpBuf, &pHeapMan->RxData, CalcReqAdrsFromFrame(pFrm) );
					AddTask( TASK_NORMAL_PRIORITY, RXDATA_TASK_ID );
				}
				#if	(DEBUG)
				else
				{
					DbgPrint("Rx Data Fc err(%04x)\r\n",pFrm->Dot11Header.FrameCtrl.Data);
				}
				#endif
				break;
				
			// Beacon
			case	RXSTS_BEACON:
				
				// Beaconの場合、すぐに処理
				if( pFrm->Dot11Header.FrameCtrl.Data == FC_BEACON )
				{
					DbgSetDDO(DDO_WL_PSPOLL,DDO_WL_PSPOLL_RXBEACON);
					DbgSetDDO(DDO_WL_MP,DDO_WL_MP_RXBEACON);
					RxBeaconFrame((LPBEACON_FRAME)pFrm);
					DbgClrDDO(DDO_WL_PSPOLL,DDO_WL_PSPOLL_RXBEACON);
					DbgClrDDO(DDO_WL_MP,DDO_WL_MP_RXBEACON);
				}
				#if	(DEBUG)
				else
				{
					DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
					DbgPrint("Rx BcnFc err(%04x)\r\n",pFrm->Dot11Header.FrameCtrl.Data);
					DumpMemory((u8*)pMFrm,0x40,'W');
					DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
				}
				#endif
				break;

			// Man/Ctrl
			case	RXSTS_MAN:
				if( (pFrm->Dot11Header.FrameCtrl.Data & (BM_FC_PROTVER | BM_FC_TYPE)) == TYPE_MANAGEMENT*B_FC_TYPE )
				{
					bRelease = FALSE;
					MoveHeapBuf( &pHeapMan->TmpBuf, &pHeapMan->RxManCtrl, CalcReqAdrsFromFrame(pFrm) );
					AddTask( TASK_HIGH_PRIORITY, RXMANCTRL_TASK_ID );
				}
				#if	(DEBUG)
				else
				{
					DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
					DbgPrint("MAN Fc Err(%04x)\r\n",pFrm->Dot11Header.FrameCtrl.Data);
					DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
				}
				#endif
				break;

			// PS-Poll
			case	RXSTS_PSPOLL:
				if( (pFrm->Dot11Header.FrameCtrl.Data & 0xE7FF) == FC_PSPOLL )
				{
					bRelease = FALSE;
					MoveHeapBuf( &pHeapMan->TmpBuf, &pHeapMan->RxManCtrl, CalcReqAdrsFromFrame(pFrm) );
					AddTask( TASK_HIGH_PRIORITY, RXMANCTRL_TASK_ID );
				}
				#if	(DEBUG)
				else
				{
					DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
					DbgPrint("PS-Poll Fc Err(%04x)\r\n",pFrm->Dot11Header.FrameCtrl.Data);
					DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
				}
				#endif
				break;

			// KeyData
			case	RXSTS_KEY:
			case	RXSTS_NULLKEY:
				if( (pFrm->Dot11Header.FrameCtrl.Data & 0xE7BF) == FC_MPKEY )
				{
					RxKeyDataFrame(pFrm);
				}
				#if	(DEBUG)
				else
				{
					DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
					DbgPrint("KeyData Fc Err(%04x)\r\n",pFrm->Dot11Header.FrameCtrl.Data);
					DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
				}
				#endif
				break;

			// MP
			case	RXSTS_MP:
				// FrameCtrlチェック
				if( (pFrm->Dot11Header.FrameCtrl.Data & 0xE7FF) == FC_MP )
				{

					#if	(DEBUG)
					/*if( (((((WlRxMpFrame*)pFrm)->bitmap) & (0x0001 << wlMan->Work.AID)) != 0) &&
						(*(vu16*)MREG_KEYIN_ADRS & TXQ_ENABLE) )
					{
						DbgPuts("Key Clr err\r");
					}*/
					bk_mpLastSeqCtrl = *(vu16*)MREG_MP_LAST_SEQCTRL;
					/*if( bk_mpLastSeqCtrl != pFrm->Dot11Header.SeqCtrl.Data )
					{
						DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_RXMP_SEQERR);
						DbgPrint("Rx MP Last Seq Warning(%04x:%04x)\r\n", bk_mpLastSeqCtrl, pFrm->Dot11Header.SeqCtrl.Data);
						DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_RXMP_SEQERR);
					}*/
					#endif
					DbgSetDDO(DDO_WL_MP,DDO_WL_MP_RX_MP);
					DbgSetDDO(DDO_WL_PS,DDO_WL_PS_RX_MP);
					DbgSetDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_RXMP);

					// KeyData送信完了のチェック
					/*
					if( (wlMan->WlOperation & MAC_BUG_DIFF_CURR) == 0 )
					{
						LPTX_CTRL pTxCtrl = &wlMan->TxCtrl;
							 if( (pTxCtrl->Key[0].Busy) && (pTxCtrl->Key[0].pMacFrm->MacHeader.Tx.Status & TXSTS_FINISH) ) TxEndKeyData(&pTxCtrl->Key[0]);
						else if( (pTxCtrl->Key[1].Busy) && (pTxCtrl->Key[1].pMacFrm->MacHeader.Tx.Status & TXSTS_FINISH) ) TxEndKeyData(&pTxCtrl->Key[1]);
						else
						{
							DbgWlPutchar(B_WL_DBG_MP, (WL_DBG_TX_MP_NULL));
							wlMan->Counter.multiPoll.txNull++;
						}
					}
					*/

					// Power-Save動作テスト用
					#if	(DEBUG)
					if( DBG_TEST_ON(TEST_WL_PS_5) )
					{
						DbgSetDDO(DDO_WL_PS,DDO_WL_PS_TEST);
						*(vu16*)MREG_SET_POWER = PWR_STS_ACTIVE;
						DbgPrint("[PA]");
						DbgClrDDO(DDO_WL_PS,DDO_WL_PS_TEST);
					}
					else if( DBG_TEST_ON(TEST_WL_PS_6) )
					{
						DbgSetDDO(DDO_WL_PS,DDO_WL_PS_TEST);
						*(vu16*)MREG_SET_POWER = PWR_STS_SLEEP;
						DbgPrint("[PS]");
						DbgClrDDO(DDO_WL_PS,DDO_WL_PS_TEST);
					}
					#endif

					// PowerSave
					// MPACK受信後PowerSave状態に移行するため、現在の状態がPSであれば再設定する
					if( wlMan->Work.PowerState == (PWRSTS_PS>>1) )
					{
						#if	(DEBUG)
						WSetPowerState(PWRSTS_PS);
						#else
						*(vu16*)MREG_SET_POWER = PWRSTS_PS;
						#endif
					}

					// MultiPoll受信処理
					wlMan->Counter.multiPoll.rxMp++;
					bRelease = RxMpFrame(pFrm);

					#if	(DEBUG)
					if( bRelease == 2 )
					{
						DbgPuts(("\r"));
						DumpMemory((u8*)pMFrm,0x40,'W');
					}
					#endif

					DbgClrDDO(DDO_WL_MP,DDO_WL_MP_RX_MP);
					DbgClrDDO(DDO_WL_PS,DDO_WL_PS_RX_MP);
					DbgClrDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_RXMP);
				}
				#if	(DEBUG)
				else
				{
					DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
					DbgPrint("MP Fc Err(%04x)\r\n",pFrm->Dot11Header.FrameCtrl.Data);
					DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
				}
				#endif
				break;

			// MPACK
			case	RXSTS_MPACK:
				// FrameCtrlチェック
				if( (pFrm->Dot11Header.FrameCtrl.Data & 0xE7FF) == FC_MPACK )
				{
					DbgSetDDO(DDO_WL_PS,DDO_WL_PS_RX_MPACK);
					DbgSetDDO(DDO_WL_MP,DDO_WL_MP_RX_MPACK);
					DbgWlPutchar(B_WL_DBG_MP, (WL_DBG_RX_MP_ACK));
					wlMan->Counter.multiPoll.rxMpAck++;
					bRelease = RxMpAckFrame(pFrm);
					DbgClrDDO(DDO_WL_PS,DDO_WL_PS_RX_MPACK);
					DbgClrDDO(DDO_WL_MP,DDO_WL_MP_RX_MPACK);
				}
				#if	(DEBUG)
				else
				{
					DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
					DbgPrint("MPACK Fc Err(%04x)\r\n",pFrm->Dot11Header.FrameCtrl.Data);
					DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
				}
				#endif
				break;

			default:
				#if	(DEBUG)
				DbgPrint("[Not Imp Rx Type:%08x:%x]\r\n",(u32)pMFrm,status);
				DumpMemory((u8*)pFrm,0x40,'W');
				#endif
				break;
			}
//			DbgClrDDO(DDO_WL_INT, (status & RXSTS_FRAME_TYPE_MASK)<<8);
		}

		// 破棄
		if(bRelease)
		{
			ReleaseHeapBuf( &pHeapMan->TmpBuf, CalcReqAdrsFromFrame(pFrm) );
		}

		// Clear Headers
		if( wlMan->WlOperation & MAC_BUG_DIFF_CURR )
		{
			u16*	pClr = (u16*)pMFrm;
			u32		j;

			for( j = 0 ; j < 7 ; j++ )
			{
				if( (u32)pClr >= (MAC_MEM_BASE + MBUF_MAC_RX_END) )
				{
					pClr = (u16*)( (u32)pClr - (u32)wlMan->Work.Ofst.RxBuf.Size );
				}
				*pClr++ = 0xFFFF;
			}
		}
	}
//	DbgPrint(("{%u}",i));
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrRxEndTask
// Description: 受信終了タスク
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/22/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WlIntrMpEndTask(void)
{
	LPTX_CTRL	pTxCtrl = &wlMan->TxCtrl;
	u32	cnt;
	#if	(DEBUG)
	u16	seqnum;
	#endif

	// フラグ確認
	if( pTxCtrl->Mp.Busy == 0 ) return;

	// 今回取得したKeyListを保存
//	pTxCtrl->MpSeqNum  = *(u16*)MREG_MP_SEQNUM;
//	DbgPrint("[MP_RES:%04x]",pTxCtrl->GetKeyMap);
	// 今回取得したすべてのKeyDataを集められているか？
	if( pTxCtrl->pMpEndInd->mpKey.bitmap != pTxCtrl->Mp.pMacFrm->MacHeader.Tx.Status2 )
	{
		// 集っていないので受信バッファから取り出す
		WlIntrRxEndTask();
		#if	(DEBUG)
		if(  pTxCtrl->pMpEndInd->mpKey.bitmap != pTxCtrl->Mp.pMacFrm->MacHeader.Tx.Status2 )
		{
			extern u32 MpBufErrCnt;
//			*(vu16*)MREG_CMD = 0;

			DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_MPEND_BUFERR);

			MpBufErrCnt++;

			//DbgPutDDO(DDO_HOST_IF,DDO_ERR_MPEND_BUF);
			DbgPrint("MP End Buf err(F=%04x:M=%04x[%04x][%04x])\r\n",pTxCtrl->pMpEndInd->mpKey.bitmap,pTxCtrl->Mp.pMacFrm->MacHeader.Tx.Status2,*(vu16*)MREG_RXBUF_CUR,pTxCtrl->Mp.pMacFrm->Dot11Header.SeqCtrl.Data);
			if( pTxCtrl->Mp.pMacFrm->MacHeader.Tx.Status2 & (~wlMan->CamMan.UseAidMap) )
			{
				DumpMemory((u8*)pTxCtrl->Mp.pMacFrm,0x40,'W');
			}
			//DbgPutDDO(DDO_HOST_IF,DDO_0x0000);
//			DbgPrint("CUR:%04x->%04x\r\n",str_mpcurr,*(vu16*)MREG_RXBUF_CUR);
//			DbgPrint("Collected KeyData\r\n");
//			DbgPrint("SetKeyMap:%x\r\n",pTxCtrl->SetKeyMap);		// 要求したKeyのマップ
//			DbgPrint("GetKeyMap:%x\r\n",pTxCtrl->GetKeyMap);		// 取得したKeyのマップ
			DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_MPEND_BUFERR);
//			DbgTerminateMac(TERMINATE_MAC_MACSTOP);

//			DumpMemory((u8*)pTxCtrl->pMpKey,0x80,'W');
//			return;

			/******************/
			/*  MAC BUG Patch */
			/******************/
//			pTxCtrl->Mp.pMacFrm->MacHeader.Tx.Status2 = pTxCtrl->pMpKey->bitmap;
		}
		#endif
	}
//			DbgPuts(("MP End\r"));
//			DumpMemory((u8*)pTxCtrl->pMpKey, 0x80, 'W');

	// カウント設定
/*	{
		WlMpKeyData*	pKeyData = (WlMpKeyData*)pTxCtrl->pMpKey->data;
		u16	i,j;

		WUpdateMpCounter(pTxCtrl->SetKeyMap);

		for( i = 2,j = 0 ; i != 0 ; i <<= 1,j++ )
		{
			if( pTxCtrl->SetKeyMap & i )
			{
				// カウント設定
				if( pKeyData->noResponse != pTxCtrl->NoResCnt[j] )
				{
					DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_MP_CNT_MISSMATCH);
					//DbgPrint("[%u:%u]",pKeyData->noResponse,pTxCtrl->NoResCnt[j]);
					DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_MP_CNT_MISSMATCH);
				}
				pKeyData->noResponse = pTxCtrl->NoResCnt[j];

				// 次のアドレス設定
				pKeyData = (WlMpKeyData*)( (u32)pKeyData + (u32)pTxCtrl->pMpKey->length );
			}
		}
	}
*/

	// Resume SeqNumチェック
	#if	(DEBUG)
	{
		seqnum = pTxCtrl->Mp.pMacFrm->Dot11Header.SeqCtrl.Bit.SeqNum;

		if( *(vu16*)MREG_MP_ADRS & TXQ_RESUME )
		{
			// Resume MPでSeqNumが前と違う→エラー
			if( pTxCtrl->BkSeqNum != seqnum )
			{
				DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_RESUME_SEQ_ERR);
				DbgPrint("[Resume SeqNum err:%04x->%04x]\r\n", pTxCtrl->BkSeqNum, seqnum);
				seqnum = pTxCtrl->BkSeqNum;
				pTxCtrl->Mp.pMacFrm->Dot11Header.SeqCtrl.Data = seqnum;
				DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_RESUME_SEQ_ERR);
			}
		}
		else
		{
			// New MPでSeqNumが前と同じ→エラー
			if( pTxCtrl->BkSeqNum == seqnum )
			{
				DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_RESUME_SEQ_ERR);
				DbgPrint("[New MP SeqNum err:%04x]\r\n",seqnum);
				DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_RESUME_SEQ_ERR);
			}
		}
		pTxCtrl->BkSeqNum = seqnum;
	}
	#endif

	// カウント
	cnt = LoadLow(&pTxCtrl->Mp.pMacFrm->MacHeader.Tx.rsv_RetryCount);
	if(cnt)	wlMan->Counter.multiPoll.txMp += cnt;
	else    wlMan->Counter.multiPoll.txMp ++;

	pTxCtrl->Mp.OutCount++;

	// errBitmapの設定
	pTxCtrl->pMpEndInd->mpKey.errBitmap = pTxCtrl->pMpEndInd->mpKey.bitmap ^ pTxCtrl->Mp.pMacFrm->MacHeader.Tx.Status2;

	// 残りBitmap
	pTxCtrl->RestBitmap = pTxCtrl->pMpEndInd->mpKey.bitmap;

	// Flag off
	pTxCtrl->Mp.Busy = FALSE;

	// 子機が居ないときにMPをした場合はActiveZoneのみActiveになるように設定
	if( wlMan->Work.TmpttPs )
	{
		WDisableTmpttPowerSave();
	}

	// MA-MPEND.indicationの発行
	SendMessageToWmDirect( &wlMan->HeapMan.TmpBuf, pTxCtrl->pMpEndInd );
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SetParentTbttTxqTask
// Description: 親機のTBTT送信キューイングタスク	(PARENT_TBTT_TXQ_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 05/18/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void SetParentTbttTxqTask(void)
{
	LPHEAP_MAN	pHeapMan = &wlMan->HeapMan;

	#if	(DEBUG)
	if( *(vu16*)MREG_DTIM_COUNT > wlMan->Work.DTIMPeriod )
	{
		DbgPrint("DTIM Count err(%u/%u)\r\n",*(vu16*)MREG_DTIM_COUNT,wlMan->Work.DTIMPeriod);
	}
	#endif

	// DTIM?
	if( (*(vu16*)MREG_DTIM_COUNT == 0) &&
		(GetHeapBufCount(&pHeapMan->TxPri[QID_BROADCAST]) != 0) )
	{
		TxqOpen(TXQ_OPEN_TXQ2);
		TxqPri(QID_BROADCAST);
	}
	else
	{
		// 接続子機がすべてACTIVE？
		if( (wlMan->CamMan.PowerMgtMode & ~wlMan->CamMan.NotClass3) == 0 )
		{
			TxqOpen(TXQ_OPEN_TXQ2);

			if( GetHeapBufCount(&pHeapMan->TxPri[QID_BROADCAST]) != 0 )
			{
				TxqPri(QID_BROADCAST);
			}
		}

		// Open Pri1 & 0
		TxqOpen(TXQ_OPEN_TXQ1|TXQ_OPEN_TXQ0);
		if( GetHeapBufCount(&pHeapMan->TxPri[QID_MANCTRL]) != 0 ) TxqPri(QID_MANCTRL);
		if( GetHeapBufCount(&pHeapMan->TxPri[QID_DATA   ]) != 0 ) TxqPri(QID_DATA);
	}
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                       ローカル関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: TakeoutRxFrame
// Description: 受信フレームをヒープバッファへ取り出す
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
static LPRXFRM TakeoutRxFrame(LPRXFRM_MAC pMFrm, u32 length)
{
	LPRXPACKET	pPacket;
	LPRXFRM		pFrm;

	DbgSetDDO(DDO_WL_INT, DDO_WL_INT_RXFRAME);

	// メモリ確保
	pPacket = (LPRXPACKET)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, length+sizeof(WlCmdHeader)+sizeof(MAC_HEADER)+sizeof(FIRM_HEADER)+sizeof(WlCmdCfm) );

	if( (u32)pPacket == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		#if	(DEBUG)
		u32 App_CheckHeapBuf(u32 bDisp);
		void DispHeapBufMan(void);
		#endif
		DbgClrDDO(DDO_WL_INT, DDO_WL_INT_RXFRAME);
		//DbgPutDDO(DDO_HOST_IF, 0xff12);
		//DbgPutDDO(DDO_HOST_IF, 0);
		//DbgPrint("[HeapOvf(%u:%d)]",length,OS_CheckHeap(wlMan->HeapMan.HeapInfo.func.os.id, wlMan->HeapMan.HeapInfo.func.os.heapHandle));
		#if	(WL_USE_EXT_HEAPBUF)
		DbgPrint("HO(%u)",length);
		#if	(DEBUG)
		App_CheckHeapBuf(TRUE);
		DispHeapBufMan();
		#endif
		#else
		DbgPrint("HO(%u:%d)",length,OS_CheckHeap(wlMan->HeapMan.HeapInfo.func.os.id, wlMan->HeapMan.HeapInfo.func.os.heapHandle));
		#endif
		return (LPRXFRM)HEAPBUF_NOT_ENOUGH_MEMORY;
	}
	pFrm = (LPRXFRM)&pPacket->frame;

	DbgSetDDO(DDO_WL_INT, DDO_WL_INT_RXDMA);

	// DMA Copy
	DMA_Read( (void *)&pFrm->MacHeader, (void *)pMFrm, length+sizeof(MAC_HEADER) );

	#if	(DEBUG)
	StoreHigh(&pFrm->MacHeader.Rx.rsv_RSSI, LoadHigh(&pFrm->MacHeader.Rx.Service_Rate));
	#endif
	pFrm->FirmHeader.Length    = length - 24;	// 24:Dot11Header
	StoreHigh(&pFrm->MacHeader.Rx.Service_Rate, LoadLow(&pFrm->MacHeader.Rx.rsv_RSSI));
	
	DbgClrDDO(DDO_WL_INT, DDO_WL_INT_RXDMA|DDO_WL_INT_RXFRAME);

	return pFrm;
}

