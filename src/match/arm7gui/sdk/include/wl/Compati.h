//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: IRIS-TEG ⇔ AGB 互換定義ファイル
//
//  Manually generated revision history:
//  DATE:       NAME:   WHAT CHANGED:
//  10/31/2003	Seyama	first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__COMPATI_H_
#define	__COMPATI_H_


//-------------------------------------------------
//  レジスタマップ
//-------------------------------------------------
#define	REG_EXMEMCNT_H		(HW_REG_BASE + 0x206)	// 外部メモリコントロール
#define REG_MAINPINTF       (HW_REG_BASE + 0x180)  // メインプロセッサインタフェース
#define REG_SUBPINTF        (HW_REG_BASE + 0x180)  // サブプロセッサインタフェース
#define REG_MAINP_FIFO_CNT  (HW_REG_BASE + 0x184)  // ＣＰＵ間ＦＩＦＯコントロール
#define REG_SEND_FIFO       (HW_REG_BASE + 0x188)      // 送信ＦＩＦＯ
#define REG_SPICNT          (HW_REG_BASE + 0x1c0)  // SPIコントロール
#define REG_SPIDATA         (HW_REG_BASE + 0x1c2)  // SPIデータ
#define REG_RECV_FIFO       (HW_REG_BASE + 0x100000)   // 受信ＦＩＦＯ
#define REG_VCOUNT          (HW_REG_BASE + 0x6)    // Ｖカウンタ

//-------------------------------------------------
//  ワイヤレス領域ウエイトコントロール
//-------------------------------------------------
#define	PHI33M_OUT_ENABLE	0x0080

#define	WLMEM0_1ST_9WAIT	0x0000
#define	WLMEM0_1ST_7WAIT	0x0001
#define	WLMEM0_1ST_5WAIT	0x0002
#define	WLMEM0_1ST_17WAIT	0x0003
#define	WLMEM0_2ND_5WAIT	0x0000
#define	WLMEM0_2ND_3WAIT	0x0004

#define	WLMEM1_1ST_9WAIT	0x0000
#define	WLMEM1_1ST_7WAIT	0x0008
#define	WLMEM1_1ST_5WAIT	0x0010
#define	WLMEM1_1ST_17WAIT	0x0018
#define	WLMEM1_2ND_9WAIT	0x0000
#define	WLMEM1_2ND_3WAIT	0x0020

//-------------------------------------------------
//  UART定義
//-------------------------------------------------
#ifdef	SDK_ARM7
#define REG_SIOCNT      (HW_REG_BASE + 0x128)  // シリアル通信コントロール
#define REG_SIODATA8    (HW_REG_BASE + 0x12a)  //  8bitシリアル通信データ
#define REG_SIODATA32   (HW_REG_BASE + 0x120)  // 32bitシリアル通信データ
#define REG_SIOMLT_SEND (HW_REG_BASE + 0x12a)  // マルチプレイＳＩＯ 送信データ
#define REG_SIOMLT_RECV (HW_REG_BASE + 0x120)  // マルチプレイＳＩＯ 受信データ
#define REG_SIOMULTI0   (HW_REG_BASE + 0x120)
#define REG_SIOMULTI1   (HW_REG_BASE + 0x122)
#define REG_SIOMULTI2   (HW_REG_BASE + 0x124)
#define REG_SIOMULTI3   (HW_REG_BASE + 0x126)
#define REG_RCNT        (HW_REG_BASE + 0x134)

#define OFFSET_REG_SIOCNT       0x128       // シリアル通信コントロール
#define OFFSET_REG_SIODATA8     0x12a       //  8bitシリアル通信データ
#define OFFSET_REG_SIODATA32    0x120       // 32bitシリアル通信データ
#define OFFSET_REG_SIOMLT_SEND  0x12a       // マルチプレイＳＩＯ 送信データ
#define OFFSET_REG_SIOMLT_RECV  0x120       // マルチプレイＳＩＯ 受信データ
#define OFFSET_REG_SIOMULTI0    0x120
#define OFFSET_REG_SIOMULTI1    0x122
#define OFFSET_REG_SIOMULTI2    0x124
#define OFFSET_REG_SIOMULTI3    0x126

