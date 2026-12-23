/*---------------------------------------------------------------------------*
  Project:  NitroSDK - include
  File:     code16.h

  Copyright 2003,2004 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: code16.h,v $
  Revision 1.3  2004/02/25 06:25:03  nishida_kenji
  Switches FX_Mul/FX_Mul32x64c implementation.

  Revision 1.2  2004/02/05 07:09:03  yasu
  change SDK prefix iris -> nitro

  Revision 1.1  2003/12/16 10:56:00  yasu
  Newly created

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#if	defined(SDK_CW) || defined(__MWERKS__)
#pragma thumb on
#elif	defined(SDK_ADS)
TO BE DEFINED
#elif	defined(SDK_GCC)
TO BE DEFINED
#endif

// Prepare to switch the definition of FX_Mul
#ifdef FX_Mul
#undef FX_Mul
#endif

// Prepare to switch the definition of FX_MulFx64c
#ifdef FX_Mul32x64c
#undef FX_Mul32x64c
#endif

// Because CPU is in ARM mode, function versions are used.
#define FX_Mul(v1, v2)                 FX_MulFunc(v1, v2)
#define FX_Mul32x64c(v32, v64c)        FX_Mul32x64cFunc(v32, v64c)
