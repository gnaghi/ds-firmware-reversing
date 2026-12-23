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
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__APPBUF_H_
#define	__APPBUF_H_

//-------------------------------------------------
//  Need Include files
//-------------------------------------------------

//-------------------------------------------------
//  HEAP Bytes/Page ( must be larger than sizeof(APP_HEAPBUF_HEADER) )
//-------------------------------------------------
#define	APP_HEAPBUF_BYTES_PER_PAGE		0x20
//#define	APP_HEAPBUF_PAGE_NUM			(CPU_WRAM_HEAP_SIZE / APP_HEAPBUF_BYTES_PER_PAGE)
//#define	APP_HEAPBUF_STR_PAGE			(APP_HEAPBUF_STR_ADRS/APP_HEAPBUF_BYTES_PER_PAGE)
//#define	APP_HEAPBUF_END_PAGE			(APP_HEAPBUF_END_ADRS/APP_HEAPBUF_BYTES_PER_PAGE)
#define	APP_HEAPBUF_OFFSET				(sizeof(APP_HEAPBUF_HEADER))

//-------------------------------------------------
//  Heap Buffer Header structure
//-------------------------------------------------
typedef	struct
{
	u16		Prev;
	u16		Next;
	u16		Pages;
	u16		UpPages;
	u16		Flag;
	u16		SubFlag;
	u32		BufID;
} APP_HEAPBUF_HEADER, *LPAPP_HEAPBUF_HEADER;

//-------------------------------------------------
//  Heap Buffer Management structure
//-------------------------------------------------
typedef	struct
{
	LPAPP_HEAPBUF_HEADER	Head;
	LPAPP_HEAPBUF_HEADER	Tail;
	u16					Count;
	u16					Flag;
//	u16					SubFlag;
//	u16					Dummy;
} APP_HEAPBUF_MAN, *LPAPP_HEAPBUF_MAN;
#define	WlHeapBufMan	APP_HEAPBUF_MAN

//-------------------------------------------------
//  Heap Management structure
//-------------------------------------------------
typedef	struct
{
	// 4*3=12
	u32				HeapBufStrAdrs;
	u32				HeapBufEndAdrs;
	u16				UserId;
	u16				CurrLimit;

} APP_HEAP_MAN, *LPAPP_HEAP_MAN;

//-------------------------------------------------
//  Global functions
//-------------------------------------------------
//--------------------------
//  Heap buffer functions
//--------------------------
void   App_InitializeHeapBuf( void* pHeapBuf, u32 length );

#if	(DEBUG)
 void*  App_DbgAllocateHeapBuf( LPAPP_HEAPBUF_MAN pBufMan, u32 Length, char* pMsg, u32 line );
 u32    App_DbgReleaseHeapBuf( LPAPP_HEAPBUF_MAN pBufMan, void* pBuf, char* pMsg,u32 line );
 void   App_DbgMoveHeapBuf( LPAPP_HEAPBUF_MAN pFromMan, LPAPP_HEAPBUF_MAN pToMan, void* pBuf, char* pMsg, u32 line );
 void   App_DbgCheckHeapBufFlag( LPAPP_HEAPBUF_MAN pBufMan, void* pBuf, char* pMsg, u32 line  );

#define	App_AllocateHeapBuf(_pBufMan_,_Length_)		App_DbgAllocateHeapBuf(_pBufMan_,_Length_, __FILE__, __LINE__ )
#define	App_ReleaseHeapBuf(_pBufMan_,_pBuf_)		App_DbgReleaseHeapBuf(_pBufMan_,_pBuf_, __FILE__, __LINE__ )
#define	App_MoveHeapBuf(_pFromMan_,_pToMan_,_pBuf_)	App_DbgMoveHeapBuf(_pFromMan_,_pToMan_,_pBuf_, __FILE__, __LINE__ )
#else

void*  App_AllocateHeapBuf( LPAPP_HEAPBUF_MAN pBufMan, u32 Length );
void   App_ReleaseHeapBuf( LPAPP_HEAPBUF_MAN pBufMan, void* pBuf );
void   App_MoveHeapBuf( LPAPP_HEAPBUF_MAN pFromMan, LPAPP_HEAPBUF_MAN pToMan, void* pBuf );
void   App_CheckHeapBufFlag( LPAPP_HEAPBUF_MAN pBufMan, void* pBuf );

#endif

void*  App_GetHeapBufNextAdrs( void* pBuf );
void*  App_GetHeapBufPrevAdrs( void* pBuf );

