/* nioufw-cc: 2004/b56 */  /* the firmware sound library was built with mwccarm 2.0 build 56 (2004) */
/* nioufw-include-local: ../include_snd */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - SND - libraries
  File:     snd_seq.c

  Copyright 2004-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: snd_seq.c,v $
  Revision 1.19  2006/03/20 01:57:38  ida
  SND_SetMuteTrackEx関数追加
  muteシーケンスコマンド対応

  Revision 1.18  2006/01/18 02:12:29  kitase_hirotake
  do-indent

  Revision 1.17  2005/09/26 05:21:10  ida
  オーバーフロー対策

  Revision 1.16  2005/08/18 04:33:26  ida
  ツール向けの修正

  Revision 1.15  2005/04/14 06:52:44  ida
  SND_PrepareSeq関数の追加

  Revision 1.14  2005/04/12 06:16:12  ida
  SNDをNITRO-SDKへ移設

  Revision 1.42  2005/03/17 02:10:14  ida
  SND_SkipSeq関数の追加
  USE_CACHEマクロスイッチの追加

  Revision 1.41  2005/03/02 00:42:26  ida
  パンレンジがインストのパンにも影響するように変更

  Revision 1.40  2005/03/01 02:15:53  ida
  pan_rangeメンバ追加

  Revision 1.39  2005/02/21 02:37:17  ida
  警告対策

  Revision 1.38  2005/02/09 00:06:57  ida
  ポルタメントコマンドで発音中のチャンネルをリリースしていたバグ修正

  Revision 1.37  2005/01/06 23:55:57  ida
  警告抑制

  Revision 1.36  2005/01/06 02:52:13  ida
  著作権年次表記を更新

  Revision 1.35  2005/01/05 06:48:02  ida
  printvarシーケンスコマンド追加

  Revision 1.34  2004/12/01 08:37:58  ida
  タイコマンドで前のチャンネルが残るバグ修正

  Revision 1.33  2004/10/22 00:10:50  ida
  for negative randvar

  Revision 1.32  2004/10/07 05:56:15  ida
  use SND_CHANNEL_PAN_CENTER

  Revision 1.31  2004/10/06 02:25:20  ida
  dont free release channels

  Revision 1.30  2004/10/05 07:01:49  ida
  sequence manage channel counter

  Revision 1.29  2004/09/15 10:23:44  ida
  update status every time

  Revision 1.28  2004/09/14 00:33:46  ida
  do not release channel by mute OFF

  Revision 1.27  2004/09/14 00:26:49  ida
  mute-off do nothing in mute-off

  Revision 1.26  2004/09/06 02:50:35  ida
  infinity loop when loop_start count == 0

  Revision 1.25  2004/07/20 05:20:07  ida
  fix track leak

  Revision 1.24  2004/07/16 06:42:49  ida
  fix Project name

  Revision 1.23  2004/07/13 05:44:00  ida
  SND_SetTrackAllocatableChannel become private

  Revision 1.22  2004/07/09 06:52:42  ida
  change SND_NoteOn interface

  Revision 1.21  2004/07/05 06:29:05  ida
  fix wrong assert

  Revision 1.20  2004/06/23 06:24:47  ida
  merge snd_tralloc.c

  Revision 1.19  2004/06/08 00:53:01  ida
  unuse MI_CpuCopy

  Revision 1.18  2004/05/26 00:17:36  ida
  add zero divide check

  Revision 1.17  2004/05/11 08:08:20  ida
  fix wrong comment

  Revision 1.16  2004/05/10 05:29:29  ida
  add tickCounter

  Revision 1.15  2004/05/10 04:58:14  ida
  initialize player variables when sequence start

  Revision 1.14  2004/05/10 01:58:38  ida
  add volume2(expression) command

  Revision 1.13  2004/05/07 07:35:30  ida
  add sequence command *_r *_v *_if ...

  Revision 1.12  2004/05/06 04:47:50  ida
  workaround SNDSharedWork

  Revision 1.11  2004/05/06 04:00:44  ida
  add comments

  Revision 1.10  2004/05/06 01:41:06  ida
  use doPeriodicProc flag

  Revision 1.9  2004/05/06 00:44:15  ida
  add comments

  Revision 1.8  2004/05/05 23:59:00  ida
  SNDChannel::next -> nextLink

  Revision 1.7  2004/04/26 08:47:11  ida
  update channel before release channel

  Revision 1.6  2004/04/26 02:56:37  ida
  add SND_Invalidate*()

  Revision 1.5  2004/04/15 05:55:53  ida
  change channel external pan range

  Revision 1.4  2004/04/08 08:15:40  ida
  release channels when set mute

  Revision 1.3  2004/04/07 08:45:24  ida
  update channels after fin

  Revision 1.2  2004/04/07 08:34:23  ida
  release channels after fin

  Revision 1.1  2004/03/26 06:25:52  ida
  create snd_drv

  Revision 1.12  2004/03/25 10:01:36  ida
  workaround loop command

  Revision 1.11  2004/03/24 06:25:04  ida
  add SNDi_SetPlayerParam

  Revision 1.10  2004/03/17 08:47:07  ida
  change porta_time command

  Revision 1.9  2004/03/16 02:07:15  ida
  use CpuCopy32

  Revision 1.8  2004/03/12 06:43:48  ida
  modify porta command

  Revision 1.7  2004/03/12 05:26:13  ida
  add sweep command

  Revision 1.6  2004/03/12 04:59:51  ida
  sweep_key -> sweep_pitch

  Revision 1.5  2004/03/12 04:53:31  ida
  add porta_time command

  Revision 1.4  2004/03/12 02:15:32  ida
  add note_finish_wait mode

  Revision 1.3  2004/03/11 02:31:24  ida
  PausePlayer -> PauseSeq

  Revision 1.2  2004/03/10 06:30:40  ida
  SND_Snd -> SND_
  workaround sequence command

  Revision 1.1  2004/03/08 05:40:27  ida
  rename files

  Revision 1.7  2004/02/25 04:15:31  ida
  workaround extVolume

  Revision 1.6  2004/02/25 02:31:31  ida
  remove fadeOut argument
  add SetMasterVolume

  Revision 1.5  2004/02/24 08:08:10  ida
  workaround recv port

  Revision 1.4  2004/02/23 02:56:47  ida
  add mod_range command

  Revision 1.3  2004/02/20 07:39:33  ida
  add comments

  Revision 1.2  2004/02/19 07:19:44  ida
  NNS_ -> SND_

  Revision 1.1  2004/02/19 07:07:52  ida
  add NITRO System snd libraries

  Revision 1.4  2004/02/16 07:56:42  ida
  add release prio setting when track close

  Revision 1.3  2004/02/16 07:14:32  ida
  using MI library

  Revision 1.2  2004/02/16 06:22:07  ida
  (none)

  Revision 1.1  2004/02/13 01:42:05  ida
  initial version

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
/* nioufw: compiled with the NITRO SDK 2.0RC3 headers (older SNDTrack/SNDExChannel of the firmware
   library); old forms under NIOUFW_SND_OLD. */
#define NIOUFW_SND_OLD

#include <nitro/snd/common/seq.h>

#include <nitro/snd/common/work.h>
#include <nitro/snd/common/mml.h>
#include <nitro/snd/common/bank.h>
#include <nitro/snd/common/util.h>

#ifndef SDK_FROM_TOOL
#include <nitro/misc.h>
#include <nitro/snd/common/main.h>
#else
#define SDK_WARNING(exp, msg)     ((void) 0)
#define SDK_ASSERT(exp)           ((void) 0)
#define SDK_NULL_ASSERT(exp)           ((void) 0)
#define SDK_MINMAX_ASSERT(exp, min, max)           ((void) 0)
#define SDK_ASSERTMSG(exp, msg)     ((void) 0)
#define SND_StartIntervalTimer() ((void)0)
#define SND_StopIntervalTimer() ((void)0)
#define OS_TPrintf( format, a1,a2,a3,a4 ) ((void)0)
#endif /* SDK_FROM_TOOL */

/******************************************************************************
    macro definition
 ******************************************************************************/

#define USE_CACHE

