/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi - pm
  File:     pm_sleep.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pm_sleep.h,v $
  Revision 1.4  2006/01/18 02:12:27  kitase_hirotake
  do-indent

  Revision 1.3  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.2  2004/08/05 05:58:57  yada
  only add comment

  Revision 1.1  2004/08/02 02:16:56  yada
  initial release

  Revision 1.1  2004/07/29 08:58:27  yada
  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#ifndef NITRO_PM_SLEEP_H_
#define NITRO_PM_SLEEP_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <nitro/misc.h>
#include <nitro/types.h>

//================================================================================
/*---------------------------------------------------------------------------*
  Name:         PMi_DoSleep

  Description:  go to be in sleep mode

  Arguments:    None

  Returns:      None
 *---------------------------------------------------------------------------*/
void    PMi_DoSleep(void);


//================================================================================
#ifdef __cplusplus
} /* extern "C" */
#endif

/* NITRO_PM_SLEEP_H_ */
#endif
