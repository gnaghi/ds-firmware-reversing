//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: STA,APリスト 定義ファイル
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
//  09/22/2002	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__WLSTALIST_H_
#define	__WLSTALIST_H_

//-------------------------------------------------
//  Need Include files
//-------------------------------------------------

//-------------------------------------------------
//  CAM 定義ラベル
//-------------------------------------------------
//-------------------------------------------------
//  STAリスト要素構造体
//-------------------------------------------------
typedef struct
{
	u16			state;
	u16			aid;

	u16			macAdrs[3];
	u16			rssi;

	u16			capaInfo;
	u16			authSeed;

	u16			supRateSet;
	u16			rsv;

	u16			lastSeqCtrl;
	u16			frameCount;

	u16			lifeTime;
	u16			maxLifeTime;

} WlStaElement;

//-----------------------------------------------------------
//  AP 要素 構造体
//-----------------------------------------------------------
typedef	struct
{
	u16	rssi;
	u16	channel;
	u16	capaInfo;
	u16	bssid[3];
	u16	ssidLength;
	u8	ssid[32];
	u16	beaconInterval;
	u16	lifeTime;
} WlApElement;

#endif	// __WLSTALIST_H_

