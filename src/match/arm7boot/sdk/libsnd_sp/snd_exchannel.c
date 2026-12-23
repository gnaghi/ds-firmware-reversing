/* nioufw-cc: 2004/b56 */  /* the firmware sound library was built with mwccarm 2.0 build 56 (2004) */
/* nioufw-include-local: ../include_snd */
/* nioufw: NitroSDK 3.2 snd_exchannel.c compiled with the NitroSDK 2.0 RC3 headers (directive below), i.e. the
   firmware's older SNDExChannel layout (no pan_range, u32 callback_data). 3.x-only code is kept under
   #if SDK_VERSION_MAJOR >= 3 (pan range, SND_GetLockedChannel). Adapted 2026-09-23.
   nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - SND - libraries
  File:     snd_exchannel.c

  Copyright 2004-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: snd_exchannel.c,v $
  Revision 1.3  2006/01/18 02:12:29  kitase_hirotake
  do-indent

  Revision 1.2  2005/09/26 05:20:51  ida
  ボリュームモジュレーションによる計算誤差対策

  Revision 1.1  2005/04/12 06:16:12  ida
  SNDをNITRO-SDKへ移設

  Revision 1.18  2005/03/23 04:47:05  ida
  SDK_FROM_TOOL対応

  Revision 1.17  2005/03/02 00:42:26  ida
  パンレンジがインストのパンにも影響するように変更

  Revision 1.16  2005/02/21 02:37:17  ida
  警告対策

  Revision 1.15  2005/02/16 07:48:49  ida
  SND_GetLockedChannel関数追加

  Revision 1.14  2004/11/18 01:02:49  ida
  fix wrong channel stop bug when invalidate wave

  Revision 1.13  2004/10/07 05:56:15  ida
  use SND_CHANNEL_PAN_CENTER

  Revision 1.12  2004/10/07 02:56:03  ida
  fix typo SND_CHANNEL_LOOP_REPEAT

  Revision 1.11  2004/10/06 02:24:22  ida
  add user_decay2

  Revision 1.10  2004/10/05 07:01:49  ida
  sequence manage channel counter

  Revision 1.9  2004/08/10 02:29:41  ida
  add SND_StopUnlockedChannel

  Revision 1.8  2004/08/02 05:30:11  ida
  workaround channel status

  Revision 1.7  2004/07/16 06:42:49  ida
  fix Project name

  Revision 1.6  2004/07/13 05:43:28  ida
  base_note -> original_key

  Revision 1.5  2004/07/09 06:52:25  ida
  change SND_AllocExChannel interface

  Revision 1.4  2004/07/07 05:04:14  ida
  SNDWave -> SNDWaveParam

  Revision 1.3  2004/07/05 06:28:24  ida
  SND_CalcVolume -> SND_CalcChannelVolume

  Revision 1.2  2004/06/28 07:13:22  ida
  SND_CHANNEL_CLOCK -> SND_TIMER_CLOCK

  Revision 1.1  2004/06/23 06:23:12  ida
  snd_channel.c -> snd_exchannel.c

  Revision 1.12  2004/06/21 01:12:29  ida
  workaround channel lock

  Revision 1.11  2004/06/09 08:48:28  ida
  add SND_StopChannels

  Revision 1.10  2004/06/08 00:52:31  ida
  unuse MI_CpuCopy

  Revision 1.9  2004/05/19 02:43:12  ida
  modify release table

  Revision 1.8  2004/05/11 08:07:42  ida
  fix wrong comment

  Revision 1.7  2004/05/07 07:34:05  ida
  add comments

  Revision 1.6  2004/05/06 02:02:44  ida
  add SNDChannel::myNo

  Revision 1.5  2004/05/06 01:40:47  ida
  use doPeriodicProc flag

  Revision 1.4  2004/05/05 23:58:16  ida
  add comments

  Revision 1.3  2004/04/26 02:55:50  ida
  add SND_InvalidateWave

  Revision 1.2  2004/04/02 11:33:59  ida
  add comments

  Revision 1.1  2004/03/26 06:25:52  ida
  create snd_drv

  Revision 1.21  2004/03/25 10:00:20  ida
  add SNDi_SetChannelParam

  Revision 1.20  2004/03/24 06:23:08  ida
  SNDi_Snd -> SNDi_

  Revision 1.19  2004/03/22 02:12:02  ida
  add lock channel

  Revision 1.18  2004/03/16 02:07:15  ida
  use CpuCopy32

  Revision 1.17  2004/03/12 05:26:13  ida
  add sweep command

  Revision 1.16  2004/03/12 04:59:51  ida
  sweep_key -> sweep_pitch

  Revision 1.15  2004/03/12 02:16:05  ida
  add comment

  Revision 1.14  2004/03/10 06:31:40  ida
  SND_Snd -> SND_

  Revision 1.13  2004/03/08 05:49:39  ida
  rename channel.c -> snd_channel.c

  Revision 1.3  2004/02/20 07:39:11  ida
  modify set release function

  Revision 1.2  2004/02/19 07:19:44  ida
  NNS_ -> SND_

  Revision 1.1  2004/02/19 07:07:52  ida
  add NITRO System snd libraries

  Revision 1.3  2004/02/19 04:04:41  ida
  modify envelope

  Revision 1.2  2004/02/16 07:14:32  ida
  using MI library

  Revision 1.1  2004/02/13 01:42:05  ida
  initial version

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
/* nioufw: the firmware ARM7 sound library sits between NITRO SDK 2.0RC3 and 2.2: old forms under
   NIOUFW_SND_OLD (no auto_sweep test in SweepMain, ...). */
