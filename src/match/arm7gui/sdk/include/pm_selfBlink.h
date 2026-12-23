/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi - pm
  File:     pm_selfBlink.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pm_selfBlink.h,v $
  Revision 1.5  2006/01/18 02:12:27  kitase_hirotake
  do-indent

  Revision 1.4  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.3  2004/09/10 09:40:12  yada
  blink resolution added to PMiBlinkPatternData struct

  Revision 1.2  2004/08/24 05:16:07  yada
  move some definitions to other header

  Revision 1.1  2004/08/23 07:50:22  yada
  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NITRO_PM_SELFBLINK_H_
#define NITRO_PM_SELFBLINK_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <nitro/misc.h>
#include <nitro/types.h>

//================================================================================
//---- LED blink pattern data
typedef struct
{
    u64     pattern;                   // bit pattern
    u16     patternSize;               // length of bit pattern
    u16     patternResolution;         // usually 1. 2 means to use one bit pattern twice
}
PMiBlinkPatternData;


//================================================================================
/*---------------------------------------------------------------------------*
  Name:         PM_SelfBlinkProc

  Description:  procedure called at each frame for self blink.

  Arguments:    None

  Returns:      None
 *---------------------------------------------------------------------------*/
void    PM_SelfBlinkProc(void);



#ifdef __cplusplus
} /* extern "C" */
#endif

/* NITRO_NITRO_PM_SELFBLINK_H_ */
#endif
