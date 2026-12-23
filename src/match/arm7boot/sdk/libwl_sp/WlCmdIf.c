//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library コマンドインターフェース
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
//  09/02/2003	Seyama	 first
//
//======================== END OF FILE DESCRIPTION =============================
#define	__WLCMDIF_C_
#define	__INSYSROM__

#include "WlSys.h"
#include "DbgChar.h"

#include "WlLib.h"
#include "WlCmdIf.h"

#include "MLME.h"
#include "MA.h"
#include "ParamCmd.h"
#include "DevCmd.h"
//#include "SysCmd.h"


//-----------------------------------------------
// MLMEコマンドテーブル
//-----------------------------------------------
static const WLLIB_CMD_TBL WlibCmdTbl_MLME[] = {
#ifndef	SDK_SMALL_BUILD_WL
	{ MLME_RESET_REQ_MINSIZE   , MLME_RESET_CFM_MINSIZE   , MLME_ResetReqCmd       },
	{ MLME_PWRMGT_REQ_MINSIZE  , MLME_PWRMGT_CFM_MINSIZE  , MLME_PwrMgtReqCmd      },
	{ MLME_SCAN_REQ_MINSIZE    , MLME_SCAN_CFM_MINSIZE    , MLME_ScanReqCmd        },
	{ MLME_JOIN_REQ_MINSIZE    , MLME_JOIN_CFM_MINSIZE    , MLME_JoinReqCmd        },
	{ MLME_AUTH_REQ_MINSIZE    , MLME_AUTH_CFM_MINSIZE    , MLME_AuthReqCmd        },
	{ MLME_DEAUTH_REQ_MINSIZE  , MLME_DEAUTH_CFM_MINSIZE  , MLME_DeAuthReqCmd      },
	{ MLME_ASS_REQ_MINSIZE     , MLME_ASS_CFM_MINSIZE     , MLME_AssReqCmd         },
	{ MLME_REASS_REQ_MINSIZE   , MLME_REASS_CFM_MINSIZE   , MLME_ReAssReqCmd       },
	{ MLME_DISASS_REQ_MINSIZE  , MLME_DISASS_CFM_MINSIZE  , MLME_DisAssReqCmd      },
	{ MLME_START_REQ_MINSIZE   , MLME_START_CFM_MINSIZE   , MLME_StartReqCmd       },
	{ MLME_MEASCHAN_REQ_MINSIZE, MLME_MEASCHAN_CFM_MINSIZE, MLME_MeasChanReqCmd    },
#else
	{ MLME_RESET_REQ_MINSIZE   , MLME_RESET_CFM_MINSIZE   , MLME_ResetReqCmd       },
	{ MLME_PWRMGT_REQ_MINSIZE  , MLME_PWRMGT_CFM_MINSIZE  , MLME_PwrMgtReqCmd      },
	{ MLME_SCAN_REQ_MINSIZE    , MLME_SCAN_CFM_MINSIZE    , MLME_ScanReqCmd        },
	{ MLME_JOIN_REQ_MINSIZE    , MLME_JOIN_CFM_MINSIZE    , MLME_JoinReqCmd        },
	{ MLME_AUTH_REQ_MINSIZE    , MLME_AUTH_CFM_MINSIZE    , MLME_AuthReqCmd        },
	{ MLME_DEAUTH_REQ_MINSIZE  , MLME_DEAUTH_CFM_MINSIZE  , MLME_DeAuthReqCmd      },
	{ MLME_ASS_REQ_MINSIZE     , MLME_ASS_CFM_MINSIZE     , MLME_AssReqCmd         },
	{ CMD_RESERVED_REQ_MINSIZE , CMD_RESERVED_CFM_MINSIZE , CMD_ReservedReqCmd	   },
	{ CMD_RESERVED_REQ_MINSIZE , CMD_RESERVED_CFM_MINSIZE , CMD_ReservedReqCmd	   },
	{ MLME_START_REQ_MINSIZE   , MLME_START_CFM_MINSIZE   , MLME_StartReqCmd       },
	{ MLME_MEASCHAN_REQ_MINSIZE, MLME_MEASCHAN_CFM_MINSIZE, MLME_MeasChanReqCmd    },
#endif
};

//-----------------------------------------------
// MAコマンドテーブル
//-----------------------------------------------
static const WLLIB_CMD_TBL WlibCmdTbl_MA[] = {
	{ MA_DATA_REQ_MINSIZE      , MA_DATA_CFM_MINSIZE      , MA_DataReqCmd          },
	{ MA_KEYDATA_REQ_MINSIZE   , MA_KEYDATA_CFM_MINSIZE   , MA_KeyDataReqCmd       },
	{ MA_MP_REQ_MINSIZE        , MA_MP_CFM_MINSIZE        , MA_MpReqCmd            },
	{ MA_TESTDATA_REQ_MINSIZE  , MA_TESTDATA_CFM_MINSIZE  , MA_TestDataReqCmd      },
	{ MA_CLRDATA_REQ_MINSIZE   , MA_CLRDATA_CFM_MINSIZE   , MA_ClrDataReqCmd       },
};

