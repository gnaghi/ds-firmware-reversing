//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library DEVICE コマンド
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
//  09/04/2003	Seyama	 first
//
//======================== END OF FILE DESCRIPTION =============================
#define	__DEVCMD_C_
#define	__INSYSROM__

#include "WlSys.h"
#include "DbgChar.h"

#include "WlLib.h"
#include "WlCmdIf.h"
#include "WlNic.h"
#include "MAC.h"
#include "Flash.h"
#include "DevCmd.h"

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DEV_ShutdownReqCmd
// Description: SHUTDOWNコマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/04/2003  Seyama  Procedure created
// 09/19/2003  Seyama  ステートの移動を追加
// 01/16/2004  Seyama  Shutdownへ変更
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 DEV_ShutdownReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
//	WlDevShutdownReq* pReq = (WlDevShutdownReq*)pReqt;

	// For Debug
	DbgWlPutchar(B_WL_DBG_DEVCMD,(WL_DBG_DEVCMD_SHUTDOWN));

	// Confirmヘッダ作成
//	pCfmt->header.code   = WL_CMDCODE_DEV_SHUTDOWN;
	pCfmt->header.length = CalcCfmMsgLength(WlDevShutdownCfm);

	// ステートチェック
	if( (wlMan->Work.STA != STA_SHUTDOWN) && (wlMan->Work.STA != STA_IDLE)  ) return WL_CMDRES_STATE_WRONG;

	// ステート移動
	WSetStaState(STA_SHUTDOWN);

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DEV_IdleReqCmd
// Description: IDLEコマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/04/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 DEV_IdleReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
//	WlDevIdleReq* pReq = (WlDevIdleReq*)pReqt;

	// For Debug
	DbgWlPutchar(B_WL_DBG_DEVCMD,(WL_DBG_DEVCMD_IDLE));

	// Confirmヘッダ作成
//	pCfmt->header.code   = WL_CMDCODE_DEV_IDLE;
	pCfmt->header.length = CalcCfmMsgLength(WlDevIdleCfm);

	// ステートチェック
	if( wlMan->Work.STA > STA_CLASS1 ) return WL_CMDRES_STATE_WRONG;

	// Joinチェック
	if( wlMan->Work.bSynchro ) return WL_CMDRES_STATE_WRONG;

	// チェックサム確認
	#ifndef	SDK_NOCHK_ERR_WL
	if( FLASH_VerifyCheckSum(NULL) != 0 ) return WL_CMDRES_FLASH_ERR;
	#endif

	// ステート移動
	WSetStaState(STA_IDLE);

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DEV_Class1ReqCmd
// Description: CLASS1コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/04/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 DEV_Class1ReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
//	WlDevClass1Req* pReq = (WlDevClass1Req*)pReqt;

	// For Debug
	DbgWlPutchar(B_WL_DBG_DEVCMD,(WL_DBG_DEVCMD_CLASS1));

	// Confirmヘッダ作成
//	pCfmt->header.code   = WL_CMDCODE_DEV_CLASS1;
	pCfmt->header.length = CalcCfmMsgLength(WlDevClass1Cfm);

	// ステートチェック
	if( (wlMan->Work.STA == STA_IDLE) || 
		((wlMan->Work.STA == STA_CLASS1) && (wlMan->Work.bSynchro==0)) )
	{
		// ステート移動
		WSetStaState(STA_CLASS1);

		return WL_CMDRES_SUCCESS;
	}

	 return WL_CMDRES_STATE_WRONG;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DEV_RebootReqCmd
// Description: REBOOTコマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/04/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 DEV_RebootReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
//	WlDevRebootReq* pReq = (WlDevRebootReq*)pReqt;

	// For Debug
	DbgWlPutchar(B_WL_DBG_DEVCMD,(WL_DBG_DEVCMD_REBOOT));

	// Confirmヘッダ作成
//	pCfmt->header.code   = WL_CMDCODE_DEV_REBOOT;
	pCfmt->header.length = CalcCfmMsgLength(WlDevRebootCfm);

	// 無線停止
	if( wlMan->Work.STA >= STA_CLASS1 ) WStop();

	// WL再初期化
	WlessLibReboot();

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DEV_ClearWlInfoReqCmd
// Description: 無線情報の初期化コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/04/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 DEV_ClearWlInfoReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
//	WlDevClrInfoReq* pReq = (WlDevClrInfoReq*)pReqt;

	// For Debug
	DbgWlPutchar(B_WL_DBG_DEVCMD,(WL_DBG_DEVCMD_CLRINFO));

	// ステートチェック
	if( wlMan->Work.STA == STA_SHUTDOWN ) return WL_CMDRES_STATE_WRONG;

	// Confirmヘッダ作成
