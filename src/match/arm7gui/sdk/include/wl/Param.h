/* nioufw: Marionea 2.60 Param.h; the firmware WL (boot and GUI parts) has no KeyAlarm in WL_MAN
   (ARM7 boot WStart reads WlOperation at 0x638, not 0x664; ARM7 GUI InitializeAlarm creates two alarms): NIOUFW_WL_NO_KEY_ALARM is defined below. */
#define NIOUFW_WL_NO_KEY_ALARM
#include "nioufw_wl.h"
//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library 変数 定義ファイル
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
//  08/27/2002	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__PARAM_H_
#define	__PARAM_H_

//----------------------------------
//  必要なインクルードファイル
//----------------------------------
#include "TaskMan.h"
#include "BufMan.h"

#include "WlNic.h"
#include "MLME.h"
#include "Dot11Frm.h"
#include "WlCmdIf.h"
#include "TxCtrl.h"
#include "RxCtrl.h"
#include "ApList.h"

//--------------------------
//  Wireless Library 変数構造体
//--------------------------
typedef	struct
{
	//----------------------------
	//  システム領域
	//----------------------------
	TASK_MAN		TaskMan;				// タスク管理用変数
	HEAP_MAN		HeapMan;				// ヒープバッファ管理用変数
	AP_LIST			ApList[MAX_APLIST_NUM];	// APリスト
	OSMessageQueue*	pSendMsgQueue;			// 送信メッセージキュー
	OSMessageQueue*	pRecvMsgQueue;			// 受信メッセージキュー
	u32				DmaChannel;				// 使用するDMAチャンネル
	u32				DmaMaxCount;			// DMAブロック最大数
	s32				lockID;                 // 鍵ID変数の定義
	void*			pFlashImg;				// フラッシュイメージメモリへのポインタ
#ifdef	SDK_TEG
	u16				bUnLocked;				// ロック状態変数
	u16				rsv;					// Pad
#endif

	//----------------------------
	//  無線作業領域
	//----------------------------
	CONFIG_PARAM	Config;					// 基本設定パラメータ
	WORK_PARAM		Work;					// 動作パラメータ
	MLME_MAN		MLME;					// MLME管理変数
	CMDIF_MAN		CmdIf;					// コマンドI/F変数
	TX_CTRL			TxCtrl;					// 送信管理変数
	RX_CTRL			RxCtrl;					// 受信管理変数
	CAM_MAN			CamMan;					// CAM管理変数
	WlCounter		Counter;				// カウント変数
	RAND_CTRL		Rand;					// 乱数管理変数
	RF_CONFIG		Rf;						// RF設定パラメータ
	OSAlarm			PeriodicAlarm;			// 周期アラーム用
	OSAlarm			Alarm;					// 一般アラーム用

	//----------------------------
	//  デバッグ用変数
	//----------------------------
	u32				WlDbgLevel;
	u16				WlOperation;			// 動作フラグ
	u16				EnableChannel;			// 利用可能チャンネルマップ

} WL_MAN, *LPWL_MAN;

//---------------------------------------------------
//  Wireless Library 作業領域ポインタ
//---------------------------------------------------
#define	wlMan			((LPWL_MAN)(*(u32*)WL_WORKADRS_BUF_ADRS))
//#define	wlMan			((LPWL_MAN)(WL_WORKING_MEM_ADRS))

#endif	// __PARAM_H_