//-----------------------------------------------
// パラメータ設定コマンドテーブル
//-----------------------------------------------
static const WLLIB_CMD_TBL WlibCmdTbl_PARAMSET[] = {
#ifndef	SDK_SMALL_BUILD_WL
	{ PARAMSET_ALL_REQ_MINSIZE           , PARAMSET_ALL_CFM_MINSIZE           , PARAMSET_AllReqCmd				},
	{ PARAMSET_MACADRS_REQ_MINSIZE       , PARAMSET_MACADRS_CFM_MINSIZE       , PARAMSET_MacAdrsReqCmd			},
	{ PARAMSET_RETRY_REQ_MINSIZE         , PARAMSET_RETRY_CFM_MINSIZE         , PARAMSET_RetryReqCmd			},
	{ PARAMSET_ENCH_REQ_MINSIZE          , PARAMSET_ENCH_CFM_MINSIZE          , PARAMSET_EnableChannelReqCmd	},
	{ PARAMSET_MODE_REQ_MINSIZE          , PARAMSET_MODE_CFM_MINSIZE          , PARAMSET_ModeReqCmd				},
	{ PARAMSET_RATE_REQ_MINSIZE          , PARAMSET_RATE_CFM_MINSIZE          , PARAMSET_RateReqCmd				},
	{ PARAMSET_WEPMODE_REQ_MINSIZE       , PARAMSET_WEPMODE_CFM_MINSIZE       , PARAMSET_WepModeReqCmd			},
	{ PARAMSET_WEPKEYID_REQ_MINSIZE      , PARAMSET_WEPKEYID_CFM_MINSIZE      , PARAMSET_WepKeyIdReqCmd			},
	{ PARAMSET_WEPKEY_REQ_MINSIZE        , PARAMSET_WEPKEY_CFM_MINSIZE        , PARAMSET_WepKeyReqCmd			},
	{ PARAMSET_BCN_TYPE_REQ_MINSIZE      , PARAMSET_BCN_TYPE_CFM_MINSIZE      , PARAMSET_BeaconTypeReqCmd		},
	{ PARAMSET_RES_BC_SSID_REQ_MINSIZE   , PARAMSET_RES_BC_SSID_CFM_MINSIZE   , PARAMSET_ResBcSsidReqCmd		},
	{ PARAMSET_BCN_LOST_REQ_MINSIZE      , PARAMSET_BCN_LOST_CFM_MINSIZE      , PARAMSET_BeaconLostThReqCmd		},
	{ PARAMSET_ACT_ZONE_REQ_MINSIZE      , PARAMSET_ACT_ZONE_CFM_MINSIZE      , PARAMSET_ActiveZoneReqCmd		},
	{ PARAMSET_SSID_MASK_REQ_MINSIZE     , PARAMSET_SSID_MASK_CFM_MINSIZE     , PARAMSET_SSIDMaskReqCmd			},
	{ PARAMSET_PREAMBLE_TYPE_REQ_MINSIZE , PARAMSET_PREAMBLE_TYPE_CFM_MINSIZE , PARAMSET_PreambleTypeReqCmd		},
	{ PARAMSET_AUTHALGO_REQ_MINSIZE      , PARAMSET_AUTHALGO_CFM_MINSIZE      , PARAMSET_AuthAlgoReqCmd			},
	{ PARAMSET_CCA_EDTH_REQ_MINSIZE      , PARAMSET_CCA_EDTH_CFM_MINSIZE      , PARAMSET_CCAModeEDThReqCmd		},
	{ PARAMSET_LIFE_TIME_REQ_MINSIZE     , PARAMSET_LIFE_TIME_CFM_MINSIZE     , PARAMSET_LifeTimeReqCmd			},
	{ PARAMSET_MAX_CONN_REQ_MINSIZE      , PARAMSET_MAX_CONN_CFM_MINSIZE      , PARAMSET_MaxConnReqCmd			},
	{ PARAMSET_MAIN_ANTENNA_REQ_MINSIZE  , PARAMSET_MAIN_ANTENNA_CFM_MINSIZE  , PARAMSET_MainAntennaReqCmd		},
	{ PARAMSET_DIVERSITY_REQ_MINSIZE     , PARAMSET_DIVERSITY_CFM_MINSIZE     , PARAMSET_DiversityReqCmd		},
	{ PARAMSET_BCNTXRXIND_REQ_MINSIZE    , PARAMSET_BCNTXRXIND_CFM_MINSIZE    , PARAMSET_BcnSendRecvIndReqCmd	},
#ifndef NIOUFW_WL_NO_NULLKEYMODE   /* nioufw: command added after the firmware WL */
	{ PARAMSET_NULLKEYMODE_REQ_MINSIZE   , PARAMSET_NULLKEYMODE_CFM_MINSIZE   , PARAMSET_NullKeyModeReqCmd	    },
#endif
#else
	{ PARAMSET_ALL_REQ_MINSIZE           , PARAMSET_ALL_CFM_MINSIZE           , PARAMSET_AllReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ PARAMSET_MODE_REQ_MINSIZE          , PARAMSET_MODE_CFM_MINSIZE          , PARAMSET_ModeReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ PARAMSET_LIFE_TIME_REQ_MINSIZE     , PARAMSET_LIFE_TIME_CFM_MINSIZE     , PARAMSET_LifeTimeReqCmd			},
	{ PARAMSET_MAX_CONN_REQ_MINSIZE      , PARAMSET_MAX_CONN_CFM_MINSIZE      , PARAMSET_MaxConnReqCmd			},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd              },
	{ PARAMSET_BCNTXRXIND_REQ_MINSIZE    , PARAMSET_BCNTXRXIND_CFM_MINSIZE    , PARAMSET_BcnSendRecvIndReqCmd	},
