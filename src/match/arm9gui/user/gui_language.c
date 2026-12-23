/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_language.c

  Screen 4: language. Six language buttons (labels) slide in by pairs, a
  cursor moves to the selected one; A saves the language to the NVRAM.

  Original functions: 0x0235AAE0 .. 0x0235B19B (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_language.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

/* language button (0x02373144, 6 entries) */
typedef struct LangItem
{
    GUIPoint    pos;                    /* +0x00: cursor position */
    s16         cell;                   /* +0x04: button cell */
    s16         rect;                   /* +0x06: touch rectangle */
    s16         text;                   /* +0x08: label text */
    s16         msg;                    /* +0x0A: message once saved */
    int         index;                  /* +0x0C */
    int         link[4];                /* +0x10: item reached by up, down, left, right, -1 none */
}
LangItem;

/* language <-> button index (0x02373114) */
typedef struct LangCode
{
    int         language;
    int         index;
}
LangCode;

typedef struct LangEntry
{
    int         mode;                   /* +0x00: OBJ mode (1 semi-transparent) */
    int         visible;                /* +0x04 */
    fx32        ofs;                    /* +0x08: slide offset */
    FWLabel     label;                  /* +0x0C */
}
LangEntry;

typedef struct LangWork
{
    int         counter;                /* +0x000 */
    int         step;                   /* +0x004: pair of buttons sliding in */
    GUIPoint    cur;                    /* +0x008: cursor */
    int         sel;                    /* +0x00C */
    LangEntry   entry[6];               /* +0x010 */
    int         phase;                  /* +0x160: 0 input, 1 leaving */
    int         popup;                  /* +0x164 */
}
LangWork;


extern const LangCode gui_lang_codes[6];        /* 0x02373114 */
extern const LangItem gui_lang_items[6];        /* 0x02373144 */

/* GUI data (Part 5) */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern FWRectTable gui_lang_rects;      /* 0x023A4ABC */
extern FWCellTbl gui_lang_cell_tbl;     /* 0x023A54BC */
extern FWTextTable gui_lang_texts;      /* 0x023A612C */

int             screen4_language_leave(void);
int             screen4_language_run(void);
int             screen4_language_enter(void);
void            screen4_language_init(void);
void            language_input(void);
BOOL            language_wait_message(void);
BOOL            language_slide_pair(void);
void            language_draw(void);
int             language_of_button(int index);
int             language_button_of(int language);
int             language_next_screen(void);

static LangWork sLang;                  /* 0x02373CA8 */


/*---------------------------------------------------------------------------*
  Name:         screen4_language_leave

  Description:  screen 4 (language choice): leave animation, TRUE when done.

  Original:     0x0235AAE0
 *---------------------------------------------------------------------------*/
int screen4_language_leave(void)
{
    BOOL    done = FALSE;
    int     i;

    if (sLang.counter < 15)
    {
        int     alpha;

        sLang.counter++;
        alpha = sLang.counter * 16 / 15;
        G2S_ChangeBlendAlpha(16 - alpha, alpha);
        for (i = 0; i < 6; i++)
        {
            sLang.entry[i].ofs += FX32_CONST(4);
        }
    }
    else
    {
        done = TRUE;
    }
    language_draw();
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen4_language_run

  Description:  screen 4 (language choice): main step, returns the next
                screen (0: stay).

  Original:     0x0235AB3C
 *---------------------------------------------------------------------------*/
int screen4_language_run(void)
{
    int     next = 0;

    if (sLang.cur.x < gui_lang_items[sLang.sel].pos.x)
    {
        sLang.cur.x += 32;
    }
    else if (sLang.cur.x > gui_lang_items[sLang.sel].pos.x)
    {
        sLang.cur.x -= 32;
    }
    else if (sLang.cur.y < gui_lang_items[sLang.sel].pos.y)
    {
        sLang.cur.y += 12;
    }
    else if (sLang.cur.y > gui_lang_items[sLang.sel].pos.y)
    {
        sLang.cur.y -= 12;
    }
    switch (sLang.phase)
    {
    case 0:
        language_input();
        break;
    case 1:
        next = language_wait_message();
        break;
    }
    if (next)
    {
        bar_disable();
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG0, 16, 0);
        if (boot_info_get()->needsSetup)
        {
            guide_go_to_step(3);
            bar_hide_ok();
        }
    }
    language_draw();
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen4_language_enter

  Description:  slides the buttons in, two by two.

  Original:     0x0235ABEC
 *---------------------------------------------------------------------------*/
int screen4_language_enter(void)
{
    BOOL    done = FALSE;

    if (sLang.step < 3)
    {
        if (language_slide_pair())
        {
            sLang.counter = 0;
            sLang.entry[sLang.step * 2].mode = 0;
            sLang.entry[sLang.step * 2 + 1].mode = 0;
            sLang.entry[sLang.step * 2].ofs = 0;
            sLang.entry[sLang.step * 2 + 1].ofs = 0;
            if (++sLang.step != 3)
            {
                sLang.entry[sLang.step * 2].visible = 1;
                sLang.entry[sLang.step * 2 + 1].visible = 1;
                sLang.entry[sLang.step * 2].ofs = FX32_CONST(48);
                sLang.entry[sLang.step * 2 + 1].ofs = FX32_CONST(48);
            }
        }
    }
    else
    {
        sLang.counter = 0;
        done = TRUE;
    }
    language_draw();
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen4_language_init

  Description:  screen 4 (language choice): init callback.

  Original:     0x0235AC88
 *---------------------------------------------------------------------------*/
void screen4_language_init(void)
{
    int     i;
    FWLabelList *list;

    MI_CpuClearFast(&sLang, sizeof(sLang));
    sLang.sel = language_button_of(FW_CONFIG_OPTION.language);
    for (i = 0; i < 2; i++)
    {
        sLang.entry[i].visible = 1;
        sLang.entry[i].ofs = FX32_CONST(48);
    }
    sLang.cur = gui_lang_items[sLang.sel].pos;
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG0, 0, 16);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    list = label_get_sub_list();
    for (i = 0; i < 6; i++)
    {
        sLang.entry[i].mode = 1;
        label_add_text(list, &sLang.entry[i].label, &gui_lang_texts, gui_lang_items[i].text);
    }
    if (boot_info_get()->needsSetup)
    {
        bar_hide_back();
        bar_set_button_text(34, 0);
        bar_show_ok();
    }
    else
    {
        bar_set_button_text(31, 0);
        bar_set_button_text(39, 1);
    }
}

/*---------------------------------------------------------------------------*
  Name:         language_input

  Description:  input: choice with the pad / touch screen, A saves it.

  Note:         not byte-identical to the original (code generation only:
                literal pool load order of the link table); same behaviour, checked by emulation with
                tools/match/emucheck.py (tools/match/emucheck_suite.txt).

  Original:     0x0235AD84
 *---------------------------------------------------------------------------*/
void language_input(void)
{
    int     rect = -1;
    FWBootInfo *bootInfo = boot_info_get();
    int     prevSel = sLang.sel;
    int     i;

    if (input_get_touch_state() == 1)
    {
        rect = rect_table_hit_test(&gui_lang_rects, input_get_touch_x(), input_get_touch_y());
    }
    for (i = 0; i < 6; i++)
    {
        if (rect == gui_lang_items[i].rect)
        {
            sLang.sel = gui_lang_items[i].index;
        }
    }
    if (input_key_triggered(PAD_KEY_UP) && gui_lang_items[sLang.sel].link[0] != -1)
    {
        sLang.sel = gui_lang_items[sLang.sel].link[0];
    }
    else if (input_key_triggered(PAD_KEY_DOWN) && gui_lang_items[sLang.sel].link[1] != -1)
    {
        sLang.sel = gui_lang_items[sLang.sel].link[1];
    }
    else if (input_key_triggered(PAD_KEY_LEFT) && gui_lang_items[sLang.sel].link[2] != -1)
    {
        sLang.sel = gui_lang_items[sLang.sel].link[2];
    }
    else if (input_key_triggered(PAD_KEY_RIGHT) && gui_lang_items[sLang.sel].link[3] != -1)
    {
        sLang.sel = gui_lang_items[sLang.sel].link[3];
    }
    if (prevSel != sLang.sel)
    {
        snd_play_se(29);
    }
    if (bar_button_pushed(0))
    {
        int     language = language_of_button(sLang.sel);

        FW_BOOT_SETTINGS_BAD = 0;
        FW_CONFIG_OPTION.language = (u16)language;
        settings_write(FW_CONFIG);
        msg_set_language(language);
        top_redraw_texts();
        if (bootInfo->needsSetup)
        {
            popup_redraw_yes_no();
            popup_open(68, 2);
            sLang.phase = 1;
        }
        else
        {
            popup_open(gui_lang_items[sLang.sel].msg, 0);
            sLang.phase = 1;
        }
        bar_hide_ok();
        bar_hide_back();
        snd_play_se(27);
    }
    if (bar_button_pushed(1))
    {
        snd_play_se(32);
        if (!bootInfo->needsSetup)
        {
            sLang.phase = 1;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         language_wait_message

  Description:  waits for the message window (Yes / No during the setup).

  Original:     0x0235AF34
 *---------------------------------------------------------------------------*/
BOOL language_wait_message(void)
{
    int     next = 0;
    int     i;

    if (!popup_is_open())
    {
        if (sLang.popup)
        {
            bar_show_ok();
            sLang.popup = 0;
            sLang.phase = 0;
        }
        else
        {
            if (boot_info_get()->needsSetup)
            {
                bar_hide_back();
            }
            next = language_next_screen();
            for (i = 0; i < 6; i++)
            {
                sLang.entry[i].mode = 1;
            }
        }
    }
    else if (!popup_close_requested())
    {
        if (boot_info_get()->needsSetup)
        {
            switch (popup_get_answer())
            {
            case 1:
                snd_play_se(27);
                popup_close();
                break;
            case 0:
                snd_play_se(32);
                popup_close();
                sLang.popup = 1;
                break;
            }
        }
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         language_slide_pair

  Description:  slides the current pair of buttons in.

  Original:     0x0235AFD8
 *---------------------------------------------------------------------------*/
BOOL language_slide_pair(void)
{
    BOOL    done = FALSE;
    LangEntry *left = &sLang.entry[sLang.step * 2];
    LangEntry *right = &(&sLang.entry[1])[sLang.step * 2];

    if (++sLang.counter <= 15 || left->ofs > 500)
    {
        if (sLang.counter <= 15)
        {
            int     alpha = sLang.counter * 16 / 15;

            G2S_ChangeBlendAlpha(alpha, 16 - alpha);
        }
        left->ofs = left->ofs * 2500 >> FX32_SHIFT;
        right->ofs = right->ofs * 2500 >> FX32_SHIFT;
    }
    else
    {
        bar_enable();
        left->ofs = right->ofs = 0;
        done = TRUE;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         language_draw

  Original:     0x0235B05C
 *---------------------------------------------------------------------------*/
void language_draw(void)
{
    FWOamMgr *mgr = obj_get_sub_mgr();
    LangEntry *entry = &sLang.entry[sLang.sel];
    int     i;

    if (entry->visible)
    {
        (void)obj_draw_cell_mode(mgr, &gui_obj_cells, &gui_lang_cell_tbl, 6, sLang.cur.x,
                           sLang.cur.y + (entry->ofs >> FX32_SHIFT), entry->mode);
    }
    for (i = 0; i < 6; i++)
    {
        entry = &sLang.entry[i];
        if (entry->visible)
        {
            const LangItem *item = &gui_lang_items[i];
            int     color;

            if (sLang.sel == item->index)
            {
                color = 15;
            }
            else
            {
                color = 2;
            }
            label_draw(&entry->label, 0, entry->ofs >> FX32_SHIFT, 0, entry->mode);
            (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_lang_cell_tbl, item->cell, 0, entry->ofs >> FX32_SHIFT,
                               color, entry->mode);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         language_of_button

  Description:  language of a button.

  Original:     0x0235B118
 *---------------------------------------------------------------------------*/
int language_of_button(int index)
{
    int     i;
    int     language = 6;

    for (i = 0; i < 6; i++)
    {
        if (index == gui_lang_codes[i].index)
        {
            language = gui_lang_codes[i].language;
            break;
        }
    }
    return language;
}

/*---------------------------------------------------------------------------*
  Name:         language_button_of

  Description:  button of a language.

  Original:     0x0235B148
 *---------------------------------------------------------------------------*/
int language_button_of(int language)
{
    int     i;
    int     index = 6;

    for (i = 0; i < 6; i++)
    {
        if (language == gui_lang_codes[i].language)
        {
            index = gui_lang_codes[i].index;
            break;
        }
    }
    return index;
}

/*---------------------------------------------------------------------------*
  Name:         language_next_screen

  Description:  next screen once the language is saved.

  Original:     0x0235B17C
 *---------------------------------------------------------------------------*/
int language_next_screen(void)
{
    return boot_info_get()->needsSetup ? 15 : 1;
}
