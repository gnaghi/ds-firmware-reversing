/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_dialog.c

  Dialog layer of the ARM9 boot on the main engine: pages of labels described
  by a table (FWPage), a banner (icon + two titles) and its fade.

  Original functions: 0x02321D24 .. (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers (see boot_screen.c).
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_dialog.c --asm
 *---------------------------------------------------------------------------*/

#include "boot_dialog.h"
static u16      sBackdrop;              /* 0x02331B4C */
static int      sPlane;                 /* 0x02331B50 */
static int      sFadeInStep;                   /* 0x02331B54 */
static int      sFade;                  /* 0x02331B58 */
static int      sActive;                   /* 0x02331B5C */
static int      sFadeDone;              /* 0x02331B60 */
static int      sFadeOn;                /* 0x02331B64 */
static FWAlarmView  sAlarmView;                 /* 0x02331B68 */
static FWPageState sPage;               /* 0x02331C24 */
static FWLabel  sLabelA[3];             /* 0x02331C30 */
static FWLabel  sLabelB[3];             /* 0x02331CB4 */
static RTCTime  sLastTime;              /* 0x02331D38 */
static FWCalendar sCalendar;            /* 0x02331D44 */
static int      sBatteryBlink;          /* 0x02331D54 */
static int      sColonBlink;            /* 0x02331D58 */
static FWLabel  sLabelTime;             /* 0x02331D5C */
static FWLabel  sLabelDate;             /* 0x02331D88 */
static u8       sLabelName[40];         /* 0x02331DB4: FWLabel, 40 bytes only: its loaded flag
                                           (+0x28) falls on sStatus.rsv0 */
static FWStatus sStatus;                /* 0x02331DDC */
static FWUserList sUserList;            /* 0x02331DE8 */

/*---------------------------------------------------------------------------*
  Name:         top_update_fade_out

  Description:  per-frame update of the dialog layer.

  Original:     0x02321D24
 *---------------------------------------------------------------------------*/
void top_update_fade_out(void)
{
    if (sFadeOn && (!sFadeDone || sFade < 15))
    {
        int     alpha = (++sFade * 16) / 15;

        reg_G2_BLDALPHA = (u16)((16 - alpha) | (alpha << 8));
        if (!sFadeDone && sFade == 15)
        {
            sPlane &= ~(GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
            GX_SetVisiblePlane(sPlane);
            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 16, 0);
            sFade = 0;
            sFadeDone = 1;
        }
    }
    status_bar_draw();
    clock_draw();
    top_calendar_update();
}

/*---------------------------------------------------------------------------*
  Name:         top_start_fade_out

  Description:  starts the fade out of the upper screen.

  Original:     0x02321DD4
 *---------------------------------------------------------------------------*/
void top_start_fade_out(void)
{
    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_OBJ,
                     GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ, 16, 0);
    sFadeOn = 1;
}

/*---------------------------------------------------------------------------*
  Name:         top_init

  Description:  initializes the upper screen: BG, status bar, calendar,
                clock, user list, alarm view.

  Original:     0x02321DFC
 *---------------------------------------------------------------------------*/
void top_init(void)
{
    sActive = 1;
    sFadeInStep = 0;
    top_init_bg();
    status_bar_setup();
    top_calendar_init();
    clock_init_hands();
    user_list_init();
    alarm_view_init(&sAlarmView);
    sPage.active = 0;
}

/*---------------------------------------------------------------------------*
  Name:         top_get_scroll

  Description:  vertical scroll of the upper screen for the current page.

  Original:     0x02321E44
 *---------------------------------------------------------------------------*/
int top_get_scroll(void)
{
    int     labelCount = fwPageTbl[sPage.index].count;

    if (labelCount == 0)
    {
        return 0;
    }
    if (labelCount >= 2)
    {
        return -16;
    }
    {
        int     slide = (sPage.step * 64) / 15 - 48;

        if (slide > 0)
        {
            return -slide;
        }
        return 0;
    }
}

/*---------------------------------------------------------------------------*
  Name:         top_show_banner

  Description:  shows a banner (icon and two titles), or hides it (NULL).

  Original:     0x02321E8C
 *---------------------------------------------------------------------------*/
void top_show_banner(FWGameInfo *banner)
{
    if (banner)
    {
        u16     title1[49];
        u16     title2[97];

        (void)wcsncpy(title1, banner->title1, 48);
        title1[48] = 0;
        (void)wcsncpy(title2, banner->title2, 96);
        title2[96] = 0;
        page_go(17);
        label_set_string(&sLabelA[1], title1);
        label_set_string(&sLabelB[1], title2);
        GX_LoadOBJ(banner->chr, 0x1EE00, sizeof(banner->chr));
        GX_LoadOBJPltt(banner->pltt, 0x140, sizeof(banner->pltt));
        user_list_show(banner);
    }
    else
    {
        user_list_hide();
    }
}