/* nioufw: command added after the firmware WL */
#endif
};

//-----------------------------------------------
// パラメータ設定コマンドテーブル 第２部
//-----------------------------------------------
static const WLLIB_CMD_TBL WlibCmdTbl_PARAMSET2[] = {
#ifndef	SDK_SMALL_BUILD_WL
	{ PARAMSET_BSSID_REQ_MINSIZE      , PARAMSET_BSSID_CFM_MINSIZE      , PARAMSET_BSSIDReqCmd          },
	{ PARAMSET_SSID_REQ_MINSIZE       , PARAMSET_SSID_CFM_MINSIZE       , PARAMSET_SSIDReqCmd           },
	{ PARAMSET_BCN_PERIOD_REQ_MINSIZE , PARAMSET_BCN_PERIOD_CFM_MINSIZE , PARAMSET_BeaconPeriodReqCmd   },
	{ PARAMSET_DTIM_PERIOD_REQ_MINSIZE, PARAMSET_DTIM_PERIOD_CFM_MINSIZE, PARAMSET_DTIMPeriodReqCmd     },
	{ PARAMSET_LSN_INT_REQ_MINSIZE    , PARAMSET_LSN_INT_CFM_MINSIZE    , PARAMSET_ListenIntervalReqCmd },
	{ PARAMSET_GAME_INFO_REQ_MINSIZE  , PARAMSET_GAME_INFO_CFM_MINSIZE  , PARAMSET_GameInfoReqCmd		},
#else
	{ CMD_RESERVED_REQ_MINSIZE        , CMD_RESERVED_CFM_MINSIZE        , CMD_ReservedReqCmd            },
	{ CMD_RESERVED_REQ_MINSIZE        , CMD_RESERVED_CFM_MINSIZE        , CMD_ReservedReqCmd            },
	{ CMD_RESERVED_REQ_MINSIZE        , CMD_RESERVED_CFM_MINSIZE        , CMD_ReservedReqCmd            },
	{ CMD_RESERVED_REQ_MINSIZE        , CMD_RESERVED_CFM_MINSIZE        , CMD_ReservedReqCmd            },
	{ CMD_RESERVED_REQ_MINSIZE        , CMD_RESERVED_CFM_MINSIZE        , CMD_ReservedReqCmd            },
	{ PARAMSET_GAME_INFO_REQ_MINSIZE  , PARAMSET_GAME_INFO_CFM_MINSIZE  , PARAMSET_GameInfoReqCmd		},
#endif
};

