//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library 診断 定義ファイル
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
//  09/24/2003	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__DIAG_H_
#define	__DIAG_H_

//--------------------------
//  Need include files
//--------------------------

//-----------------------------------------------------------
//  関数のプロトタイプ宣言
//-----------------------------------------------------------
void DiagEEPRom(void);
void DiagMacRegister(void);
void DiagMacMemory(void);
#ifndef	SDK_CPU_COPY_WL
void DiagMacDma(void);
u32  DiagMacDmaMain(u32 BufAdrs, u32 BufLength);
#endif
void DiagBaseBand(void);
void DiagBaseBand2(void);
void DiagRF(void);


//****************************************************************
//                           __DIAG_C_
//****************************************************************
#ifdef	__DIAG_C_

//-----------------------------------------------------------
//  ラベル
//-----------------------------------------------------------
#define	MAX_DIAG_ERR	32

//-------------------------------------------------
//  Local Functions
//-------------------------------------------------
void Diag_DmaClear(u16 data);

//-------------------------------------------------
//  構造体定義
//-------------------------------------------------
// Test Register Type
typedef	struct
{
	u16	adrs;	// MAC Register address(offset)
	u16	mask;	// Read/Writable bits
} TEST_REGS;


#endif	// __DIAG_C_
#endif	// __DIAG_H_

