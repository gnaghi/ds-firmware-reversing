/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_rtc.c

  Date and time of the ARM9 boot: read from the RTC every 20 frames (reset
  to 2000/01/01 00:00 on error), day of the week, days in a month.

  Original functions: 0x02326A2C .. 0x02326B7F (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_rtc.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

/* days of the months */
typedef struct FWMonthDays
{
    u16     days[12];
}
FWMonthDays;

extern const FWMonthDays fwMonthDays;   /* 0x02330678 */

void            rtc_get_date(RTCDate *date);
void            rtc_get_time(RTCTime *time);
void            rtc_update(void);
int             date_day_of_week(int year, int month, int day);
u16             date_days_in_month(u32 year, int month, int leap);
BOOL            date_is_leap_year(u32 year);

static RTCTime  sTime;                  /* 0x023555E8 */
static RTCDate  sDate;                  /* 0x023555F4 */

/*---------------------------------------------------------------------------*
  Name:         rtc_get_date / rtc_get_time

  Description:  current date / time.

  Original:     0x02326A2C, 0x02326A48
 *---------------------------------------------------------------------------*/
void rtc_get_date(RTCDate *date)
{
    rtc_update();
    *date = sDate;
}

void rtc_get_time(RTCTime *time)
{
    rtc_update();
    *time = sTime;
}

/*---------------------------------------------------------------------------*
  Name:         rtc_update

  Description:  reads the RTC every 20 frames.

  Original:     0x02326A64
 *---------------------------------------------------------------------------*/
void rtc_update(void)
{
    if (boot_info_get()->frameCount % 20 == 0)
    {
        if (RTC_GetDateTime(&sDate, &sTime) != RTC_RESULT_SUCCESS)
        {
            sDate.year = 0;
            sDate.month = 1;
            sDate.day = 1;
            sDate.week = RTC_WEEK_SUNDAY;
            sTime.hour = 0;
            sTime.minute = 0;
            sTime.second = 0;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         date_day_of_week

  Description:  day of the week (0: Sunday), Zeller congruence.

  Original:     0x02326AA8
 *---------------------------------------------------------------------------*/
int date_day_of_week(int year, int month, int day)
{
    if (month == 1 || month == 2)
    {
        year--;
        month += 12;
    }
    return (day + (year + year / 4 - year / 100 + year / 400 + (13 * month + 8) / 5)) % 7;
}

/*---------------------------------------------------------------------------*
  Name:         date_days_in_month

  Description:  number of days of a month.

  Original:     0x02326B0C
 *---------------------------------------------------------------------------*/
u16 date_days_in_month(u32 year, int month, int leap)
{
    FWMonthDays monthDays = fwMonthDays;

    if (leap == 1 || date_is_leap_year(year))
    {
        monthDays.days[1] = 29;
    }
    return *(monthDays.days + month - 1);
}

/*---------------------------------------------------------------------------*
  Name:         date_is_leap_year

  Description:  TRUE for a leap year.

  Original:     0x02326B50
 *---------------------------------------------------------------------------*/
BOOL date_is_leap_year(u32 year)
{
    if (((year & 3) == 0 && year % 100 != 0) || year % 400 == 0)
    {
        return TRUE;
    }
    return FALSE;
}
