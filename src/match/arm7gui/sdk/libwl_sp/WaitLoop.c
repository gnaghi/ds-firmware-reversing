//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library ループチェックのためメインメモリに配置すべきでない
//   _____________________________________________________________________
//  |                                                                     |
//  |  Copyright (C) 2003 Mitsumi electric co,. ltd. All Rights Reserved. |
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
//  10/15/2004	Seyama	 first
//
//======================== END OF FILE DESCRIPTION =============================
#define	__WAITLOOP_C_
#define	__INSYSROM__

#include "WlSys.h"
#include "WlLib.h"

#include "MAC.h"
#include "DbgChar.h"
#include "WaitLoop.h"

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WaitLoop_Rxpe
// Description: RXPEがHighになるまで待機
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/15/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WaitLoop_Rxpe(void)
{
	u32	i;

	for( i = 4000 ; i > 0 ; i-- )
	{
		if( *(vu16*)MREG_SIGNAL_STATE & SIGNAL_STATE_RXPE )
		{
			return;
		}
	}

	DbgWlPrint(B_WL_DBG_ERRMSG,"RX_PE timeout\r\n");
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WaitLoop_Waitus
// Description: usウエイト
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/15/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WaitLoop_Waitus( u32 us, void (*TimeoutFunc)(void*) )
{
	volatile u32 flag = TRUE;

	OS_SetAlarm( &wlMan->Alarm, OS_MicroSecondsToTicks(us), TimeoutFunc, (void*)&flag );

	while(flag){}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WaitLoop_Waitus
// Description: usウエイト
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/15/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WaitLoop_ClrAid(void)
{
	while( (*(vu16*)MREG_SIGNAL_STATE & SIGNAL_STATE_CCA) || 
		   (*(vu16*)MREG_MAC_STATE == 6) || (*(vu16*)MREG_MAC_STATE == 5) ||
		   (*(vu16*)MREG_MAC_STATE == 7) || (*(vu16*)MREG_MAC_STATE == 8) ) {}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WaitLoop_BbpAccess
// Description: BBPウエイト
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/15/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 WaitLoop_BbpAccess(void)
{
	u32 i;

	for( i = 0 ; i < 10240 ; i++ )
	{
		if( (*(vu16*)MREG_BBP_STS & SRLDEV_STS_BUSY) == 0 ) return 0;
	}

	DbgPuts("Check BBP Timeout\r");

	return 1;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WaitLoop_RfAccess
// Description: RFウエイト
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/15/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 WaitLoop_RfAccess(void)
{
	u32 i;

	for( i = 0 ; i < 10240 ; i++ )
	{
		if( (*(vu16*)MREG_RF_STS & SRLDEV_STS_BUSY) == 0 ) return 0;
	}

	DbgPuts("Check RF Timeout\r");

	return 1;
}