/*---------------------------------------------------------------------------*
  Name:         top_init_bg

  Description:  sets the main engine BG of the dialog layer.

  Original:     0x02321F1C
 *---------------------------------------------------------------------------*/
void top_init_bg(void)
{
    int     color = FW_CONFIG->ncd.owner.favoriteColor;
    u16     (*screen)[32];
    u8     *pltt;
    void   *labelList;
    int     x;
    int     y;

    sPlane = FW_DIALOG_PLANES;
    GX_SetVisiblePlane(FW_DIALOG_PLANES);
    G2_SetBlendBrightness(FW_DIALOG_PLANES, 16);
    G2_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000,
                     GX_BG_CHARBASE_0x10000, GX_BG_EXTPLTT_01);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6800,
                     GX_BG_CHARBASE_0x08000, GX_BG_EXTPLTT_01);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7000,
                         GX_BG_CHARBASE_0x10000);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7800,
                         GX_BG_CHARBASE_0x10000);
    G2_SetBG0Priority(0);
    G2_SetBG1Priority(0);
    G2_SetBG2Priority(3);
    G2_SetBG3Priority(3);
    G2_SetBG0Offset(0, 0);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Offset(0, 0);
    G2_SetBG3Offset(0, 0);

    screen = (u16 (*)[32])G2_GetBG1ScrPtr();
    for (y = 0; y < 24; y++)
    {
        for (x = 0; x < 32; x++)
        {
            screen[y][x] = (u16)((x + y * 32) | 0x3000);
        }
    }
    MI_CpuClear32(G2_GetBG1CharPtr(), 0x8000);
    GX_LoadBG2Char(gui_bg_chr, 0, (u32)(gui_bg_chr_end - gui_bg_chr));
    GX_LoadBGPltt(gui_bg_pltt, 0, (u32)(gui_bg_pltt_end - gui_bg_pltt));
    sBackdrop = 0;
    DC_StoreRange(&sBackdrop, sizeof(sBackdrop));
    GX_LoadBGPltt(&sBackdrop, 0, sizeof(sBackdrop));
    pltt = gui_color_pltt + color * 32;
    GX_LoadBGPltt(pltt, 0x1E0, 32);
    GX_LoadBG2Scr(gui_top_scr, 0, (u32)(gui_top_scr_end - gui_top_scr));
    GX_LoadBG3Scr(gui_bg_scr, 0, (u32)(gui_bg_scr_end - gui_bg_scr));
    obj_reset_mgr(obj_get_main_mgr());
    obj_load_cell_chars(obj_get_main_mgr(), &gui_obj_cells);
    labelList = label_get_main_list();
    label_list_init(labelList, (int)obj_get_main_mgr()->chrOffset);
    GX_LoadOBJPltt(pltt, 0x1E0, 32);
}

/*---------------------------------------------------------------------------*
  Name:         page_go

  Description:  goes to a page: forward when it has at least as many labels
                as the current one, else starts going back.

  Original:     0x023220F0
 *---------------------------------------------------------------------------*/
void page_go(int page)
{
    if (fwPageTbl[page].count >= fwPageTbl[sPage.index].count)
    {
        int     lastLabel = fwPageTbl[page].count - 1;

        label_set_text(&sLabelA[lastLabel], &gui_top_item_texts, fwPageTbl[page].textA);
        label_set_text(&sLabelB[lastLabel], &gui_top_item_texts, fwPageTbl[page].textB);
        sPage.index = page;
        sPage.step = 0;
        sPage.dir = 1;
    }
    else
    {
        sPage.step = 15;
        sPage.dir = -1;
    }
}

/*---------------------------------------------------------------------------*
  Name:         page_refresh_labels

  Description:  sets the labels of the current page.

  Original:     0x02322168
 *---------------------------------------------------------------------------*/
void page_refresh_labels(void)
{
    int     i;

    for (i = 0; i < fwPageTbl[sPage.index].count; i++)
    {
        const FWPage *page = &fwPageTbl[fwPageTbl[sPage.index].item[i]];

        label_set_text(&sLabelA[i], &gui_top_item_texts, page->textA);
        label_set_text(&sLabelB[i], &gui_top_item_texts, page->textB);
    }
}

/*---------------------------------------------------------------------------*
  Name:         page_update

  Description:  per-frame page animation: slides the labels of the current
                page, goes back a page at the end of a backward slide, draws
                the labels.

  Original:     0x023221CC
 *---------------------------------------------------------------------------*/