#define NIOUFW_SND_OLD

#include <nitro/snd/common/exchannel.h>

#include <nitro/snd/common/util.h>
#include <nitro/snd/common/work.h>

/* nioufw: with the 2.0 RC3 headers the envelope helper and its shift are not declared */
#ifndef SND_EX_CHANNEL_ENV_DECAY_SHIFT
#define SND_EX_CHANNEL_ENV_DECAY_SHIFT 7
#endif
s32     SND_UpdateExChannelEnvelope(SNDExChannel *ch_p, BOOL doPeriodicProc);
typedef u32 SNDExCallbackData;      /* callback_data is a u32 in the 2.0 headers */

#ifndef SDK_FROM_TOOL

#else

#define HW_CPU_CLOCK_ARM7           33513982
#define HW_CPU_CLOCK_ARM9           67027964

#define SDK_ASSERT(exp)           ((void) 0)
#define SDK_NULL_ASSERT(exp)           ((void) 0)
#define SDK_MINMAX_ASSERT(exp, min, max)           ((void) 0)

#endif

/******************************************************************************
    macro definition
 ******************************************************************************/

#define SND_ENV_DECAY_RATIO ( 1 << SND_EX_CHANNEL_ENV_DECAY_SHIFT )

#define SND_EX_CHANNEL_ENVDECAY_INIT ( SND_VOLUME_DB_MIN << SND_EX_CHANNEL_ENV_DECAY_SHIFT )
#define SND_EX_CHANNEL_KEY_INIT          60
#define SND_EX_CHANNEL_ORIGINAL_KEY_INIT 60
#define SND_EX_CHANNEL_VELOCITY_INIT    127
#define SND_EX_CHANNEL_PAN_INIT           0

#define SND_EX_CHANNEL_ATTACK_INIT  127
#define SND_EX_CHANNEL_DECAY_INIT   127
#define SND_EX_CHANNEL_SUSTAIN_INIT 127
#define SND_EX_CHANNEL_RELEASE_INIT 127

#define FREQ_C4 261.6255653
#define PSG_TIMER_C4 ( (u16)( SND_TIMER_CLOCK / ( 8 * FREQ_C4 ) ) )

#define ARRAY_SIZE( array ) ( sizeof( (array) ) / sizeof( (array)[0] ) )

/******************************************************************************
    static variables
 ******************************************************************************/

static u32 sLockChannel;
static u32 sWeakLockChannel;

/******************************************************************************
    static function declaration
 ******************************************************************************/

static void StartExChannel(SNDExChannel *ch_p, s32 length);
static BOOL CompareExChannelVolume(const SNDExChannel *cp1, const SNDExChannel *cp2);
static s32 SweepMain(SNDExChannel *ch_p, BOOL doPeriodicProc);
static s32 LfoMain(SNDExChannel *ch_p, BOOL doPeriodicProc);
static void InitAllocExChannel(SNDExChannel *ch_p,
                               SNDExChannelCallback callback, SNDExCallbackData callbackData, int prio);

static u16 CalcRelease(int release);

/******************************************************************************
    public function
 ******************************************************************************/

