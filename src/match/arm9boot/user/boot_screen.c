/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_screen.c

  Per-frame screen update of the ARM9 boot and the handlers of its screen
  states (fades, touch/key selection).

  Original functions: 0x0232027C .. 0x02320941 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers (the firmware code;
            the prebuilt ARM9 SDK libraries use -opt speed). logo_anim_draw_scaled passes a 2-byte struct
            by value without moving sp, which only mwccarm 2.0 build 56 does: open question.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_screen.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

#define GUI_MENU_ITEM_TEXTS         ((void *)0x023A584C)   /* text table of the menu items (Part 5) */
#define GUI_OBJ_CELLS               ((void *)0x023C0ED8)   /* = gui_obj_cells: OBJ cell data (Part 5) */
#define GUI_ALARM_ON_CELL_TBL       ((void *)0x023A4DEC)   /* = gui_alarm_on_tbl: alarm message frame */
#define GUI_BOOT_MENU_CELL_TBL      ((void *)0x023A4D44)   /* cell table of the boot menu */
#define GUI_WARNING_CELLS           ((void *)0x023D381C)   /* cell data of the start-up warning */

extern void     __clear(void *buf, u32 size);
extern u8       fwAnimData[];          /* 0x023AE1F8 */

extern const FWItemParam fwItemParam[5];   /* 0x0232FF00 */
extern const u16 fwStartupBackdrop;     /* 0x02330030 */
extern const u16 fwSetupBackdrop;       /* 0x02330034 */
extern const u16 fwWarningBackdrop;     /* 0x02330038 */
extern const u16 fwMenuBackdrop;        /* 0x0233003C */

/* graphics data linked at fixed addresses: each block has a begin and an end symbol (an end symbol
   and the begin of the next block are different literals in the original code) */
extern u8 gui_bg_chr[];                 /* 0x023AE3A0 */
extern u8 gui_bg_chr_end[];
extern u8 gui_bg_scr[];                 /* 0x023B6B20 */
extern u8 gui_bg_scr_end[];
extern u8 gui_color_scr[];              /* 0x023B7320 */
extern u8 gui_color_scr_end[];
extern u8 gui_startup_scr[];            /* 0x023B7B20 */
extern u8 gui_startup_scr_end[];
extern u8 gui_agblcd_bg3_scr[];         /* 0x023B9320 */
extern u8 gui_agblcd_bg3_scr_end[];
extern u8 gui_agblcd_bg2_scr[];         /* 0x023B9B20 */
extern u8 gui_agblcd_bg2_scr_end[];
extern u8 gui_menu_scr[];               /* 0x023BA320 */
extern u8 gui_bg_pltt[];                /* 0x023BBB20 */
extern u8 gui_bg_pltt_end[];
extern u8 gui_obj_pltt[];               /* 0x023BC320 */
extern u8 gui_obj_pltt_end[];
extern u8 gui_warning_pltt[];           /* 0x023BC920 */
extern u8 gui_warning_pltt_end[];
extern u8 gui_logo_pltt[];              /* 0x023BCB20 */
extern u8 gui_logo_pltt_end[];
extern FWTextTable gui_alarm_mode_texts; /* 0x023A5924 */
extern FWCellData gui_logo_cells;       /* 0x023D3970 */
extern u8 gui_color_pltt[];             /* 0x023BC720 */
extern FWTextTable gui_warning_texts_jp; /* 0x023A6B7C */
extern FWTextTable gui_warning_texts_en; /* 0x023A717C */
extern FWTextTable gui_warning_texts_fr; /* 0x023A627C */
extern FWTextTable gui_warning_texts_de; /* 0x023A6548 */
extern FWTextTable gui_warning_texts_it; /* 0x023A685C */
extern FWTextTable gui_warning_texts_es; /* 0x023A6E64 */
extern FWCellTbl gui_warning_cell_tbl_jp; /* 0x023A574C */
extern FWCellTbl gui_warning_cell_tbl_en; /* 0x023A576C */
extern FWCellTbl gui_warning_cell_tbl_fr; /* 0x023A571C */
extern FWCellTbl gui_warning_cell_tbl_de; /* 0x023A572C */
extern FWCellTbl gui_warning_cell_tbl_it; /* 0x023A573C */
extern FWCellTbl gui_warning_cell_tbl_es; /* 0x023A575C */

void            menu_init(void);
void            startup_play_jingle(void);
void            banner_get_title(u16 *dst);
void            menu_lid_opened(void);
void            menu_vblank(void);
void            menu_move_cursor(FWBootWork *bootWork);
void            menu_init_cursor(FWBootWork *bootWork);
void            logo_anim_start_fade(FWAnim *anim);
void            logo_anim_update(FWAnim *anim);
void            logo_anim_load(FWAnim *anim);
int             menu_touch_state(FWTouchObj *touchObj, int id);
BOOL            menu_touch_pressed(FWTouchObj *touchObj, int id);
BOOL            menu_touch_clicked(FWTouchObj *touchObj, int id);
void            menu_touch_update(FWTouchObj *touchObj);
void            menu_touch_reset(FWTouchObj *touchObj);
extern FWRectTable gui_boot_menu_rects; /* 0x023A4848 */
void            logo_anim_draw(FWAnim *anim, BOOL sparkle);
void            logo_anim_draw_scaled(int cell, int x, int y, int pltt, fx32 scale);
void            logo_anim_interpolate(FWAnimElem *elem, int frame);
fx32            anim_ease(int frame, int frame0, fx32 value0, fx32 ease, int frame1, fx32 value1);
int             menu_update(void);
void            menu_scroll_up(void);
void            menu_start_mode(void);
void            menu_scroll_down(void);
int             menu_fade_to_black(void);
int             menu_launch_selected(void);
void            menu_input(void *touch);
void            menu_select_item(void);
void            menu_fade_in_items(void);
void            menu_show_items(void);
int             startup_fade_out(void);
void            startup_wait(void);
void            startup_fade_in(void);
void            menu_draw(void);


extern FWCellTbl gui_logo_cell_tbl;     /* 0x023A54FC */

/* cell of each animation element (0x0232FED8) */
static const s16 sAnimCell[20] = { 5, 1, 2, 3, 4, 0, 6, 7, 8, 9, 10, 11, 12, 12, 12, 12, 12, 12, 12, 12 };

