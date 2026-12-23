//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: ARM9/ARM7 FIFO I/F ƒ‚ƒWƒ…[ƒ‹’è‹`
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
//  DATE:       NAME:   WHAT CHANGED:
//  11/06/2003	Seyama	first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__FIFO_CTRL_H_
#define	__FIFO_CTRL_H_

//-------------------------------------------------
//  ƒOƒ[ƒoƒ‹ŠÖ”
//-------------------------------------------------
void InitializeFifo(void);
u32  FifoWrite8(u32 data);
u32  FifoWrite8Wait(u32 data);
u32  FifoWriteBuf(u8* datap, u32 count);
u32  FifoWriteBufWait(u8* datap, u32 count);
u32  FifoFlashBufWait(void);

//-------------------------------------------------
//  Š„‚èž‚ÝŠÖ”
//-------------------------------------------------
void FifoRecvHandler(void);
void FifoSendHandler(void);

//-------------------------------------------------
//  FIFOŠÇ—\‘¢‘Ì
//-------------------------------------------------
typedef	struct
{
	u16	RxEnable;
	u16	dm[3];
} FIFO_CTRL;

//-------------------------------------------------
//  FIFOŠÇ—•Ï”
//-------------------------------------------------
extern	FIFO_CTRL FifoCtrl;

#define REG_MAINP_FIFO_CNT  (HW_REG_BASE + 0x184)  // ‚b‚o‚tŠÔ‚e‚h‚e‚nƒRƒ“ƒgƒ[ƒ‹
#define REG_SUBP_FIFO_CNT   (HW_REG_BASE + 0x184)  // ‚b‚o‚tŠÔ‚e‚h‚e‚nƒRƒ“ƒgƒ[ƒ‹

//----------------------------------------------------------------------
//                  ƒƒCƒ“’ÊMƒvƒƒZƒbƒT‚e‚h‚e‚n ƒRƒ“ƒgƒ[ƒ‹
//----------------------------------------------------------------------
#define MPFIFO_SEND_EMPTY       0x0001      // ‘—M‚e‚h‚e‚n ƒGƒ“ƒvƒeƒB
#define MPFIFO_SEND_FULL        0x0002      //              ƒtƒ‹
#define MPFIFO_SEND_IF_ENABLE   0x0004      //              Š„‚èž‚Ý—v‹ ‹–‰Â
#define MPFIFO_SEND_CLEAR       0x0008      //              ƒNƒŠƒA
#define MPFIFO_RECV_EMPTY       0x0100      // ŽóM‚e‚h‚e‚n ƒGƒ“ƒvƒeƒB
#define MPFIFO_RECV_FULL        0x0200      //              ƒtƒ‹
#define MPFIFO_RECV_IF_ENABLE   0x0400      //              Š„‚èž‚Ý—v‹ ‹–‰Â
#define MPFIFO_ENABLE           0x8000      // ‚h^‚nƒvƒƒZƒbƒT‚e‚h‚e‚n ƒCƒl[ƒuƒ‹

//----------------------------------------------------------------------
//                  ƒTƒuƒvƒƒZƒbƒT’ÊM‚e‚h‚e‚n ƒRƒ“ƒgƒ[ƒ‹
//----------------------------------------------------------------------
#define SPFIFO_SEND_EMPTY       0x0001      // ‘—M‚e‚h‚e‚n ƒGƒ“ƒvƒeƒB
#define SPFIFO_SEND_FULL        0x0002      //              ƒtƒ‹
#define SPFIFO_SEND_IF_ENABLE   0x0004      //              Š„‚èž‚Ý—v‹ ‹–‰Â
#define SPFIFO_SEND_CLEAR       0x0008      //              ƒNƒŠƒA
#define SPFIFO_RECV_EMPTY       0x0100      // ŽóM‚e‚h‚e‚n ƒGƒ“ƒvƒeƒB
#define SPFIFO_RECV_FULL        0x0200      //              ƒtƒ‹
#define SPFIFO_RECV_IF_ENABLE   0x0400      //              Š„‚èž‚Ý—v‹ ‹–‰Â
#define SPFIFO_ENABLE           0x8000      // ‚e‚h‚e‚nƒCƒl[ƒuƒ‹

//-------------------------------------------------
//  ƒ‰ƒxƒ‹•ÏŠ·
//-------------------------------------------------
#ifdef	SDK_ARM7
 
 #define	REG_FIFO_CNT			REG_MAINP_FIFO_CNT

 #define	FIFO_ENABLE				MPFIFO_ENABLE
 
 #define	FIFO_SEND_EMPTY			MPFIFO_SEND_EMPTY           // ‘—M‚e‚h‚e‚n ƒGƒ“ƒvƒeƒB
 #define	FIFO_SEND_FULL			MPFIFO_SEND_FULL            //              ƒtƒ‹
 #define	FIFO_SEND_IF_ENABLE		MPFIFO_SEND_IF_ENABLE       //              Š„‚èž‚Ý—v‹ ‹–‰Â
 #define	FIFO_SEND_CLEAR			MPFIFO_SEND_CLEAR           //              ƒNƒŠƒA
 #define	FIFO_RECV_EMPTY			MPFIFO_RECV_EMPTY           // ŽóM‚e‚h‚e‚n ƒGƒ“ƒvƒeƒB
 #define	FIFO_RECV_FULL			MPFIFO_RECV_FULL            //              ƒtƒ‹
 #define	FIFO_RECV_IF_ENABLE		MPFIFO_RECV_IF_ENABLE       //              Š„‚èž‚Ý—v‹ ‹–‰Â
 
 #define	FIFO_SEND_INTR_FLAG		MPFIFO_SEND_INTR_FLAG
 #define	FIFO_RECV_INTR_FLAG		MPFIFO_RECV_INTR_FLAG

