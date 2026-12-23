/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi - pm
  File:     pm_send.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pm_send.h,v $
  Revision 1.3  2006/01/18 02:12:27  kitase_hirotake
  do-indent

  Revision 1.2  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.1  2004/07/29 08:58:27  yada
  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NITRO_PM_SEND_H_
#define NITRO_PM_SEND_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <nitro/misc.h>
#include <nitro/types.h>

/*---------------------------------------------------------------------------*
  Name:         PM_SendPxiData

  Description:  send data via PXI

  Arguments:    data : data to send

  Returns:      None
 *---------------------------------------------------------------------------*/
void    PMi_SendPxiData(u32 data);

/*---------------------------------------------------------------------------*
  Name:         PM_SendPxiCommand

  Description:  send command/add/data/ via PXI

  Arguments:    command : command to send
                addr    : address to send
                data    : data to send

  Returns:      None
 *---------------------------------------------------------------------------*/
void    PMi_SendPxiCommand(u16 command, u16 addr, u16 data);


#ifdef __cplusplus
} /* extern "C" */
#endif

/* NITRO_PM_SEND_H_ */
#endif
