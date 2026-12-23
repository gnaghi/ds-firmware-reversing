/* nioufw: Marionea 2.60 source; KeyAlarm uses guarded with NIOUFW_WL_NO_KEY_ALARM (firmware WL has no KeyAlarm, see include/wl/Param.h). */
//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library 割り込み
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
//  10/02/2003  Seyama   テスト割り込み削除
//
//======================== END OF FILE DESCRIPTION =============================
#define	__WLINTR_C_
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
#include "WlOpe.h"

#if	(DEBUG)
//#include "Trace.h"
#include "DbgChar.h"
#include "SCmd.h"
#endif

#if	(DEBUG)
extern u32	bk_bnry;
extern u32	bk_length;
extern u16	bk_mpLastSeqCtrl;
#endif

#if	(DEBUG)
u32	wlRxCrcOkIntrCnt;
u32	wlRxIcvResetCnt;
#endif

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                       割り込みハンドラ
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntr
// Description: 割り込みハンドラ
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
// 09/29/2003  Seyama  無限ループバグ修正
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WlIntr(void)
{
	u32	isr;
#if	(DEBUG)
	u32	i;
#endif

	// ロック処理
	#ifdef	SDK_TEG
	if( wlMan->bUnLocked )
	{
		OS_LockCartridge(wlMan->lockID);
	}
	#endif

#if	(DEBUG)
	DbgSetDDO(DDO_WL_TASK,DDO_WL_TASK_INT_WL);
//	DbgSetDDO(DDO_HOST_IF,0xF000);		//Debug DDO//
	//TraceMac();

	for(i=0;;i++)
	{
		// Loop チェック
		if( i == 8 )
		{
//			DumpMACRegister(0xFFFFFFFF,2);
			DbgPrint("WlIntr lp(%04x)\r\n",isr);
		}
		else if( i > 8 )
		{
			DbgPrint("(%u:%04x)",i,isr);
		}
#else
	while(1)
	{
#endif
		isr = *(vu16*)MREG_ISR & *(vu16*)MREG_IMR;
		if( isr == 0 ) break;

		if( isr & MISR_START_TX	 ) WlIntrStartTx();			// 送信開始割り込み
		if( isr & MISR_START_RX	 ) WlIntrStartRx();			// 受信開始割り込み
		if( isr & MISR_PRE_TBTT	 ) WlIntrPreTbtt();			// TBTT直前割り込み
		if( isr & MISR_TBTT		 ) WlIntrTbtt();			// TBTT割り込み
		if( isr & MISR_ACTEND	 ) WlIntrActEnd();			// ActiveZone終了割り込み

		if( isr & MISR_RF_WAKEUP ) WlIntrRfWakeup();		// RF Wakeup割り込み
		if( isr & MISR_TXERR	 ) WlIntrTxErr();			// 送信エラー割り込み
		if( isr & MISR_RXCNTUP	 ) WlIntrRxCntup();			// 受信カウントアップ割り込み
		if( isr & MISR_RXEND	 ) WlIntrRxEnd();			// 受信終了割り込み
		if( isr & MISR_CNT_OVF	 ) WlIntrCntOvf();			// カウンタオーバーフロー割り込み
		if( isr & MISR_TXEND	 ) WlIntrTxEnd();			// 送信終了割り込み
		if( isr & MISR_MPEND	 ) WlIntrMpEnd(1);		// MPシーケンス終了割り込み
	}

	DbgClrDDO(DDO_WL_TASK,DDO_WL_TASK_INT_WL);
//	DbgClrDDO(DDO_HOST_IF,0xF000);		//Debug DDO//

	// ロック解除
	#ifdef	SDK_TEG
	if( wlMan->bUnLocked )
	{
		OS_UnLockCartridge(wlMan->lockID);
	}
	#endif

	// 割り込みフラグセット
	OS_SetIrqCheckFlag(OS_IE_WIRELESS);
}



//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                         割り込みルーチン
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrPreTbtt
// Description: TBTT直前割り込みルーチン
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
static void WlIntrPreTbtt(void)
{
	LPWORK_PARAM	pWork = &wlMan->Work;

	// Clear ISR
	#if	(EMU_MACREG)
	*(vu16*)MREG_ISR &= ~MISR_PRE_TBTT;
	#else
	*(vu16*)MREG_ISR = MISR_PRE_TBTT;
	#endif

	// Debug
	DbgWlPutchar(B_WL_DBG_INT, (WL_DBG_INT_PRETBTT));
	DbgSetDDO(DDO_WL_INT, DDO_WL_INT_PRETBTT);

	#if	(DEBUG)
	if( (wlMan->Work.Mode != WL_CMDLABEL_MODE_CHILD) &&
		(wlMan->Work.Mode != WL_CMDLABEL_MODE_HOTSPOT) )
	{
		DbgPuts("PreTBTT err\r");
	}
	#endif

	// beacon Lostチェック
	if( (pWork->STA == STA_CLASS3) && (pWork->BeaconLostTh != 0) && (pWork->CurrListenInterval == pWork->ListenInterval) )
	{
		if( ++pWork->BeaconLostCnt > pWork->BeaconLostTh )
		{
			DbgSetDDO(DDO_WL_LSTN_INT,DDO_WL_LSTN_INT_BEACON_LOST);
			DbgSetDDO(DDO_WL_PS2,DDO_WL_PS2_BCN_LOST);
			//DbgPuts("BeaconLost\r");

			// Clear Counter
			pWork->BeaconLostCnt = 0;

			// MLME-BeaconLost.Indicate の発行
			AddTask( TASK_HIGH_PRIORITY, MLME_BEACON_LOST_TASK_ID );
			
			DbgClrDDO(DDO_WL_LSTN_INT,DDO_WL_LSTN_INT_BEACON_LOST);
			DbgClrDDO(DDO_WL_PS2,DDO_WL_PS2_BCN_LOST);
		}
	}

	// パワー状態(ACTIVE)
//	WSetPowerState(PWRSTS_ACT);
	pWork->PowerState = 1;


	DbgClrDDO(DDO_WL_INT, DDO_WL_INT_PRETBTT);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrTbtt
// Description: TBTT割り込みルーチン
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
static void WlIntrTbtt(void)
{
	LPWORK_PARAM	pWork = &wlMan->Work;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;
	LPTX_CTRL	  pTxCtrl = &wlMan->TxCtrl;
	u8* p;
	u32	txq,i,vtsf;
	u32	bWakeUp;

	// Clear ISR
	#if	(EMU_MACREG)
	*(vu16*)MREG_ISR &= ~MISR_TBTT;
	#else
	*(vu16*)MREG_ISR = MISR_TBTT;
	#endif

	// Debug
	DbgSetDDO(DDO_WL_LSTN_INT,DDO_WL_LSTN_INT_TBTT);
	DbgSetDDO(DDO_WL_PS,DDO_WL_PS_TBTT|DDO_WL_PS_ACTZONE|DDO_WL_PS_FIRM_ACT);
	DbgSetDDO(DDO_WL_PS2,DDO_WL_PS2_TBTT|DDO_WL_PS2_ACTZONE);
	DbgSetDDO(DDO_WL_PSPOLL, DDO_WL_PSPOLL_TBTT);
	DbgSetDDO(DDO_WL_MP,DDO_WL_MP_ACTZONE);
	DbgSetDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_ACTZONE);
	DbgSetDDO(DDO_WL_CONNECT,DDO_WL_CONNECT_ACTZONE);
	DbgWlPutchar((B_WL_DBG_INT|B_WL_DBG_POWERSAVE), (WL_DBG_INT_TBTT));
	DbgClrDDO(DDO_WL_PSPOLL, DDO_WL_PSPOLL_TBTT);
	DbgClrDDO(DDO_WL_PS,DDO_WL_PS_TBTT);
	DbgSetDDO(DDO_WL_INT, DDO_WL_INT_TBTT);
	DbgClrDDO(DDO_WL_PS2,DDO_WL_PS2_TBTT);

	// For Test
	#if	(EMU_MACREG)
	TxqClose(0xFFFF);
//	#elif	(DEBUG)
//	if( ((*(vu16*)MREG_SET_FORCE_POWER & FPWR_STS_ENABLE) == 0) && (*(vu16*)MREG_TXQ_MAP != 0x10) )
//	{
//		DbgPrint("MREG_TXQ_MAP tbtt err(%x)\r\n",*(vu16*)MREG_TXQ_MAP);
//	}
	#endif

	// Lock Detect
/*	#if	(DEBUG)
	if( wlMan->Rf.Id == MM3156 )
	{
		CheckPllLock();
	}
	#endif
*/
	switch(pWork->Mode)
	{
	case	WL_CMDLABEL_MODE_PARENT:

		// Update V_TSF
		p    = (u8*)((u32)pTxCtrl->Beacon.pMacFrm->Body + pWork->Ofst.Beacon.GameInfo + 2+3+1+2);	// 2:ElementID,Length 3:OUI 1:SubType 2:ActZone
		vtsf = *(vu16*)V_TSF;
		WL_WriteByte(p++,vtsf & 0x00FF);
		WL_WriteByte(p  ,vtsf >> 8);

		// Set ActiveZone
		if( pWork->PowerMgtMode == WL_CMDLABEL_PMG_PS )
		{
			*(vu16*)MREG_ACTZONE = (u32)pConfig->ActiveZone + *(vu16*)MREG_ACTZONE + 1;
		}

		// Decriment SeqNum Test
		#if	(DEBUG)
		if( wlMan->WlDbgLevel & B_WL_DBG_DECSEQCTRL )
		{
			pTxCtrl->Beacon.pMacFrm->Dot11Header.SeqCtrl.Data = pWork->DbgSeqNum;
			pWork->DbgSeqNum -= 0x10;
		}
		#endif

		// Clear PowerState
		CAM_InitAllPowerState();

		// Beacon送信開始していない場合は、キューのリセットをBeacon送信後に行う
		txq = *(vu16*)MREG_TXQ_CURR;
		if( (txq & (TXQ_CURR_BEACON | TXQ_CURR_TXQ2)) ||				// Beacon or TXQ2送信中
			( (txq & (TXQ_CURR_TXQ1 | TXQ_CURR_MP)) == TXQ_CURR_MP) )	// MP送信中
		{
			pTxCtrl->Flag &= ~TXQ_FLAG_SUSPEND_TBTT;
			SetParentTbttTxq();
		}
		else
		{
			pTxCtrl->Flag |= TXQ_FLAG_SUSPEND_TBTT;
		}
		break;


	case	WL_CMDLABEL_MODE_CHILD:
		if(pWork->bSynchro)
		{
			// Set ActiveZone
			*(vu16*)MREG_ACTZONE = (u32)pConfig->ActiveZone + *(vu16*)MREG_ACTZONE + 1;
		}
		else
		{
			// Set ActiveZone
			*(vu16*)MREG_ACTZONE = 0xFFFF;
		}

		// MP動作中に接続すると最初のTBTTでActiveにならないバグ対策
		if(pWork->bFirstTbtt == 2)
		{
			WSetPowerState(PWRSTS_ACT);
		}
		// breakなし、処理続行

	case	WL_CMDLABEL_MODE_HOTSPOT:

		// 次のビーコンを受信しない場合は自動Wakeup機能OFF
		if( pWork->STA != STA_CLASS3 )
		{
			bWakeUp = TRUE;
		}
		else
		{
			bWakeUp = FALSE;

			// ListenInterval
			if( pWork->CurrListenInterval == 1 )
			{
				bWakeUp = TRUE;
			}

			// Receive All DTIMs
			if( pWork->RxDtims )
			{
				if( (pWork->DTIMCount == 1) || ((pWork->DTIMCount == 0) && (pWork->DTIMPeriod == 1)) )
				{
					bWakeUp = TRUE;
				}
			}
		}

		if( bWakeUp )
		{
			DbgSetDDO(DDO_WL_LSTN_INT,DDO_WL_LSTN_INT_TBTT_ACTIVE);
			*(vu16*)MREG_WAKEUP_CTRL |= WAKEUP_CTRL_WAKEUP_TBTT;
			DbgClrDDO(DDO_WL_LSTN_INT,DDO_WL_LSTN_INT_TBTT_ACTIVE);
		}
		else
		{
			DbgSetDDO(DDO_WL_LSTN_INT,DDO_WL_LSTN_INT_TBTT_PS);
			*(vu16*)MREG_WAKEUP_CTRL &= ~WAKEUP_CTRL_WAKEUP_TBTT;
			DbgClrDDO(DDO_WL_LSTN_INT,DDO_WL_LSTN_INT_TBTT_PS);
		}

		// TMPTTが大きい場合はSleep設定する
		if( *(vu16*)MREG_MP_TMPTT > 10 )
		{
			*(vu16*)MREG_MP_POWER_SEQ = 0;
		}

		// ListenInterval
		if( --pWork->CurrListenInterval == 0 )
		{
			pWork->CurrListenInterval = pWork->ListenInterval;
		}

		// DTIM Count
		if( pWork->DTIMCount-- == 0 )
		{
			pWork->DTIMCount = pWork->DTIMPeriod-1;
		}

		// FrameTimeOut検出
		for( i = 0 ; i < 2 ; i++ )	// PS-PollのLifeTimeは無し
		{
			LPTXQ	pTxq = &pTxCtrl->Txq[i];

			if( pTxq->Busy && (pTxq->pFrm->MacHeader.Tx.Status == 0))
			{
				u16		delt = pWork->IntervalCount - pTxq->pFrm->FirmHeader.FrameTime;

				// フレームライフタイムチェック
				// Management フレームは8倍の時間までOK
/* nioufw: older WL, one lifetime for every frame type */
				if( delt > pWork->FrameLifeTime )
				{
					// Queueのリセット
					ResetTxqPri(i);

					// Status 設定
					DbgPrint("[TO-2]");
					pTxq->pMacFrm->MacHeader.Tx.Status = 2;

					// 送信後処理
					AddTask( TASK_CRITICAL_PRIORITY, INTR_TXEND_TASK_ID );

					pTxCtrl->TimeOutFrm++;
				}
			}
		}

		// Open Pri2 & 1 & 0
		TxqOpen(TXQ_OPEN_TXQ2 | TXQ_OPEN_TXQ1 | TXQ_OPEN_TXQ0);
		break;
	}

	DbgClrDDO(DDO_WL_LSTN_INT,DDO_WL_LSTN_INT_TBTT);
	DbgClrDDO(DDO_WL_INT, DDO_WL_INT_TBTT);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrActEnd
// Description: ActiveZone終了割り込みルーチン
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 11/25/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void WlIntrActEnd(void)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;

	// Clear ISR
	#if	(EMU_MACREG)
	*(vu16*)MREG_ISR &= ~MISR_ACTEND;
	#else
	*(vu16*)MREG_ISR = MISR_ACTEND;
	#endif

	// Debug
	DbgWlPutchar(B_WL_DBG_INT, (WL_DBG_INT_ACTEND));
	DbgSetDDO(DDO_WL_PS,DDO_WL_PS_ACTEND);
	DbgSetDDO(DDO_WL_INT, DDO_WL_INT_ACTEND);

	// For Test
	#if	(EMU_MACREG)
	TxqClose(0xFFFF);
	#elif	(DEBUG)
	if( (*(vu16*)MREG_SET_FORCE_POWER & FPWR_STS_ENABLE) == 0 )
	{
		if( (*(vu16*)MREG_TXQ_MAP & 0x0D) != 0 )
		{
			DbgPrint("MREG_TXQ_MAP ActEnd err(%x)\r\n",*(vu16*)MREG_TXQ_MAP & 0x0D);
		}
		TxqOpen(TXQ_OPEN_TXQ2 | TXQ_OPEN_TXQ1 | TXQ_OPEN_TXQ0);
		if( (*(vu16*)MREG_TXQ_MAP & 0x0D) != 0 )
		{
			DbgPrint("MREG_TXQ Close err(%x)\r\n",*(vu16*)MREG_TXQ_MAP & 0x0D);
		}

		// Power-Save動作テスト用
		#if	(DEBUG)	
		if( DBG_TEST_ON(TEST_WL_PS_2) )
		{
			*(vu16*)MREG_SET_POWER = PWR_STS_SLEEP;
		}
		if( DBG_TEST_ON(TEST_WL_PS_8) )
		{
			DbgSetDDO(DDO_WL_PS,DDO_WL_PS_TEST);
			
			// Open Pri1 & 0
			TxqOpen(TXQ_OPEN_TXQ0);
			DbgPrint("Test called\r\n");
			if( GetHeapBufCount(&wlMan->HeapMan.TxPri[QID_DATA   ]) != 0 ) TxqPri(QID_DATA);
			
			DbgClrDDO(DDO_WL_PS,DDO_WL_PS_TEST);
		}
		#endif
	}
	#endif


	// ActEndでTXQはCLOSEする筈では？MACバグ!!（FORCE_ACTIVE)
	TxqClose(TXQ_OPEN_TXQ2 | TXQ_OPEN_TXQ1 | TXQ_OPEN_TXQ0);
	#if	(DEBUG)
	if( (*(vu16*)MREG_TXQ_MAP & 0x0D) != 0 )
	{
		DbgPrint("MREG_TXQ Close err(%x)\r\n",*(vu16*)MREG_TXQ_MAP & 0x0D);
	}
	#endif

	// 初めのTBTTのときは、Sleepにしない
	// CLASS1~2では、ACTIVEZONEのみACTIVEにする
	// CLASS3では、MPに従う
	// MP動作中に接続すると最初のTBTTでActiveにならないバグ対策
	if( pWork->bFirstTbtt == 1 )
	{
		pWork->bFirstTbtt = 2;
	}
	else if( pWork->bFirstTbtt == 2 )
	{
		pWork->bFirstTbtt = 0;
	}
	else if( (pWork->Mode == WL_CMDLABEL_MODE_CHILD) && (pWork->STA != STA_CLASS3) )
	{
		*(vu16*)MREG_MP_POWER_SEQ = 0;
	}

	DbgClrDDO(DDO_WL_CONNECT,DDO_WL_CONNECT_ACTZONE);
	DbgClrDDO(DDO_WL_PS,DDO_WL_PS_ACTEND|DDO_WL_PS_ACTZONE);
	DbgClrDDO(DDO_WL_INT, DDO_WL_INT_ACTEND);
	DbgClrDDO(DDO_WL_PS2,DDO_WL_PS2_ACTZONE);
	DbgClrDDO(DDO_WL_MP,DDO_WL_MP_ACTZONE);
	DbgClrDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_ACTZONE);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrRfWakeup
// Description: RfWakeup割り込みルーチン
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/20/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void WlIntrRfWakeup(void)
{
	// Clear ISR
	#if	(EMU_MACREG)
	*(vu16*)MREG_ISR &= ~MISR_RF_WAKEUP;
	#else
	*(vu16*)MREG_ISR = MISR_RF_WAKEUP;
	#endif

	// Debug
	DbgSetDDO(DDO_WL_INT, DDO_WL_INT_RFWAKEUP);
	DbgSetDDO(DDO_WL_PS,DDO_WL_PS_RF_WAKEUP);
	DbgSetDDO(DDO_WL_PS2,DDO_WL_PS2_RF_WAKEUP);
	DbgWlPutchar(B_WL_DBG_INT, (WL_DBG_INT_RFWAKEUP));
	DbgClrDDO(DDO_WL_INT, DDO_WL_INT_RFWAKEUP);
	DbgClrDDO(DDO_WL_PS,DDO_WL_PS_RF_WAKEUP);
	DbgSetDDO(DDO_WL_PS2,DDO_WL_PS2_RF_WAKEUP);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrCntOvf
// Description: カウンタオーバーフロー割り込みルーチン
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
static void WlIntrCntOvf(void)
{
	// Debug
	DbgWlPutchar(B_WL_DBG_INT, (WL_DBG_INT_CNTOVF));
	DbgSetDDO(DDO_WL_INT, DDO_WL_INT_CNTOVF);

	WUpdateCounter();

	DbgClrDDO(DDO_WL_INT, DDO_WL_INT_CNTOVF);

	// Clear ISR
	#if	(EMU_MACREG)
	*(vu16*)MREG_ISR &= ~MISR_CNT_OVF;
	#else
	*(vu16*)MREG_CNTOVF_ISR = 0xFFFF;
	*(vu16*)MREG_ISR = MISR_CNT_OVF;
	#endif
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrTxErr
// Description: 送信エラー割り込みルーチン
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
static void WlIntrTxErr(void)
{
	LPTXFRM_MAC	pMFrm;
	u32	i;

	// Clear ISR
	#if	(EMU_MACREG)
	*(vu16*)MREG_ISR &= ~MISR_TXERR;
	#else
	*(vu16*)MREG_ISR = MISR_TXERR;
	#endif

	// Diversity
	if( wlMan->Config.Diversity != WL_CMDLABEL_DIVERSITY_OFF )
	{
		// 送受信中でなければアンテナを切り替える
		if( (*(vu16*)MREG_SIGNAL_STATE & (SIGNAL_STATE_CCA || SIGNAL_STATE_TXPE)) == 0 )
		{
			WChangeAntenna();
		}
	}

	// 暗号停止バグ対策
	if( wlMan->WlOperation & MAC_BUG_WEP )
	{
		LPWORK_PARAM	pWork   = &wlMan->Work;
		LPTX_CTRL	pTxCtrl = &wlMan->TxCtrl;

		for( i = 0 ; i < 3 ; i++ )
		{
			if( pTxCtrl->Txq[i].Busy )
			{
				pMFrm = (LPTXFRM_MAC)pTxCtrl->Txq[i].pMacFrm;

				if( (pMFrm->Dot11Header.FrameCtrl.Data & B_FC_WEP) && 
					(LoadLow(&pMFrm->MacHeader.Tx.rsv_RetryCount) != 0) )
				{
					u16* pIcv = (u16*)( ((u32)&pMFrm->Dot11Header + pMFrm->MacHeader.Tx.MPDU - 8 + 1) & 0xFFFFFFFE );

					if( (pIcv[0] == 0) && (pIcv[1] == 0) )
					{
						// Clr RetryCount
						pMFrm->MacHeader.Tx.rsv_RetryCount = 0;

						// 暗号ブロックリセット
						*(vu16*)MREG_WEP_CONFIG = 0x0000;
						*(vu16*)MREG_WEP_CONFIG = 0x8000;

						// カウンタ
						pWork->WepErrCount++;

						// Msg
						DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_WEP_ERR);
	//					DbgWlPrint(B_WL_DBG_ERRMSG,"Restart WEP(TxErr)\r\n");
						DbgWlPutchar(B_WL_DBG_ERRMSG,'E');
						DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_WEP_ERR);
					}
				}
			}
		}
	}

	// Debug
	DbgWlPutchar(B_WL_DBG_INT, (WL_DBG_INT_TXERR));
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrRxCntup
// Description: 受信カウントアップ割り込みルーチン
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
static void WlIntrRxCntup(void)
{
	LPRX_CTRL	pRxCtrl = &wlMan->RxCtrl;
	LPTXQ		pTxq    = wlMan->TxCtrl.Txq;
	u32	isr;

	// Clear ISR
	#if	(EMU_MACREG)
	*(vu16*)MREG_ISR &= ~MISR_RXCNTUP;
	#else
	*(vu16*)MREG_ISR = MISR_RXCNTUP;
	#endif

	isr = *(vu16*)MREG_CNTUP_ISR;
//	*(vu16*)MREG_CNTUP_ISR = isr;	// 書いても無駄

	// MACバグ対策
	if( wlMan->WlOperation & MAC_BUG_WEP )
	{
		if( isr & RXCNTSTS_ICV_OK )
		{
			u16		map;

			// Debug
			DbgWlPutchar(B_WL_DBG_INT, (WL_DBG_INT_ICVOK));

			#if	(DEBUG)
			wlRxCrcOkIntrCnt++;
			#endif

			// 送信可能なキューがあるか？受信中か？
			map = *(vu16*)MREG_TXQ_MAP;
			if( (((map & TXQ_NBLOCK_TXQ0) == 0) || (pTxq[0].Busy == 0)) &&
				(((map & TXQ_NBLOCK_TXQ1) == 0) || (pTxq[1].Busy == 0)) &&
				(((map & TXQ_NBLOCK_TXQ2) == 0) || (pTxq[2].Busy == 0)) &&
				((*(vu16*)MREG_SIGNAL_STATE & SIGNAL_STATE_CCA) == 0)   )
			{
				// 暗号ブロックリセット
				*(vu16*)MREG_WEP_CONFIG = 0x0000;
				*(vu16*)MREG_WEP_CONFIG = 0x8000;

				// カウントクリア
				pRxCtrl->IcvOkCntFlag = 0;

				#if	(DEBUG)
				wlRxIcvResetCnt++;
				#endif
			}

			// カウント
			// 受信が激しくて上記ルーチンでクリアできないときの対策として
			// 従来の方式も追加しておく
			else if( pRxCtrl->IcvOkCntFlag++ > 12 )
			{
				DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_WEP_ERR);

				// Clear Flag
				pRxCtrl->IcvOkCntFlag = 0;

				// 暗号ブロックリセット
				*(vu16*)MREG_WEP_CONFIG = 0x0000;
				*(vu16*)MREG_WEP_CONFIG = 0x8000;

				// カウンタ
				wlMan->Work.WepErrCount++;

				// Msg
	//			DbgWlPrint(B_WL_DBG_ERRMSG,"Restart WEP(Rx)\r\n");
				DbgWlPutchar(B_WL_DBG_ERRMSG,'R');
	//			DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_WEP_ERR);
			}
		}
	}

	// MACバグ対策
	if( wlMan->WlOperation & MAC_BUG_DIFF_CURR )
	{
		if( isr & (RXCNTSTS_FCS_ERR|RXCNTSTS_FCS_OK) )
		{
			u16 curr = *(vu16*)MREG_RXBUF_CUR;
			// Curr エラー
			if( (curr >= (*(vu16*)MREG_RXBUF_END-(MAC_MEM_BASE&0xFFFF))/2) ||
				(curr <  (*(vu16*)MREG_RXBUF_STR-(MAC_MEM_BASE&0xFFFF))/2) )
			{
				*(vu16*)MREG_RXBUF_WCUR = *(vu16*)MREG_RXBUF_BNR;
				*(u16 *)MREG_MDP_CONFIG = 0x8001;

				DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_CURROVRRING);
				DbgPrint("CURR over ring.(%x)\r\n",curr);
				DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_CURROVRRING);
			}

			WCheckTxBuf();
		}
	}


	#if	(DEBUG)
	if( isr & RXCNTSTS_MPDUP )
	{
		// Debug
		DbgWlPutchar(B_WL_DBG_INT, (WL_DBG_INT_RXMPDUP_ERR));

		#if	(DEBUG)
		if( *(vu16*)MREG_MP_LAST_SEQCTRL != bk_mpLastSeqCtrl )
		{
			DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_RXMP_SEQERR);
//			DbgPrint("MP LastSeqCtrl err(%04x->%04x)\r\n",bk_mpLastSeqCtrl,*(vu16*)MREG_MP_LAST_SEQCTRL);
			DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_RXMP_SEQERR);
		}
		#endif
	}
	if( isr & RXCNTSTS_ICV_ERR )
	{
		// Debug
		DbgWlPutchar(B_WL_DBG_INT, (WL_DBG_INT_ICVERR));

		*(vu16*)MREG_CNTUP_ISR = RXCNTSTS_ICV_ERR;

//		DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_ICVERR);
//		DbgPrint("[ICV ERR]");
//		DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_ICVERR);
	}
	if( isr & RXCNTSTS_BUF_OVF_ERR )
	{
		*(vu16*)MREG_CNTUP_ISR = RXCNTSTS_BUF_OVF_ERR;
//		DbgPutchar((WL_DBG_INT_BUF_OVF_ERR));

//		DbgPutDDO(DDO_HOST_IF,DDO_BUFOVF);
		DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_BUF_OVF_ERR);