/*------------------------------------------------------------------*/
/*                      ＳＩＯコントロール                          */
/*------------------------------------------------------------------*/

#define SIO_MODE_MASK           0x3000      // 通信モード
#define SIO_BAUD_RATE_MASK      0x0003      // ボーレート
#define SIO_ID_NO_MASK          0x0030      // 通信ＩＤ

#define SIO_MODE_SHIFT          12
#define SIO_BAUD_RATE_SHIFT     0
#define SIO_ID_NO_SHIFT         4

#define SIO_8BIT_MODE           0x0000      // ノーマル８ビット通信モード
#define SIO_32BIT_MODE          0x1000      // ノーマル３２ビット通信モード
#define SIO_MULTI_MODE          0x2000      // マルチプレイ通信モード
#define SIO_UART_MODE           0x3000      // ＵＡＲＴ通信モード

#define SIO_SCK_OUT             0x0000      // 外部クロック選択
#define SIO_SCK_IN              0x0001      // 内部クロック選択
#define SIO_IN_SCK_256K         0x0000      // 内部クロック ２５６ＫＨｚ選択
#define SIO_IN_SCK_2M           0x0002      //                  ２ＭＨｚ選択
#define SIO_ACK_RECV            0x0004      // 転送要求
#define SIO_ACK_SEND            0x0008      // 転送許可
#define SIO_9600_BPS            0x0000      // ボーレート ９６００ＢＰＳ
#define SIO_38400_BPS           0x0001      //          ３８４００ＢＰＳ
#define SIO_57600_BPS           0x0002      //          ５７６００ＢＰＳ
#define SIO_115200_BPS          0x0003      //        １１５２００ＢＰＳ
#define SIO_MULTI_CONNECT       0x0004      // マルチプレイ通信 接続中
#define SIO_MULTI_DISCONNECT    0x0000      //                  非接続
#define SIO_MULTI_PARENT        0x0008      // マルチプレイ通信 親接続
#define SIO_MULTI_CHILD         0x0000      //                  子接続
#define SIO_MULTI_SI            0x0004      // マルチプレイ通信 ＳＩ端子
#define SIO_MULTI_SD            0x0008      //                  ＳＤ端子
#define SIO_MULTI_BUSY          0x0080      // マルチプレイ通信中
#define SIO_CTS_ENABLE          0x0004      // ＵＡＲＴ送信可能信号  イネーブル
#define SIO_UART_7BIT           0x0000      // ＵＡＲＴ通信 データ長 ７ｂｉｔ
#define SIO_UART_8BIT           0x0080      //                       ８ｂｉｔ
#define SIO_ERROR               0x0040      // エラー検出
#define SIO_START               0x0080      // 転送スタート
#define SIO_ENABLE              0x0080      // ＳＩＯ許可
#define SIO_FIFO_ENABLE         0x0100      // ＦＩＦＯ イネーブル
#define SIO_PARITY_ENABLE       0x0200      // パリティ イネーブル
#define SIO_PARITY_EVEN         0x0000      // 偶数パリティ
#define SIO_PARITY_ODD          0x0008      // 奇数パリティ
#define SIO_TRANS_ENABLE        0x0400      // トランスミッタ イネーブル
#define SIO_TRANS_DATA_FULL     0x0010      // トランスミットデータ 満杯
#define SIO_RECV_ENABLE         0x0800      // レシーバ イネーブル
#define SIO_RECV_DATA_EMPTY     0x0020      // レシーブデータ 無し
#define SIO_IF_ENABLE           0x4000      // 割り込み要求 許可

#endif	// UART定義

