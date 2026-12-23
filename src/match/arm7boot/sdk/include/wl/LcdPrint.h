//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION:画面文字出力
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
//  DATE:       NAME:     WHAT CHANGED:
//  07/04/2003	Sugiyama  first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__LCD_PRINT_H_
#define	__LCD_PRINT_H_

#include "Font.h"

#define LCD_RAM_STR_ADRS	LCD_SHARE_MEM_ADRS
#define	LCD_RAM_SIZE		LCD_SHARE_MEM_SIZE

#define	LCD_BG1_SCR_ADRS	(LCD_RAM_STR_ADRS)			//シリアル出力の表示 size=0x1000
#define	LCD_BG1_VOFS		(LCD_RAM_STR_ADRS+0x1000)	//0x1000-0x1003 シリアル出力表示のスクロール

//---------------------------------------
//  バッファ構造
//---------------------------------------
#define	reg_serlcd_bnry		*(vu16*)(LCD_BG1_SCR_ADRS+0)
#define	reg_serlcd_curr		*(vu16*)(LCD_BG1_SCR_ADRS+32)		// キャッシュ境界合せ
#define	reg_serlcd_buf		((vu16*)(LCD_BG1_SCR_ADRS+32+32))	// キャッシュ境界合せ

#define	SERLCD_BUFSIZE		0x2000
#define	SERLCD_BNRY_MASK	(SERLCD_BUFSIZE/2-1)
#define	SERLCD_CURR_MASK	(SERLCD_BUFSIZE/2-1)


//---------------------------------------
//  Global Function
//---------------------------------------
#ifdef	SDK_ARM7

void InitializeLcdPrint(void);
void LcdBg1PutChar(u8 pltt, int ch);
void LcdBg1Puts(u8 pltt, char * pStr);
void LcdBg1Print(u8 pltt, const char *fmt, ...);

#else

void LcdBg0Print(u8 x,u8 y,u8 pltt, const char *fmt, ...);
void LcdBg0Clear(u8 pltt);
void LcdBg2Print(u8 x,u8 y,u8 pltt, const char *fmt, ...);
void LcdBg2Clear(u8 pltt);
void SubLcdBg0Print(u8 x,u8 y,u8 pltt, const char *fmt, ...);
void SubLcdBg0Clear(u8 pltt);

typedef struct
{
	u16 x;//	:6;
	u16 y;//	:6;
	u16 pltt;//:4;
}LCD_BG_PRINT_PARA;

extern LCD_BG_PRINT_PARA LcdBg0PrintPara;
extern LCD_BG_PRINT_PARA LcdBg2PrintPara;
extern LCD_BG_PRINT_PARA SubLcdBg0PrintPara;

#endif


#ifdef	SDK_ARM7
#define BG_SC_PLTT_SHIFT        12
#endif

#endif //__LCD_PRINT_H_