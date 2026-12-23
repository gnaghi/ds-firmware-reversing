//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: System definitions
//   _____________________________________________________________________
//  |                                                                     |
//  |  Copyright (C) 2001 Mitsumi electric co,. ltd. All Rights Reserved. |
//  |  This software contains the valuable trade secrets of Mitsumi.      |
//  |  The software is protected under copyright laws as an unpublished   |
//  |  work of Mitsumi. Notice is for informational purposes only and     |
//  |  does not imply publication. The user of this software may make     |
//  |  copies of the software for use with parts manufactured by Mitsumi  |
//  |  or under license from Mitsumi and for no other use.                |
//  |_____________________________________________________________________|
//
//  Manually generated revision history:
//  DATE:       NAME:    WHAT CHANGED:
//  03/05/2004	Seyama	 first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__SYSTEM_H_
#define	__SYSTEM_H_

#ifdef	SDK_ARM7
#include "SysSubp.h"
/*
#ifndef	__INSYSROM__
#pragma	define_section	appsec "appsec_code" "appsec_data"
#pragma	section appsec begin
#endif
*/
#else
#include "SysMainp.h"
#endif

#endif
