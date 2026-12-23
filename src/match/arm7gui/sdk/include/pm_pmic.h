/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi - pm
  File:     pm_pmic.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: pm_pmic.h,v $
  Revision 1.5  2006/01/18 02:12:27  kitase_hirotake
  do-indent

  Revision 1.4  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.3  2004/08/07 07:03:38  yada
  only arrange include

  Revision 1.2  2004/08/03 08:39:49  yada
  fix baudrate to default value, fix comment

  Revision 1.1  2004/07/29 08:58:27  yada
  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#ifndef NITRO_PM_PMIC_H_
#define NITRO_PM_PMIC_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <nitro/misc.h>
#include <nitro/types.h>
#include <nitro/spi/common/pm_common.h>

//================================================================================
//        PMIC ACCESS
//================================================================================
/*---------------------------------------------------------------------------*
  Name:         PMi_SetControl

  Description:  set control bit to PMIC

  Arguments:    sw : bits to set

  Returns:      None
 *---------------------------------------------------------------------------*/
void    PMi_SetControl(u8 sw);

/*---------------------------------------------------------------------------*
  Name:         PMi_ResetControl

  Description:  reset control bit to PMIC

  Arguments:    sw : bits to reset

  Returns:      None
 *---------------------------------------------------------------------------*/
void    PMi_ResetControl(u8 sw);

//================================================================================
//        PMIC BIT CONTROL
//================================================================================
/*---------------------------------------------------------------------------*
  Name:         PMi_SetRegister

  Description:  set value to PMIC register

  Arguments:    reg      : PMIC register (0-3)
                data     : value to be written

  Returns:      None
 *---------------------------------------------------------------------------*/
void    PMi_SetRegister(u16 reg, u8 data);

/*---------------------------------------------------------------------------*
  Name:         PMi_GetRegister

  Description:  get value from PMIC register

  Arguments:    reg      : PMIC register (0-3)

  Returns:      value which is read from specified PMIC register
 *---------------------------------------------------------------------------*/
u8      PMi_GetRegister(u16 reg);



#ifdef __cplusplus
} /* extern "C" */
#endif

/* NITRO_PM_PMIC_H_ */
#endif
