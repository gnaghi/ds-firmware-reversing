//====================================================================
//          mi_card.h
//            カード関数
//
//          Copyright (C) 2004 NINTENDO Co.,Ltd.
//====================================================================
#ifndef NITRO_MI_CARD_H
#define NITRO_MI_CARD_H


#ifdef __cplusplus
extern "C" {
#endif



// カードアクセス・コントロールレジスタ構造体
typedef struct {
    u16 latency1:13;        // レイテンシ１のサイクル数
    u16 dataScramble_on:1;  // データスクランブル ＯＮ
    u16 scrambleUnit_on:1;  // スクランブル回路 ＯＮ
    u16 initScramblePN:1;   // スクランブルＰＮデータ初期化

    u16 latency2:6;         // レイテンシ２のサイクル数
    u16 cmdScramble_on:1;   // コマンドスクランブル ＯＮ
    u16 dataReady:1;        // データ レディ

    u16 pages:3;            // ページ数
    u16 clockType:1;        // クロックタイプ（１５０ｎｓ／２４０ｎｓ）
    u16 clockInLatency:1;   // レイテンシ期間にクロック供給
    u16 reset:1;            // リセット信号
    u16 accessMode:1;       // アクセスモード
    u16 start:1;            // スタート
} CardCnt;


// カードコントロール・パラメータ構造体
typedef struct {
    u32 dmaNo;              // DMA番号
    u32 cardCnt;            // カードコントロール
    u32 op[2];              // コマンド
} CardCtrlParam;


// カード割り込み関数型宣言
typedef void (* CardIntrFuncp)(void);

// カード割り込みワーク構造体
typedef struct {
    const u8   *romp;               // ROMアドレス
          u8   *ramp;               // RAMアドレス
    s32  restSize;                  // 残りサイズ
    CardCtrlParam  param;           // カードアクセス・パラメータ構造体
} CardIntrWork;



//----------------------------------------------------------------------
//     					カードID読み込み（同期）
//----------------------------------------------------------------------

u32 MI_ReadCardID(void);
u32 MI_LockReadCardID(u32 lockID);

//----------------------------------------------------------------------
//     					カードページ読み込み（同期）
//----------------------------------------------------------------------

void MI_ReadCard(u32 dmaNo, const void *romp, void *ramp, u32 size);
void MI_LockReadCard(u32 lockID, u32 dmaNo, const void *romp, void *ramp, u32 size);

//----------------------------------------------------------------------
//     					カードデータ読み込み（非同期）
//----------------------------------------------------------------------

void MI_ReadCardAsync(u32 dmaNo, const void *romp, void *ramp, u32 size);
void MI_LockReadCardAsync(u32 lockID, u32 dmaNo, const void *romp, void *ramp, u32 size);

//----------------------------------------------------------------------
//     					カードデータ読み込み終了待ち （非同期）
//----------------------------------------------------------------------

void MI_WaitReadCardAsync(void);
void MI_WaitLockReadCardAsync(u32 lockID);


//----------------------------------------------------------------------
//                  カードＤＭＡ
//----------------------------------------------------------------------

#define MI_DMA_ENABLE              (1UL << REG_MI_DMA0CNT_E_SHIFT)     // ＤＭＡ許可
#define MI_DMA_IF_ENABLE           (1UL << REG_MI_DMA0CNT_I_SHIFT)     // 割り込み要求 許可


#ifdef SDK_ARM9
#  define MI_DMA_TIMING_MASK         (REG_MI_DMA0CNT_MODE_MASK)          // 開始タイミングフィールドのマスク
#  define MI_DMA_TIMING_SHIFT        (REG_MI_DMA0CNT_MODE_SHIFT)         // 開始タイミングフィールドのシフト数
#  define MI_DMA_TIMING_IMM          (0UL << REG_MI_DMA0CNT_MODE_SHIFT)  // 直ちに起動
#  define MI_DMA_TIMING_V_BLANK      (1UL << REG_MI_DMA0CNT_MODE_SHIFT)  // Ｖブランク起動
#  define MI_DMA_TIMING_H_BLANK      (2UL << REG_MI_DMA0CNT_MODE_SHIFT)  // Ｈブランク起動
#  define MI_DMA_TIMING_DISP         (3UL << REG_MI_DMA0CNT_MODE_SHIFT)  // 表示同期
#  define MI_DMA_TIMING_DISP_MMEM    (4UL << REG_MI_DMA0CNT_MODE_SHIFT)  // メインメモリ表示
#  define MI_DMA_TIMING_CARD         (5UL << REG_MI_DMA0CNT_MODE_SHIFT)  // カード
#  define MI_DMA_TIMING_CARTRIDGE    (6UL << REG_MI_DMA0CNT_MODE_SHIFT)  // カートリッジ
#  define MI_DMA_TIMING_GXFIFO       (7UL << REG_MI_DMA0CNT_MODE_SHIFT)  // ジオメトリＦＩＦＯ
#else // SDK_ARM9
#  define MI_DMA_TIMING_MASK         (REG_MI_DMA0CNT_TIMING_MASK)          // 開始タイミングフィールドのマスク
#  define MI_DMA_TIMING_SHIFT        (REG_MI_DMA0CNT_TIMING_SHIFT)         // 開始タイミングフィールドのシフト数
#  define MI_DMA_TIMING_IMM          (0UL << REG_MI_DMA0CNT_TIMING_SHIFT)  // 直ちに起動
#  define MI_DMA_TIMING_V_BLANK      (1UL << REG_MI_DMA0CNT_TIMING_SHIFT)  // Ｖブランク起動
#  define MI_DMA_TIMING_CARD         (2UL << REG_MI_DMA0CNT_TIMING_SHIFT)  // NITROカード
#  define MI_DMA_TIMING_WIRELESS     (3UL << REG_MI_DMA0CNT_TIMING_SHIFT)  // DMA0,2:ワイヤレス割込    : この２つは :
#  define MI_DMA_TIMING_CARTRIDGE    MI_DMA_TIMING_WIRELESS                // DMA1,3:カートリッジ割込  : 同じ       :
#endif //SDK_ARM9



#define MI_DMA_16BIT_BUS           (0UL << REG_MI_DMA0CNT_SB_SHIFT)    // バスサイズ１６Ｂｉｔ選択
#define MI_DMA_32BIT_BUS           (1UL << REG_MI_DMA0CNT_SB_SHIFT)    // バスサイズ３２Ｂｉｔ選択

#define MI_DMA_CONTINUOUS_ON       (1UL << REG_MI_DMA0CNT_CM_SHIFT)    // コンティニュアスモード ＯＮ

#define MI_DMA_SRC_INC             (0UL << REG_MI_DMA0CNT_SAR_SHIFT)   // 転送元 インクリメント 選択
#define MI_DMA_SRC_DEC             (1UL << REG_MI_DMA0CNT_SAR_SHIFT)   // 転送元 デクリメント   選択
#define MI_DMA_SRC_FIX             (2UL << REG_MI_DMA0CNT_SAR_SHIFT)   // 転送元 固定 選択

#define MI_DMA_DEST_INC            (0UL << REG_MI_DMA0CNT_DAR_SHIFT)   // 転送先 インクリメント 選択
#define MI_DMA_DEST_DEC            (1UL << REG_MI_DMA0CNT_DAR_SHIFT)   // 転送先 デクリメント   選択
#define MI_DMA_DEST_FIX            (2UL << REG_MI_DMA0CNT_DAR_SHIFT)   // 転送先 固定 選択
#define MI_DMA_DEST_RELOAD         (3UL << REG_MI_DMA0CNT_DAR_SHIFT)   // 転送先 インクリメント/リロード 選択

#define MI_DMA_COUNT_MASK          (REG_MI_DMA0CNT_WORDCNT_MASK)       // 転送数
#define MI_DMA_COUNT_SHIFT         (REG_MI_DMA0CNT_WORDCNT_SHIFT)      // 転送数フィールドののシフト数


#define MI_DMA_NONE_NO             ((u32 )-1)                          // DMA未使用番号


static inline void MIi_DmaSetParams( u32 dmaNo, u32 src, u32 dest, u32 ctrl )
{
    vu32* p = (vu32*)( (u32)REG_DMA0SAD_ADDR + dmaNo * 12 );
    *p      = (vu32)src;
    *(p+1)  = (vu32)dest;
    *(p+2)  = (vu32)ctrl;
}


#define DmaReadCard(dmaNo, destp)                           \
                                                            \
    MIi_DmaSetParams(dmaNo, REG_CARD_DATA, (u32 )destp,  (             \
        MI_DMA_ENABLE         | MI_DMA_TIMING_CARD |             \
        MI_DMA_SRC_FIX        | MI_DMA_DEST_INC     |             \
		MI_DMA_CONTINUOUS_ON  |								\
        MI_DMA_32BIT_BUS      | (1)))

#define DmaWriteCard(dmaNo, srcp)                           \
                                                            \
    MIi_DmaSetParams(dmaNo, (u32 )srcp, REG_CARD_DATA,  (              \
        MI_DMA_ENABLE         | MI_DMA_TIMING_CARD |             \
        MI_DMA_SRC_INC        | MI_DMA_DEST_FIX     |             \
		MI_DMA_CONTINUOUS_ON  |								\
        MI_DMA_32BIT_BUS      | (1)))

//・カード－メモリ間のDMA転送を行います。
//
//・引数：
//  dmaNo       DMA番号
//  srcp        ソースアドレス
//  destp       デスティネーションアドレス


//----------------------------------------------------------------------
//                      カードのデータ転送はレディか？
//----------------------------------------------------------------------

#define MIi_IsCardDataReady()                               \
                                                            \
    (*(vu32 *)REG_CARDCNT & CARD_DATA_READY)

//・カードのデータ転送はレディかどうかを返します。

//----------------------------------------------------------------------
//                      カードデータ待ち
//----------------------------------------------------------------------

#define MIi_WaitCardData()                                  \
{                                                           \
    while (!MIi_IsCardDataReady())    ;                     \
}

//・カードデータ転送の終了を待ちます。


//----------------------------------------------------------------------
//                      カードはビジーか？
//----------------------------------------------------------------------

#define MIi_IsCardBusy()                                    \
                                                            \
    (*(vu32 *)REG_CARDCNT & CARD_START)

//・カードがビジーかどうかを返します。

//----------------------------------------------------------------------
//                      カード待ち
//----------------------------------------------------------------------

#define MIi_WaitCard()                                      \
{                                                           \
    while (MIi_IsCardBusy())   ;                            \
}

//・カードの終了を待ちます。


//----------------------------------------------------------------------
//                      コントロールパラメータ獲得（GAMEモード）
//----------------------------------------------------------------------

#define MIi_GetCardCnt4Game()                               \
                                                            \
    (*(vu32 *)MROMCNT_GAME_BUF)

//・GAMEモードのコントロールパラメータを獲得します。



//----------------------------------------------------------------------
//                      ＲＯＭエリア・マップ
//----------------------------------------------------------------------

#define MROM_SECURE_AREA    0x4000              // SECUREエリア
#define MROM_GAME_AREA      0x8000              //   GAMEエリア

//----------------------------------------------------------------------
//                      ＲＯＭエリア・サイズ
//----------------------------------------------------------------------

#define MROM_SEGMENT_SIZE   0x1000              // セグメントサイズ
#define MROM_SECURE_SIZE    0x4000              // SECUREエリアサイズ

#ifndef MROM_PAGE_SIZE
#define MROM_PAGE_SIZE          512                 // マスクＲＯＭ・ページ
#endif

//----------------------------------------------------------------------
//                      メモリ・マップ
//----------------------------------------------------------------------

#define MROMCNT_GAME_BUF    (HW_ROM_HEADER_BUF + 0x60) //   GAMEモード・コントロールデータ
#define MROMCNT_SECURE_BUF  (HW_ROM_HEADER_BUF + 0x64) // SECUREモード・コントロールデータ


//----------------------------------------------------------------------
//                      レジスタ・アドレス
//----------------------------------------------------------------------

#ifndef REG_BASE
#define REG_BASE                0x04000000          // レジスタ群
#endif
#ifndef REG_IME
#define REG_IME             (REG_BASE + 0x208)  // 割り込みマスタイネーブル
#endif

#define REG_CARDMST_SPI_CNT (REG_BASE + 0x1a0)  // カードマスター＆ＳＰＩコントロール

#define REG_CARD_MASTER_CNT (REG_BASE + 0x1a1)  // カードマスターコントロール

#define REG_CARD_SPI_CNT    (REG_BASE + 0x1a0)  // カードＳＰＩコントロール
#define REG_CARD_SPI_DATA   (REG_BASE + 0x1a2)  //             データ

#define REG_CARDCNT         (REG_BASE + 0x1a4)  // カードコントロール
#define REG_CARD_CMD        (REG_BASE + 0x1a8)  //       コマンド設定
#define REG_CARD_DATA       (REG_BASE + 0x100010) //     データ

#define REG_CARD_PN_INIT    (REG_BASE + 0x1b0)  // カードＰＮデータ初期値
#define REG_CARD_PNA_INIT_L (REG_BASE + 0x1b0)
#define REG_CARD_PNB_INIT_L (REG_BASE + 0x1b4)
#define REG_CARD_PNA_INIT_H (REG_BASE + 0x1b8)
#define REG_CARD_PNB_INIT_H (REG_BASE + 0x1ba)


//----------------------------------------------------------------------
//                      カード マスターコントロール
//----------------------------------------------------------------------

#define CARDMST_SEL_DEVICE          0x20        // デバイス選択
#define CARDMST_SEL_ROM             0x00        // マスクＲＯＭ／３Ｄメモリ選択
#define CARDMST_SEL_SPI             0x20        // ＳＰＩ選択

#define CARDMST_IF_ENABLE           0x40        // 割り込み要求 許可
#define CARDMST_ENABLE              0x80        // カードイネーブル


//----------------------------------------------------------------------
//                      カードＳＰＩ コントロール
//----------------------------------------------------------------------

#define CARDSPI_SCK_MASK            0x03        // シフトクロック数

#define CARDSPI_SCK_SHIFT           0

#define CARDSPI_SCK_4M              0x00        // シフトクロック ４ＭＨｚ選択
#define CARDSPI_SCK_2M              0x01        //                ２ＭＨｚ選択
#define CARDSPI_SCK_1M              0x02        //                １ＭＨｚ選択
#define CARDSPI_SCK_524K            0x03        //            ５２４ＫＨｚ選択

#define CARDSPI_INV_CS              0x40        // 通信終了時に／ＣＳダウン維持
#define CARDSPI_BUSY                0x80        // ビジー


//----------------------------------------------------------------------
//                      カードアクセス コントロール
//----------------------------------------------------------------------

#define CARD_LATENCY1_CYCLES_MASK   0x00001fff  // レイテンシ１のサイクル数
#define CARD_LATENCY2_CYCLES_MASK   0x003f0000  // レイテンシ２のサイクル数
#define CARD_LATENCY_MASK           0x003f1fff  // 上記を合わせたマスク
#define CARD_PAGE_COUNT_MASK        0x07000000  // ページ数

#define CARD_LATENCY1_CYCLES_SHIFT  0
#define CARD_LATENCY2_CYCLES_SHIFT  16
#define CARD_PAGE_COUNT_SHIFT       24

                                                // スクランブルフラグ群のセット
#define CARD_SCRAMBLE_SET_MASK      ( CARD_SCRAMBLE_UNIT_ON | CARD_DATA_SCRAMBLE_ON \
                                    | CARD_CMD_SCRAMBLE_ON)
                                                // スクランブルフラグ群のクリア