//	pCfmt->header.code   = WL_CMDCODE_DEV_INIT_INFO;
	pCfmt->header.length = CalcCfmMsgLength(WlDevClrInfoCfm);

	// カウンタクリア
	WInitCounter();

	//
	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DEV_GetVerInfoReqCmd
// Description: バージョン情報取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/04/2003  Seyama  Procedure created
// 12/03/2003  Seyama  削除
// 01/16/2003  Seyama  バージョン情報取得コマンドに変更
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 DEV_GetVerInfoReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
	static const u8 wlVersion[8] ATTRIBUTE_ALIGN(2) = WL_REVISION;

//	WlDevGetVerInfoReq* pReq = (WlDevGetVerInfoReq*)pReqt;
	WlDevGetVerInfoCfm* pCfm = (WlDevGetVerInfoCfm*)pCfmt;

	// For Debug
	DbgWlPutchar(B_WL_DBG_DEVCMD,(WL_DBG_DEVCMD_VERINFO));

	// Confirmヘッダ作成
//	pCfm->header.code   = WL_CMDCODE_DEV_GET_VERINFO;
	pCfm->header.length = CalcCfmMsgLength(WlDevGetVerInfoCfm);

	// 取得
	MI_CpuCopy16( (u16*)wlVersion, (u16*)pCfm->wlVersion, sizeof(wlVersion) );
	pCfm->macVersion    = *(vu16*)MREG_VERSION;
	pCfm->bbpVersion[0] = BBP_Read(0);
	pCfm->bbpVersion[1] = CalcBbpCRC();
	pCfm->rfVersion     = wlMan->Rf.Id;

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DEV_GetWlInfoReqCmd
// Description: 無線情報取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/04/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 DEV_GetWlInfoReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
//	WlDevGetInfoReq* pReq = (WlDevGetInfoReq*)pReqt;
	WlDevGetInfoCfm *pCfm = (WlDevGetInfoCfm*)pCfmt;

	// For Debug
	DbgWlPutchar(B_WL_DBG_DEVCMD,(WL_DBG_DEVCMD_GETINFO));

	// ステートチェック
	if( wlMan->Work.STA == STA_SHUTDOWN ) return WL_CMDRES_STATE_WRONG;

	// Confirmヘッダ作成
//	pCfm->header.code   = WL_CMDCODE_DEV_GET_INFO;
	pCfm->header.length = CalcCfmMsgLength(WlDevGetInfoCfm);

	// 取得
	WUpdateCounter();
	WLLIB_DmaCopy32( (u32)&wlMan->Counter, (u32)&pCfm->counter, sizeof(WlCounter) );

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DEV_GetStateReqCmd
// Description: ステート情報取得コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/04/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 DEV_GetStateReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt)
//	WlDevGetStateReq* pReq = (WlDevGetStateReq*)pReqt;
	WlDevGetStateCfm* pCfm = (WlDevGetStateCfm*)pCfmt;

	// For Debug
	DbgWlPutchar(B_WL_DBG_DEVCMD,(WL_DBG_DEVCMD_GETSTA));

	// Confirmヘッダ作成
