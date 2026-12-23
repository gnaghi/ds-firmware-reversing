/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_textbuf.c

  Text being edited by the user name (screen 7) and message (screen 8)
  screens: append / delete a character, convert the last one (voiced
  marks, small kana), keys of the software keyboard.

  Original functions: 0x0235D5E0 .. 0x0235D84B (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_textbuf.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

typedef struct TextBuf
{
    u16         str[26];                /* +0x00 */
    int         len;                    /* +0x34 */
    int         max;                    /* +0x38 */
    int         comment;                /* +0x3C: 1 message, 0 user name */
}
TextBuf;


u16             textbuf_last_char(TextBuf *text);
void            textbuf_toggle_small(TextBuf *text);
void            textbuf_toggle_semi_voiced(TextBuf *text);
void            textbuf_toggle_voiced(TextBuf *text);
void            textbuf_delete(TextBuf *text);
void            textbuf_append(u16 character, TextBuf *text);
void            textbuf_set(TextBuf *text, const u16 *str, int len, int max);
void            text_cycle_kana(void);
BOOL            text_is_cursor_at(int i);
void            text_backspace(void);
BOOL            text_has_visible_char(void);
int             text_get_length(void);
u16            *text_get_chars(void);
void            text_apply_key(void);
void            text_edit_message(void);
void            text_edit_nickname(void);

static TextBuf  sText;                  /* 0x02375658 */

/*---------------------------------------------------------------------------*
  Name:         textbuf_last_char

  Description:  last character, 0 for none.

  Original:     0x0235D5E0
 *---------------------------------------------------------------------------*/
u16 textbuf_last_char(TextBuf *text)
{
    if (text->len > 0)
    {
        return text->str[text->len - 1];
    }
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         textbuf_toggle_small, textbuf_toggle_semi_voiced, textbuf_toggle_voiced

  Description:  replaces the last character by a converted one.

  Original:     0x0235D5F4, 0x0235D620, 0x0235D64C
 *---------------------------------------------------------------------------*/
void textbuf_toggle_small(TextBuf *text)
{
    u16     last = textbuf_last_char(text);

    if (last)
    {
        u16     converted = kbd_toggle_small(last);

        if (converted != last)
        {
            textbuf_delete(text);
            textbuf_append(converted, text);
        }
    }
}

void textbuf_toggle_semi_voiced(TextBuf *text)
{
    u16     last = textbuf_last_char(text);

    if (last)
    {
        u16     converted = kbd_toggle_semi_voiced(last);

        if (converted != last)
        {
            textbuf_delete(text);
            textbuf_append(converted, text);
        }
    }
}

void textbuf_toggle_voiced(TextBuf *text)
{
    u16     last = textbuf_last_char(text);

    if (last)
    {
        u16     converted = kbd_toggle_voiced(last);

        if (converted != last)
        {
            textbuf_delete(text);
            textbuf_append(converted, text);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         textbuf_delete

  Description:  deletes the last character.

  Original:     0x0235D678
 *---------------------------------------------------------------------------*/
void textbuf_delete(TextBuf *text)
{
    if (text->len > 0)
    {
        text->len--;
    }
    else
    {
        snd_play_se(15);
    }
}

/*---------------------------------------------------------------------------*
  Name:         textbuf_append

  Description:  appends a character (replaces the last one when full).

  Original:     0x0235D694
 *---------------------------------------------------------------------------*/
void textbuf_append(u16 character, TextBuf *text)
{
    if (text->len == text->max)
    {
        textbuf_delete(text);
    }
    text->str[text->len] = character;
    text->len++;
}

/*---------------------------------------------------------------------------*
  Name:         textbuf_set

  Description:  sets an edited text and its maximum length.

  Original:     0x0235D6C0
 *---------------------------------------------------------------------------*/
void textbuf_set(TextBuf *text, const u16 *str, int len, int max)
{
    MI_CpuCopy16(str, text->str, (u32)(len * 2));
    text->len = len;
    text->max = max;
}

/*---------------------------------------------------------------------------*
  Name:         text_cycle_kana

  Description:  converts the last character (keyboard in kana mode).

  Original:     0x0235D6DC
 *---------------------------------------------------------------------------*/
void text_cycle_kana(void)
{
    if (kbd_get_page() == 1 && text_get_length() > 0)
    {
        u16     last = textbuf_last_char(&sText);

        textbuf_delete(&sText);
        textbuf_append(kbd_next_kana_form(last), &sText);
    }
}

/*---------------------------------------------------------------------------*
  Name:         text_is_cursor_at

  Description:  TRUE for the position of the input cursor.

  Original:     0x0235D714
 *---------------------------------------------------------------------------*/
BOOL text_is_cursor_at(int i)
{
    return i == sText.len || (sText.len == sText.max && i == sText.max - 1);
}

/*---------------------------------------------------------------------------*
  Name:         text_backspace

  Description:  deletes the last character of the edited text.

  Original:     0x0235D744
 *---------------------------------------------------------------------------*/
void text_backspace(void)
{
    textbuf_delete(&sText);
}

/*---------------------------------------------------------------------------*
  Name:         text_has_visible_char

  Description:  TRUE when the text has a character other than spaces.

  Original:     0x0235D754
 *---------------------------------------------------------------------------*/
BOOL text_has_visible_char(void)
{
    int     i;

    for (i = 0; i < sText.len; i++)
    {
        if (sText.str[i] != L' ' && sText.str[i] != 0x3000)
        {
            return TRUE;
        }
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         text_get_length, text_get_chars

  Description:  length and characters of the text.

  Original:     0x0235D788, 0x0235D794
 *---------------------------------------------------------------------------*/
int text_get_length(void)
{
    return sText.len;
}

u16 *text_get_chars(void)
{
    return sText.str;
}

/*---------------------------------------------------------------------------*
  Name:         text_apply_key

  Description:  applies the key typed on the software keyboard.

  Original:     0x0235D79C
 *---------------------------------------------------------------------------*/
void text_apply_key(void)
{
    u16     character = kbd_get_char();

    if (character)
    {
        switch (character)
        {
        case 8:
            textbuf_delete(&sText);
            break;
        case 7:
            textbuf_toggle_voiced(&sText);
            break;
        case 9:
            textbuf_toggle_semi_voiced(&sText);
            break;
        case 10:
            break;
        case 11:
            textbuf_toggle_small(&sText);
            break;
        default:
            textbuf_append(character, &sText);
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         text_edit_message, text_edit_nickname

  Description:  edits the message / the user name of the settings.

  Original:     0x0235D7F8, 0x0235D824
 *---------------------------------------------------------------------------*/
void text_edit_message(void)
{
    NVRAMConfigOwnerInfo *owner = &FW_CONFIG->ncd.owner;

    textbuf_set(&sText, owner->comment.str, owner->comment.length, 26);
    sText.comment = 1;
}

void text_edit_nickname(void)
{
    NVRAMConfigOwnerInfo *owner = &FW_CONFIG->ncd.owner;

    textbuf_set(&sText, owner->nickname.str, owner->nickname.length, 10);
    sText.comment = 0;
}
