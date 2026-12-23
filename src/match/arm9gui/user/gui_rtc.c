/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_rtc.c

  Boot of a downloaded program, RTC offset of the user settings (seconds
  since 2000), DS Lite settings reset.

  Original functions: 0x0236C6EC .. 0x0236C8B7 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_rtc.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define DL_BOOT_FLAG            (*(u16 *)0x027FF814)
#define FW_BOOT_TYPE            ((u16 *)0x027FFC40)     /* followed by the boot info */
#define FW_BOOT_TYPE_DOWNLOAD   2
#define FW_DOWNLOAD_INFO        ((void *)0x023FE800)    /* received with the program */
#define FW_DOWNLOAD_INFO_SIZE   0x3C

#define FW_CONFIG_RTC_YEAR      (*(u8 *)(HW_NVRAM_USER_INFO + 0x66))    /* year of the last RTC setting */

#define RTC_SECONDS_PER_DAY     86400
#define RTC_DAYS_PER_YEAR       365

void            gui_pxi_init(u32 unused);
void            dl_boot_downloaded(void);
BOOL            rtc_is_leap_year(u32 year);
int             rtc_days_in_month(u32 year, u32 month);
s64             rtc_to_seconds(const RTCDate *date, const RTCTime *time);
s64             rtc_offset_for(RTCDate *date, RTCTime *time);
void            settings_clear_owner(void);

extern void     PXI_Init(void);

/*---------------------------------------------------------------------------*
  Name:         gui_pxi_init

  Original:     0x0236C6EC
 *---------------------------------------------------------------------------*/
void gui_pxi_init(u32 unused)
{
#pragma unused(unused)
    PXI_Init();
}

/*---------------------------------------------------------------------------*
  Name:         dl_boot_downloaded

  Description:  asks the ARM7 to boot the program received by DS Download
                Play.

  Original:     0x0236C6F4
 *---------------------------------------------------------------------------*/
void dl_boot_downloaded(void)
{
    u16    *bootType;

    DL_BOOT_FLAG = 0;
    bootType = FW_BOOT_TYPE;
    *bootType = FW_BOOT_TYPE_DOWNLOAD;
    MI_CpuCopy8(FW_DOWNLOAD_INFO, bootType + 1, FW_DOWNLOAD_INFO_SIZE);
    (void)PXI_SendWordByFifo(1, 1, FALSE);
}

/*---------------------------------------------------------------------------*
  Name:         rtc_is_leap_year, rtc_days_in_month

  Arguments:    year    0-99 (2000-2099)

  Original:     0x0236C72C, 0x0236C744
 *---------------------------------------------------------------------------*/
BOOL rtc_is_leap_year(u32 year)
{
    if ((year & 3) != 0 || year == 100)
    {
        return FALSE;
    }
    return TRUE;
}

int rtc_days_in_month(u32 year, u32 month)
{
    int     days = 31;

    if (month == 2)
    {
        if (rtc_is_leap_year(year))
        {
            days -= 2;
        }
        else
        {
            days -= 3;
        }
    }
    else if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        days--;
    }
    return days;
}

/*---------------------------------------------------------------------------*
  Name:         rtc_to_seconds

  Returns:      seconds since 2000-01-01 00:00:00

  Original:     0x0236C778
 *---------------------------------------------------------------------------*/
s64 rtc_to_seconds(const RTCDate *date, const RTCTime *time)
{
    int     leapDays = 0;
    s64     seconds = (u32)(time->second + (time->minute + time->hour * 60) * 60);
    int     days = (int)date->day - 1;
    u32     month;

    for (month = 1; month < date->month; month++)
    {
        days += rtc_days_in_month(date->year, month);
    }
    if (date->year != 0)
    {
        leapDays = (int)((date->year - 1) >> 2) + 1;
    }
    return seconds + (days + (leapDays + (int)date->year * RTC_DAYS_PER_YEAR)) * RTC_SECONDS_PER_DAY;
}

/*---------------------------------------------------------------------------*
  Name:         rtc_offset_for

  Description:  sets the RTC and returns the new RTC offset of the user
                settings (the time moved since the RTC was set).

  Original:     0x0236C7E8
 *---------------------------------------------------------------------------*/
s64 rtc_offset_for(RTCDate *date, RTCTime *time)
{
    RTCDate nowDate;
    RTCTime nowTime;
    s64     before;
    s64     after;

    (void)RTC_GetDateTime(&nowDate, &nowTime);
    (void)RTC_SetDateTime(date, time);
    nowTime.second = 0;
    if (nowDate.year < FW_CONFIG_RTC_YEAR && FW_CONFIG_OPTION.input_rtc)
    {
        nowDate.year += 100;
    }
    FW_CONFIG_RTC_YEAR = (u8)date->year;
    before = rtc_to_seconds(&nowDate, &nowTime);
    after = rtc_to_seconds(date, time);
    return after + FW_CONFIG->ncd.option.rtcOffset - before;
}

/*---------------------------------------------------------------------------*
  Name:         settings_clear_owner

  Description:  clears the owner info (birthday 1/1) and its input flags.

  Original:     0x0236C85C
 *---------------------------------------------------------------------------*/
void settings_clear_owner(void)
{
    NVRAMConfig *config = FW_CONFIG;

    MI_CpuClear16(&config->ncd.owner, sizeof(NVRAMConfigOwnerInfo));
    config->ncd.owner.birthday.month = 1;
    config->ncd.owner.birthday.day = 1;
    ((FWConfigOption *)&config->ncd.option)->input_birthday = 0;
    ((FWConfigOption *)&config->ncd.option)->input_favoriteColor = 0;
    ((FWConfigOption *)&config->ncd.option)->input_nickname = 0;
}