//	pCfm->header.code   = WL_CMDCODE_DEV_GET_STATE;
	pCfm->header.length = CalcCfmMsgLength(WlDevGetStateCfm);

	// 取得
	pCfm->state         = wlMan->Work.STA;

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DEV_TestSignalReqCmd
// Description: テスト信号コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 03/11/2004  Seyama  Procedure created
// 03/22/2005  Seyama  EnableChannel設定を無視するように修正
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 DEV_TestSignalReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
	WlDevTestSignalReq* pReq = (WlDevTestSignalReq*)pReqt;
	WlDevTestSignalCfm* pCfm = (WlDevTestSignalCfm*)pCfmt;
	LPWORK_PARAM 	 pWork   = &wlMan->Work;
	u32	tmp;

	// For Debug
	DbgWlPutchar(B_WL_DBG_DEVCMD,(WL_DBG_DEVCMD_TESTSIGNAL));

	// Confirmヘッダ作成
	pCfm->header.length = CalcCfmMsgLength(WlDevTestSignalCfm);

	// ステートチェック
	if( (pWork->STA & STA_MAIN_MASK) != STA_IDLE ) return WL_CMDRES_STATE_WRONG;

	// パラメータチェック
	if( pReq->control > MAX_TEST_SIGNAL_CONTROL                  ) return WL_CMDRES_INVALID_PARAM;
	if( (pReq->rate != RF_RATE_1M) && (pReq->rate != RF_RATE_2M) ) return WL_CMDRES_INVALID_PARAM;
	if( CheckEnableChannel(pReq->channel) == 0                   ) return WL_CMDRES_INVALID_PARAM;
	if( pReq->signal > MAX_TEST_SIGNAL                           ) return WL_CMDRES_INVALID_PARAM;

	// チェックサム確認
	#ifndef	SDK_NOCHK_ERR_WL
	if( FLASH_VerifyCheckSum(NULL) != 0 ) return WL_CMDRES_FLASH_ERR;
	#endif

	switch(pReq->control)
	{
	case	WL_CMDLABEL_TEST_SIGNAL_ON:

		// ステートチェック
		if( pWork->STA != STA_IDLE ) return WL_CMDRES_STATE_WRONG;

		// MCLK調整値再設定
		tmp = 0;
		FLASH_DirectRead( FLASH_ADRS(bbpInitRegs[1]), 1, (u8*)&tmp );
		if( BBP_Read(0x01) != tmp )
		{
			BBP_Write(0x01,tmp);

			// MCLK安定ウエイト
			WWaitus(5000);
		}

		switch(pReq->signal)
		{
		case	WL_CMDLABEL_TEST_SIGNAL_NOMOD_0:
		case	WL_CMDLABEL_TEST_SIGNAL_NOMOD_1:
		case	WL_CMDLABEL_TEST_SIGNAL_PN15:
			// ステート設定
			pWork->STA = STA_IDLE_TEST;

			// チャンネル設定
			WSetChannel(pReq->channel,TRUE);

			// 強制Active
			*(vu16*)MREG_SET_FORCE_POWER = FPWR_STS_ACTIVE;

			// PLL Lock Wait
			WWaitus(1500);

			// 送信レート保存
			pWork->PN15Rate = pReq->rate;

			// 無変調？
			tmp = BBP_Read(2);
			if( pReq->signal <= WL_CMDLABEL_TEST_SIGNAL_NOMOD_1 )
			{
				tmp |= 0x10; 
			}

			// 送信開始
			*(vu16*)MREG_SP_DIRECT      = pReq->rate;
			if(pReq->signal == WL_CMDLABEL_TEST_SIGNAL_NOMOD_1)
			{
				tmp |= 0x20;
				*(vu16*)MREG_SERIAL_DAT_SEL = 3;
			}
			else
			{
				*(vu16*)MREG_SERIAL_DAT_SEL = pReq->signal;
			}
			BBP_Write(2, tmp);
			*(vu16*)MREG_EN_DIRECT_CTL  = 0x0823;				// Long, Short:0x0923

			// RFがMAX2822の場合周期的にリセットする
			#ifdef	SDK_INCLUDE_MAX2822
			if( wlMan->Rf.Id == MAX2822 )
			{
				SetupPeriodicTimeOut( 50, TestSignalRestart );
			}
			#endif
			break;

		case	WL_CMDLABEL_TEST_SIGNAL_01PTN_SCR_ON:
		case	WL_CMDLABEL_TEST_SIGNAL_01PTN_SCR_OFF:
			CarrierSuppresionSignal(pReq);
			break;
		}
		break;

	case	WL_CMDLABEL_TEST_SIGNAL_OFF:

		if( pWork->STA == STA_IDLE_TEST )
		{
			// アラームクリア
			ClearPeriodicTimeOut();

			// 送信停止
			*(vu16*)MREG_EN_DIRECT_CTL  = 0x0000;
			*(vu16*)MREG_SERIAL_DAT_SEL = 0x0001;

			// Sleep
			*(vu16*)MREG_SET_FORCE_POWER = FPWR_STS_DISABLE;

			//無変調時のBBPREG変更を戻す
			tmp = BBP_Read(2);
			tmp &= ~0x30; 
			BBP_Write(2, tmp);
		}
		else if( pWork->STA == STA_IDLE_TEST2 )
		{
			// 送信終了割り込みにて行う
			// ステート設定
			pWork->SigTest2 = 0;
			// 送信完了待ち
			while( *(vu16*)MREG_CMD != 0 ) {}

			// Scrambler
			BBP_Write(6,pWork->Scrambler);
		}
		else
		{
			return WL_CMDRES_STATE_WRONG;
		}

		// ステート設定
		pWork->STA = STA_IDLE;
		break;
	}

	return WL_CMDRES_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: TestSignalRestart