//-----------------------------------------------
// パラメータ取得コマンドテーブル
//-----------------------------------------------
static const WLLIB_CMD_TBL WlibCmdTbl_PARAMGET[] = {
#ifndef	SDK_SMALL_BUILD_WL
	{ PARAMGET_ALL_REQ_MINSIZE           , PARAMGET_ALL_CFM_MINSIZE           , PARAMGET_AllReqCmd				},
	{ PARAMGET_MACADRS_REQ_MINSIZE       , PARAMGET_MACADRS_CFM_MINSIZE       , PARAMGET_MacAdrsReqCmd			},
	{ PARAMGET_RETRY_REQ_MINSIZE         , PARAMGET_RETRY_CFM_MINSIZE         , PARAMGET_RetryReqCmd			},
	{ PARAMGET_ENCH_REQ_MINSIZE          , PARAMGET_ENCH_CFM_MINSIZE          , PARAMGET_EnableChannelReqCmd	},
	{ PARAMGET_MODE_REQ_MINSIZE          , PARAMGET_MODE_CFM_MINSIZE          , PARAMGET_ModeReqCmd				},
	{ PARAMGET_RATE_REQ_MINSIZE          , PARAMGET_RATE_CFM_MINSIZE          , PARAMGET_RateReqCmd				},
	{ PARAMGET_WEPMODE_REQ_MINSIZE       , PARAMGET_WEPMODE_CFM_MINSIZE       , PARAMGET_WepModeReqCmd			},
	{ PARAMGET_WEPKEYID_REQ_MINSIZE      , PARAMGET_WEPKEYID_CFM_MINSIZE      , PARAMGET_WepKeyIdReqCmd			},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ PARAMGET_BCN_TYPE_REQ_MINSIZE      , PARAMGET_BCN_TYPE_CFM_MINSIZE      , PARAMGET_BeaconTypeReqCmd		},
	{ PARAMGET_RES_BC_SSID_REQ_MINSIZE   , PARAMGET_RES_BC_SSID_CFM_MINSIZE   , PARAMGET_ResBcSsidReqCmd		},
	{ PARAMGET_BCN_LOST_REQ_MINSIZE      , PARAMGET_BCN_LOST_CFM_MINSIZE      , PARAMGET_BeaconLostThReqCmd		},
	{ PARAMGET_ACT_ZONE_REQ_MINSIZE      , PARAMGET_ACT_ZONE_CFM_MINSIZE      , PARAMGET_ActiveZoneReqCmd		},
	{ PARAMGET_SSID_MASK_REQ_MINSIZE     , PARAMGET_SSID_MASK_CFM_MINSIZE     , PARAMGET_SSIDMaskReqCmd			},
	{ PARAMGET_PREAMBLE_TYPE_REQ_MINSIZE , PARAMGET_PREAMBLE_TYPE_CFM_MINSIZE , PARAMGET_PreambleTypeReqCmd		},
	{ PARAMGET_AUTHALGO_REQ_MINSIZE      , PARAMGET_AUTHALGO_CFM_MINSIZE      , PARAMGET_AuthAlgoReqCmd			},
	{ PARAMGET_CCA_EDTH_REQ_MINSIZE      , PARAMGET_CCA_EDTH_CFM_MINSIZE      , PARAMGET_CCAModeEDThReqCmd		},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ PARAMGET_MAX_CONN_REQ_MINSIZE      , PARAMGET_MAX_CONN_CFM_MINSIZE      , PARAMGET_MaxConnReqCmd			},
	{ PARAMGET_MAIN_ANTENNA_REQ_MINSIZE  , PARAMGET_MAIN_ANTENNA_CFM_MINSIZE  , PARAMGET_MainAntennaReqCmd		},
	{ PARAMGET_DIVERSITY_REQ_MINSIZE     , PARAMGET_DIVERSITY_CFM_MINSIZE     , PARAMGET_DiversityReqCmd		},
	{ PARAMGET_BCNTXRXIND_REQ_MINSIZE    , PARAMGET_BCNTXRXIND_CFM_MINSIZE    , PARAMGET_BcnSendRecvIndReqCmd	},
#ifndef NIOUFW_WL_NO_NULLKEYMODE   /* nioufw: command added after the firmware WL */
	{ PARAMGET_NULLKEYMODE_REQ_MINSIZE   , PARAMGET_NULLKEYMODE_CFM_MINSIZE   , PARAMGET_NullKeyModeReqCmd	    },
#endif
#else
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ PARAMGET_MACADRS_REQ_MINSIZE       , PARAMGET_MACADRS_CFM_MINSIZE       , PARAMGET_MacAdrsReqCmd			},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ PARAMGET_ENCH_REQ_MINSIZE          , PARAMGET_ENCH_CFM_MINSIZE          , PARAMGET_EnableChannelReqCmd	},
	{ PARAMGET_MODE_REQ_MINSIZE          , PARAMGET_MODE_CFM_MINSIZE          , PARAMGET_ModeReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ PARAMGET_WEPMODE_REQ_MINSIZE       , PARAMGET_WEPMODE_CFM_MINSIZE       , PARAMGET_WepModeReqCmd			},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
/* nioufw: reserved slot of NullKeyMode, added with it */
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
#endif
};

//-----------------------------------------------
// パラメータ取得コマンドテーブル 第２部
//-----------------------------------------------
static const WLLIB_CMD_TBL WlibCmdTbl_PARAMGET2[] = {
#ifndef	SDK_SMALL_BUILD_WL
	{ PARAMGET_BSSID_REQ_MINSIZE      , PARAMGET_BSSID_CFM_MINSIZE      , PARAMGET_BSSIDReqCmd          },
	{ PARAMGET_SSID_REQ_MINSIZE       , PARAMGET_SSID_CFM_MINSIZE       , PARAMGET_SSIDReqCmd           },
	{ PARAMGET_BCN_PERIOD_REQ_MINSIZE , PARAMGET_BCN_PERIOD_CFM_MINSIZE , PARAMGET_BeaconPeriodReqCmd   },
	{ PARAMGET_DTIM_PERIOD_REQ_MINSIZE, PARAMGET_DTIM_PERIOD_CFM_MINSIZE, PARAMGET_DTIMPeriodReqCmd     },
	{ PARAMGET_LSN_INT_REQ_MINSIZE    , PARAMGET_LSN_INT_CFM_MINSIZE    , PARAMGET_ListenIntervalReqCmd },
	{ PARAMGET_GAME_INFO_REQ_MINSIZE  , PARAMGET_GAME_INFO_CFM_MINSIZE  , PARAMGET_GameInfoReqCmd		},
#else
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
	{ CMD_RESERVED_REQ_MINSIZE           , CMD_RESERVED_CFM_MINSIZE           , CMD_ReservedReqCmd				},
#endif
};

