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
//  04/02/2004	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__WLINTRTASK_H_
#define	__WLINTRTASK_H_

//-------------------------------------------------
//  Need Include files
//-------------------------------------------------

//-----------------------------------------------
// 初期化関数
//-----------------------------------------------

//-----------------------------------------------
// タスク関数
//-----------------------------------------------
void WlIntrTxBeaconTask(void);
void WlIntrTxEndTask(void);
void WlIntrRxEndTask(void);
void WlIntrMpEndTask(void);
void SetParentTbttTxqTask(void);

//-------------------------------------------------
//  マクロ
//-------------------------------------------------

//-------------------------------------------------
//  グローバル定数
//-------------------------------------------------

//****************************************************************
//                           __WLINTRTASK_C_
//****************************************************************
#ifdef	__WLINTRTASK_C_

//-----------------------------------------------
// ローカル関数
//-----------------------------------------------
static LPRXFRM TakeoutRxFrame(LPRXFRM_MAC pMFrm, u32 length);

#endif	// __WLINTRTASK_C_
#endif	// __WLINTRTASK_H_

