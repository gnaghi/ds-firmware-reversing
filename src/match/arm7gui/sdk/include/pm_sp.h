/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi
  File:     pm_sp.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pm_sp.h,v $
  Revision 1.3  2006/01/18 02:12:27  kitase_hirotake
  do-indent

  Revision 1.2  2005/02/28 05:26:27  yosizaki
  do-indent.

  Revision 1.1  2004/09/06 12:54:18  terui
  libraries/spi/includeÇ©ÇÁlibraries/spi/ARM7/includeÇ…à⁄ìÆÅB
  SPIèàóùó\ñÒï˚éÆÇÃé¿ëïÇ…î∫Ç§èCê≥ÅB

  Revision 1.7  2004/08/26 08:16:24  yada
  add some status

  Revision 1.6  2004/08/23 08:09:22  yada
  add PM_IsAvailable

  Revision 1.5  2004/08/05 06:04:46  yada
  fix comment

  Revision 1.4  2004/08/02 02:23:24  yada
  stop->sleep

  Revision 1.3  2004/08/02 00:39:35  yada
  sleep->standby

  Revision 1.2  2004/07/29 08:59:23  yada
  (none)

  Revision 1.1  2004/05/25 01:03:09  terui
  pmic.hÇçÌèúÅApm.hÇí«â¡

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef LIBRARIES_PM_SP_H_
#define LIBRARIES_PM_SP_H_

#include <nitro/types.h>
#include <nitro/spi/common/type.h>
#include "spi_sp.h"

#ifdef __cplusplus
extern "C" {
#endif

/*===========================================================================*/
//---------------- PM status
typedef enum PMStatus
{
    PM_STATUS_READY = 0,
    PM_STATUS_START_SLEEP,
    PM_STATUS_UTILITY,
    PM_STATUS_READ_REGISTER,
    PM_STATUS_WRITE_REGISTER
}
PMStatus;

//---------------- work
typedef struct PMWork
{
    u16     command[SPI_PXI_CONTINUOUS_PACKET_MAX];
    PMStatus status;
    u32     param;
    u32     regNumber;
}
PMWork;


/*---------------------------------------------------------------------------*
  Name:         PM_Init

  Description:  initialize PM

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void    PM_Init(void);

/*---------------------------------------------------------------------------*
  Name:         PM_AnalyzeCommand

  Description:  analyze PXI command, and prepare process

  Arguments:    data : query from ARM9 via PXI

  Returns:      None.
 *---------------------------------------------------------------------------*/
void    PM_AnalyzeCommand(u32 data);

/*---------------------------------------------------------------------------*
  Name:         PM_ExecuteProcess

  Description:  exec proc about PMIC
                this function is called from thread that manages SPI

  Arguments:    entry   -   Pointer to structure that show SPI-entry information.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void    PM_ExecuteProcess(SPIEntry * entry);


/*---------------------------------------------------------------------------*
  Name:         PM_IsAvailable

  Description:  return whether PM lib is available to use

  Arguments:    None.

  Returns:      TRUE if available
 *---------------------------------------------------------------------------*/
extern BOOL PMi_Initialized;
static inline BOOL PM_IsAvailable(void)
{
    return PMi_Initialized;
}

/*===========================================================================*/

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* LIBRARIES_PM_SP_H_ */

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
