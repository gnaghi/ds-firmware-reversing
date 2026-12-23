//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Buffer Manager definitions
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
//  03/07/2002	Seyama   first
//  08/22/2003  Seyama   マクロ追加
//  08/28/2003  Seyama   CalcHeapBufAdrsマクロ追加
//                       HEAP_MAN構造体追加
//  10/23/2003  Seyama   デバッグ情報強化
//  03/01/2004	Seyama   外部Heap関数を使用するように修正
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__BUFMAN_H_
#define	__BUFMAN_H_

//-------------------------------------------------
//  Need Include files
//-------------------------------------------------

//-------------------------------------------------
//  HEAP Bytes/Page ( must be larger than sizeof(HEAPBUF_HEADER) )
//-------------------------------------------------
#define	HEAPBUF_BYTES_PER_PAGE		0x10
//#define	HEAPBUF_PAGE_NUM			(CPU_WRAM_HEAP_SIZE / HEAPBUF_BYTES_PER_PAGE)
//#define	HEAPBUF_STR_PAGE			(HEAPBUF_STR_ADRS/HEAPBUF_BYTES_PER_PAGE)
//#define	HEAPBUF_END_PAGE			(HEAPBUF_END_ADRS/HEAPBUF_BYTES_PER_PAGE)
#define	HEAPBUF_OFFSET				(sizeof(HEAPBUF_HEADER))

//-------------------------------------------------
//  Heap Buffer Header structure
//-------------------------------------------------
typedef	struct
{
	u32		Prev;
	u32		Next;
	u16		Flag;
	u16		BufID;
} HEAPBUF_HEADER, *LPHEAPBUF_HEADER;

//-------------------------------------------------
//  Heap Buffer Management structure
//-------------------------------------------------
typedef	struct
{
	LPHEAPBUF_HEADER	Head;
	LPHEAPBUF_HEADER	Tail;
	u16					Count;
	u16					Flag;
} HEAPBUF_MAN, *LPHEAPBUF_MAN;

typedef	struct
{
	u32		heapType;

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
	} func;

} HEAP_INFO, *LPHEAP_INFO;

//-------------------------------------------------
//  Heap Management structure
//-------------------------------------------------
typedef	struct
{
	HEAP_INFO		HeapInfo;			// ヒープ関数情報

	// (4*3)*16=192
	HEAPBUF_MAN		TmpBuf;				// 汎用

	HEAPBUF_MAN		TxPri[3];			// 送信キュー
	HEAPBUF_MAN		MaDataCfm;			// 送信済みフレーム
	
	HEAPBUF_MAN		RxData;				// データ受信フレーム
	HEAPBUF_MAN		RxBeacon;			// Beacon受信フレーム
	HEAPBUF_MAN		RxManCtrl;			// Man/Ctrl受信フレーム
	HEAPBUF_MAN		Defrag;				// デフラグフレーム

	HEAPBUF_MAN		ToWM;				// WM宛のデータ
	HEAPBUF_MAN		RequestCmd;			// コマンド用のデータ

	HEAPBUF_MAN		man_rsv[4];

} HEAP_MAN, *LPHEAP_MAN;

//-------------------------------------------------
//  Global functions
//-------------------------------------------------
//--------------------------
//  Heap buffer functions
//--------------------------
void   InitializeHeapBuf( LPHEAP_INFO pHeapInfo );
u32	   InitHeapBuf(LPHEAPBUF_MAN pHeapBufMan);

#if	(DEBUG_WL)
 void*  DbgAllocateHeapBuf( LPHEAPBUF_MAN pBufMan, u32 Length, char* pMsg, u32 line );
 u32    DbgReleaseHeapBuf( LPHEAPBUF_MAN pBufMan, void* pBuf, char* pMsg,u32 line );
 u32    DbgMoveHeapBuf( LPHEAPBUF_MAN pFromMan, LPHEAPBUF_MAN pToMan, void* pBuf, char* pMsg, u32 line );
 u32    DbgCheckHeapBufFlag( LPHEAPBUF_MAN pBufMan, void* pBuf, char* pMsg, u32 line  );
 u32    DbgDeleteHeapBuf( LPHEAPBUF_MAN pTxBufMan, void* pBuf, char* pMsg, u32 line );
 u32    NewHeapBuf( LPHEAPBUF_MAN pBufMan, void* pBuf );

#define	AllocateHeapBuf(_pBufMan_,_Length_)		DbgAllocateHeapBuf(_pBufMan_,_Length_, __FILE__, __LINE__ )
#define	ReleaseHeapBuf(_pBufMan_,_pBuf_)		DbgReleaseHeapBuf(_pBufMan_,_pBuf_, __FILE__, __LINE__ )
#define	MoveHeapBuf(_pFromMan_,_pToMan_,_pBuf_)	DbgMoveHeapBuf(_pFromMan_,_pToMan_,_pBuf_, __FILE__, __LINE__ )
#define	CheckHeapBufFlag(_pBufMan_,_pBuf_)		DbgCheckHeapBufFlag(_pBufMan_,_pBuf_, __FILE__, __LINE__ )
#define	DeleteHeapBuf(_pTxBufMan_,_pBufHeader_)	DbgDeleteHeapBuf(_pTxBufMan_,_pBufHeader_,  __FILE__, __LINE__ )