#define CARD_SCRAMBLE_CLEAR_MASK    ( ~(CARD_INIT_SCRAMBLE_PN  \
                                      | CARD_SCRAMBLE_SET_MASK \
                                      | CARD_CLOCK_IN_LATENCY  \
                                      | CARD_WRITE_MODE))

#define CARD_DATA_SCRAMBLE_ON       0x00002000  // データスクランブル ＯＮ
#define CARD_SCRAMBLE_UNIT_ON       0x00004000  // スクランブル回路 ＯＮ
#define CARD_INIT_SCRAMBLE_PN       0x00008000  // スクランブルＰＮデータ初期化
#define CARD_CMD_SCRAMBLE_ON        0x00400000  // コマンドスクランブル ＯＮ

#define CARD_DATA_READY             0x00800000  // データ レディ

#define CARD_0_PAGE                 0x00000000  //   ０ページ
#define CARD_1_PAGE                 0x01000000  //   １ページ
#define CARD_2_PAGES                0x02000000  //   ２ページ
#define CARD_4_PAGES                0x03000000  //   ４ページ
#define CARD_8_PAGES                0x04000000  //   ８ページ
#define CARD_16_PAGES               0x05000000  // １６ページ
#define CARD_32_PAGES               0x06000000  // ３２ページ
#define CARD_STATUS                 0x07000000  // ステータスリード

