/*---------------------------------------------------------------------------*
  Project:  NitroSDK - OS - include
  File:     exception.h

  Copyright 2003-2004 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: exception.h,v $
  Revision 1.9  2004/04/07 02:03:17  yada
  Fixed header comment

  Revision 1.8  2004/02/19 08:44:21  yada
  Added user exception routine type.

  Revision 1.7  2004/02/05 07:27:19  yada
  Historic IRIS character string returned from NITRO to IRIS.

  Revision 1.6  2004/02/05 07:09:03  yasu
  Changed SDK prefix iris -> nitro

  Revision 1.5  2004/01/30 04:31:56  yada
  Built in exception display.

  Revision 1.4  2004/01/16 01:17:55  yasu
  Added support for SDK_BB

  Revision 1.3  2004/01/15 02:40:01  yada
  Changed IRIS_BB -> SDK_BB

  Revision 1.2  2004/01/14 12:06:08  yada
  Minor corrections

  Revision 1.1  2003/12/08 12:22:34  yada
  First version


  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NITRO_OS_EXCEPTION_H_
#define NITRO_OS_EXCEPTION_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <nitro/misc.h>
#include <nitro/types.h>

//--------------------------------------------------------------------------------
//---- Exception Handler
typedef void          (*OSExceptionHandler)( u32, void* );


//--------------------------------------------------------------------------------
/******************************** Exception Vector ********************************/
/*---------------------------------------------------------------------------*
  Name:         OS_SetExceptionVectorUpper

  Description:  set exception vector to hi-address

  Arguments:    none

  Returns:      None
 *---------------------------------------------------------------------------*/
void  OS_SetExceptionVectorUpper( void );

/*---------------------------------------------------------------------------*
  Name:         OS_SetExceptionVectorLower

  Description:  set exception vector to low-address

  Arguments:    none

  Returns:      None
 *---------------------------------------------------------------------------*/
void  OS_SetExceptionVectorLower( void );




/******************************** Exception Handler ********************************/
/*---------------------------------------------------------------------------*
  Name:         OS_InitException

  Description:  initialize exception system of sdk os.
                should be called once at first.

  Arguments:    none

  Returns:      None
 *---------------------------------------------------------------------------*/
void OS_InitException( void );



/*---------------------------------------------------------------------------*
  Name:         OS_SetUserExceptionHandler

  Description:  set user exception handler

  Arguments:    handler     user routine when exception occurred
                arg         argument in call user handler

  Returns:      None
 *---------------------------------------------------------------------------*/
void OS_SetUserExceptionHandler( OSExceptionHandler handler, void* arg );




#ifdef __cplusplus
} /* extern "C" */
#endif

/* NITRO_OS_EXCEPTION_H_ */
#endif