#else

void*  AllocateHeapBuf( LPHEAPBUF_MAN pBufMan, u32 Length );
u32    ReleaseHeapBuf( LPHEAPBUF_MAN pBufMan, void* pBuf );
u32    MoveHeapBuf( LPHEAPBUF_MAN pFromMan, LPHEAPBUF_MAN pToMan, void* pBuf );
u32    CheckHeapBufFlag( LPHEAPBUF_MAN pBufMan, void* pBuf );
u32    DeleteHeapBuf( LPHEAPBUF_MAN pTxBufMan, void* pBuf );
u32    NewHeapBuf( LPHEAPBUF_MAN pBufMan, void* pBuf );

#endif

void*  GetHeapBufNextAdrs( void* pBuf );
void*  GetHeapBufPrevAdrs( void* pBuf );

void ReleaseAllWlHeapBuf(void);
void ReleaseAllHeapBuf(LPHEAPBUF_MAN pHeapBufMan);

#ifndef	ONLY_WL
void Wl_DispHeapBufLinkList( HEAPBUF_MAN* pBufMan );
void Wl_DispHeapBufManOne(char* pStr, HEAPBUF_MAN* pBufMan);
u32  Wl_CheckHeapBuf(u32 bDisp);
#endif

//--------------------------
//  Heap buffer Macros
//--------------------------
#define	GetHeapBufHeadAdrs(_BufMan_)	((u32)(*(LPHEAPBUF_MAN)_BufMan_).Head)
#define	GetHeapBufTailAdrs(_BufMan_)	((u32)(*(LPHEAPBUF_MAN)_BufMan_).Tail)
#define	GetHeapBufCount(_BufMan_)		((*(LPHEAPBUF_MAN)_BufMan_).Count)

#define	HEAPBUF_HEAD_NONE				(u32)(-1)

//-------------------------------------------------
//  Heap Buffer name labels
//-------------------------------------------------
#define	HEAPBUF_NOUSE		0x00
#define	HEAPBUF_FREE		0x01
#define	HEAPBUF_TMP			0x02
#define	HEAPBUF_TXPRI0		0x03
#define	HEAPBUF_TXPRI1		0x04
#define	HEAPBUF_TXPRI2		0x05
#define	HEAPBUF_MADATACFM	0x06
#define	HEAPBUF_RXDATA		0x07
#define	HEAPBUF_RXBEACON	0x08
#define	HEAPBUF_RXMANCTRL	0x09
#define	HEAPBUF_DEFRAG		0x0A
#define	HEAPBUF_TOWM		0x0B
#define	HEAPBUF_REQUEST_CMD	0x0C

//-------------------------------------------------
//  Heap Buffer Management Return Code
//-------------------------------------------------
#define	HEAPBUF_NOT_ENOUGH_MEMORY		(NULL)
#define	HEAPBUF_NOT_FOUND				(NULL)

#define	HEAPBUF_SUCCESS					0
#define	HEAPBUF_NOT_HEAP_POINTER		1
#define	HEAPBUF_MISMATCH_FLAG			2

//-------------------------------------------------
//  ID
//-------------------------------------------------
#define	HEAPBUF_ID			0xBF1D

//****************************************************************
//                           __BUFMAN_C_
//****************************************************************
#ifdef	__BUFMAN_C_

//-------------------------------------------------
//  Local labels
//-------------------------------------------------
#define	PREV_NONE			(u32)(-1)
#define	NEXT_NONE			(u32)(-1)
#define	HEAD_NONE			(LPHEAPBUF_HEADER)(-1)
#define	TAIL_NONE			(LPHEAPBUF_HEADER)(-1)

//-------------------------------------------------
//  Local functions
//-------------------------------------------------
void InitHeapBufMan( LPHEAPBUF_MAN pBufMan, u16 Flag );

#if	(DEBUG_WL)

 u32    DbgAddHeapBuf( LPHEAPBUF_MAN pTxBufMan, void* pBuf, char* pMsg, u32 line );
#define	AddHeapBuf(_pTxBufMan_, _pBufHeader_)	DbgAddHeapBuf(_pTxBufMan_, _pBufHeader_, __FILE__, __LINE__ )

#else

 u32    AddHeapBuf( LPHEAPBUF_MAN pTxBufMan, void* pBuf );

#endif

//--------------------------
//  Heap buffer Macros
//--------------------------
#if	(DEBUG_WL)
#define CheckHeapBufID( pBufHeader, pMsg, line )										\
{																						\
	if( pBufHeader->BufID != HEAPBUF_ID )												\
	{																					\
		DbgPrint("WL-Not Heap Pointer(%08X)(line %u in %s)\r\n",(u32)pBufHeader,line,pMsg);\
		return HEAPBUF_NOT_HEAP_POINTER;												\
	}																					\
}
//		DispHeapBufMan();																
//		DumpMemory((u8*)pBufHeader, 0x80, 'W');											
		/*ASSERT((TRUE));*/																
#else
#define CheckHeapBufID( pBufHeader, pMsg, line )										\
{																						\
	if( pBufHeader->BufID != HEAPBUF_ID )												\
		return HEAPBUF_NOT_HEAP_POINTER;												\
}
#endif


#endif	// __BUFMAN_C_
#endif	// __BUFMAN_H_
