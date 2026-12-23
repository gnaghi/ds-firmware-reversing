/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi - pm
  File:     pm_send.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pm_send.c,v $
  Revision 1.4  2006/01/18 02:12:27  kitase_hirotake
  do-indent

  Revision 1.3  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.2  2004/08/05 05:56:02  yada
  only fix comment

  Revision 1.1  2004/07/29 08:58:27  yada
  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include "../include/pm_send.h"
#include "../include/spi_sp.h"
#include <nitro/pxi.h>
#include <nitro/spi/common/pm_common.h>


/*---------------------------------------------------------------------------*
  Name:         PMi_SendPxiData

  Description:  send data via PXI

  Arguments:    data : data to send

  Returns:      None
 *---------------------------------------------------------------------------*/
void PMi_SendPxiData(u32 data)
{
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_PM, data, FALSE) != PXI_FIFO_SUCCESS)
    {
        // do nothing
    }
}

/*---------------------------------------------------------------------------*
  Name:         PMi_SendPxiCommand

  Description:  send command/add/data/ via PXI

  Arguments:    command : command to send
                addr    : address to send
                data    : data to send

  Returns:      None
 *---------------------------------------------------------------------------*/
void PMi_SendPxiCommand(u16 command, u16 addr, u16 data)
{
    u32     pxi_send_data;

    pxi_send_data = ((u32)(command & PM_COMMAND_MASK) << PM_COMMAND_SHIFT)
        | ((u32)(addr & PM_REG_OP_ADDR_MASK) << PM_REG_OP_ADDR_SHIFT)
        | ((u32)(data & PM_REG_OP_DATA_MASK) << PM_REG_OP_DATA_SHIFT);

    PMi_SendPxiData(pxi_send_data);
}
