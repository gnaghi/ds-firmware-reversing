//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Task Management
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
//  06/30/2003  Seyama   Procedure created
//  08/28/2003  Seyama   管理変数参照方法変更
//                       関数テーブル初期化
//                       RegistTaskTable関数追加
//  09/04/2003  Seyama   MLMEタスクの追加
//  03/01/2003  Seyama   アプリタスクの削除
//======================== END OF FILE DESCRIPTION =============================
#define	__TASKMAN_C_
#define	__INSYSROM__

#include "WlSys.h"
#include "WlLib.h"

#include "TaskMan.h"
#include "Param.h"
#include "TxCtrl.h"
#include "RxCtrl.h"
#include "CAM.h"
#include "WlCmdIf.h"
#include "WlIntrTask.h"

#include "MAC.h"

#if	(DEBUG)
#include "DbgChar.h"
#endif

//-------------------------------------------------
//  Edit Task Function
//-------------------------------------------------
static void	(*const pTaskFunc[])(void) = 
{								// Task ID
	MLME_ScanTask,				// 0
	MLME_JoinTask,				// 1
	MLME_AuthTask,				// 2
	MLME_AssTask,				// 3
	MLME_ReAssTask,				// 4
	MLME_MeasChannelTask,		// 5
	RxDataFrameTask,			// 6
	RxManCtrlTask,				// 7
	WlIntrTxBeaconTask,			// 8
	DefragTask,					// 9
	CAM_TimerTask,				// 10
	RequestCmdTask,				// 11
	LowestIdleTask,				// 12
	MLME_BeaconLostTask,		// 13
	WlIntrTxEndTask,			// 14
	WlIntrRxEndTask,			// 15
	WlIntrMpEndTask,			// 16
	DefragTimerTask,			// 17
	UpdateApListTask,			// 18
	SendMessageToWmTask,		// 19
	SetParentTbttTxqTask,		// 20
	SendFatalErrMsgTask,		// 21
	TerminateWlTask,			// 22
	ReleaseWlTask,				// 23
};

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitializeTask
// Description: Initialize Task parameters
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 06/30/2003  Seyama   Procedure created
// 08/28/2003  Seyama   管理変数参照方法変更
//                      関数テーブル初期化
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitializeTask(void)
{
	LPTASK_MAN		pTaskMan = &wlMan->TaskMan;
	u32	i;

	DbgPuts("Init Task\r");

	pTaskMan->NextPri = 0;
	pTaskMan->TaskPri = 0;

	for( i = 0 ; i < TASK_MAX_PRIORITY ; i++ )
	{
		pTaskMan->EnQ[i] = pTaskMan->DeQ[i] = TASK_LAST;
	}

	for( i = 0 ; i < sizeof(pTaskFunc)/4 ; i++ )
	{
		pTaskMan->TaskTbl[i].NextId    = TASK_LAST;
		pTaskMan->TaskTbl[i].Flag      = TASK_FREE;
		pTaskMan->TaskTbl[i].pTaskFunc = pTaskFunc[i];
	}

	// IDLEタスクを登録
	AddTask( TASK_LOW_PRIORITY, LOWEST_IDLE_TASK_ID );
}





