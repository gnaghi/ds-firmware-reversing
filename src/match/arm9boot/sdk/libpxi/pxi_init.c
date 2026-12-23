/* nioufw: NITRO SDK 2.0 RC3 source (2004-11-25), copied for phase 1 matching (2026-10-02). */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - PXI - libraries
  File:     pxi_init.c

  Copyright 2003,2004 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pxi_init.c,v $
  Revision 1.1  2004/03/08 01:55:18  yasu
  add pxi_init.c

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include  <nitro/pxi.h>

/*---------------------------------------------------------------------------*
  Name:         PXI_Init

  Description:  initialize PXI system

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void PXI_Init( void )
{
    PXI_InitFifo();
}
