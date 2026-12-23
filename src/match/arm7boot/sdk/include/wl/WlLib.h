//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library 定義ファイル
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
//  08/27/2003	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__WLLIB_H_
#define	__WLLIB_H_

//-------------------------------------------------
//  Need Include files
//-------------------------------------------------
#include "WlBuf.h"
#include "WlFrame.h"
#include "WlCmd.h"
#include "WlCmdLabel.h"
#include "WlStaList.h"
#include "WlParam.h"

//-------------------------------------------------
//  Wireless Library 初期化関数
//-------------------------------------------------
// WL初期化関数の引数構造体
typedef	struct
{
	u32					workingMemAdrs;
	void*				stack;
	u32					stacksize;
	u32					priority;
	OSMessageQueue*		sendMsgQueuep;
	OSMessageQueue*		recvMsgQueuep;
	u32					dmaChannel;
	u32					dmaMaxSize;
	u32					heapType;
	union
	{
		struct
		{
			OSArenaId		id;
			OSHeapHandle	heapHandle;
		} os;
		struct
		{
			u32	(*alloc)(u32 size);
			u32	(*free)(void* p);
		} ext;
	} heapFunc;

	void*				camAdrs;
	u32					camSize;
} WlInit;

//-------------------------------------------------
//  WL関数
//-------------------------------------------------
u32       WL_InitDriver(WlInit* init);	// ドライバの初期化
OSThread* WL_GetThreadStruct(void);		// WLスレッド構造体へのポインタ取得
void	  WL_Terminate(void);			// ドライバの開放

//-------------------------------------------------
//  MACメモリ
//-------------------------------------------------
#define	HW_WIRELESS_INTF0		0x04800000
#define	HW_WIRELESS_INTF1		0x04808000
#ifndef	MAC_REG_BASE
#define	MAC_REG_BASE			(HW_WIRELESS_INTF1)
#endif

//-------------------------------------------------
//  Wireless Library 予約メモリ
//-------------------------------------------------
#define	WL_WORKADRS_BUF_ADRS	(HW_PRV_WRAM_SYSRV + 0x34)
#define	WL_VTSF_ADRS			(HW_PRV_WRAM_SYSRV + 0x30)

//-------------------------------------------------
//  V-TSF
//-------------------------------------------------
#define	V_TSF					(WL_VTSF_ADRS)
#define	V_TSF_L					(WL_VTSF_ADRS)
#define	V_TSF_H					(WL_VTSF_ADRS+1)


#endif	// __WLLIB_H_
