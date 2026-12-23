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
#ifndef	__APPTASK_H_
#define	__APPTASK_H_

//-------------------------------------------------
//  Need include file
//-------------------------------------------------

//-------------------------------------------------
//  Definition of TASK ID and TASK PRIORITY
//-------------------------------------------------
#ifdef	SDK_ARM9
 #define SCMD_TASK_ID						0	// シリアルコマンド
 #define LCD9_TASK_ID						1	// 画面表示
 #define ARM9IO_TASK_ID						2	// ARM9 IO I/F Task
 #define ETHER_RX_TASK_ID					3	//
 #define IP_TX_TASK_ID						4	//
 #define EXEC_HIF_CMD_TASK_ID				5
 #define PING_REQ_TASK_ID					6
 #define NET_TIMER_TASK_ID					7
 #define MENU_MPC_DISP_TASK					8
 #define MENU_MPP_DISP_TASK					9
 #define OS_PRINTF_TASK_ID					10
 #define MENU_DISP_TIME_TASK_ID				11
 #define SUBLCD_TP_TASK_ID					12
 #define KEYPAD_TASK_ID						13
 #define SERLCD_TASK_ID						14
 #define	APP_TASK_NUM					15	// Last TaskID + 1
#else
 #define SCMD_TASK_ID						0	// シリアルコマンド
 #define DummyARM9IO_TASK_ID				1	// ダミーARM9 IO I/F Task
 #define HOSTIF_TASK_ID						2	// ARM7 HOST I/F Task
 #define CDMPRCES_TASK_ID					3	// Command Processor Task
 #define CMDP_WMANAGER_TASK_ID				4	// Wireless Manager Task
 #define WM_PARENT_MAIN_TASK_ID				5	// 親機モード Main Task for WmParent.c
 #define WM_CHILD_MAIN_TASK_ID				6	// 子機モード Main Task for WmChild.c
 #define WM_HOTSPOT_MAIN_TASK_ID			7	// ホットスポット用 Main Task for WmHotspot.c 
 #define WM_INSPECT_MAIN_TASK_ID			8	// WL検証用 Main Task for WmInspect.c
 #define WM_TST_MAIN_TASK_ID				9	// WMテストモード Main Task for WmParent.c
 #define WM_TST_MLME_INDICATE_TASK_ID		10	// WMテストモード MLME-Indicate Task for WmParent .c
 #define WM_TST_MA_INDICATE_TASK_ID			11	// WMテストモード MA-Indicate Task for WmParent.c
 #define TX_TSET_TASK_ID					12	// TxTest送信処理
 #define TX_TSET_RXEND_TASK_ID				13	// TxTest受信処理
 #define WM_TST_MORE_RECV_MSG_TASK_ID		14	// WmTstReceiveMessage時バッファが確保出来ない時呼ばれるタスク
 #define SET_NOISE_TASK_ID					15	// Noise

 #define MAC_TEST_TASK_ID					16	// MACテスト
 #define MAC_TEST_WAIT_TASK_ID				17	// MACテストWait

 #define WL_TEST_TASK_ID					16	// WLテスト
 #define WL_TEST_WAIT_TASK_ID				17	// WLテスト
 
 #define	TP_TASK_ID						19	// TouchPanel タスク

 #define APP_TASK_NUM						20// Last TaskID + 1
#endif


//-------------------------------------------------
//  Definition of Priority
//-------------------------------------------------
#define	APP_TASK_CRITICAL_PRIORITY	0
#define	APP_TASK_HIGH_PRIORITY		1
#define	APP_TASK_NORMAL_PRIORITY	2
#define	APP_TASK_LOW_PRIORITY		3
#define	APP_TASK_MAX_PRIORITY		4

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
} APP_TASK_TBL, *LPAPP_TASK_TBL;	// 8バイト

//-------------------------
//  タスク管理構造体
//-------------------------
typedef	struct
{
	// 2*4+2*4+1+1+2=20
	u16			EnQ[APP_TASK_MAX_PRIORITY];
	u16			DeQ[APP_TASK_MAX_PRIORITY];

	vu16		NextPri;
	u16			TaskPri;
	u16			CurrTaskID;
	u16			pad;

	#ifdef	SDK_ARM7
	void		(*pRecvMsgFunc)(WlCmdReq*);
	#endif

} APP_TASK_MAN, *LPAPP_TASK_MAN;

//-------------------------------------------------
//  Global functions
//-------------------------------------------------
void App_InitializeTask(void);

void App_AddTask( s32 nPriority, u32 nTaskID );

void App_MainTaskRoutine(void);
void App_DispTaskQueueList(void);
void App_ExecOneTask(void);

#ifdef	SDK_ARM7
void App_SetRecvMsgFunction( void (*pFunc)(WlCmdReq*) );
#endif

//-------------------------------------------------
//  Global variables
//-------------------------------------------------


//****************************************************************
//                           __APPTASK_C_
//****************************************************************
#ifdef	__APPTASK_C_

//-------------------------------------------------
//  Local functions
//-------------------------------------------------
u32	 App_DeleteTask(u32 nPriority);
#ifdef	SDK_ARM7
void App_ExecuteMessage(OSMessage* pMsg);
#endif

//-------------------------------------------------
//  Labels
//-------------------------------------------------
#define	TASK_FREE		0x0000
#define	TASK_RESERVED	0x0001
#define	TASK_LAST		0xFFFF

#endif	// __TASKMAN_C_
#endif	// __TASKMAN_H_
