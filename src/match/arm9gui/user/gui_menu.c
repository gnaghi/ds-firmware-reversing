/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_menu.c

  Screen 1: settings main menu. Four group icons (row 0) open three groups
  of sub-items (items 4-6, 7-9 and 10-13) that slide in from the group
  icon; a cursor moves between the items along a path of points.

  Original functions: 0x02358FE4 .. 0x0235A503 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_menu.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

/* menu item description (0x02372F04, 14 entries) */
typedef struct MenuItemDesc
{
    int         cell;                   /* +0x00: icon cell */
    int         label;                  /* +0x04: touch rectangle */
    GUIPoint    pos;                    /* +0x08: position in the open group */
    GUIPoint    home;                   /* +0x0C: position of the cursor / closed group */
    int         group;                  /* +0x10: 0..3 */
    int         link[4];                /* +0x14: item reached by up, down, left, right, -1 none */
}
MenuItemDesc;

typedef struct MenuItem
{
    const MenuItemDesc *desc;           /* +0x00 */
    GUIPoint    pos;                    /* +0x04 */
    int         cell;                   /* +0x08: frame cell */
    int         active;                 /* +0x0C */
    int         highlight;              /* +0x10 */
}
MenuItem;

/* cursor moving along up to 4 points towards an item */
typedef struct MenuCursor
{
    GUIPoint    pos;                    /* +0x00 */
    MenuItem   *item;                   /* +0x04: item reached at the end of the path */
    const GUIPoint *path[4];            /* +0x08 */
    int         step;                   /* +0x18 */
}
MenuCursor;

typedef struct MenuWork
{
    MenuItem    items[14];              /* +0x000 */
    int         counter;                /* +0x118 */
    int         scroll;                 /* +0x11C */
    int         state;                  /* +0x120 */
    int         from;                   /* +0x124: screen returned from, -1 */
    FWTouch     touch;                  /* +0x128 */
    MenuCursor  cursor;                 /* +0x134 */
    int         cursorVisible;          /* +0x150 */
    MenuItem   *sel;                    /* +0x154 */
    int         shown;                  /* +0x158 */
    int         hidden;                 /* +0x15C */
}
MenuWork;


extern const int gui_menu_group_head[4];        /* 0x02372EC4: first item of each group */
extern const int gui_menu_group_tail[4];        /* 0x02372ED4 */
extern const u16 gui_menu_cells[4][4];          /* 0x02372EE4: normal, pressed, group, other */
extern const MenuItemDesc gui_menu_desc[14];    /* 0x02372F04 */

/* GUI data (Part 5) */
extern u8 gui_obj_pltt_menu[];          /* 0x023BC520 */
extern u8 gui_obj_pltt_menu_end[];
extern u8 gui_color_pltt[];             /* 0x023BC720: one 16-color palette per favorite color */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern FWRectTable gui_menu_rects;      /* 0x023A4890 */
extern FWCellTbl gui_menu_cell_tbl;     /* 0x023A4DFC */

int             screen1_menu_leave(void);
int             screen1_menu_run(void);
int             screen1_menu_enter(void);
void            screen1_menu_init(void);
void            menu_first_init(void);
void            menu_draw_items(MenuWork *menu);
BOOL            menu_leave_to_screen(MenuWork *menu);
BOOL            menu_leave_scroll(MenuWork *menu);
BOOL            menu_enter_scroll(MenuWork *menu);
BOOL            menu_enter_from_screen(MenuWork *menu);
BOOL            menu_enter_slide(MenuWork *menu);
void            menu_power_off_fade(MenuWork *menu);
void            menu_power_off_ask(MenuWork *menu);
void            menu_close_user_group(MenuWork *menu);
int             menu_user_group_input(MenuWork *menu);
void            menu_open_user_group(MenuWork *menu);
void            menu_close_date_group(MenuWork *menu);
int             menu_date_group_input(MenuWork *menu);
void            menu_open_date_group(MenuWork *menu);
void            menu_close_options_group(MenuWork *menu);
int             menu_options_group_input(MenuWork *menu);
void            menu_open_options_group(MenuWork *menu);
int             menu_groups_input(MenuWork *menu);
BOOL            menu_items_close(MenuItem *items, int count, MenuItem *target);
BOOL            menu_items_open(MenuItem *items, int count);
void            menu_update_frames(MenuWork *menu);
void            menu_cursor_step(MenuCursor *cursor, MenuItem *items, MenuItem *target);
void            menu_cursor_set_path(MenuCursor *cursor, MenuItem *items, MenuItem *target);
BOOL            menu_down_on(MenuWork *menu, int i);
BOOL            menu_up_on(MenuWork *menu, int i);
BOOL            menu_ok_on(MenuWork *menu, int i);
BOOL            menu_move_selection(MenuWork *menu);

