/*---------------------------------------------------------------------------*
  Project:  NitroSDK - include - MI
  File:     mi.h

  Copyright 2003,2004 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: mi.h,v $
  Revision 1.6  2004/07/20 07:58:42  yada
  add stream.h

  Revision 1.5  2004/04/26 11:04:25  yosizaki
  add mi/card.h

  Revision 1.4  2004/03/30 11:00:30  yada
  Change byte access functions from ARM7 only to shared

  Revision 1.3  2004/03/23 00:54:05  yada
  Added byteAccess.h as in RM7.

  Revision 1.2  2004/02/12 13:37:44  yasu
  change include "" -> include <>

  Revision 1.1  2004/02/10 01:21:10  yada
  Created because mi/*.h increased.


  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NITRO_MI_H_
#define NITRO_MI_H_

#include <nitro/mi/dma.h>
#include <nitro/mi/exMemory.h>
#include <nitro/mi/wram.h>
#include <nitro/mi/memory.h>
#include <nitro/mi/swap.h>
#include <nitro/mi/uncompress.h>
#include <nitro/mi/byteAccess.h>
#include <nitro/mi/card.h>
#include <nitro/mi/stream.h>


#ifdef __cplusplus
extern "C" {
#endif


#ifdef __cplusplus
} /* extern "C" */
#endif

/* NITRO_MI_H_ */
#endif