void page_update(void)
{
    void   *mgr;
    int     i;

    if (!sPage.active)
    {
        return;
    }
    sPage.step = (s16)(sPage.step + sPage.dir);
    if (sPage.dir == 1 && sPage.step == 15)
    {
        sPage.dir = 0;
    }
    if (sPage.dir == -1 && sPage.step == 0)
    {
        int     labelCount;

        sPage.dir = 0;
        labelCount = fwPageTbl[sPage.index].count;
        if (labelCount == 1)
        {
            sPage.index = 0;
        }
        else
        {
            sPage.step = 15;
            sPage.index = fwPageTbl[sPage.index].item[labelCount - 2];
        }
    }

    mgr = obj_get_main_mgr();
    for (i = fwPageTbl[sPage.index].count; i > 0; i--)
    {
        int     label = i - 1;
        int     depth = fwPageTbl[sPage.index].count - i;
        int     top = -depth * 16;
        int     y = (s16)(top + 64 - (sPage.step * 64) / 15);
        int     id;

        if (depth > 0 && y >= top + 16)
        {
            y = top + 16;
        }
        y -= user_list_get_scroll();
        label_draw(&sLabelA[label], 0, (s16)y, 0, 1);
        label_draw(&sLabelB[label], 0, (s16)y, 0, 1);

        id = fwPageTbl[sPage.index].item[label];
        if (id == 17)
        {
            FWRect *pos = rect_table_get(&gui_top_item_rects, 0);
            int     cell;

            switch (dl_signal_level())
            {
            case 0:
                cell = 19;
                break;
            case 1:
                cell = 20;
                break;
            case 2:
                cell = 21;
                break;
            case 3:
                cell = 22;
                break;
            }
            obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_top_item_cell_tbl, cell, 0, y);
            {
                GXOamAttr oam;

                oam.attr01 = (u32)((pos->x.v & 0x1FF) << 16 | (((pos->y.v + y) & 0xFF) | 0x80000000));
                oam.attr2 = 0xA3DC;
                obj_append_oam(obj_get_main_mgr(), &oam, NULL);
            }
        }
        else if ((s16)fwPageTbl[id].item[3] == -1)
        {
            obj_draw_cell(mgr, &gui_obj_cells, &gui_top_item_cell_tbl, id - 1, 0, y);
        }
        else
        {
            obj_draw_cell_pltt(mgr, &gui_obj_cells, &gui_top_item_cell_tbl, id - 1, 0, y, (s16)fwPageTbl[id].item[3]);
        }
        obj_draw_cell(mgr, &gui_obj_cells, &gui_top_item_cell_tbl, 16, 0, y);
    }
}

/*---------------------------------------------------------------------------*
  Name:         page_init

  Description:  starts the page layer: first page, label cells.

  Original:     0x023223E8
 *---------------------------------------------------------------------------*/
void page_init(void)
{
    int     i;

    sPage.active = 1;
    sPage.index = 0;
    sPage.dir = 0;
    sPage.step = 0;
    for (i = 0; i < 3; i++)
    {
        label_add_text(label_get_main_list(), &sLabelA[i], &gui_top_item_texts, 149);
        label_add_text(label_get_main_list(), &sLabelB[i], &gui_top_item_texts, 127);
    }
}

/*---------------------------------------------------------------------------*
  Name:         alarm_view_brightness

  Description:  brightness of the layer for the current state of sAlarmView.

  Original:     0x02322440
 *---------------------------------------------------------------------------*/