//		DbgPrint("[BufOvf:B=%04x:C=%04x]\r\n",*(vu16*)MREG_RXBUF_BNR, *(vu16*)MREG_RXBUF_CUR );
		DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_BUF_OVF_ERR);
//		DbgPutDDO(DDO_HOST_IF,0x0000);
	}
	#endif

}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrTxEnd
// Description: 送信終了割り込みルーチン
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
static void WlIntrTxEnd(void)
{
	LPTX_CTRL	pTxCtrl = &wlMan->TxCtrl;
	u32	txFrm;

	// Clear ISR
	#if	(EMU_MACREG)
	*(vu16*)MREG_ISR &= ~MISR_TXEND;
	#else
	*(vu16*)MREG_ISR = MISR_TXEND;
	#endif

	// Test Mode ?
	if( wlMan->Work.STA == STA_IDLE_TEST2 )
	{
		void IntrCarrierSuppresionSignal(void);
		IntrCarrierSuppresionSignal();
		return;
	}

	// Debug
	DbgWlPutchar(B_WL_DBG_INT, (WL_DBG_INT_TXEND));
	DbgSetDDO(DDO_WL_INT, DDO_WL_INT_TXEND);

	// Tx Beacon ?
	txFrm = *(vu16*)MREG_TXSTATUS & TXSTS_FRAME_TYPE_MASK;
	switch(txFrm)
	{
	case	TXSTS_BEACON:
		#if	(DEBUG)
		if( pTxCtrl->Beacon.pMacFrm->Dot11Header.FrameCtrl.Data != FC_BEACON )
		{
			DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
			DbgPrint("Beacon Fc broken(%04x)\r\n",pTxCtrl->Beacon.pMacFrm->Dot11Header.FrameCtrl.Data);
			MakeBeaconFrame();
			DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
		}
		#endif

		// TBTT処理が延期されたか?
		if( pTxCtrl->Flag & TXQ_FLAG_SUSPEND_TBTT )
		{
			SetParentTbttTxq();
		}

		wlMan->Counter.tx.beacon++;

		// Beacon送信完了タスク登録
		AddTask( TASK_CRITICAL_PRIORITY, INTR_TXBEACON_TASK_ID );

		// Power-Save動作テスト用
		#if	(DEBUG)
		if( DBG_TEST_ON(TEST_WL_PS_3) )
		{
			DbgSetDDO(DDO_WL_PS,DDO_WL_PS_TEST);
			*(vu16*)MREG_SET_POWER = PWR_STS_ACTIVE;
			DbgPrint("[PA]");
			DbgClrDDO(DDO_WL_PS,DDO_WL_PS_TEST);
		}
		else if( DBG_TEST_ON(TEST_WL_PS_4) || DBG_TEST_ON(TEST_WL_PS_7) )
		{
			DbgSetDDO(DDO_WL_PS,DDO_WL_PS_TEST);
			*(vu16*)MREG_SET_POWER = PWR_STS_SLEEP;
			DbgPrint("[PS]");
			DbgClrDDO(DDO_WL_PS,DDO_WL_PS_TEST);
		}
		#endif
		break;

	case	TXSTS_MP:
		// Debug
		DbgWlPutchar(B_WL_DBG_MP, (WL_DBG_TX_MP));
		
		// Power-Save動作テスト用
		#if	(DEBUG)
		if( DBG_TEST_ON(TEST_WL_PS_5) || DBG_TEST_ON(TEST_WL_PS_7) )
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

		// 再送回数チェック
		if( pTxCtrl->RetryLimit <= (u16)LoadLow(&pTxCtrl->Mp.pMacFrm->MacHeader.Tx.rsv_RetryCount) )
		{
			// MPのクローズ
			*(vu16*)MREG_TXQ_CLOSE = TXQ_CLOSE_MP;

			// カウンタ
			pTxCtrl->MpBlkCnt++;

			DbgSetDDO(DDO_WL_MP,DDO_WL_MP_LAST_MP);
		}

		pTxCtrl->pMpEndInd->mpKey.txCount++;
		break;

	case	TXSTS_MPACK:
		// Debug
		DbgWlPutchar(B_WL_DBG_MP, (WL_DBG_TX_MP_ACK));

		// 重複チェックバグ対策
/* nioufw: no DCF/RX last-address registers in the older WL */

		{
			u16	setmap,pollmap;
			WlMpKeyData*	pKeyData;

			// MP-Reqと現在のMAP取得
			setmap  = pTxCtrl->SetKeyMap;
			pollmap = pTxCtrl->Mp.pMacFrm->MacHeader.Tx.Status2;
			pKeyData = (WlMpKeyData*)pTxCtrl->pMpEndInd->mpKey.data;

			// Diversity
			if( (pollmap > 1) && (wlMan->Config.Diversity != WL_CMDLABEL_DIVERSITY_OFF) )
			{
				// 送受信中でなければアンテナを切り替える
				if( (*(vu16*)MREG_SIGNAL_STATE & (SIGNAL_STATE_CCA || SIGNAL_STATE_TXPE)) == 0 )
				{
					WChangeAntenna();
				}
			}

			// MACバグ対策
			// 残りMAPについてカウントUP
			if( wlMan->WlOperation & MAC_BUG_RESPONSE_COUNTER )
			{
				while( pollmap > 1 )
				{
					pollmap >>= 1;
					if( pollmap & 1 )
					{
						pKeyData->noResponse++;
					}

					setmap  >>= 1;
					if( setmap & 1 )
					{
						// 次のアドレス設定
						pKeyData = (WlMpKeyData*)( (u32)pKeyData + pTxCtrl->pMpEndInd->mpKey.length );
					}
				}
			}
		}
		break;
//	case	TXSTS_NORMAL:
//		break;

	default:
//		DbgPrint("[T:%04x]",status & TXSTS_FRAME_TYPE_MASK);
		break;
	}

	// MPACK送信終了処理
	// MPACK送信 → Beacon送信の場合、割り込み処理が間に合わず、
	// TX_STATUSが更新されてしまう。
	// 再送回数チェック
	if( (txFrm != TXSTS_MP) && ((*(vu16*)MREG_TXQ_MAP & TXQ_NBLOCK_MP) == 0) )
	{
		if( pTxCtrl->Mp.Busy )
		{
			// MPのリセット
			*(vu16*)MREG_TXQ_RESET = TXQ_RST_MP;

			// PowerSave
			*(vu16*)MREG_MP_POWER_SEQ = 0;

			// MP-End
			if( (*(vu16*)MREG_ISR & MISR_MPEND) == 0 ) WlIntrMpEnd(2);
			else
			{
				// カウンタ
				pTxCtrl->MpLastOk++;
			}

			// カウンタ
			pTxCtrl->MpRstCnt++;
		}

		// MPのオープン
		TxqOpen(TXQ_OPEN_MP);

		#if	(DEBUG)
		if( txFrm != TXSTS_MPACK )
		{
			DbgPrint("Tx MPACK act(%04x)\r\n", txFrm);
		}
		#endif
		DbgClrDDO(DDO_WL_MP,DDO_WL_MP_LAST_MP);
	}

	// 通常キューイングフレームの送信終了タスクの登録
	AddTask( TASK_CRITICAL_PRIORITY, INTR_TXEND_TASK_ID );

	DbgClrDDO(DDO_WL_INT, DDO_WL_INT_TXEND);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrRxEnd
// Description: 受信終了割り込みルーチン
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
// 10/16/2003  Seyama  CURR更新バグ修正、Length取得バグ修正
// 04/02/2003  Seyama  処理のタスク化
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
/* nioufw: Marionea 2.47 form (no NullKeyRes/KeyAlarm handling of the MP keys) */
static void WlIntrRxEnd(void)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPRX_CTRL		pRxCtrl = &wlMan->RxCtrl;
	LPRXFRM_MAC	pMFrm;
	u32	wlOperation = wlMan->WlOperation;
	u16	*pStatus,*pErrSts,*pNextBnry,*pTimeStamp,*pMPDU;
	u32	bnry,curr,next_bnry,length,time[4];

	// Clear ISR
	#if	(EMU_MACREG)
	*(vu16*)MREG_ISR &= ~MISR_RXEND;
	#else
	*(vu16*)MREG_ISR = MISR_RXEND;
	#endif

	// Debug
	DbgWlPutchar(B_WL_DBG_INT, (WL_DBG_INT_RXEND));
	DbgSetDDO(DDO_WL_INT, DDO_WL_INT_RXEND);

	for(; ;)
	{
		bnry  = pRxCtrl->wlCurr;
		curr  = *(vu16*)MREG_RXBUF_CUR;

		// 空チェック
		if( bnry == curr ) break;

		DbgSetDDO(DDO_WL_TSF, DDO_WL_TSF_SET);
		time[0] = *(vu16*)MREG_TSF0;
		time[1] = *(vu16*)MREG_TSF1;
		time[2] = *(vu16*)MREG_TSF0;
		time[3] = *(vu16*)MREG_TSF1;

		// 時間補正
		if( time[0] > time[2] )
		{
			time[0] = (time[2] >> 4) | (time[3] << 12);
//			DbgPrint("[%04x:%04x/%04x:%04x=%08x]\r\n",time[1],time[0],time[3],time[2],timeX);
		}
		else
		{
			time[0] = (time[0] >> 4) | (time[1] << 12);
		}
		DbgClrDDO(DDO_WL_TSF, DDO_WL_TSF_SET);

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

		// 各アドレスの計算
		pStatus    = (u16*)pMFrm;
		pErrSts    = (u16*)((u32)pStatus + 2);
		pErrSts    = (u16*)AdjustRingPointer(pErrSts);
		pNextBnry  = pErrSts;
		pTimeStamp = (u16*)((u32)pErrSts + 2);
		pTimeStamp = (u16*)AdjustRingPointer(pTimeStamp);
		pMPDU      = (u16*)((u32)pTimeStamp + 4);
		pMPDU      = (u16*)AdjustRingPointer(pMPDU);

		// ICV Errビットのコピー
		*pStatus |= ((*pErrSts << 1) & RXSTS_ICV_ERR);

		// TimeStamp設定
		*pTimeStamp = (u16)time[0];

		// Length取得
		length = *pMPDU;

		// 次のフレームの先頭を計算
		next_bnry = ((bnry*2 + length+3+12) / 4) * 2;		// 3-align, 12-Mac Header
		if( next_bnry >= MBUF_MAC_RX_END/2 )
		{
			next_bnry -= pWork->Ofst.RxBuf.Size/2;
		}

		/*
		if( (next_bnry >= (*(vu16*)MREG_RXBUF_END-(MAC_MEM_BASE&0xFFFF))/2) ||
			(next_bnry <  (*(vu16*)MREG_RXBUF_STR-(MAC_MEM_BASE&0xFFFF))/2) )
		{

			DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_RX_LEN_ERR);
			DbgPrint("Next BNRY over ring.(%x->%x->%x)[%04x]\r\n",(*(vu16*)MREG_RXBUF_STR-(MAC_MEM_BASE&0xFFFF))/2,next_bnry,(*(vu16*)MREG_RXBUF_END-(MAC_MEM_BASE&0xFFFF))/2,length);
			DumpMemory((u8*)pMFrm,0x40,'W');
			DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_RX_LEN_ERR);

			// エラーカウンタ
			pWork->CurrErrCount++;

			// エラーStatusとして、スキップさせる
			*pStatus = 0xFFFF;

			// 次のBNRYをCURRまで移動
			next_bnry = curr;
		}*/


		// 長さチェック
		if ( length > MAX_FRAME_LENGTH )
		{
			DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_CURRERR);
			DbgPrint("Warnning:Length (%u:%03x)\r\n",length,curr);
//			UpdateRxBufBnry(bnry,length);
			// エラーStatusとして、スキップさせる
			*pStatus = 0xFFFF;

			// 次のBNRYをCURRまで移動
			next_bnry = curr;

			// エラーカウンタ
			pWork->CurrErrCount++;

			DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_CURRERR);
		}

		else if( wlOperation & MAC_BUG_DIFF_CURR )
		{
			if( next_bnry != curr )
			{
				LPRXFRM_MAC	pNextMFrm;
				u16	nextStatus,nextRate;

	//			DbgWlPrint(B_WL_DBG_ERRMSG,"C%u",i);

				// フレームアドレス計算
				pNextMFrm  = (LPRXFRM_MAC)GetMacRxAdrs(next_bnry);

				nextStatus = pNextMFrm->MacHeader.Rx.Status;

				if( (u32)pNextMFrm < (MAC_MEM_BASE + MBUF_MAC_RX_END - 6) )
				{
					nextRate = LoadLow(&pNextMFrm->MacHeader.Rx.Service_Rate);
				}
				else
				{
					nextRate = *(u16*)((u32)pNextMFrm - (u32)pWork->Ofst.RxBuf.Size + 6);
				}

				if( (nextStatus & 0x7C00) ||
					((nextRate != RF_RATE_1M) && (nextRate != RF_RATE_2M)) ||
					(length > 0x0FFF) )
				{
					#if	(DEBUG)
					DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_CURRERR);
					WCheckTxBuf();
					if(wlMan->WlDbgLevel & B_WL_DBG_ERRMSG)
					{
						DbgPrint("Curr Err[%04x:%04x:%04x]\r\n",bnry,next_bnry,curr);
						if(wlMan->WlDbgLevel & B_WL_DBG_ERRDETAIL)
						{
							DumpMemory((u8*)pMFrm,0x40,'W');
							DbgPuts(("\r"));
							DumpMemory((u8*)pNextMFrm,0x40,'W');
							if( (u32)pNextMFrm+0x40 > MAC_MEM_BASE + MBUF_MAC_RX_END )
							{
								DumpMemory( (u8*)(MAC_MEM_BASE + MBUF_MAC_RX_END - pWork->Ofst.RxBuf.Size), 0x40, 'W' );
							}
						}
					}
					DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_CURRERR);
					#endif

					DbgPrint("Curr Err[%04x:%04x:%04x]\r\n",bnry,next_bnry,curr);
					// エラーカウンタ
					pWork->CurrErrCount++;

					// エラーStatusとして、スキップさせる
					*pStatus = 0xFFFF;

					// 次のBNRYをCURRまで移動
					pRxCtrl->wlCurr = curr;
					*pNextBnry      = curr;
					break;
				}
			}
		}

		// MP受信時は送信Keyの確認をする
		if( (*pStatus & RXSTS_FRAME_TYPE_MASK) == RXSTS_MP )
		{
			if( !CheckKeyTxEnd() )
			{
				wlMan->Counter.multiPoll.txNull++;
			}
		}

