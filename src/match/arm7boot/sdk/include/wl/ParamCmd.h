//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library パラメータコマンド 定義ファイル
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
//  09/03/2003	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__PARAMCMD_H_
#define	__PARAMCMD_H_

//-----------------------------------------------
// パラメータ設定コマンド関数
//-----------------------------------------------
u16 PARAMSET_AllReqCmd           (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_MacAdrsReqCmd       (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_RetryReqCmd         (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_EnableChannelReqCmd (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_ModeReqCmd          (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_RateReqCmd          (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_WepModeReqCmd       (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_WepKeyIdReqCmd      (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_WepKeyReqCmd        (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_BeaconTypeReqCmd    (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_ResBcSsidReqCmd     (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_BeaconLostThReqCmd  (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_ActiveZoneReqCmd    (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_SSIDMaskReqCmd      (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_PreambleTypeReqCmd  (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_AuthAlgoReqCmd      (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_CCAModeEDThReqCmd   (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_LifeTimeReqCmd      (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_MaxConnReqCmd       (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16	PARAMSET_MainAntennaReqCmd   (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_DiversityReqCmd     (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_BcnSendRecvIndReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_NullKeyModeReqCmd   (WlCmdReq* pReqt, WlCmdCfm* pCfmt);

//-----------------------------------------------
// パラメータ設定コマンド関数 第２部
//-----------------------------------------------
u16 PARAMSET_BSSIDReqCmd          (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_SSIDReqCmd           (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_BeaconPeriodReqCmd   (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_DTIMPeriodReqCmd     (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_ListenIntervalReqCmd (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMSET_GameInfoReqCmd       (WlCmdReq* pReqt, WlCmdCfm* pCfmt);

//-----------------------------------------------
// パラメータ取得コマンド関数
//-----------------------------------------------
u16 PARAMGET_AllReqCmd           (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_MacAdrsReqCmd       (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_RetryReqCmd         (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_EnableChannelReqCmd (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_ModeReqCmd          (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_RateReqCmd          (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_WepModeReqCmd       (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_WepKeyIdReqCmd      (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_WepKeyReqCmd        (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_BeaconTypeReqCmd    (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_ResBcSsidReqCmd     (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_BeaconLostThReqCmd  (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_ActiveZoneReqCmd    (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_SSIDMaskReqCmd      (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_PreambleTypeReqCmd  (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_AuthAlgoReqCmd      (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_CCAModeEDThReqCmd   (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_MaxConnReqCmd       (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16	PARAMGET_MainAntennaReqCmd   (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_DiversityReqCmd     (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_BcnSendRecvIndReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_NullKeyModeReqCmd   (WlCmdReq* pReqt, WlCmdCfm* pCfmt);

//-----------------------------------------------
// パラメータ取得コマンド関数 第２部
//-----------------------------------------------
u16 PARAMGET_BSSIDReqCmd          (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_SSIDReqCmd           (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_BeaconPeriodReqCmd   (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_DTIMPeriodReqCmd     (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_ListenIntervalReqCmd (WlCmdReq* pReqt, WlCmdCfm* pCfmt);
u16 PARAMGET_GameInfoReqCmd       (WlCmdReq* pReqt, WlCmdCfm* pCfmt);

#endif	// __PARAMCMD_H_

