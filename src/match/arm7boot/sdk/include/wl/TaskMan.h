//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Task Managemnt definitions file.
//   _____________________________________________________________________
//  |                                                                     |
//  |  Copyright (C) 2001 Mitsumi electric co,. ltd. All Rights Reserved. |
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
//  06/30/2003  Seyama   Procedure created
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__TASKMAN_H_
#define	__TASKMAN_H_

//-------------------------------------------------
//  Need include file
//-------------------------------------------------

//-------------------------------------------------
//  Definition of TASK ID and TASK PRIORITY
//-------------------------------------------------
#define	MLME_SCAN_TASK_ID			0		// MLME-Scan Task
#define	MLME_JOIN_TASK_ID			1		// MLME-Join Task
#define	MLME_AUTH_TASK_ID			2		// MLME-Authentication Task
#define	MLME_ASS_TASK_ID			3		// MLME-Associate Task
#define	MLME_REASS_TASK_ID			4		// MLME-ReAssociate Task
#define	MLME_MEASCHAN_TASK_ID		5		// MLME-MeasureChannel Task
#define	RXDATA_TASK_ID				6		// Rx Data Frame Task
#define	RXMANCTRL_TASK_ID			7		// Rx Management/Contorl Frame Task
#define	INTR_TXBEACON_TASK_ID		8		// WlIntrTxBeacon Task
#define	DEFRAG_TASK_ID				9		// Defragment Task
#define	CAM_TIMER_TASK_ID			10		// CAM Timer Task
#define	REQUEST_CMD_TASK_ID			11		// Request Command Task
#define	LOWEST_IDLE_TASK_ID			12		// Wait Message Task
#define	MLME_BEACON_LOST_TASK_ID	13		// MLME-BeaconLost.indicate Task
#define	INTR_TXEND_TASK_ID			14		// WlIntrTxEnd Task
#define	INTR_RXEND_TASK_ID			15		// WlIntrRxEnd Task
#define	INTR_MPEND_TASK_ID			16		// WlIntrMpEnd Task
#define	DEFRAG_TIMER_TASK_ID		17		// DefragTimer Task
#define	UPDATE_APLIST_TASK_ID		18		// UpdateApList Task
#define	SEND_MSG_TASK_ID			19		// SendMessageToWm Task
#define	PARENT_TBTT_TXQ_TASK_ID		20		// SetParentTbttTxq Task
#define	SEND_FATALERR_MSG_TASK_ID	21		// SendFatalErrMsg Task
#define	TERMINATE_WL_TASK_ID		22		// TermianteWl Task
#define	RELEASE_WL_TASK_ID			23		// ReleaseWl Task

//#define	TASK_NUM					8		// Last TaskID + 1
#define	TASK_NUM					24		// reserved

//-------------------------------------------------
//  Definition of Priority
//-------------------------------------------------
#define	TASK_CRITICAL_PRIORITY	0
#define	TASK_HIGH_PRIORITY		1
#define	TASK_NORMAL_PRIORITY	2
#define	TASK_LOW_PRIORITY		3
#define	TASK_MAX_PRIORITY		4

//-------------------------------------------------
//  Definition of Task Management Table
//-------------------------------------------------
//-------------------------
//  タスク関数テーブル
//-------------------------
typedef	struct
{
	u16		NextId;
	u16		Flag;
	void	(*pTaskFunc)(void);
} TASK_TBL, *LPTASK_TBL;	// 8バイト

//-------------------------
//  タスク管理構造体
//-------------------------
typedef	struct
{
	// 2*4+2*4+1+1+2=20
	u16			EnQ[TASK_MAX_PRIORITY];
	u16			DeQ[TASK_MAX_PRIORITY];

	vu16		NextPri;
	u16			TaskPri;
	u16			CurrTaskID;
	u16			pad;

	OSThread	Thread;

	// 8*TASK_NUM
	TASK_TBL	TaskTbl[TASK_NUM];

} TASK_MAN, *LPTASK_MAN;

//-------------------------------------------------
//  Global functions
//-------------------------------------------------
void InitializeTask(void);
void AddTask( s32 nPriority, u32 nTaskID);
u32	 DeleteTask(u32 nPriority);

void MainTaskRoutine(void* arg);
void DispTaskQueueList(void);
#if	(DEBUG)
void ExecOneTask(void);
#endif

//-------------------------------------------------
//  Labels
//-------------------------------------------------
#define	TASK_FREE		0x0000
#define	TASK_RESERVED	0x0001
#define	TASK_LAST		0xFFFF

//-------------------------------------------------
//  Global variables
//-------------------------------------------------


//****************************************************************
//                           __TASKMAN_C_
//****************************************************************
#ifdef	__TASKMAN_C_

//-------------------------------------------------
//  Local functions
//-------------------------------------------------
void LowestIdleTask(void);
void ExecuteMessage(OSMessage* pMsg);

#endif	// __TASKMAN_C_
#endif	// __TASKMAN_H_
