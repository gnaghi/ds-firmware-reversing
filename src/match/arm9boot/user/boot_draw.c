/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_draw.c

  Drawing into 4-bit characters (canvas): pixels, lines, filled rectangles;
  screen buffer of the sub engine.

  Original functions: 0x023243E4 .. 0x023245E3 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_draw.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

void            canvas_fill_rect(FWCanvas *canvas, int x0, int y0, int x1, int y1, int color);
void            canvas_draw_line(FWCanvas *canvas, int x0, int y0, int x1, int y1, int color);
int             abs_diff(int a, int b);
void            canvas_put_pixel_clip(FWCanvas *canvas, int x, int y, int color);
u16            *screen_get_buffer(void);
void            screen_load(int plane);
void            screen_clear(void);

static u16      sScreen[32 * 24] ATTRIBUTE_ALIGN(32);   /* 0x02333DAC */

/*---------------------------------------------------------------------------*
  Name:         canvas_fill_rect

  Description:  fills the rectangle [x0, x1] x [y0, y1[.

  Original:     0x023243E4
 *---------------------------------------------------------------------------*/
void canvas_fill_rect(FWCanvas *canvas, int x0, int y0, int x1, int y1, int color)
{
    int     y;

    for (y = y0; y < y1; y++)
    {
        canvas_draw_line(canvas, x0, y, x1, y, color);
    }
}

/*---------------------------------------------------------------------------*
  Name:         canvas_draw_line

  Description:  draws a line from (x0, y0) to (x1, y1), last point excluded.

  Original:     0x02324414
 *---------------------------------------------------------------------------*/
void canvas_draw_line(FWCanvas *canvas, int x0, int y0, int x1, int y1, int color)
{
    int     dx;
    int     dy;
    fx32    stepY;
    fx32    stepX;
    fx32    pos;
    int     i;
    int     swap;

    if (abs_diff(x0, x1) > abs_diff(y0, y1))
    {
        if (x0 > x1)
        {
            swap = x0;
            x0 = x1;
            x1 = swap;
            swap = y0;
            y0 = y1;
            y1 = swap;
        }
        dx = x1 - x0;
        stepY = ((y1 - y0) << FX32_SHIFT) / dx;
        for (i = 0, pos = 0; i < dx; i++, pos += stepY)
        {
            canvas_put_pixel_clip(canvas, x0 + i, y0 + (pos >> FX32_SHIFT), color);
        }
    }
    else
    {
        if (y0 > y1)
        {
            swap = x0;
            x0 = x1;
            x1 = swap;
            swap = y0;
            y0 = y1;
            y1 = swap;
        }
        dy = y1 - y0;
        stepX = ((x1 - x0) << FX32_SHIFT) / dy;
        for (i = 0, pos = 0; i < dy; i++, pos += stepX)
        {
            canvas_put_pixel_clip(canvas, x0 + (pos >> FX32_SHIFT), y0 + i, color);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         abs_diff

  Description:  |a - b|.

  Original:     0x023244C8
 *---------------------------------------------------------------------------*/
int abs_diff(int a, int b)
{
    if (a > b)
    {
        return a - b;
    }
    return b - a;
}

/*---------------------------------------------------------------------------*
  Name:         canvas_put_pixel_clip

  Description:  plots a pixel.

  Original:     0x023244D4
 *---------------------------------------------------------------------------*/
void canvas_put_pixel_clip(FWCanvas *canvas, int x, int y, int color)
{
    int     charX = x >> 3;
    int     charY = y >> 3;
    int     pixelX = x & 3;
    int     half = (x >> 2) & 1;
    int     pixelY = y & 7;
    int     width = canvas->width;
    int     stride = (width * 16) / 8;
    u16    *chr = canvas->chr;

    if (x <= width && y <= canvas->height)
    {
        chr += charX * 16 + stride * charY;
        {
            u16    *pixels = &chr[half + pixelY * 2];  /* four 4-bit pixels */

            *pixels = (u16)((*pixels & ~(15 << (pixelX * 4))) | (((u8)color & 15) << (pixelX * 4)));
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         screen_get_buffer

  Description:  screen buffer of the sub engine BG.

  Original:     0x02324558
 *---------------------------------------------------------------------------*/
u16 *screen_get_buffer(void)
{
    return sScreen;
}

/*---------------------------------------------------------------------------*
  Name:         screen_load

  Description:  loads the screen buffer to the screen of a sub engine BG.

  Original:     0x02324560
 *---------------------------------------------------------------------------*/
void screen_load(int plane)
{
    switch (plane)
    {
    case GX_PLANEMASK_BG0:
        GXS_LoadBG0Scr(sScreen, 0, sizeof(sScreen));
        break;
    case GX_PLANEMASK_BG1:
        GXS_LoadBG1Scr(sScreen, 0, sizeof(sScreen));
        break;
    case GX_PLANEMASK_BG2:
        GXS_LoadBG2Scr(sScreen, 0, sizeof(sScreen));
        break;
    case GX_PLANEMASK_BG3:
        GXS_LoadBG3Scr(sScreen, 0, sizeof(sScreen));
        break;
    }
}

/*---------------------------------------------------------------------------*
  Name:         screen_clear

  Description:  clears the screen buffer.

  Original:     0x023245C4
 *---------------------------------------------------------------------------*/
void screen_clear(void)
{
    MI_CpuClearFast(sScreen, sizeof(sScreen));
    DC_StoreRange(sScreen, sizeof(sScreen));
}
