/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_string.c

  Strings of the user settings: date (short / long, by language), time,
  nickname, message, favorite color. Also the card's Nintendo logo (ROM
  header +0xC0) drawn as 26 OBJ on the start-up screen.

  Original functions: 0x02326230 .. 0x02326573 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_string.c --asm
 *---------------------------------------------------------------------------*/

#include "boot_obj.h"

#define FW_LOGO_OBJ_X       13              /* OBJ per row */
#define FW_LOGO_OBJ_COUNT   26
#define FW_LOGO_CHAR_NAME   0x3A0           /* first OBJ character */

/* card Nintendo logo drawn as OBJ (0x02354A48) */
typedef struct FWLogoObj
{
    u8          chr[0x3A0];                             /* +0x000 */
    u8          work[0x700];                            /* +0x3A0: decoder work */
    GXOamAttr   oam[FW_LOGO_OBJ_COUNT];                 /* +0xAA0 */
}
FWLogoObj;

extern u16     *wcscpy(u16 *dst, const u16 *src);
extern u16     *wcsncpy(u16 *dst, const u16 *src, u32 n);
extern u16     *wcschr(const u16 *s, u16 c);
extern const u16 fwDateShortJ[];        /* 0x023305F0 "MM/DD" */
extern const u16 fwDateShortD[];        /* 0x023305FC "DD.MM." */
extern const u16 fwDateShort[];         /* 0x0233060C "DD/MM" */
extern const u16 fwDateLongJ[];         /* 0x02330618 "20YY/MM/DD" */
extern const u16 fwDateLongE[];         /* 0x02330630 */
extern const u16 fwDateLongD[];         /* 0x02330648 */
extern const u16 fwDateLong[];          /* 0x02330660 */
extern const u16 fwLogoColor;           /* 0x02330194 */
extern u8 fwCardLogo[];         /* 0x027FFEC0: compressed Nintendo logo of the card header (+0xC0) */

void            date_get_short_format(u16 *dst);
void            date_get_long_format(u16 *dst);
void            date_fill_format(u16 *str, int year, int month, int day);
void            date_format_birthday(u16 *dst);
void            date_format_today_short(u16 *dst);
void            date_format_today_long(u16 *dst);
void            time_format_now(u16 *dst);
int             settings_get_color(void);
void            settings_copy_message(void);
const u16      *settings_get_nickname(void);
void            logo_obj_draw(int x, int y, int pltt);
void            logo_obj_load(void);

static u16      sNickname[NVRAM_CONFIG_NICKNAME_LENGTH + 2];    /* 0x023549F8 */
static u16      sComment[NVRAM_CONFIG_COMMENT_LENGTH + 2];      /* 0x02354A10 */
static FWLogoObj sLogoObj;              /* 0x02354A48 */

/*---------------------------------------------------------------------------*
  Name:         date_get_short_format / date_get_long_format

  Description:  short / long date format of the language.

  Original:     0x02326230, 0x02326288
 *---------------------------------------------------------------------------*/
void date_get_short_format(u16 *dst)
{
    switch (FW_CONFIG_OPTION.language)
    {
    default:
    case NVRAM_CONFIG_LANG_JAPANESE:
    case NVRAM_CONFIG_LANG_ENGLISH:
        (void)wcscpy(dst, fwDateShortJ);
        break;
    case NVRAM_CONFIG_LANG_GERMAN:
        (void)wcscpy(dst, fwDateShortD);
        break;
    case NVRAM_CONFIG_LANG_FRENCH:
    case NVRAM_CONFIG_LANG_ITALIAN:
    case NVRAM_CONFIG_LANG_SPANISH:
        (void)wcscpy(dst, fwDateShort);
        break;
    }
}

void date_get_long_format(u16 *dst)
{
    switch (FW_CONFIG_OPTION.language)
    {
    default:
    case NVRAM_CONFIG_LANG_JAPANESE:
        (void)wcscpy(dst, fwDateLongJ);
        break;
    case NVRAM_CONFIG_LANG_ENGLISH:
        (void)wcscpy(dst, fwDateLongE);
        break;
    case NVRAM_CONFIG_LANG_GERMAN:
        (void)wcscpy(dst, fwDateLongD);
        break;
    case NVRAM_CONFIG_LANG_FRENCH:
    case NVRAM_CONFIG_LANG_ITALIAN:
    case NVRAM_CONFIG_LANG_SPANISH:
        (void)wcscpy(dst, fwDateLong);
        break;
    }
}

/*---------------------------------------------------------------------------*
  Name:         date_fill_format

  Description:  replaces YY, MM and DD of a date format.

  Original:     0x023262EC
 *---------------------------------------------------------------------------*/
void date_fill_format(u16 *str, int year, int month, int day)
{
    u16     dayStr[4];
    u16     monthStr[4];
    u16     yearStr[4];
    u16    *field;

    (void)str_put_two_digits(yearStr, year);
    (void)str_put_two_digits(monthStr, month);
    (void)str_put_two_digits(dayStr, day);
    if ((field = wcschr(str, 'Y')) != NULL)
    {
        (void)wcsncpy(field, yearStr, 2);
    }
    if ((field = wcschr(str, 'M')) != NULL)
    {
        (void)wcsncpy(field, monthStr, 2);
    }
    if ((field = wcschr(str, 'D')) != NULL)
    {
        (void)wcsncpy(field, dayStr, 2);
    }
}

