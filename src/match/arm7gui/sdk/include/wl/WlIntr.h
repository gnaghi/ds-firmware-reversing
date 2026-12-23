//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library 割り込み 定義ファイル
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
//  09/16/2003	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__WLINTR_H_
#define	__WLINTR_H_

//-------------------------------------------------
//  Need Include files
//-------------------------------------------------

//-----------------------------------------------
// 初期化関数
//-----------------------------------------------
void InitializeIntr(void);
void ReleaseIntr(void);

//-----------------------------------------------
// 無線割り込みハンドラ
//-----------------------------------------------
void WlIntr(void);

//-------------------------------------------------
//  
//-------------------------------------------------
void* AdjustRingPointer(void* p);

//-------------------------------------------------
//  グローバル定数
//-------------------------------------------------

//****************************************************************
//                           __WLINTR_C_
//****************************************************************
#ifdef	__WLINTR_C_

static void WlIntrPreTbtt(void);
static void WlIntrTbtt(void);
static void WlIntrActEnd(void);
static void WlIntrRfWakeup(void);
static void WlIntrCntOvf(void);
static void WlIntrTxErr(void);
static void WlIntrRxCntup(void);
static void WlIntrTxEnd(void);
static void WlIntrRxEnd(void);
static void WlIntrMpEnd(u32 bMacBugPatch);
static void WlIntrStartTx(void);
static void WlIntrStartRx(void);

void UpdateRxBufBnry(u32 bnry, u32 length);
static void SetParentTbttTxq(void);

void MacBugTxMp(void*);

#define	WAIT_RX_ADRS2	16*4
#define	WAIT_RX_BITMAP	28*4

static void MultiPollRevicedClearSeq(void);
static u32 CheckKeyTxEnd(void);
static u32 CheckKeyTxEndMain(LPTXQ pTxq);

#endif	// __WLINTR_C_
#endif	// __WLINTR_H_