//-------------------------------------------------
//  DMA Labels
//-------------------------------------------------
#define DMA_ENABLE              0x80000000  // ＤＭＡ許可
#define DMA_IF_ENABLE           0x40000000  // 割り込み要求 許可
#define DMA_TIMMING_IMM         0x00000000  // 直ちに起動
#define DMA_TIMMING_V_BLANK     0x10000000  // Ｖブランク起動
#define DMA_TIMMING_CARD        0x20000000  // カード
#define DMA_TIMMING_WIRELESS    0x30000000  // 無線通信
#define DMA_TIMMING_CARTRIDGE   0x30000000  // カートリッジ
#define DMA_16BIT_BUS           0x00000000  // バスサイズ１６Ｂｉｔ選択
#define DMA_32BIT_BUS           0x04000000  // バスサイズ３２Ｂｉｔ選択
#define DMA_CONTINUOUS_ON       0x02000000  // コンティニュアスモード ＯＮ
#define DMA_SRC_INC             0x00000000  // 転送元 インクリメント 選択
#define DMA_SRC_DEC             0x00800000  // 転送元 デクリメント   選択
#define DMA_SRC_FIX             0x01000000  // 転送元 固定 選択
#define DMA_DEST_INC            0x00000000  // 転送先 インクリメント 選択
#define DMA_DEST_DEC            0x00200000  // 転送先 デクリメント   選択
#define DMA_DEST_FIX            0x00400000  // 転送先 固定 選択
#define DMA_DEST_RELOAD         0x00600000  // 転送先 インクリメント/リロード 選択

//-------------------------------------------------
//  LCD関連
//-------------------------------------------------
#define BG_SC_PLTT_SHIFT        12
#define REG_BG2VOFS				(HW_REG_BASE + 0x1a)   // ＢＧ２Ｖオフセット

//-------------------------------------------------
// SPI コントロール
//-------------------------------------------------
#define SPI_SCK_MASK            0x0003      // シフトクロック

#define SPI_SCK_SHIFT           0

#define SPI_SCK_33K             0x0000      // シフトクロック ３３ＫＨｚ選択
#define SPI_SCK_66K             0x0001      //                ６６ＫＨｚ
#define SPI_SCK_131K            0x0002      //              １３１ＫＨｚ
#define SPI_SCK_262K            0x0003      //              ２６２ＫＨｚ
#define SPI_SCK_524K            0x0004      //              ５２４ＫＨｚ
#define SPI_SCK_1M              0x0005      //                  １ＭＨｚ
#define SPI_SCK_2M              0x0006      //                  ２ＭＨｚ
#define SPI_SCK_4M              0x0007      //                  ４ＭＨｚ

#define SPI_BUSY                0x0080      // ビジー
#define SPI_CONTINUOUS_ON       0x1000      // コンティニュアスモード ＯＮ
#define SPI_TARGET              0x2000      // 通信ターゲット指定
#define SPI_TARGET_PMIC         0x0000      // ＰＭＩＣ選択
#define SPI_TARGET_EEPROM       0x2000      // ＥＥＰＲＯＭ選択
#define SPI_IF_ENABLE           0x4000      // 割り込み要求 許可
#define SPI_ENABLE              0x8000      // ＳＰＩ許可

//----------------------------------------------------------------------
//                  メインプロセッサ インタフェース
//----------------------------------------------------------------------
#define MAINP_RECV_STATUS_MASK  0x000f      // 受信ステータス
#define MAINP_SEND_STATUS_MASK  0x0f00      // 送信ステータス

#define MAINP_RECV_STATUS_SHIFT 0
#define MAINP_SEND_STATUS_SHIFT 8

#define MAINP_SEND_IF           0x2000      // 割り込み要求送信
#define MAINP_RECV_IF_ENABLE    0x4000      // 割り込み要求受信 許可

#define MAINP_RECV_STATUS_0 (0x0001 << MAINP_RECV_STATUS_SHIFT)
#define MAINP_RECV_STATUS_1 (0x0002 << MAINP_RECV_STATUS_SHIFT)
#define MAINP_RECV_STATUS_2 (0x0004 << MAINP_RECV_STATUS_SHIFT)
#define MAINP_RECV_STATUS_3 (0x0008 << MAINP_RECV_STATUS_SHIFT)

#define RECV_MAINP_BUSY	MAINP_RECV_STATUS_0
#define RECV_MAINP_DRQ9	MAINP_RECV_STATUS_1
#define RECV_MAINP_DRQ7	MAINP_RECV_STATUS_2

#define RECV_MAINP_DRQ7END	MAINP_RECV_STATUS_2


