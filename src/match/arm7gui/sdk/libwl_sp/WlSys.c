//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: メイン ルーチン
//   _____________________________________________________________________
//  |                                                                     |
//  |  Copyright (C) 2001 Mitsumi electric co,. ltd. All Rights Reserved. |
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
//  06/30/2003	Seyama	 first
//  09/10/2003  Seyama   再初期化関数追加
//  09/12/2003  Seyama   無線パラメータ初期値設定追加
//
//======================== END OF FILE DESCRIPTION =============================
#define	__WLSYS_C_
#define	__INSYSROM__

#include "WlSys.h"
#include "WlLib.h"
#include "DbgChar.h"

#include "TaskMan.h"
#include "BufMan.h"
#include "WlCmdIf.h"
#include "WlNic.h"
#include "WlIntr.h"
#include "Diag.h"
#include "WlCmdLabel.h"
#include "MAC.h"
#include "Compati.h"

#include "libirissubpeeprom.h"
#include "EEPROM.h"
#include "Flash.h"
#include "CfgDevs.h"

#if	(DEBUG)
#include "DbgChar.h"
#endif

#if	(DEBUG)
#ifdef	ONLY_WL
u16	ddoDbgLevel;
u16	testDbgLevel;
#endif
#endif


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlessLibReboot
// Description: WLを初期状態に戻します
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 08/28/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WlessLibReboot(void)
{
	// 必要なデータのバックアップ
	
	// Timer停止
	ClearTimeOut();

	// RF停止
	// BB停止
	// MAC停止
	WShutdown();

	// デバイスの初期化
	InitMac();

	// 各種変数の初期化
	ReleaseAllWlHeapBuf();
	InitializeTask();
	InitializeParam( wlMan->Config.pCAM, wlMan->Config.CamMaxStaNum );
	InitializeCmdIf();
	InitializeMLME();
	InitializeCAM();

	// パラメータの初期化
	WSetDefaultParameters();

	// 各種変数の復帰
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WlessLibInit
// Description: WLの作業領域の初期化と変数の初期化を行う
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 08/28/2003  Seyama  Procedure created
// 09/12/2003  Seyama  無線デフォルト値設定追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//-------------------------------------------------
//  Wireless Library 初期化のセクションを定義
//-------------------------------------------------
//#pragma define_section wllib "wllib_code"
//#pragma	section wllib begin
u32 WL_InitDriver( WlInit* pInit )
{
	u32	adrs = pInit->workingMemAdrs;
	u16	sts;

	// 作業領域アドレスの保存
	*(u32*)(WL_WORKADRS_BUF_ADRS) = adrs;

    MI_CpuClearFast((void*)adrs, sizeof(WL_MAN));  // 作業領域 クリア

	// ロックIDの取得
	wlMan->lockID = OS_GetLockID();

	// DMAの設定
	wlMan->DmaChannel  = pInit->dmaChannel;
	wlMan->DmaMaxCount = pInit->dmaMaxSize / 2;
	if( wlMan->DmaMaxCount == 0 ) wlMan->DmaMaxCount = 0xFFFFFFFF;

	// ヒープの初期化
	InitializeHeapBuf( (LPHEAP_INFO)&pInit->heapType );

	// Flashイメージの作成
	#if	(USE_FLASH)
	FLASH_MakeImage();
	#endif

	// カウンタクリア
	#if	(DEBUG)
	WInitCounter();
	#endif

	//-------------------------
	// ハードウエア初期化
	//-------------------------
	// MAC動作開始
	#ifndef	SDK_TEG
	reg_SND_POWCNT |= 0x0002;
	#endif

	// Wait設定
	#ifndef	SDK_TEG
//    *(vu16*)REG_EXMEMCNT_H = 0x009B; /* 0:17/5 - 1:17/9 ,PHI-ON */ //(同期版)
    *(vu16*)REG_EXMEMCNT_H = 0x0030; /* 0:9/5 - 1:5/3 */
	#else
    *(vu16*)REG_EXMEMCNT_H = PHI33M_OUT_ENABLE |					// 33MHz出力
    						 WLMEM0_1ST_9WAIT | WLMEM0_2ND_5WAIT |	// 9/5 - メモリ
    						 WLMEM1_1ST_9WAIT | WLMEM1_2ND_9WAIT;	// 9/3 - レジスタ
	#endif

	// ロック処理
	#ifdef	SDK_TEG
	wlMan->bUnLocked = FALSE;
	OS_LockCartridge(wlMan->lockID);
	#endif

	#if	(USE_FLASH)
	wlMan->WlDbgLevel = 0x0003;
	sts               = 0;
	#else
	AccConfigROM( ACC_CFG_ROM_ADRS, ACC_CFG_ROM_DATA, ACC_CFG_ROM_ERASE );
	sts = WLi_IrisReadEeprom( (u16*)IRIS_EEPROM_ADRS(wmTemp.WlDbgLevel), (u16*)&wlMan->WlDbgLevel, 4 );
	if(sts)
	{
		wlMan->Config.DiagResult |= WL_DIAG_ERR_EEPROM_ACC;
	}
	#endif

	// 動作規定
	#if	(USE_FLASH)
	FLASH_Read( FLASH_ADRS(enableChannel), 2, (u8*)&wlMan->EnableChannel );
	FLASH_Read( FLASH_ADRS(wlOperation)  , 2, (u8*)&wlMan->WlOperation   );
	#else
	wlMan->EnableChannel = 0x7FFE;
	WLi_IrisReadEeprom( (u16*)IRIS_EEPROM_ADRS(wlOperation), &wlMan->WlOperation, 2 );
	#endif

	// メッセージキューの保存
	wlMan->pRecvMsgQueue = pInit->sendMsgQueuep;
	wlMan->pSendMsgQueue = pInit->recvMsgQueuep;

	// 各種変数の初期化
	InitializeParam( (LPCAM_ELEMENT)pInit->camAdrs, pInit->camSize / sizeof(CAM_ELEMENT) );
	InitializeTask();
	InitializeCmdIf();
	InitializeMLME();
	InitializeCAM();
	InitializeAlarm();

	// フラッシュチェックサムの確認
	#if	(USE_FLASH)
	#ifndef	SDK_SKIP_CHECKSUM_WL
	{
		u32	crc;
		if( FLASH_VerifyCheckSum(&crc) != 0 )
		{
			wlMan->Config.DiagResult |= WL_DIAG_ERR_CHECKSUM;
			#ifndef	SDK_NOCHK_ERR_WL
			goto exit_init;
			#endif
		}
	}
	#endif	// #ifndef SDK_SKIP_CHECKSUM_WL
	#endif	// USE_FLASH

	// デバイス設定
	WConfigDevice();

	// デバイスの診断-1
	DiagMacRegister();

	// SHUTDOWN解除
	WWakeUp();

	// デバイスの初期化-1
	InitMac();
	if(sts == 0)
	{
		InitRF();
	}

	// デバイスの診断-2
	DiagMacMemory();
#ifndef	SDK_CPU_COPY_WL
	DiagMacDma();
#else
	DbgPrint("Not use MAC DMA\r\n");
#endif
	#if	(1)
	DiagBaseBand();
#if	(DEBUG)
	DiagRF();
#endif
	#endif

	// デバイスの初期化-2
	if(sts == 0)
	{
		InitBaseBand();
	}
#if	(DEBUG)
	else
	{
		// Check EEPROM Access
		DbgPuts("Can't access EEPROM\r");
		DbgPuts("Skip to initialize BBP/RF parameters\r");
	}
#endif

	// パラメータの初期化
	WSetDefaultParameters();

	// SHUTDOWN
	WShutdown();

exit_init:
	// ロック解除
	#ifdef	SDK_TEG
	OS_UnLockCartridge(wlMan->lockID);
	wlMan->bUnLocked = TRUE;
	#endif

	// スレッド登録
	OS_CreateThread( &wlMan->TaskMan.Thread, MainTaskRoutine, NULL, pInit->stack, pInit->stacksize, pInit->priority );
	#ifndef	ONLY_WL
	// スタックチェック用
/* nioufw: no stack check fill in the firmware WL */
	#endif
	OS_WakeupThreadDirect( &wlMan->TaskMan.Thread );

	// 割り込み許可
	InitializeIntr();

	return wlMan->Config.DiagResult;
}
//#pragma	section wllib end

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WL_GetThreadStruct
// Description: WLのスレッド構造体へのポインタを取得
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/28/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
OSThread* WL_GetThreadStruct(void)
{
	return &wlMan->TaskMan.Thread;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WL_Terminate
// Description: WLのリソースをすべて開放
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
void WL_Terminate( void )
{
    OSThread*   pThread;

    // WLスレッドが動作していることを確認
    pThread = WL_GetThreadStruct();
    if( TRUE == OS_IsThreadTerminated( pThread ) )
    {
		DbgPrint("Not active WL Thread\r\n");
        return;
    }

    // ここでWLスレッドに強制終了を通知。
    // 変数のフラグを立てるなり、強制終了専用メッセージを投げるなりして下さい。
	DbgPrint("AddTask TERMINATE_WL_TASK_ID\r\n");
	AddTask( TASK_NORMAL_PRIORITY, TERMINATE_WL_TASK_ID );
	DbgPrint("Exit AddTask TERMINATE_WL_TASK_ID\r\n");

	// WLスレッド終了待ち
    OS_JoinThread( pThread );
    while( OS_IsThreadTerminated( pThread ) == FALSE ) {}

    // WLスレッドが停止後、後処理がある場合はここに記述して下さい。

    return;
}