/* cursor frame: positions of the 4 corners for each cursor position (0x0232FF50) */
static const fx32 sCursorPos[7][4][2] = {
    { { FX32_CONST(119), FX32_CONST(174) }, { FX32_CONST(136), FX32_CONST(174) }, { FX32_CONST(136), FX32_CONST(186) }, { FX32_CONST(119), FX32_CONST(186) } },
    { { FX32_CONST(38), FX32_CONST(126) }, { FX32_CONST(217), FX32_CONST(126) }, { FX32_CONST(217), FX32_CONST(161) }, { FX32_CONST(38), FX32_CONST(161) } },
    { { FX32_CONST(134), FX32_CONST(78) }, { FX32_CONST(217), FX32_CONST(78) }, { FX32_CONST(217), FX32_CONST(113) }, { FX32_CONST(134), FX32_CONST(113) } },
    { { FX32_CONST(38), FX32_CONST(78) }, { FX32_CONST(121), FX32_CONST(78) }, { FX32_CONST(121), FX32_CONST(113) }, { FX32_CONST(38), FX32_CONST(113) } },
    { { FX32_CONST(38), FX32_CONST(30) }, { FX32_CONST(217), FX32_CONST(30) }, { FX32_CONST(217), FX32_CONST(65) }, { FX32_CONST(38), FX32_CONST(65) } },
    { { FX32_CONST(232), FX32_CONST(174) }, { FX32_CONST(249), FX32_CONST(174) }, { FX32_CONST(249), FX32_CONST(186) }, { FX32_CONST(232), FX32_CONST(186) } },
    { { FX32_CONST(7), FX32_CONST(174) }, { FX32_CONST(24), FX32_CONST(174) }, { FX32_CONST(24), FX32_CONST(186) }, { FX32_CONST(7), FX32_CONST(186) } },
};

/*---------------------------------------------------------------------------*
  Name:         menu_init

  Description:  initializes the boot screen: work area, items, main and sub
                engine BG/OBJ, graphics data, VBlank interrupt.

  Note:         byte-exact since msg_set_language gets its argument (the
                language just stored), found with the real prototypes of
                fw_boot_api.h (2026-10-04); the old r0/r1 swap came from the
                missing argument.

  Original:     0x02320DD8
 *---------------------------------------------------------------------------*/
