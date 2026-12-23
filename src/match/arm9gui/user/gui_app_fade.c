/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_app_fade.c

  Mode 2 of the application loop at 0x02363B68: cross-fade of the sub
  screen between BG0 (picture) and BG1/BG2/OBJ in 16 frames (8 frames out,
  8 frames in), and the text drawn on entry.

  Original functions: 0x02362170 .. 0x023623DF (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_app_fade.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define FADE_FRAMES         16
#define FADE_HALF           8


void            chat_room_vram_update(void);
u16             chat_room_fade_out_coef(int step, int count);
u16             chat_room_fade_in_coef(int step, int count);
BOOL            chat_room_run(void);
BOOL            chat_room_leave(void);
BOOL            chat_room_enter(void);
void            chat_room_init(void);

static int      sCount;                 /* 0x0237C644 */

/*---------------------------------------------------------------------------*
  Name:         chat_room_vram_update

  Description:  chat room: transfers the board, the keyboard and the log
                rows.

  Original:     0x02362170
 *---------------------------------------------------------------------------*/
void chat_room_vram_update(void)
{
    room_transfer_chars();
    log_transfer_rows();
}

/*---------------------------------------------------------------------------*
  Name:         chat_room_fade_out_coef, chat_room_fade_in_coef

  Description:  blend coefficients at step t of n (decreasing, increasing).

  Original:     0x02362184, 0x0236219C
 *---------------------------------------------------------------------------*/
u16 chat_room_fade_out_coef(int step, int count)
{
    return (u16)((count - step) * 16 / count);
}

u16 chat_room_fade_in_coef(int step, int count)
{
    return (u16)(step * 16 / count);
}

/*---------------------------------------------------------------------------*
  Name:         chat_room_run

  Description:  chat room: per frame; TRUE when the user leaves the room.

  Original:     0x023621B0
 *---------------------------------------------------------------------------*/
BOOL chat_room_run(void)
{
    u16     text[128];

    net_update();
    room_update();
    log_update();
    if (room_exit_requested())
    {
        int    *room = chat_get_room();

        net_text_left(text, *room, settings_get_nickname());
        log_add_system_message(text, 17);
        net_reset(1);
        sCount = 0;
        snd_play_se(40);
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         chat_room_leave

  Description:  fade back to the picture.

  Original:     0x02362208
 *---------------------------------------------------------------------------*/
BOOL chat_room_leave(void)
{
    if (sCount < FADE_FRAMES)
    {
        sCount++;
    }
    if (sCount < FADE_HALF)
    {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_OBJ,
                          GX_BLEND_PLANEMASK_BG0, chat_room_fade_out_coef(sCount, FADE_HALF),
                          chat_room_fade_in_coef(sCount, FADE_HALF));
    }
    else
    {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG3);
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0, GX_BLEND_PLANEMASK_BG3,
                          chat_room_fade_out_coef(sCount - FADE_HALF, FADE_HALF),
                          chat_room_fade_in_coef(sCount - FADE_HALF, FADE_HALF));
    }
    log_bar_out();
    room_update();
    log_update();
    if (sCount == FADE_FRAMES)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         chat_room_enter

  Description:  fade from the picture.

  Original:     0x023622C0
 *---------------------------------------------------------------------------*/
BOOL chat_room_enter(void)
{
    if (sCount < FADE_FRAMES)
    {
        sCount++;
    }
    if (sCount < FADE_HALF)
    {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG3);
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0, GX_BLEND_PLANEMASK_BG3, chat_room_fade_in_coef(sCount, FADE_HALF),
                          chat_room_fade_out_coef(sCount, FADE_HALF));
    }
    else
    {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_OBJ,
                          GX_BLEND_PLANEMASK_BG0, chat_room_fade_in_coef(sCount - FADE_HALF, FADE_HALF),
                          chat_room_fade_out_coef(sCount - FADE_HALF, FADE_HALF));
    }
    log_bar_in();
    room_update();
    log_update();
    if (sCount == FADE_FRAMES)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         chat_room_init

  Description:  entry of mode 2.

  Original:     0x02362378
 *---------------------------------------------------------------------------*/
void chat_room_init(void)
{
    sCount = 0;
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG3);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0, GX_BLEND_PLANEMASK_BG3, chat_room_fade_in_coef(sCount, FADE_HALF),
                      chat_room_fade_out_coef(sCount, FADE_HALF));
    room_init();
    net_own_entry_message();
    chat_room_vram_update();
    log_update();
}
