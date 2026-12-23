/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_chat_sound.c

  PictoChat: pen sound (volume and pitch follow the pen speed), melodies of
  the received messages, member color palettes, dimming of the sub screen
  outside the OBJ window.

  Original functions: 0x0236580C .. 0x023659FF (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_chat_sound.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define PEN_SPEED_MAX       24
#define WND_PLANES          (GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 |                              GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ)
#define BLEND_PLANES        (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 |                              GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD)

/* 0x0238035C, 20 bytes */
typedef struct PenSound
{
    FWSndHandle handle;                 /* +0x00 */
    int         frames;                 /* +0x04: frames since the pen went down */
    int         rate;                   /* +0x08: pitch per speed step (2 pen, 10 eraser) */
    int         pitch;                  /* +0x0C */
    int         target;                 /* +0x10 */
}
PenSound;

/* melody of a message, 26 bytes (gui_melody.c) */
typedef struct ChatMelody
{
    u8          data[26];
}
ChatMelody;

extern void     NNS_SndHandleInit(FWSndHandle *handle);
extern void     NNS_SndPlayerStopSeq(FWSndHandle *handle, int fadeFrame);
extern void     NNS_SndPlayerSetTrackPitch(FWSndHandle *handle, u16 trackBitMask, int pitch);
extern void     NNS_SndPlayerMoveVolume(FWSndHandle *handle, int targetVolume, int frames);
extern BOOL     NNS_SndArcPlayerStartSeqArc(FWSndHandle *handle, int seqArcNo, int index);
extern void     melody_request(const ChatMelody *melody);

/* GUI data (Part 5) */
extern u8 gui_chat_obj_pltt[];          /* 0x023BBF20: OBJ palettes */

void            chat_play_melody(const ChatMelody *melody);
void            pen_sound_update(int speed);
void            pen_sound_stop(void);
void            pen_sound_start(int seq);
void            chat_sound_update(void);
void            chat_sound_init(void);
u8             *member_pltt(u8 *pltt, int color);
void            member_load_pltt(int color);
void            chat_dim_outside_window(BOOL dim);

static PenSound sPen;                   /* 0x0238035C */
static ChatMelody sMelody;              /* 0x02380370 */

/*---------------------------------------------------------------------------*
  Name:         chat_play_melody

  Description:  plays the melody of a message.

  Original:     0x0236580C
 *---------------------------------------------------------------------------*/
void chat_play_melody(const ChatMelody *melody)
{
    MI_CpuCopy8(melody, &sMelody, sizeof(ChatMelody));
    melody_request(&sMelody);
    melody_start_requested();
}

/*---------------------------------------------------------------------------*
  Name:         pen_sound_update

  Description:  pen sound at a speed (dots per frame).

  Original:     0x0236582C
 *---------------------------------------------------------------------------*/
void pen_sound_update(int speed)
{
    int     volume;
    int     pitch;

    sPen.frames++;
    if (speed > PEN_SPEED_MAX)
    {
        speed = PEN_SPEED_MAX;
    }
    if (speed < 3 && sPen.frames >= 3)
    {
        volume = 0;
    }
    else
    {
        volume = (speed - 3) * 3 + 64;
    }
    NNS_SndPlayerMoveVolume(&sPen.handle, volume, 0);
    pitch = sPen.rate * ((speed - 12) * 5);
    sPen.target = pitch;
    if (sPen.frames > 1)
    {
        pitch = sPen.pitch + (pitch - sPen.pitch) / 2;
    }
    sPen.pitch = pitch;
    NNS_SndPlayerSetTrackPitch(&sPen.handle, 0xFFF, pitch);
}

/*---------------------------------------------------------------------------*
  Name:         pen_sound_stop, pen_sound_start

  Description:  pen up; pen down (sequence 13 pen, 14 eraser).

  Original:     0x02365898, 0x023658A8
 *---------------------------------------------------------------------------*/
void pen_sound_stop(void)
{
    NNS_SndPlayerStopSeq(&sPen.handle, 0);
}

void pen_sound_start(int seq)
{
    sPen.frames = 0;
    (void)NNS_SndArcPlayerStartSeqArc(&sPen.handle, 0, seq);
    switch (seq)
    {
    case 13:
        sPen.rate = 2;
        break;
    case 14:
        sPen.rate = 10;
        break;
    }
}

/*---------------------------------------------------------------------------*
  Name:         chat_sound_update, chat_sound_init

  Description:  per frame; creation.

  Original:     0x023658DC, 0x023658F0
 *---------------------------------------------------------------------------*/
void chat_sound_update(void)
{
    snd_main();
    melody_update();
}

void chat_sound_init(void)
{
    melody_init();
    MI_CpuFill8(&sMelody, 0, sizeof(sMelody));
    MI_CpuClearFast(&sPen, sizeof(sPen));
    NNS_SndHandleInit(&sPen.handle);
}

/*---------------------------------------------------------------------------*
  Name:         member_pltt, member_load_pltt

  Description:  palette of a member color.

  Original:     0x02365924, 0x02365934
 *---------------------------------------------------------------------------*/
u8 *member_pltt(u8 *pltt, int color)
{
    return pltt + 0x100 + color * 16;
}

void member_load_pltt(int color)
{
    GXS_LoadOBJPltt(member_pltt(gui_chat_obj_pltt, color), 0xD0, 16);
    GXS_LoadOBJPltt(gui_chat_obj_pltt + 16, 0xF0, 16);
    GXS_LoadOBJPltt(member_pltt(gui_chat_obj_pltt, color) + 10, 0xF2, 2);
}

/*---------------------------------------------------------------------------*
  Name:         chat_dim_outside_window

  Description:  dims the sub screen outside the OBJ window.

  Original:     0x02365974
 *---------------------------------------------------------------------------*/
void chat_dim_outside_window(BOOL dim)
{
    if (dim)
    {
        GXS_SetVisibleWnd(GX_WNDMASK_OW);
        G2S_SetWndOutsidePlane(WND_PLANES, TRUE);
        G2S_SetWndOBJInsidePlane(WND_PLANES, FALSE);
        G2S_SetBlendBrightness(BLEND_PLANES, -7);
    }
    else
    {
        G2S_SetWndOutsidePlane(WND_PLANES, TRUE);
        G2S_SetWndOBJInsidePlane(WND_PLANES, TRUE);
        G2S_BlendNone();
    }
}