void menu_init(void)
{
    int     i;
    u32     bg1CharSize;
    u32     bgPlttSize;
    void   *labelList;

    input_init();
    input_update();
    MI_CpuClearFast(&fwBootWork, sizeof(FWBootWork));
    menu_touch_reset(&fwBootWork.touch);
    for (i = 0; i < 5; i++)
    {
        fwBootWork.item[i].param = fwItemParam[i];
    }
    fwBootWork.nextState = 5;
    fwBootWork.selected = -1;
    fwBootWork.pulseLevelA = 31;
    fwBootWork.pulseLevelB = 31;
    fwBootWork.language = FW_CONFIG_OPTION.language;
    msg_set_language(fwBootWork.language);
    {
        RTCDate date;
        NVRAMConfigDate *birthday = &FW_CONFIG->ncd.owner.birthday;

        rtc_get_date(&date);
        fwBootWork.flags.birthday = (date.month == birthday->month && date.day == birthday->day);
    }

    GX_DispOff();
    GXS_DispOff();
    MI_CpuFillFast((void *)HW_DB_OAM, 192, HW_DB_OAM_SIZE);
    MI_CpuClearFast((void *)HW_DB_PLTT, HW_DB_PLTT_SIZE);
    gx_set_bank_bg(1);
    gx_set_bank_obj(2);

    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000,
                     GX_BG_CHARBASE_0x08000, GX_BG_EXTPLTT_01);
    G2_SetBG1Priority(0);
    G2_SetBG1Offset(0, 0);
    GX_SetVisiblePlane(GX_PLANEMASK_OBJ);
    bg1CharSize = (u32)(gui_bg_chr_end - gui_bg_chr);
    GX_LoadBG1Char(gui_bg_chr, 0, bg1CharSize);
    bgPlttSize = (u32)(gui_bg_pltt_end - gui_bg_pltt);
    GX_LoadBGPltt(gui_bg_pltt, 0, bgPlttSize);
    GX_LoadBG1Scr(gui_startup_scr, 0, (u32)(gui_startup_scr_end - gui_startup_scr));
    GX_LoadOBJPltt(gui_logo_pltt, 0, (u32)(gui_logo_pltt_end - gui_logo_pltt));
    GX_LoadBGPltt(&fwStartupBackdrop, 0, 2);
    gx_set_bank_sub_bg(4);
    gx_set_bank_sub_obj(8);

    GXS_SetGraphicsMode(GX_BGMODE_0);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x8000,
                      GX_BG_CHARBASE_0x18000, GX_BG_EXTPLTT_01);
    G2S_SetBG0Priority(0);
    G2S_BG0Mosaic(FALSE);
    G2S_SetBG0Offset(0, 0);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_512x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800,
                      GX_BG_CHARBASE_0x10000, GX_BG_EXTPLTT_01);
    G2S_SetBG1Priority(3);
    G2S_BG1Mosaic(FALSE);
    G2S_SetBG1Offset(17, 25);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x4000,
                          GX_BG_CHARBASE_0x10000);
    G2S_SetBG3Priority(0);
    G2S_BG3Mosaic(FALSE);
    G2S_SetBG3Offset(0, 0);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_128K);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_128K);
    GXS_LoadBG1Char(gui_bg_chr, 0, bg1CharSize);
    for (i = 0; i < 32; i++)
    {
        GXS_LoadBG1Scr(gui_menu_scr + (i * 2) * 64, (u32)(i * 64), 64);
        GXS_LoadBG1Scr(gui_menu_scr + (i * 2 + 1) * 64, (u32)(i * 64 + 0x800), 64);
    }
    popup_init_bg();
    MI_CpuCopy32(gui_bg_scr, (void *)HW_DB_BG_VRAM, (u32)(gui_bg_scr_end - gui_bg_scr));
    MI_CpuCopy32(gui_agblcd_bg2_scr, (void *)(HW_DB_BG_VRAM + 0x3000), (u32)(gui_agblcd_bg2_scr_end - gui_agblcd_bg2_scr));
    MI_CpuCopy32(gui_agblcd_bg3_scr, (void *)(HW_DB_BG_VRAM + 0x3800), (u32)(gui_agblcd_bg3_scr_end - gui_agblcd_bg3_scr));
    MI_CpuCopy32(gui_color_scr, (void *)(HW_DB_BG_VRAM + 0x4800), (u32)(gui_color_scr_end - gui_color_scr));

    obj_reset_mgr(obj_get_sub_mgr());
    obj_load_cell_chars(obj_get_sub_mgr(), GUI_OBJ_CELLS);
    obj_load_cell_chars(obj_get_sub_mgr(), GUI_WARNING_CELLS);
    obj_load_cell_chars(obj_get_main_mgr(), &gui_logo_cells);
    bar_setup(37, 41, 6);
    popup_reset();
    labelList = label_get_sub_list();
    label_list_init(labelList, cell_data_chr_size(GUI_OBJ_CELLS) + cell_data_chr_size(GUI_WARNING_CELLS));
    bar_init_labels(labelList);
    popup_init_labels(labelList);
    for (i = 0; i < 5; i++)
    {
        FWItem *item = &fwBootWork.item[i];

        if (item->param.textId >= 0)
        {
            label_add_text(labelList, &item->label, GUI_MENU_ITEM_TEXTS, item->param.textId);
        }
    }

    fwBootWork.flags.cardInserted = (FW_BOOT_STATUS & FW_STATUS_CARD) ? 1 : 0;
    if (fwBootWork.flags.cardInserted)
    {
        u16     title[129];

        __clear(title, sizeof(title));
        card_get_banner(fwBootWork.banner);
        GXS_LoadOBJ(fwBootWork.name.chr, 0x1FE00, sizeof(fwBootWork.name.chr));
        banner_get_title(title);
        label_set_string(&fwBootWork.item[4].label, title);
        logo_obj_load();
    }
    else
    {
        label_set_text(&fwBootWork.item[4].label, GUI_MENU_ITEM_TEXTS, 45);
        fwBootWork.item[4].label.pltt = 4;                  /* grayed out */
    }

    fwBootWork.flags.agbInserted = (FW_BOOT_STATUS & FW_STATUS_AGB) != 0;
    if (fwBootWork.flags.agbInserted)
    {
        label_set_text(&fwBootWork.item[1].label, GUI_MENU_ITEM_TEXTS, 47);
    }
    else
    {
        fwBootWork.flags.otherCtrdg = CTRDG_IsExisting();
        if (fwBootWork.flags.otherCtrdg)
        {
            label_set_text(&fwBootWork.item[1].label, GUI_MENU_ITEM_TEXTS, 49);
        }
        else
        {
            label_set_text(&fwBootWork.item[1].label, GUI_MENU_ITEM_TEXTS, 48);
            fwBootWork.item[1].label.pltt = 4;                  /* grayed out */
        }
    }
    label_add_text(labelList, &fwBootWork.mode.label, &gui_alarm_mode_texts, 97);

    if (boot_info_get()->needsSetup)
    {
        fwBootWork.flags.logoShown = 1;
        GXS_SetVisiblePlane(GX_PLANEMASK_OBJ);
        GXS_LoadOBJPltt(gui_obj_pltt, 0, (u32)(gui_obj_pltt_end - gui_obj_pltt));
        GXS_LoadBGPltt(gui_bg_pltt, 0, bgPlttSize);
        GXS_LoadBGPltt(&fwSetupBackdrop, 0, 2);
        fwBootWork.state = 1;
    }
    else
    {
        void   *text = NULL;
        u32     objPlttSize;

        switch (fwBootWork.language)
        {
        case 0:
            text = &gui_warning_texts_jp;
            fwBootWork.warningCells = &gui_warning_cell_tbl_jp;
            break;
        case 1:
            text = &gui_warning_texts_en;
            fwBootWork.warningCells = &gui_warning_cell_tbl_en;
            break;
        case 2:
            text = &gui_warning_texts_fr;
            fwBootWork.warningCells = &gui_warning_cell_tbl_fr;
            break;
        case 3:
            text = &gui_warning_texts_de;
            fwBootWork.warningCells = &gui_warning_cell_tbl_de;
            break;
        case 4:
            text = &gui_warning_texts_it;
            fwBootWork.warningCells = &gui_warning_cell_tbl_it;
            break;
        case 5:
            text = &gui_warning_texts_es;
            fwBootWork.warningCells = &gui_warning_cell_tbl_es;
            break;
        }
        bg_draw_text_page(text, 1);
        fwBootWork.flags.warningShown = 1;
        fwBootWork.flags.logoShown = 1;
        fwBootWork.state = 0;
        objPlttSize = (u32)(gui_warning_pltt_end - gui_warning_pltt);
        GXS_LoadOBJPltt(gui_warning_pltt, 0, objPlttSize);
        GXS_LoadBGPltt(gui_warning_pltt, 0, objPlttSize);
        GXS_LoadBGPltt(&fwWarningBackdrop, 0, 2);
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0, GX_BLEND_PLANEMASK_BD, 0, 16);
    }

    menu_init_cursor(&fwBootWork);
    logo_anim_load(&fwBootWork.anim);
    mode_init(&fwBootWork.mode, 18, 8);
    power_set_lid_callback(menu_lid_opened);
    OS_SetIrqFunction(OS_IE_V_BLANK, menu_vblank);
    (void)OS_EnableIrqMask(OS_IE_V_BLANK);
    (void)GX_VBlankIntr(TRUE);
    GX_DispOn();
    GXS_DispOn();
}

/*---------------------------------------------------------------------------*
  Name:         menu_update

  Description:  per-frame screen update: runs the handler of the current
                mode / screen state, handles the Game Pak removal.

  Returns:      action code for NitroMain (0 none)

  Original:     0x0232027C
 *---------------------------------------------------------------------------*/
int menu_update(void)
{
    int     result = 0;
    void   *touch = &fwBootWork.touch;
    void   *modeWork = &fwBootWork.mode;

    input_update();
    obj_begin_frame();
    if (fwBootWork.flags.topOn && !fwBootWork.flags.topFading)
    {
        top_update();
    }
    bar_update();
    popup_update();
    menu_touch_update(touch);
    rtc_get_time(&fwBootWork.mode.time);

    switch (fwBootWork.mode.state)
    {
    case 0:
        switch (fwBootWork.state)
        {
        case 0:
            startup_fade_in();
            break;
        case 1:
            startup_wait();
            break;
        case 2:
            result = startup_fade_out();
            break;
        case 3:
            menu_show_items();
            break;
        case 4:
            menu_fade_in_items();
            break;
        case 5:
            menu_input(touch);
            break;
        case 6:
            result = menu_launch_selected();
            break;
        case 7:
            result = menu_fade_to_black();
            break;
        case 8:
            menu_scroll_down();
            break;
        case 9:
            menu_start_mode();
            break;
        case 10:
            menu_scroll_up();
            break;
        }
        break;
    case 1:
        mode_ask_confirm(touch, modeWork);
        break;
    case 2:
        alarm_ask_on_off(touch, modeWork);
        break;
    case 3:
        alarm_fade_in_planes(modeWork);
        break;
    case 4:
        alarm_fade_in_message(modeWork);
        break;
    case 5:
        alarm_waiting(modeWork);
        break;
    case 6:
        alarm_ringing(modeWork);
        break;
    case 7:
        alarm_fade_to_message(modeWork);
        break;
    case 9:
        mode_fade_out(modeWork);
        break;
    case 8:
        alarm_ring_input(touch, modeWork);
        break;
    }

    if (CTRDG_IsPulledOut())
    {
        label_set_text(&fwBootWork.item[1].label, GUI_MENU_ITEM_TEXTS, 48);
        fwBootWork.item[1].label.pltt = 4;                  /* grayed out */
        fwBootWork.flags.agbInserted = 0;
        fwBootWork.flags.otherCtrdg = 0;
    }
    alarm_update_elapsed(&fwBootWork.mode);
    if (result)
    {
        fwBootWork.flags.menuShown = 0;
    }
    menu_draw();
    return result;
}