void App_ReleaseAllWlHeapBuf(void);
void App_ReleaseAllHeapBuf(LPAPP_HEAPBUF_MAN pHeapBufMan);

void App_DispHeapBufInfo( void* pBuft );
void App_DispHeapBufLinkList( APP_HEAPBUF_MAN* pBufMant );
void App_DispHeapBufManOne(char* pStr, APP_HEAPBUF_MAN* pBufMan);
u32 App_CheckHeapBuf(u32 bDisp);


//--------------------------
//  Heap buffer Macros
//--------------------------
#define	App_GetHeapBufHeadAdrs(_BufMan_)	((u32)(*(LPAPP_HEAPBUF_MAN)_BufMan_).Head + APP_HEAPBUF_OFFSET)
#define	App_GetHeapBufTailAdrs(_BufMan_)	((u32)(*(LPAPP_HEAPBUF_MAN)_BufMan_).Tail + APP_HEAPBUF_OFFSET)
#define	App_GetHeapBufCount(_BufMan_)		((*(LPAPP_HEAPBUF_MAN)_BufMan_).Count)

#define	APP_APP_HEAPBUF_HEAD_NONE				(u32)(-1+APP_HEAPBUF_OFFSET)

//-------------------------------------------------
//  Global variables
//-------------------------------------------------
extern	APP_HEAP_MAN	AppHeapMan;

extern	APP_HEAPBUF_MAN	HeapFreeBuf;
extern	WlHeapBufMan	TmpBuf;

#ifdef	SDK_ARM9
 extern	WlHeapBufMan	HostIfBuf;
 extern	WlHeapBufMan	IOIfBuf;
 extern WlHeapBufMan	MaDataReqBuf;
 extern WlHeapBufMan	MaTstDataReqBuf;
 extern WlHeapBufMan	MaDataIndBuf;
 extern WlHeapBufMan	MaMpIndBuf;
 extern WlHeapBufMan	MaMpEndIndBuf;
 extern WlHeapBufMan	MaMpAckIndBuf;
 extern WlHeapBufMan	MaDeQueueIndBuf;
 extern WlHeapBufMan	EtherRxBuf;
 extern WlHeapBufMan	IpTxBuf;
 extern	WlHeapBufMan	EtherTxBuf;
 extern	WlHeapBufMan	DcfResBuf;
// extern	WlHeapBufMan	DcfTxBuf;
#else
 extern	WlHeapBufMan	HostIfBuf;
 extern	WlHeapBufMan	IOIfBuf;
 extern WlHeapBufMan	MaDataReqBuf;
 extern WlHeapBufMan	MaTstDataReqBuf;
 extern WlHeapBufMan	MaDataIndBuf;
 extern WlHeapBufMan	MaMpIndBuf;
 extern WlHeapBufMan	MaMpEndIndBuf;
 extern WlHeapBufMan	MaMpAckIndBuf;
 extern WlHeapBufMan	MaDeQueueIndBuf;
 
 extern	WlHeapBufMan	HostIfMABuf;
 extern	WlHeapBufMan	HostIfMADataBuf;
 extern	WlHeapBufMan	IOIfMABuf; 
 extern	WlHeapBufMan	HostIfMADataPBuf; 

 extern WlHeapBufMan	WlBuf;
#endif

//-------------------------------------------------
//  Heap Buffer name labels
//-------------------------------------------------
#define	APP_HEAPBUF_NOUSE			0x00
#define	APP_HEAPBUF_FREE			0x01
#define	APP_HEAPBUF_TMP				0x02

#ifdef	SDK_ARM9
 #define	APP_HEAPBUF_MA_DATA_REQ		0x03
 #define	APP_HEAPBUF_MA_TSTDATA_REQ	0x04
 #define	APP_HEAPBUF_MA_MP_IND		0x05
 #define	APP_HEAPBUF_MA_MP_END_IND	0x06
 #define	APP_HEAPBUF_MA_DATA_IND		0x07
 #define	APP_HEAPBUF_MA_DQDATA_IND	0x08
 #define	APP_HEAPBUF_ETHER_RX		0x09
 #define	APP_HEAPBUF_IP_TX			0x0A
 #define	APP_HEAPBUF_ETHER_TX		0x0B
 #define	APP_HEAPBUF_DCF_RES			0x0C
