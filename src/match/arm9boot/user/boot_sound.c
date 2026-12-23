/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_sound.c

  Sound helpers of the ARM9 boot on top of NitroSystem: sound effects of the
  menu (sequence archive), output effect restarted after a silence.

  Original functions: 0x023235F0 .. 0x02323727 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_sound.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

extern int      NNS_SndPlayerCountPlayingSeqByPlayerNo(int playerNo);
extern void     NNS_SndCaptureStopOutputEffect(void);
extern BOOL     NNS_SndCaptureStartOutputEffect(void *buffer, u32 bufSize, int type);
extern void     NNS_SndPlayerStopSeq(FWSndHandle *handle, int fadeFrame);
extern BOOL     NNS_SndArcPlayerStartSeqArc(FWSndHandle *handle, int seqArcNo, int index);
extern void     NNS_SndMain(void);
extern void     NNS_SndInit(void);
extern BOOL     NNS_SndArcInitOnMemory(void *arc, void *data);
extern BOOL     NNS_SndArcPlayerSetup(void *heap);
extern void     NNS_SndHandleInit(FWSndHandle *handle);
extern u8 gui_sound_archive[];          /* 0x023AB7D8: sound archive (SDAT) linked at a fixed address */

void            snd_capture_watchdog(void);
void            snd_update_capture(void);
void            snd_stop_capture(void);
void            snd_restart_capture(void);
void            snd_stop_seq(FWSndHandle *handle);
void            snd_play_seq(int index, FWSndHandle *handle);
void            snd_init_handle(FWSndHandle *handle);
void            snd_play_se(int index);
void            snd_main(void);
void            snd_init(void);

static FWSndHandle sHandle;             /* 0x0233208C */
static u32      sIdle;                  /* 0x02332090 */
static int      sCapture;               /* 0x02332094 */
static u8       sArc[0x88];             /* 0x02332098: NNSSndArc */
static u8       sCaptureBuffer[0x1000] ATTRIBUTE_ALIGN(32);     /* 0x02332120 */

/*---------------------------------------------------------------------------*
  Name:         snd_capture_watchdog

  Description:  restarts the output effect after 40 silent frames.

  Original:     0x023235F0
 *---------------------------------------------------------------------------*/
void snd_capture_watchdog(void)
{
    u32     status = SND_GetChannelStatus();
    int     playing = 0;
    u32     player = 0;

    if (sIdle < 30)
    {
        sIdle++;
    }
    if (sIdle >= 30)
    {
        while (playing == 0 && player < 16)
        {
            playing += NNS_SndPlayerCountPlayingSeqByPlayerNo((int)player++);
        }
        if ((status & 0xFFF5) == 0 && playing == 0)
        {
            if (++sIdle >= 40)
            {
                snd_restart_capture();
                sIdle = 0;
            }
        }
        else
        {
            sIdle = 30;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         snd_update_capture

  Description:  per-frame check of the sound output effect.

  Original:     0x0232365C
 *---------------------------------------------------------------------------*/
void snd_update_capture(void)
{
    if (sCapture == 1)
    {
        snd_capture_watchdog();
    }
}

/*---------------------------------------------------------------------------*
  Name:         snd_stop_capture

  Description:  stops the sound output effect for good.

  Original:     0x02323678
 *---------------------------------------------------------------------------*/
void snd_stop_capture(void)
{
    sCapture = 2;
    NNS_SndCaptureStopOutputEffect();
}

/*---------------------------------------------------------------------------*
  Name:         snd_restart_capture

  Description:  restarts the sound output effect.

  Original:     0x0232368C
 *---------------------------------------------------------------------------*/
void snd_restart_capture(void)
{
    NNS_SndCaptureStopOutputEffect();
    (void)NNS_SndCaptureStartOutputEffect(sCaptureBuffer, sizeof(sCaptureBuffer), 1);
    if (sCapture == 0)
    {
        sCapture = 1;
    }
}

/*---------------------------------------------------------------------------*
  Name:         snd_stop_seq

  Description:  stops the sequence of a sound handle.

  Original:     0x023236BC
 *---------------------------------------------------------------------------*/
void snd_stop_seq(FWSndHandle *handle)
{
    NNS_SndPlayerStopSeq(handle, 0);
}

/*---------------------------------------------------------------------------*
  Name:         snd_play_seq

  Description:  starts sequence index of the sequence archive 0 on a sound
                handle.

  Original:     0x023236C8
 *---------------------------------------------------------------------------*/
void snd_play_seq(int index, FWSndHandle *handle)
{
    (void)NNS_SndArcPlayerStartSeqArc(handle, 0, index);
}

/*---------------------------------------------------------------------------*
  Name:         snd_init_handle

  Description:  initializes a sound handle.

  Original:     0x023236D8
 *---------------------------------------------------------------------------*/
void snd_init_handle(FWSndHandle *handle)
{
    NNS_SndHandleInit(handle);
}

/*---------------------------------------------------------------------------*
  Name:         snd_play_se

  Description:  plays sound effect index of the sequence archive 0.

  Original:     0x023236E0
 *---------------------------------------------------------------------------*/
void snd_play_se(int index)
{
    (void)NNS_SndArcPlayerStartSeqArc(&sHandle, 0, index);
}

/*---------------------------------------------------------------------------*
  Name:         snd_main

  Description:  per-frame sound update (NNS_SndMain).

  Original:     0x023236F4
 *---------------------------------------------------------------------------*/
void snd_main(void)
{
    NNS_SndMain();
}

/*---------------------------------------------------------------------------*
  Name:         snd_init

  Description:  initializes the sound: NitroSystem, output effect, sound
                archive, player, sound effect handle.

  Original:     0x023236FC
 *---------------------------------------------------------------------------*/
void snd_init(void)
{
    NNS_SndInit();
    (void)NNS_SndCaptureStartOutputEffect(sCaptureBuffer, sizeof(sCaptureBuffer), 1);
    (void)NNS_SndArcInitOnMemory(sArc, gui_sound_archive);
    (void)NNS_SndArcPlayerSetup(NULL);
    NNS_SndHandleInit(&sHandle);
}