//		DbgPrint("[%04x:%04x:%04x:%u]",bnry,curr,next_bnry,length);

		pRxCtrl->wlCurr = next_bnry;
		*pNextBnry      = next_bnry;
//		*(vu16*)MREG_RXBUF_BNR = next_bnry;
	}

	//-------------------
	//  MAC バグ対策用(MPが受信できていないのにKeyが無くなっているか？)
	//-------------------
	if( wlOperation & MAC_BUG_DIFF_CURR )
	{
		#if(DEBUG)
		extern u32 TxKeyErrCnt;
		#endif
		u16	bkcurr = *(vu16*)MREG_RXBUF_CUR;

		// KeyData送信完了のチェック
		if( CheckKeyTxEnd() && (bkcurr == *(vu16*)MREG_RXBUF_CUR) )
		{
			#if	(DEBUG)
			DbgSetDDO(DDO_WL_MAC, DDO_WL_MAC_FATAL_ERR);
			TxKeyErrCnt++;
			DbgPutchar('&');
			DbgClrDDO(DDO_WL_MAC, DDO_WL_MAC_FATAL_ERR);
			#endif

			// MA-FatalErr.indメッセージの発行
			SetFatalErr(WL_FATAL_ERR_TXKEY_BUT_NOT_RXMP);
		}
	}

	// タスクのキューイング
	if( *(vu16*)MREG_RXBUF_BNR != *(vu16*)MREG_RXBUF_CUR )
	{
		AddTask( TASK_CRITICAL_PRIORITY, INTR_RXEND_TASK_ID );
	}

	DbgClrDDO(DDO_WL_INT, DDO_WL_INT_RXEND);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrMpEnd
// Description: MPシーケンス終了割り込みルーチン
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
static void WlIntrMpEnd(u32 bMacBugPatch)
{
	LPTX_CTRL	pTxCtrl = &wlMan->TxCtrl;
	u32	cnt;

	// Clear ISR
	#if	(EMU_MACREG)
	*(vu16*)MREG_ISR &= ~MISR_MPEND;
	#else
	*(vu16*)MREG_ISR = MISR_MPEND;
	#endif

	// Debug
	DbgWlPutchar(B_WL_DBG_INT|B_WL_DBG_MP, (WL_DBG_INT_MPEND));
//	DbgClrDDO(DDO_WL_TASK,DDO_WL_TASK_TEMP);

	if( pTxCtrl->Mp.Busy == FALSE )
	{
		DbgPuts(("Mp end err\r"));
		return;
	}

	DbgSetDDO(DDO_WL_INT, DDO_WL_INT_MPEND);

	// MACバグ対策
	if( wlMan->WlOperation & MAC_BUG_TXMP_AFTER_MPEND )
	{
		if( bMacBugPatch )
		{
			u16	pri   = *(vu16*)MREG_TXQ_CURR;
			u16	state = *(vu16*)MREG_MAC_STATE;

			if( ((state == MAC_STATE_TX) || (state == MAC_STATE_WAIT)) )
			{
				if( pri == 0 )
				{
					u16 tm,map;

					DbgSetDDO(DDO_WL_MAC, DDO_WL_MAC_MPEND_ERR);
					map = pTxCtrl->Mp.pMacFrm->MacHeader.Tx.Status2;
					cnt = 0;
					while( map != 0 )
					{
						cnt += (map & 1);
						map >>= 1;
					}
					tm = cnt * (10+*(u16*)&pTxCtrl->Mp.pMacFrm->Body[0]) + 96+(pTxCtrl->Mp.pMacFrm->MacHeader.Tx.MPDU) * TIME_BYTE_2M + 96;
					SetupUsTimeOut( tm, MacBugTxMp );
					DbgClrDDO(DDO_WL_MAC, DDO_WL_MAC_MPEND_ERR);
					DbgWlPrint(B_WL_DBG_ERRMSG,"MpEnd err(%u:%u)\r\n",tm,bMacBugPatch);

					wlMan->Work.MpEndErrCount++;
					return;
				}
			}
		}
	}

	DbgClrDDO(DDO_WL_PS ,DDO_WL_PS_MPING);
	DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_MPING|DDO_WL_MAC_MP_RESUME);
	DbgClrDDO(DDO_WL_MP,DDO_WL_MP_MPING);

	#if	(DEBUG)
	if( DBG_TEST_ON(TEST_WL_MP_RESUME) )
	{
		DbgPrint("[%04x]", pTxCtrl->Mp.pMacFrm->Dot11Header.SeqCtrl.Data);
	}
	#endif

	#if	(DEBUG)
	if( pTxCtrl->Mp.pMacFrm->Dot11Header.FrameCtrl.Data != FC_MP )
	{
		DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
		DbgPrint("MP Fc broken(%04x:%04x)\r\n",pTxCtrl->Mp.pMacFrm->Dot11Header.FrameCtrl.Data,FC_MP);
		DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_FC_ERR);
	}
	#endif

	// MP終了タスクの登録
	AddTask( TASK_CRITICAL_PRIORITY, INTR_MPEND_TASK_ID );

	DbgClrDDO(DDO_WL_INT, DDO_WL_INT_MPEND);
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrStartTx
// Description: 送信開始割り込みルーチン
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/11/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void WlIntrStartTx(void)
{
	LPTX_CTRL	pTxCtrl = &wlMan->TxCtrl;

	// Clear ISR
	#if	(EMU_MACREG)
	*(vu16*)MREG_ISR &= ~MISR_START_TX;
	#else
	*(vu16*)MREG_ISR = MISR_START_TX;
	#endif

	if( wlMan->WlOperation & MAC_BUG_TXBUG_RXNOTPOLL )
	{
		u16 sts  = *(vu16*)MREG_MAC_STATE & 0x00FF;
		u16 adr  = *(vu16*)MREG_WDP_CUR_BUF_ADRS;

		if( ((sts >= 3) && (sts <=5)) &&
			((adr >= ((u32)pTxCtrl->Key[0].pMacFrm/2 & 0x0FFF)) &&
			 (adr <= ((u32)pTxCtrl->Txq[2].pMacFrm/2 & 0x0FFF))) )
		{
			DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_TX_FROM_RXBUF);
			*(vu16*)(MAC_REG_BASE + 0x244) |= 0x0080;
			*(vu16*)(MAC_REG_BASE + 0x244) &= ~0x0080;
			DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_TX_FROM_RXBUF);
		}
	}

	#if	(DEBUG)
	if( DBG_TEST_ON(TEST_WL_RST_TXQ) )
	{
		ResetTxqPri(QID_DATA);
	}
	#endif

	// Debug
	DbgWlPutchar(B_WL_DBG_INT, (WL_DBG_INT_START_TX));
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlIntrStartRx
// Description: 受信開始割り込みルーチン
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/11/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void WlIntrStartRx(void)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPTX_CTRL		pTxCtrl = &wlMan->TxCtrl;

	// Clear ISR
	#if	(EMU_MACREG)
	*(vu16*)MREG_ISR &= ~MISR_START_RX;
	#else
	*(vu16*)MREG_ISR = MISR_START_RX;
	#endif

	DbgSetDDO(DDO_WL_INT, DDO_WL_INT_START_RX);

	// MACバグ対策
	// MACバグ対策
	if( wlMan->WlOperation & MAC_BUG_TXBUG_RXNOTPOLL )
	{
		if( pTxCtrl->BkKeyOut == 0xFFFF ) 
		{
			u32		i,tm;
			u16*	p;
			u16		curr,delt,duration,mpdu,tm_delt;

			DbgSetDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_RXSTART);

			if( (*(vu16*)MREG_SIGNAL_STATE & (SIGNAL_STATE_CCA|SIGNAL_STATE_TRRDY)) != (SIGNAL_STATE_CCA|SIGNAL_STATE_TRRDY) )
			{
				goto not_suspend;
			}

			if( *(vu16*)MREG_WDP_CUR_BUF_ADRS < ((*(vu16*)MREG_RXBUF_STR / 2) & 0x0FFF) )
			{
				DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_DESTROY_TXBUF2);
				DbgPuts("WriteTxBuf\r");
				DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_DESTROY_TXBUF2);
				goto not_suspend;
			}

			// 受信開始アドレス取得
			curr = *(vu16*)MREG_RXBUF_CUR;

			// 受信中でなければCURRは移動している可能性あり
	//		if( (*(vu16*)MREG_SIGNAL_STATE & (SIGNAL_STATE_CCA|SIGNAL_STATE_TRRDY)) == (SIGNAL_STATE_CCA|SIGNAL_STATE_TRRDY) )
			{
				p = (u16*)&((LPRXFRM_MAC)GetMacRxAdrs(curr))->MacHeader.Rx.MPDU;

				// RingBuf対策
				p = (u16*)AdjustRingPointer(p);

				// MPDU
				mpdu = *p;

				// Skip RSSI
				p += 2;

				// RingBuf対策
				p = (u16*)AdjustRingPointer(p);

				// 受信フレームがMPのとき、送信キューを解除
				if( (*p++ & 0xE7FF) == FC_MP )
				{
					DbgSetDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_CHK_FC);
					DbgClrDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_CHK_FC);

					// RingBuf対策
					p = (u16*)AdjustRingPointer(p);

					// Load Timer
					tm = (u32)*(vu16*)MREG_TSF0 - 0x10000UL;

					// Wait to received adrs2
					while(1)
					{
						// 受信中?
	//					if( (*(vu16*)MREG_SIGNAL_STATE & (SIGNAL_STATE_CCA|SIGNAL_STATE_TRRDY)) != (SIGNAL_STATE_CCA|SIGNAL_STATE_TRRDY) ) goto not_suspend;

						delt = *(vu16*)MREG_WDP_CUR_BUF_ADRS - curr;
						if( delt & 0x8000 ) delt += (pWork->Ofst.RxBuf.Size/2);

						// 6:MacHeader,1:FrameCtrl,1:Duration,3:Adsr1,3:Adrs2
						if( delt > 6+1+1+3+3 ) break;

						// timeout?
						tm_delt = (u16)((u32)*(vu16*)MREG_TSF0 - tm);
						if( tm_delt > WAIT_RX_ADRS2 )
						{
	//						DbgSetDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_TIMEOUT1);
	//						DbgPrint(("Write Adrs2 Timeout[%u]\r\n",delt));
	//						DbgClrDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_TIMEOUT1);
							goto not_suspend;
						}
					}

					// Skip Duratoin and Adrs1
					duration = *p;
					p += 4;

					// Check BSSID(Adrs2)
					for( i = 0 ; i < 3 ; i++ )
					{
						// RingBuf対策
						p = (u16*)AdjustRingPointer(p);

						if( *p++ != pWork->BSSID[i] ) goto not_suspend;
					}

					// Skip Adrs3,SeqCtrl,TXOP
					p += 5;

					// RingBuf対策
					p = (u16*)AdjustRingPointer(p);

					// Wait to received PollBitmap
					while(1)
					{
						// 受信中?
	//					if( (*(vu16*)MREG_SIGNAL_STATE & (SIGNAL_STATE_CCA|SIGNAL_STATE_TRRDY)) != (SIGNAL_STATE_CCA|SIGNAL_STATE_TRRDY) ) goto not_suspend;

						delt = *(vu16*)MREG_WDP_CUR_BUF_ADRS - curr;
						if( delt & 0x8000 ) delt += (pWork->Ofst.RxBuf.Size/2);

						// 6:MacHeader,1:FrameCtrl,1:Duration,3:Adsr1,3:Adrs2,3:Adrs3,1:SeqCtrl,1:TXOP,1:PollBitmap
						if( delt > 6+1+1+3+3+3+1+1+1 ) break;

						// timeout?
						tm_delt = (u16)((u32)*(vu16*)MREG_TSF0 - tm);
						if( tm_delt > WAIT_RX_BITMAP )
						{
	//						DbgSetDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_TIMEOUT2);
	//						DbgPrint(("Write PollBitmap Timeout[%u]\r\n",delt));
	//						DbgClrDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_TIMEOUT2);
							goto not_suspend;
						}
					}

					// Check PollBimap