#define CARD_CLOCK_TYPE             0x08000000  // クロック タイプ
#define CARD_CLOCK_150NS            0x00000000  // クロックサイクル １５０ｎｓ
#define CARD_CLOCK_240NS            0x08000000  //                  ２４０ｎｓ
#define CARD_CLOCK_IN_LATENCY       0x10000000  // レイテンシ期間にクロック供給
#define CARD_RESET_LO               0x00000000  // リセット信号レベル Ｌｏ
#define CARD_RESET_HI               0x20000000  //                    Ｈｉ
#define CARD_ACCESS_MODE            0x40000000  // アクセス モード
#define CARD_READ_MODE              0x00000000  // リードモード
#define CARD_WRITE_MODE             0x40000000  // ライトモード
#define CARD_START                  0x80000000  // スタート

// 構造体メンバ用定数

#define ST_CARD_0_PAGE              0           //   ０ページ
#define ST_CARD_1_PAGE              1           //   １ページ
#define ST_CARD_2_PAGES             2           //   ２ページ
#define ST_CARD_4_PAGES             3           //   ４ページ
#define ST_CARD_8_PAGES             4           //   ８ページ
#define ST_CARD_16_PAGES            5           // １６ページ
#define ST_CARD_32_PAGES            6           // ３２ページ
#define ST_CARD_STATUS              7           // ステータスリード

#define ST_CARD_CLOCK_150NS         0           // クロックサイクル １５０ｎｓ
#define ST_CARD_CLOCK_240NS         1           //                  ２４０ｎｓ

#define ST_CARD_READ_MODE           0           // リードモード
#define ST_CARD_WRITE_MODE          1           // ライトモード


//----------------------------------------------------------------------
//                      マスクＲＯＭコマンド
//----------------------------------------------------------------------

// GAMEモード

#define MROMOP_G_OP_MASK              0xff000000  // コマンドマスク

#define MROMOP_G_READ_ID              0xb8000000  // ＩＤ読み込み
#define MROMOP_G_READ_PAGE            0xb7000000  // ページ読み込み

#define MROMOP_G_READ_PAGE_PAD_L      0x00ffffff
#define MROMOP_G_READ_PAGE_PAD_H      0x00f00000
#define MROMOP_G_READ_PAGE_MASK_L     0x00ffffff
#define MROMOP_G_READ_PAGE_MASK_H     0xfffffffe
#define MROMOP_G_READ_PAGE_ADDR_MASK  0x000ffffe



#ifdef __cplusplus
}       // extern "C"
#endif

#endif  // NITRO_MI_CARD_H
