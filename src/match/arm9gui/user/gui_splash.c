/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_splash.c

  Screen 14: start of the settings mode (picture on main BG3, then the
  first settings screen needed: touch screen, language, or the "settings
  lost" message). Screen 15: setup introduction message.

  Original functions: 0x023600EC .. 0x023602F7 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_splash.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"


extern const u16 gui_splash_backdrop;   /* 0x0237345C */

/* GUI data (Part 5) */
extern u8 gui_bg_pltt[];                /* 0x023BBB20: BG palettes */
extern u8 gui_chat_bg_pltt[];           /* 0x023BBD20 */
extern u8 gui_bg_chr[];                 /* 0x023AE3A0 */
extern u8 gui_bg_chr_end[];
extern u8 gui_bg_scr[];                 /* 0x023B6B20 */
extern u8 gui_bg_scr_end[];

int             screen14_setup_start_leave(void);
int             screen14_setup_start_run(void);
int             screen14_setup_start_enter(void);
void            screen14_setup_start_init(void);
int             screen15_setup_intro_leave(void);
int             screen15_setup_intro_run(void);
int             screen15_setup_intro_enter(void);
void            screen15_setup_intro_init(void);

static int      sCounter;               /* 0x02375B00 */

/*---------------------------------------------------------------------------*
  Name:         screen14_setup_start_leave

  Description:  screen 14 (start of the setup (first boot)): leave
                animation, TRUE when done.

  Original:     0x023600EC
 *---------------------------------------------------------------------------*/
int screen14_setup_start_leave(void)
{
    bar_hide();
    return 1;
}

/*---------------------------------------------------------------------------*
  Name:         screen14_setup_start_run

  Description:  first settings screen needed.

  Original:     0x023600FC
 *---------------------------------------------------------------------------*/
int screen14_setup_start_run(void)
{
    int     next = 0;
    int     sprites;
    int     backlight;
    FWBootInfo *info = boot_info_get();

    if (info->settingsLost)
    {
        next = 6;
        sprites = 2;
        backlight = 1;
    }
    else if (info->settingsIncomplete)
    {
        if (info->languageSet)
        {
            bar_hide_ok();
            next = 15;
            sprites = 0;
            backlight = 3;
        }
        else
        {
            next = 4;
            sprites = 1;
            backlight = 2;
        }
    }
    guide_start(sprites);
    guide_go_to_step(backlight);
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen14_setup_start_enter

  Description:  screen 14 (start of the setup (first boot)): enter
                animation, TRUE when done.

  Original:     0x0236014C
 *---------------------------------------------------------------------------*/
int screen14_setup_start_enter(void)
{
    BOOL    done = FALSE;

    if (++sCounter <= 15)
    {
        int     alpha = sCounter * 16 / 15;

        G2_ChangeBlendAlpha(alpha, 16 - alpha);
        G2S_ChangeBlendAlpha(alpha, 16 - alpha);
    }
    else
    {
        done = TRUE;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen14_setup_start_init

  Description:  screen 14 (start of the setup (first boot)): init callback.

  Original:     0x02360190
 *---------------------------------------------------------------------------*/
void screen14_setup_start_init(void)
{
    sCounter = 0;
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7800,
                         GX_BG_CHARBASE_0x00000);
    G2_SetBG3Priority(0);
    G2_SetBG3Offset(0, 0);
    GX_LoadBGPltt(gui_bg_pltt, 0, (u32)(gui_chat_bg_pltt - gui_bg_pltt));
    GX_LoadBGPltt(&gui_splash_backdrop, 0, 2);
    GX_LoadBG3Char(gui_bg_chr, 0, (u32)(gui_bg_chr_end - gui_bg_chr));
    GX_LoadBG3Scr(gui_bg_scr, 0, (u32)(gui_bg_scr_end - gui_bg_scr));
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000,
                      GX_BG_CHARBASE_0x10000, GX_BG_EXTPLTT_01);
    G2S_SetBG0Priority(3);
    G2S_SetBG0Offset(0, 0);
    GX_SetVisiblePlane(GX_PLANEMASK_BG3);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG3, GX_BLEND_PLANEMASK_BD, 0, 16);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0, GX_BLEND_PLANEMASK_BD, 0, 16);
}

/*---------------------------------------------------------------------------*
  Name:         screen15_setup_intro_leave

  Description:  screen 15 (setup introduction message): leave animation,
                TRUE when done.

  Original:     0x0236028C
 *---------------------------------------------------------------------------*/
int screen15_setup_intro_leave(void)
{
    return 1;
}

/*---------------------------------------------------------------------------*
  Name:         screen15_setup_intro_run

  Description:  screen 15 (setup introduction message): main step, returns
                the next screen (0: stay).

  Original:     0x02360290
 *---------------------------------------------------------------------------*/
int screen15_setup_intro_run(void)
{
    int     next = 0;

    if (!popup_is_open())
    {
        guide_go_to_step(4);
        next = 7;
    }
    else if (!popup_close_requested())
    {
        if (input_key_held(0x0FFF) || input_is_touching())
        {
            popup_close();
        }
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen15_setup_intro_enter

  Description:  screen 15 (setup introduction message): enter animation,
                TRUE when done.

  Original:     0x023602D0
 *---------------------------------------------------------------------------*/
int screen15_setup_intro_enter(void)
{
    return 1;
}

/*---------------------------------------------------------------------------*
  Name:         screen15_setup_intro_init

  Description:  screen 15 (setup introduction message): init callback.

  Original:     0x023602D4
 *---------------------------------------------------------------------------*/
void screen15_setup_intro_init(void)
{
    popup_open(boot_info_get()->settingsLost ? 67 : 66, 1);
}