#define MAINP_SEND_STATUS_0 (0x0001 << MAINP_SEND_STATUS_SHIFT)
#define MAINP_SEND_STATUS_1 (0x0002 << MAINP_SEND_STATUS_SHIFT)
#define MAINP_SEND_STATUS_2 (0x0004 << MAINP_SEND_STATUS_SHIFT)
#define MAINP_SEND_STATUS_3 (0x0008 << MAINP_SEND_STATUS_SHIFT)

#define SEND_SUBP_BUSY	MAINP_SEND_STATUS_0
#define SEND_SUBP_DRQ9	MAINP_SEND_STATUS_1
#define SEND_SUBP_DRQ7	MAINP_SEND_STATUS_2

#define SEND_SUBP_DRQ9END	MAINP_SEND_STATUS_1


//----------------------------------------------------------------------
//                  サブプロセッサ インタフェース
//----------------------------------------------------------------------

#define SUBP_RECV_STATUS_MASK   0x000f      // 受信ステータス
#define SUBP_SEND_STATUS_MASK   0x0f00      // 送信ステータス

#define SUBP_RECV_STATUS_SHIFT  0
#define SUBP_SEND_STATUS_SHIFT  8

#define SUBP_SEND_IF            0x2000      // 割り込み要求送信
#define SUBP_RECV_IF_ENABLE     0x4000      // 割り込み要求受信 許可
#define SUBP_ENABLE             0x8000      // サブプロセッサ イネーブル（削除予定）

#define SUBP_RECV_STATUS_0 (0x0001 << SUBP_RECV_STATUS_SHIFT)
#define SUBP_RECV_STATUS_1 (0x0002 << SUBP_RECV_STATUS_SHIFT)
#define SUBP_RECV_STATUS_2 (0x0004 << SUBP_RECV_STATUS_SHIFT)
#define SUBP_RECV_STATUS_3 (0x0008 << SUBP_RECV_STATUS_SHIFT)

#define RECV_SUBP_BUSY SUBP_RECV_STATUS_0
#define RECV_SUBP_DRQ9 SUBP_RECV_STATUS_1
#define RECV_SUBP_DRQ7 SUBP_RECV_STATUS_2

#define RECV_SUBP_DRQ9END SUBP_RECV_STATUS_1


#define SUBP_SEND_STATUS_0 (0x0001 << SUBP_SEND_STATUS_SHIFT)
#define SUBP_SEND_STATUS_1 (0x0002 << SUBP_SEND_STATUS_SHIFT)
#define SUBP_SEND_STATUS_2 (0x0004 << SUBP_SEND_STATUS_SHIFT)
#define SUBP_SEND_STATUS_3 (0x0008 << SUBP_SEND_STATUS_SHIFT)

#define SEND_MAINP_BUSY SUBP_SEND_STATUS_0
#define SEND_MAINP_DRQ9 SUBP_SEND_STATUS_1
#define SEND_MAINP_DRQ7 SUBP_SEND_STATUS_2

#define SEND_MAINP_DRQ7END SUBP_SEND_STATUS_2


//----------------------------------------------------------------------
//                  メイン通信プロセッサＦＩＦＯ コントロール
//----------------------------------------------------------------------
#define MPFIFO_SEND_EMPTY       0x0001      // 送信ＦＩＦＯ エンプティ
#define MPFIFO_SEND_FULL        0x0002      //              フル
#define MPFIFO_SEND_IF_ENABLE   0x0004      //              割り込み要求 許可
#define MPFIFO_SEND_CLEAR       0x0008      //              クリア
#define MPFIFO_RECV_EMPTY       0x0100      // 受信ＦＩＦＯ エンプティ
#define MPFIFO_RECV_FULL        0x0200      //              フル
#define MPFIFO_RECV_IF_ENABLE   0x0400      //              割り込み要求 許可
#define MPFIFO_ENABLE           0x8000      // Ｉ／ＯプロセッサＦＩＦＯ イネーブル

//----------------------------------------------------------------------
//                  キー
//----------------------------------------------------------------------
#define ALL_KEY_MASK            0x03ff      // 全てのキー


#endif	// __COMPATI_H_
