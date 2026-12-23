/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_dslite.c

  Guide of the settings mode on the main screen (first boot / settings
  lost): the picture of main BG3, the steps already done (gauges filling
  up, with the value set: language, user name, date, time) and a pointer
  with two help texts moving to the current step.

  Original functions: 0x023602F8 .. 0x02360B93 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_dslite.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

/* step of the guide shown on the main screen (0x02373548, 5 entries) */
typedef struct GuideItem
{
    u8          active;                 /* +0x00 */
    u8          progress;               /* +0x01: gauge, 4 dots per frame */
    u8          count;                  /* +0x02: gauge length in 16-dot parts */
    u8          pad3;
    FWLabel     label;                  /* +0x04: value of the step */
}
GuideItem;

/* position of the pointer at each step (0x02373518, from step 4) */
typedef struct GuideStep
{
    s8          y;                      /* +0x00 */
    u8          x;                      /* +0x01 */
    s8          cell;                   /* +0x02 */
    u8          pltt;                   /* +0x03 */
    u16         textA;                  /* +0x04 */
    u16         textB;                  /* +0x06 */
}
GuideStep;

typedef struct GuideState
{
    int         state;                  /* +0x00: 1 fade in, 2 shown, 3 fade out */
    int         step;                   /* +0x04: 1-3 intro pages, 4-9 settings */
    int         next;                   /* +0x08 */
    int         counter;                /* +0x0C */
}
GuideState;

typedef struct GuidePointer
{
    FWLabel     labelA;                 /* +0x00 */
    FWLabel     labelB;                 /* +0x2C */
    int         cell;                   /* +0x58 */
    int         pltt;                   /* +0x5C */
    int         x;                      /* +0x60 */
    int         y;                      /* +0x64 */
    int         targetX;                /* +0x68 */
    int         targetY;                /* +0x6C */
}
GuidePointer;


extern const GuideStep gui_guide_steps[6]; /* 0x02373518 */
extern GuideItem gui_guide_items[5];    /* 0x02373548 (data) */

/* GUI data (Part 5) */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern u8 gui_bg_pltt[];                /* 0x023BBB20: BG palettes */
extern u8 gui_chat_bg_pltt[];           /* 0x023BBD20 */
extern u8 gui_obj_pltt_menu[];          /* 0x023BC520 */
extern u8 gui_obj_pltt_menu_end[];
extern u8 gui_bg_chr[];                 /* 0x023AE3A0 */
extern u8 gui_bg_chr_end[];
extern u8 gui_bg_scr[];                 /* 0x023B6B20 */
extern u8 gui_bg_scr_end[];
extern FWCellTbl gui_guide_cell_tbl;    /* 0x023A4F6C */
extern FWCellTbl gui_top_item_cell_tbl; /* 0x023A4FCC */
extern FWTextTable gui_guide_page2_texts; /* 0x023A59F4 */
extern FWTextTable gui_guide_step_texts; /* 0x023A5BA4 */
extern FWTextTable gui_guide_page1_texts; /* 0x023A5C30 */
extern FWTextTable gui_top_item_texts;  /* 0x023A5ED4 */

u16             guide_fade_out_coef(int counter, int count);
u16             guide_fade_in_coef(int counter, int count);
const GuideStep *guide_current_step(void);
BOOL            guide_gauge_full(GuideItem *item);
void            guide_gauge_start(GuideItem *item);
void            guide_fill_gauges(void);
void            guide_draw_gauges(void);
void            guide_update_steps(void);
void            guide_page_fade_out(void);
void            guide_draw_page(void);
void            guide_page_fade_in(void);
void            guide_go_to_step(int step);
void            guide_update(void);
void            guide_complete_step(int step);
void            guide_start(int mode);

static u16      sBackdrop;              /* 0x02375B04 */
static int      sActive;                    /* 0x02375B08 */
static GuideState sState;              /* 0x02375B0C */
static GuidePointer sPointer;          /* 0x02375B1C */
static FWLabel  sPage2[6];              /* 0x02375B8C */
static FWLabel  sPage1[6];              /* 0x02375C94 */

/*---------------------------------------------------------------------------*
  Name:         guide_fade_out_coef, guide_fade_in_coef

  Description:  blending coefficients of a fade.

  Original:     0x023602F8, 0x02360310
 *---------------------------------------------------------------------------*/
u16 guide_fade_out_coef(int counter, int count)
{
    return (u16)((count - counter) * 16 / count);
}