/*---------------------------------------------------------------------------*
  Name:         menu_scroll_up

  Description:  scrolls the menu back up after the alarm sub-mode.

  Original:     0x02320410
 *---------------------------------------------------------------------------*/
void menu_scroll_up(void)
{
    if (fwBootWork.scrollY != 0)
    {
        fwBootWork.scrollY -= 8;
        return;
    }
    fwBootWork.flags.alarmOpen = 0;
    fwBootWork.state = 5;
}

/*---------------------------------------------------------------------------*
  Name:         menu_start_mode

  Description:  starts the requested sub-mode of the menu.

  Original:     0x0232043C
 *---------------------------------------------------------------------------*/
void menu_start_mode(void)
{
    if (fwBootWork.nextState == 10)
    {
        bar_show();
        fwBootWork.state = 10;
        fwBootWork.nextState = 5;
    }
    else if (fwBootWork.mode.next == 2)
    {
        fwBootWork.mode.next = 0;
        fwBootWork.mode.state = 2;
        popup_open(58, 1);
    }
    else if (fwBootWork.mode.next == 3)
    {
        bar_show();
        alarm_view_show(1);
        fwBootWork.mode.next = 0;
        fwBootWork.mode.state = 3;
    }
    else if (fwBootWork.mode.next == 4)
    {
        bar_show();
        fwBootWork.mode.next = 0;
        fwBootWork.mode.state = 4;
    }
    else if (fwBootWork.mode.next == 9)
    {
        fwBootWork.mode.next = 0;
        fwBootWork.mode.state = 9;
    }
    else if (fwBootWork.mode.next == 6)
    {
        bar_show();
        fwBootWork.mode.next = 0;
        fwBootWork.mode.state = 6;
    }
    else if (fwBootWork.mode.next == 0)
    {
        bar_show();
        fwBootWork.state = 10;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_scroll_down

  Description:  scrolls the menu down and opens the alarm question.

  Original:     0x023204E0
 *---------------------------------------------------------------------------*/
void menu_scroll_down(void)
{
    if (fwBootWork.scrollY != 176)
    {
        fwBootWork.scrollY += 8;
    }
    else
    {
        alarm_show_message(&fwBootWork.mode);
        fwBootWork.state = 9;
        fwBootWork.mode.flags.quit = 0;
        fwBootWork.mode.state = 1;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_fade_to_black

  Description:  fades both screens to black before starting a cartridge.

  Original:     0x02320524
 *---------------------------------------------------------------------------*/
int menu_fade_to_black(void)
{
    int     result = 0;

    if (++fwBootWork.frameCount <= 30)
    {
        int     bright = (fwBootWork.frameCount * 16) / 30;

        GX_SetMasterBrightness(bright);
        GXS_SetMasterBrightness(bright);
    }
    else
    {
        switch (fwBootWork.selected)
        {
        case 4:
            result = 4;
            break;
        case 1:
            result = 5;
            break;
        }
    }
    return result;
}

/*---------------------------------------------------------------------------*
  Name:         menu_launch_selected

  Description:  slides the selected item out and returns its action.

  Original:     0x02320578
 *---------------------------------------------------------------------------*/
int menu_launch_selected(void)
{
    int     result = 0;
    FWItem *item = &fwBootWork.item[fwBootWork.selected];

    if (item->param.y > -120)
    {
        item->param.y = item->param.y - 6;
    }
    if (++fwBootWork.frameCount <= 30)
    {
        int     alpha = (fwBootWork.frameCount * 16) / 30;

        G2S_SetBlendAlpha(0, 2, 16 - alpha, alpha);
    }
    else
    {
        switch (fwBootWork.selected)
        {
        case 0:
            result = 1;
            break;
        case 3:
            result = 2;
            break;
        case 2:
            result = 3;
            break;
        case 1:
        case 4:
            fwBootWork.frameCount = 0;
            fwBootWork.state = 7;
            break;
        }
    }
    top_update_fade_out();
    return result;
}

/*---------------------------------------------------------------------------*
  Name:         menu_input

  Description:  menu input: item selection, alarm, backlight.

  Original:     0x02320614
 *---------------------------------------------------------------------------*/
void menu_input(void *touch)
{
    int     cursor;

    menu_move_cursor(&fwBootWork);
    cursor = fwBootWork.touch.cursor.position;

    if (menu_touch_clicked(touch, 5) || (input_key_triggered(1) && cursor == 0))
    {
        menu_select_item();
        fwBootWork.selected = 0;
    }
    else if (menu_touch_clicked(touch, 0) || (input_key_triggered(1) && cursor == 3))
    {
        menu_select_item();
        fwBootWork.selected = 3;
        top_start_fade_out();
        fwBootWork.flags.topFading = 1;
    }
    else if (menu_touch_clicked(touch, 2) || (input_key_triggered(1) && cursor == 2))
    {
        menu_select_item();
        fwBootWork.selected = 2;
    }
    else if ((fwBootWork.flags.cardInserted && menu_touch_clicked(touch, 1)) || (input_key_triggered(1) && cursor == 4))
    {
        menu_select_item();
        fwBootWork.selected = 4;
    }
    else if ((fwBootWork.flags.agbInserted && menu_touch_clicked(touch, 3)) || (input_key_triggered(1) && cursor == 1))
    {
        menu_select_item();
        fwBootWork.selected = 1;
    }
    else if (menu_touch_pressed(touch, 4) || (input_key_triggered(1) && cursor == 5))
    {
        snd_play_se(38);
        bar_hide();
        fwBootWork.flags.alarmOpen = 1;
        fwBootWork.state = 8;
    }
    else if (menu_touch_pressed(touch, 6) || (input_key_triggered(1) && cursor == 6))
    {
        /* next backlight level (the casts give the original u8 then u16 extension) */
        FW_CONFIG_OPTION.backLight = (u16)(s16)(u8)((FW_CONFIG_OPTION.backLight + 1) & 3);
        backlight_on();
        snd_play_se(45);
        settings_write((void *)HW_NVRAM_USER_INFO);
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_select_item

  Description:  plays the selection sound and starts launching the item.

  Original:     0x023207B0
 *---------------------------------------------------------------------------*/
void menu_select_item(void)
{
    snd_play_se(26);
    fwBootWork.state = 6;
}

/*---------------------------------------------------------------------------*
  Name:         menu_fade_in_items

  Description:  fades the menu items in.

  Original:     0x023207CC
 *---------------------------------------------------------------------------*/
void menu_fade_in_items(void)
{
    if (++fwBootWork.frameCount <= 15)
    {
        int     alpha = (fwBootWork.frameCount * 16) / 15;

        reg_G2S_DB_BLDALPHA = (u16)(alpha | ((16 - alpha) << 8));
    }
    else
    {
        reg_G2S_DB_BLDCNT = 0;
        fwBootWork.frameCount = 0;
        fwBootWork.state = 5;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_show_items

  Description:  fades the menu in and shows its items.

  Original:     0x02320818
 *---------------------------------------------------------------------------*/
void menu_show_items(void)
{
    if (++fwBootWork.frameCount <= 15)
    {
        int     alpha = (fwBootWork.frameCount * 16) / 15;

        reg_G2S_DB_BLDALPHA = (u16)(alpha | ((16 - alpha) << 8));
    }
    else
    {
        G2S_SetBlendAlpha(0, 2, 0, 16);
        fwBootWork.frameCount = 0;
        fwBootWork.flags.menuShown = 1;
        fwBootWork.state = 4;
    }
}

/*---------------------------------------------------------------------------*
  Name:         startup_fade_out

  Description:  fades the start-up screen out and decides what follows.

  Original:     0x02320880
 *---------------------------------------------------------------------------*/
int startup_fade_out(void)
{
    int     result = 0;
    FWBootInfo *info = boot_info_get();

    logo_anim_update(&fwBootWork.anim);
    if (++fwBootWork.frameCount <= 15)
    {
        int     alpha = (fwBootWork.frameCount * 16) / 15;

        reg_G2S_DB_BLDALPHA = (u16)((16 - alpha) | (alpha << 8));
        if (fwBootWork.frameCount == 15)
        {
            fwBootWork.flags.warningShown = 0;
            fwBootWork.flags.logoShown = 0;
        }
    }
    else if (info->autoStart || info->startCard)
    {
        snd_restart_capture();
        result = 4;
    }
    else if (info->needsSetup)
    {
        snd_restart_capture();
        result = 1;
    }
    else
    {
        snd_restart_capture();
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1F00) | 0x1200;
        G2S_SetBlendAlpha(2, 32, 0, 16);
        top_start();
        fwBootWork.flags.reloadPltt = 1;
        fwBootWork.flags.topOn = 1;
        fwBootWork.frameCount = 0;
        fwBootWork.state = 3;
    }
    return result;
}

/*---------------------------------------------------------------------------*
  Name:         startup_wait

  Description:  start-up screen: waits for a key or the touch panel.

  Original:     0x0232096C
 *---------------------------------------------------------------------------*/
void startup_wait(void)
{
    ++fwBootWork.frameCount;
    logo_anim_update(&fwBootWork.anim);
    if (fwBootWork.flags.pulse)
    {
        int     pulseFrame = fwBootWork.frameCount - 90;
        int     pulsePhase = pulseFrame % 30;

        if ((pulseFrame / 30) & 1)
        {
            fwBootWork.pulseLevelA = (pulsePhase * 31) / 30;
            fwBootWork.pulseLevelB = (pulsePhase * 31 + (30 - pulsePhase) * 20) / 30;
        }
        else
        {
            fwBootWork.pulseLevelA = ((30 - pulsePhase) * 31) / 30;
            fwBootWork.pulseLevelB = (pulsePhase * 20 + (30 - pulsePhase) * 31) / 30;
        }
    }
    if (fwBootWork.frameCount == 90)
    {
        fwBootWork.flags.pulse = 1;
    }
    if (fwBootWork.frameCount > 90)
    {
        if (input_key_held(0xFFF) || input_is_touching() || fwBootWork.frameCount > 3600
            || boot_info_get()->needsSetup || boot_info_get()->startCard)
        {
            if (fwBootWork.frameCount <= 3600 && !boot_info_get()->needsSetup && !boot_info_get()->startCard)
            {
                snd_play_se(49);
            }
            logo_anim_start_fade(&fwBootWork.anim);
            fwBootWork.frameCount = 0;
            fwBootWork.state = 2;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         startup_fade_in

  Description:  fades the start-up screen in.

  Original:     0x02320AA8
 *---------------------------------------------------------------------------*/
void startup_fade_in(void)
{
    ++fwBootWork.frameCount;
    logo_anim_update(&fwBootWork.anim);
    if (fwBootWork.frameCount <= 15)
    {
        int     alpha = (fwBootWork.frameCount * 16) / 15;

        reg_G2S_DB_BLDALPHA = (u16)(alpha | ((16 - alpha) << 8));
    }
    else
    {
        fwBootWork.frameCount = 0;
        fwBootWork.state = 1;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_draw

  Description:  draws the screen (items, selection, OBJ).

  Original:     0x02320AF8
 *---------------------------------------------------------------------------*/
void menu_draw(void)
{
    static const int sDepth[2] = { 0, 1 };
    static const int sColor[3] = { 2, 3, 4 };
    void   *mgr = obj_get_sub_mgr();
    int     i;

    bar_draw();
    popup_draw();
    if (fwBootWork.mode.flags.messageShown)
    {
        label_draw(&fwBootWork.mode.label, 0, 0, 0, 1);
        obj_draw_cell_origin(mgr, GUI_OBJ_CELLS, GUI_ALARM_ON_CELL_TBL, 0);
    }
    if (fwBootWork.flags.warningShown)
    {
        obj_draw_all_cells_mode(mgr, GUI_WARNING_CELLS, fwBootWork.warningCells, 1);
    }
    if (fwBootWork.flags.logoShown)
    {
        logo_anim_draw(&fwBootWork.anim, fwBootWork.flags.cardInserted);
    }
    if (!fwBootWork.flags.menuShown)
    {
        return;
    }

    for (i = 0; i < 4; i++)
    {
        FWTouchRect *corner = &fwBootWork.touch.cursor.rect[i];
        int     y = fwBootWork.scrollY + corner->y / FX32_ONE;

        if (y > 240)
        {
            y = 240;
        }
        obj_draw_cell_mode(mgr, GUI_OBJ_CELLS, GUI_BOOT_MENU_CELL_TBL, corner->id, corner->x / FX32_ONE, y, 1);
    }

    for (i = 0; i < 5; i++)
    {
        FWItem *item = &fwBootWork.item[i];
        int     objMode = 1;
        int     y = item->param.y + fwBootWork.scrollY;
        int     pltt;

        if (y > 128)
        {
            y = 128;
        }
        if (i == fwBootWork.selected)
        {
            objMode = 0;
        }
        if (item->param.textId >= 0)
        {
            label_draw(&item->label, item->param.x, y, 1, objMode);
        }
        switch (menu_touch_state(&fwBootWork.touch, item->param.touchId))
        {
        case 0:
        case 1:
            pltt = sColor[1];
            break;
        case 2:
            pltt = sColor[2];
            break;
        default:
            pltt = sColor[0];
            break;
        }

        if (i == 4)
        {
            if (fwBootWork.flags.cardInserted)
            {
                GXOamAttr oam;

                oam.attr01 = (u32)(((item->param.x + 40) & 0x1FF) << 16 | (((y + 79) & 0xFF) | (objMode << 10) | 0x80000000));
                oam.attr2 = 0xE7FC;
                obj_append_oam(mgr, &oam, NULL);
            }
            else
            {
                pltt = 4;
                obj_draw_cell_all(mgr, GUI_OBJ_CELLS, GUI_BOOT_MENU_CELL_TBL, 4, item->param.x, y, 4, objMode, 1);
            }
        }
        else if (i == 1)
        {
            int     gbaPltt;

            if (!fwBootWork.flags.agbInserted)
            {
                pltt = 4;
                gbaPltt = !fwBootWork.flags.otherCtrdg ? 4 : sColor[0];
            }
            else
            {
                gbaPltt = sColor[0];
            }
            obj_draw_cell_all(mgr, GUI_OBJ_CELLS, GUI_BOOT_MENU_CELL_TBL, 5, item->param.x, y, gbaPltt, objMode, 1);
        }
        else if (i == 3)
        {
            if (fwBootWork.language == 0)
            {
                obj_draw_cell_all(mgr, GUI_OBJ_CELLS, GUI_BOOT_MENU_CELL_TBL, 13, item->param.x, y, pltt, objMode, 1);
            }
        }
        obj_draw_cell_all(mgr, GUI_OBJ_CELLS, GUI_BOOT_MENU_CELL_TBL, item->param.cell, item->param.x, y, pltt, objMode, 1);
    }

    {
        int     barY = fwBootWork.scrollY;

        if (barY >= 48)
        {
            barY = 48;
        }
        obj_draw_cell_all(mgr, GUI_OBJ_CELLS, GUI_BOOT_MENU_CELL_TBL, 8, 0, barY, 1, 1, 1);
        obj_draw_cell_all(mgr, GUI_OBJ_CELLS, GUI_BOOT_MENU_CELL_TBL, 7, 0, barY, sDepth[fwBootWork.flags.alarmOpen], 1, 1);
    }
}

/*---------------------------------------------------------------------------*
  Name:         startup_play_jingle

  Description:  start-up jingle: the birthday one when the date is the owner's
                birthday (flag birthday).

  Original:     0x02321450
 *---------------------------------------------------------------------------*/
void startup_play_jingle(void)
{
    if (!boot_info_get()->needsSetup && fwBootWork.flags.birthday)
    {
        snd_play_se(2);
    }
    else
    {
        snd_play_se(1);
    }
}

/*---------------------------------------------------------------------------*
  Name:         banner_get_title

  Description:  copies the text of the current language (or of the first
                language in the fallback order that has one) to dst.

  Original:     0x02321488
 *---------------------------------------------------------------------------*/
void banner_get_title(u16 *dst)
{
    static const s16 sOrderOther[6] = { 1, 3, 2, 5, 4, 0 };
    static const s16 sOrderJapanese[6] = { 0, 1, 3, 2, 5, 4 };
    static const s16 sOrderEnglish[6] = { 1, 2, 5, 3, 4, 0 };
    int     i;
    int     language = fwBootWork.language;
    FWNameWork *name = &fwBootWork.name;

    if (name->text[language][0] == 0)
    {
        const s16 *order;

        if (language == 0)
        {
            order = sOrderJapanese;
        }
        else if (language == 1)
        {
            order = sOrderEnglish;
        }
        else
        {
            order = sOrderOther;
        }
        for (i = 0; i < 6; i++)
        {
            int     fallback = order[i];

            if (name->text[fallback][0] != 0)
            {
                language = fallback;
                break;
            }
        }
    }
    for (i = 0; i < 128; i++)
    {
        dst[i] = fwBootWork.name.text[language][i];
    }
    dst[i] = 0;
}

/*---------------------------------------------------------------------------*
  Name:         menu_lid_opened

  Description:  lid opened: resets the idle count and the backlight.

  Original:     0x02321514
 *---------------------------------------------------------------------------*/
void menu_lid_opened(void)
{
    fwBootWork.mode.idleFrames = 0;
    if (boot_info_get()->lidBacklight)
    {
        if (!boot_info_get()->backlightOn)
        {
            backlight_on();
        }
        boot_info_get()->backlightOn = 1;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_vblank

  Description:  VBlank interrupt handler of the boot screen.

  Original:     0x02321558
 *---------------------------------------------------------------------------*/
void menu_vblank(void)
{
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
    if (fwBootWork.flags.reloadPltt)
    {
        int     color = FW_CONFIG->ncd.owner.favoriteColor;
        u8     *pltt;

        GXS_LoadOBJPltt(gui_obj_pltt, 0, (u32)(gui_obj_pltt_end - gui_obj_pltt));
        GXS_LoadOBJPltt(fwBootWork.name.pltt, 0x1C0, sizeof(fwBootWork.name.pltt));
        GXS_LoadBGPltt(gui_bg_pltt, 0, (u32)(gui_bg_pltt_end - gui_bg_pltt));
        GXS_LoadBGPltt(&fwMenuBackdrop, 0, 2);
        pltt = gui_color_pltt + color * 32;
        GXS_LoadBGPltt(pltt, 0x1E0, 32);
        GXS_LoadOBJPltt(pltt, 0x1E0, 32);
        fwBootWork.flags.reloadPltt = 0;
    }
    if (fwBootWork.flags.warningShown)
    {
        int     levelB = fwBootWork.pulseLevelB;
        int     levelA = fwBootWork.pulseLevelA;

        fwBootWork.pulseColors = (u32)((u16)GX_RGB(levelA, levelA, levelA) << 16 | (u16)GX_RGB(levelB, levelB, levelB));
        DC_StoreRange(&fwBootWork.pulseColors, sizeof(fwBootWork.pulseColors));
        GXS_LoadBGPltt(&fwBootWork.pulseColors, 14, sizeof(fwBootWork.pulseColors));
    }
    if (fwBootWork.flags.topOn && !fwBootWork.flags.topFading)
    {
        top_vblank();
    }
    obj_vblank_transfer();
}

/*---------------------------------------------------------------------------*
  Name:         menu_move_cursor

  Description:  moves the cursor with the +Control Pad and moves the four
                rectangles towards the positions of the new cursor.

  Original:     0x02321668
 *---------------------------------------------------------------------------*/
void menu_move_cursor(FWBootWork *bootWork)
{
    FWCursor *menuCursor = &bootWork->touch.cursor;
    int     prevCursor = menuCursor->position;
    BOOL    up = input_key_triggered(PAD_KEY_UP);
    BOOL    down = input_key_triggered(PAD_KEY_DOWN);
    BOOL    left = input_key_triggered(PAD_KEY_LEFT);
    BOOL    right = input_key_triggered(PAD_KEY_RIGHT);
    int     i;

    switch (prevCursor)
    {
    case 4:
        if (down)
        {
            if (menuCursor->column == 3)
            {
                menuCursor->position = 3;
            }
            else
            {
                menuCursor->position = 2;
            }
        }
        else if (left)
        {
            menuCursor->column = 3;
        }
        else if (right)
        {
            menuCursor->column = 2;
        }
        break;
    case 2:
    case 3:
        if (up && bootWork->flags.cardInserted)
        {
            menuCursor->position = 4;
        }
        else if (down)
        {
            if (bootWork->flags.agbInserted)
            {
                menuCursor->position = 1;
            }
            else
            {
                menuCursor->position = 0;
            }
        }
        else if (right && prevCursor == 3)
        {
            menuCursor->position = 2;
            menuCursor->column = 2;
        }
        else if (left && prevCursor == 2)
        {
            menuCursor->position = 3;
            menuCursor->column = 3;
        }
        break;
    case 1:
        if (up)
        {
            if (menuCursor->column == 3)
            {
                menuCursor->position = 3;
            }
            else
            {
                menuCursor->position = 2;
            }
        }
        else if (down)
        {
            menuCursor->position = 0;
        }
        else if (left)
        {
            menuCursor->column = 3;
        }
        else if (right)
        {
            menuCursor->column = 2;
        }
        break;
    case 0:
        if (up)
        {
            if (bootWork->flags.agbInserted)
            {
                menuCursor->position = 1;
            }
            else if (menuCursor->column == 3)
            {
                menuCursor->position = 3;
            }
            else
            {
                menuCursor->position = 2;
            }
        }
        else if (right)
        {
            menuCursor->position = 5;
        }
        else if (left)
        {
            menuCursor->position = 6;
        }
        break;
    case 5:
        if (left)
        {
            menuCursor->position = 0;
        }
        break;
    case 6:
        if (right)
        {
            menuCursor->position = 0;
        }
        break;
    }
    if (prevCursor != menuCursor->position)
    {
        snd_play_se(29);
    }

    for (i = 0; i < 4; i++)
    {
        FWTouchRect *corner = &menuCursor->rect[i];
        const fx32 *target = sCursorPos[menuCursor->position][i];

        corner->x = (corner->x * 8 + target[0] * 2 + FX32_HALF) / 10;
        corner->y = (corner->y * 8 + target[1] * 2 + FX32_HALF) / 10;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_init_cursor

  Description:  initial cursor and rectangles.

  Original:     0x02321830
 *---------------------------------------------------------------------------*/
void menu_init_cursor(FWBootWork *bootWork)
{
    static const int sRectId[4] = { 9, 10, 11, 12 };
    int     i;
    FWCursor *menuCursor = &bootWork->touch.cursor;

    if (fwBootWork.flags.cardInserted)
    {
        menuCursor->position = 4;
    }
    else if (fwBootWork.flags.agbInserted)
    {
        menuCursor->position = 1;
    }
    else
    {
        menuCursor->position = 3;
    }
    menuCursor->column = 3;
    for (i = 0; i < 4; i++)
    {
        FWTouchRect *corner = &menuCursor->rect[i];

        corner->id = sRectId[i];
        corner->x = sCursorPos[menuCursor->position][i][0];
        corner->y = sCursorPos[menuCursor->position][i][1];
    }
}

/*---------------------------------------------------------------------------*
  Name:         logo_anim_start_fade

  Description:  starts the fade out of the start-up logo.

  Original:     0x023218AC
 *---------------------------------------------------------------------------*/
void logo_anim_start_fade(FWAnim *anim)
{
    anim->fadeOn = 1;
    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_OBJ, GX_BLEND_PLANEMASK_BD, 16, 0);
}

/*---------------------------------------------------------------------------*
  Name:         logo_anim_update

  Description:  per-frame update of the start-up logo animation.

  Original:     0x023218D0
 *---------------------------------------------------------------------------*/
void logo_anim_update(FWAnim *anim)
{
    int     i;

    for (i = 0; i < 20; i++)
    {
        logo_anim_interpolate(&anim->elem[i], anim->frame);
    }
    if (anim->frame < 120)
    {
        anim->frame++;
    }
    if (anim->frame == 29)
    {
        startup_play_jingle();
    }
    if (anim->fadeOn)
    {
        anim->fade = anim->fade + 1;
        if (anim->fade <= 15)
        {
            int     alpha = (anim->fade * 16) / 15;

            reg_G2_BLDALPHA = (u16)((16 - alpha) | (alpha << 8));
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         logo_anim_load

  Description:  loads the animation keys from the data at 0x023AE1F8.

  Original:     0x02321938
 *---------------------------------------------------------------------------*/
void logo_anim_load(FWAnim *anim)
{
    u32     offset = 0;
    int     i;

    for (i = 0; i < 20; i++)
    {
        FWAnimElem *elem = &anim->elem[i];
        u32     j;

        elem->count = *(u16 *)(fwAnimData + offset);
        offset += 2;
        for (j = 0; j < elem->count; j++)
        {
            FWAnimKey *key = &elem->key[j];
            u8      keyBytes[8];

            MI_CpuCopy16(fwAnimData + offset, keyBytes, sizeof(keyBytes));
            offset += 8;
            key->frame = keyBytes[0];
            key->ease = (keyBytes[1] << 12) >> 4;
            key->val[0] = *(s16 *)&keyBytes[2] << 12;
            key->val[1] = *(s16 *)&keyBytes[4] << 12;
            key->val[2] = keyBytes[6] << 12;
            key->val[3] = (keyBytes[7] << 12) >> 4;
        }
        elem->cur[0] = 0;
        elem->cur[1] = 0;
        elem->cur[2] = 0;
        elem->cur[3] = 0;
    }
    anim->frame = 0;
    anim->fade = 0;
    anim->fadeOn = 0;
}

/*---------------------------------------------------------------------------*
  Name:         logo_anim_draw

  Description:  draws the 20 animation elements (cells 0..11 as BG-like
                cells, 12..19 as affine OBJ).

  Original:     0x023219E0
 *---------------------------------------------------------------------------*/
void logo_anim_draw(FWAnim *anim, BOOL sparkle)
{
    int     i;

    for (i = 0; i < 20; i++)
    {
        FWAnimElem *elem = &anim->elem[i];
        int     alpha = elem->cur[2] >> FX32_SHIFT;

        if (alpha < 0)
        {
            alpha = 0;
        }
        else if (alpha >= 15)
        {
            alpha = 14;
        }
        if (elem->count && alpha)
        {
            int     x = FX_DivS32(elem->cur[0] + FX32_HALF, FX32_ONE);
            int     y = FX_DivS32(elem->cur[1] + FX32_HALF, FX32_ONE);

            if (i < 12)
            {
                int     cell = sAnimCell[i];

                if (cell == 11)
                {
                    if (sparkle)
                    {
                        logo_obj_draw(x + 14, y + 7, alpha);
                        obj_draw_cell_pltt(obj_get_main_mgr(), &gui_logo_cells, &gui_logo_cell_tbl, cell, x, y, alpha);
                    }
                }
                else
                {
                    obj_draw_cell_pltt(obj_get_main_mgr(), &gui_logo_cells, &gui_logo_cell_tbl, cell, x, y, alpha);
                }
            }
            else
            {
                logo_anim_draw_scaled(sAnimCell[i], x, y, alpha, FX_Inv(elem->cur[3]));
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         logo_anim_interpolate

  Description:  interpolates the current values of an element between the
                keys around frame.

  Note:         not byte-identical to the original (code generation only:
                register allocation: the original keeps prev/next in registers and spills i * 4); same behaviour, checked by emulation with
                tools/match/emucheck.py (tools/match/emucheck_suite.txt).

  Original:     0x02321BA8
 *---------------------------------------------------------------------------*/
void logo_anim_interpolate(FWAnimElem *elem, int frame)
{
    FWAnimKey *prev = NULL;
    FWAnimKey *next = NULL;
    int     i;

    for (i = 0; i < elem->count; i++)
    {
        if (elem->key[i].frame <= frame)
        {
            prev = &elem->key[i];
        }
    }
    for (i = (int)elem->count - 1; i >= 0; i--)
    {
        if (elem->key[i].frame > frame)
        {
            next = &elem->key[i];
        }
    }
    if (!prev)
    {
        for (i = 0; i < 4; i++)
        {
            elem->cur[i] = elem->key[0].val[i];
        }
    }
    else if (!next)
    {
        for (i = 0; i < 4; i++)
        {
            elem->cur[i] = elem->key[elem->count - 1].val[i];
        }
    }
    else
    {
        for (i = 0; i < 4; i++)
        {
            elem->cur[i] = anim_ease(frame, (int)prev->frame, prev->val[i], (i == 2) ? 0 : prev->ease,
                                     (int)next->frame, next->val[i]);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         anim_ease

  Description:  interpolation between two keys.

  Original:     0x02321C64
 *---------------------------------------------------------------------------*/
fx32 anim_ease(int frame, int frame0, fx32 value0, fx32 ease, int frame1, fx32 value1)
{
    fx32    progress = ((frame - frame0) << FX32_SHIFT) / (frame1 - frame0);
    fx32    remaining = FX32_ONE - progress;

    return FX_Mul(remaining, value0) + (FX_Mul(FX_Mul(FX_Mul(remaining, progress + FX32_ONE), ease), value1 - value0) + FX_Mul(progress, value1));
}

/*---------------------------------------------------------------------------*
  Name:         menu_touch_state

  Description:  touch state of a menu rectangle.

  Original:     0x02321CBC
 *---------------------------------------------------------------------------*/
int menu_touch_state(FWTouchObj *touchObj, int id)
{
    return touch_get_state(&touchObj->touch, id);
}

/*---------------------------------------------------------------------------*
  Name:         menu_touch_pressed

  Description:  TRUE when a menu rectangle has just been touched.

  Original:     0x02321CC4
 *---------------------------------------------------------------------------*/
BOOL menu_touch_pressed(FWTouchObj *touchObj, int id)
{
    return touch_just_pressed(&touchObj->touch, id);
}

/*---------------------------------------------------------------------------*
  Name:         menu_touch_clicked

  Description:  TRUE when a menu rectangle has been clicked.

  Original:     0x02321CCC
 *---------------------------------------------------------------------------*/
BOOL menu_touch_clicked(FWTouchObj *touchObj, int id)
{
    return touch_clicked(&touchObj->touch, id);
}

/*---------------------------------------------------------------------------*
  Name:         menu_touch_update

  Description:  updates the touch object, then the side button state.

  Original:     0x02321CD4
 *---------------------------------------------------------------------------*/
void menu_touch_update(FWTouchObj *touchObj)
{
    touch_update(&touchObj->touch, &gui_boot_menu_rects);
    if (bar_button_pushed(0))
    {
        touchObj->barButton = 0;
    }
    else if (bar_button_pushed(1))
    {
        touchObj->barButton = 1;
    }
    else
    {
        touchObj->barButton = -1;
    }
}

/*---------------------------------------------------------------------------*
  Name:         menu_touch_reset

  Description:  resets the menu touch tracking.

  Original:     0x02321D10
 *---------------------------------------------------------------------------*/
void menu_touch_reset(FWTouchObj *touchObj)
{
    touch_reset(&touchObj->touch);
    touchObj->barButton = -1;
}