/*---------------------------------------------------------------------------*
  Name:         date_format_birthday

  Description:  birthday of the user, short date.

  Original:     0x02326350
 *---------------------------------------------------------------------------*/
void date_format_birthday(u16 *dst)
{
    NVRAMConfigDate *birthday = &FW_CONFIG->ncd.owner.birthday;

    date_get_short_format(dst);
    date_fill_format(dst, 0, birthday->month, birthday->day);
}

/*---------------------------------------------------------------------------*
  Name:         date_format_today_short / date_format_today_long

  Description:  today's date, short / long.

  Original:     0x02326370, 0x02326398
 *---------------------------------------------------------------------------*/
void date_format_today_short(u16 *dst)
{
    RTCDate date;

    rtc_get_date(&date);
    date_get_short_format(dst);
    date_fill_format(dst, 0, (int)date.month, (int)date.day);
}

void date_format_today_long(u16 *dst)
{
    RTCDate date;

    rtc_get_date(&date);
    date_get_long_format(dst);
    date_fill_format(dst, (int)date.year, (int)date.month, (int)date.day);
}

/*---------------------------------------------------------------------------*
  Name:         time_format_now

  Description:  current time "HH:MM".

  Original:     0x023263C0
 *---------------------------------------------------------------------------*/
void time_format_now(u16 *dst)
{
    RTCTime time;
    u16    *end;

    rtc_get_time(&time);
    end = str_put_two_digits(dst, (int)time.hour);
    *end++ = ':';
    (void)str_put_two_digits(end, (int)time.minute);
}

/*---------------------------------------------------------------------------*
  Name:         settings_get_color

  Description:  favorite color.

  Original:     0x023263E8
 *---------------------------------------------------------------------------*/
int settings_get_color(void)
{
    int     color = FW_CONFIG->ncd.owner.favoriteColor;

    if (color >= 16)
    {
        color = 1;
    }
    return color;
}

/*---------------------------------------------------------------------------*
  Name:         settings_copy_message / settings_get_nickname

  Description:  copies the message / the nickname as a terminated string.

  Original:     0x023263FC, 0x0232642C
 *---------------------------------------------------------------------------*/
void settings_copy_message(void)
{
    NVRAMConfigComment *comment = &FW_CONFIG->ncd.owner.comment;

    MI_CpuCopy16(comment->str, sComment, comment->length * 2U);
    sComment[comment->length] = 0;
}

const u16 *settings_get_nickname(void)
{
    NVRAMConfigNickname *nickname = &FW_CONFIG->ncd.owner.nickname;

    MI_CpuCopy16(nickname->str, sNickname, nickname->length * 2U);
    sNickname[nickname->length] = 0;
    return sNickname;
}

/*---------------------------------------------------------------------------*
  Name:         logo_obj_draw

  Description:  draws the card logo OBJ at (x, y), with palette pltt (-1:
                keep).

  Original:     0x02326458
 *---------------------------------------------------------------------------*/
void logo_obj_draw(int x, int y, int pltt)
{
    FWOamMgr *mgr = obj_get_main_mgr();
    int     i;

    for (i = 0; i < FW_LOGO_OBJ_COUNT; i++)
    {
        GXOamAttr oam = sLogoObj.oam[i];

        oam.x = oam.x + x;
        oam.y = oam.y + y;
        if (pltt >= 0)
        {
            oam.cParam = pltt;
        }
        (void)obj_append_oam(mgr, &oam, NULL);
    }
}

/*---------------------------------------------------------------------------*
  Name:         logo_obj_load

  Description:  decodes the card logo characters and loads them with their
                OBJ (2 rows of 13).

  Original:     0x023264EC
 *---------------------------------------------------------------------------*/
void logo_obj_load(void)
{
    int     i;
    int     j;

    logo_decode_chars(fwCardLogo, sLogoObj.chr, 8, sLogoObj.work);
    DC_StoreRange(sLogoObj.chr, sizeof(sLogoObj.chr));
    for (i = 0; i < FW_LOGO_OBJ_COUNT; i++)
    {
        GX_LoadOBJ(&sLogoObj.chr[i * 32], (u32)(0x1D000 + i * 128), 32);
    }
    GX_LoadOBJPltt(&fwLogoColor, 0x1F0, 2);
    for (i = 0; i < 2; i++)                 /* i: row (reuses the OBJ counter), j: column */
    {
        for (j = 0; j < FW_LOGO_OBJ_X; j++)
        {
            (sLogoObj.oam + i * FW_LOGO_OBJ_X)[j].attr01 = (u32)((((j * 8) & 0x1FF) << 16) | ((i * 8) & 0xFF));
            (sLogoObj.oam + i * FW_LOGO_OBJ_X)[j].attr2 = (u16)((j + i * FW_LOGO_OBJ_X + FW_LOGO_CHAR_NAME) | 0xF000);
        }
    }
}

