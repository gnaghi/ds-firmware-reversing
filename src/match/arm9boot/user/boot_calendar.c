/* nioufw-cc: 2004/b56 */
/* nioufw-flags: -opt space -O1 */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_calendar.c

  Calendar of the dialog layer. Kept apart from boot_dialog.c only for the
  compiler: it passes 2-byte structures by value through [sp-4] without
  moving sp, which mwccarm 1.2 never does and mwccarm 2.0 build 56 does,
  while the rest of the unit matches mwccarm 1.2 only (the original compiler
  is a build between the two, see docs/method/partial_matches.md). Built at -O1 (no copy
  propagation: the zero `first` is kept in a register and subtracted).

  Original functions: 0x02322E08 (Thumb).
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_calendar.c --asm
 *---------------------------------------------------------------------------*/

#include "boot_dialog.h"

/*---------------------------------------------------------------------------*
  Name:         calendar_build

  Description:  builds the calendar of the current month into the BG1
                characters: title, day names, day numbers.

  Original:     0x02322E08
 *---------------------------------------------------------------------------*/
void calendar_build(FWCalendar *cal)
{
    FWTextPos pos;
    u16     yearStr[4];
    u16     monthStr[4];
    FWCanvas canvas;
    RTCDate date;
    int     dayName[7] = FW_DAY_NAME_TEXTS;
    int     dayColor[7] = FW_DAY_COLORS;
    u16     str[18];
    u32     i;
    int     firstDay;
    int     firstWeekday;

    rtc_get_date(&date);
    cal->year = (int)date.year;
    cal->month = (int)date.month;
    cal->day = (int)date.day;
    MI_CpuClearFast(G2_GetBG1CharPtr(), 0x6000);
    canvas_init(&canvas, G2_GetBG1CharPtr(), 256, 192, 0, font_get_label());
    (void)str_put_two_digits(yearStr, date.year);
    (void)str_put_two_digits(monthStr, date.month);
    switch (FW_CONFIG_OPTION.language)
    {
    default:
    case 0:
        (void)wcscpy(str, fwCalTitleJ);
        break;
    case 3:
        (void)wcscpy(str, fwCalTitleD);
        break;
    case 1:
    case 2:
    case 4:
    case 5:
        (void)wcscpy(str, fwCalTitle);
        break;
    }
    (void)wcsncpy(wcschr(str, 'Y'), yearStr, 2);
    (void)wcsncpy(wcschr(str, 'M'), monthStr, 2);
    text_item_draw(&canvas, text_table_get_item(&gui_top_texts, 0), str);
    for (i = 0; i < 7; i++)
    {
        FWTextItem *item = text_table_get_item(&gui_top_texts, (int)i + 1);

        font_draw_text(font_get_alt(), &canvas, item->pos.x, item->pos.y, item->dx, item->dy,
                     msg_get(dayName[i]), item->color);
    }
    pos.x = pos.y = text_table_get_item(&gui_top_texts, 1)->pos.x;

    firstDay = 0;
    firstWeekday = (date_day_of_week((int)date.year + 2000, (int)date.month, 1) + 7 - firstDay) % 7;
    cal->x = (u16)(((firstWeekday + cal->day - 1) % 7) << 4);
    cal->y = (u16)(((firstWeekday + cal->day - 1) / 7) << 4);
    for (i = 0; i < date_days_in_month((int)date.year, (int)date.month, 0); i++)
    {
        int     cell = firstWeekday + (int)i;
        int     col = cell % 7;

        str_put_number(str, (u16)(i + 1));
        pos.x.v = col * 16 + 136;
        pos.y.v = (cell / 7 + 1) * 16 + 55;
        font_draw_text(font_get_alt(), &canvas, pos.x, pos.y, 1, 0, str, dayColor[col]);
    }
    if (calendar_needs_six_rows((int)date.year, (int)date.month, 0))
    {
        calendar_set_header_rows(TRUE);
    }
    else
    {
        calendar_set_header_rows(FALSE);
    }
}