int alarm_view_brightness(void)
{
    switch (sAlarmView.state)
    {
    case 0:
        return 0;
    case 1:
        return -sAlarmView.step;
    case 2:
        return sAlarmView.step - 16;
    case 3:
        return 0;
    case 4:
        return -sAlarmView.step;
    case 5:
        return sAlarmView.step - 16;
    }
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         alarm_view_is_shown

  Description:  TRUE while the alarm view replaces the upper screen.

  Original:     0x02322498
 *---------------------------------------------------------------------------*/
BOOL alarm_view_is_shown(void)
{
    switch (sAlarmView.state)
    {
    case 2:
    case 3:
    case 4:
        return TRUE;
    case 0:
    case 1:
    case 5:
        return FALSE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         alarm_view_apply_planes

  Description:  visible planes and brightness for the state of obj.

  Original:     0x023224CC
 *---------------------------------------------------------------------------*/
void alarm_view_apply_planes(FWAlarmView *view)
{
    switch (view->state)
    {
    case 2:
    case 3:
    case 4:
        GX_SetVisiblePlane(GX_PLANEMASK_OBJ);
        break;
    case 0:
    case 1:
    case 5:
        GX_SetVisiblePlane(sPlane);
        break;
    }
    if (sFadeInStep == 16)
    {
        G2_SetBlendBrightness(FW_DIALOG_PLANES, alarm_view_brightness());
    }
}

/*---------------------------------------------------------------------------*
  Name:         alarm_view_update

  Description:  per-frame update of the alarm clock display: state fades,
                time left, current time and alarm time in digits.

  Original:     0x02322548
 *---------------------------------------------------------------------------*/
void alarm_view_update(FWAlarmView *view)
{
    if (view->step < 16)
    {
        if (view->state != 0 && view->state != 3)
        {
            view->step = view->step + 1;
        }
        if (view->step == 16)
        {
            view->step = 0;
            view->state++;
            if (view->state == 6)
            {
                view->state = 0;
            }
        }
    }
    if (alarm_view_is_shown())
    {
        NVRAMConfigAlarm *alarm = &FW_CONFIG->ncd.alarm;
        RTCTime now;
        u16     text[10];
        int     hour10, hour1, min10, min1;
        int     ahour10, ahour1, amin10, amin1;
        int     i;

        alarm_format_countdown(text, view->mode);
        label_set_string(&view->labelTime, text);
        if (view->mode == 0)
        {
            label_set_string(&view->labelMode, msg_get(156));
        }
        else
        {
            label_set_string(&view->labelMode, msg_get(157));
        }
        rtc_get_time(&now);
        hour10 = (int)(now.hour / 10);
        hour1 = (int)(now.hour % 10);
        min10 = (int)(now.minute / 10);
        min1 = (int)(now.minute % 10);
        ahour10 = alarm->hour / 10;
        ahour1 = alarm->hour % 10;
        amin10 = alarm->minute / 10;
        amin1 = alarm->minute % 10;
        for (i = 0; i < 2; i++)
        {
            label_draw(&view->label[i], 0, 0, 0, 1);
        }
        label_draw(&view->labelMode, 0, 0, 0, 1);
        label_draw(&view->labelTime, 0, 0, 0, 1);
        obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_alarm_digit_cell_tbl, fwDigitCell[hour10], 62, 32);
        obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_alarm_digit_cell_tbl, fwDigitCell[hour1], 93, 32);
        obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_alarm_digit_cell_tbl, 0, 116, 32);
        obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_alarm_digit_cell_tbl, fwDigitCell[min10], 139, 32);
        obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_alarm_digit_cell_tbl, fwDigitCell[min1], 170, 32);
        obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_alarm_digit_cell_tbl, fwDigitCell[ahour10], 62, 110);
        obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_alarm_digit_cell_tbl, fwDigitCell[ahour1], 93, 110);
        obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_alarm_digit_cell_tbl, 0, 116, 110);
        obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_alarm_digit_cell_tbl, fwDigitCell[amin10], 139, 110);
        obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_alarm_digit_cell_tbl, fwDigitCell[amin1], 170, 110);
    }
}

/*---------------------------------------------------------------------------*
  Name:         alarm_format_countdown

  Description:  writes "h:m:s", the time left until the alarm (mode 0) or the
                time since the alarm (mode 1).

  Original:     0x0232279C
 *---------------------------------------------------------------------------*/
void alarm_format_countdown(u16 *buf, int mode)
{
    NVRAMConfigAlarm *alarm = &FW_CONFIG->ncd.alarm;
    RTCTime time;
    u32     nowSeconds;
    u32     alarmSeconds;
    u32     seconds;
    u32     hours;
    u32     minutes;

    rtc_get_time(&time);
    nowSeconds = (time.hour * 60 + time.minute) * 60 + time.second;
    alarmSeconds = (u32)((alarm->hour * 60 + alarm->minute) * 60);
    if (mode == 0)
    {
        if (nowSeconds <= alarmSeconds)
        {
            seconds = alarmSeconds - nowSeconds;
        }
        else
        {
            seconds = 86400 - (nowSeconds - alarmSeconds);
        }
    }
    else
    {
        if (alarmSeconds <= nowSeconds)
        {
            seconds = nowSeconds - alarmSeconds;
        }
        else
        {
            seconds = 86400 - (alarmSeconds - nowSeconds);
        }
    }
    hours = seconds / 3600;
    seconds -= hours * 3600;
    minutes = seconds / 60;
    seconds -= minutes * 60;
    buf = str_put_two_digits(buf, hours);
    *buf++ = ':';
    buf = str_put_two_digits(buf, minutes);
    *buf++ = ':';
    (void)str_put_two_digits(buf, seconds);
}

/*---------------------------------------------------------------------------*
  Name:         alarm_view_init

  Description:  initializes the alarm clock display.

  Original:     0x02322840
 *---------------------------------------------------------------------------*/
void alarm_view_init(FWAlarmView *view)
{
    void   *labelList = label_get_main_list();

    view->state = 0;
    view->mode = 0;
    label_add_text(labelList, &view->label[0], &gui_alarm_view_texts, 158);
    label_set_text(&view->label[0], &gui_alarm_view_texts, 154);
    label_add_text(labelList, &view->label[1], &gui_alarm_view_texts, 158);
    label_set_text(&view->label[1], &gui_alarm_view_texts, 159);
    label_add_text(labelList, &view->labelMode, &gui_alarm_view_texts, 158);
    label_add_text(labelList, &view->labelTime, &gui_alarm_view_texts, 158);
    label_set_text(&view->labelTime, &gui_alarm_view_texts, 155);
}

/*---------------------------------------------------------------------------*
  Name:         alarm_view_set_mode

  Description:  sets the countdown mode of the alarm view.

  Original:     0x023228B8
 *---------------------------------------------------------------------------*/