// Description: テスト信号コマンド用サブ関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 03/11/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifdef	SDK_INCLUDE_MAX2822
static void TestSignalRestart(void* arg)
{
#pragma	unused(arg)
	u32		k;
	BOOL	i;

	// 割り込み禁止
	i = OS_DisableInterrupts();

	// 送信停止
	*(vu16*)MREG_EN_DIRECT_CTL ^= 1;//送信停止周期16.74ms

	// 受信開始
	*(vu16*)MREG_EN_DIRECT_CTL |= 0x10;//送信停止～受信開始2us

	// Wait
//	for( k = 0 ; k < 10 ; k++ ){}
	OS_SpinWait( HW_CPU_CLOCK_ARM7/500000 ); // 2usのウェイト

	// 受信停止
	*(vu16*)MREG_EN_DIRECT_CTL &= ~0x10;//受信開始～送信停止2us

	// Wait
//	for( k = 0 ; k < 1 ; k++ ){}
	OS_SpinWait( HW_CPU_CLOCK_ARM7/500000 ); // 2usのウェイト

	// レート設定
	*(vu16*)MREG_SP_DIRECT      = wlMan->Work.PN15Rate;

	// 送信開始
	*(vu16*)MREG_EN_DIRECT_CTL ^= 1;//受信停止～送信開始2us

	// 割り込み許可
	OS_RestoreInterrupts(i);
}
#endif	//	SDK_INCLUDE_MAX2822

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CarrierSuppresionSignal
// Description: キャリア抑制測定送信関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 07/15/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void CarrierSuppresionSignal(WlDevTestSignalReq* pReq)
{
	u32	i;
	u16	*p;
	LPTXFRM_MAC	pTxFrm = (LPTXFRM_MAC)MAC_MEM_BASE;
	LPWORK_PARAM	pWork   = &wlMan->Work;

	WStart();
	WStop();

	// Scrambler
	pWork->Scrambler = BBP_Read(6);
	if( pReq->signal == WL_CMDLABEL_TEST_SIGNAL_01PTN_SCR_OFF )
	{
		BBP_Write(6,0);
	}

	// Set Mac Header
	MI_CpuClear16(&pTxFrm->MacHeader,sizeof(pTxFrm->MacHeader));
	pTxFrm->MacHeader.Tx.Service_Rate = RF_RATE_2M;
	pTxFrm->MacHeader.Tx.MPDU         = 2000;

	// Set Tx Data
	p = (u16*)&pTxFrm->Dot11Header;
	for( i = 0 ; i < 1500+sizeof(pTxFrm->Dot11Header)+4 ; i+=2 ) *p++ = 0x5555;

	pTxFrm->Dot11Header.FrameCtrl.Data = 0x0008;

	// Fix SeqCtrl and no FCS Mode
	*(vu16*)MREG_TX_TEST_MODE = 0x0006;

	// ステート設定
	pWork->STA = STA_IDLE_TEST2;
	pWork->SigTest2 = 1;

	// チャンネル設定
	WSetChannel(pReq->channel,TRUE);

	// 強制Active
	*(vu16*)MREG_SET_FORCE_POWER = FPWR_STS_ACTIVE;

	// PLL Lock Wait
	WWaitus(1500);

	// IMR
	*(vu16*)MREG_IMR = MIMR_TXEND;

	// MAC START
	*(vu16*)MREG_CMD = MACCMD_START;

	// TxStart
	*(vu16*)MREG_TXQ_OPEN = TXQ_OPEN_TXQ0;
	*(vu16*)MREG_TXQ0     = TXQ_ENABLE | (u16)SetMacTxAdrs(pTxFrm);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: IntrCarrierSuppresionSignal
// Description: キャリア抑制測定送信完了関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 07/15/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void IntrCarrierSuppresionSignal(void)
{
	LPTXFRM_MAC	pTxFrm = (LPTXFRM_MAC)MAC_MEM_BASE;

	if( wlMan->Work.SigTest2 )
	{
		// 次の送信
		pTxFrm->MacHeader.Tx.Status         = 0;
		pTxFrm->MacHeader.Tx.rsv_RetryCount = 0;

		*(vu16*)MREG_TXQ0    |= TXQ_ENABLE;
	}
	else
	{
		// 送信停止
		*(vu16*)MREG_TXQ_CLOSE = TXQ_CLOSE_TXQ0;

		// MAC START
		*(vu16*)MREG_CMD = 0;

		// IMR
		*(vu16*)MREG_IMR = MIMR_TXEND;
		*(vu16*)MREG_ISR = 0xFFFF;

		// Normal Mode
		*(vu16*)MREG_TX_TEST_MODE = 0x0000;

		// Sleep
		*(vu16*)MREG_SET_FORCE_POWER = FPWR_STS_DISABLE;
	}
}
