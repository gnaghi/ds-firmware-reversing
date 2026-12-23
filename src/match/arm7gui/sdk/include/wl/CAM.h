//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: CAM 定義ファイル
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
//  09/09/2002	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__CAM_H_
#define	__CAM_H_

//-------------------------------------------------
//  Need Include files
//-------------------------------------------------
#include "nioufw_wl.h"
#include "TxCtrl.h"
#include "BufMan.h"
#include "WlStaList.h"


//-------------------------------------------------
//  CAM 要素構造体
//-------------------------------------------------
typedef WlStaElement	CAM_ELEMENT;
typedef	WlStaElement*	LPCAM_ELEMENT;

//-------------------------------------------------
//  CAM 管理構造体
//-------------------------------------------------
typedef struct
{
	u16			Count;

	u16			PowerMgtMode;		// 0-Active,1-PowerSave
	u16			PowerState;			// 0-Doze,1-Awake
	u16			NotClass3;			// 1-non-CLASS3-STA
/* nioufw: the firmware WL has no NotSetTIM/dmm (CAM_MAN = 12 bytes) */

	u16			ConnectSta;			// 接続台数
	u16			UseAidMap;			// 使用中AIDマップ
//	LPTXFRM		BcEnP;
//	LPTXFRM		BcDeP;
//	u16			BcCount;

} CAM_MAN, *LPCAM_MAN;

/* nioufw: in the firmware WL, NotSetTIM is a separate global variable, not a CAM_MAN field
   (InitCAM, CAM_InitElement and CAM_SetTIMElementBitmap of the ARM7 GUI match this way). */
extern u16 nioufwNotSetTIM;
#define NIOUFW_NOTSETTIM            nioufwNotSetTIM

//--------------------------------------------------
//  グローバル関数
//--------------------------------------------------
u32  CAM_Search(u16* pMacAdrs);
u32  CAM_SearchAdd(u16* pMacAdrs);

void CAM_AddBcFrame(LPHEAPBUF_MAN pBufMan, void* pBuf);
//void CAM_DelBcFrame(LPTXFRM pFrm);

void CAM_SetStaState(u16 camAdrs, u16 state);
void CAM_SetRSSI(u16 camAdrs, u16 rssi);
void CAM_SetPowerMgtMode(u16 camAdrs, u16 pmtMode);
void CAM_SetDoze(u32 camAdrs);
void CAM_SetAwake(u32 camAdrs);
void CAM_SetCapaInfo(u32 camAdrs, u32 capInfo);
void CAM_SetSupRate(u32 camAdrs,u32 SupRate);
void CAM_SetLastSeqCtrl(u32 camAdrs, u32 seqCtrl);
void CAM_SetAuthSeed(u32 camAdrs, u32 seed);
void CAM_UpdateLifeTime(u32 camAdrs);

u32  CAM_GetStaState(u32 camAdrs);
u32  CAM_IsActive(u32 camAdrs);
u32  CAM_GetPowerMgtMode(u32 camAdrs);
u16* CAM_GetMacAdrs(u32 camAdrs);
u32  CAM_GetAuthSeed(u32 camAdrs);
u32  CAM_GetLastSeqCtrl(u32 camAdrs);
u32  CAM_GetTxRate(u32 camAdrs);
u32  CAM_GetAID(u32 camAdrs);
u32  CAM_GetFrameCount(u32 camAdrs);

void CAM_IncFrameCount(LPTXFRM pFrm);
void CAM_DecFrameCount(LPTXFRM pFrm);

void CAM_SetTIMElementBitmap(u32 camAdrs);
void CAM_ClrTIMElementBitmap(u32 camAdrs);

u32  CAM_AllocateAID(u16 camAdrs);
void CAM_ReleaseAID(u16 camAdrs);

void CAM_Delete(u16 camAdrs);
void InitializeCAM(void);
void InitCAM(void);
void CAM_TimerTask(void);
void CAM_Disp(void);

//--------------------------------------------------
//  グローバル マクロ
//--------------------------------------------------
//#define	CAM_SetStaState(_cam_,_state_)		wlMan->pCAM[_cam_].State = _state_
#if	(DEBUG)
#define	CAM_CheckCAM(_cam_)					{ if( _cam_ >= wlMan->Config.CamMaxStaNum ) { DbgPrint("Cam Overflow %s (%u)\r\n",__func__,_cam_); } }
#else
#define	CAM_CheckCAM(_cam_)
#endif
//#define	CAM_SetPowerMgtMode(_cam_,_mgt_)	{ CAM_CheckCAM(_cam_); wlMan->CamMan.PowerMgtMode = (wlMan->CamMan.PowerMgtMode & ~(1<<_cam_)) | (_mgt_<<_cam_); }


#define	CAM_InitAllPowerState()				{ wlMan->CamMan.PowerState = (~wlMan->CamMan.PowerMgtMode) | wlMan->CamMan.NotClass3; }

#define	CAM_NOT_FOUND	255

//****************************************************************
//                           __CAM_C_
//****************************************************************
#ifdef	__CAM_C_

//--------------------------------------------------
//  ローカル関数
//--------------------------------------------------
static void CAM_InitElement(u32 camAdrs, u16* pMacAdrs);
WlStaElement* CAM_GetTbl(u32 camAdrs);

//--------------------------------------------------
//  ローカルラベル
//--------------------------------------------------
#define	CAM_FREE			0x00
#define	B_CAM_ACTIVE		0x01
#define	MAX_RATE_COUNTER	0xFF
//#define	MAX_STA_LIFETIME	3600
#define	MAX_STA_LIFETIME	0xFFFF	// 無限設定

//--------------------------------------------------
//  マクロ
//--------------------------------------------------

#endif	// __CAM_C_
#endif	// __CAM_H_