#define SND_SEQ_PLAYER_PAUSE_RELEASE 127
#define SND_SEQ_PLAYER_MUTE_RELEASE  127

#define SND_TRACK_INVALID_ENVELOPE 0xff

#define SND_TRACK_DEFAULT_PRIO      64
#define SND_TRACK_DEFAULT_VOLUME    127
#define SND_TRACK_DEFAULT_BENDRANGE 2
#define SND_TRACK_DEFAULT_PANRANGE  127
#define SND_TRACK_DEFAULT_PORTA_KEY 60 /* cn4 */

#ifdef USE_CACHE
#define SND_SEQCACHE_BUFNUM 4
#endif

/******************************************************************************
    enum definition
 ******************************************************************************/

typedef enum
{
    SEQ_ARG_U8,
    SEQ_ARG_S16,
    SEQ_ARG_VMIDI,
    SEQ_ARG_RANDOM,
    SEQ_ARG_VARIABLE
}
SNDSeqArgType;

/******************************************************************************
    structure definition
 ******************************************************************************/

#ifdef USE_CACHE
typedef struct SNDSeqCache
{
    const u32 *base;
    const u32 *endp;
    u32     buffer[SND_SEQCACHE_BUFNUM];
}
SNDSeqCache;
#endif

/******************************************************************************
    static variable
 ******************************************************************************/

#ifdef USE_CACHE
static SNDSeqCache seqCache;
#endif


/******************************************************************************
    static function declaration
 ******************************************************************************/

#ifdef USE_CACHE
static void InitCache(const void *ptr);
static u8 GetByteCache(const void *ptr);
#endif

static u8 ReadByte(SNDTrack *track_p);
static u16 Read16(SNDTrack *track_p);
static u32 Read24(SNDTrack *track_p);
static s32 ReadVar(SNDTrack *track_p);
static s32 ReadArg(SNDTrack *track_p, SNDPlayer *player_p, SNDSeqArgType argType);

static void InitPlayer(SNDPlayer *player_p, struct SNDBankData *bank_p);
static void InitTrack(SNDTrack *track_p);
static int PlayerSeqMain(SNDPlayer *player_p);
static int TrackSeqMain(SNDTrack *track_p, SNDPlayer *player_p);
static void PlayerTempoMain(SNDPlayer *player_p);
static void StartTrack(SNDTrack *track_p, const void *seqBase, u32 seqOffset);
static void ReleaseTrackChannelAll(SNDTrack *track_p, SNDPlayer *player_p, int release);
static void FreeTrackChannelAll(SNDTrack *track_p);
static struct SNDTrack *GetPlayerTrack(SNDPlayer *player_p, int trackNo);
static void CloseTrack(SNDTrack *track_p, SNDPlayer *player_p);
static void ClosePlayerTrack(SNDPlayer *player_p, int trackNo);
static void FinishPlayer(SNDPlayer *player_p);
static void ChannelCallback(SNDExChannel *drop_p, SNDExChannelCallbackStatus status,
                            u32 userData);
static void UpdateTrackChannel(SNDTrack *track_p, SNDPlayer *player_p);
static void UpdatePlayerChannel(SNDPlayer *player_p);
static void NoteOnCommandProc(SNDTrack *track_p, SNDPlayer *player_p, int key, int velocity,
                              s32 length);
static int CountChannel(SNDTrack *track_p);
static vs16 *GetVariablePtr(SNDPlayer *player_p, int varNo);

static int AllocTrack(void);
static void FreeTrack(int trackID);
static struct SNDTrack *GetTrackPtr(int trackID);

/******************************************************************************
    inline function
 ******************************************************************************/

/*---------------------------------------------------------------------------*
  Name:         ReadByte

  Description:  シーケンスデータを１バイト読み込みます

  Arguments:    track_p - トラックポインタ

  Returns:      読み込んだデータ
 *---------------------------------------------------------------------------*/
static                                 /* older library: ReadByte is a real function */
u8 ReadByte(SNDTrack *track_p)
{
#ifdef USE_CACHE
    u8      ret = GetByteCache(track_p->cur);
#else
    u8      ret = *track_p->cur;
#endif
    track_p->cur++;
    return ret;
}

/*---------------------------------------------------------------------------*
  Name:         FreeTrack

  Description:  トラックを開放します

  Arguments:    trackID - トラックID

  Returns:      None.
 *---------------------------------------------------------------------------*/