#else

 #define	REG_FIFO_CNT			REG_SUBP_FIFO_CNT

 #define	FIFO_ENABLE				SPFIFO_ENABLE

 #define	FIFO_SEND_EMPTY			SPFIFO_SEND_EMPTY           // ‘—M‚e‚h‚e‚n ƒGƒ“ƒvƒeƒB
 #define	FIFO_SEND_FULL			SPFIFO_SEND_FULL            //              ƒtƒ‹
 #define	FIFO_SEND_IF_ENABLE		SPFIFO_SEND_IF_ENABLE       //              Š„‚èž‚Ý—v‹ ‹–‰Â
 #define	FIFO_SEND_CLEAR			SPFIFO_SEND_CLEAR           //              ƒNƒŠƒA
 #define	FIFO_RECV_EMPTY			SPFIFO_RECV_EMPTY           // ŽóM‚e‚h‚e‚n ƒGƒ“ƒvƒeƒB
 #define	FIFO_RECV_FULL			SPFIFO_RECV_FULL            //              ƒtƒ‹
 #define	FIFO_RECV_IF_ENABLE		SPFIFO_RECV_IF_ENABLE       //              Š„‚èž‚Ý—v‹ ‹–‰Â

 #define	FIFO_SEND_INTR_FLAG		SPFIFO_SEND_INTR_FLAG
 #define	FIFO_RECV_INTR_FLAG		SPFIFO_RECV_INTR_FLAG

#endif

//****************************************************************
//                           __FIFO_CTRL_C_
//****************************************************************
#ifdef	__FIFO_CTRL_C_

#include "Compati.h"

//-------------------------------------------------
//  FIFOƒoƒbƒtƒ@ƒTƒCƒY
//-------------------------------------------------
#define	MAX_FIFO_BUF	(16*4-1)
//#define	MAX_FIFO_BUF	(64/sizeof(u16) - 1)

//-------------------------------------------------
//  FIFOƒoƒbƒtƒ@\‘¢‘Ì
//-------------------------------------------------
typedef	struct
{
	u8	count;
	u8	buf[MAX_FIFO_BUF];
//	u16	count;
//	u16	buf[MAX_FIFO_BUF];
} FIFO_BUF;

//-------------------------------------------------
//  FIFOƒ}ƒNƒ
//-------------------------------------------------
#define	ClearTxFifoBuf	APP_DmaFill32(0, &TxFifoBuf, sizeof(TxFifoBuf))
#define	ClearRxFifoBuf	APP_DmaFill32(0, &RxFifoBuf, sizeof(RxFifoBuf))

//------------------------
//  DMA Register Set for application protected interruption
//------------------------
#define APP_DmaSet(dmaNo, Srcp, Destp, DmaCntData)					\
{																	\
    vu32 *dmaCntp = (vu32*)( (u32)REG_DMA0SAD_ADDR + dmaNo * 12 );	\
	OSIrqMask BkIe = OS_DisableIrqMask(APP_DMA_MASK);				\
    dmaCntp[0]    = (vu32 )(Srcp);									\
    dmaCntp[1]    = (vu32 )(Destp);									\
    dmaCntp[2]    = (vu32 )(DmaCntData);							\
	OS_EnableIrqMask(BkIe);											\
}

inline void FifoSend( u32* srcp, u32 size )
{
#ifdef	SDK_ARM9
	DC_StoreRange( srcp, size );
#endif
	APP_DmaSet(APP_DMA_CHANNEL, srcp, REG_SEND_FIFO, (
		DMA_ENABLE         | DMA_TIMMING_IMM |
		DMA_SRC_INC        | DMA_DEST_FIX    |
		DMA_32BIT_BUS | (size/4)));
	APP_DmaWait();
	MI_CpuFillFast(srcp, 0, size);
}

inline void FifoRecv( u32* dest, u32 size )
{
    APP_DmaSet(APP_DMA_CHANNEL, REG_RECV_FIFO, dest, (
        DMA_ENABLE         | DMA_TIMMING_IMM |
        DMA_SRC_FIX        | DMA_DEST_INC    |
        DMA_32BIT_BUS | (size/4)));
#ifdef	SDK_ARM9
	DC_InvalidateRange( dest, size );
#endif
}

/*
inline void FifoSend(u32 *srcp,u32 size)
{
	u32	cn;

	for( cn = size/4 ; cn > 0 ; cn-- )
	{
		*(vu32*)REG_SEND_FIFO = *srcp;
		*srcp++ = 0;
	}
}

inline void FifoRecv(u32 *dest, u32 size)
{
	u32	cn;

	for( cn = size/4 ; cn > 0 ; cn-- )
	{
		*dest++ = *(vu32*)REG_RECV_FIFO;
	}
}
*/
#endif	// __FIFO_CTRL_C_
#endif	// __FIFO_CTRL_C_