//-----------------------------------------------
// デバイスコマンドテーブル
//-----------------------------------------------
static const WLLIB_CMD_TBL WlibCmdTbl_DEV[] = {
	{ CMD_RESERVED_REQ_MINSIZE   , CMD_RESERVED_CFM_MINSIZE   , CMD_ReservedReqCmd    },
	{ DEV_SHUTDOWN_REQ_MINSIZE   , DEV_SHUTDOWN_CFM_MINSIZE   , DEV_ShutdownReqCmd    },
	{ DEV_IDLE_REQ_MINSIZE       , DEV_IDLE_CFM_MINSIZE       , DEV_IdleReqCmd        },
	{ DEV_CLASS1_REQ_MINSIZE     , DEV_CLASS1_CFM_MINSIZE     , DEV_Class1ReqCmd      },
	{ DEV_REBOOT_REQ_MINSIZE     , DEV_REBOOT_CFM_MINSIZE     , DEV_RebootReqCmd      },
	{ DEV_CLR_WLINFO_REQ_MINSIZE , DEV_CLR_WLINFO_CFM_MINSIZE , DEV_ClearWlInfoReqCmd },
	{ DEV_GET_VERINFO_REQ_MINSIZE, DEV_GET_VERINFO_CFM_MINSIZE, DEV_GetVerInfoReqCmd  },
	{ DEV_GET_WLINFO_REQ_MINSIZE , DEV_GET_WLINFO_CFM_MINSIZE , DEV_GetWlInfoReqCmd   },
	{ DEV_GET_STATE_REQ_MINSIZE  , DEV_GET_STATE_CFM_MINSIZE  , DEV_GetStateReqCmd    },
	{ DEV_TEST_SIGNAL_REQ_MINSIZE, DEV_TEST_SIGNAL_CFM_MINSIZE, DEV_TestSignalReqCmd  },
};


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RequestCmd
// Description: Wireless Libraryへのコマンド要求タスク (REQUEST_CMD_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/02/2003  Seyama  Procedure created
// 09/12/2003  Seyama  Cfm.header.codeをすぐに設定するように修正
// 03/01/2003  Seyama  タスク化
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void RequestCmdTask(void)
{
	LPCMDIF_MAN		pCmdIf = &wlMan->CmdIf;
	LPWORK_PARAM	pWork   = &wlMan->Work;
	WlCmdReq* pReq;
	WlCmdCfm* pCfm;
	LPWLLIB_CMD_TBL	pCmdTbl;
	u16	vCode,vCodeMax,err = 0;
	u16	currBusy = 0;

	// フラグチェック
	if( pCmdIf->Busy )
	{
		DbgPrint("CmdIf is busy(%x)\r\n",pCmdIf->Busy);
		return;
	}

	// コマンド取得
	pCmdIf->pCmd = (u8*)GetHeapBufHeadAdrs(&wlMan->HeapMan.RequestCmd);
	if( (u32)pCmdIf->pCmd == HEAPBUF_HEAD_NONE ) return;

//	DbgPrint("GetCmd=%08x\r\n",(u32)wlMan->CmdIf.pCmd);

	// アドレスの算出
	pReq = (WlCmdReq*)pCmdIf->pCmd;
	pCfm = (WlCmdCfm*)WL_CalcConfirmPointer(pReq);

	// コマンドコード出力
	DbgWlPrint(B_WL_DBG_CMD_CODE,"[%04x.req]",pReq->header.code);

	// Diag確認
	#ifndef	SDK_NOCHK_ERR_WL
	if( wlMan->Config.DiagResult )
	{
		currBusy = 0;
		pCfm->header.length = 1;
		pCfm->resultCode    = WL_CMDRES_REFUSE;
		goto end_of_command;
	}
	#endif

	// Debug
//	DbgPrint("[Cmd=%04x]",pReq->header.code);
//	OS_Printf("[Cmd=%04x]\r\n",pReq->header.code);

	// コマンドコードチェック
	if( pReq->header.code != pCfm->header.code )
	{
		#if	(DEBUG)
//		void DumpMemory( u8* pData, u32 Length, u32 type );
		DbgWlPrint(B_WL_DBG_CMDIF,"CmdIf[Code=%04x/%04x:Len=%u]err\r\n", pReq->header.code, pCfm->header.code,pReq->header.length);
//		DumpMemory((u8*)pReq,pReq->header.length+0x20,'W');
		#endif
		pCfm->resultCode = WL_CMDRES_CONFIRM_CODE_ERR;
		goto end_of_command;
	}

	// コマンドグループ
	switch(pReq->header.code & WL_CMDGCODE_MASK)
	{
	// MLME
	case	WL_CMDGCODE_MLME:	// For Debug
								DbgWlPutchar(B_WL_DBG_CMDIF,(WL_DBG_CMDIF_MLME));

								// 参照先設定
								currBusy = CMDBUSY_MLME;
								pCmdTbl  = (LPWLLIB_CMD_TBL)WlibCmdTbl_MLME;
								vCode    = pReq->header.code & WL_CMDSCODE_MASK;
								vCodeMax = MLME_REQ_NUM;

								// タスク、HeapMan設定済み？
								//if( (wlMan->Config.ParamFlag & PARAM_FLAG_DEV_IFC) == 0 ) err = WL_CMDRES_STATE_WRONG;

								// Request中?
								if( pCmdIf->Busy & CMDBUSY_MLME ) err = WL_CMDRES_REQUEST_BUSY;

								// ステートチェック
								else if( wlMan->Work.STA < STA_CLASS1 ) err = WL_CMDRES_STATE_WRONG;

								break;

	// MA
	case	WL_CMDGCODE_MA:		// For Debug
								DbgWlPutchar(B_WL_DBG_CMDIF,(WL_DBG_CMDIF_MA));

								// 参照先設定
								currBusy = CMDBUSY_MA;
								pCmdTbl  = (LPWLLIB_CMD_TBL)WlibCmdTbl_MA;
								vCode    = pReq->header.code & WL_CMDSCODE_MASK;
								vCodeMax = MA_REQ_NUM;

								// ステートチェック
								if( wlMan->Work.STA != STA_CLASS3 ) err = WL_CMDRES_STATE_WRONG;
								break;

	// PARAM
	case	WL_CMDGCODE_PARAM:	vCode    = pReq->header.code & WL_CMDSCODE_MASK;
								if( vCode < (WL_CMDCODE_PARAM_SET_BSSID & WL_CMDSCODE_MASK) )
								{
									// For Debug
									DbgWlPutchar(B_WL_DBG_CMDIF,(WL_DBG_CMDIF_PARAMSET));

									// ステートチェック
									if( wlMan->Work.STA < STA_IDLE ) err = WL_CMDRES_STATE_WRONG;

									// PARAMSET
									currBusy = CMDBUSY_PARAMSET;
									pCmdTbl  = (LPWLLIB_CMD_TBL)WlibCmdTbl_PARAMSET;
									//vCode   -= PARAMSET_STR_OFST;
									vCodeMax = PARAMSET_REQ_NUM;
								}
								else if( vCode < (WL_CMDCODE_PARAM_GET_ALL & WL_CMDSCODE_MASK) )
								{
									// For Debug
									DbgWlPutchar(B_WL_DBG_CMDIF,(WL_DBG_CMDIF_PARAMSET2));

									// ステートチェック
									if( wlMan->Work.STA != STA_CLASS3 ) err = WL_CMDRES_STATE_WRONG;

									// PARAMSET2
									currBusy = CMDBUSY_PARAMSET2;
									pCmdTbl  = (LPWLLIB_CMD_TBL)WlibCmdTbl_PARAMSET2;
									vCode   -= PARAMSET2_STR_OFST;
									vCodeMax = PARAMSET2_REQ_NUM;
								}
								else if( vCode < (WL_CMDCODE_PARAM_GET_BSSID & WL_CMDSCODE_MASK) )
								{
									// For Debug
									DbgWlPutchar(B_WL_DBG_CMDIF,(WL_DBG_CMDIF_PARAMGET));

									// ステートチェック
									if( wlMan->Work.STA < STA_IDLE ) err = WL_CMDRES_STATE_WRONG;

									// PARAMGET
									currBusy = CMDBUSY_PARAMGET;
									pCmdTbl  = (LPWLLIB_CMD_TBL)WlibCmdTbl_PARAMGET;
									vCode   -= PARAMGET_STR_OFST;
									vCodeMax = PARAMGET_REQ_NUM;
								}
								else
								{
									// For Debug
									DbgWlPutchar(B_WL_DBG_CMDIF,(WL_DBG_CMDIF_PARAMGET2));

									#ifndef	SDK_SMALL_BUILD_WL
									// ステートチェック
									if( wlMan->Work.STA < STA_IDLE ) err = WL_CMDRES_STATE_WRONG;

									// PARAMGET2
									currBusy = CMDBUSY_PARAMGET2;
									pCmdTbl  = (LPWLLIB_CMD_TBL)WlibCmdTbl_PARAMGET2;
									vCode   -= PARAMGET2_STR_OFST;
									vCodeMax = PARAMGET2_REQ_NUM;
									#else
									// 意図的にCMD_NOT_SUPPORTを発生させる
									vCode    = 1;
									vCodeMax = 0;
									#endif
								}
								break;

	// DEVICE
	case	WL_CMDGCODE_DEV:	// For Debug
								DbgWlPutchar(B_WL_DBG_CMDIF,(WL_DBG_CMDIF_DEVCMD));
								
								currBusy = CMDBUSY_DEV;
								pCmdTbl  = (LPWLLIB_CMD_TBL)WlibCmdTbl_DEV;
								vCode    = pReq->header.code & WL_CMDSCODE_MASK;
								vCodeMax = DEV_REQ_NUM;
								break;

	default:
		// For Debug
		DbgWlPutchar(B_WL_DBG_CMDIF,(WL_DBG_CMDIF_NOTCMD));
								
		// WL_CMDRES_NOT_SUPPORT
		vCode    = 1;
		vCodeMax = 0;
	}

	// コードチェック
	if( vCode > vCodeMax )
	{
		DbgWlPrint(B_WL_DBG_CMDIF,"CmdIf[code=%04x]err\r\n", pReq->header.code);
		err = WL_CMDRES_NOT_SUPPORT;
	}

	// レングスチェック
	else if( (pReq->header.length < pCmdTbl[vCode].RequestMinLength) ||
		(pCfm->header.length < pCmdTbl[vCode].ConfirmMinLength) )
	{
		DbgWlPrint(B_WL_DBG_CMDIF,"CmdIf[id=%04x:len=%d/%d:%d/%d]err\r\n", pReq->header.code,
			pReq->header.length, pCmdTbl[vCode].RequestMinLength,
			pCfm->header.length, pCmdTbl[vCode].ConfirmMinLength);
		err = WL_CMDRES_LENGTH_ERR;
	}

	// errチェック
	if( err )
	{
		DbgWlPrint(B_WL_DBG_CMDIF,"CmdIf[err=%04x]err\r\n", err);
		pCfm->header.length = 1;
		pCfm->resultCode    = err;
		goto end_of_command;
	}

/*	{
		void DumpMemory(u8*,u32,u32);
		Print("[Start]\r\n");
		DumpMemory((u8*)wlMan->CmdIf.pCmd,0x100,'W');
	}*/

	// 
	// コマンド実行
	// Busy
	pCmdIf->Busy |= currBusy;
	pCfm->resultCode   = (*pCmdTbl[vCode].pCmdFunc)(pReq,pCfm);

	// コマンド実行中？
	switch(pCfm->resultCode)
	{
	case	WL_CMDRES_OPERATING_MLME:	// MLMEの実行中
		#if(DEBUG)
		if( ((LPHEAPBUF_HEADER)pReq)->Flag != HEAPBUF_REQUEST_CMD )
		{
			DbgPrint("CmdIf HeapFlag(%x) err in MLME\r\n",((LPHEAPBUF_HEADER)pReq)->Flag);
		}
		#endif
		return;

	case	WL_CMDRES_OPERATING_MA:		// MAの実行中
		#if(DEBUG)
		if( ((LPHEAPBUF_HEADER)pReq)->Flag == HEAPBUF_REQUEST_CMD )
		{
			DbgPrint("CmdIf HeapFlag(%x) err in MA\r\n",((LPHEAPBUF_HEADER)pReq)->Flag);
		}
		#endif
		// フラグクリア
		pCmdIf->Busy &= ~currBusy;
		goto setup_next_command;

	#if	(DEBUG)
	default:
		if( pCfm->resultCode != WL_CMDRES_SUCCESS )
		{
			DbgWlPrint(B_WL_DBG_CMDIF,"CmdExec[id=%04x:result=%d]err\r\n", pReq->header.code,pCfm->resultCode);
		}
	#endif
	}


end_of_command:
	// フラグクリア
	pCmdIf->Busy &= ~currBusy;

	// 結果の通知
	SendMessageToWmDirect(&wlMan->HeapMan.RequestCmd,pCmdIf->pCmd);

setup_next_command:
	// まだコマンドはあるか？
	if( GetHeapBufCount(&wlMan->HeapMan.RequestCmd) != 0 )
	{
		AddTask( TASK_NORMAL_PRIORITY, REQUEST_CMD_TASK_ID );
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CMD_ReservedReqCmd
// Description: 予約コマンド
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 11/13/2003  Seyama   Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 CMD_ReservedReqCmd(WlCmdReq* pReqt, WlCmdCfm* pCfmt)
{
#pragma	unused(pReqt,pCfmt)
	return WL_CMDRES_NOT_SUPPORT;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SendMessageToWmDirect
// Description: 直接メッセージを送信。失敗時はキューイング。
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 03/01/2004  Seyama   Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void SendMessageToWmDirect(LPHEAPBUF_MAN pBufMan, void* pMsg)
{
	// コマンドコード出力
	DbgWlPrint(B_WL_DBG_CMD_CODE,"[%04x.cfm]\r\n",((WlCmdReq*)pMsg)->header.code);

	// 予約待ちがある場合は、後ろにつける
	if( GetHeapBufCount(&wlMan->HeapMan.ToWM) != 0 )
	{
		MoveHeapBuf( pBufMan, &wlMan->HeapMan.ToWM, pMsg );
		AddTask( TASK_NORMAL_PRIORITY, SEND_MSG_TASK_ID );
	}
	else
	{
		if( OS_SendMessage( wlMan->pSendMsgQueue, pMsg, OS_MESSAGE_NOBLOCK ) )
		{
			// 送信OK
			#if	(DEBUG)
			if( DeleteHeapBuf(pBufMan,pMsg) )
			{
				void DumpMemory(u8*,u32,u32);
				DumpMemory((u8*)pMsg,0x40,'W');
			}
			#else
			DeleteHeapBuf(pBufMan,pMsg);
			#endif
		}
		else
		{
			// 送信NG
			#if	(DEBUG)
	//		DbgPutDDO(DDO_HOST_IF,DDO_SENDOVF);
			#endif
			DbgPrint("Overflow send message\r\n");
			MoveHeapBuf( pBufMan, &wlMan->HeapMan.ToWM, pMsg );
		}
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SendMessageToWmTask
// Description: キューからメッセージを送信		(SEND_MSG_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 03/01/2004  Seyama   Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void SendMessageToWmTask(void)
{
	u16	*pMsg = (u16*)GetHeapBufHeadAdrs(&wlMan->HeapMan.ToWM);

	// メッセージがあるだけ送る
	while( (u32)pMsg != HEAPBUF_HEAD_NONE )
	{
		// メッセージ送信
		if( OS_SendMessage( wlMan->pSendMsgQueue, pMsg, OS_MESSAGE_NOBLOCK ) )
		{
			// 送信OK
			DeleteHeapBuf(&wlMan->HeapMan.ToWM,(LPHEAPBUF_HEADER)pMsg);
			pMsg = (u16*)GetHeapBufHeadAdrs(&wlMan->HeapMan.ToWM);
		}
		else
		{
			// 送信失敗
			break;
		}
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitializeCmdIf
// Description: Initialize Cmd I/F
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 09/04/2003  Seyama   Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitializeCmdIf(void)
{
//	DbgPuts(("Init Cmd I/F\r"));

	// 管理変数初期化
	wlMan->CmdIf.Busy = 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DumpCmdIfLengthLimit
// Description: 最大長の表示
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS:
//
// REVISION HISTORY:
// DATE:       NAME:    WHAT CHANGED:
// 08/03/2004  Seyama   Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#if	(DEBUG)
void DumpCmdIfLengthLimit(void);
void DumpCmdIfLengthLimit(void)
{
	u32	i;

	DbgPrint("MLME command\r\n");
	DbgPrint("CODE : REQ  : CFM\r\n");
	for( i = 0 ; i < sizeof(WlibCmdTbl_MLME)/sizeof(WLLIB_CMD_TBL) ; i++ )
	{
		DbgPrint("%04X : %04X :%04X\r\n", WL_CMDGCODE_MLME+i, WlibCmdTbl_MLME[i].RequestMinLength, WlibCmdTbl_MLME[i].ConfirmMinLength );
	}

	DbgPrint("MA command\r\n");
	DbgPrint("CODE : REQ  : CFM\r\n");
	for( i = 0 ; i < sizeof(WlibCmdTbl_MA)/sizeof(WLLIB_CMD_TBL) ; i++ )
	{
		DbgPrint("%04X : %04X :%04X\r\n", WL_CMDGCODE_MA+i, WlibCmdTbl_MA[i].RequestMinLength, WlibCmdTbl_MA[i].ConfirmMinLength );
	}

	DbgPrint("Set Param command\r\n");
	DbgPrint("CODE : REQ  : CFM\r\n");
	for( i = 0 ; i < sizeof(WlibCmdTbl_PARAMSET)/sizeof(WLLIB_CMD_TBL) ; i++ )
	{
		DbgPrint("%04X : %04X :%04X\r\n", WL_CMDGCODE_PARAM+i, WlibCmdTbl_PARAMSET[i].RequestMinLength, WlibCmdTbl_PARAMSET[i].ConfirmMinLength );
	}

	DbgPrint("Set Param2 command\r\n");
	DbgPrint("CODE : REQ  : CFM\r\n");
	for( i = 0 ; i < sizeof(WlibCmdTbl_PARAMSET2)/sizeof(WLLIB_CMD_TBL) ; i++ )
	{
		DbgPrint("%04X : %04X :%04X\r\n", WL_CMDGCODE_PARAM+0x40+i, WlibCmdTbl_PARAMSET2[i].RequestMinLength, WlibCmdTbl_PARAMSET2[i].ConfirmMinLength );
	}

	DbgPrint("Get Param command\r\n");
	DbgPrint("CODE : REQ  : CFM\r\n");
	for( i = 0 ; i < sizeof(WlibCmdTbl_PARAMGET)/sizeof(WLLIB_CMD_TBL) ; i++ )
	{
		DbgPrint("%04X : %04X :%04X\r\n", WL_CMDGCODE_PARAM+0x80+i, WlibCmdTbl_PARAMGET[i].RequestMinLength, WlibCmdTbl_PARAMGET[i].ConfirmMinLength );
	}

	DbgPrint("Get Param2 command\r\n");
	DbgPrint("CODE : REQ  : CFM\r\n");
	for( i = 0 ; i < sizeof(WlibCmdTbl_PARAMGET2)/sizeof(WLLIB_CMD_TBL) ; i++ )
	{
		DbgPrint("%04X : %04X :%04X\r\n", WL_CMDGCODE_PARAM+0xC0+i, WlibCmdTbl_PARAMGET2[i].RequestMinLength, WlibCmdTbl_PARAMGET2[i].ConfirmMinLength );
	}

	DbgPrint("DEVICE command\r\n");
	DbgPrint("CODE : REQ  : CFM\r\n");
	for( i = 0 ; i < sizeof(WlibCmdTbl_DEV)/sizeof(WLLIB_CMD_TBL) ; i++ )
	{
		DbgPrint("%04X : %04X :%04X\r\n", WL_CMDGCODE_DEV+i, WlibCmdTbl_DEV[i].RequestMinLength, WlibCmdTbl_DEV[i].ConfirmMinLength );
	}
}
#endif
