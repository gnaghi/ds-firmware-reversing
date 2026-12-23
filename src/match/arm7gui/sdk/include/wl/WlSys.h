//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library システム 定義ファイル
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
//  08/28/2003	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__WLSYS_H_
#define	__WLSYS_H_

//-------------------------------------------------
//  Need Include files
//-------------------------------------------------
#include "platform.h"
#include <nitro_sp.h>

#undef NULL
#define NULL 0

#ifdef	__INSYSROM__
#undef	DEBUG
#define	DEBUG	DEBUG_WL
#endif

#include "global.h"
#include "revision.h"

#include "Param.h"

//-------------------------------------------------
//  Wireless Library のセクションを定義
//-------------------------------------------------
/*
#ifdef	SDK_ARM7
#ifdef	__INSYSROM__
#pragma define_section wllib "wllib_code" "wllib_data"
#pragma	section wllib begin
#endif
#endif
*/

//-------------------------------------------------
//  グローバル関数
//-------------------------------------------------
void WlessLibReboot(void);

#endif	// __WLSYS_H_
