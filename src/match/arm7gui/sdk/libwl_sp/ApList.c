//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library APリスト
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
//  09/18/2003	Seyama	 first
//
//======================== END OF FILE DESCRIPTION =============================
#define	__APLIST_C_
#define	__INSYSROM__

#include "WlSys.h"
#include "TaskMan.h"

#include "WlLib.h"
#include "WlNic.h"
#include "ApList.h"

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                       AP List Functions
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: UpdateApList
// Description: APリストの更新
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void UpdateApList( u16 channel, LPBEACON_FRAME pFrm, LPSSID_ELEMENT pSSID )
{
	LPAP_LIST	pApList = wlMan->ApList;
	u32	i,j;
	u32	free0,free1,life1;

	if( WL_ReadByte(&pSSID->Length) > MAX_SSID_LENGTH )
	{
		DbgPrint("[UpApSSIDErr:%08x:%u]\r\n",(u32)pSSID,WL_ReadByte(&pSSID->Length));
//		DumpMemory((u8*)pFrm,0x80,'W');
		return;
	}

	// 既存のBSS検索
	free0 = MAX_APLIST_NUM;
	free1 = MAX_APLIST_NUM;
	life1 = MAX_APLIST_LIFETIME;
	for( i = 0 ; i < MAX_APLIST_NUM ; i++, pApList++ )
	{
		// RSSIが0は未使用テーブル
		if( pApList->rssi != 0 )
		{
			if( MatchMacAdrs( pApList->bssid, pFrm->Dot11Header.BSSID ) )
			{
				goto write_ap_list;
			}
			else if( pApList->lifeTime < life1 )
			{
				life1 = pApList->lifeTime;
				free1 = i;
			}
		}
		else
		{
			free0 = i;
		}
	}

	// 新規登録できる?
	if( free0 != MAX_APLIST_NUM ) i = free0;
	
	// 古いBSSを上書き?
	else if( free1 != MAX_APLIST_NUM ) i = free1;

	// 書き込めない
	else return;

write_ap_list:
	pApList = &wlMan->ApList[i];

	// Clear Element
    WLLIB_DmaClear16((u32)pApList, sizeof(AP_LIST));

	// AP Listに書き込み
	pApList->lifeTime   = MAX_APLIST_LIFETIME;
	pApList->rssi       = LoadLow(&pFrm->MacHeader.Rx.rsv_RSSI);
	pApList->channel    = channel;
	WSetMacAdrs1(pApList->bssid,pFrm->Dot11Header.BSSID);
	pApList->ssidLength = WL_ReadByte(&pSSID->Length);
	for( j = 0 ; j < pApList->ssidLength ; j++ )
	{
		WL_WriteByte(&pApList->ssid[j], WL_ReadByte(&pSSID->SSID[j]));
	}
	pApList->beaconInterval = pFrm->Body.BeaconInterval;
	pApList->capaInfo       = pFrm->Body.CapaInfo.Data;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitApList
// Description: APリストの初期化
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitApList(void)
{
	WLLIB_DmaClear16((u32)wlMan->ApList, sizeof(AP_LIST)*MAX_APLIST_NUM);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: UpdateApListTask
// Description: APリストのLifeTimeチェック		(UPDATE_APLIST_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void UpdateApListTask(void)
{
	LPAP_LIST	pApList = wlMan->ApList;
	u32	i;

	for( i = 0 ; i < MAX_APLIST_NUM ; i++ )
	{
		if( pApList->lifeTime != 0 )
		{
			if( --pApList->lifeTime == 0 )
			{
				// リストから削除
				pApList->rssi = 0;
			}
		}
	}
}
