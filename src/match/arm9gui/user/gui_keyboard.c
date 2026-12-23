/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_keyboard.c

  Software keyboard of the user name / message screens: 5 pages (layouts of
  keys with their characters), pad cursor, touch, key repeat animation,
  kana conversion tables, and the 4-bit character buffers of the keys
  drawn with the boot font into sub BG3.

  Original functions: 0x02360F18 .. 0x0236216F (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_keyboard.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define KBD_SPACE           0x3000      /* ideographic space: no character */
#define KBD_TILES_SIZE      0x2280      /* 200 x 88 dots, 4 bits per dot */

/* the character lists start with a header character */
#define KBD_CHARS(list)     ((const u16 *)((u32)(list) + 2))

/* key: rectangle (dots) and code; a key made of several rectangles links
   them in a ring */
typedef struct KeyDef
{
    u8          x;                      /* +0x00 */
    u8          y;                      /* +0x01 */
    u8          w;                      /* +0x02 */
    u8          h;                      /* +0x03 */
    s16         link;                   /* +0x04: next rectangle of the key */
    u16         code;                   /* +0x06: 1.. special keys, then characters */
}
KeyDef;

struct Kbd;

typedef struct KbdLayout
{
    const KeyDef *keys;                 /* +0x00 */
    const void *chr;                    /* +0x04: key pictures */
    void        (*draw) (struct Kbd *kbd);  /* +0x08 */
    u16         special;                /* +0x0C: number of special keys */
    u16         count;                  /* +0x0E: number of keys */
}
KbdLayout;



typedef struct KbdRepeat
{
    u32         w0;
    u32         w4;
}
KbdRepeat;

typedef struct Kbd
{
    const KeyDef *down;                 /* +0x00: key touched */
    const KeyDef *over;                 /* +0x04: key under the pen */
    const KbdLayout *layout;            /* +0x08 */
    KbdReleaseCallback callback;        /* +0x0C */
    void       *arg;                    /* +0x10 */
    const u16  *chars;                  /* +0x14: character of each key */
    KbdRepeat     anim;                   /* +0x18: key repeat */
    u16         key;                    /* +0x20: key of the frame */
    u16         out;                    /* +0x22: character of the frame */
    u16         pending;                /* +0x24: character released on the key */
    u16         shift;                  /* +0x26: 0, 4 or 5 (shift keys) */
    int         page;                   /* +0x28 */
    const KeyDef *cursor;               /* +0x2C */
    int         pressA;                 /* +0x30 */
    int         comment;                /* +0x34: message screen (OK key) */
}
Kbd;

/* two lists of characters converted into each other */
typedef struct KbdConv
{
    const u16  *list[2];
}
KbdConv;

extern u16     *wcschr(const u16 *s, u16 c);
extern BOOL     repeat_counter_fired(KbdRepeat *rep);
extern BOOL     repeat_counter_is_firing(KbdRepeat *rep);
extern void     repeat_counter_reset(KbdRepeat *rep);
extern void     repeat_counter_step(KbdRepeat *rep);
extern void     repeat_counter_init(KbdRepeat *rep, int delay, int rate);


extern const u16 *const gui_kbd_conv[4];        /* 0x023736C8 */
extern const KeyDef gui_kbd_ok_keys[2];         /* 0x023736D8 */
extern KbdLayout gui_kbd_layouts[5];            /* 0x02373724 */

/* GUI data (Part 5) */
extern const u16 gui_kbd_chars_latin[]; /* 0x023AB500 */
extern const u16 gui_kbd_chars_accented[]; /* 0x023AB5B8 */
extern const u16 gui_kbd_chars_hiragana[]; /* 0x023AB628 */
extern const u16 gui_kbd_chars_katakana[]; /* 0x023AB690 */
extern const u16 gui_kbd_chars_pictograms[]; /* 0x023AB6F8 */
extern const u16 gui_kbd_chars_symbols[]; /* 0x023AB768 */
extern const u16 gui_kbd_chars_shift[]; /* 0x023AB55C */
extern const u16 gui_kbd_chars_caps[];  /* 0x023AB4A4 */
extern const u8 gui_kbd_keys0[];        /* 0x023BCD20: keys of the pages */
extern const u8 gui_kbd_keys0_end[];
extern const u8 gui_kbd_keys1[];        /* 0x023BCEB0 */
extern const u8 gui_kbd_keys1_end[];
extern const u8 gui_kbd_keys2[];        /* 0x023BD088 */
extern const u8 gui_kbd_keys2_end[];
extern const u32 gui_kbd_tiles[];       /* 0x023B48A0 */
extern const u32 gui_kbd_tiles_end[];
extern u8       gui_kbd_pltt[];         /* 0x023BC120 */

void            kbd_update_pending(Kbd *kbd);
void            kbd_play_key_sound(u16 key);
u16             kbd_convert_pair(const KbdConv *conv, u16 character);
void            kbd_draw_nothing(Kbd *kbd);
void            kbd_update_shift(Kbd *kbd, const u16 *const *chars);
void            kbd_draw_nothing_2(Kbd *kbd);
void            kbd_draw_latin(Kbd *kbd);
void            kbd_draw_kana(Kbd *kbd);
void            kbd_select_pictograms(Kbd *kbd);
void            kbd_select_symbols(Kbd *kbd);
void            kbd_select_accented(Kbd *kbd);
void            kbd_select_kana(Kbd *kbd);
void            kbd_select_latin(Kbd *kbd);
const KeyDef   *kbd_find_key_towards(u16 dir, const KeyDef *key, const KeyDef *keys);
void            kbd_place_cursor(Kbd *kbd);
void            kbd_tint_rect(u32 *chr, int width, int color, int left, int top, int right, int bottom);
void            kbd_tint_char(u32 *tile, u32 color, int left, int row, int right, int bottom);
void            kbd_press_cursor_key(void);
BOOL            kbd_is_small(u16 character);
BOOL            kbd_is_semi_voiced(u16 character);
BOOL            kbd_is_voiced(u16 character);
u16             kbd_next_kana_form(u16 character);
u16             kbd_toggle_small(u16 character);
u16             kbd_toggle_semi_voiced(u16 character);
u16             kbd_toggle_voiced(u16 character);
void            kbd_get_cursor_corners(GUIPoint *cursor);
u32             kbd_chr_size(void);
void           *kbd_get_chr(void);
BOOL            kbd_is_key_touched(void);
u16             kbd_key_to_char(Kbd *kbd, u16 key);
u16             kbd_get_char(void);
void            kbd_update(void);
int             kbd_get_page(void);
void            kbd_next_page(void);
void            kbd_select_tab(int layout);
void            kbd_show_page(int page);
void            kbd_load_palette(void);
void            kbd_setup(int x, int y, int comment);
u16             kbd_get_pending(void);
void            kbd_build_screen(u16 *scr, int pltt, int chr);
BOOL            kbd_key_held(Kbd *kbd);
void            kbd_set_release_callback(KbdReleaseCallback callback, void *arg);
void            kbd_refresh_display(Kbd *kbd);
void            kbd_draw_key_chars(Kbd *kbd);
const KeyDef   *kbd_key_at(Kbd *kbd, int x, int y);
int             kbd_first_char_key(const KbdLayout *layout);

static int      sInit;                  /* 0x02375E68 */
static int      sX;                     /* 0x02375E6C: keyboard position (dots) */
static int      sY;                     /* 0x02375E70 */
static KbdConv  sConv0;                 /* 0x02375E74 */
static KbdConv  sConv1;                 /* 0x02375E7C */
static KbdConv  sConv2;                 /* 0x02375E84 */
static Kbd      sKbd;                   /* 0x02375E8C */
static u32      sTiles[KBD_TILES_SIZE / 4];     /* 0x02375EC4: pictures of page 2 */
static u32      sDisplay[KBD_TILES_SIZE / 4];   /* 0x02378144: shown */
static u32      sWork[KBD_TILES_SIZE / 4];      /* 0x0237A3C4: keys with their characters */

/*---------------------------------------------------------------------------*
  Name:         kbd_update_pending

  Description:  character released on the touched key.

  Original:     0x02360F18
 *---------------------------------------------------------------------------*/
void kbd_update_pending(Kbd *kbd)
{
    const KeyDef *over = kbd_key_at(kbd, input_get_touch_x(), input_get_touch_y());

    if (kbd->down && (over == NULL || kbd->down != over))
    {
        u16     character = kbd_key_to_char(kbd, kbd->down->code);

        if (character >= 32)
        {
            kbd->pending = character;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         kbd_play_key_sound

  Description:  sound of a key.

  Original:     0x02360F58
 *---------------------------------------------------------------------------*/
void kbd_play_key_sound(u16 key)
{
    if (key == 1)
    {
        if (sKbd.comment == 0 || text_get_length())
        {
            snd_play_se(8);
        }
    }
    else if (key == 2)
    {
        if (sKbd.comment)
        {
            snd_play_se(15);
        }
        else
        {
            snd_play_se(10);
        }
    }
    else if (key != 0 && key <= sKbd.layout->special)
    {
        snd_play_se(6);
    }
    else if (key != 0)
    {
        snd_play_se(6);
    }
}

/*---------------------------------------------------------------------------*
  Name:         kbd_convert_pair

  Description:  converts c with a pair of lists.

  Original:     0x02360FC0
 *---------------------------------------------------------------------------*/
u16 kbd_convert_pair(const KbdConv *conv, u16 character)
{
    int     i;

    for (i = 0; i < 2; i++)
    {
        const u16 *found = wcschr(conv->list[i], character);

        if (found)
        {
            u16     converted = conv->list[1 - i][found - conv->list[i]];

            if (converted == KBD_SPACE)
            {
                converted = character;
            }
            return converted;
        }
    }
    return character;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_draw_nothing

  Description:  draw callback of the pages without characters.

  Original:     0x02361010
 *---------------------------------------------------------------------------*/
void kbd_draw_nothing(Kbd *kbd)
{
#pragma unused(kbd)
}

/*---------------------------------------------------------------------------*
  Name:         kbd_update_shift

  Description:  shift keys of the page.

  Original:     0x02361014
 *---------------------------------------------------------------------------*/
void kbd_update_shift(Kbd *kbd, const u16 *const *chars)
{
    switch (kbd->shift)
    {
    case 0:
        if (kbd->key == 4)
        {
            kbd->shift = 4;
        }
        else if (kbd->key == 5)
        {
            kbd->shift = 5;
        }
        break;
    case 4:
        if (kbd->key == 4)
        {
            kbd->shift = 0;
        }
        else if (kbd->key == 5)
        {
            kbd->shift = 5;
        }
        else
        {
            kbd->shift = 0;
        }
        break;
    case 5:
        if (kbd->key == 4)
        {
            kbd->shift = 4;
        }
        else if (kbd->key == 5)
        {
            kbd->shift = 0;
        }
        break;
    }
    switch (kbd->shift)
    {
    case 0:
        kbd->chars = chars[0] + 1;
        break;
    case 4:
        kbd->chars = chars[1] + 1;
        break;
    case 5:
        kbd->chars = chars[2] + 1;
        break;
    }
    kbd_draw_key_chars(kbd);
}

/*---------------------------------------------------------------------------*
  Name:         kbd_draw_nothing_2

  Description:  draw callback of the keyboard pages without shift keys.

  Original:     0x02361098
 *---------------------------------------------------------------------------*/
void kbd_draw_nothing_2(Kbd *kbd)
{
#pragma unused(kbd)
}

/*---------------------------------------------------------------------------*
  Name:         kbd_draw_latin

  Description:  draw callback of page 0.

  Original:     0x0236109C
 *---------------------------------------------------------------------------*/
void kbd_draw_latin(Kbd *kbd)
{
    const u16 *chars[3] = { gui_kbd_chars_latin, gui_kbd_chars_shift, gui_kbd_chars_caps };

    kbd_update_shift(kbd, chars);
}

/*---------------------------------------------------------------------------*
  Name:         kbd_draw_kana

  Description:  draw callback of page 1.

  Original:     0x023610C4
 *---------------------------------------------------------------------------*/
void kbd_draw_kana(Kbd *kbd)
{
    if (kbd->key >= 4 && kbd->key <= 5)
    {
        switch (kbd->key)
        {
        case 4:
            kbd->chars = KBD_CHARS(gui_kbd_chars_hiragana);
            kbd->shift = 4;
            break;
        case 5:
            kbd->chars = KBD_CHARS(gui_kbd_chars_katakana);
            kbd->shift = 5;
            break;
        }
        kbd_draw_key_chars(kbd);
    }
}

/*---------------------------------------------------------------------------*
  Name:         kbd_select_pictograms .. kbd_select_latin

  Description:  selects a page.

  Original:     0x02361104, 0x02361118, 0x0236112C, 0x02361140, 0x02361158
 *---------------------------------------------------------------------------*/
void kbd_select_pictograms(Kbd *kbd)
{
    kbd->layout = &gui_kbd_layouts[4];
    kbd->chars = KBD_CHARS(gui_kbd_chars_pictograms);
}

void kbd_select_symbols(Kbd *kbd)
{
    kbd->layout = &gui_kbd_layouts[3];
    kbd->chars = KBD_CHARS(gui_kbd_chars_symbols);
}

void kbd_select_accented(Kbd *kbd)
{
    kbd->layout = &gui_kbd_layouts[2];
    kbd->chars = KBD_CHARS(gui_kbd_chars_accented);
}

void kbd_select_kana(Kbd *kbd)
{
    kbd->layout = &gui_kbd_layouts[1];
    kbd->chars = KBD_CHARS(gui_kbd_chars_hiragana);
    kbd->shift = 4;
}

void kbd_select_latin(Kbd *kbd)
{
    kbd->layout = &gui_kbd_layouts[0];
    kbd->chars = KBD_CHARS(gui_kbd_chars_latin);
}

/*---------------------------------------------------------------------------*
  Name:         kbd_find_key_towards

  Description:  next key in a pad direction.

  Original:     0x0236116C
 *---------------------------------------------------------------------------*/
const KeyDef *kbd_find_key_towards(u16 dir, const KeyDef *key, const KeyDef *keys)
{
#pragma unused(keys)
    int     endX;
    int     x;
    int     y;
    int     startX;
    int     endY;
    int     stepX;
    int     stepY;

    snd_play_se(40);
    if (dir & PAD_KEY_UP)
    {
        stepY = stepX = -8;
        startX = sX + (key->x + key->x + key->w) / 2;
        endX = startX - 16;
        y = sY + key->y;
        endY = y - 80;
    }
    else if (dir & PAD_KEY_DOWN)
    {
        stepY = stepX = 8;
        startX = sX + (key->x + key->x + key->w) / 2;
        endX = startX + 16;
        y = sY + (key->y + key->h);
        endY = y + 80;
    }
    else if (dir & PAD_KEY_LEFT)
    {
        stepX = -8;
        stepY = 8;
        startX = sX + key->x;
        endX = startX - 80;
        y = sY + (key->y + key->y + key->h) / 2;
        endY = y + 16;
    }
    else if (dir & PAD_KEY_RIGHT)
    {
        stepY = stepX = 8;
        startX = sX + (key->x + key->w);
        endX = startX + 80;
        y = sY + (key->y + key->y + key->h) / 2;
        endY = y + 16;
    }
    for (; y != endY; y += stepY)
    {
        for (x = startX; x != endX; x += stepX)
        {
            int     wrappedX = x;
            int     wrappedY = y;
            const KeyDef *found;

            if (x - sX < 0)
            {
                wrappedX += 200;
            }
            else if (x - sX > 200)
            {
                wrappedX -= 200;
            }
            if (y - sY < 0)
            {
                wrappedY += 106;
            }
            else if (y - sY > 106)
            {
                wrappedY -= 106;
            }
            found = kbd_key_at(&sKbd, wrappedX, wrappedY);
            if (found && found != key)
            {
                return found;
            }
        }
    }
    return key;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_place_cursor

  Description:  cursor on the key at the place of the cursor key (first
                character key if none).

  Original:     0x023612D4
 *---------------------------------------------------------------------------*/
void kbd_place_cursor(Kbd *kbd)
{
    const KeyDef *key = kbd->cursor;
    int     centerX = (key->x + key->x + key->w) / 2;
    int     centerY = (key->y + key->y + key->h) / 2;
    const KeyDef *found = kbd_key_at(kbd, sX + centerX + 3, sY + centerY - 3);

    if (found)
    {
        kbd->cursor = found;
    }
    else
    {
        kbd->cursor = &kbd->layout->keys[kbd->layout->special];
    }
}

/*---------------------------------------------------------------------------*
  Name:         kbd_tint_rect

  Description:  adds color to the dots of a rectangle of a 4-bit buffer of
                characters (width dots wide).

  Original:     0x02361334
 *---------------------------------------------------------------------------*/
void kbd_tint_rect(u32 *chr, int width, int color, int left, int top, int right, int bottom)
{
    int     tileX;
    int     tileY;

    if (left < right && top < bottom)
    {
        int     firstTileX = left >> 3;
        int     endTileX = ((right - 1) >> 3) + 1;
        int     endTileY = ((bottom - 1) >> 3) + 1;
        int     tilesPerRow;

        tileY = top >> 3;
        tilesPerRow = width >> 3;
        for (; tileY < endTileY; tileY++)
        {
            int     tileTop;
            int     tileBottom;
            int     row;

            tileX = firstTileX;
            tileTop = top - tileY * 8;
            tileBottom = bottom - tileY * 8;
            row = tileY * tilesPerRow;

            for (; tileX < endTileX; tileX++)
            {
                int     tileLeft = left - tileX * 8;
                int     tileRight;
                int     clippedTop;

                if (tileLeft < 0)
                {
                    tileLeft = 0;
                }
                clippedTop = tileTop < 0 ? 0 : tileTop;
                tileRight = right - tileX * 8;
                if (tileRight > 8)
                {
                    tileRight = 8;
                }
                kbd_tint_char(chr + (tileX + row) * 8, (u32)color, tileLeft, clippedTop, tileRight, tileBottom > 8 ? 8 : tileBottom);
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         kbd_tint_char

  Description:  adds color to the dots [x0, x1[ x [y0, y1[ of a character,
                skipping the transparent dots.

  Original:     0x023613E0
 *---------------------------------------------------------------------------*/
void kbd_tint_char(u32 *tile, u32 color, int left, int row, int right, int bottom)
{
    u32     mask = 0;
    int     i;

    for (i = 0; i < right - left; i++)
    {
        mask |= color << (i * 4);
    }
    mask <<= left * 4;
    for (; row < bottom; row++)
    {
        u32     rowMask = mask;
        u32    *dots = &tile[row];
        u32     pixels = *dots;

        if (!(pixels & 0xF0000000))
        {
            rowMask &= 0x0FFFFFFF;
        }
        if (!(pixels & 0x0F000000))
        {
            rowMask &= 0xF0FFFFFF;
        }
        if (!(pixels & 0x00F00000))
        {
            rowMask &= 0xFF0FFFFF;
        }
        if (!(pixels & 0x000F0000))
        {
            rowMask &= 0xFFF0FFFF;
        }
        if (!(pixels & 0x0000F000))
        {
            rowMask &= 0xFFFF0FFF;
        }
        if (!(pixels & 0x00000F00))
        {
            rowMask &= 0xFFFFF0FF;
        }
        if (!(pixels & 0x000000F0))
        {
            rowMask &= ~0x000000F0;
        }
        if (!(pixels & 0x0000000F))
        {
            rowMask &= ~0x0000000F;
        }
        *dots += rowMask;
    }
}

/*---------------------------------------------------------------------------*
  Name:         kbd_press_cursor_key

  Description:  A button: presses the cursor key.

  Original:     0x023614CC
 *---------------------------------------------------------------------------*/
void kbd_press_cursor_key(void)
{
    sKbd.pressA = 1;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_is_small, kbd_is_semi_voiced, kbd_is_voiced

  Original:     0x023614D8, 0x023614FC, 0x02361520
 *---------------------------------------------------------------------------*/
BOOL kbd_is_small(u16 character)
{
    return wcschr(sConv2.list[1], character) ? TRUE : FALSE;
}

BOOL kbd_is_semi_voiced(u16 character)
{
    return wcschr(sConv1.list[1], character) ? TRUE : FALSE;
}

BOOL kbd_is_voiced(u16 character)
{
    return wcschr(sConv0.list[1], character) ? TRUE : FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_next_kana_form

  Description:  next form of a kana (cycles through the 4 lists).

  Original:     0x02361544
 *---------------------------------------------------------------------------*/
u16 kbd_next_kana_form(u16 character)
{
    int     i;
    int     index;

    if (character == KBD_SPACE)
    {
        return character;
    }
    for (i = 0; i < 4; i++)
    {
        const u16 *found = wcschr(gui_kbd_conv[i], character);

        if (found)
        {
            index = found - gui_kbd_conv[i];
            break;
        }
    }
    if (i < 4)
    {
        int     j;

        for (j = 1; j < 4; j++)
        {
            const u16 *list = gui_kbd_conv[(i + j) % 4];

            if (list[index] != KBD_SPACE)
            {
                return list[index];
            }
        }
    }
    else
    {
        return character;
    }
    return character;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_toggle_small, kbd_toggle_semi_voiced, kbd_toggle_voiced

  Description:  conversions of the last character (voiced marks, small
                kana).

  Original:     0x023615BC, 0x02361600, 0x02361644
 *---------------------------------------------------------------------------*/
u16 kbd_toggle_small(u16 character)
{
    if (character == KBD_SPACE)
    {
        return character;
    }
    if (kbd_is_voiced(character))
    {
        u16     plain = kbd_toggle_voiced(character);
        u16     converted = kbd_convert_pair(&sConv2, plain);

        if (converted == plain)
        {
            converted = character;
        }
        return converted;
    }
    return kbd_convert_pair(&sConv2, character);
}

u16 kbd_toggle_semi_voiced(u16 character)
{
    if (character == KBD_SPACE)
    {
        return character;
    }
    if (kbd_is_voiced(character))
    {
        u16     plain = kbd_toggle_voiced(character);
        u16     converted = kbd_convert_pair(&sConv1, plain);

        if (converted == plain)
        {
            converted = character;
        }
        return converted;
    }
    return kbd_convert_pair(&sConv1, character);
}

u16 kbd_toggle_voiced(u16 character)
{
    if (character == KBD_SPACE)
    {
        return character;
    }
    if (kbd_is_semi_voiced(character))
    {
        u16     plain = kbd_toggle_semi_voiced(character);
        u16     converted = kbd_convert_pair(&sConv0, plain);

        if (converted == plain)
        {
            converted = character;
        }
        return converted;
    }
    if (kbd_is_small(character))
    {
        u16     plain = kbd_toggle_small(character);
        u16     converted = kbd_convert_pair(&sConv0, plain);

        if (converted == plain)
        {
            converted = character;
        }
        return converted;
    }
    return kbd_convert_pair(&sConv0, character);
}

/*---------------------------------------------------------------------------*
  Name:         kbd_get_cursor_corners

  Description:  corners of the cursor key.

  Original:     0x023616AC
 *---------------------------------------------------------------------------*/
void kbd_get_cursor_corners(GUIPoint *cursor)
{
    cursor[0].x = (s16)(sX + sKbd.cursor->x);
    cursor[0].y = (s16)(sY + sKbd.cursor->y);
    cursor[1].x = (s16)(sX + (sKbd.cursor->x + sKbd.cursor->w));
    cursor[1].y = (s16)(sY + sKbd.cursor->y);
    cursor[2].x = (s16)(sX + sKbd.cursor->x);
    cursor[2].y = (s16)(sY + (sKbd.cursor->y + sKbd.cursor->h));
    cursor[3].x = (s16)(sX + (sKbd.cursor->x + sKbd.cursor->w));
    cursor[3].y = (s16)(sY + (sKbd.cursor->y + sKbd.cursor->h));
}

/*---------------------------------------------------------------------------*
  Name:         kbd_chr_size, kbd_get_chr

  Description:  characters of the keyboard (size, flushed buffer).

  Original:     0x02361728, 0x02361730
 *---------------------------------------------------------------------------*/
u32 kbd_chr_size(void)
{
    return KBD_TILES_SIZE;
}

void *kbd_get_chr(void)
{
    DC_StoreRange(sDisplay, KBD_TILES_SIZE);
    return sDisplay;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_is_key_touched

  Description:  TRUE while a key is touched.

  Original:     0x0236174C
 *---------------------------------------------------------------------------*/
BOOL kbd_is_key_touched(void)
{
    if (sKbd.down)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_key_to_char

  Description:  character of a key (special keys: 8 backspace, 10 enter,
                space, 7 / 9 / 11 conversions on the kana pages).

  Original:     0x02361760
 *---------------------------------------------------------------------------*/
u16 kbd_key_to_char(Kbd *kbd, u16 key)
{
    u16     character;

    if (key == 0)
    {
        return 0;
    }
    if (key <= kbd->layout->special)
    {
        switch (key)
        {
        case 1:
            return 8;
        case 2:
            return 10;
        case 3:
            if (kbd->page == 1)
            {
                return KBD_SPACE;
            }
            return 32;
        case 6:
            if (kbd->page == 1)
            {
                return 7;
            }
            break;
        case 7:
            if (kbd->page == 1)
            {
                return 9;
            }
            break;
        case 8:
            if (kbd->page == 1)
            {
                return 11;
            }
            break;
        default:
            return 0;
        }
    }
    else
    {
        character = kbd->chars[key - kbd->layout->special - 1];
        if (character <= 32)
        {
            return 0;
        }
        return character;
    }
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_get_char

  Description:  character typed this frame.

  Original:     0x023617E8
 *---------------------------------------------------------------------------*/
u16 kbd_get_char(void)
{
    return sKbd.out;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_update

  Description:  per frame: buttons, pad cursor, touch, key repeat.

  Original:     0x023617F4
 *---------------------------------------------------------------------------*/
void kbd_update(void)
{
    sKbd.key = 0;
    sKbd.out = 0;
    if (sKbd.pressA)
    {
        sKbd.pressA = 0;
        sKbd.key = sKbd.cursor->code;
        if (sKbd.cursor->code)
        {
            kbd_play_key_sound(sKbd.key);
        }
    }
    else if (repeat_get_keys() & PAD_BUTTON_B)
    {
        sKbd.key = 1;
        if (sKbd.comment == 0 || text_get_length())
        {
            snd_play_se(8);
        }
    }
    else if (repeat_get_keys() & PAD_BUTTON_X)
    {
        if (sKbd.page == 0)
        {
            if (sKbd.shift == 0)
            {
                sKbd.key = 4;
            }
            else if (sKbd.shift == 4)
            {
                sKbd.key = 5;
            }
            else if (sKbd.shift == 5)
            {
                sKbd.key = 5;
            }
        }
        snd_play_se(6);
    }
    else if (repeat_get_keys() & PAD_KEY_UP)
    {
        sKbd.cursor = kbd_find_key_towards(PAD_KEY_UP, sKbd.cursor, sKbd.layout->keys);
    }
    else if (repeat_get_keys() & PAD_KEY_DOWN)
    {
        sKbd.cursor = kbd_find_key_towards(PAD_KEY_DOWN, sKbd.cursor, sKbd.layout->keys);
    }
    else if (repeat_get_keys() & PAD_KEY_LEFT)
    {
        sKbd.cursor = kbd_find_key_towards(PAD_KEY_LEFT, sKbd.cursor, sKbd.layout->keys);
    }
    else if (repeat_get_keys() & PAD_KEY_RIGHT)
    {
        sKbd.cursor = kbd_find_key_towards(PAD_KEY_RIGHT, sKbd.cursor, sKbd.layout->keys);
    }
    else if (input_key_triggered(PAD_BUTTON_START) && sKbd.comment)
    {
        sKbd.cursor = &gui_kbd_ok_keys[0];
    }
    if (input_is_touching())
    {
        sKbd.over = kbd_key_at(&sKbd, input_get_touch_x(), input_get_touch_y());
    }
    if (input_get_touch_state() == 1)
    {
        sKbd.down = kbd_key_at(&sKbd, input_get_touch_x(), input_get_touch_y());
        if (sKbd.down)
        {
            u16     code = sKbd.down->code;

            if (code == 1)
            {
                if (sKbd.comment == 0 || text_get_length())
                {
                    snd_play_se(8);
                }
            }
            else if (code == 2)
            {
                if (sKbd.comment == 0)
                {
                    snd_play_se(10);
                }
            }
            else if (code != 0 && code <= sKbd.layout->special)
            {
                snd_play_se(6);
            }
            else if (code != 0)
            {
                snd_play_se(6);
            }
        }
    }
    else if (input_get_touch_state() == 3)
    {
        if (sKbd.down && !repeat_counter_fired(&sKbd.anim))
        {
            const KeyDef *releasedKey = kbd_key_at(&sKbd, input_get_touch_x(), input_get_touch_y());

            if (releasedKey && releasedKey->code == sKbd.down->code)
            {
                u16     code;

                sKbd.key = sKbd.down->code;
                code = sKbd.down->code;
                if (code == 1)
                {
                    if (sKbd.comment == 0 || text_get_length())
                    {
                        snd_play_se(9);
                    }
                }
                else if (code == 2)
                {
                    if (sKbd.comment == 0)
                    {
                        snd_play_se(11);
                    }
                }
                else if (code != 0 && code <= sKbd.layout->special)
                {
                    snd_play_se(7);
                }
                else if (code != 0)
                {
                    snd_play_se(7);
                }
            }
        }
        if (sKbd.callback && sKbd.pending)
        {
            int     x = input_get_touch_x();
            int     y = input_get_touch_y();

            sKbd.callback(sKbd.arg, sKbd.pending, x, y);
        }
        sKbd.pending = 0;
        sKbd.down = NULL;
    }
    if (kbd_key_held(&sKbd))
    {
        repeat_counter_step(&sKbd.anim);
        if (repeat_counter_is_firing(&sKbd.anim))
        {
            u16     code;

            sKbd.key = sKbd.down->code;
            code = sKbd.down->code;
            if (code == 1)
            {
                if (sKbd.comment == 0 || text_get_length())
                {
                    snd_play_se(8);
                }
            }
            else if (code == 2)
            {
                if (sKbd.comment == 0)
                {
                    snd_play_se(10);
                }
            }
            else if (code != 0 && code <= sKbd.layout->special)
            {
                snd_play_se(6);
            }
            else if (code != 0)
            {
                snd_play_se(6);
            }
        }
    }
    else
    {
        repeat_counter_reset(&sKbd.anim);
    }
    kbd_update_pending(&sKbd);
    sKbd.out = kbd_key_to_char(&sKbd, sKbd.key);
    if (sKbd.key)
    {
        sKbd.layout->draw(&sKbd);
    }
    kbd_refresh_display(&sKbd);
}

/*---------------------------------------------------------------------------*
  Name:         kbd_get_page

  Description:  page shown.

  Original:     0x02361B20
 *---------------------------------------------------------------------------*/
int kbd_get_page(void)
{
    return sKbd.page;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_next_page

  Description:  Y button: next page.

  Original:     0x02361B2C
 *---------------------------------------------------------------------------*/
void kbd_next_page(void)
{
    int     next[2][5] = { { 2, 0, 3, 4, 1 }, { 2, 3, 1, 4, 0 } };

    if (FW_CONFIG_OPTION.language == 0)
    {
        kbd_show_page(next[0][kbd_get_page()]);
    }
    else
    {
        kbd_show_page(next[1][kbd_get_page()]);
    }
    snd_play_se(20);
}

/*---------------------------------------------------------------------------*
  Name:         kbd_select_tab

  Description:  page of a tab (the kana pages first in Japanese).

  Original:     0x02361B80
 *---------------------------------------------------------------------------*/
void kbd_select_tab(int layout)
{
    int     page[5] = { 0, 2, 1, 3, 4 };

    if (FW_CONFIG_OPTION.language == 0)
    {
        page[0] = 1;
        page[1] = 0;
        page[2] = 2;
    }
    kbd_show_page(page[layout]);
    snd_play_se(20);
}

/*---------------------------------------------------------------------------*
  Name:         kbd_show_page

  Description:  shows a page.

  Original:     0x02361BD4
 *---------------------------------------------------------------------------*/
void kbd_show_page(int page)
{
    sKbd.page = page;
    sKbd.down = NULL;
    sKbd.over = NULL;
    sKbd.key = 0;
    sKbd.out = 0;
    sKbd.shift = 0;
    sKbd.pending = 0;
    repeat_counter_init(&sKbd.anim, 40, 5);
    switch (page)
    {
    case 0:
        kbd_select_latin(&sKbd);
        break;
    case 1:
        kbd_select_kana(&sKbd);
        break;
    case 2:
        kbd_select_accented(&sKbd);
        break;
    case 3:
        kbd_select_symbols(&sKbd);
        break;
    case 4:
        kbd_select_pictograms(&sKbd);
        break;
    }
    kbd_draw_key_chars(&sKbd);
    kbd_refresh_display(&sKbd);
    kbd_place_cursor(&sKbd);
}

/*---------------------------------------------------------------------------*
  Name:         kbd_load_palette

  Description:  palette of the keyboard (favorite color).

  Original:     0x02361C58
 *---------------------------------------------------------------------------*/
void kbd_load_palette(void)
{
    GXS_LoadBGPltt(gui_kbd_pltt + settings_get_color() * 32, 0x140, 32);
}

/*---------------------------------------------------------------------------*
  Name:         kbd_setup

  Description:  places the keyboard (first time: initializes it).

  Original:     0x02361C7C
 *---------------------------------------------------------------------------*/
void kbd_setup(int x, int y, int comment)
{
    sX = (u16)x;
    sY = (u16)y;
    sKbd.pressA = 0;
    sKbd.comment = comment;
    if (sInit == 0)
    {
        u32     keyCount;
        const KeyDef *boxKeys;

        sInit = 1;
        sConv0.list[0] = sConv1.list[0] = sConv2.list[0] = gui_kbd_conv[0];
        sConv0.list[1] = gui_kbd_conv[1];
        sConv1.list[1] = gui_kbd_conv[2];
        sConv2.list[1] = gui_kbd_conv[3];
        gui_kbd_layouts[0].count = (u16)((u32)(gui_kbd_keys0_end - gui_kbd_keys0) / sizeof(KeyDef));
        gui_kbd_layouts[1].count = (u16)((u32)(gui_kbd_keys1_end - gui_kbd_keys1) / sizeof(KeyDef));
        keyCount = (u32)(gui_kbd_keys2_end - gui_kbd_keys2) / sizeof(KeyDef);
        gui_kbd_layouts[2].count = (u16)(keyCount - 3);
        gui_kbd_layouts[3].count = (u16)keyCount;
        gui_kbd_layouts[4].count = (u16)keyCount;
        MI_CpuCopy32(gui_kbd_tiles, sTiles, (u32)((u8 *)gui_kbd_tiles_end - (u8 *)gui_kbd_tiles));
        boxKeys = &gui_kbd_layouts[3].keys[55];
        kbd_tint_rect(sTiles, 200, 2, boxKeys[0].x, boxKeys[0].y + 1, boxKeys[0].x + boxKeys[0].w, boxKeys[0].y + boxKeys[0].h + 1);
        kbd_tint_rect(sTiles, 200, 2, boxKeys[1].x, boxKeys[1].y + 1, boxKeys[1].x + boxKeys[1].w, boxKeys[1].y + boxKeys[1].h + 1);
        kbd_tint_rect(sTiles, 200, 2, boxKeys[2].x, boxKeys[2].y + 1, boxKeys[2].x + boxKeys[2].w, boxKeys[2].y + boxKeys[2].h + 1);
        sKbd.callback = NULL;
        sKbd.arg = NULL;
        if (FW_CONFIG_OPTION.language == 0)
        {
            sKbd.cursor = &gui_kbd_layouts[1].keys[gui_kbd_layouts[1].special];
            kbd_show_page(1);
        }
        else
        {
            sKbd.cursor = &gui_kbd_layouts[0].keys[gui_kbd_layouts[0].special];
            kbd_show_page(0);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         kbd_get_pending

  Description:  character released on the touched key.

  Original:     0x02361DF4
 *---------------------------------------------------------------------------*/
u16 kbd_get_pending(void)
{
    return sKbd.pending;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_build_screen

  Description:  screen of the keyboard (25 x 11 characters).

  Original:     0x02361E00
 *---------------------------------------------------------------------------*/
void kbd_build_screen(u16 *scr, int pltt, int chr)
{
    int     x;
    int     y;

    MI_CpuFill16(scr, 0x113, 0x800);
    for (y = 0; y < 11; y++)
    {
        for (x = 0; x < 25; x++)
        {
            (scr + y * 32)[x] = (u16)(pltt << 12 | x + (chr + y * 25));
        }
    }
    DC_StoreRange(scr, 0x800);
}

/*---------------------------------------------------------------------------*
  Name:         kbd_key_held

  Description:  TRUE while the pen stays on the touched key.

  Original:     0x02361E64
 *---------------------------------------------------------------------------*/
BOOL kbd_key_held(Kbd *kbd)
{
    BOOL    held = FALSE;
    BOOL    both = FALSE;

    if (kbd->down && kbd->over)
    {
        both = TRUE;
    }
    if (both && kbd->over->code == kbd->down->code)
    {
        held = TRUE;
    }
    return held;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_set_release_callback

  Description:  callback of the released characters.

  Original:     0x02361E90
 *---------------------------------------------------------------------------*/
void kbd_set_release_callback(KbdReleaseCallback callback, void *arg)
{
    sKbd.callback = callback;
    sKbd.arg = arg;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_refresh_display

  Description:  characters shown: shift key and touched key highlighted.

  Original:     0x02361E9C
 *---------------------------------------------------------------------------*/
void kbd_refresh_display(Kbd *kbd)
{
    const KbdLayout *layout = kbd->layout;
    const KeyDef *key;

    MI_CpuCopyFast(sWork, sDisplay, KBD_TILES_SIZE);
    if (kbd->shift)
    {
        const KeyDef *shiftKey = &layout->keys[kbd->shift - 1];

        kbd_tint_rect(sDisplay, 200, 8, shiftKey->x, shiftKey->y, shiftKey->x + shiftKey->w, shiftKey->y + shiftKey->h);
    }
    key = kbd->down;
    if (key && kbd->over && kbd->over->code != kbd->shift && key->code != kbd->shift && key->code != 0)
    {
        if (key->code == kbd->over->code)
        {
            do
            {
                kbd_tint_rect(sDisplay, 200, 8, key->x, key->y, key->x + key->w, key->y + key->h);
                key += key->link;
            }
            while (key != kbd->down);
        }
        else
        {
            do
            {
                kbd_tint_rect(sDisplay, 200, 8, key->x, key->y, key->x + key->w, key->y + 1);
                kbd_tint_rect(sDisplay, 200, 8, key->x, key->y + key->h - 1, key->x + key->w, key->y + key->h);
                kbd_tint_rect(sDisplay, 200, 8, key->x, key->y + 1, key->x + 1, key->y + key->h - 1);
                kbd_tint_rect(sDisplay, 200, 8, key->x + key->w - 1, key->y + 1, key->x + key->w,
                               key->y + key->h - 1);
                key += key->link;
            }
            while (key != kbd->down);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         kbd_draw_key_chars

  Description:  draws the characters of the page on the key pictures.

  Note:         not byte-identical to the original (code generation only,
                6 bytes: the stack slot of the spilled `c` comes after those
                of `first` and `half` instead of before). Declaration levels
                matter here: `key` and `x` declared at function level give
                the original registers (`key` in r4, `c` spilled), `half`
                before `first` the slot of `first`, and the named left
                operand `keyX` the evaluation order of the `x` sum. Same
                behaviour, checked by emulation with tools/match/emucheck.py
                (tools/match/emucheck_suite.txt).

  Original:     0x02361FC4
 *---------------------------------------------------------------------------*/
void kbd_draw_key_chars(Kbd *kbd)
{
    int     height = font_get_main()->size.height;
    const KbdLayout *layout = kbd->layout;
    FWCanvas canvas;
    int     x;
    int     half;
    int     first;
    int     i;
    const KeyDef *key;

    MI_CpuCopyFast(layout->chr, sWork, KBD_TILES_SIZE);
    canvas_init(&canvas, sWork, 200, 88, 0, font_get_label());
    first = kbd_first_char_key(kbd->layout);
    i = 0;
    half = height / 2;
    for (; i < layout->count - first; i++)
    {
        u16     character;
        int     advance;
        int     leftOffset;
        const KeyDef *keys;
        int     keyX;

        keys = layout->keys;
        key = &keys[first + i];
        character = kbd->chars[i];
        advance = font_glyph_advance(font_get_main(), character);
        leftOffset = font_glyph_left(font_get_main(), character);
        keyX = keys[first + i].x;
        x = keyX + key->w / 2 - advance / 2;
        x -= leftOffset;
        font_draw_char(font_get_main(), &canvas, x, key->y + key->h / 2 - half, character, 7);
    }
}

/*---------------------------------------------------------------------------*
  Name:         kbd_key_at

  Description:  key at a screen position (and the OK keys of the message
                screen).

  Original:     0x02362098
 *---------------------------------------------------------------------------*/
const KeyDef *kbd_key_at(Kbd *kbd, int x, int y)
{
    const KeyDef *keys = kbd->layout->keys;
    int     count = kbd->layout->count;
    int     i = 0;
    int     originY = sY;
    int     originX = sX;

    for (; i < count; i++)
    {
        const KeyDef *key = &keys[i];

        if (originY + key->y <= y && y < originY + (key->y + key->h) && originX + key->x <= x && x < originX + (key->x + key->w))
        {
            return key;
        }
    }
    if (kbd->comment)
    {
        for (i = 0; i < sizeof(gui_kbd_ok_keys) / sizeof(gui_kbd_ok_keys[0]); i++)
        {
            const KeyDef *key = &gui_kbd_ok_keys[i];

            if (originY + key->y <= y && y < originY + (key->y + key->h) && originX + key->x <= x &&
                x < originX + (key->x + key->w))
            {
                return key;
            }
        }
    }
    return NULL;
}

/*---------------------------------------------------------------------------*
  Name:         kbd_first_char_key

  Description:  first character key of a page (key after the special ones).

  Original:     0x0236213C
 *---------------------------------------------------------------------------*/
int kbd_first_char_key(const KbdLayout *layout)
{
    u16     i = 0;
    u16     count = layout->count;

    for (; i < count; i++)
    {
        if (layout->keys[i].code == layout->special + 1)
        {
            return i;
        }
    }
    return 0;
}