/* nioufw: older WL tests its own poll bit kept in TX_CTRL.MyBitmap */
					if( (*p++ & pTxCtrl->MyBitmap) == 0 )
					{
						#if	(DEBUG)
						if( pTxCtrl->BkKeyIn != 0xFFFF )
						{
							DbgPrint(("BkKeyIn Clr err\r\n"));
						}
						#endif
						DbgSetDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_RESET);

						// KeyInとKeyOutを保存
	//					pTxCtrl->BkKeyIn  = *(vu16*)MREG_KEYIN_ADRS;
						pTxCtrl->BkKeyOut = *(vu16*)MREG_KEYOUT_ADRS;

						// KeyOutをクリア
						*(vu16*)MREG_TXQ_RESET = TXQ_RST_KEYOUT;

						pWork->NotPollTxErrCount++;

						// Keyの復元
						while(1)
						{
	//						if( *(vu16*)MREG_ISR & MISR_RXCNTUP )
	//						{
	//							if( *(vu16*)MREG_CNTUP_ISR & (RXCNTSTS_FCS_ERR|RXCNTSTS_FCS_OK|RXCNTSTS_BUF_OVF_ERR) ) break;
	//						}
							if( (*(vu16*)MREG_SIGNAL_STATE & (SIGNAL_STATE_CCA|SIGNAL_STATE_TRRDY)) != (SIGNAL_STATE_CCA|SIGNAL_STATE_TRRDY) ) break;
						}
						// multiPollRecievedクリアシーケンス開始
						*(vu16*)(MAC_REG_BASE + 0x244) |= 0x0040;

						// multiPollReceivedクリアシーケンス終了
						*(vu16*)(MAC_REG_BASE + 0x244) &= ~0x0040;

						*(vu16*)(MAC_REG_BASE + 0x228)  = 0x0008;
						*(vu16*)(MAC_REG_BASE + 0x228)  = 0x0000;
						MultiPollRevicedClearSeq();
					}
				}
			}