u16 guide_fade_in_coef(int counter, int count)
{
    return (u16)(counter * 16 / count);
}

/*---------------------------------------------------------------------------*
  Name:         guide_current_step

  Description:  pointer position and texts of the current step of the setup
                guide.

  Original:     0x02360324
 *---------------------------------------------------------------------------*/
const GuideStep *guide_current_step(void)
{
    return &gui_guide_steps[sState.step - 4];
}

/*---------------------------------------------------------------------------*
  Name:         guide_gauge_full

  Description:  TRUE when the gauge of the item is full.

  Original:     0x0236033C
 *---------------------------------------------------------------------------*/
BOOL guide_gauge_full(GuideItem *item)
{
    if (item->progress >= item->count * 16)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         guide_gauge_start

  Description:  starts the gauge of the item.

  Original:     0x02360350
 *---------------------------------------------------------------------------*/
void guide_gauge_start(GuideItem *item)
{
    if (item->progress == 0)
    {
        item->active = 1;
    }
}

/*---------------------------------------------------------------------------*
  Name:         guide_fill_gauges

  Description:  fills the gauges; a full gauge shows the value set.

  Original:     0x0236035C
 *---------------------------------------------------------------------------*/
void guide_fill_gauges(void)
{
    u16     str[10];
    int     i;

    for (i = 0; i < sizeof(gui_guide_items) / sizeof(gui_guide_items[0]); i++)
    {
        GuideItem *item = &gui_guide_items[i];
        int     itemOffset = i * (int)sizeof(GuideItem);

        if (item->active && !guide_gauge_full(item))
        {
            item->progress += 4;
        }
        if (guide_gauge_full((GuideItem *)((u8 *)gui_guide_items + itemOffset)))
        {
            switch (i + 4)
            {
            case 4:
                label_set_string(&item->label, settings_get_nickname());
                break;
            case 6:
                date_format_today_long(str);
                label_set_string(&item->label, str);
                break;
            case 7:
                time_format_now(str);
                label_set_string(&item->label, str);
                break;
            case 8:
                date_format_birthday(str);
                label_set_string(&item->label, str);
                break;
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         guide_draw_gauges

  Description:  draws the gauges and the values set.

  Original:     0x023603FC
 *---------------------------------------------------------------------------*/
void guide_draw_gauges(void)
{
    int     i;
    int     j;

    for (i = 0; i < sizeof(gui_guide_items) / sizeof(gui_guide_items[0]); i++)
    {
        GuideItem *item;
        int     itemOffset;

        j = 0;
        item = &gui_guide_items[i];
        itemOffset = i * (int)sizeof(GuideItem);
        for (; j < item->count; j++)
        {
            int     end = (j + 1) * 16;
            int     progress = item->progress;

            if (progress > end)
            {
                (void)obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 9, i * 48, -end);
            }
            else
            {
                (void)obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 9, i * 48,
                                       -(progress & ~2));
            }
        }
        if (guide_gauge_full((GuideItem *)((u8 *)gui_guide_items + itemOffset)) || sState.step == 9)
        {
            label_draw(&item->label, 0, 0, 0, 0);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         guide_update_steps

  Description:  settings steps: moves the pointer, draws the guide.

  Original:     0x023604A4
 *---------------------------------------------------------------------------*/
void guide_update_steps(void)
{
    G2_BlendNone();
    guide_fill_gauges();
    if (sPointer.x > sPointer.targetX)
    {
        sPointer.x -= 4;
        if (sPointer.x == sPointer.targetX)
        {
            sPointer.cell = guide_current_step()->cell;
            sPointer.pltt = guide_current_step()->pltt;
            label_set_string(&sPointer.labelA, msg_get(guide_current_step()->textA));
            label_set_string(&sPointer.labelB, msg_get(guide_current_step()->textB));
        }
    }
    else if (sPointer.x < sPointer.targetX)
    {
        sPointer.x += 4;
        if (sPointer.x == sPointer.targetX)
        {
            sPointer.cell = guide_current_step()->cell;
            sPointer.pltt = guide_current_step()->pltt;
            label_set_string(&sPointer.labelA, msg_get(guide_current_step()->textA));
            label_set_string(&sPointer.labelB, msg_get(guide_current_step()->textB));
        }
    }
    if (sPointer.y > sPointer.targetY)
    {
        sPointer.y -= 4;
    }
    else if (sPointer.y < sPointer.targetY)
    {
        sPointer.y += 4;
    }
    label_draw(&sPointer.labelA, 0, -sPointer.y, 0, 0);
    label_draw(&sPointer.labelB, 0, -sPointer.y, 0, 0);
    (void)obj_draw_cell_origin_pltt(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 0, sPointer.x <= 32 ? 2 : 4);
    (void)obj_draw_cell_origin_pltt(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 1, sPointer.x <= 80 ? 2 : 4);
    (void)obj_draw_cell_origin_pltt(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 2, sPointer.x <= 128 ? 2 : 4);
    (void)obj_draw_cell_origin_pltt(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 3, sPointer.x <= 176 ? 2 : 4);
    (void)obj_draw_cell_origin_pltt(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 4, sState.step != 9 ? 2 : 4);
    if (sPointer.x <= 32)
    {
        (void)obj_draw_cell_origin(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 5);
    }
    if (sPointer.x <= 80)
    {
        (void)obj_draw_cell_origin(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 6);
    }
    if (sPointer.x <= 128)
    {
        (void)obj_draw_cell_origin(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 7);
    }
    if (sPointer.x <= 176)
    {
        (void)obj_draw_cell_origin(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 8);
    }
    (void)obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 10, sPointer.x, -sPointer.y);
    (void)obj_draw_cell_pltt(obj_get_main_mgr(), &gui_obj_cells, &gui_top_item_cell_tbl, sPointer.cell, 0, -sPointer.y,
                       sPointer.pltt);
    (void)obj_draw_cell(obj_get_main_mgr(), &gui_obj_cells, &gui_top_item_cell_tbl, 16, 0, -sPointer.y);
    guide_draw_gauges();
}

/*---------------------------------------------------------------------------*
  Name:         guide_page_fade_out

  Description:  intro pages: fade out of a page (to the settings steps
                after page 3).

  Original:     0x023606E8
 *---------------------------------------------------------------------------*/
void guide_page_fade_out(void)
{
    sState.counter++;
    if (sState.step == 3)
    {
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_OBJ, GX_BLEND_PLANEMASK_BG3, guide_fade_in_coef(sState.counter, 8),
                         guide_fade_out_coef(sState.counter, 8));
        (void)obj_draw_cell_origin(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 0);
        (void)obj_draw_cell_origin(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 1);
        (void)obj_draw_cell_origin(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 2);
        (void)obj_draw_cell_origin(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 3);
        (void)obj_draw_cell_origin(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 4);
        (void)obj_draw_cell_origin(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 5);
        (void)obj_draw_cell_origin(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 6);
        (void)obj_draw_cell_origin(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 7);
        (void)obj_draw_cell_origin(obj_get_main_mgr(), &gui_obj_cells, &gui_guide_cell_tbl, 8);
    }
    else
    {
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_OBJ, GX_BLEND_PLANEMASK_BG3, guide_fade_out_coef(sState.counter, 8),
                         guide_fade_in_coef(sState.counter, 8));
    }
    guide_draw_page();
    if (sState.counter >= 8)
    {
        if (sState.step == 3)
        {
            label_set_string(&sPointer.labelA, msg_get(139));
            label_set_string(&sPointer.labelB, msg_get(117));
        }
        sState.state = 1;
        sState.counter = 0;
        sState.step = sState.next;
        sState.next = 0;
    }
}

/*---------------------------------------------------------------------------*
  Name:         guide_draw_page

  Description:  intro pages: labels of the page.

  Original:     0x02360818
 *---------------------------------------------------------------------------*/
void guide_draw_page(void)
{
    int     i;

    if (sState.step == 1)
    {
        for (i = 0; i < sizeof(sPage1) / sizeof(sPage1[0]); i++)
        {
            label_draw(&sPage1[i], 0, 0, 0, 0);
        }
    }
    else if (sState.step == 2)
    {
        for (i = 0; i < sizeof(sPage2) / sizeof(sPage2[0]); i++)
        {
            label_draw(&sPage2[i], 0, 0, 0, 0);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         guide_page_fade_in

  Description:  intro pages: fade in of a page.

  Original:     0x02360884
 *---------------------------------------------------------------------------*/
void guide_page_fade_in(void)
{
    sState.counter++;
    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_OBJ, GX_BLEND_PLANEMASK_BG3, guide_fade_in_coef(sState.counter, 8),
                     guide_fade_out_coef(sState.counter, 8));
    guide_draw_page();
    if (sState.counter >= 8)
    {
        sState.state = 2;
    }
}

/*---------------------------------------------------------------------------*
  Name:         guide_go_to_step

  Description:  requests a step of the guide.

  Original:     0x023608D0
 *---------------------------------------------------------------------------*/
void guide_go_to_step(int step)
{
    if (sState.next != step)
    {
        sState.next = step;
        sState.state = 3;
        sState.counter = 0;
    }
}

/*---------------------------------------------------------------------------*
  Name:         guide_update

  Description:  per-frame update of the setup guide on the main screen.

  Original:     0x023608E8
 *---------------------------------------------------------------------------*/
void guide_update(void)
{
    if (sActive)
    {
        if (sState.step < 4)
        {
            switch (sState.state)
            {
            case 1:
                guide_page_fade_in();
                break;
            case 2:
                guide_draw_page();
                break;
            case 3:
                guide_page_fade_out();
                break;
            }
        }
        else
        {
            switch (sState.state)
            {
            case 1:
            case 3:
                if (sState.next)
                {
                    sState.step = sState.next;
                }
                sState.next = 0;
                sState.state = 2;
                sState.counter = 0;
                sPointer.targetX = gui_guide_steps[sState.step - 4].x;
                sPointer.targetY = gui_guide_steps[sState.step - 4].y;
            case 2:
                guide_update_steps();
                break;
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         guide_complete_step

  Description:  starts the gauge of the current step when going further.

  Original:     0x02360974
 *---------------------------------------------------------------------------*/
void guide_complete_step(int step)
{
    if (sState.step >= 4 && step > sState.step)
    {
        guide_gauge_start(&gui_guide_items[sState.step - 4]);
    }
}

/*---------------------------------------------------------------------------*
  Name:         guide_start

  Description:  starts the guide (mode 0: from the intro pages).

  Original:     0x023609A0
 *---------------------------------------------------------------------------*/
void guide_start(int mode)
{
    int     i;

    MI_CpuClearFast(&sState, sizeof(sState));
    GX_SetVisiblePlane(GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7800,
                         GX_BG_CHARBASE_0x00000);
    G2_SetBG3Priority(3);
    GX_LoadOBJPltt(gui_obj_pltt_menu, 0, (u32)(gui_obj_pltt_menu_end - gui_obj_pltt_menu));
    GX_LoadBGPltt(gui_bg_pltt, 0, (u32)(gui_chat_bg_pltt - gui_bg_pltt));
    sBackdrop = GX_RGB(31, 31, 31);
    DC_StoreRange(&sBackdrop, sizeof(sBackdrop));
    GX_LoadBGPltt(&sBackdrop, 0, sizeof(sBackdrop));
    GX_LoadBG3Char(gui_bg_chr, 0, (u32)(gui_bg_chr_end - gui_bg_chr));
    GX_LoadBG3Scr(gui_bg_scr, 0, (u32)(gui_bg_scr_end - gui_bg_scr));
    obj_reset_mgr(obj_get_main_mgr());
    obj_load_cell_chars(obj_get_main_mgr(), &gui_obj_cells);
    label_list_init(label_get_main_list(), (int)obj_get_main_mgr()->chrOffset);
    for (i = 0; i < sizeof(sPage1) / sizeof(sPage1[0]); i++)
    {
        label_add_item(label_get_main_list(), &sPage1[i], &gui_guide_page1_texts, i);
    }
    for (i = 0; i < sizeof(sPage2) / sizeof(sPage2[0]); i++)
    {
        label_add_item(label_get_main_list(), &sPage2[i], &gui_guide_page2_texts, i);
    }
    for (i = 0; i < sizeof(gui_guide_items) / sizeof(gui_guide_items[0]); i++)
    {
        label_add_item(label_get_main_list(), &gui_guide_items[i].label, &gui_guide_step_texts, i);
    }
    label_add_text(label_get_main_list(), &sPointer.labelA, &gui_top_item_texts, 149);
    label_add_text(label_get_main_list(), &sPointer.labelB, &gui_top_item_texts, 127);
    label_set_string(&sPointer.labelA, msg_get(139));
    label_set_string(&sPointer.labelB, msg_get(117));
    sPointer.x = sPointer.targetX = gui_guide_steps[0].x;
    sPointer.y = sPointer.targetY = -64;
    sPointer.cell = gui_guide_steps[0].cell;
    sPointer.pltt = gui_guide_steps[0].pltt;
    sActive = 1;
    if (mode == 0)
    {
        sState.step = 3;
        sState.next = 3;
        sState.state = 1;
        sState.counter = 0;
    }
}
