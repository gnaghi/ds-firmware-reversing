//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library 変数 定義ファイル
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
//  08/28/2003	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__WLPARAM_H_
#define	__WLPARAM_H_

//--------------------------
//  Wireless Library 変数構造体
//--------------------------
typedef	struct
{
	//----------------------------
	//  Task関連変数
	//----------------------------
	struct
	{
		// 不要なインクルードファイルを
		// 読まないようにするため手動にて設定する
		// 最終的に固定値の予約領域
		u8			rsv[20+4*3+8*32];
	} taskMan;

	//----------------------------
	//  HeapBuf関連変数
	//----------------------------
	struct
	{
		// 不要なインクルードファイルを
		//読まないようにするため手動にて設定する
		// 最終的に固定値の予約領域
		u8			rsv[12*16+4*3+4*2];
	} heapMan;

	//----------------------------
	//  関数テーブル
	//----------------------------
//	struct
//	{
//	} funcTbl;

	u8	params[4];
} WlMan;

#endif	// __WLPARAM_H_

