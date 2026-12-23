//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library MAコマンド 定義ファイル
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
//  09/03/2003	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__MA_H_
#define	__MA_H_

//--------------------------
//  Need include files
//--------------------------

//-----------------------------------------------------------
//  MA コマンド関数のプロトタイプ宣言
//-----------------------------------------------------------
u16 MA_DataReqCmd    (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 MA_KeyDataReqCmd (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 MA_MpReqCmd      (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 MA_TestDataReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 MA_ClrDataReqCmd (WlCmdReq* pReqt, WlCmdCfm* pCfmt);

//-----------------------------------------------------------
//  MA-Confirm 発行関数のプロトタイプ宣言
//-----------------------------------------------------------
void IssueMaDataConfirm( LPHEAPBUF_MAN pBufMan, void* pBuf );

//-----------------------------------------------------------
//  MA タスク関数のプロトタイプ宣言
//-----------------------------------------------------------

//-------------------------------------------------
//  マクロ
//-------------------------------------------------

//****************************************************************
//                           __MA_C_
//****************************************************************
#ifdef	__MA_C_

#define	TXOP_NULL_2M_S	(TIME_PREAMBLE_SHORT + 28*TIME_BYTE_2M)
//#define	TXOP_NULL_1M_S	(TIME_PREAMBLE_SHORT + 28*TIME_BYTE_1M)
#define	TXOP_NULL_2M_L	(TIME_PREAMBLE_LONG  + 28*TIME_BYTE_2M)
#define	TXOP_NULL_1M_L	(TIME_PREAMBLE_LONG  + 28*TIME_BYTE_1M)

#define	MPACK_2M_S		(TIME_SIFS + TIME_PREAMBLE_SHORT + 32*TIME_BYTE_2M)
//#define	MPACK_1M_S		(TIME_SIFS + TIME_PREAMBLE_SHORT + 32*TIME_BYTE_1M)
#define	MPACK_2M_L		(TIME_SIFS + TIME_PREAMBLE_LONG  + 32*TIME_BYTE_2M)
#define	MPACK_1M_L		(TIME_SIFS + TIME_PREAMBLE_LONG  + 32*TIME_BYTE_1M)

#define	TIME_MAX_MP_BACKOFF		(TIME_DIFS + 620)
#define	TIME_DELT_MP			(50)

#define	DELT_TXOP		2


static void MpTmpttZero(void* arg);

#endif	// __MA_C_
#endif	// __MA_H_

