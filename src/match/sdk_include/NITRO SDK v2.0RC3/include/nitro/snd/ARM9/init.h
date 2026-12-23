/*---------------------------------------------------------------------------*
  Project:  NitroSDK - SND - include
  File:     init.h

  Copyright 2004 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: init.h,v $
  Revision 1.3  2004/10/15 15:17:55  yasu
  sound patch for NITRO-System 10/12

  Revision 1.3  2004/07/05 06:32:17  ida
  remove SND_GetSharedWork

  Revision 1.2  2004/06/23 06:31:57  ida
  workaround shared work

  Revision 1.1  2004/06/11 01:54:13  ida
  main.h -> init.h

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NITRO_SND_INIT_H_
#define NITRO_SND_INIT_H_

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
    public function declaration
 ******************************************************************************/

void SND_Init( void );

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* NITRO_SND_INIT_H_ */

