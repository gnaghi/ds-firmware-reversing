/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - EXI
  File:     gpio.c

  Copyright 2003-2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: gpio.c,v $
  Revision 1.3  2005/02/28 05:26:13  yosizaki
  do-indent.

  Revision 1.2  2004/03/01 06:37:38  yasu
  EXIi_RecvBitRcnt0H fixed

  Revision 1.1  2004/02/28 09:48:45  yasu
  add EXI functions for ARM7

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include <nitro/exi/ARM7/genPort.h>
#include <nitro/exi.h>

/*---------------------------------------------------------------------------*
  Name:         EXIi_SetBitRcnt0L
                EXIi_SetBitRcnt0H
                EXIi_SetBitRcnt1

  Description:  Set BIT field of Rcnt register
  
  Arguments:    mask: select bit field to set
                data: data to be set

  Returns:      None
 *---------------------------------------------------------------------------*/
void EXIi_SetBitRcnt0L(u16 mask, u16 data)
{
    EXIi_SetRcnt0L((u16)(EXIi_GetRcnt0L() & ~mask | data));
}

void EXIi_SetBitRcnt0H(u16 mask, u16 data)
{
    EXIi_SetRcnt0H((u16)(EXIi_GetRcnt0H() & ~mask | data));
}

void EXIi_SetBitRcnt1(u16 mask, u16 data)
{
    EXIi_SetRcnt1((u16)(EXIi_GetRcnt1() & ~mask | data));
}

/*---------------------------------------------------------------------------*
  Name:         EXIi_GetBitRcnt0L
                EXIi_GetBitRcnt0H
                EXIi_GetBitRcnt1

  Description:  Get BIT field of Rcnt register
  
  Arguments:    mask: select bit field to get

  Returns:      bit data
 *---------------------------------------------------------------------------*/
u16 EXIi_GetBitRcnt0L(u16 mask)
{
    return (u16)(EXIi_GetRcnt0L() & mask);
}

u16 EXIi_GetBitRcnt0H(u16 mask)
{
    return (u16)(EXIi_GetRcnt0H() & mask);
}

u16 EXIi_GetBitRcnt1(u16 mask)
{
    return (u16)(EXIi_GetRcnt1() & mask);
}


/*---------------------------------------------------------------------------*
  Name:         EXIi_SelectRcnt

  Description:  Select RCNT I/F

  Arguments:    type:  RNCT Interface

  Returns:      None.
 *---------------------------------------------------------------------------*/
void EXIi_SelectRcnt(EXIGpioIF type)
{
    EXIi_SetBitRcnt0L(EXI_GPIOIF_MASK, type);
}


/*---------------------------------------------------------------------------*
  Name:         EXIi_SendBitRcnt0L
                EXIi_SendBitRcnt0H
                EXIi_SendBitRcnt1

  Description:  Send BIT data via port on Rcnt
  
  Arguments:    mask: select bit field
                data: bit field to be sent

  Returns:      None.
 *---------------------------------------------------------------------------*/
void EXIi_SendBitRcnt0L(u16 mask, u16 data)
{
    data = (u16)(data | (mask << 4));  // Switch to WRITE mode
    mask = (u16)(mask | (mask << 4));
    EXIi_SetBitRcnt0L(mask, data);
}

void EXIi_SendBitRcnt0H(u16 mask, u16 data)
{
    data = (u16)(data | (mask << 8));  // Switch to WRITE mode
    mask = (u16)(mask | (mask << 8));
    EXIi_SetBitRcnt0H(mask, data);
}

void EXIi_SendBitRcnt1(u16 mask, u16 data)
{
    data = (u16)(data | (mask << 4));  // Switch to WRITE mode
    mask = (u16)(mask | (mask << 4));
    EXIi_SetBitRcnt1(mask, data);
}

/*---------------------------------------------------------------------------*
  Name:         EXIi_RecvBitRcnt0L
                EXIi_RecvBitRcnt0H
                EXIi_RecvBitRcnt1

  Description:  Send BIT data via port on Rcnt
  
  Arguments:    mask: select bit field

  Returns:      reserved bit field
 *---------------------------------------------------------------------------*/
u16 EXIi_RecvBitRcnt0L(u16 mask)
{
    EXIi_SetBitRcnt0L((u16)(mask << 4), 0U);    // Switch to READ mode
    return EXIi_GetBitRcnt0L(mask);
}

u16 EXIi_RecvBitRcnt0H(u16 mask)
{
    EXIi_SetBitRcnt0H((u16)(mask << 8), 0U);    // Switch to READ mode
    return EXIi_GetBitRcnt0H(mask);
}

u16 EXIi_RecvBitRcnt1(u16 mask)
{
    EXIi_SetBitRcnt1((u16)(mask << 4), 0U);     // Switch to READ mode
    return EXIi_GetBitRcnt1(mask);
}
