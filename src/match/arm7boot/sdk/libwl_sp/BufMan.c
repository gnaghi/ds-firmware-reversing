//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Buffer Manager funcitons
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
//  06/30/2003	Seyama   first
//  08/22/2003  Seyama   関数GetHeapBufNextAdrs,GetHeapBufPrevAdrs追加
//  08/28/2003  Seyama   CopyDmaBuf関数削除
//                       CalcHeapBufAdrs関数のマクロ化
//  09/10/2003  Seyama   すべてのバッファを開放する関数追加
//  09/30/2003  Seyama   HeapBuf表示関数をScmd.cへ移動
//  10/23/2003  Seyama   デバッグ情報強化
//  03/01/2004	Seyama   外部Heap関数を使用するように修正
//
//======================== END OF FILE DESCRIPTION =============================
#define	__BUFMAN_C_
#define	__INSYSROM__

#include "WlSys.h"

#include "WlLib.h"
#include "BufMan.h"
#include "TaskMan.h"
#include "Param.h"

#if	(DEBUG)
#include "SCmd.h"
#include "DbgChar.h"
#include "WlLib.h"
#endif

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                   Heap Buffer Controller Functions
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: AllocateHeapBuf
// Description: Allocate from heap buffer
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 06/30/2003	Seyama   first
// 10/16/2003   Seyama   Length=0時はAllocateしない
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#if	(DEBUG)
void* DbgAllocateHeapBuf( LPHEAPBUF_MAN pBufMan, u32 Length, char* pMsg, u32 line )
#else
void* AllocateHeapBuf( LPHEAPBUF_MAN pBufMan, u32 Length )
#endif
{
	u32		AllocPages;
	LPHEAPBUF_HEADER	pAllocBuf;
	LPHEAP_MAN			pHeapMan = &wlMan->HeapMan;

	#if	(DEBUG)
	if( OS_GetProcMode() != OS_PROCMODE_SYS )
	{
		DbgPrint("AllocateHeapBuf called in !SYS mode. %u in %s\r\n", line, pMsg );
	}
	#endif

	// Length check
	if( Length == 0 ) return (void*)HEAPBUF_NOT_ENOUGH_MEMORY;

	// Calcurate allocation page size
	AllocPages  = Length + sizeof(HEAPBUF_HEADER);

	// メモリ確保
	switch( pHeapMan->HeapInfo.heapType )
	{
	case	WL_HEAP_OS:
		#if	(DEBUG)
		if( OS_CheckHeap(pHeapMan->HeapInfo.func.os.id, pHeapMan->HeapInfo.func.os.heapHandle) == -1 )
		{
			void chkHeap( OSArenaId id, OSHeapHandle heap );
		//	DbgPutDDO(DDO_HOST_IF,DDO_ALLOERR);
			DbgPrint("Alloc-0:HeapError1 from line %u in %s\r\n", line, pMsg);
		//	DbgPutDDO(DDO_HOST_IF,0x0000);	
			chkHeap(pHeapMan->HeapInfo.func.os.id, pHeapMan->HeapInfo.func.os.heapHandle);
		}
		#endif
		pAllocBuf = (LPHEAPBUF_HEADER)OS_AllocFromHeap( pHeapMan->HeapInfo.func.os.id, pHeapMan->HeapInfo.func.os.heapHandle, AllocPages );
		#if	(DEBUG)
		if( OS_CheckHeap(pHeapMan->HeapInfo.func.os.id, pHeapMan->HeapInfo.func.os.heapHandle) == -1 )
		{
			void chkHeap( OSArenaId id, OSHeapHandle heap );
	//		DbgPutDDO(DDO_HOST_IF,DDO_ALLOERR);
			DbgPrint("Alloc-0:HeapError2 from line %u in %s\r\n", line, pMsg);
	//		DbgPutDDO(DDO_HOST_IF,0x0000);	
			chkHeap(pHeapMan->HeapInfo.func.os.id, pHeapMan->HeapInfo.func.os.heapHandle);
		}
		#endif
//		DbgPrint("[Alloc:%08x(%u)]\r\n",(u32)pAllocBuf,AllocPages);
		break;

	case	WL_HEAP_EXT:
		pAllocBuf = (LPHEAPBUF_HEADER)(*pHeapMan->HeapInfo.func.ext.alloc)(AllocPages);
		break;
	}

	// 確保OK？
	if( pAllocBuf != NULL )
	{
		// フラグ設定
		pAllocBuf->BufID   = HEAPBUF_ID;
		pAllocBuf->Flag    = HEAPBUF_NOUSE;

		// バッファーのリンク
		#if	(DEBUG)
		DbgAddHeapBuf( pBufMan, pAllocBuf, pMsg, line );
		#else
		AddHeapBuf( pBufMan, pAllocBuf );
		#endif

		return (void*)pAllocBuf;
	}

	// 確保NG
	return NULL;
}		

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ReleaseHeapBuf
// Description: Release Heap Buffer.
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 06/30/2003	Seyama   first
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#if	(DEBUG)
u32 DbgReleaseHeapBuf( LPHEAPBUF_MAN pBufMan, void* pBuf, char* pMsg, u32 line )
#else
u32 ReleaseHeapBuf( LPHEAPBUF_MAN pBufMan, void* pBuf )
#endif
{
	LPHEAPBUF_HEADER	pBufHeader = (LPHEAPBUF_HEADER)pBuf;
	LPHEAP_MAN			pHeapMan = &wlMan->HeapMan;
	u32					sts;

	#if	(DEBUG)
	if( OS_GetProcMode() != OS_PROCMODE_SYS )
	{
		DbgPrint("ReleaseHeapBuf called in !SYS mode. %u in %s\r\n", line, pMsg );
	}
	#endif

	// Check Pointer
	CheckHeapBufID(pBufHeader,pMsg,line);

	// Delete Heap buffer.
	sts = DeleteHeapBuf(pBufMan, pBufHeader);
	if(sts) goto release_err;

	// メモリ開放
	switch( pHeapMan->HeapInfo.heapType )
	{
	case	WL_HEAP_OS:
//		DbgPrint("[FreeW:%08x]\r\n",(u32)pBufHeader);
		#if	(DEBUG)
		if( OS_CheckHeap(pHeapMan->HeapInfo.func.os.id, pHeapMan->HeapInfo.func.os.heapHandle) == -1 )
		{
			void chkHeap( OSArenaId id, OSHeapHandle heap );
		//	DbgPutDDO(DDO_HOST_IF,DDO_ALLOERR);
			DbgPrint("Rel-0:HeapError\r\n");
		//	DbgPutDDO(DDO_HOST_IF,0x0000);	
			chkHeap(pHeapMan->HeapInfo.func.os.id, pHeapMan->HeapInfo.func.os.heapHandle);
		}
		#endif
		OS_FreeToHeap( pHeapMan->HeapInfo.func.os.id, pHeapMan->HeapInfo.func.os.heapHandle, pBufHeader );
		#if	(DEBUG)
		if( OS_CheckHeap(pHeapMan->HeapInfo.func.os.id, pHeapMan->HeapInfo.func.os.heapHandle) == -1 )
		{
			void chkHeap( OSArenaId id, OSHeapHandle heap );
	//		DbgPutDDO(DDO_HOST_IF,DDO_ALLOERR);
			DbgPrint("Rel-1:HeapError\r\n");
	//		DbgPutDDO(DDO_HOST_IF,0x0000);	
			chkHeap(pHeapMan->HeapInfo.func.os.id, pHeapMan->HeapInfo.func.os.heapHandle);
		}
		#endif
		break;

	case	WL_HEAP_EXT:
		(*pHeapMan->HeapInfo.func.ext.free)(pBufHeader);
		break;
	}

release_err:

	return sts;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MoveHeapBuf
// Description: Move Heap Buffer.
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 06/30/2003	Seyama   first
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#if	(DEBUG)
u32 DbgMoveHeapBuf( LPHEAPBUF_MAN pFromMan, LPHEAPBUF_MAN pToMan, void* pBuf, char* pMsg, u32 line )
#else
u32 MoveHeapBuf( LPHEAPBUF_MAN pFromMan, LPHEAPBUF_MAN pToMan, void* pBuf )
#endif
{
	LPHEAPBUF_HEADER pBufHeader = (LPHEAPBUF_HEADER)pBuf;
	u32		sts;
	u32		x;

	#if (DEBUG)
	if( wlMan->HeapMan.HeapInfo.heapType == WL_HEAP_OS )
	{
		if( OS_CheckHeap(wlMan->HeapMan.HeapInfo.func.os.id, wlMan->HeapMan.HeapInfo.func.os.heapHandle) == -1 )
		{
			DbgPrint("move:HeapError[line %u in %s]\r\n",line,pMsg);
		}
	}
	#endif

	// Check Pointer
	CheckHeapBufID(pBufHeader,pMsg,line);

	// Disable Interrupt if this function called from interrupt routine.
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	sts = DeleteHeapBuf( pFromMan, pBufHeader );
	if(sts) goto move_err;
	sts = AddHeapBuf( pToMan, pBufHeader );

move_err:
	// Enable Interrupt
//	OS_RestoreInterrupts(x);
	OS_EnableIrqMask(x);

	return sts;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: NewHeapBuf
// Description: New Heap buffer block
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 03/10/2004	Seyama   first
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 NewHeapBuf( LPHEAPBUF_MAN pBufMan, void* pBuf )
{
	LPHEAPBUF_HEADER	pBufHeader = (LPHEAPBUF_HEADER)pBuf;
	LPHEAPBUF_HEADER	pTailBuf;
	u32 x;

	// Disable interrupt
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	if( pBufMan->Count == 0 )
	{
		pBufHeader->Prev = PREV_NONE;
		pBufMan->Head    = pBufHeader;
	}
	else
	{
		pTailBuf         = pBufMan->Tail;
		pBufHeader->Prev = (u32)pTailBuf;
		pTailBuf->Next   = (u32)pBufHeader;
	}

	// Set buffer header
	pBufHeader->Next    = NEXT_NONE;
	pBufHeader->Flag    = pBufMan->Flag;
	pBufHeader->BufID   = HEAPBUF_ID;

	// Set buffer manager
	pBufMan->Tail = pBufHeader;
	pBufMan->Count++;

	// Enable Interrupt
//	OS_RestoreInterrupts(x);
	OS_EnableIrqMask(x);

	return HEAPBUF_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: AddHeapBuf
// Description: Add Heap buffer block
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 06/30/2003	Seyama   first
// 09/19/2003   Seyama   Prev、Nextの計算バグを修正
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#if	(DEBUG)
u32 DbgAddHeapBuf( LPHEAPBUF_MAN pBufMan, void* pBuf, char* pMsg, u32 line )
#else
u32 AddHeapBuf( LPHEAPBUF_MAN pBufMan, void* pBuf )
#endif
{
	LPHEAPBUF_HEADER	pBufHeader = (LPHEAPBUF_HEADER)pBuf;
	LPHEAPBUF_HEADER	pTailBuf;
	u32	x;

	// Check Pointer
	CheckHeapBufID(pBufHeader,pMsg,line);

	// Check buffer flags
	if( pBufHeader->Flag != HEAPBUF_NOUSE )
	{
		DbgWlPrint(B_WL_DBG_MSG,"Can't add buffers.(%x)\r\n",wlMan->TaskMan.CurrTaskID);
		DbgPrint("[%08x:%x:%x]",(u32)pBufHeader,pBufMan->Flag,pBufHeader->Flag);
		return HEAPBUF_MISMATCH_FLAG;
	}

	// Disable interrupt
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	if( pBufMan->Count == 0 )
	{
		pBufHeader->Prev = PREV_NONE;
		pBufMan->Head    = pBufHeader;
	}
	else
	{
		pTailBuf         = pBufMan->Tail;
		pBufHeader->Prev = (u32)pTailBuf;
		pTailBuf->Next   = (u32)pBufHeader;
	}

	// Set buffer header
	pBufHeader->Next    = NEXT_NONE;
	pBufHeader->Flag    = pBufMan->Flag;
//	pBufHeader->SubFlag = 0;

	// Set buffer manager
	pBufMan->Tail = pBufHeader;
	pBufMan->Count++;

	// Enable Interrupt
//	OS_RestoreInterrupts(x);
	OS_EnableIrqMask(x);

	return HEAPBUF_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DeleteHeapBuf
// Description: Delete Heap buffer block
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 06/30/2003	Seyama   first
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#if	(DEBUG)
u32 DbgDeleteHeapBuf( LPHEAPBUF_MAN pBufMan, void* pBuf, char* pMsg, u32 line )
#else
u32 DeleteHeapBuf( LPHEAPBUF_MAN pBufMan, void* pBuf )
#endif
{
	LPHEAPBUF_HEADER	pBufHeader = (LPHEAPBUF_HEADER)pBuf;
	u32	x;

	// Check pointer
	CheckHeapBufID(pBufHeader,pMsg,line);

	// Check buffer flag
	if( pBufHeader->Flag != pBufMan->Flag )
	{
		DbgPutDDO(DDO_HOST_IF,0xBBBB);			//Debug DDO//
		DbgPrint("Buffer flag err-1[%04x!=%04x](line %u in %s)\r\n",pBufHeader->Flag,pBufMan->Flag,line,pMsg);
		DbgPutDDO(DDO_HOST_IF,0x0000);			//Debug DDO//
		return HEAPBUF_MISMATCH_FLAG;
	}

	// Disable interrupt
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// Decriment counter
	pBufMan->Count--;

	if( pBufMan->Count == 0 )
	{
		#if(DEBUG)
		if( pBufHeader != pBufMan->Head )
		{
			DbgWlPuts(B_WL_DBG_MSG,("Miss match HeapBuf address when count is 0.\r"));
		}
		#endif
		pBufMan->Head = HEAD_NONE;
		pBufMan->Tail = TAIL_NONE;
	}
	else
	{
		if( pBufHeader == pBufMan->Head )
		{
			pBufMan->Head       = (LPHEAPBUF_HEADER)pBufHeader->Next;
			pBufMan->Head->Prev = PREV_NONE;
		}
		else if( pBufHeader == pBufMan->Tail )
		{
			pBufMan->Tail       = (LPHEAPBUF_HEADER)pBufHeader->Prev;
			pBufMan->Tail->Next = NEXT_NONE;
		}
		else
		{
			((LPHEAPBUF_HEADER)pBufHeader->Next)->Prev = pBufHeader->Prev;
			((LPHEAPBUF_HEADER)pBufHeader->Prev)->Next = pBufHeader->Next;
		}
	}

	// Update flag
	pBufHeader->Flag  = HEAPBUF_NOUSE;

	// Enable Interrupt
//	OS_RestoreInterrupts(x);
	OS_EnableIrqMask(x);

	return HEAPBUF_SUCCESS;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: GetHeapBufNextAdrs
// Description: Calcurate Next HeapBuf address.
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 08/22/2003	Seyama   first
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void* GetHeapBufNextAdrs( void* pBuf )
{
	// 管理ヘッダへのポインタ取得
	LPHEAPBUF_HEADER	pHeader = (LPHEAPBUF_HEADER)pBuf;

	// 次のメモリがあるか？
//	if( pHeader->Next == NEXT_NONE ) return (void*)-1;

	return (void*)(pHeader->Next);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: GetHeapBufPrevAdrs
// Description: Calcurate Previous HeapBuf address.
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 08/22/2003	Seyama   first
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void* GetHeapBufPrevAdrs( void* pBuf )
{
	// 管理ヘッダへのポインタ取得
	LPHEAPBUF_HEADER	pHeader = (LPHEAPBUF_HEADER)pBuf;

	// 前のメモリがあるか？
//	if( pHeader->Prev == PREV_NONE ) return (void*)-1;

	return (void*)(pHeader->Prev);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CheckHeapBufFlag
// Description: 
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 01/28/2004	Seyama   first
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#if	(DEBUG)
u32 DbgCheckHeapBufFlag( LPHEAPBUF_MAN pBufMan, void* pBuf, char* pMsg, u32 line  )
#else
u32 CheckHeapBufFlag( LPHEAPBUF_MAN pBufMan, void* pBuf )
#endif
{
	// 管理ヘッダへのポインタ取得
	LPHEAPBUF_HEADER	pBufHeader = (LPHEAPBUF_HEADER)pBuf;

	CheckHeapBufID(pBufHeader,pMsg,line);

	// Check buffer flag
	if( pBufHeader->Flag != pBufMan->Flag )
	{
		DbgPrint("Chk Buffer flag err[%08x][%04x!=%04x](line %u in %s)\r\n",(u32)pBufMan,pBufHeader->Flag,pBufMan->Flag,line,pMsg);
		#if	(DEBUG)
		DumpMemory((u8*)pBufHeader,0x40,'W');
		#endif
		return HEAPBUF_MISMATCH_FLAG;
	}

	return HEAPBUF_SUCCESS;
}

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                 Initialize Heap Buffer Functions
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitHeapBufMan
// Description: Initialize HeapBuf Link control parameter
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 06/30/2003	Seyama   first
// 08/28/2003   Seyama   NULL指定削除
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitHeapBufMan( LPHEAPBUF_MAN pBufMan, u16 Flag )
{
	pBufMan->Head    = HEAD_NONE;
	pBufMan->Tail    = TAIL_NONE;
	pBufMan->Count   = 0;
	pBufMan->Flag    = Flag;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitializeHeapBuf
// Description: Initialize HeapBuf Management parameters
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 06/30/2003	Seyama   first
// 08/28/2003   Seyama   ヒープ領域を指定できるように変更
//                       ヒープの最大サイズは0x200000バイト
// 09/01/2003   Seyama   関数テーブル初期化を追加
// 09/19/2003   Seyama   ヒープ領域初期化バグを修正
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitializeHeapBuf( LPHEAP_INFO pHeapInfo )
{
	LPHEAP_MAN		pHeapMan = &wlMan->HeapMan;
	LPWORK_PARAM	pWork   = &wlMan->Work;

	#if	(DEBUG)
	if( OS_GetProcMode() != OS_PROCMODE_SYS )
	{
		DbgPrint("InitializeHeapBuf called in !SYS mode.\r\n");
	}
	#endif

	// ヒープ設定
	pHeapMan->HeapInfo.heapType           = pHeapInfo->heapType;
	pHeapMan->HeapInfo.func.os.id         = pHeapInfo->func.os.id;
	pHeapMan->HeapInfo.func.os.heapHandle = pHeapInfo->func.os.heapHandle;

	// Initialize Link control parameters
	InitHeapBufMan( &pHeapMan->TmpBuf    , HEAPBUF_TMP         );
	InitHeapBufMan( &pHeapMan->TxPri[0]  , HEAPBUF_TXPRI0      );
	InitHeapBufMan( &pHeapMan->TxPri[1]  , HEAPBUF_TXPRI1      );
	InitHeapBufMan( &pHeapMan->TxPri[2]  , HEAPBUF_TXPRI2      );
	InitHeapBufMan( &pHeapMan->MaDataCfm , HEAPBUF_MADATACFM   );
	InitHeapBufMan( &pHeapMan->RxData    , HEAPBUF_RXDATA      );
	InitHeapBufMan( &pHeapMan->RxBeacon  , HEAPBUF_RXBEACON    );
	InitHeapBufMan( &pHeapMan->RxManCtrl , HEAPBUF_RXMANCTRL   );
	InitHeapBufMan( &pHeapMan->Defrag    , HEAPBUF_DEFRAG      );
	InitHeapBufMan( &pHeapMan->ToWM      , HEAPBUF_TOWM        );
	InitHeapBufMan( &pHeapMan->RequestCmd, HEAPBUF_REQUEST_CMD );

	// GameInfo領域の確保
	pWork->GameInfoAdrs    = (LPHEAPBUF_HEADER)((u32)AllocateHeapBuf( &pHeapMan->TmpBuf, MAX_GAMEINFO_LENGTH+1 ) + WL_RSV*2);
	pWork->GameInfoLength  = 0;
	pWork->bUpdateGameInfo = FALSE;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ReleaseAllWlHeapBuf
// Description: WLのバッファをすべて開放
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 09/10/2003	Seyama   first
//                        
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void ReleaseAllWlHeapBuf(void)
{
	LPHEAP_MAN	pHeapMan = &wlMan->HeapMan;

//	ReleaseAllHeapBuf( &pHeapMan->TmpBuf     );
	ReleaseAllHeapBuf( &pHeapMan->TxPri[0]   );
	ReleaseAllHeapBuf( &pHeapMan->TxPri[1]   );
	ReleaseAllHeapBuf( &pHeapMan->TxPri[2]   );
	ReleaseAllHeapBuf( &pHeapMan->MaDataCfm  );
	ReleaseAllHeapBuf( &pHeapMan->RxData     );
	ReleaseAllHeapBuf( &pHeapMan->RxBeacon   );
	ReleaseAllHeapBuf( &pHeapMan->RxManCtrl  );
	ReleaseAllHeapBuf( &pHeapMan->Defrag     );
//	ReleaseAllHeapBuf( &pHeapMan->ToWM       );
//	ReleaseAllHeapBuf( &pHeapMan->RequestCmd );
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ReleaseAllHeapBuf
// Description: 指定用途のバッファをすべて開放
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 09/10/2003	Seyama   first
//                        
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void ReleaseAllHeapBuf(LPHEAPBUF_MAN pHeapBufMan)
{
	u32*	pNext;
	u32* pBuf = (u32*)GetHeapBufHeadAdrs(pHeapBufMan);

	if( pHeapBufMan->Count != 0 )
	{
		while((u32)pBuf != HEAPBUF_HEAD_NONE)
		{
			pNext = (u32*)GetHeapBufNextAdrs(pBuf);
			ReleaseHeapBuf( pHeapBufMan, pBuf );
			pBuf  = pNext;
		}
	}
}



//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//              Display Heap Buffer Information Functions
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DispHeapBufLinkList
// Description: Display Heap buffer link list
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 06/30/2003	Seyama   first
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	ONLY_WL
void Wl_DispHeapBufLinkList( HEAPBUF_MAN* pBufMan )
{
	LPHEAPBUF_HEADER pBuf;

	if( pBufMan->Head == HEAD_NONE )
	{
		Puts("Not exist Buffer link\r");
		return;
	}

	Puts(" Address :   Prev   :   Next   : Flag : SubFlag\r");
	for( pBuf = pBufMan->Head ; ; )
	{
		DbgPrint("%08X : %08X : %08X : %4X\r\n", 
			(u32)pBuf, pBuf->Prev, pBuf->Next, pBuf->Flag );

		if( pBuf->Next == NEXT_NONE ) break;
	}
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DispHeapBufManOne
// Description: Display Heap buffer management parameters
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:        NAME:    WHAT CHANGED:
// 06/30/2003	Seyama   first
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	ONLY_WL
void Wl_DispHeapBufManOne(char* pStr, HEAPBUF_MAN* pBufMan)
{
#pragma	unused(pStr,pBufMan)
	DbgPrint("%s : %08X %08X %5d %4d %08x\r\n", pStr, (u32)pBufMan->Head, (u32)pBufMan->Tail, pBufMan->Count, pBufMan->Flag, (u32)pBufMan);
}
#endif
