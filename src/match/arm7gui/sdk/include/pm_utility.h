/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi - pm
  File:     pm_utility.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pm_utility.h,v $
  Revision 1.6  2006/01/18 02:12:27  kitase_hirotake
  do-indent

  Revision 1.5  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.4  2004/08/26 08:18:34  yada
  add some prototype

  Revision 1.3  2004/08/05 06:05:55  yada
  fix a little

  Revision 1.2  2004/08/04 00:46:46  yada
  decrease code

  Revision 1.1  2004/07/29 08:58:27  yada
  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#ifndef NITRO_PM_UTILITY_H_
#define NITRO_PM_UTILITY_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <nitro/misc.h>
#include <nitro/types.h>

/*---------------------------------------------------------------------------*
  Name:         PMi_SwitchUtilityProc

  Description:  switch to each utility procedure

  Arguments:    procNumber : proc number

  Returns:      None
 *---------------------------------------------------------------------------*/
void    PMi_SwitchUtilityProc(u32 procNumber);


/*---------------------------------------------------------------------------*
  Name:         PMi_SetLED

  Description:  set LED status

  Arguments:    status : status to set
                   PM_LED_ON         : on
                   PM_LED_BLINK_HIGH : blink in high speed
                   PM_LED_BLINK_LOW  : blink in low speed

  Returns:      None
 *---------------------------------------------------------------------------*/
void    PMi_SetLED(PMLEDStatus status);

/*---------------------------------------------------------------------------*
  Name:         PMi_SetLEDStatus

  Description:  set status variable

  Arguments:    status : status to set

  Returns:      None
 *---------------------------------------------------------------------------*/
extern PMLEDStatus PMi_LEDStatus;
inline void PMi_SetLEDStatus(PMLEDStatus status)
{
    PMi_LEDStatus = status;
}

/*---------------------------------------------------------------------------*
  Name:         PMi_GetLEDStatus

  Description:  get value of status variable

  Arguments:    None

  Returns:      status variable
 *---------------------------------------------------------------------------*/
inline PMLEDStatus PMi_GetLEDStatus(void)
{
    return PMi_LEDStatus;
}


#ifdef __cplusplus
} /* extern "C" */
#endif

/* NITRO_PM_UTILITY_H_ */
#endif
