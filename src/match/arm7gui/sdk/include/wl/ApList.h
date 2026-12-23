//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library AP List 定義ファイル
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
//  09/18/2003	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__APLIST_H_
#define	__APLIST_H_

//--------------------------
//  Need include files
//--------------------------
#include "Dot11Frm.h"
#include "WlStaList.h"

//-----------------------------------------------------------
//  AP LIST 構造体
//-----------------------------------------------------------
typedef	WlApElement		AP_LIST;
typedef	WlApElement*	LPAP_LIST;

//-----------------------------------------------------------
//  関数のプロトタイプ宣言
//-----------------------------------------------------------
void InitApList(void);
void UpdateApList( u16 channel, LPBEACON_FRAME pFrm, LPSSID_ELEMENT pSSID );
void UpdateApListTask(void);

//****************************************************************
//                           __APLIST_C_
//****************************************************************
#ifdef	__APLIST_C_

//-------------------------------------------------
//  Local Functions
//-------------------------------------------------

#endif	// __APLIST_C_
#endif	// __APLIST_H_