// #define	APP_HEAPBUF_DCF_TX			0x0D
#else
 #define	APP_HEAPBUF_HOST_IF			0x03
 #define	APP_HEAPBUF_IO_IF			0x04
 #define	APP_HEAPBUF_MA_DATA_REQ		0x05
 #define	APP_HEAPBUF_MA_TST_DATA_REQ	0x06
 #define	APP_HEAPBUF_MA_DATA_IND		0x07
 #define	APP_HEAPBUF_MA_MP_IND		0x08
 #define	APP_HEAPBUF_MA_MPEND_IND	0x09
 #define	APP_HEAPBUF_MA_MPACK_IND	0x0a
 #define	APP_HEAPBUF_MA_DEQ_IND		0x0b

 
 #define	APP_HEAPBUF_HOST_IF_MA		0x0c
 #define	APP_HEAPBUF_HOST_IF_MA_DATA	0x0d
 #define	APP_HEAPBUF_IO_IF_MA		0x0e
 #define	APP_HEAPBUF_HOST_IF_MA_DATA_P	0x0f

 #define	APP_HEAPBUF_WL				0x10
#endif

//-------------------------------------------------
//  Heap Buffer Management Return Code
//-------------------------------------------------
#define	APP_HEAPBUF_NOT_ENOUGH_MEMORY		(-1)
#define	APP_HEAPBUF_NOT_ENOUGH_MEM			APP_HEAPBUF_NOT_ENOUGH_MEMORY
#define	APP_HEAPBUF_NOT_FOUND				(-1)

#define	APP_HEAPBUF_SUCCESS					0
#define	APP_HEAPBUF_NOT_HEAP_POINTER		1
#define	APP_HEAPBUF_MISMATCH_FLAG			2

//-------------------------------------------------
//  Task functions
//-------------------------------------------------

//-------------------------------------------------
//  Local labels
//-------------------------------------------------
#define	APP_PREV_NONE			(u16)(-1)
#define	APP_NEXT_NONE			(u16)(-1)
#define	APP_HEAD_NONE			(LPAPP_HEAPBUF_HEADER)(-1)
#define	APP_TAIL_NONE			(LPAPP_HEAPBUF_HEADER)(-1)

#define	APP_HEAPBUF_ID			0xBF1D4649

u32 App_CheckHeapBufID( LPAPP_HEAPBUF_HEADER pBufHeader,char* pMsg, u32 line );

//****************************************************************
//                           __APPBUF_C_
//****************************************************************
#ifdef	__APPBUF_C_

//-------------------------------------------------
//  Local functions
//-------------------------------------------------
#if	(DEBUG)
 void  App_DbgAddHeapBuf( LPAPP_HEAPBUF_MAN pTxBufMan, LPAPP_HEAPBUF_HEADER pBufHeader, char* pMsg, u32 line );
 void  App_DbgDeleteHeapBuf( LPAPP_HEAPBUF_MAN pTxBufMan, LPAPP_HEAPBUF_HEADER pBufHeader, char* pMsg, u32 line );
 void  App_DbgUnionHeapBuf( LPAPP_HEAPBUF_HEADER pBase, LPAPP_HEAPBUF_HEADER pNext, char* pMsg, u32 line );

#define	App_AddHeapBuf(_pTxBufMan_, _pBufHeader_)	App_DbgAddHeapBuf(_pTxBufMan_, _pBufHeader_, pMsg, line )
#define	App_DeleteHeapBuf(_pTxBufMan_,_pBufHeader_)	App_DbgDeleteHeapBuf(_pTxBufMan_,_pBufHeader_,  pMsg, line )
#define	App_UnionHeapBuf(_pBase_,_pNext_)			App_DbgUnionHeapBuf(_pBase_,_pNext_, pMsg, line )

 u32	App_CheckHeapBufFlag( LPAPP_HEAPBUF_MAN pBufMan, LPAPP_HEAPBUF_HEADER pBufHeader,char* pMsg, u32 line );

#else
 void  App_AddHeapBuf( LPAPP_HEAPBUF_MAN pTxBufMan, LPAPP_HEAPBUF_HEADER pBufHeader );
 void  App_DeleteHeapBuf( LPAPP_HEAPBUF_MAN pTxBufMan, LPAPP_HEAPBUF_HEADER pBufHeader );
 void  App_UnionHeapBuf( LPAPP_HEAPBUF_HEADER pBase, LPAPP_HEAPBUF_HEADER pNext );
#endif

void App_InitHeapBufMan( LPAPP_HEAPBUF_MAN pBufMan, u16 Flag );

//--------------------------
//  Heap buffer Macros
//--------------------------
#define	CalcHeapBufAdrs(_page_)		(AppHeapMan.HeapBufStrAdrs + (u32)_page_ * (u32)APP_HEAPBUF_BYTES_PER_PAGE)



#endif	// __BUFMAN_C_
#endif	// __BUFMAN_H_