void alarm_view_set_mode(int mode)
{
    sAlarmView.mode = mode;
}

/*---------------------------------------------------------------------------*
  Name:         top_vblank

  Description:  VBlank part of the dialog layer: BG scroll and planes.

  Original:     0x023228C4
 *---------------------------------------------------------------------------*/
void top_vblank(void)
{
    if (sActive)
    {
        G2_SetBG1Offset(0, -top_get_scroll());
        G2_SetBG2Offset(0, -top_get_scroll());
        G2_SetBG3Offset(0, -top_get_scroll());
        alarm_view_apply_planes(&sAlarmView);
    }
}

/*---------------------------------------------------------------------------*
  Name:         top_redraw_texts

  Description:  redraws the calendar and the page labels (language change).

  Original:     0x02322924
 *---------------------------------------------------------------------------*/
void top_redraw_texts(void)
{
    if (sActive)
    {
        top_calendar_redraw();
        page_refresh_labels();
    }
}

/*---------------------------------------------------------------------------*
  Name:         top_update

  Description:  per-frame update while the dialog layer is shown: fade in,
                alarm clock display, pages.

  Original:     0x02322944
 *---------------------------------------------------------------------------*/
void top_update(void)
{
    if (sActive)
    {
        if (sFadeInStep < 16)
        {
            int     brightness = (++sFadeInStep * 16) / 16;

            G2_SetBlendBrightness(FW_DIALOG_PLANES, 16 - brightness);
            if (sFadeInStep == 16)
            {
                reg_G2_BLDCNT = 0;
                status_bar_start();
            }
        }
        alarm_view_update(&sAlarmView);
        if (!alarm_view_is_shown())
        {
            status_bar_draw();
            user_list_update();
            page_update();
            top_calendar_update();
            clock_draw();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         page_get_current

  Description:  current page.

  Original:     0x023229BC
 *---------------------------------------------------------------------------*/
int page_get_current(void)
{
    return sPage.index;
}

/*---------------------------------------------------------------------------*
  Name:         page_set

  Description:  goes to a page.

  Original:     0x023229C8
 *---------------------------------------------------------------------------*/
void page_set(int page)
{
    page_go(page);
}

/*---------------------------------------------------------------------------*
  Name:         alarm_view_show

  Description:  starts (TRUE) or stops the alarm clock display.

  Original:     0x023229D0
 *---------------------------------------------------------------------------*/
void alarm_view_show(BOOL on)
{
    sAlarmView.state = on ? 1 : 4;
    if (on)
    {
        sAlarmView.mode = 0;
        label_set_text(&sAlarmView.label[0], &gui_alarm_view_texts, 154);
        label_set_text(&sAlarmView.label[1], &gui_alarm_view_texts, 159);
    }
}

/*---------------------------------------------------------------------------*
  Name:         top_start_pages

  Description:  starts the page layer of the upper screen.

  Original:     0x02322A14
 *---------------------------------------------------------------------------*/
void top_start_pages(void)
{
    page_init();
}

/*---------------------------------------------------------------------------*
  Name:         top_start

  Description:  loads the OBJ palette and initializes the upper screen.

  Original:     0x02322A1C
 *---------------------------------------------------------------------------*/
void top_start(void)
{
    GX_LoadOBJPltt(gui_obj_pltt_menu, 0, (u32)(gui_obj_pltt_menu_end - gui_obj_pltt_menu));
    top_init();
}

/*---------------------------------------------------------------------------*
  Name:         clock_draw

  Description:  analog clock: ticking sounds, dial, second/minute/hour hands
                and the alarm hand (affine OBJ rotated by the clock tables).

  Original:     0x02322A40
 *---------------------------------------------------------------------------*/
void clock_draw(void)
{
    GXOamAttr oam;
    MtxFx22 rot;
    MtxFx22 scale;
    MtxFx22 mtx;
    RTCTime now;
    int     hourPos;
    NVRAMConfigAlarm *alarm = &FW_CONFIG->ncd.alarm;

    rtc_get_time(&now);
    if (now.minute == 0 && sLastTime.minute != 0)
    {
        snd_play_se(43);
    }
    else if (now.second == 0 && sLastTime.second != 0)
    {
        snd_play_se(41);
    }
    else if (now.second != sLastTime.second)
    {
        snd_play_se(42);
    }
    sLastTime = now;
    hourPos = (int)(now.minute / 12 + (now.hour % 12) * 5);

    obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_top_cell_tbl, 13, 0, top_get_scroll());

    MTX_Scale22(&scale, FX_Inv(FX32_ONE), FX_Inv(FX32_CONST(9)));
    MTX_Rot22(&rot, fwClockSin[now.second], fwClockCos[now.second]);
    MTX_Concat22(&scale, &rot, &mtx);
    oam.attr01 = (u32)(((top_get_scroll() + 32) & 0xFF) | 0xC0000300);
    oam.attr2 = 0xF3F0;
    obj_append_oam(obj_get_main_mgr(), &oam, &mtx);

    MTX_Scale22(&scale, FX_Inv(FX32_ONE), FX_Inv(FX32_CONST(8)));
    MTX_Rot22(&rot, fwClockSin[now.minute], fwClockCos[now.minute]);
    MTX_Concat22(&scale, &rot, &mtx);
    oam.attr01 = (u32)(((top_get_scroll() + 32) & 0xFF) | 0xC0000300);
    oam.attr2 = 0x23F0;
    obj_append_oam(obj_get_main_mgr(), &oam, &mtx);

    MTX_Scale22(&scale, FX_Inv(FX32_ONE), FX_Inv(FX32_CONST(6)));
    MTX_Rot22(&rot, fwClockSin[hourPos], fwClockCos[hourPos]);
    MTX_Concat22(&scale, &rot, &mtx);
    oam.attr01 = (u32)(((top_get_scroll() + 32) & 0xFF) | 0xC0000300);
    oam.attr2 = 0x23F0;
    obj_append_oam(obj_get_main_mgr(), &oam, &mtx);

    hourPos = alarm->minute / 12 + (alarm->hour % 12) * 5;
    MTX_Scale22(&scale, FX_Inv(FX32_ONE), FX_Inv(FX32_CONST(4)));
    MTX_Rot22(&rot, fwClockSin[hourPos], fwClockCos[hourPos]);
    MTX_Concat22(&scale, &rot, &mtx);
    oam.attr01 = (u32)(((top_get_scroll() + 32) & 0xFF) | 0xC0000300);
    oam.attr2 = 0x53E0;
    obj_append_oam(obj_get_main_mgr(), &oam, &mtx);
}

/*---------------------------------------------------------------------------*
  Name:         clock_init_hands

  Description:  draws the clock hands into OBJ characters.

  Original:     0x02322C78
 *---------------------------------------------------------------------------*/
void clock_init_hands(void)
{
    FWCanvas canvas;

    canvas_init(&canvas, (u8 *)G2_GetOBJCharPtr() + 0x1F000, 64, 64, 0, 0);
    canvas_draw_line(&canvas, 31, 32, 31, 28, 7);
    canvas_draw_line(&canvas, 32, 32, 32, 28, 7);
    canvas_init(&canvas, (u8 *)G2_GetOBJCharPtr() + 0x1F800, 64, 64, 0, 0);
    canvas_draw_line(&canvas, 31, 32, 31, 28, 8);
    canvas_draw_line(&canvas, 32, 32, 32, 28, 8);
    rtc_get_time(&sLastTime);
}

/*---------------------------------------------------------------------------*
  Name:         calendar_update

  Description:  calendar: rebuilds it when the date changed, then draws it.

  Original:     0x02322D14
 *---------------------------------------------------------------------------*/
void calendar_update(FWCalendar *cal)
{
    RTCDate date;
    void   *mgr;

    rtc_get_date(&date);
    if (date.day != cal->day || date.month != cal->month || date.year != cal->year)
    {
        calendar_build(cal);
    }
    mgr = obj_get_main_mgr();
    obj_draw_cell_prio(mgr, &gui_obj_cells, &gui_top_cell_tbl, 0, cal->x, cal->y + top_get_scroll(), 1);
}

/*---------------------------------------------------------------------------*
  Name:         calendar_set_header_rows

  Description:  copies the 4x16 block of the calendar header (two variants)
                into the BG2 screen.

  Original:     0x02322D74
 *---------------------------------------------------------------------------*/
void calendar_set_header_rows(BOOL first)
{
    int     x;
    int     y;
    u16     (*screen)[32] = (u16 (*)[32])G2_GetBG2ScrPtr();
    int     row = first ? 15 : 17;

    for (y = 0; y < 4; y++)
    {
        for (x = 0; x < 16; x++)
        {
            screen[y + 17][x + 15] = ((u16 (*)[32])gui_top_scr)[row + y][x + 15];
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         calendar_needs_six_rows

  Description:  TRUE when the month needs six calendar rows.

  Original:     0x02322DC4
 *---------------------------------------------------------------------------*/
BOOL calendar_needs_six_rows(int year, int month, int firstDay)
{
    int     firstWeekday = date_day_of_week(year + 2000, month, 1);
    int     dayCount = date_days_in_month(year, month, 0);

    int     offset = (firstWeekday + 7 - firstDay) % 7;

    return offset + dayCount > 35;
}

/*---------------------------------------------------------------------------*
  Name:         top_calendar_update

  Description:  updates the calendar of the upper screen.

  Original:     0x02323088
 *---------------------------------------------------------------------------*/
void top_calendar_update(void)
{
    calendar_update(&sCalendar);
}

/*---------------------------------------------------------------------------*
  Name:         top_calendar_redraw

  Description:  rebuilds the calendar of the upper screen.

  Original:     0x02323098
 *---------------------------------------------------------------------------*/
void top_calendar_redraw(void)
{
    calendar_build(&sCalendar);
}

/*---------------------------------------------------------------------------*
  Name:         top_calendar_init

  Description:  builds the calendar of the upper screen.

  Original:     0x023230A8
 *---------------------------------------------------------------------------*/
void top_calendar_init(void)
{
    calendar_build(&sCalendar);
}

/*---------------------------------------------------------------------------*
  Name:         status_bar_update

  Description:  status bar of the upper screen: slides in, time (blinking
                colon), date, owner name, battery (blinks when low), GBA
                screen and auto-boot icons.

  Original:     0x023230B8
 *---------------------------------------------------------------------------*/
void status_bar_update(void)
{
    void   *mgr;
    int     y;

    if (!sStatus.on)
    {
        return;
    }
    if (sStatus.slide < 10)
    {
        sStatus.slide++;
    }
    y = (sStatus.slide * 16) / 10 - 16;
    {
        PMBattery battery;
        u16     str[10];

        time_format_now(str);
        if (++sColonBlink < 30)
        {
            str[2] = 127;
        }
        else if (sColonBlink == 60)
        {
            sColonBlink = 0;
        }
        label_set_string(&sLabelTime, str);
        date_format_today_short(str);
        label_set_string(&sLabelDate, str);

        mgr = obj_get_main_mgr();
        label_draw(&sLabelTime, 0, y, 0, 1);
        label_draw(&sLabelDate, 0, y, 0, 1);
        label_draw((FWLabel *)sLabelName, 0, y, 0, 1);
        obj_draw_cell(mgr, &gui_obj_cells, &gui_top_cell_tbl, 6, 0, y);
        obj_draw_cell(mgr, &gui_obj_cells, &gui_top_cell_tbl, 7, 0, y);
        obj_draw_cell(mgr, &gui_obj_cells, &gui_top_cell_tbl, 8, 0, y);
        obj_draw_cell(mgr, &gui_obj_cells, &gui_top_cell_tbl, 9, 0, y);
        obj_draw_cell(mgr, &gui_obj_cells, &gui_top_cell_tbl, 10, 0, y);
        if (boot_info_get()->frameCount % 20 == 1)
        {
            if (PM_GetBattery(&battery) == PM_RESULT_SUCCESS)
            {
                if (battery == PM_BATTERY_HIGH)
                {
                    fwBatteryHigh = TRUE;
                }
                else
                {
                    fwBatteryHigh = FALSE;
                }
            }
            else
            {
                fwBatteryHigh = TRUE;
            }
        }
    }
    if (++sBatteryBlink == 60)
    {
        sBatteryBlink = 0;
    }
    if (fwBatteryHigh || sBatteryBlink < 30)
    {
        obj_draw_cell(mgr, &gui_obj_cells, &gui_top_cell_tbl, fwBatteryHigh ? 11 : 5, 0, y);
    }
    obj_draw_cell(mgr, &gui_obj_cells, &gui_top_cell_tbl, FW_CONFIG_OPTION.agbLcd ? 12 : 2, 0, y);
    obj_draw_cell(mgr, &gui_obj_cells, &gui_top_cell_tbl, FW_CONFIG_OPTION.autoBoot ? 3 : 4, 0, y);
    obj_draw_cell_pltt(mgr, &gui_obj_cells, &gui_top_cell_tbl, 1, 0, y, 15);
}

/*---------------------------------------------------------------------------*
  Name:         status_bar_init

  Description:  initializes the status bar.

  Original:     0x023232A4
 *---------------------------------------------------------------------------*/
void status_bar_init(void)
{
    label_add_text(label_get_main_list(), (FWLabel *)sLabelName, &gui_top_texts, 129);
    label_add_text(label_get_main_list(), &sLabelTime, &gui_top_texts, 108);
    label_add_text(label_get_main_list(), &sLabelDate, &gui_top_texts, 109);
    sStatus.slide = 0;
    sStatus.on = 0;
    status_bar_set_name();
}

/*---------------------------------------------------------------------------*
  Name:         status_bar_draw

  Description:  updates and draws the status bar.

  Original:     0x023232F8
 *---------------------------------------------------------------------------*/
void status_bar_draw(void)
{
    status_bar_update();
}

/*---------------------------------------------------------------------------*
  Name:         status_bar_set_name

  Description:  sets the owner name label.

  Original:     0x02323300
 *---------------------------------------------------------------------------*/
void status_bar_set_name(void)
{
    label_set_string((FWLabel *)sLabelName, settings_get_nickname());
}

/*---------------------------------------------------------------------------*
  Name:         status_bar_start

  Description:  starts sliding the status bar in.

  Original:     0x0232331C
 *---------------------------------------------------------------------------*/
void status_bar_start(void)
{
    sStatus.on = 1;
}

/*---------------------------------------------------------------------------*
  Name:         status_bar_setup

  Description:  initializes the status bar.

  Original:     0x02323328
 *---------------------------------------------------------------------------*/
void status_bar_setup(void)
{
    status_bar_init();
}

/*---------------------------------------------------------------------------*
  Name:         user_list_raw_scroll

  Description:  scroll of the user list (may be negative).

  Original:     0x02323330
 *---------------------------------------------------------------------------*/
int user_list_raw_scroll(void)
{
    int     pos = sUserList.pos - 15;

    return (pos * (user_list_row_count() * 12)) / (sUserList.max - 15);
}

/*---------------------------------------------------------------------------*
  Name:         user_list_row_count

  Description:  number of rows of the user list (at least 1).

  Original:     0x0232335C
 *---------------------------------------------------------------------------*/
int user_list_row_count(void)
{
    int     rows = (sUserList.count + 1) / 3;

    if (rows == 0)
    {
        rows = 1;
    }
    return rows;
}

/*---------------------------------------------------------------------------*
  Name:         user_list_set_entry

  Description:  sets entry idx of the list (name and favorite color) from a
                user record.

  Original:     0x0232337C
 *---------------------------------------------------------------------------*/
void user_list_set_entry(int entry, const FWUserRecord *user)
{
    if (entry < 15)
    {
        u16     name[14];

        (void)wcsncpy(name, user->name, user->nameLength);
        name[user->nameLength] = 0;
        label_set_string_color(&sUserList.item[entry], name, entry + 1);
        {
            int     colorIndex = text_table_get_item(&gui_top_item_texts, 3)->color;

            GX_LoadOBJPltt(gui_color_pltt + user->color * 32 + colorIndex * 2, (u32)((entry + 1) * 2 + 0x1C0), 2);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         user_list_update

  Description:  per-frame update of the user list: slides in/out, draws the
                names in three columns.

  Original:     0x023233EC
 *---------------------------------------------------------------------------*/
void user_list_update(void)
{
    int     i;
    int     zero = 0;

    (void)user_list_row_count();
    switch (sUserList.state)
    {
    case 0:
        return;
    case 1:
        if (sUserList.pos < sUserList.max)
        {
            sUserList.pos = (s16)(sUserList.pos + 1);
        }
        if (page_get_current() != 17)
        {
            page_set(17);
        }
        if (sUserList.pos == sUserList.max)
        {
            sUserList.state = 2;
        }
        break;
    case 2:
        break;
    case 3:
        if (sUserList.pos > 0)
        {
            sUserList.pos = (s16)(sUserList.pos - 1);
            if (sUserList.pos == 15)
            {
                page_set(15);
            }
        }
        if (sUserList.pos == 0)
        {
            sUserList.state = 0;
        }
        break;
    }
    for (i = 0; i < sUserList.count - 1; i++)
    {
        int     column[3] = { 0, 84, 169 };
        u32     scroll = user_list_get_scroll();
        int     rowY = (i / 3) * 12;

        label_draw(&sUserList.item[i], column[i % 3], (int)(rowY + (12 - scroll)), zero, zero);
    }
    obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_top_item_cell_tbl, 17, 0, 12 - user_list_get_scroll());
}

/*---------------------------------------------------------------------------*
  Name:         user_list_hide

  Description:  slides the user list out.

  Original:     0x02323504
 *---------------------------------------------------------------------------*/
void user_list_hide(void)
{
    sUserList.state = 3;
}

/*---------------------------------------------------------------------------*
  Name:         user_list_show

  Description:  shows the users of a group (bit i + 1 of the mask selects
                record i).

  Original:     0x02323510
 *---------------------------------------------------------------------------*/
void user_list_show(FWGameInfo *group)
{
    int     i;
    int     entryCount;

    sUserList.data = group;
    sUserList.state = 1;
    for (i = 0, entryCount = 0; i < 15; i++)
    {
        if (group->mask & (2 << i))
        {
            user_list_set_entry(entryCount, &group->user[i]);
            entryCount++;
        }
    }
    sUserList.count = group->count;
    sUserList.pos = 0;
    sUserList.max = (s16)(user_list_row_count() * 3 + 15);
}

/*---------------------------------------------------------------------------*
  Name:         user_list_get_scroll

  Description:  scroll of the user list (0 at least).

  Original:     0x02323584
 *---------------------------------------------------------------------------*/
int user_list_get_scroll(void)
{
    if (user_list_raw_scroll() < 0)
    {
        return 0;
    }
    return user_list_raw_scroll();
}

/*---------------------------------------------------------------------------*
  Name:         user_list_init

  Description:  initializes the user list.

  Original:     0x023235A0
 *---------------------------------------------------------------------------*/
void user_list_init(void)
{
    int     i;

    MI_CpuClear8(&sUserList, sizeof(sUserList));
    for (i = 0; i < 15; i++)
    {
        label_add_item(label_get_main_list(), &sUserList.item[i], &gui_top_item_texts, 3);
    }
    sUserList.state = 0;
    sUserList.max = 30;
}