//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MainTaskRoutine
// Description: Main task routine
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 06/30/2003  Seyama   Procedure created
// 08/28/2003  Seyama   管理変数参照方法変更
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void MainTaskRoutine(void* arg)
{
#pragma	unused(arg)
//	int	nCurrTaskID;
	LPTASK_MAN	pTaskMan = &wlMan->TaskMan;
	u32	x;

	pTaskMan->NextPri    = 0;
	pTaskMan->CurrTaskID = 0;

	DbgPrint("Startup MainTaskRoutine\r\n");

	while(1)
	{
		OSMessage	msg;

		// メッセージはあるか？
		// For Debug
//		DbgSetDDO(DDO_WL_TASK,DDO_WL_TASK_RXMSG);
	//	DbgSetDDO(DDO_HOST_IF,0xD000);		//Debug DDO//
		if( OS_ReceiveMessage( wlMan->pRecvMsgQueue, &msg, OS_MESSAGE_NOBLOCK ) )
		{
			ExecuteMessage(&msg);
		}
//		DbgClrDDO(DDO_WL_TASK,DDO_WL_TASK_RXMSG);
	//	DbgClrDDO(DDO_HOST_IF,0xD000);		//Debug DDO//

		// 割り込み禁止
		//x = OS_DisableInterrupts();
		x = OS_DisableIrqMask(OS_IE_WIRELESS|OS_IE_TIMER1);

		pTaskMan->TaskPri = pTaskMan->NextPri;

		if( pTaskMan->EnQ[pTaskMan->TaskPri] == TASK_LAST )
		{
			++pTaskMan->NextPri;
			#if	(DEBUG)
			if( pTaskMan->NextPri >= TASK_MAX_PRIORITY )
			{
				DbgPrint("Gone Lower Task\r\n");
				pTaskMan->NextPri = TASK_MAX_PRIORITY-1;
			}
			#endif
			OS_EnableIrqMask(x);
			//OS_RestoreInterrupts(x);
		}
		else
		{
			OS_EnableIrqMask(x);
			//OS_RestoreInterrupts(x);

			// Delete Task
			pTaskMan->CurrTaskID = (u16)DeleteTask(pTaskMan->TaskPri);
			
			// ロック処理
			#ifdef	SDK_TEG
			x = OS_DisableIrqMask(OS_IE_WIRELESS);
			wlMan->bUnLocked = FALSE;
			OS_LockCartridge(wlMan->lockID);
			OS_EnableIrqMask(x);
			#endif

			// For Debug
			DbgSetDDO(DDO_WL_TASK,(pTaskMan->CurrTaskID+1));
			//DbgSetDDO(DDO_HOST_IF,0xC000);		//Debug DDO//

			//DbgPutDDO(DDO_HOST_IF,0xC000|pTaskMan->CurrTaskID);		//Debug DDO//

			// Execute Task
			(*pTaskMan->TaskTbl[pTaskMan->CurrTaskID].pTaskFunc)();

			//DbgClrDDO(DDO_HOST_IF,0xC000|pTaskMan->CurrTaskID);		//Debug DDO//
			
			// For Debug
		//	DbgClrDDO(DDO_HOST_IF,0xC000);		//Debug DDO//
			DbgClrDDO(DDO_WL_TASK,(pTaskMan->CurrTaskID+1));

			// ロック解除
			#ifdef	SDK_TEG
			if( wlMan->bUnLocked == FALSE )
			{
				x = OS_DisableIrqMask(OS_IE_WIRELESS);
				OS_UnLockCartridge(wlMan->lockID);
				wlMan->bUnLocked = TRUE;
				OS_EnableIrqMask(x);
			}
			#endif

			pTaskMan->CurrTaskID = TASK_LAST;
		}
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ExecOneTask
// Description: 
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 12/24/2003  Seyama   Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#if	(DEBUG)
void ExecOneTask(void)
{
//	int	nCurrTaskID;
	LPTASK_MAN	pTaskMan = &wlMan->TaskMan;
	BOOL	x;

	x = OS_DisableInterrupts();

	pTaskMan->TaskPri = pTaskMan->NextPri;

	if( pTaskMan->EnQ[pTaskMan->TaskPri] == TASK_LAST )
	{
		if( ++pTaskMan->NextPri >= TASK_MAX_PRIORITY ) pTaskMan->NextPri = TASK_MAX_PRIORITY-1;
		OS_RestoreInterrupts(x);
	}
	else
	{
		OS_RestoreInterrupts(x);

		// Delete Task
		pTaskMan->CurrTaskID = (u16)DeleteTask(pTaskMan->TaskPri);

		// Execute Task
		(*pTaskMan->TaskTbl[pTaskMan->CurrTaskID].pTaskFunc)();

		pTaskMan->CurrTaskID = TASK_LAST;
	}
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: AddTaskAtEnd
// Description: Add Task in queue at End.
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 06/30/2003  Seyama   Procedure created
// 08/28/2003  Seyama   管理変数参照方法変更
// 09/01/2003  Seyama   アプリタスク管理テーブルを参照化
// 03/17/2003  Seyama   IDLEタスクから復帰しない場合があるバグを修正
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void AddTask( s32 nPriority, u32 nTaskID )
{
	LPTASK_MAN	pTaskMan = &wlMan->TaskMan;
	LPTASK_TBL	pTaskTbl;
	u32	x;

	ASSERT( nPriority >= TASK_MAX_PRIORITY ) ;

	// 参照タスクテーブルの設定
	// システムタスク
	pTaskTbl    = pTaskMan->TaskTbl;

	// Disable Interrupt
	x = OS_DisableIrqMask(OS_IE_WIRELESS|OS_IE_TIMER1);
//	x = OS_DisableInterrupts();

	if( pTaskTbl[nTaskID].Flag == TASK_FREE )
	{
		// Set Flag
		pTaskTbl[nTaskID].Flag =  TASK_RESERVED;

		// Set Next TaskID
		pTaskTbl[nTaskID].NextId = TASK_LAST;

		// Set Last Queue
		if( pTaskMan->DeQ[nPriority] == TASK_LAST )
		{
			pTaskMan->EnQ[nPriority] = (u16)nTaskID;
		}
		else
		{
			// システムタスク
			pTaskMan->TaskTbl[ pTaskMan->DeQ[nPriority] ].NextId = (u16)nTaskID;
		}

		// Set End Queue address
		pTaskMan->DeQ[nPriority] = (u16)nTaskID;

		// Set Next Priority
		if( nPriority < pTaskMan->NextPri ) pTaskMan->NextPri = (u16)nPriority;

	}

	// Enable Interrupt
	OS_EnableIrqMask(x);
//	OS_RestoreInterrupts(x);

	// IDLE状態であればタスクを動作させるためにメッセージを送る
	if( (nPriority != TASK_LOW_PRIORITY) && 
		(pTaskMan->TaskPri == TASK_LOW_PRIORITY) )
		//(pTaskMan->CurrTaskID == LOWEST_IDLE_TASK_ID) )
	{
		OS_SendMessage( wlMan->pRecvMsgQueue, NULL, OS_MESSAGE_NOBLOCK );
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DeleteTask
// Description: Delete Task in queue at Top.
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 06/30/2003  Seyama   Procedure created
// 08/28/2003  Seyama   管理変数参照方法変更
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 DeleteTask(u32 nPriority)
{
	LPTASK_MAN	pTaskMan = &wlMan->TaskMan;
	LPTASK_TBL	pTaskTbl;
	u32		x,nTaskID,nOfstTaskID;

	// Disable Interrupt
	x = OS_DisableIrqMask(OS_IE_WIRELESS|OS_IE_TIMER1);
//	x = OS_DisableInterrupts();

	if( (nTaskID = pTaskMan->EnQ[nPriority]) != TASK_LAST )
	{
		// システムタスク
		pTaskTbl    = pTaskMan->TaskTbl;
		nOfstTaskID = nTaskID;

		// Set Flag
		pTaskTbl[nOfstTaskID].Flag = TASK_FREE;

		// Set Next TaskID
		if( pTaskTbl[nOfstTaskID].NextId == TASK_LAST )
		{
			pTaskMan->EnQ[nPriority] = TASK_LAST;
			pTaskMan->DeQ[nPriority] = TASK_LAST;
		}
		else
		{
			pTaskMan->EnQ[nPriority] = pTaskTbl[nOfstTaskID].NextId;
			pTaskTbl[nOfstTaskID].NextId = TASK_LAST;
		}
	}

	// Enable Interrupt
	OS_EnableIrqMask(x);
//	OS_RestoreInterrupts(x);

	return nTaskID;
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: LowestIdleTask
// Description: メッセージ待ちタスク			(LOWEST_IDLE_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 03/01/2004  Seyama   Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void LowestIdleTask(void)
{
	OSMessage	msg;
	#if	(DEBUG)
//	u32	m1,m2;
	u32	x;
	#endif

	// ロック解除
	#ifdef	SDK_TEG
	{
		BOOL	y = OS_DisableIrqMask(OS_IE_WIRELESS);
		OS_UnLockCartridge(wlMan->lockID);
		wlMan->bUnLocked = TRUE;
		OS_EnableIrqMask(y);
	}
	#endif
/*
	#if	(DEBUG)
	m1 = *(vu32*)0x04000210;
	if( (*(vu32*)0x04000210 & OS_IE_WIRELESS) == 0 )
	{
		DbgPrint("IE-2\r\n");
	}
	#endif
*/
	// 何もすることが無いのでメッセージ待ち
	OS_ReceiveMessage( wlMan->pRecvMsgQueue, &msg, OS_MESSAGE_BLOCK );

	// 割り込みが禁止になってしまう対策(状態の復元)

//	OS_RestoreIrq(x);


	#if	(DEBUG)
	x = OS_DisableInterrupts();
	OS_RestoreInterrupts(x);
	if(x)
	{
//		DbgPrint("disabled intr-2\r\n");
	}
	if( (*(vu16*)0x04000208 & 1) == 0 )
	{
		DbgPrint("disabled IME-2\r\n");
	}

//	m2 = *(vu32*)0x04000210;
//	if( m1 != m2 )
//	{
//		DbgPrint("IMR =%x:%x\r\n",m1,m2);
//	}
	if( (*(vu32*)0x04000210 & OS_IE_WIRELESS) == 0 )
	{
		DbgPrint("disabled IE-2[%x]\r\n",*(vu32*)0x04000210);
		OS_EnableIrqMask(OS_IE_WIRELESS);
	}
	#endif

//DbgSetDDO(DDO_HOST_IF,0xE000);		//Debug DDO//

	// メッセージを処理
	ExecuteMessage(&msg);

	// 自タスクをキューイング
	AddTask( TASK_LOW_PRIORITY, LOWEST_IDLE_TASK_ID );
	
	// 割り込みが禁止になってしまう対策(状態の復元)
	//OS_RestoreIrq(x);
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ExecuteMessage
// Description: メッセージ処理関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 03/01/2004  Seyama   Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void ExecuteMessage(OSMessage* pMsg)
{
	if( *pMsg != NULL )
	{
		WlCmdReq* pReq = (WlCmdReq*)*pMsg;

//		DbgPrint("RcvMsg=%08x\r\n",*pMsg);

		NewHeapBuf( &wlMan->HeapMan.RequestCmd, *pMsg );
		AddTask( TASK_NORMAL_PRIORITY, REQUEST_CMD_TASK_ID );
	}
}

