//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: TCP/IP‹¤’Ê’è‹`
//   _____________________________________________________________________
//  |                                                                     |
//  |  Copyright (C) 2002 Mitsumi electric co,. ltd. All Rights Reserved. |
//  |  This software contains the valuable trade secrets of Mitsumi.      |
//  |  The software is protected under copyright laws as an unpublished   |
//  |  work of Mitsumi. Notice is for informational purposes only and     |
//  |  does not imply publication. The user of this software may make     |
//  |  copies of the software for use with parts manufactured by Mitsumi  |
//  |  or under license from Mitsumi and for no other use.                |
//  |_____________________________________________________________________|
//
//  Manually generated revision history:
//  DATE:       NAME:     WHAT CHANGED:
//  05/14/2002	Sugiyama  Creation	
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__APP_TIMER_H_
#define	__APP_TIMER_H_

#ifdef	SDK_ARM7

#define APP_TM_SCMD_BTXT		0
#define APP_TM_MPTEST			1
#define APP_TM_MACTEST			2
#define	APP_TM_SYS				3

#define	APP_TM_TIMEOUT_NUM		4

#else

#define APP_TM_TMP				0
#define APP_TM_TMP2				1
#define APP_TM_TMP3				2
#define APP_TM_DISP				3
#define	APP_TM_TIME				4
#define	APP_TM_SYS				5
#define	APP_TM_HIFCFM			6
#define	APP_TM_PARAM_CNT		7

#define	APP_TM_TIMEOUT_NUM		8

#endif



//1ms
#ifdef	SDK_ARM7
#define APP_TM_MS(x)		(x)
//#define	APP_TM_COUNT		547
#else
#define APP_TM_MS(x)		(x)
//#define	APP_TM_COUNT		1047
#endif


void IntrAppTimer(void* arg);
void AppTMSetTimeOut(int nTimerID, u32 dwCounter, void (*pFunc)() );
void AppTMSetPeriod(int nTimerID, u32 dwCounter, void(*pFunc)() );
void AppTMStopTimeOut(int nTimerID);
void InitAppTimer(void);

//extern u32 AppTime;

#endif	//__TCPIP_H_