not_suspend:
			DbgClrDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_RXSTART);
		}
	}
/*
	// MACバグ対策
	if( wlMan->WlOperation & MAC_BUG_DIFF_CURR )
	{
		if( wlMan->RxCtrl.wlCurr != *(vu16*)MREG_RXBUF_CUR )
		{
			WlIntrRxEnd();
		}
	}
*/
/*
	{
		u32 i;
		u16	curr,delt;
		// 受信開始アドレス取得
		curr = *(vu16*)MREG_RXBUF_CUR;

		for(i=0;i<5;i++)
		{
			delt = *(vu16*)MREG_WDP_CUR_BUF_ADRS - curr;
			if( delt & 0x8000 ) delt += (wlMan->Work.Ofst.RxBuf.Size/2);
			DbgPrint("[%x]",delt);
		}
		DbgPuts("\r");
	}*/
	// Debug
	DbgWlPutchar(B_WL_DBG_INT, (WL_DBG_INT_START_RX));

	DbgClrDDO(DDO_WL_INT, DDO_WL_INT_START_RX);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SetParentTbttTxq
// Description: 親機のTBTT送信キューイング処理
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/30/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
/* nioufw: older form of the firmware WL: no broadcast queue, the Busy flags are not tested */
static void SetParentTbttTxq(void)
{
	LPTX_CTRL	pTxCtrl = &wlMan->TxCtrl;
	u32	bTask = FALSE;

	// Reset Pri1 & 0
	ResetTxqPri(QID_MANCTRL);
	ResetTxqPri(QID_DATA);

	if( pTxCtrl->Txq[QID_MANCTRL].pMacFrm->MacHeader.Tx.Status != 0 )
	{
		bTask = TRUE;
	}
	else
	{
		pTxCtrl->Txq[QID_MANCTRL].Busy = 0;
	}

	if( pTxCtrl->Txq[QID_DATA].pMacFrm->MacHeader.Tx.Status != 0 )
	{
		bTask = TRUE;
	}
	else
	{
		pTxCtrl->Txq[QID_DATA].Busy = 0;
	}

	if(bTask)
	{
		AddTask( TASK_CRITICAL_PRIORITY, INTR_TXEND_TASK_ID );
	}
	AddTask( TASK_CRITICAL_PRIORITY, PARENT_TBTT_TXQ_TASK_ID );
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MacBugTxMp
// Description: MPEND後にMPを送信するMACのバグ対策
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 02/02/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void MacBugTxMp(void* arg)
{
#pragma	unused(arg)

	u32	x,i;
	u16	seqCtrl,seqCtrl2;

	// 割り込み禁止(WlIntrXXX関数は割り込み関数のため、割り込み禁止にしておく)
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// SeqCtrlをインクリメントする
	seqCtrl = *(vu16*)MREG_CURR_SEQCTRL;
	*(vu16*)MREG_JUMP_TST = 0x1000;
	for( i = 100 ; i > 0 ; i-- )
	{
		seqCtrl2 = *(vu16*)MREG_CURR_SEQCTRL;
		if( seqCtrl != seqCtrl2 ) break;
	}
	*(vu16*)MREG_JUMP_TST = 0x0000;
	#if	(DEBUG)
	DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_UPDATESEQ);
	DbgPrint("UpSeqCtrl:%04x->%04x\r\n",seqCtrl,seqCtrl2);
	DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_UPDATESEQ);
	if( i == 0 )
	{
		DbgPrint("Update SeqCtrl Timeout\r\n");
	}
	#endif	

	// Release版では、WlIntrMpEndにて実行される
	#if	(DEBUG)
	// 受信バッファからKeyDataを取り出す
	WlIntrRxEnd();

	// 再びWlIntrRxEndを呼び出さないためにチェックフラグ設定
	wlMan->TxCtrl.Mp.pMacFrm->MacHeader.Tx.Status2 = wlMan->TxCtrl.pMpEndInd->mpKey.bitmap;
	#endif

	// MP-End 処理
	WlIntrMpEnd(FALSE);

	// 割り込み許可
	OS_EnableIrqMask(x);

	DbgWlPrint(B_WL_DBG_ERRMSG,"Exec WlIntrMpEnd\r\n");
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: AdjustRingPointer
// Description: Ring調整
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
void* AdjustRingPointer(void* p)
{
	if( (u32)p >= (MAC_MEM_BASE + MBUF_MAC_RX_END) )
	{
		p = (void*)( (u32)p - (u32)wlMan->Work.Ofst.RxBuf.Size );
	}

	return p;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MultiPollRevicedClearSeq
// Description: Ring調整
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 03/16/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void MultiPollRevicedClearSeq(void)
{
	LPTX_CTRL	pTxCtrl = &wlMan->TxCtrl;

	if( pTxCtrl->BkKeyOut != 0xFFFF ) 
	{
		u16	bkKeyIn;

		// Keyを戻す
		bkKeyIn = *(vu16*)MREG_KEYIN_ADRS;
		*(vu16*)MREG_KEYIN_ADRS  = pTxCtrl->BkKeyOut;
		*(vu16*)MREG_MDP_CONFIG |= 0x0080;
		*(vu16*)MREG_KEYIN_ADRS  = bkKeyIn;

		#if	(DEBUG)
		if( (*(vu16*)MREG_KEYIN_ADRS  != bkKeyIn ) ||
			(*(vu16*)MREG_KEYOUT_ADRS != pTxCtrl->BkKeyOut) )
		{
			DbgPrint(("Restore Key err\r\n"));
		}
		#endif

		// フラグクリア
		pTxCtrl->BkKeyOut = 0xFFFF;

		DbgClrDDO(DDO_WL_MACBUG_NOTPOLL,DDO_WL_MACBUG_NOTPOLL_RESET);
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CheckKeyTxEnd
// Description: 
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 03/16/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static u32 CheckKeyTxEnd(void)
{
	LPTX_CTRL	pTxCtrl = &wlMan->TxCtrl;

	if( CheckKeyTxEndMain(&pTxCtrl->Key[0]) )
	{
		DbgClrDDO(DDO_WL_MP,DDO_WL_MP_KEYBUF_0);
		return TRUE;
	}
	if( CheckKeyTxEndMain(&pTxCtrl->Key[1]) )
	{
		DbgClrDDO(DDO_WL_MP,DDO_WL_MP_KEYBUF_1);
		return TRUE;
	}

	return FALSE;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CheckKeyTxEndMain
// Description: 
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
static u32 CheckKeyTxEndMain(LPTXQ pTxq)
{
	if( (pTxq->Busy) && (pTxq->pMacFrm->MacHeader.Tx.Status & TXSTS_FINISH) )
	{
		if( (SetMacTxAdrs(pTxq->pMacFrm) | TXQ_ENABLE) != *(vu16*)MREG_KEYOUT_ADRS )
		{
			TxEndKeyData(pTxq);

			return TRUE;
		}
	}

	return FALSE;
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                         初期化関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitializeIntr
// Description: 初期化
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
void InitializeIntr(void)
{
	// 割り込み関連関数テーブル初期化
	OS_SetIrqFunction( OS_IE_WIRELESS, WlIntr );

	// 割り込み許可
	OS_EnableIrqMask(OS_IE_WIRELESS);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ReleaseIntr
// Description: 割り込み開放
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 11/09/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void ReleaseIntr(void)
{
	// 割り込み不許可
	OS_DisableIrqMask(OS_IE_WIRELESS);

	// 割り込み関連関数テーブル初期化
	OS_SetIrqFunction( OS_IE_WIRELESS, NULL );
}

