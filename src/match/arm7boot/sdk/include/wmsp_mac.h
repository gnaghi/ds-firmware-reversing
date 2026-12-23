/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     wmsp_mac.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: wmsp_mac.h,v $
  Revision 1.7  2006/01/18 02:12:40  kitase_hirotake
  do-indent

  Revision 1.6  2005/02/28 05:26:35  yosizaki
  do-indent.

  Revision 1.5  2004/09/15 08:10:23  seiki_masashi
  SDK_VERSION_WL >= 19800 への対応

  Revision 1.4  2004/09/15 06:22:35  seiki_masashi
  Null応答の判別のために必要な定数・構造体定義を追加

  Revision 1.3  2004/09/01 07:55:47  seiki_masashi
  MAC 関係の定数の集約

  Revision 1.2  2004/09/01 02:57:57  seiki_masashi
  MREG_KEYOUT_ADRS の追加

  Revision 1.1  2004/08/31 09:23:23  seiki_masashi
  wmsp_mac.h の追加


  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef LIBRARIES_WM_ARM7_WMSP_MAC_H__
#define LIBRARIES_WM_ARM7_WMSP_MAC_H__

#ifdef  __cplusplus
extern "C" {
#endif

/*===========================================================================*/

/*---------------------------------------------------------------------------*
    定数定義
 *---------------------------------------------------------------------------*/

#ifndef HW_WIRELESS_INTF0
#define HW_WIRELESS_INTF0       0x04800000
#endif
#ifndef HW_WIRELESS_INTF1
#define HW_WIRELESS_INTF1       0x04808000
#endif
#ifndef MAC_REG_BASE
#define MAC_REG_BASE            (HW_WIRELESS_INTF1)
#endif
#ifndef MAC_MEM_BASE
#define MAC_MEM_BASE            (HW_WIRELESS_INTF0 + 0x4000)
#endif
#define OFST_MREG_KEYIN_ADRS    0x094  // KEYデータキュー入力アドレス
#define OFST_MREG_KEYOUT_ADRS   0x098  // KEYデータキュー出力アドレス
#define MREG_KEYIN_ADRS         (MAC_REG_BASE + OFST_MREG_KEYIN_ADRS)   // KEYデータキュー入力アドレス
#define MREG_KEYOUT_ADRS        (MAC_REG_BASE + OFST_MREG_KEYOUT_ADRS)  // KEYデータキュー出力アドレス

#define OFST_MREG_TMPTT_ACT_TIME    0x124
#define MREG_TMPTT_ACT_TIME         (MAC_REG_BASE + OFST_MREG_TMPTT_ACT_TIME)
#define OFST_MREG_TBTT_ACT_TIME     0x128
#define MREG_TBTT_ACT_TIME          (MAC_REG_BASE + OFST_MREG_TBTT_ACT_TIME)
#define OFST_MREG_RF_WAKEUP_TIME    0x150
#define MREG_RF_WAKEUP_TIME         (MAC_REG_BASE + OFST_MREG_RF_WAKEUP_TIME)

#define OFST_MREG_TSF               0x0F8       // TSFタイマ値
#define OFST_MREG_TSF0              0x0F8       // TSFタイマ値０
#define OFST_MREG_TSF1              0x0FA       // TSFタイマ値１
#define OFST_MREG_TSF2              0x0FC       // TSFタイマ値２
#define OFST_MREG_TSF3              0x0FE       // TSFタイマ値３
#define MREG_TSF                    (MAC_REG_BASE + OFST_MREG_TSF)      // TSFタイマ値
#define MREG_TSF0                   (MAC_REG_BASE + OFST_MREG_TSF0)     // TSFタイマ値０
#define MREG_TSF1                   (MAC_REG_BASE + OFST_MREG_TSF1)     // TSFタイマ値１
#define MREG_TSF2                   (MAC_REG_BASE + OFST_MREG_TSF2)     // TSFタイマ値２
#define MREG_TSF3                   (MAC_REG_BASE + OFST_MREG_TSF3)     // TSFタイマ値３

#define GetMacRxAdrs(_x_)           (MAC_MEM_BASE + ((u32)(_x_) * 2))

#define RXSTS_TX_KEY                (0x0001 << 14)      // KeyData送信(ファーム設定)
#define RXSTS_POLLED_MP             (0x0001 << 13)      // PolledMPSeq(ファーム設定)
#define RXSTS_KEY_IN                (0x0001 << 12)      // KeyIn状態(ファーム設定)
#define RXSTS_KEY_OUT               (0x0001 << 11)      // KeyOut状態(ファーム設定)


#if SDK_VERSION_WL < 19800             // 1.98.00 以上の場合はこれらの定義情報は必要ない

/*---------------------------------------------------------------------------*
    型定義
 *---------------------------------------------------------------------------*/

//-------------------------------------------------
//  MAC作業ヘッダ
//-------------------------------------------------
typedef union
{
    //------------
    // 送信
    //------------
    struct
    {
        u16     Status;
        u16     Status2;
        u16     rsv_RetryCount;
        u16     rsv_AppRate;
        u16     Service_Rate;
        u16     MPDU;                  // 送信時：Dot11Header + FrameBody + FCS
    }
    Tx;

    //------------
    // 受信
    //------------
    struct
    {
        u16     Status;
        u16     NextBnry;              // ErrStatus,MPACK_TimeStamp
        u16     TimeStamp;             // TimeStamp
        u16     Service_Rate;          // Servive <- RSSI
        u16     MPDU;                  // 受信時：Dot11Header + FrameBody
        u16     rsv_RSSI;
    }
    Rx;
}
MAC_HEADER, *LPMAC_HEADER;

//-------------------------------------------------
//  Definition of Frame Control
//-------------------------------------------------
typedef union
{
    u16     Data;
    struct
    {
        u16     Version:2;
        u16     Type:2;
        u16     SubType:4;
        u16     ToDS:1;
        u16     FromDS:1;
        u16     MoreFrag:1;
        u16     Retry:1;
        u16     PowerMan:1;
        u16     MoreData:1;
        u16     WEP:1;
        u16     Order:1;
    }
    Bit;
}
FRAME_CTRL, *LPFRAME_CTRL;

//-------------------------------------------------
//  Definition of Sequence Control
//-------------------------------------------------
typedef union
{
    u16     Data;
    struct
    {
        u16     FragNum:4;
        u16     SeqNum:12;
    }
    Bit;
}
SEQ_CTRL, *LPSEQ_CTRL;

//------------------------
//  DATA HEADER
//------------------------
typedef struct
{
    FRAME_CTRL FrameCtrl;
    u16     DurationID;
    u16     Adrs1[3];
    u16     Adrs2[3];
    u16     Adrs3[3];
    SEQ_CTRL SeqCtrl;
}
DATA_HEADER, *LPDATA_HEADER;

typedef struct
{
    MAC_HEADER MacHeader;
    DATA_HEADER Dot11Header;
    u8      Body[4];
}
RXFRM_MAC, *LPRXFRM_MAC;

#endif // SDK_VERSION_WL < 19800

/*===========================================================================*/

#ifdef  __cplusplus
}       /* extern "C" */
#endif

#endif /* LIBRARIES_WM_ARM7_WMSP_MAC_H__ */

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
