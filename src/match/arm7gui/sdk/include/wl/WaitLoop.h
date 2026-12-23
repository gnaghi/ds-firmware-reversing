//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library WaitLoop 定義ファイル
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
//  10/15/2004	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__WAITLOOP_H_
#define	__WAITLOOP_H_

//--------------------------
//  Need include files
//--------------------------

//-----------------------------------------------------------
//  関数のプロトタイプ宣言
//-----------------------------------------------------------
void WaitLoop_Rxpe(void);
void WaitLoop_Waitus( u32 us, void (*TimeoutFunc)(void*) );
void WaitLoop_ClrAid(void);
u32  WaitLoop_BbpAccess(void);
u32  WaitLoop_RfAccess(void);

//****************************************************************
//                           __WAITLOOP_C_
//****************************************************************
#ifdef	__WAITLOOP_C_

//-------------------------------------------------
//  Local Functions
//-------------------------------------------------

#endif	// __WAITLOOP_C_
#endif	// __WAITLOOP_H_