static MenuWork sMenu;                  /* 0x02373AC4 */

/*---------------------------------------------------------------------------*
  Name:         screen1_menu_leave

  Description:  screen 1 (settings menu): leave animation, TRUE when done.

  Original:     0x02358FE4
 *---------------------------------------------------------------------------*/
int screen1_menu_leave(void)
{
    BOOL    done = FALSE;

    if (sMenu.hidden == 0)
    {
        (void)menu_leave_scroll(&sMenu);
    }
    else
    {
        done = menu_leave_to_screen(&sMenu);
    }
    menu_cursor_step(&sMenu.cursor, sMenu.items, sMenu.sel);
    menu_update_frames(&sMenu);
    menu_draw_items(&sMenu);
    if (done)
    {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen1_menu_run

  Description:  screen 1 (settings menu): main step, returns the next screen
                (0: stay).

  Original:     0x0235904C
 *---------------------------------------------------------------------------*/
int screen1_menu_run(void)
{
    int     next = 0;

    touch_update(&sMenu.touch, &gui_menu_rects);
    switch (sMenu.state)
    {
    case 0:
    case 1:
    case 11:
        next = menu_groups_input(&sMenu);
        break;
    case 2:
        menu_open_options_group(&sMenu);
        break;
    case 3:
        next = menu_options_group_input(&sMenu);
        break;
    case 4:
        menu_close_options_group(&sMenu);
        break;
    case 5:
        menu_open_date_group(&sMenu);
        break;
    case 6:
        next = menu_date_group_input(&sMenu);
        break;
    case 7:
        menu_close_date_group(&sMenu);
        break;
    case 8:
        menu_open_user_group(&sMenu);
        break;
    case 9:
        next = menu_user_group_input(&sMenu);
        break;
    case 10:
        menu_close_user_group(&sMenu);
        break;
    case 12:
        menu_power_off_ask(&sMenu);
        break;
    case 13:
        menu_power_off_fade(&sMenu);
        break;
    }
    menu_cursor_step(&sMenu.cursor, sMenu.items, sMenu.sel);
    if (!popup_is_open())
    {
        menu_update_frames(&sMenu);
    }
    menu_draw_items(&sMenu);
    if (next)
    {
        snd_play_se(26);
        bar_disable();
        sMenu.hidden = 0;
        sMenu.shown = 0;
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen1_menu_enter

  Description:  screen 1 (settings menu): enter animation, TRUE when done.

  Original:     0x02359144
 *---------------------------------------------------------------------------*/
int screen1_menu_enter(void)
{
    BOOL    done = FALSE;

    if (sMenu.state == 1)
    {
        done = menu_enter_slide(&sMenu);
    }
    else if (sMenu.shown == 0)
    {
        (void)menu_enter_from_screen(&sMenu);
    }
    else
    {
        done = menu_enter_scroll(&sMenu);
    }
    menu_cursor_step(&sMenu.cursor, sMenu.items, sMenu.sel);
    menu_update_frames(&sMenu);
    menu_draw_items(&sMenu);
    if (done)
    {
        bar_enable();
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen1_menu_init

  Description:  screen 1 (settings menu): init callback.

  Original:     0x023591A4
 *---------------------------------------------------------------------------*/
void screen1_menu_init(void)
{
    int     backText;
    int     page;

    sMenu.counter = 0;
    sMenu.from = -1;
    sMenu.shown = 0;
    sMenu.hidden = 0;
    touch_reset(&sMenu.touch);
    sMenu.cursor.pos = sMenu.sel->pos;
    sMenu.cursor.item = NULL;
    sMenu.cursorVisible = 1;
    menu_cursor_set_path(&sMenu.cursor, sMenu.items, sMenu.sel);
    if (sMenu.state == 1 || sMenu.state == 11)
    {
        backText = 42;
    }
    else
    {
        backText = 38;
    }
    bar_set_button_text(35, 0);
    bar_set_button_text(backText, 1);
    bar_show_ok();
    bar_show_back();
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_512x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800,
                      GX_BG_CHARBASE_0x10000, GX_BG_EXTPLTT_01);
    G2S_SetBG1Offset(17, 25);
    G2S_SetBG1Priority(2);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
    GXS_LoadOBJPltt(gui_obj_pltt_menu, 0, (u32)(gui_obj_pltt_menu_end - gui_obj_pltt_menu));
    GXS_LoadOBJPltt(gui_color_pltt + FW_CONFIG->ncd.owner.favoriteColor * 32, 0x1E0, 32);
    switch (sMenu.state)
    {
    case 3:
        page = 3;
        break;
    case 6:
        page = 2;
        break;
    case 9:
        page = 1;
        break;
    default:
        page = 14;
        break;
    }
    page_set(page);
}

/*---------------------------------------------------------------------------*
  Name:         menu_first_init

  Description:  initial state of the menu (first screen of the GUI).

  Original:     0x023592BC
 *---------------------------------------------------------------------------*/
void menu_first_init(void)
{
    int     i;

    for (i = 0; i < 14; i++)
    {
        sMenu.items[i].desc = &gui_menu_desc[i];
        sMenu.items[i].pos = sMenu.items[i].desc->pos;
        sMenu.items[i].active = 0;
    }
    for (i = 0; i < 4; i++)
    {
        sMenu.items[i].active = 1;
    }
    sMenu.state = 1;
    sMenu.sel = sMenu.items;
    sMenu.scroll = 0;
    if (!boot_info_get()->needsSetup)
    {
        snd_play_se(44);
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_draw_items

  Description:  draws the cursor and the active items.

  Original:     0x02359334
 *---------------------------------------------------------------------------*/
void menu_draw_items(MenuWork *menu)
{
    FWOamMgr *mgr = obj_get_sub_mgr();
    int     i;
    MenuItem *item;
    int     scrollY;

    if (menu->cursorVisible)
    {
        (void)obj_draw_cell_mode(mgr, &gui_obj_cells, &gui_menu_cell_tbl, 14, menu->cursor.pos.x,
                           menu->cursor.pos.y + menu->scroll * 2, 1);
    }
    for (i = 0; i < 14; i++)
    {
        item = &menu->items[i];
        if (menu->sel == item)
        {
            scrollY = menu->scroll * 2;
        }
        else
        {
            scrollY = menu->scroll;
        }
        if (item->active)
        {
            if (item->highlight)
            {
                (void)obj_draw_cell_mode_prio(mgr, &gui_obj_cells, &gui_menu_cell_tbl, 15, item->pos.x, item->pos.y + scrollY, 1, 2);
            }
            (void)obj_draw_cell_all(mgr, &gui_obj_cells, &gui_menu_cell_tbl, item->desc->cell, item->pos.x,
                               item->pos.y + scrollY, item->cell, 1, 2);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_leave_to_screen

  Description:  fades the menu out towards a settings screen.

  Original:     0x02359408
 *---------------------------------------------------------------------------*/
BOOL menu_leave_to_screen(MenuWork *menu)
{
    BOOL    done = FALSE;

    if (menu->counter == 0)
    {
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG0, 16, 0);
        menu->counter++;
    }
    else if (menu->counter <= 15)
    {
        int     alpha = menu->counter * 16 / 15;
        int     ofs;

        G2S_ChangeBlendAlpha(16 - alpha, alpha);
        ofs = menu->counter * 16 / 15;
        G2S_SetBG0Offset(0, ofs);
        G2S_SetBG1Offset(17, ofs + 25);
        menu->counter++;
    }
    else
    {
        menu->counter = 0;
        done = TRUE;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         menu_leave_scroll

  Description:  scrolls the menu items out (leaving the GUI).

  Original:     0x023594A4
 *---------------------------------------------------------------------------*/
BOOL menu_leave_scroll(MenuWork *menu)
{
    BOOL    done = FALSE;
    int     i;

    if (menu->counter == 0)
    {
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG1, 16, 0);
        menu->counter++;
    }
    else if (menu->counter <= 15)
    {
        int     alpha = menu->counter * 16 / 15;

        G2S_ChangeBlendAlpha(16 - alpha, alpha);
        menu->scroll = -(menu->counter * 64) / 15;
        menu->counter++;
    }
    else
    {
        for (i = 0; i < 14; i++)
        {
            menu->items[i].active = 0;
        }
        menu->cursorVisible = 0;
        menu->counter = 0;
        done = TRUE;
        menu->hidden = 1;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         menu_enter_scroll

  Description:  scrolls the menu items back in.

  Original:     0x02359548
 *---------------------------------------------------------------------------*/
BOOL menu_enter_scroll(MenuWork *menu)
{
    BOOL    done = FALSE;
    int     i;

    if (menu->counter == 0)
    {
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG1, 0, 16);
        for (i = 0; i < 14; i++)
        {
            menu->items[i].active = 1;
        }
        menu->cursorVisible = 1;
        menu->counter++;
    }
    else if (menu->counter <= 15)
    {
        int     alpha = menu->counter * 16 / 15;

        G2S_ChangeBlendAlpha(alpha, 16 - alpha);
        menu->scroll = -64 - -(menu->counter * 64) / 15;
        menu->counter++;
    }
    else
    {
        menu->counter = 0;
        done = TRUE;
        menu->shown = 1;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         menu_enter_from_screen

  Description:  fades the menu in when coming back from a settings screen.

  Original:     0x023595F4
 *---------------------------------------------------------------------------*/
BOOL menu_enter_from_screen(MenuWork *menu)
{
    BOOL    done = FALSE;
    int     i;

    if (menu->counter == 0)
    {
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG0, 0, 16);
        for (i = 0; i < 14; i++)
        {
            menu->items[i].active = 0;
        }
        menu->cursorVisible = 0;
        menu->counter++;
    }
    else if (menu->counter <= 15)
    {
        int     alpha = menu->counter * 16 / 15;
        int     ofs;

        G2S_ChangeBlendAlpha(alpha, 16 - alpha);
        ofs = 16 - menu->counter * 16 / 15;
        G2S_SetBG0Offset(0, ofs);
        G2S_SetBG1Offset(17, ofs + 25);
        menu->counter++;
    }
    else
    {
        menu->counter = 0;
        done = TRUE;
        menu->shown = 1;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         menu_enter_slide

  Description:  moves the 4 group icons to their place, then shows the
                other items.

  Original:     0x023596B8
 *---------------------------------------------------------------------------*/
BOOL menu_enter_slide(MenuWork *menu)
{
    int     i;
    BOOL    done = TRUE;

    for (i = 0; i < 4; i++)
    {
        MenuItem *item = &menu->items[i];

        if (item->pos.y > item->desc->home.y)
        {
            item->pos.y -= 8;
            done = FALSE;
        }
        else if (item->pos.x < item->desc->home.x)
        {
            item->pos.x += 8;
            done = FALSE;
        }
    }
    if (done)
    {
        for (i = 0; i < 10; i++)
        {
            (&menu->items[4])[i].active = 1;
        }
        sMenu.state = 0;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         menu_power_off_fade

  Description:  fades both screens out, then powers off.

  Original:     0x02359730
 *---------------------------------------------------------------------------*/
void menu_power_off_fade(MenuWork *menu)
{
    menu->counter++;
    if (menu->counter <= 30)
    {
        int     brightness = -(menu->counter * 16) / 30;

        GX_SetMasterBrightness(brightness);
        GXS_SetMasterBrightness(brightness);
    }
    else
    {
        PM_ForceToPowerOff();
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_power_off_ask

  Description:  power off confirmation.

  Original:     0x02359778
 *---------------------------------------------------------------------------*/
void menu_power_off_ask(MenuWork *menu)
{
    if (!popup_is_open())
    {
        menu->state = 0;
    }
    else if (!popup_close_requested())
    {
        if (bar_button_pushed(0))
        {
            snd_play_se(28);
            menu->counter = 0;
            menu->state = 13;
        }
        else if (bar_button_pushed(1))
        {
            snd_play_se(32);
            bar_set_button_text(35, 0);
            bar_set_button_text(42, 1);
            popup_close();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_close_user_group

  Description:  closes group 2 (items 10-13).

  Original:     0x023597E4
 *---------------------------------------------------------------------------*/
void menu_close_user_group(MenuWork *menu)
{
    int     i;

    if (menu_items_close(&menu->items[10], 4, &menu->items[10]))
    {
        for (i = 0; i < 4; i++)
        {
            (&menu->items[10])[i].active = 0;
        }
        menu->state = 0;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_user_group_input

  Description:  input in group 2 (items 10-13).

  Original:     0x0235981C
 *---------------------------------------------------------------------------*/
int menu_user_group_input(MenuWork *menu)
{
    int     next = 0;
    FWTouch *touch = &menu->touch;

    if (touch_clicked(touch, menu->items[2].desc->label) || bar_button_pushed(1) ||
        menu_down_on(menu, 10) || menu_down_on(menu, 11) || menu_down_on(menu, 12))
    {
        snd_play_se(37);
        page_set(14);
        bar_set_button_text(42, 1);
        menu->sel = &menu->items[2];
        menu->state = 10;
    }
    else if (touch_clicked(touch, menu->items[0].desc->label))
    {
        snd_play_se(37);
        page_set(14);
        menu->sel = &menu->items[0];
        menu->state = 10;
        menu->from = 2;
    }
    else if (touch_clicked(touch, menu->items[1].desc->label))
    {
        snd_play_se(37);
        page_set(14);
        menu->sel = &menu->items[1];
        menu->state = 10;
        menu->from = 5;
    }
    else if (touch_clicked(touch, menu->items[3].desc->label))
    {
        snd_play_se(37);
        page_set(14);
        menu->sel = &menu->items[3];
        menu->state = 10;
        menu->from = 11;
    }
    else if (touch_clicked(touch, menu->items[10].desc->label) || menu_ok_on(menu, 10))
    {
        page_set(5);
        menu->sel = &menu->items[10];
        next = 7;
    }
    else if (touch_clicked(touch, menu->items[11].desc->label) || menu_ok_on(menu, 11))
    {
        page_set(6);
        menu->sel = &menu->items[11];
        next = 12;
    }
    else if (touch_clicked(touch, menu->items[12].desc->label) || menu_ok_on(menu, 12))
    {
        page_set(8);
        menu->sel = &menu->items[12];
        next = 8;
    }
    else if (touch_clicked(touch, menu->items[13].desc->label) || menu_ok_on(menu, 13))
    {
        page_set(7);
        menu->sel = &menu->items[13];
        next = 5;
    }
    else
    {
        (void)menu_move_selection(menu);
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         menu_open_user_group

  Description:  opens group 2 (items 10-13).

  Original:     0x023599F4
 *---------------------------------------------------------------------------*/
void menu_open_user_group(MenuWork *menu)
{
    if (menu_items_open(&menu->items[10], 4))
    {
        menu->state = 9;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_close_date_group

  Description:  closes group 1 (items 7-9).

  Original:     0x02359A14
 *---------------------------------------------------------------------------*/
void menu_close_date_group(MenuWork *menu)
{
    int     i;

    if (menu_items_close(&menu->items[7], 3, &menu->items[7]))
    {
        for (i = 0; i < 3; i++)
        {
            (&menu->items[7])[i].active = 0;
        }
        menu->state = 0;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_date_group_input

  Description:  input in group 1 (items 7-9).

  Original:     0x02359A4C
 *---------------------------------------------------------------------------*/
int menu_date_group_input(MenuWork *menu)
{
    int     next = 0;
    FWTouch *touch = &menu->touch;

    if (touch_clicked(touch, menu->items[1].desc->label) || bar_button_pushed(1) ||
        menu_down_on(menu, 7) || menu_down_on(menu, 9))
    {
        snd_play_se(37);
        page_set(14);
        bar_set_button_text(42, 1);
        menu->sel = &menu->items[1];
        menu->state = 7;
    }
    else if (touch_clicked(touch, menu->items[0].desc->label))
    {
        snd_play_se(37);
        page_set(14);
        menu->sel = &menu->items[0];
        menu->state = 7;
        menu->from = 2;
    }
    else if (touch_clicked(touch, menu->items[2].desc->label))
    {
        snd_play_se(37);
        page_set(14);
        menu->sel = &menu->items[2];
        menu->state = 7;
        menu->from = 8;
    }
    else if (touch_clicked(touch, menu->items[3].desc->label))
    {
        snd_play_se(37);
        page_set(14);
        menu->sel = &menu->items[3];
        menu->state = 7;
        menu->from = 11;
    }
    else if (touch_clicked(touch, menu->items[7].desc->label) || menu_ok_on(menu, 7))
    {
        page_set(11);
        menu->sel = &menu->items[7];
        next = 9;
    }
    else if (touch_clicked(touch, menu->items[8].desc->label) || menu_ok_on(menu, 8))
    {
        page_set(9);
        menu->sel = &menu->items[8];
        next = 11;
    }
    else if (touch_clicked(touch, menu->items[9].desc->label) || menu_ok_on(menu, 9))
    {
        page_set(10);
        menu->sel = &menu->items[9];
        next = 10;
    }
    else
    {
        (void)menu_move_selection(menu);
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         menu_open_date_group

  Description:  opens group 1 (items 7-9).

  Original:     0x02359BE4
 *---------------------------------------------------------------------------*/
void menu_open_date_group(MenuWork *menu)
{
    if (menu_items_open(&menu->items[7], 3))
    {
        menu->state = 6;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_close_options_group

  Description:  closes group 0 (items 4-6).

  Original:     0x02359C04
 *---------------------------------------------------------------------------*/
void menu_close_options_group(MenuWork *menu)
{
    int     i;

    if (menu_items_close(&menu->items[4], 3, &menu->items[4]))
    {
        for (i = 0; i < 3; i++)
        {
            (&menu->items[4])[i].active = 0;
        }
        menu->state = 0;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_options_group_input

  Description:  input in group 0 (items 4-6).

  Original:     0x02359C38
 *---------------------------------------------------------------------------*/
int menu_options_group_input(MenuWork *menu)
{
    int     next = 0;
    FWTouch *touch = &menu->touch;

    if (touch_clicked(touch, menu->items[0].desc->label) || bar_button_pushed(1) ||
        menu_down_on(menu, 4) || menu_down_on(menu, 5))
    {
        snd_play_se(37);
        page_set(14);
        bar_set_button_text(42, 1);
        menu->sel = &menu->items[0];
        menu->state = 4;
    }
    else if (touch_clicked(touch, menu->items[1].desc->label))
    {
        snd_play_se(37);
        page_set(14);
        menu->sel = &menu->items[1];
        menu->state = 4;
        menu->from = 5;
    }
    else if (touch_clicked(touch, menu->items[2].desc->label))
    {
        snd_play_se(37);
        page_set(14);
        menu->sel = &menu->items[2];
        menu->state = 4;
        menu->from = 8;
    }
    else if (touch_clicked(touch, menu->items[3].desc->label))
    {
        snd_play_se(37);
        page_set(14);
        menu->sel = &menu->items[3];
        menu->state = 4;
        menu->from = 11;
    }
    else if (touch_clicked(touch, menu->items[4].desc->label) || menu_ok_on(menu, 4))
    {
        page_set(13);
        menu->sel = &menu->items[4];
        next = 4;
    }
    else if (touch_clicked(touch, menu->items[5].desc->label) || menu_ok_on(menu, 5))
    {
        page_set(12);
        menu->sel = &menu->items[5];
        next = 2;
    }
    else if (touch_clicked(touch, menu->items[6].desc->label) || menu_ok_on(menu, 6))
    {
        page_set(16);
        menu->sel = &menu->items[6];
        next = 13;
    }
    else
    {
        (void)menu_move_selection(menu);
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         menu_open_options_group

  Description:  opens group 0 (items 4-6).

  Original:     0x02359DC4
 *---------------------------------------------------------------------------*/
void menu_open_options_group(MenuWork *menu)
{
    if (menu_items_open(&menu->items[4], 3))
    {
        menu->state = 3;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_groups_input

  Description:  input on the group icons (row 0).

  Original:     0x02359DE4
 *---------------------------------------------------------------------------*/
int menu_groups_input(MenuWork *menu)
{
    int     next = 0;
    FWTouch *touch = &menu->touch;
    int     i;

    if (menu->from == 2 || touch_clicked(touch, menu->items[0].desc->label) || menu_ok_on(menu, 0) ||
        menu_up_on(menu, 0))
    {
        snd_play_se(36);
        page_set(3);
        bar_set_button_text(38, 1);
        for (i = 0; i < 3; i++)
        {
            (&menu->items[4])[i].active = 1;
        }
        menu->sel = &menu->items[gui_menu_group_head[0]];
        menu->state = 2;
    }
    else if (menu->from == 5 || touch_clicked(touch, menu->items[1].desc->label) || menu_ok_on(menu, 1) ||
             menu_up_on(menu, 1))
    {
        snd_play_se(36);
        page_set(2);
        bar_set_button_text(38, 1);
        for (i = 0; i < 3; i++)
        {
            (&menu->items[7])[i].active = 1;
        }
        menu->sel = &menu->items[gui_menu_group_head[1]];
        menu->state = 5;
    }
    else if (menu->from == 8 || touch_clicked(touch, menu->items[2].desc->label) || menu_ok_on(menu, 2) ||
             menu_up_on(menu, 2))
    {
        snd_play_se(36);
        page_set(1);
        bar_set_button_text(38, 1);
        for (i = 0; i < 4; i++)
        {
            (&menu->items[10])[i].active = 1;
        }
        menu->sel = &menu->items[gui_menu_group_head[2]];
        menu->state = 8;
    }
    else if (menu->from == 11 || touch_clicked(touch, menu->items[3].desc->label) || menu_ok_on(menu, 3))
    {
        menu->state = 11;
        page_set(4);
        menu->sel = &menu->items[gui_menu_group_head[3]];
        next = 6;
    }
    else if (bar_button_pushed(1))
    {
        snd_play_se(26);
        bar_set_button_text(37, 0);
        bar_set_button_text(39, 1);
        popup_open(72, 1);
        menu->state = 12;
    }
    else
    {
        (void)menu_move_selection(menu);
    }
    menu->from = -1;
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         menu_items_close

  Description:  moves n items towards ref, then to their place.

  Returns:      TRUE when the items are on ref

  Original:     0x02359FD0
 *---------------------------------------------------------------------------*/
BOOL menu_items_close(MenuItem *items, int count, MenuItem *target)
{
    BOOL    done = TRUE;
    int     i;

    for (i = 0; i < count; i++)
    {
        MenuItem *item = &items[i];

        if (item->pos.x < target->pos.x)
        {
            item->pos.x += 8;
            done = FALSE;
        }
        else if (item->pos.x > target->pos.x)
        {
            item->pos.x -= 8;
            done = FALSE;
        }
        else if (item->pos.y < target->pos.y)
        {
            item->pos.y += 8;
            done = FALSE;
        }
    }
    if (done)
    {
        for (i = 0; i < count; i++)
        {
            MenuItem *item = &items[i];
            const MenuItemDesc *desc = items[i].desc;

            if (item->pos.x < desc->pos.x)
            {
                item->pos.x += 8;
                done = FALSE;
            }
            else if (item->pos.x > desc->pos.x)
            {
                item->pos.x -= 8;
                done = FALSE;
            }
            else if (item->pos.y < desc->pos.y)
            {
                item->pos.y += 8;
                done = FALSE;
            }
        }
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         menu_items_open

  Description:  moves n items towards the home position of their group.

  Returns:      TRUE when they are there

  Original:     0x0235A094
 *---------------------------------------------------------------------------*/
BOOL menu_items_open(MenuItem *items, int count)
{
    int     i;
    BOOL    done = TRUE;

    for (i = 0; i < count; i++)
    {
        MenuItem *item = &items[i];
        const MenuItemDesc *desc = items[i].desc;

        if (item->pos.y > desc->home.y)
        {
            item->pos.y -= 8;
            done = FALSE;
        }
        else if (item->pos.x < desc->home.x)
        {
            item->pos.x += 8;
            done = FALSE;
        }
        else if (item->pos.x > desc->home.x)
        {
            item->pos.x -= 8;
            done = FALSE;
        }
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         menu_update_frames

  Description:  frame cell of each item from the touch and the selection.

  Original:     0x0235A0FC
 *---------------------------------------------------------------------------*/
void menu_update_frames(MenuWork *menu)
{
    BOOL    keyFocus;
    MenuItem *item;
    const MenuItemDesc *desc;
    int     pressedRect;
    int     currentRect;
    int     i;

    pressedRect = (int)menu->touch.pressedRect;
    currentRect = (int)menu->touch.currentRect;
    keyFocus = TRUE;

    /* key focus shown while a group is groupOpening (states 2..10) or about to groupOpening */
    if ((u32)(menu->state - 2) > 8)
    {
        BOOL    groupOpening = ((u32)menu->from == 2 || (u32)menu->from == 5 || (u32)menu->from == 8);

        if (!groupOpening)
        {
            keyFocus = FALSE;
        }
    }
    for (i = 0; i < 4; i++)
    {
        item = &menu->items[i];
        desc = item->desc;

        item->highlight = 0;
        if (pressedRect == currentRect && currentRect == item->desc->label)
        {
            item->cell = gui_menu_cells[desc->group][1];
        }
        else if (pressedRect == item->desc->label)
        {
            item->cell = gui_menu_cells[desc->group][1];
            item->highlight = 1;
        }
        else if (keyFocus)
        {
            if (item->desc->group == menu->sel->desc->group)
            {
                item->cell = gui_menu_cells[desc->group][2];
            }
            else
            {
                item->cell = gui_menu_cells[desc->group][3];
            }
        }
        else
        {
            item->cell = gui_menu_cells[desc->group][0];
        }
    }
    for (i = 0; i < 10; i++)
    {
        item = menu->items + 4 + i;
        desc = item->desc;

        item->highlight = 0;
        if (pressedRect == currentRect && currentRect == item->desc->label)
        {
            item->cell = gui_menu_cells[desc->group][1];
        }
        else if (pressedRect == item->desc->label)
        {
            item->cell = gui_menu_cells[desc->group][1];
            item->highlight = 1;
        }
        else
        {
            item->cell = gui_menu_cells[desc->group][0];
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_cursor_step

  Description:  moves the cursor one step along its path.

  Original:     0x0235A240
 *---------------------------------------------------------------------------*/
void menu_cursor_step(MenuCursor *cursor, MenuItem *items, MenuItem *target)
{
    const GUIPoint *nextPoint;

    if (cursor->item != target)
    {
        menu_cursor_set_path(cursor, items, target);
    }
    if (cursor->step != 4 && (nextPoint = cursor->path[cursor->step]) != NULL)
    {
        BOOL    done = TRUE;

        if (cursor->pos.x < nextPoint->x)
        {
            cursor->pos.x += 8;
            done = FALSE;
        }
        else if (cursor->pos.x > nextPoint->x)
        {
            cursor->pos.x -= 8;
            done = FALSE;
        }
        else if (cursor->pos.y < nextPoint->y)
        {
            cursor->pos.y += 8;
            done = FALSE;
        }
        else if (cursor->pos.y > nextPoint->y)
        {
            cursor->pos.y -= 8;
            done = FALSE;
        }
        if (done)
        {
            cursor->step++;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_cursor_set_path

  Description:  path of the cursor from its item to target, through the
                group icons when the group changes.

  Original:     0x0235A2B0
 *---------------------------------------------------------------------------*/
void menu_cursor_set_path(MenuCursor *cursor, MenuItem *items, MenuItem *target)
{
    int     i;
    int     pathIndex;
    MenuItem *prevItem;
    int     group;

    for (i = 0; i < 4; i++)
    {
        cursor->path[i] = NULL;
    }
    cursor->step = 0;
    prevItem = cursor->item;
    if (prevItem == NULL)
    {
        cursor->path[0] = &target->desc->home;
        cursor->item = target;
        return;
    }
    group = target->desc->group;
    if (prevItem->desc->group == group)
    {
        cursor->path[0] = &items[gui_menu_group_head[group]].desc->home;
        cursor->path[1] = &target->desc->home;
        cursor->item = target;
    }
    else
    {
        int     prevGroup = prevItem->desc->group;
        MenuItem *head = &items[gui_menu_group_head[prevGroup]];
        MenuItem *tail = &items[gui_menu_group_tail[prevGroup]];
        MenuItem *newTail = &items[gui_menu_group_tail[group]];
        MenuItem *newHead = &items[gui_menu_group_head[group]];

        pathIndex = 0;
        if (tail != prevItem)
        {
            pathIndex++;
            cursor->path[0] = &head->desc->home;
        }
        cursor->path[pathIndex] = &tail->desc->home;
        cursor->path[pathIndex + 1] = &newTail->desc->home;
        if (&items[gui_menu_group_tail[target->desc->group]] != target)
        {
            cursor->path[pathIndex + 2] = &newHead->desc->home;
        }
        cursor->item = target;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_down_on

  Description:  TRUE when DOWN is pressed on an item.

  Original:     0x0235A38C
 *---------------------------------------------------------------------------*/
BOOL menu_down_on(MenuWork *menu, int i)
{
    if (input_key_triggered(PAD_KEY_DOWN) && menu->sel == &menu->items[i])
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         menu_up_on

  Description:  TRUE when UP is pressed on an item.

  Original:     0x0235A3C0
 *---------------------------------------------------------------------------*/
BOOL menu_up_on(MenuWork *menu, int i)
{
    if (input_key_triggered(PAD_KEY_UP) && menu->sel == &menu->items[i])
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         menu_ok_on

  Description:  TRUE when the OK button is pushed on an item.

  Original:     0x0235A3F4
 *---------------------------------------------------------------------------*/
BOOL menu_ok_on(MenuWork *menu, int i)
{
    if (bar_button_pushed(0) && menu->sel == &menu->items[i])
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         menu_move_selection

  Description:  moves the selection with the +Control Pad.

  Original:     0x0235A428
 *---------------------------------------------------------------------------*/
BOOL menu_move_selection(MenuWork *menu)
{
    BOOL    moved = FALSE;

    if (menu->sel->desc->link[0] != -1 && input_key_triggered(PAD_KEY_UP))
    {
        menu->sel = &menu->items[menu->sel->desc->link[0]];
        moved = TRUE;
    }
    else if (menu->sel->desc->link[1] != -1 && input_key_triggered(PAD_KEY_DOWN))
    {
        menu->sel = &menu->items[menu->sel->desc->link[1]];
        moved = TRUE;
    }
    else if (menu->sel->desc->link[2] != -1 && input_key_triggered(PAD_KEY_LEFT))
    {
        menu->sel = &menu->items[menu->sel->desc->link[2]];
        moved = TRUE;
    }
    else if (menu->sel->desc->link[3] != -1 && input_key_triggered(PAD_KEY_RIGHT))
    {
        menu->sel = &menu->items[menu->sel->desc->link[3]];
        moved = TRUE;
    }
    if (moved)
    {
        snd_play_se(29);
    }
    return moved;
}
