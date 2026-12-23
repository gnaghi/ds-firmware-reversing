//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library DEVICEコマンド 定義ファイル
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
//  09/04/2003	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__DEVCMD_H_
#define	__DEVCMD_H_

//--------------------------
//  Need include files
//--------------------------

//-----------------------------------------------------------
//  DEVICE コマンド関数のプロトタイプ宣言
//-----------------------------------------------------------
//u16 DEV_IfcReqCmd         (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 DEV_ShutdownReqCmd    (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 DEV_IdleReqCmd        (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 DEV_Class1ReqCmd      (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 DEV_RebootReqCmd      (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 DEV_ClearWlInfoReqCmd (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 DEV_GetVerInfoReqCmd  (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 DEV_GetWlInfoReqCmd   (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 DEV_GetStateReqCmd    (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 DEV_TestSignalReqCmd  (WlCmdReq* pReqt, WlCmdCfm* pCfmt);

//****************************************************************
//                           __DEVCMD_C_
//****************************************************************
#ifdef	__DEVCMD_C_

//-----------------------------------------------------------
//  DEVICE Local関数のプロトタイプ宣言
//-----------------------------------------------------------
static void TestSignalRestart(void* arg);
static void CarrierSuppresionSignal(WlDevTestSignalReq* pReq);
void IntrCarrierSuppresionSignal(void);

#endif	// __DEVCMD_C_
#endif	// __DEVCMD_H_