/*---------------------------------------------------------------------------*
  Name:         SND_ExChannelInit

  Description:  全 SNDExChannel 構造体の初期化
                ロック用チャンネルのクリア

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_ExChannelInit(void)
{
    SNDExChannel *ch_p;
    int     ch;

    for (ch = 0; ch < SND_CHANNEL_NUM; ch++)
    {
        ch_p = &SNDi_Work.channel[ch];

        ch_p->myNo = (u8)ch;
        ch_p->sync_flag = 0;
        ch_p->active_flag = FALSE;
    }

    sLockChannel = 0;
    sWeakLockChannel = 0;
}

/*---------------------------------------------------------------------------*
  Name:         SND_UpdateExChannel

  Description:  チャンネルレジスタの更新

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_UpdateExChannel(void)
{
    SNDExChannel *ch_p;
    int     ch;

    for (ch = 0; ch < SND_CHANNEL_NUM; ch++)
    {
        ch_p = &SNDi_Work.channel[ch];

        if (!ch_p->sync_flag)
            continue;

        if (ch_p->sync_flag & SND_EX_CHANNEL_UPDATE_STOP)
        {
            SND_StopChannel(ch, FALSE);
        }

        if (ch_p->sync_flag & SND_EX_CHANNEL_UPDATE_START)
        {
            switch (ch_p->type)
            {
            case SND_EX_CHANNEL_PCM:
                SND_SetupChannelPcm(ch,
                                    ch_p->data,
                                    (SNDWaveFormat)(ch_p->wave.format),
                                    ch_p->wave.
                                    loopflag ? SND_CHANNEL_LOOP_REPEAT : SND_CHANNEL_LOOP_1SHOT,
                                    ch_p->wave.loopstart, (int)(ch_p->wave.looplen),
                                    ch_p->volume & 0xff, (SNDChannelDataShift)(ch_p->volume >> 8),
                                    ch_p->timer, ch_p->pan);
                break;

            case SND_EX_CHANNEL_PSG:
                SND_SetupChannelPsg(ch,
                                    ch_p->duty,
                                    ch_p->volume & 0xff,
                                    (SNDChannelDataShift)(ch_p->volume >> 8),
                                    ch_p->timer, ch_p->pan);
                break;

            case SND_EX_CHANNEL_NOISE:
                SND_SetupChannelNoise(ch,
                                      ch_p->volume & 0xff,
                                      (SNDChannelDataShift)(ch_p->volume >> 8),
                                      ch_p->timer, ch_p->pan);
                break;
            }
        }
        else
        {
            if (ch_p->sync_flag & SND_EX_CHANNEL_UPDATE_TIMER)
            {
                SND_SetChannelTimer(ch, ch_p->timer);
            }
            if (ch_p->sync_flag & SND_EX_CHANNEL_UPDATE_VOLUME)
            {
                SND_SetChannelVolume(ch,
                                     ch_p->volume & 0xff, (SNDChannelDataShift)(ch_p->volume >> 8));
            }
            if (ch_p->sync_flag & SND_EX_CHANNEL_UPDATE_PAN)
            {
                SND_SetChannelPan(ch, ch_p->pan);
            }
        }
    }

    // スタートはできるだけ同タイミング行う

    for (ch = 0; ch < SND_CHANNEL_NUM; ch++)
    {
        ch_p = &SNDi_Work.channel[ch];

        if (!ch_p->sync_flag)
            continue;

        if (ch_p->sync_flag & SND_EX_CHANNEL_UPDATE_START)
        {
            SND_StartChannel(ch);
        }

        ch_p->sync_flag = 0;
    }
}

/*---------------------------------------------------------------------------*
  Name:         SND_ExChannelMain

  Description:  チャンネルのフレームワーク

  Arguments:    doPeriodicProc - 周期処理を行うかどうかのフラグ

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_ExChannelMain(BOOL doPeriodicProc)
{
    SNDExChannel *ch_p;
    int     ch;

    for (ch = 0; ch < SND_CHANNEL_NUM; ch++)
    {
        s32     decay = 0;
        s32     pitch = 0;
        s32     pan = 0;

        ch_p = &SNDi_Work.channel[ch];

        if (!ch_p->active_flag)
            continue;

        // 開始・停止処理
        if (ch_p->start_flag)
        {
            ch_p->sync_flag |= SND_EX_CHANNEL_UPDATE_START;

            ch_p->start_flag = FALSE;
        }
        else
        {
            if (!SND_IsChannelActive(ch))
            {
                // 波形停止
                if (ch_p->callback != NULL)
                {
                    ch_p->callback(ch_p, SND_EX_CHANNEL_CALLBACK_FINISH, ch_p->callback_data);
                }
                else
                {
                    ch_p->prio = SND_EX_CHANNEL_STOP_PRIO;
                }
                ch_p->volume = 0;      // for priority
                ch_p->active_flag = FALSE;
                continue;
            }
        }

        // ベロシティ
        decay += SND_CalcDecibelSquare(ch_p->velocity);

        // キー
        pitch += (ch_p->key - ch_p->original_key) << SND_PITCH_DIVISION_BIT;

        // エンベロープ
        decay += SND_UpdateExChannelEnvelope(ch_p, doPeriodicProc);

        // スイープ処理
        pitch += SweepMain(ch_p, doPeriodicProc);


        // LFO
        {
            s32     lfo_value = LfoMain(ch_p, doPeriodicProc);

            switch (ch_p->lfo.param.target)
            {
            case SND_LFO_VOLUME:
                decay += lfo_value;
                break;
            case SND_LFO_PITCH:
                pitch += lfo_value;
                break;
            case SND_LFO_PAN:
                pan += lfo_value;
                break;
            }
        }

        // user parameter
        decay += ch_p->user_decay;
        pitch += ch_p->user_pitch;
        pan += ch_p->user_pan;

        // pan
        pan += ch_p->init_pan;

        // 減衰完了チェック
        if (ch_p->env_status == SND_ENV_RELEASE)
        {
            if (decay <= SND_VOLUME_DB_MIN)
            {
                // 減衰完了                
                ch_p->sync_flag = SND_EX_CHANNEL_UPDATE_STOP;   // NOTE: UPDATE_STOPの時は、代入で OR ではない

                if (ch_p->callback != NULL)
                {
                    ch_p->callback(ch_p, SND_EX_CHANNEL_CALLBACK_FINISH, ch_p->callback_data);
                }
                else
                {
                    ch_p->prio = SND_EX_CHANNEL_STOP_PRIO;
                }
                ch_p->volume = 0;      // for priority
                ch_p->active_flag = FALSE;
                continue;
            }
        }

        // レジスタ計算
        {
            u16     timer;
            u16     volume;

            volume = SND_CalcChannelVolume(decay);

            timer = SND_CalcTimer(ch_p->wave.timer, pitch);
            if (ch_p->type == SND_EX_CHANNEL_PSG)
            {
                // 歪み対策
                timer &= 0xfffc;
            }

            pan += SND_CHANNEL_PAN_CENTER;
            if (pan < 0)
                pan = 0;
            else if (pan > SND_CHANNEL_PAN_MAX)
                pan = SND_CHANNEL_PAN_MAX;

            if (volume != ch_p->volume)
            {
                ch_p->volume = volume;
                ch_p->sync_flag |= SND_EX_CHANNEL_UPDATE_VOLUME;
            }
            if (timer != ch_p->timer)
            {
                ch_p->timer = timer;
                ch_p->sync_flag |= SND_EX_CHANNEL_UPDATE_TIMER;
            }
            if (pan != ch_p->pan)
            {
                ch_p->pan = (u8)pan;
                ch_p->sync_flag |= SND_EX_CHANNEL_UPDATE_PAN;
            }
        }

/* nioufw: still compiled in the firmware library */
        // カウンター処理
        if (doPeriodicProc && ch_p->length > 0)
        {
            ch_p->length--;

            if (ch_p->length == 0)
            {
                if (ch_p->callback != NULL)
                {
                    ch_p->callback(ch_p, SND_EX_CHANNEL_CALLBACK_RELEASE, ch_p->callback_data);
                }
                else
                {
                    ch_p->prio = SND_EX_CHANNEL_RELEASE_PRIO;
                }
                SND_ReleaseExChannel(ch_p);
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         SND_StartExChannelPcm

  Description:  チャンネルでPCMを再生します

  Arguments:    ch_p - チャンネルポインタ
                wave - 波形情報構造体のポインタ
                data - 波形データアドレス
                length - 発音長

  Returns:      成功したかどうか
 *---------------------------------------------------------------------------*/
BOOL SND_StartExChannelPcm(SNDExChannel *ch_p,
                           const struct SNDWaveParam *wave, const void *data, s32 length)
{
    const u32 *src_p = (const u32 *)wave;
    u32    *dest_p = (u32 *)&ch_p->wave;

    ch_p->type = SND_EX_CHANNEL_PCM;

    // NOTE: maybe MainMemory Access
    ch_p->wave = *wave;

    ch_p->data = data;

    StartExChannel(ch_p, length);

    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         SND_StartExChannelPsg

  Description:  チャンネルでPSGを再生します

  Arguments:    ch_p - チャンネルポインタ
                duty - デューティ比
                length - 発音長

  Returns:      成功したかどうか
 *---------------------------------------------------------------------------*/
BOOL SND_StartExChannelPsg(SNDExChannel *ch_p, SNDDuty duty, s32 length)
{
    if (ch_p->myNo < SND_PSG_CHANNEL_MIN)
        return FALSE;
    if (ch_p->myNo > SND_PSG_CHANNEL_MAX)
        return FALSE;

    ch_p->type = SND_EX_CHANNEL_PSG;
    ch_p->duty = duty;

    ch_p->wave.timer = PSG_TIMER_C4;

    StartExChannel(ch_p, length);

    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         SND_StartExChannelNoise

  Description:  チャンネルでノイズを再生します

  Arguments:    ch_p - チャンネルポインタ
                length - 発音長

  Returns:      成功したかどうか
 *---------------------------------------------------------------------------*/
BOOL SND_StartExChannelNoise(SNDExChannel *ch_p, s32 length)
{
    if (ch_p->myNo < SND_NOISE_CHANNEL_MIN)
        return FALSE;
    if (ch_p->myNo > SND_NOISE_CHANNEL_MAX)
        return FALSE;

    ch_p->type = SND_EX_CHANNEL_NOISE;
    ch_p->wave.timer = PSG_TIMER_C4;

    StartExChannel(ch_p, length);

    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         SND_UpdateExChannelEnvelope

  Description:  エンベロープの更新

  Arguments:    ch_p - チャンネルポインタ
                doPeriodicProc - カウンタを進めるかどうか

  Returns:      現在値を返す
 *---------------------------------------------------------------------------*/
s32 SND_UpdateExChannelEnvelope(SNDExChannel *ch_p, BOOL doPeriodicProc)
{
    if (doPeriodicProc)
    {
        switch (ch_p->env_status)
        {
        case SND_ENV_ATTACK:
            {
                s32     env_decay_s32 = -ch_p->env_decay;

                env_decay_s32 *= ch_p->attack;
                env_decay_s32 >>= 8;

                ch_p->env_decay = -env_decay_s32;

                if (ch_p->env_decay == 0)
                {
                    ch_p->env_status = SND_ENV_DECAY;
                }
                break;
            }

        case SND_ENV_DECAY:
            {
                const s32 sustain_decay =
                    SND_CalcDecibelSquare(ch_p->sustain) << SND_EX_CHANNEL_ENV_DECAY_SHIFT;

                ch_p->env_decay -= ch_p->decay;
                if (ch_p->env_decay > sustain_decay)
                {
                    break;
                }
                ch_p->env_decay = sustain_decay;
                ch_p->env_status = SND_ENV_SUSTAIN;
                break;
            }

        case SND_ENV_SUSTAIN:
            // do Nothing
            break;

        case SND_ENV_RELEASE:
            ch_p->env_decay -= ch_p->release;
            break;
        }
    }

    return ch_p->env_decay >> SND_EX_CHANNEL_ENV_DECAY_SHIFT;
}

/*---------------------------------------------------------------------------*
  Name:         SND_SetExChannelAttack

  Description:  エンベロープのアタックを設定します

  Arguments:    ch_p - チャンネルポインタ
                attack - アタック値

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_SetExChannelAttack(SNDExChannel *ch_p, int attack)
{
    static const u8 attack_table[127 - 109 + 1] = {
        0, 1, 5, 14, 26, 38, 51, 63, 73, 84,
        92, 100, 109, 116, 123, 127, 132, 137, 143
    };

    SDK_MINMAX_ASSERT(attack, 0, 127);

    if (attack < 109)
    {
        ch_p->attack = (u8)(255 - attack);
    }
    else
    {
        ch_p->attack = attack_table[127 - attack];
    }
}

/*---------------------------------------------------------------------------*
  Name:         SND_SetExChannelDecay

  Description:  エンベロープのディケイを設定します

  Arguments:    ch_p - チャンネルポインタ
                decay - ディケイ値

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_SetExChannelDecay(SNDExChannel *ch_p, int decay)
{
    SDK_MINMAX_ASSERT(decay, 0, 127);

    ch_p->decay = CalcRelease(decay);
}

/*---------------------------------------------------------------------------*
  Name:         SND_SetExChannelSustain

  Description:  エンベロープのサステインを設定します

  Arguments:    ch_p - チャンネルポインタ
                sustain - サステイン値

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_SetExChannelSustain(SNDExChannel *ch_p, int sustain)
{
    SDK_MINMAX_ASSERT(sustain, 0, 127);

    ch_p->sustain = (u8)sustain;
}

/*---------------------------------------------------------------------------*
  Name:         SND_SetExChannelRelease

  Description:  エンベロープのリリースを設定します

  Arguments:    ch_p - チャンネルポインタ
                release - リリース値

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_SetExChannelRelease(SNDExChannel *ch_p, int release)
{
    SDK_MINMAX_ASSERT(release, 0, 127);

    ch_p->release = CalcRelease(release);
}

/*---------------------------------------------------------------------------*
  Name:         SND_ReleaseExChannel

  Description:  チャンネルをリリース状態にします

  Arguments:    ch_p - チャンネルポインタ

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_ReleaseExChannel(SNDExChannel *ch_p)
{
    ch_p->env_status = SND_ENV_RELEASE;
}

/*---------------------------------------------------------------------------*
  Name:         SND_IsExChannelActive

  Description:  チャンネルが再生中かどうか調べます

  Arguments:    ch_p - チャンネルポインタ

  Returns:      再生中かどうかのフラグ
 *---------------------------------------------------------------------------*/
BOOL SND_IsExChannelActive(SNDExChannel *ch_p)
{
    SDK_NULL_ASSERT(ch_p);

    return ch_p->active_flag;
}

/*---------------------------------------------------------------------------*
  Name:         SND_AllocExChannel

  Description:  チャンネルを確保します

  Arguments:    chBitMask - チャンネルビットマスク
                prio - プライオリティ
                strongRequest - 弱いロックチャンネル確保を許可するか
                callback - チャンネルコールバック関数
                callbackData - チャンネルコールバック関数のユーザー引数

  Returns:      確保したチャンネルのポインタ
                確保できなかった場合はNULL
 *---------------------------------------------------------------------------*/
SNDExChannel *SND_AllocExChannel(u32 chBitMask,
                                 int prio,
                                 BOOL strongRequest,
                                 SNDExChannelCallback callback, SNDExCallbackData callbackData)
{
    // 空きチャンネル探索優先順位
    //  １．ＰＣＭ再生のみのチャンネル
    //  ２．単体キャプチャー可能なチャンネル
    //  ３．キャプチャー出力に使うチャンネル
    //  ４．ＰＳＧやノイズと共用するチャンネル
    static const u8 channel_order[SND_CHANNEL_NUM] = {
        4, 5, 6, 7,                    // pcm only
        2, 0,                          // pcm only but can capture
        3, 1,                          // pcm only but use capture out
        8, 9, 10, 11, 14, 12, 15, 13   // share psg or noise
    };
    SNDExChannel *ch_p;
    int     i;

    chBitMask &= ~sLockChannel;
    if (!strongRequest)
        chBitMask &= ~sWeakLockChannel;

    // find lowest priority channel
    ch_p = NULL;
    for (i = 0; i < SND_CHANNEL_NUM; i++)
    {
        SNDExChannel *ch2_p;
        int     chNo;

        chNo = channel_order[i];
        if ((chBitMask & (1 << chNo)) == 0)
            continue;

        ch2_p = &SNDi_Work.channel[chNo];

        if (ch_p == NULL)
        {
            ch_p = ch2_p;
            continue;
        }

        if (ch2_p->prio > ch_p->prio)
            continue;
        if (ch2_p->prio == ch_p->prio)
        {
            if (CompareExChannelVolume(ch_p, ch2_p) >= 0)
                continue;
        }

        ch_p = ch2_p;
    }

    if (ch_p == NULL)
        return NULL;
    if (prio < ch_p->prio)
        return NULL;

    if (ch_p->callback != NULL)
    {
        ch_p->callback(ch_p, SND_EX_CHANNEL_CALLBACK_DROP, ch_p->callback_data);
    }
    ch_p->sync_flag = SND_EX_CHANNEL_UPDATE_STOP;       // NOTE: UPDATE_STOPの時は、代入で OR ではない
    ch_p->active_flag = FALSE;

    InitAllocExChannel(ch_p, callback, callbackData, prio);

    return ch_p;
}

/*---------------------------------------------------------------------------*
  Name:         SND_FreeExChannel

  Description:  チャンネルを解放します

  Arguments:    ch_p - チャンネルポインタ

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_FreeExChannel(SNDExChannel *ch_p)
{
    if (ch_p == NULL)
        return;

    ch_p->callback = NULL;
    ch_p->callback_data = 0;
}

/*---------------------------------------------------------------------------*
  Name:         SND_StopUnlockedChannel

  Description:  非ロックチャンネルの停止

  Arguments:    chBitMask - 停止するチャンネルのビットマスク
                flags     - フラグ

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_StopUnlockedChannel(u32 chBitMask, u32 flags)
{
    SNDExChannel *ch_p;
    u32     mask = chBitMask;
    int     chNo;

    (void)flags;

    for (chNo = 0; chNo < SND_CHANNEL_NUM && mask != 0; chNo++, mask >>= 1)
    {
        if ((mask & 0x01) == 0)
            continue;

        ch_p = &SNDi_Work.channel[chNo];

        if ((sLockChannel & (1 << chNo)) == 0)  // ロックされていないとき
        {
            // チャンネルの強制停止を行う

            if (ch_p->callback != NULL)
            {
                ch_p->callback(ch_p, SND_EX_CHANNEL_CALLBACK_DROP, ch_p->callback_data);
            }

            SND_StopChannel(chNo, FALSE);
            ch_p->prio = SND_EX_CHANNEL_STOP_PRIO;
            SND_FreeExChannel(ch_p);

            ch_p->sync_flag = 0;
            ch_p->active_flag = FALSE;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         SND_LockChannel

  Description:  チャンネルのロック

  Arguments:    chBitMask - ロックするチャンネルのビットマスク
                flags     - フラグ

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_LockChannel(u32 chBitMask, u32 flags)
{
    SNDExChannel *ch_p;
    u32     mask = chBitMask;
    int     chNo;

    for (chNo = 0; chNo < SND_CHANNEL_NUM && mask != 0; chNo++, mask >>= 1)
    {
        if ((mask & 0x01) == 0)
            continue;

        ch_p = &SNDi_Work.channel[chNo];

        if ((sLockChannel & (1 << chNo)) == 0)  // ロックされていないとき
        {
            // チャンネルの強制停止を行う

            if (ch_p->callback != NULL)
            {
                ch_p->callback(ch_p, SND_EX_CHANNEL_CALLBACK_DROP, ch_p->callback_data);
            }

            SND_StopChannel(chNo, FALSE);
            ch_p->prio = SND_EX_CHANNEL_STOP_PRIO;
            SND_FreeExChannel(ch_p);

            ch_p->sync_flag = 0;
            ch_p->active_flag = FALSE;
        }
    }

    if (flags & SND_LOCK_IMPLIED_ALLOC_CHANNEL)
    {
        sWeakLockChannel |= chBitMask;
    }
    else
    {
        sLockChannel |= chBitMask;
    }
}

/*---------------------------------------------------------------------------*
  Name:         SND_UnlockChannel

  Description:  チャンネルのアンロック

  Arguments:    chBitMask - アンロックするチャンネルのビットマスク
                flags     - フラグ

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_UnlockChannel(u32 chBitMask, u32 flags)
{
    if (flags & SND_LOCK_IMPLIED_ALLOC_CHANNEL)
    {
        sWeakLockChannel &= ~chBitMask;
    }
    else
    {
        sLockChannel &= ~chBitMask;
    }
}

/*---------------------------------------------------------------------------*
  Name:         SND_GetLockedChannel

  Description:  ロックされたチャンネルの取得

  Arguments:    flags     - フラグ

  Returns:      ロックされたチャンネルのビットマスク
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         SND_InvalidateWave

  Description:  指定領域の波形データを使用しているチャンネルを無効化します

  Arguments:    start - 領域の先頭アドレス
                end   - 領域の終了アドレス

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_InvalidateWave(const void *start, const void *end)
{
    SNDExChannel *ch_p;
    u8      ch;

    for (ch = 0; ch < SND_CHANNEL_NUM; ch++)
    {
        ch_p = &SNDi_Work.channel[ch];


        if (ch_p->type != SND_EX_CHANNEL_PCM)
            continue;

        if (start <= ch_p->data && ch_p->data <= end)
        {
            ch_p->start_flag = FALSE;
            SND_StopChannel(ch, FALSE);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         SND_InitLfoParam

  Description:  LFOパラメータ構造体を初期化します

  Arguments:    lfo - LFOパラメータ構造体のポインタ

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SND_InitLfoParam(SNDLfoParam *lfo)
{
    lfo->target = SND_LFO_PITCH;
    lfo->depth = 0;
    lfo->range = 1;
    lfo->speed = 16;
    lfo->delay = 0;
}

void SND_StartLfo(SNDLfo *lfo)
{
    lfo->counter = 0;
    lfo->delay_counter = 0;
}

void SND_UpdateLfo(SNDLfo *lfo)
{
    u32     offset;

    if (lfo->delay_counter < lfo->param.delay)
    {
        ++lfo->delay_counter;
        return;
    }

    offset = lfo->counter;
    offset += lfo->param.speed << 6;   // TODO: MagicNumber
    offset >>= 8;                      // TODO: MagicNumber
    while (offset >= SND_SIN_PERIOD)
    {
        offset -= SND_SIN_PERIOD;
    }
    offset <<= 8;                      // TODO

    lfo->counter += lfo->param.speed << 6;      // TODO: MagicNumber
    lfo->counter &= 0xff;

    lfo->counter |= offset;
}

s32 SND_GetLfoValue(SNDLfo *lfo)
{
    u32     offset;

    if (lfo->param.depth == 0)
        return 0;
    if (lfo->delay_counter < lfo->param.delay)
        return 0;

    offset = lfo->counter;
    offset >>= 8;                      // TODO

    return SND_SinIdx((int)offset) * lfo->param.depth * lfo->param.range;
}

/******************************************************************************
    static function
 ******************************************************************************/

static u16 CalcRelease(int release)
{
    SDK_MINMAX_ASSERT(release, 0, 127);

    if (release == 127)
        return 65535;
    if (release == 126)
        return (120 << SND_EX_CHANNEL_ENV_DECAY_SHIFT);

    if (release < 50)
    {
        return (u16)((release << 1) + 1);
    }
    else
    {
        return (u16)((60 << SND_EX_CHANNEL_ENV_DECAY_SHIFT) / (126 - release));
    }
}

/* Older form: no auto_sweep / user_decay2 init, envelope fields set directly. */
static void InitAllocExChannel(SNDExChannel *ch_p,
                               SNDExChannelCallback callback, SNDExCallbackData callbackData, int prio)
{
    ch_p->nextLink = NULL;

    ch_p->callback = callback;
    ch_p->callback_data = callbackData;

    ch_p->length = 0;

    ch_p->prio = (u8)prio;
    ch_p->volume = 127;

    ch_p->start_flag = FALSE;

    ch_p->key = SND_EX_CHANNEL_KEY_INIT;
    ch_p->original_key = SND_EX_CHANNEL_ORIGINAL_KEY_INIT;
    ch_p->velocity = SND_EX_CHANNEL_VELOCITY_INIT;
    ch_p->init_pan = SND_EX_CHANNEL_PAN_INIT;

    ch_p->user_decay = 0;
    ch_p->user_pitch = 0;
    ch_p->user_pan = 0;

    ch_p->sweep_pitch = 0;
    ch_p->sweep_length = 0;
    ch_p->sweep_counter = 0;

    ch_p->attack = SND_EX_CHANNEL_ATTACK_INIT;
    ch_p->decay = SND_EX_CHANNEL_DECAY_INIT;
    ch_p->sustain = SND_EX_CHANNEL_SUSTAIN_INIT;
    ch_p->release = SND_EX_CHANNEL_RELEASE_INIT;

    SND_InitLfoParam(&ch_p->lfo.param);
}

static void StartExChannel(SNDExChannel *ch_p, s32 length)
{
    ch_p->env_decay = SND_EX_CHANNEL_ENVDECAY_INIT;
    ch_p->env_status = SND_ENV_ATTACK;

    ch_p->length = length;

    SND_StartLfo(&ch_p->lfo);

    ch_p->start_flag = TRUE;
    ch_p->active_flag = TRUE;
}

// return  1 if cp1 < cp2
// return -1 if cp1 > cp2
// return  0 if cp1 == cp2
static BOOL CompareExChannelVolume(const SNDExChannel *cp1, const SNDExChannel *cp2)
{
    static const u8 shift[4] = { 0, 1, 2, 4 };
    int     vol1;
    int     vol2;

    vol1 = cp1->volume & 0xff;
    vol2 = cp2->volume & 0xff;

    vol1 <<= 4;
    vol2 <<= 4;

    vol1 >>= shift[cp1->volume >> 8];
    vol2 >>= shift[cp2->volume >> 8];

    if (vol1 != vol2)
    {
        return vol1 < vol2 ? 1 : -1;
    }

    return 0;
}

static s32 SweepMain(SNDExChannel *ch_p, BOOL doPeriodicProc)
{
    s64     sweep_s64;

    if (ch_p->sweep_pitch == 0)
        return 0;
    if (ch_p->sweep_counter >= ch_p->sweep_length)
        return 0;

    sweep_s64 = ch_p->sweep_pitch;
    sweep_s64 *= ch_p->sweep_length - ch_p->sweep_counter;

    // NOTE: ch_p->sweep_length != 0,
    //       because ch_p->sweep_counter >= 0
    //               and ch_p->sweep_length > ch_p->sweep_counter
    sweep_s64 /= ch_p->sweep_length;

    if (doPeriodicProc)
    {
        ch_p->sweep_counter++;
    }

    return (s32)sweep_s64;             // TODO: cast
}

static s32 LfoMain(SNDExChannel *ch_p, BOOL doPeriodicProc)
{
    s64     lfo_value = SND_GetLfoValue(&ch_p->lfo);

    if (lfo_value != 0)
    {
        switch (ch_p->lfo.param.target)
        {
        case SND_LFO_VOLUME:
            lfo_value *= 60;
            break;
        case SND_LFO_PITCH:
            lfo_value *= (1 << SND_PITCH_DIVISION_BIT);
            break;
        case SND_LFO_PAN:
            lfo_value *= 64;
            break;
        }
        lfo_value >>= 14;
    }

    if (doPeriodicProc)
    {
        SND_UpdateLfo(&ch_p->lfo);
    }

    return (s32)lfo_value;             // TODO: cast
}

/*====== End of snd_exchannel.c ======*/