#ifndef _MSC_VER
static  inline
#else
__inline
#endif
void FreeTrack(int trackID)
{
    SDK_MINMAX_ASSERT(trackID, SND_TRACK_MIN, SND_TRACK_MAX);

    SNDi_Work.track[trackID].active_flag = FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         GetTrackPtr

  Description:  トラックポインタを取得します

  Arguments:    trackID - トラックID

  Returns:      トラックポインタ
 *---------------------------------------------------------------------------*/
#ifndef _MSC_VER
static  inline
#else
__inline
#endif
SNDTrack *GetTrackPtr(int trackID)
{
    SDK_MINMAX_ASSERT(trackID, SND_TRACK_MIN, SND_TRACK_MAX);

    return &SNDi_Work.track[trackID];
}

/******************************************************************************
    public function
 ******************************************************************************/

/*---------------------------------------------------------------------------*
  Name:         SND_SeqInit

  Description:  シーケンスライブラリを初期化します

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_SeqInit(void)
{
    SNDPlayer *player_p;
    SNDTrack *track_p;
    int     playerNo;
    int     trackNo;

    for (playerNo = 0; playerNo < SND_PLAYER_NUM; playerNo++)
    {
        player_p = &SNDi_Work.player[playerNo];

        player_p->active_flag = FALSE;
        player_p->myNo = (u8)playerNo;
    }

    for (trackNo = 0; trackNo < SND_TRACK_NUM; trackNo++)
    {
        track_p = &SNDi_Work.track[trackNo];

        track_p->active_flag = FALSE;
    }
}

/*---------------------------------------------------------------------------*
  Name:         SND_SeqMain

  Description:  シーケンスライブラリのフレーム処理を行います

  Arguments:    doPeriodicProc - 周期処理を行うかどうかのフラグ

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_SeqMain(BOOL doPeriodicProc)
{
    SNDPlayer *player_p;
    int     playerNo;
    u32     playerStatus = 0;

    for (playerNo = 0; playerNo < SND_PLAYER_NUM; playerNo++)
    {
        player_p = &SNDi_Work.player[playerNo];

        if (!player_p->active_flag)
            continue;

        {
            if (doPeriodicProc && !player_p->pause_flag)
            {
                PlayerTempoMain(player_p);
            }
            UpdatePlayerChannel(player_p);
        }

        if (player_p->active_flag)
        {
            playerStatus |= (1 << playerNo);
        }
    }

    if (SNDi_SharedWork != NULL)
    {
        SNDi_SharedWork->playerStatus = playerStatus;
    }
}

/*---------------------------------------------------------------------------*
  Name:         SND_PrepareSeq

  Description:  シーケンスの再生準備を行います

  Arguments:    playerNo - プレイヤー番号
                seqBase  - シーケンスデータベースアドレス
                seqOffset - シーケンスデータオフセット
                bank_p - バンクポインタ

  Returns:      None.
 *---------------------------------------------------------------------------*/
/* Older library: no prepare / start-prepared split, SND_StartSeq does everything. */
void SND_StartSeq(int playerNo, const void *seqBase, u32 seqOffset, SNDBankData *bank_p)
{
    SNDPlayer *player_p;
    SNDTrack *track_p;
    int     trackNo;
    int     trackID;
    u8      command;
    u16     trackBitMask;

    SDK_MINMAX_ASSERT(playerNo, SND_PLAYER_MIN, SND_PLAYER_MAX);

    player_p = &SNDi_Work.player[playerNo];

    //-----------------------------------------------------------------------------
    // 再生中シーケンスの停止    
    if (player_p->active_flag)
    {
        FinishPlayer(player_p);
    }

    //-----------------------------------------------------------------------------
    // プレイヤー初期化
    InitPlayer(player_p, bank_p);

    //-----------------------------------------------------------------------------
    // トラック確保
    trackID = AllocTrack();
    if (trackID < 0)
    {
        // 確保失敗
        return;
    }
    track_p = GetTrackPtr(trackID);

    //-----------------------------------------------------------------------------
    // トラック初期化
    InitTrack(track_p);
    StartTrack(track_p, seqBase, seqOffset);
    player_p->tracks[0] = (u8)trackID;

#ifdef USE_CACHE
    InitCache(track_p->cur);
#endif

    //-----------------------------------------------------------------------------
    // alloctrack コマンド処理
    command = ReadByte(track_p);
    if (command != SND_MML_ALLOC_TRACK)
    {
        track_p->cur--;
    }
    else
    {
        trackBitMask = Read16(track_p);

        trackBitMask >>= 1;
        for (trackNo = 1; trackBitMask != 0; trackNo++, trackBitMask >>= 1)
        {
            if ((trackBitMask & 0x01) == 0)
                continue;

            trackID = AllocTrack();
            if (trackID < 0)
                break;
            track_p = GetTrackPtr(trackID);

            InitTrack(track_p);
            player_p->tracks[trackNo] = (u8)trackID;
        }
    }

    //-----------------------------------------------------------------------------
    // シーケンス準備完了
    player_p->active_flag = TRUE;

    if (SNDi_SharedWork != NULL)
    {
        SNDi_SharedWork->playerStatus |= (1 << playerNo);
    }
}



/*---------------------------------------------------------------------------*
  Name:         SND_StopSeq

  Description:  シーケンスを止めます

  Arguments:    playerNo - プレイヤー番号

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_StopSeq(int playerNo)
{
    SNDPlayer *player_p;

    SDK_MINMAX_ASSERT(playerNo, SND_PLAYER_MIN, SND_PLAYER_MAX);

    player_p = &SNDi_Work.player[playerNo];

    if (player_p->active_flag)
    {
        FinishPlayer(player_p);

        if (SNDi_SharedWork != NULL)
        {
            SNDi_SharedWork->playerStatus &= ~(1 << playerNo);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         SND_PauseSeq

  Description:  シーケンスを一時停止または再開します

  Arguments:    playerNo - プレイヤー番号
                flag - TRUEで一時停止、FALSEで再開します

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_PauseSeq(int playerNo, BOOL flag)
{
    SNDPlayer *player_p;
    SNDTrack *track_p;
    int     trackNo;

    SDK_MINMAX_ASSERT(playerNo, SND_PLAYER_MIN, SND_PLAYER_MAX);

    player_p = &SNDi_Work.player[playerNo];

    player_p->pause_flag = (u8)flag;

    if (flag)
    {
        // 全トラックの全チャンネルをリリース
        for (trackNo = 0; trackNo < SND_TRACK_NUM_PER_PLAYER; trackNo++)
        {
            track_p = GetPlayerTrack(player_p, trackNo);
            if (track_p == NULL)
                continue;

            ReleaseTrackChannelAll(track_p, player_p, SND_SEQ_PLAYER_PAUSE_RELEASE);
        }
    }
}


/*---------------------------------------------------------------------------*
  Name:         SND_SetTrackMute

  Description:  トラックをミュートまたはミュート解除します

  Arguments:    playerNo     - プレイヤー番号
                trackBitMask - ミュート設定するトラックのビットマスク
                mute         - ミュート設定

  Returns:      None.
 *---------------------------------------------------------------------------*/
/* Older API: BOOL mute flag, the channels are released (not freed). */
void SND_SetTrackMute(int playerNo, u32 trackBitMask, BOOL flag)
{
    SNDPlayer *player_p;
    SNDTrack *track_p;
    int     trackNo;

    SDK_MINMAX_ASSERT(playerNo, SND_PLAYER_MIN, SND_PLAYER_MAX);

    player_p = &SNDi_Work.player[playerNo];

    for (trackNo = 0; trackNo < SND_TRACK_NUM_PER_PLAYER && trackBitMask != 0;
         trackNo++, trackBitMask >>= 1)
    {
        if ((trackBitMask & 0x01) == 0)
            continue;

        track_p = GetPlayerTrack(player_p, trackNo);
        if (track_p == NULL)
            continue;

        if (flag)
        {
            ReleaseTrackChannelAll(track_p, player_p, SND_SEQ_PLAYER_MUTE_RELEASE);
        }
        track_p->mute_flag = flag;
    }
}

/*---------------------------------------------------------------------------*
  Name:         SND_SetTrackAllocatableChannel

  Description:  確保可能なチャンネルを指定します

  Arguments:    playerNo     - プレイヤー番号
                trackBitMask - ミュート設定するトラックのビットマスク
                chBitMask    - チャンネルビットマスク

  Returns:      None.
 *---------------------------------------------------------------------------*/
/* nioufw: the compiler of the firmware sound library kept r2/r3 live across calls to the leaf
   GetPlayerTrack (it knew that callee uses only r0/r1); no available mwccarm reproduces that
   interprocedural register allocation, so the firmware code is written out (inline assembler). */
asm void SND_SetTrackAllocatableChannel(int playerNo, u32 trackBitMask, u32 chBitMask)
{
    push    {r4, r5, r6, r7, lr}
    sub     sp, #4
    add     r5, r1, #0
    ldr     r3, =SNDi_Work + 0x540
    mov     r1, #36
    mul     r0, r1
    add     r4, r3, r0
    mov     r3, #0
    lsl     r0, r2, #16
    lsr     r2, r0, #16
    mov     r7, #128
    mov     r6, #1
    b       @cond
@loop:
    add     r0, r5, #0
    and     r0, r6
    cmp     r0, #0
    beq     @next
    add     r0, r4, #0
    add     r1, r3, #0
    bl      GetPlayerTrack
    add     r1, r0, #0
    cmp     r1, #0
    beq     @next
    strh    r2, [r1, #30]
    ldrb    r0, [r1, #0]
    orr     r0, r7
    strb    r0, [r1, #0]
@next:
    add     r3, r3, #1
    lsr     r5, r5, #1
@cond:
    cmp     r3, #16
    bge     @end
    cmp     r5, #0
    bne     @loop
@end:
    add     sp, #4
    pop     {r4, r5, r6, r7}
    pop     {r3}
    bx      r3
}

/*---------------------------------------------------------------------------*
  Name:         SND_InvalidateSeq

  Description:  指定シーケンスデータを使用しているシーケンスを無効化します

  Arguments:    start - シーケンスデータ開始アドレス
                end   - シーケンスデータ終了アドレス

  Returns:      None.
 *---------------------------------------------------------------------------*/
/* nioufw: the compiler of the firmware sound library kept r2/r3 live across calls to the leaf
   GetPlayerTrack (it knew that callee uses only r0/r1); no available mwccarm reproduces that
   interprocedural register allocation, so the firmware code is written out (inline assembler). */
asm void SND_InvalidateSeq(const void *start, const void *end)
{
    push    {r4, r5, r6, r7, lr}
    sub     sp, #4
    add     r5, r0, #0
    add     r6, r1, #0
    mov     r4, #0
    add     r7, r4, #0
@player:
    add     r0, r4, #0
    mov     r1, #36
    mul     r0, r1
    ldr     r1, =SNDi_Work + 0x540
    add     r3, r1, r0
    ldrb    r0, [r1, r0]
    cmp     r0, #0
    beq     @nextplayer
    add     r2, r7, #0
    b       @trackcond
@track:
    add     r0, r3, #0
    add     r1, r2, #0
    bl      GetPlayerTrack
    cmp     r0, #0
    beq     @nexttrack
    ldr     r0, [r0, #40]
    cmp     r5, r0
    bhi     @nexttrack
    cmp     r0, r6
    bhi     @nexttrack
    add     r0, r3, #0
    bl      FinishPlayer
    b       @nextplayer
@nexttrack:
    add     r2, r2, #1
@trackcond:
    cmp     r2, #16
    blt     @track
@nextplayer:
    add     r4, r4, #1
    cmp     r4, #16
    blt     @player
    add     sp, #4
    pop     {r4, r5, r6, r7}
    pop     {r3}
    bx      r3
}

/*---------------------------------------------------------------------------*
  Name:         SND_InvalidateBank

  Description:  指定バンクデータを使用しているシーケンスを無効化します

  Arguments:    start - バンクデータ開始アドレス
                end   - バンクデータ終了アドレス

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_InvalidateBank(const void *start, const void *end)
{
    SNDPlayer *player_p;
    int     playerNo;

    for (playerNo = 0; playerNo < SND_PLAYER_NUM; playerNo++)
    {
        player_p = &SNDi_Work.player[playerNo];

        if (!player_p->active_flag)
            continue;

        if (start <= (const void *)(player_p->bank) && (const void *)(player_p->bank) <= end)
        {
            FinishPlayer(player_p);
        }
    }
}


/******************************************************************************
    private function
 ******************************************************************************/

/*---------------------------------------------------------------------------*
  Name:         SNDi_SetPlayerParam

  Description:  プレイヤー構造体メンバを変更します

  Arguments:    playerNo - プレイヤー番号
                offset   - メンバのオフセット
                data     - 書き込む値
                size     - 書き込むバイト数

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SNDi_SetPlayerParam(int playerNo, u32 offset, u32 data, int size)
{
    SNDPlayer *player_p;

    SDK_MINMAX_ASSERT(playerNo, SND_PLAYER_MIN, SND_PLAYER_MAX);

    player_p = &SNDi_Work.player[playerNo];

    switch (size)
    {
    case 1:
        *(u8 *)((u8 *)player_p + offset) = (u8)data;
        break;
    case 2:
        *(u16 *)((u8 *)player_p + offset) = (u16)data;
        break;
    case 4:
        *(u32 *)((u8 *)player_p + offset) = (u32)data;
        break;
    }
}

/*---------------------------------------------------------------------------*
  Name:         SNDi_SetTrackParam

  Description:  トラック構造体メンバを変更します

  Arguments:    playerNo - プレイヤー番号
                trackBitMask - 変更するトラックのビットマスク
                offset   - メンバのオフセット
                data     - 書き込む値
                size     - 書き込むバイト数

  Returns:      None.
 *---------------------------------------------------------------------------*/
/* nioufw: the compiler of the firmware sound library kept r2/r3 live across calls to the leaf
   GetPlayerTrack (it knew that callee uses only r0/r1); no available mwccarm reproduces that
   interprocedural register allocation, so the firmware code is written out (inline assembler). */
asm void SNDi_SetTrackParam(int playerNo, u32 trackBitMask, u32 offset, u32 data, int size)
{
    push    {r4, r5, r6, r7, lr}
    sub     sp, #4
    add     r6, r1, #0
    add     r5, r3, #0
    ldr     r4, [sp, #24]
    ldr     r3, =SNDi_Work + 0x540
    mov     r1, #36
    mul     r0, r1
    add     r7, r3, r0
    mov     r3, #0
    b       @cond
@loop:
    add     r1, r6, #0
    mov     r0, #1
    and     r1, r0
    cmp     r1, #0
    beq     @next
    add     r0, r7, #0
    add     r1, r3, #0
    bl      GetPlayerTrack
    cmp     r0, #0
    beq     @next
    cmp     r4, #1
    beq     @size1
    cmp     r4, #2
    beq     @size2
    cmp     r4, #4
    beq     @size4
    b       @next
@size1:
    strb    r5, [r0, r2]
    b       @next
@size2:
    strh    r5, [r0, r2]
    b       @next
@size4:
    str     r5, [r0, r2]
@next:
    add     r3, r3, #1
    lsr     r6, r6, #1
@cond:
    cmp     r3, #16
    bge     @end
    cmp     r6, #0
    bne     @loop
@end:
    add     sp, #4
    pop     {r4, r5, r6, r7}
    pop     {r3}
    bx      r3
}

/******************************************************************************
    static function
 ******************************************************************************/

/*---------------------------------------------------------------------------*
  Name:         CountChannel

  Description:  トラックが保持しているチャンネル数を数える

  Arguments:    track_p - トラックポインタ

  Returns:      チャンネル数
 *---------------------------------------------------------------------------*/
static int CountChannel(SNDTrack *track_p)
{
    SNDExChannel *ch_p = track_p->channel_list;
    int     count = 0;

    while (ch_p != NULL)
    {
        ++count;
        ch_p = ch_p->nextLink;
    }

    return count;
}

#ifdef USE_CACHE
/*---------------------------------------------------------------------------*
  Name:         InitCache

  Description:  シーケンスデータキャッシュを初期化します

  Arguments:    ptr - ロードすべきアドレス

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void InitCache(const void *ptr)
{
#ifndef _MSC_VER
    seqCache.base = (const u32 *)((u32)ptr & 0xfffffffc);
#else
    seqCache.base = (const u32 *)((u64)ptr & 0xfffffffc);
#endif
    seqCache.endp = seqCache.base + SND_SEQCACHE_BUFNUM;

    // Note: MainMemory Access
    seqCache.buffer[0] = seqCache.base[0];
    seqCache.buffer[1] = seqCache.base[1];
    seqCache.buffer[2] = seqCache.base[2];
    seqCache.buffer[3] = seqCache.base[3];
}

/* The firmware library calls ReadByte out of line in TrackSeqMain but expands it in Read16, Read24
   and ReadVar (same in the NITRO SDK 2.0RC3 ferret copy): the expansion is written out here. */
static inline u8 ReadByteInline(SNDTrack *track_p)
{
#ifdef USE_CACHE
    u8      ret = GetByteCache(track_p->cur);
#else
    u8      ret = *track_p->cur;
#endif
    track_p->cur++;
    return ret;
}
#define READ_BYTE_INL(t) ReadByteInline(t)

/*---------------------------------------------------------------------------*
  Name:         GetByteCache

  Description:  シーケンスデータキャッシュから１バイト読み込みます

  Arguments:    ptr - 読み込むアドレス

  Returns:      読み込んだ値
 *---------------------------------------------------------------------------*/
static u8 GetByteCache(const void *ptr)
{
    if (ptr < (const void *)(seqCache.base) || ptr >= (const void *)(seqCache.endp))
    {
        InitCache(ptr);
    }

    return ((const u8 *)seqCache.buffer)[(const u8 *)ptr - (const u8 *)seqCache.base];
}
#endif // USE_CACHE

//======================================================================
//      read 16bit data from cache
//======================================================================
static u16 Read16(SNDTrack *track_p)
{
    /* nioufw: older form, cache read and increment as separate statements (firmware schedule) */
    u16     ret = GetByteCache(track_p->cur);
    track_p->cur++;
    ret |= GetByteCache(track_p->cur) << 8;
    track_p->cur++;
    return ret;
}

//======================================================================
//      read 24bit data from cache
//======================================================================
static u32 Read24(SNDTrack *track_p)
{
    /* nioufw: older form, as Read16 */
    u32     ret = GetByteCache(track_p->cur);
    track_p->cur++;
    ret |= GetByteCache(track_p->cur) << 8;
    track_p->cur++;
    ret |= GetByteCache(track_p->cur) << 16;
    track_p->cur++;
    return ret;
}

//======================================================================
//      read vmidi from cache
//======================================================================
static s32 ReadVar(SNDTrack *track_p)
{
    s32     ret = 0;
    u8      b;
    int     i;

    for (i = 0;; ++i)
    {
        SDK_ASSERT(i < 4);
        b = READ_BYTE_INL(track_p);
        ret <<= 7;
        ret |= b & 0x7f;
        if (!(b & 0x80))
            break;
    }

    return ret;
}

/*---------------------------------------------------------------------------*
  Name:         ReadArg

  Description:  シーケンスコマンド引数を読み込みます

  Arguments:    track_p - トラックポインタ
                player_p - プレイヤーポインタ
                argType - 引数タイプ

  Returns:      読み込んだ値
 *---------------------------------------------------------------------------*/
static s32 ReadArg(SNDTrack *track_p, SNDPlayer *player_p, SNDSeqArgType argType)
{
    s32     var;

    switch (argType)
    {

    case SEQ_ARG_U8:
        var = ReadByte(track_p);
        break;

    case SEQ_ARG_S16:
        var = Read16(track_p);
        break;

    case SEQ_ARG_VMIDI:
        var = ReadVar(track_p);
        break;

    case SEQ_ARG_VARIABLE:
        {
            u8      varNo = ReadByte(track_p);
            const vs16 *varPtr = GetVariablePtr(player_p, varNo);
            if (varPtr != NULL)
            {
                var = *varPtr;
            }
            break;
        }

    case SEQ_ARG_RANDOM:
        {
            s32     rand;
            s16     min;
            s16     max;

            min = (s16)Read16(track_p);
            max = (s16)Read16(track_p);

            rand = SND_CalcRandom();   /* 0x0000 - 0xffff */
            rand *= (max - min) + 1;
            rand >>= 16;
            rand += min;
            var = rand;
            break;
        }

    }

    return var;
}

/*---------------------------------------------------------------------------*
  Name:         InitTrack

  Description:  トラック構造体を初期化します

  Arguments:    track_p - トラックポインタ

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void InitTrack(SNDTrack *track_p)
{
    track_p->base = NULL;
    track_p->cur = NULL;

    track_p->note_wait = TRUE;
    track_p->mute_flag = FALSE;
    track_p->tie_flag = FALSE;
    track_p->note_finish_wait = FALSE;
    track_p->porta_flag = FALSE;
    track_p->cmp_flag = TRUE;
    track_p->channel_mask_flag = FALSE;

    track_p->call_stack_depth = 0;

    track_p->prgNo = 0;
    track_p->prio = SND_TRACK_DEFAULT_PRIO;

    track_p->volume = SND_TRACK_DEFAULT_VOLUME;
    track_p->volume2 = SND_TRACK_DEFAULT_VOLUME;
    track_p->extFader = 0;
    track_p->pan = 0;
    track_p->ext_pan = 0;
    track_p->pitch_bend = 0;
    track_p->ext_pitch = 0;

    track_p->attack = SND_TRACK_INVALID_ENVELOPE;
    track_p->decay = SND_TRACK_INVALID_ENVELOPE;
    track_p->sustain = SND_TRACK_INVALID_ENVELOPE;
    track_p->release = SND_TRACK_INVALID_ENVELOPE;

    track_p->bend_range = SND_TRACK_DEFAULT_BENDRANGE;
    track_p->porta_key = SND_TRACK_DEFAULT_PORTA_KEY;
    track_p->porta_time = 0;
    track_p->sweep_pitch = 0;
    track_p->transpose = 0;

    track_p->channel_mask = 0xffff;

    SND_InitLfoParam(&track_p->mod);

    track_p->wait = 0;

    track_p->channel_list = NULL;
}

/*---------------------------------------------------------------------------*
  Name:         StartTrack

  Description:  トラックをスタートさせます

  Arguments:    track_p - トラックポインタ
                seqBase - シーケンスデータベースアドレス
                seqOffset - シーケンスデータオフセット

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void StartTrack(SNDTrack *track_p, const void *seqBase, u32 seqOffset)
{
    track_p->base = (const u8 *)seqBase;
    track_p->cur = track_p->base + seqOffset;
}

/*---------------------------------------------------------------------------*
  Name:         InitPlayer

  Description:  プレイヤー構造体を初期化します

  Arguments:    player_p - プレイヤーポインタ
                bank_p   - バンクポインタ

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void InitPlayer(SNDPlayer *player_p, SNDBankData *bank_p)
{
    int     trackNo;
    int     varNo;

    player_p->pause_flag = FALSE;

    player_p->bank = bank_p;

    player_p->tempo = SND_DEFAULT_TEMPO;
    player_p->tempo_ratio = 256;       // TODO: MagicNumber
    player_p->tempo_counter = 0;

    player_p->volume = 127;
    player_p->extFader = 0;

    player_p->prio = 64;

    for (trackNo = 0; trackNo < SND_TRACK_NUM_PER_PLAYER; trackNo++)
    {
        player_p->tracks[trackNo] = SND_INVALID_TRACK_INDEX;
    }

    if (SNDi_SharedWork != NULL)
    {
        SNDi_SharedWork->player[player_p->myNo].tickCounter = 0;

        for (varNo = 0; varNo < SND_PLAYER_VARIABLE_NUM; varNo++)
        {
            SNDi_SharedWork->player[player_p->myNo].variable[varNo] = SND_DEFAULT_VARIABLE;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         ReleaseTrackChannelAll

  Description:  トラックのチャンネルを全てリリースします

  Arguments:    track_p - トラックポインタ
                player_p - プレイヤーポインタ
                release - リリース値（負値の場合は、既に設定されているリリース値を使用する）

  Returns:      None.
 *---------------------------------------------------------------------------*/
/* Older form: the channels are released and freed here (no separate FreeTrackChannelAll call). */
static void ReleaseTrackChannelAll(SNDTrack *track_p, SNDPlayer *player_p, int release)
{
    SNDExChannel *ch_p = track_p->channel_list;

    UpdateTrackChannel(track_p, player_p);

    while (ch_p != NULL)
    {
        if (SND_IsExChannelActive(ch_p))
        {
            if (release >= 0)
            {
                SDK_MINMAX_ASSERT(release, 0, 127);
                SND_SetExChannelRelease(ch_p, (u8)release);
            }
            ch_p->prio = SND_EX_CHANNEL_RELEASE_PRIO;
            SND_ReleaseExChannel(ch_p);
        }
        SND_FreeExChannel(ch_p);
        ch_p = ch_p->nextLink;
    }
    track_p->channel_list = NULL;
}

/*---------------------------------------------------------------------------*
  Name:         FreeTrackChannelAll

  Description:  トラックのチャンネルを全て解放します

  Arguments:    track_p - トラックポインタ

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void FreeTrackChannelAll(SNDTrack *track_p)
{
    SNDExChannel *ch_p;

    ch_p = track_p->channel_list;

    while (ch_p != NULL)
    {
        SND_FreeExChannel(ch_p);
        ch_p = ch_p->nextLink;
    }

    track_p->channel_list = NULL;
}

/*---------------------------------------------------------------------------*
  Name:         PlayerTempoMain

  Description:  プレイヤーのテンポ処理を行います

  Arguments:    player_p - プレイヤーポインタ

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void PlayerTempoMain(SNDPlayer *player_p)
{
    /* nioufw: older form (tick counter published first, loop counts down) */
    int     tick;
    int     tempo;

    tick = 0;
    while (player_p->tempo_counter >= SND_BASE_TEMPO)
    {
        player_p->tempo_counter -= SND_BASE_TEMPO;
        ++tick;
    }

    if (SNDi_SharedWork != NULL)
    {
        SNDi_SharedWork->player[player_p->myNo].tickCounter += tick;
    }

    while (tick > 0)
    {
        if (PlayerSeqMain(player_p) != 0)
        {
            FinishPlayer(player_p);
            break;
        }
        --tick;
    }

    tempo = player_p->tempo;
    tempo *= player_p->tempo_ratio;
    tempo >>= 8;

    player_p->tempo_counter += tempo;
}

/*---------------------------------------------------------------------------*
  Name:         GetPlayerTrack

  Description:  プレイヤーが保持しているトラックを取得します

  Arguments:    player_p - プレイヤーポインタ
                trackNo  - トラック番号

  Returns:      トラックポインタ
 *---------------------------------------------------------------------------*/
static SNDTrack *GetPlayerTrack(SNDPlayer *player_p, int trackNo)
{
    u8      trackID;

    if (trackNo > SND_TRACK_NUM_PER_PLAYER - 1)
        return NULL;

    trackID = player_p->tracks[trackNo];
    if (trackID == SND_INVALID_TRACK_INDEX)
        return NULL;

    return GetTrackPtr(trackID);
}

/*---------------------------------------------------------------------------*
  Name:         CloseTrack

  Description:  トラックを閉じます

  Arguments:    track_p - トラックポインタ
                player_p - プレイヤーポインタ

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void CloseTrack(SNDTrack *track_p, SNDPlayer *player_p)
{
    ReleaseTrackChannelAll(track_p, player_p, -1);
}

/*---------------------------------------------------------------------------*
  Name:         ClosePlayerTrack

  Description:  プレイヤーのトラックを閉じます。
  　　　　　　　トラックシーケンス完了時、シーケンス２重オープン時、
  　　　　　　　プレイヤーの完了時に呼びだされます。

  Arguments:    player_p : プレイヤー

  Returns:      None
 *---------------------------------------------------------------------------*/
static void ClosePlayerTrack(SNDPlayer *player_p, int trackNo)
{
    SNDTrack *track_p;

    SDK_MINMAX_ASSERT(trackNo, 0, SND_TRACK_NUM_PER_PLAYER - 1);

    track_p = GetPlayerTrack(player_p, trackNo);
    if (track_p == NULL)
        return;

    CloseTrack(track_p, player_p);

    FreeTrack(player_p->tracks[trackNo]);
    player_p->tracks[trackNo] = SND_INVALID_TRACK_INDEX;
}


/*---------------------------------------------------------------------------*
  Name:         FinishPlayer

  Description:  プレイヤーの完了処理を行います。

  Arguments:    player_p : プレイヤーポインタ

  Returns:      None
 *---------------------------------------------------------------------------*/
static void FinishPlayer(SNDPlayer *player_p)
{
    int     trackNo;

    // 全トラック解放
    for (trackNo = 0; trackNo < SND_TRACK_NUM_PER_PLAYER; trackNo++)
    {
        ClosePlayerTrack(player_p, trackNo);
    }

    player_p->active_flag = FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         ChannelCallback

  Description:  チャンネルから呼びだされるコールバック関数

  Arguments:    drop_p - チャンネルポインタ
                status - チャンネルコールバックステータス
                userData - トラックポインタを格納したコールバックユーザーデータ

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void ChannelCallback(SNDExChannel *drop_p, SNDExChannelCallbackStatus status, u32 userData)
{
    SNDTrack *track_p = (SNDTrack *)userData;
    SNDExChannel *ch_p;

    SDK_NULL_ASSERT(drop_p);
    SDK_NULL_ASSERT(track_p);

    if (status == SND_EX_CHANNEL_CALLBACK_RELEASE)
    {
        drop_p->prio = SND_EX_CHANNEL_RELEASE_PRIO;
        SND_FreeExChannel(drop_p);
    }
    else if (status == SND_EX_CHANNEL_CALLBACK_FINISH)
    {
        drop_p->prio = SND_EX_CHANNEL_STOP_PRIO;
        SND_FreeExChannel(drop_p);
    }

    // チャンネル参照の切断
    if (track_p->channel_list == drop_p)
    {
        track_p->channel_list = drop_p->nextLink;
        return;
    }

    ch_p = track_p->channel_list;
    SDK_NULL_ASSERT(ch_p);

    while (ch_p->nextLink != NULL)
    {
        if (ch_p->nextLink == drop_p)
        {
            ch_p->nextLink = drop_p->nextLink;
            return;
        }
        ch_p = ch_p->nextLink;
    }

    SDK_ASSERT(FALSE);
}

/*---------------------------------------------------------------------------*
  Name:         UpdateTrackChannel

  Description:  トラックが保持しているチャンネルのパラメータを更新します

  Arguments:    track_p   - トラックポインタ
                player_p  - プレイヤーポインタ
                doRelease - カウンタが0のチャンネルをリリースするかどうか

  Returns:      None.
 *---------------------------------------------------------------------------*/
/* Older form: one decay value, no release of the finished channels here. */
static void UpdateTrackChannel(SNDTrack *track_p, SNDPlayer *player_p)
{
    SNDExChannel *ch_p = track_p->channel_list;
    s32     decay
        = SND_CalcDecibelSquare(track_p->volume)
        + SND_CalcDecibelSquare(track_p->volume2) + SND_CalcDecibelSquare(player_p->volume)
        + track_p->extFader + player_p->extFader;
    s32     pan = track_p->pan + track_p->ext_pan;
    s32     pitch;

    pitch = track_p->pitch_bend;       // signed 8bit
    pitch *= track_p->bend_range << SND_PITCH_DIVISION_BIT;     // + ( 8 + 6 ) 
    pitch >>= 7;                       // -7 -> signed 15bit
    pitch += track_p->ext_pitch;       // add s16 value

    if (pan < SND_EX_CHANNEL_USER_PAN_MIN)
        pan = SND_EX_CHANNEL_USER_PAN_MIN;
    else if (pan > SND_EX_CHANNEL_USER_PAN_MAX)
        pan = SND_EX_CHANNEL_USER_PAN_MAX;

    while (ch_p != NULL)
    {
        ch_p->user_decay = (s16)decay;
        ch_p->user_pitch = (s16)pitch;
        ch_p->user_pan = (s8)pan;

        ch_p->lfo.param = track_p->mod;     // This is struct copy.

        ch_p = ch_p->nextLink;
    }
}

/*---------------------------------------------------------------------------*
  Name:         UpdatePlayerChannel

  Description:  プレイヤーの全トラックのチャンネルパラメータを更新します

  Arguments:    player_p - プレイヤーポインタ

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void UpdatePlayerChannel(SNDPlayer *player_p)
{
    SNDTrack *track_p;
    int     trackNo;

    for (trackNo = 0; trackNo < SND_TRACK_NUM_PER_PLAYER; trackNo++)
    {
        track_p = GetPlayerTrack(player_p, trackNo);
        if (track_p == NULL)
            continue;

        UpdateTrackChannel(track_p, player_p);
    }
}

/*---------------------------------------------------------------------------*
  Name:         NoteOnCommandProc

  Description:  ノートオンコマンドを処理します

  Arguments:    track_p - トラックポインタ
                player_p - プレイヤーポインタ
                key      - キー番号
                velocity - ベロシティ
                length   - ノート長

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void NoteOnCommandProc(SNDTrack *track_p,
                              SNDPlayer *player_p, int key, int velocity, s32 length)
{
    SNDExChannel *ch_p = NULL;
    SNDInstData inst;
    u32     allocChannelMask;
    s32     frames;

    // note length: ticks -> frames
    frames = length;
    {
        int     tick = player_p->tempo * player_p->tempo_ratio;

        frames *= 240;
        tick >>= 8;
        frames += tick - 1;
        frames /= tick;
    }

    SDK_MINMAX_ASSERT(key, 0, 127);
    SDK_MINMAX_ASSERT(velocity, 0, 127);

    if (track_p->tie_flag)
    {
        //-----------------------------------------------------------------------------
        // タイ

        ch_p = track_p->channel_list;
        if (ch_p != NULL)
        {
            ch_p->key = (u8)key;
            ch_p->velocity = (u8)velocity;
            // TODO: パンも更新するか？
        }
    }

    if (ch_p == NULL)
    {
        //-----------------------------------------------------------------------------
        // ノートオン
        if (!SND_ReadInstData(player_p->bank, track_p->prgNo, key, &inst))
            return;

        switch (inst.type)
        {
        case SND_INST_PCM:
        case SND_INST_DIRECTPCM:
            allocChannelMask = SND_PCM_CHANNEL_MASK;
            break;

        case SND_INST_PSG:
            allocChannelMask = SND_PSG_CHANNEL_MASK;
            break;

        case SND_INST_NOISE:
            allocChannelMask = SND_NOISE_CHANNEL_MASK;
            break;

        default:
            return;
        }

        allocChannelMask &= track_p->channel_mask;

        ch_p = SND_AllocExChannel(allocChannelMask,
                                  player_p->prio + track_p->prio,
                                  track_p->channel_mask_flag, ChannelCallback,
                                  (u32)track_p);
        if (ch_p == NULL)
            return;

        if (!SND_NoteOn(ch_p,
                        key, velocity, track_p->tie_flag ? 0 : frames, player_p->bank, &inst))
        {
            ch_p->prio = SND_EX_CHANNEL_STOP_PRIO;
            SND_FreeExChannel(ch_p);
            return;
        }

        // チャンネルリストへの結合
        ch_p->nextLink = track_p->channel_list;
        track_p->channel_list = ch_p;
    }

    //-----------------------------------------------------------------------------
    // エンベロープ更新
    if (track_p->attack != SND_TRACK_INVALID_ENVELOPE)
    {
        SND_SetExChannelAttack(ch_p, track_p->attack);
    }
    if (track_p->decay != SND_TRACK_INVALID_ENVELOPE)
    {
        SND_SetExChannelDecay(ch_p, track_p->decay);
    }
    if (track_p->sustain != SND_TRACK_INVALID_ENVELOPE)
    {
        SND_SetExChannelSustain(ch_p, track_p->sustain);
    }
    if (track_p->release != SND_TRACK_INVALID_ENVELOPE)
    {
        SND_SetExChannelRelease(ch_p, track_p->release);
    }

    //-----------------------------------------------------------------------------
    // スイープ＆ポルタメント更新
    ch_p->sweep_pitch = track_p->sweep_pitch;

    if (track_p->porta_flag)
    {
        ch_p->sweep_pitch += (s16)((track_p->porta_key - key) << SND_PITCH_DIVISION_BIT);       // TODO cast
    }
    if (track_p->porta_time == 0)
    {
        ch_p->sweep_length = frames;
    }
    else
    {
        int     length = track_p->porta_time;
        length *= length;
        length *= ch_p->sweep_pitch >= 0 ? ch_p->sweep_pitch : -ch_p->sweep_pitch;
        length >>= 5 + SND_PITCH_DIVISION_BIT;
        ch_p->sweep_length = length;
    }
    ch_p->sweep_counter = 0;

}

/*---------------------------------------------------------------------------*
  Name:         TrackSeqMain

  Description:  トラックのシーケンス処理を行います

  Arguments:    track_p - トラックポインタ
                player_p - プレイヤーポインタ
                trackNo - トラックナンバ
                doNoteOn - ノートオンするかどうか

  Returns:      シーケンス継続時には０を、完了時にはー１を返します
 *---------------------------------------------------------------------------*/
static int TrackSeqMain(SNDTrack *track_p, SNDPlayer *player_p)
{
#ifdef SDK_FINALROM
#pragma unused( trackNo )
#endif
    SNDExChannel *ch_p;
    u8      cmd;

    SDK_NULL_ASSERT(track_p);
    SDK_NULL_ASSERT(player_p);

    // チャンネルカウンタ更新
/* older library: lengths are counted in SND_ExChannelMain */

    // ウェイトチェック
    if (track_p->note_finish_wait)
    {
        if (track_p->channel_list != NULL)
            return 0;
        track_p->note_finish_wait = FALSE;
    }
    if (track_p->wait > 0)
    {
        track_p->wait--;
        if (track_p->wait > 0)
            return 0;
    }

#ifdef USE_CACHE
    // キャッシュ初期化
    InitCache(track_p->cur);
#endif

    while (track_p->wait == 0 && !track_p->note_finish_wait)
    {
        SNDSeqArgType argType;
        BOOL    useArgType = FALSE;
        BOOL    doExecCommand = TRUE;

        cmd = ReadByte(track_p);

        if (cmd == SND_MML_IF)
        {
            cmd = ReadByte(track_p);
            doExecCommand = track_p->cmp_flag;
        }
        if (cmd == SND_MML_RANDOM)
        {
            cmd = ReadByte(track_p);
            argType = SEQ_ARG_RANDOM;
            useArgType = TRUE;
        }
        if (cmd == SND_MML_VARIABLE)
        {
            cmd = ReadByte(track_p);
            argType = SEQ_ARG_VARIABLE;
            useArgType = TRUE;
        }

        if ((cmd & 0x80) == 0)
        {
            // ノートコマンド
            const u8 velocity = ReadByte(track_p);
            const s32 length = ReadArg(track_p, player_p, useArgType ? argType : SEQ_ARG_VMIDI);
            int     key = cmd + track_p->transpose;

            if (!doExecCommand)
                continue;

            if (key < 0)
                key = 0;
            else if (key > 127)
                key = 127;

            if (!track_p->mute_flag)
            {
                NoteOnCommandProc(track_p, player_p, key, velocity, length);
            }

            track_p->porta_key = (u8)key;

            if (track_p->note_wait)
            {
                track_p->wait = length;
                if (length == 0)
                {
                    track_p->note_finish_wait = TRUE;
                }
            }
        }
        else
        {
            switch (cmd & 0xf0)
            {
            case 0x80:
                {
                    s32     arg = ReadArg(track_p, player_p, useArgType ? argType : SEQ_ARG_VMIDI);

                    if (!doExecCommand)
                        break;

                    switch (cmd)
                    {
                    case SND_MML_WAIT:
                        track_p->wait = arg;
                        break;

                    case SND_MML_PRG:
                        {
                            if (arg < 0x10000)
                            {
                                track_p->prgNo = (u16)arg;
                            }
                            else
                            {
//                        OS_Printf("SND: too large prg No. %d", arg);
                            }
                            break;
                        }
                    }
                    break;
                }

            case 0x90:
                {
                    switch (cmd)
                    {
                    case SND_MML_OPEN_TRACK:
                        {
                            u8      trackNo = ReadByte(track_p);
                            u32     offset = Read24(track_p);
                            SNDTrack *new_track_p;

                            if (!doExecCommand)
                                break;

                            new_track_p = GetPlayerTrack(player_p, trackNo);
                            if (new_track_p == NULL)
                            {
                                SDK_WARNING(FALSE, "SND: opentrack for not allocated track");
                                break;
                            }
                            if (new_track_p == track_p)
                            {
                                SDK_WARNING(FALSE, "SND: opentrack for self track");
                                break;
                            }

                            CloseTrack(new_track_p, player_p);

                            StartTrack(new_track_p, track_p->base, offset);
                            break;
                        }

                    case SND_MML_JUMP:
                        {
                            u32     offset = Read24(track_p);

                            if (!doExecCommand)
                                break;

                            track_p->cur = track_p->base + offset;
                            break;
                        }

                    case SND_MML_CALL:
                        {
                            u32     offset = Read24(track_p);

                            if (!doExecCommand)
                                break;

                            if (track_p->call_stack_depth >= SND_TRACK_CALL_STACK_DEPTH)
                            {
                                SDK_WARNING(FALSE, "SND: cannot 'call' because already too deep");
                                break;
                            }

                            track_p->call_stack[track_p->call_stack_depth] = track_p->cur;
                            track_p->call_stack_depth++;
                            track_p->cur = track_p->base + offset;
                            break;
                        }
                    }
                    break;
                }

            case 0xc0:
            case 0xd0:
                {
                    u8      arg = (u8)ReadArg(track_p, player_p, useArgType ? argType : SEQ_ARG_U8);

                    if (!doExecCommand)
                        break;

                    switch (cmd)
                    {
                    case SND_MML_VOLUME:
                        track_p->volume = arg;
                        break;

                    case SND_MML_VOLUME2:
                        track_p->volume2 = arg;
                        break;

                    case SND_MML_MAIN_VOLUME:
                        player_p->volume = arg;
                        break;

                    case SND_MML_BEND_RANGE:
                        track_p->bend_range = arg;
                        break;

                    case SND_MML_PRIO:
                        track_p->prio = arg;
                        break;

                    case SND_MML_NOTE_WAIT:
                        track_p->note_wait = arg;
                        break;

                    case SND_MML_PORTA_TIME:
                        track_p->porta_time = arg;
                        break;

                    case SND_MML_MOD_DEPTH:
                        track_p->mod.depth = arg;
                        break;

                    case SND_MML_MOD_SPEED:
                        track_p->mod.speed = arg;
                        break;

                    case SND_MML_MOD_TYPE:
                        track_p->mod.target = arg;
                        break;

                    case SND_MML_MOD_RANGE:
                        track_p->mod.range = arg;
                        break;

                    case SND_MML_ATTACK:
                        track_p->attack = arg;
                        break;

                    case SND_MML_DECAY:
                        track_p->decay = arg;
                        break;

                    case SND_MML_SUSTAIN:
                        track_p->sustain = arg;
                        break;

                    case SND_MML_RELEASE:
                        track_p->release = arg;
                        break;

                    case SND_MML_LOOP_START:
                        if (track_p->call_stack_depth >= SND_TRACK_CALL_STACK_DEPTH)
                        {
                            SDK_WARNING(FALSE, "SND: cannot 'loop_start' because already too deep");
                            break;
                        }

                        track_p->call_stack[track_p->call_stack_depth] = track_p->cur;
                        track_p->loop_count[track_p->call_stack_depth] = arg;
                        track_p->call_stack_depth++;
                        break;

                    case SND_MML_TIE:
                        track_p->tie_flag = arg;
                        ReleaseTrackChannelAll(track_p, player_p, -1);
                        break;

                        
                    case SND_MML_PORTA:
                        track_p->porta_key = (u8)(arg + track_p->transpose);    // TODO: cast
                        track_p->porta_flag = TRUE;
                        ReleaseTrackChannelAll(track_p, player_p, -1);
                        break;

                    case SND_MML_PORTA_SW:
                        track_p->porta_flag = arg;
                        ReleaseTrackChannelAll(track_p, player_p, -1);
                        break;

                    case SND_MML_TRANSPOSE:
                        track_p->transpose = *(s8 *)&arg;
                        break;

                    case SND_MML_PITCH_BEND:
                        track_p->pitch_bend = *(s8 *)&arg;
                        break;

                    case SND_MML_PAN:
                        track_p->pan = (s8)(arg - SND_CHANNEL_PAN_CENTER);
                        break;

                    }
                    break;
                }

            case 0xe0:
                {
                    s16     arg =
                        (s16)ReadArg(track_p, player_p, useArgType ? argType : SEQ_ARG_S16);

                    if (!doExecCommand)
                        break;

                    switch (cmd)
                    {
                    case SND_MML_TEMPO:
                        player_p->tempo = (u16)arg;
                        break;

                    case SND_MML_MOD_DELAY:
                        track_p->mod.delay = (u16)arg;
                        break;

                    case SND_MML_SWEEP_PITCH:
                        track_p->sweep_pitch = arg;
                        break;
                    }
                    break;
                }

            case 0xb0:
                {
                    u8      varNo = ReadByte(track_p);
                    s16     arg =
                        (s16)ReadArg(track_p, player_p, useArgType ? argType : SEQ_ARG_S16);
                    vs16   *varPtr = GetVariablePtr(player_p, varNo);

                    if (!doExecCommand)
                        break;

                    if (varPtr != NULL)
                    {

                        switch (cmd)
                        {

                        case SND_MML_SETVAR:
                            *varPtr = arg;
                            break;

                        case SND_MML_ADDVAR:
                            *varPtr += arg;
                            break;

                        case SND_MML_SUBVAR:
                            *varPtr -= arg;
                            break;

                        case SND_MML_MULVAR:
                            *varPtr *= arg;
                            break;

                        case SND_MML_DIVVAR:
                            if (arg != 0)
                            {
                                *varPtr /= arg;
                            }
                            break;

                        case SND_MML_SHIFTVAR:
                            if (arg >= 0)
                            {
                                *varPtr <<= arg;
                            }
                            else
                            {
                                *varPtr >>= -arg;
                            }
                            break;

                        case SND_MML_RANDVAR:
                            {
                                s32     rand;

                                rand = SND_CalcRandom();
                                rand *= arg + 1;
                                rand >>= 16;
                                *varPtr = (s16)rand;
                                break;
                            }

                        case SND_MML_CMP_EQ:
                            track_p->cmp_flag = (*varPtr == arg);
                            break;

                        case SND_MML_CMP_GE:
                            track_p->cmp_flag = (*varPtr >= arg);
                            break;

                        case SND_MML_CMP_GT:
                            track_p->cmp_flag = (*varPtr > arg);
                            break;

                        case SND_MML_CMP_LE:
                            track_p->cmp_flag = (*varPtr <= arg);
                            break;

                        case SND_MML_CMP_LT:
                            track_p->cmp_flag = (*varPtr < arg);
                            break;

                        case SND_MML_CMP_NE:
                            track_p->cmp_flag = (*varPtr != arg);
                            break;

                        }

                    }

                    break;
                }

            case 0xf0:

                if (!doExecCommand)
                    break;

                switch (cmd)
                {

                case SND_MML_RET:
                    if (track_p->call_stack_depth == 0)
                    {
                        SDK_WARNING(FALSE, "SND: unmatched sequence command 'ret'");
                        break;
                    }

                    track_p->call_stack_depth--;
                    track_p->cur = track_p->call_stack[track_p->call_stack_depth];
                    break;

                case SND_MML_LOOP_END:
                    {
                        u8      loop_count;

                        if (track_p->call_stack_depth == 0)
                        {
                            SDK_WARNING(FALSE, "SND: unmatched sequence command 'loop_end'");
                            break;
                        }

                        loop_count = track_p->loop_count[track_p->call_stack_depth - 1];
                        if (loop_count > 0)
                        {
                            loop_count--;
                            if (loop_count == 0)
                            {
                                track_p->call_stack_depth--;
                                break;
                            }
                        }

                        track_p->loop_count[track_p->call_stack_depth - 1] = loop_count;
                        track_p->cur = track_p->call_stack[track_p->call_stack_depth - 1];
                        break;
                    }

                case SND_MML_ALLOC_TRACK:
                    SDK_ASSERTMSG(FALSE, "SND: must use alloctrack in startup code");
                    break;

                case SND_MML_FIN:
                    return -1;
                }
                break;
            }
        }
    }

    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         PlayerSeqMain

  Description:  プレイヤーのシーケンス処理を行います

  Arguments:    player_p - プレイヤーポインタ
                doNoteOn - ノートオンするかどうか

  Returns:      継続時には０を、完了時には１を返します
 *---------------------------------------------------------------------------*/
static int PlayerSeqMain(SNDPlayer *player_p)
{
    SNDTrack *track_p;
    BOOL    active_flag = FALSE;
    int     trackNo;

    for (trackNo = 0; trackNo < SND_TRACK_NUM_PER_PLAYER; trackNo++)
    {
        track_p = GetPlayerTrack(player_p, trackNo);
        if (track_p == NULL)
            continue;
        if (track_p->cur == NULL)
            continue;

        if (TrackSeqMain(track_p, player_p) == 0)
        {
            active_flag = TRUE;
        }
        else
        {
            ClosePlayerTrack(player_p, trackNo);
        }
    }

    if (!active_flag)
        return 1;

    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         GetVariablePtr

  Description:  変数のポインタを取得します

  Arguments:    player_p - プレイヤーポインタ
                varNo    - 変数番号

  Returns:      変数のポインタ
 *---------------------------------------------------------------------------*/
static vs16 *GetVariablePtr(SNDPlayer *player_p, int varNo)
{
    SDK_MINMAX_ASSERT(varNo, 0, SND_PLAYER_VARIABLE_NUM + SND_GLOBAL_VARIABLE_NUM);
    SDK_WARNING(SNDi_SharedWork != NULL,
                "SND: Cannot use sequence variable because shared work don't set");

    if (SNDi_SharedWork == NULL)
    {
        return NULL;
    }

    if (varNo < SND_PLAYER_VARIABLE_NUM)
    {
        return &SNDi_SharedWork->player[player_p->myNo].variable[varNo];
    }
    else
    {
        return &SNDi_SharedWork->globalVariable[varNo - SND_PLAYER_VARIABLE_NUM];
    }

    return NULL;
}

/*---------------------------------------------------------------------------*
  Name:         AllocTrack

  Description:  トラックを確保します

  Arguments:    None.

  Returns:      確保できたときは、トラックID
                確保できなかったときは、-1 を返します
 *---------------------------------------------------------------------------*/
static int AllocTrack(void)
{
    SNDTrack *track_p;
    int     trackID;

    for (trackID = 0; trackID < SND_TRACK_NUM; trackID++)
    {
        track_p = &SNDi_Work.track[trackID];

        if (!track_p->active_flag)
        {
            track_p->active_flag = TRUE;
            return trackID;
        }
    }

    return -1;
}


/*====== End of snd_seq.c ======*/
