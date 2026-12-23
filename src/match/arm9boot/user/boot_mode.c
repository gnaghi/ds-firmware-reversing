/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_mode.c

  Sub-modes of the main screen (FWModeWork, FWBootWork + 0xA9C): two-digit
  numbers, alarm clock (waiting, ringing, snooze), fades of the sub engine
  between the menu and a message, confirmations.

  Original functions: 0x023259F8 .. 0x0232622F (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_mode.c --asm
 *---------------------------------------------------------------------------*/

#include "boot_label.h"

#define FW_TEXT_DIGIT_MARK  0x25CF          /* black circle: replaced by the digits */
#define FW_KEYS_ANY         (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_SELECT | PAD_BUTTON_START | \
                             PAD_KEY_RIGHT | PAD_KEY_LEFT | PAD_KEY_UP | PAD_KEY_DOWN | \
                             PAD_BUTTON_X | PAD_BUTTON_Y)

extern const u16 fwDigit[10];           /* 0x02330180: '0'..'9' */
extern FWTextTable gui_alarm_mode_texts; /* 0x023A5924 */

extern void     __clear(void *dst, u32 size);  /* clears bytes */
extern BOOL     CTRDG_IsBitID(u8 bitId);

u16            *str_put_number(u16 *buf, int number);
u16            *str_put_two_digits(u16 *buf, int number);
void            alarm_show_message(FWModeWork *modeWork);
void            mode_fade_out(FWModeWork *modeWork);
int             alarm_ring_input(void *touch, FWModeWork *modeWork);
void            alarm_fade_to_message(FWModeWork *modeWork);
void            alarm_ringing(FWModeWork *modeWork);
void            alarm_waiting(FWModeWork *modeWork);
void            alarm_fade_in_message(FWModeWork *modeWork);
void            alarm_fade_in_planes(FWModeWork *modeWork);
void            alarm_ask_on_off(void *touch, FWModeWork *modeWork);
int             mode_ask_confirm(void *touch, FWModeWork *modeWork);
void            mode_init(FWModeWork *modeWork, int plane, int blendPlane);
void            alarm_update_elapsed(FWModeWork *modeWork);
void            mode_count_idle(FWModeWork *modeWork);
void            backlight_dim(void);
void            backlight_restore(FWModeWork *modeWork);
void            alarm_set_snooze(FWModeWork *modeWork, int minutes);
BOOL            alarm_snooze_reached(FWModeWork *modeWork);

/*---------------------------------------------------------------------------*
  Name:         str_put_number

  Description:  writes n (one digit under 10, else two) and returns the end
                of the string.

  Original:     0x023259F8
 *---------------------------------------------------------------------------*/
u16 *str_put_number(u16 *buf, int number)
{
    if (number < 10)
    {
        buf[0] = fwDigit[number];
        buf[1] = 0;
        return buf + 1;
    }
    return str_put_two_digits(buf, number);
}

/*---------------------------------------------------------------------------*
  Name:         str_put_two_digits

  Description:  writes n on two digits and returns the end of the string.

  Original:     0x02325A20
 *---------------------------------------------------------------------------*/
u16 *str_put_two_digits(u16 *buf, int number)
{
    buf[0] = fwDigit[number / 10 % 10];
    buf[1] = fwDigit[number % 10];
    buf[2] = 0;
    return buf + 2;
}

/*---------------------------------------------------------------------------*
  Name:         alarm_show_message

  Description:  shows message 57 with the alarm time.

  Original:     0x02325A60
 *---------------------------------------------------------------------------*/
void alarm_show_message(FWModeWork *modeWork)
{
    u16     digits[4];
    u16     str[256];
    int     digit = 0;
    const u16 *format;
    int     i;

    __clear(str, sizeof(str));
    format = msg_get(57);
    (void)str_put_two_digits(&digits[0], modeWork->alarm->hour);
    (void)str_put_two_digits(&digits[2], modeWork->alarm->minute);
    for (i = 0; format[i] != 0 && i < 256; i++)
    {
        if (format[i] == FW_TEXT_DIGIT_MARK)
        {
            str[i] = digits[digit++];
        }
        else
        {
            str[i] = format[i];
        }
    }
    popup_open_string(57, 1, str);
}

/*---------------------------------------------------------------------------*
  Name:         mode_fade_out

  Description:  fades the message out and goes back to the menu.

  Original:     0x02325AD8
 *---------------------------------------------------------------------------*/
void mode_fade_out(FWModeWork *modeWork)
{
    if (modeWork->timer == 0)
    {
        G2S_SetBlendAlpha(modeWork->blendPlane, modeWork->plane, 16, 0);
        modeWork->timer++;
    }
    else if (modeWork->timer <= 15)
    {
        int     alpha = modeWork->timer * 16 / 15;

        G2S_ChangeBlendAlpha(16 - alpha, alpha);
        modeWork->timer++;
    }
    else
    {
        modeWork->timer = 0;
        modeWork->flags.ringing = 0;
        modeWork->flags.minuteDone = 1;
        GXS_SetVisiblePlane(modeWork->plane);
        G2S_BlendNone();
        bar_hide();
        modeWork->state = 0;
    }
}

/*---------------------------------------------------------------------------*
  Name:         alarm_ring_input

  Description:  input of the ringing alarm message: stop or snooze.

  Original:     0x02325B64
 *---------------------------------------------------------------------------*/
int alarm_ring_input(void *touch, FWModeWork *modeWork)
{
    int     quit = 0;

    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_OBJ, modeWork->blendPlane, 16, 0);
    if (!popup_is_open())
    {
        quit = modeWork->flags.quit;
        modeWork->timer = 0;
        modeWork->idleFrames = 0;
        modeWork->state = 0;
    }
    else if (!popup_close_requested())
    {
        if (bar_button_pushed(0))
        {
            snd_play_se(27);
            popup_close();
            alarm_view_show(0);
            modeWork->flags.quit = 1;
            modeWork->next = 9;
            power_cancel_alarm();
            rumble_pattern_stop();
        }
        else if (bar_button_pushed(1))
        {
            modeWork->idleFrames = 0;
            alarm_set_snooze(modeWork, 5);
            snd_play_se(32);
            popup_close();
            modeWork->next = 4;
        }
        else if (alarm_snooze_reached(modeWork))
        {
            modeWork->idleFrames = 0;
            alarm_set_snooze(modeWork, 5);
            popup_close();
            modeWork->next = 4;
        }
    }
    return quit;
}

/*---------------------------------------------------------------------------*
  Name:         alarm_fade_to_message

  Description:  fades the menu out and shows message 56.

  Original:     0x02325C1C
 *---------------------------------------------------------------------------*/
void alarm_fade_to_message(FWModeWork *modeWork)
{
    if (modeWork->timer == 0)
    {
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_OBJ, modeWork->blendPlane, 16, 0);
        modeWork->timer++;
    }
    else if (modeWork->timer <= 15)
    {
        int     alpha = modeWork->timer * 16 / 15;

        G2S_ChangeBlendAlpha(16 - alpha, alpha);
        modeWork->timer++;
    }
    else
    {
        modeWork->timer = 0;
        modeWork->flags.messageShown = 0;
        popup_open(56, 1);
        bar_hide();
        modeWork->state = 8;
    }
}

/*---------------------------------------------------------------------------*
  Name:         alarm_ringing

  Description:  alarm ringing: stopped by any key or the touch panel, ends
                after an hour, snoozes for 5 minutes.

  Original:     0x02325C8C
 *---------------------------------------------------------------------------*/
void alarm_ringing(FWModeWork *modeWork)
{
    int     nowMinutes = (int)(modeWork->time.hour * 60 + modeWork->time.minute);
    int     alarmMinutes = modeWork->alarm->hour * 60 + modeWork->alarm->minute;

    if (modeWork->time.hour < modeWork->alarm->hour)
    {
        nowMinutes += 24 * 60;
    }
    if (input_key_triggered(FW_KEYS_ANY) || input_is_touching())
    {
        alarm_set_snooze(modeWork, 1);
        backlight_restore(modeWork);
        snd_stop_seq(&modeWork->sound);
        rumble_pattern_stop();
        modeWork->timer = 0;
        modeWork->idleFrames = 0;
        modeWork->state = 7;
        snd_play_se(40);
    }
    else if (nowMinutes >= alarmMinutes + 60)
    {
        modeWork->timer = 0;
        modeWork->idleFrames = 0;
        modeWork->flags.ringing = 0;
        modeWork->state = 5;
        label_set_text(&modeWork->label, &gui_alarm_mode_texts, 94);
        alarm_view_set_mode(0);
        snd_stop_seq(&modeWork->sound);
        rumble_pattern_stop();
        power_stop_alarm_ring();
        power_set_alarm(modeWork);
    }
    else if (modeWork->flags.sounding)
    {
        if (alarm_snooze_reached(modeWork))
        {
            alarm_set_snooze(modeWork, 5);
            modeWork->timer = 0;
            modeWork->idleFrames = 0;
            modeWork->flags.sounding = 0;
            snd_stop_seq(&modeWork->sound);
            rumble_pattern_stop();
        }
    }
    else
    {
        mode_count_idle(modeWork);
        if (alarm_snooze_reached(modeWork))
        {
            alarm_set_snooze(modeWork, 1);
            modeWork->timer = 0;
            modeWork->idleFrames = 0;
            modeWork->flags.sounding = 1;
            backlight_restore(modeWork);
            snd_play_seq(39, &modeWork->sound);
            rumble_pattern_start(2, 0);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         alarm_waiting

  Description:  alarm waiting: starts ringing at the alarm time.

  Original:     0x02325DB8
 *---------------------------------------------------------------------------*/
void alarm_waiting(FWModeWork *modeWork)
{
    if (input_key_triggered(FW_KEYS_ANY) || input_is_touching())
    {
        alarm_set_snooze(modeWork, 1);
        snd_play_se(40);
        backlight_restore(modeWork);
        modeWork->state = 7;
        modeWork->timer = 0;
        modeWork->idleFrames = 0;
    }
    else
    {
        mode_count_idle(modeWork);
        if (modeWork->time.hour == modeWork->alarm->hour && modeWork->time.minute == modeWork->alarm->minute)
        {
            alarm_set_snooze(modeWork, 1);
            alarm_view_set_mode(1);
            backlight_restore(modeWork);
            label_set_text(&modeWork->label, &gui_alarm_mode_texts, 95);
            modeWork->flags.sounding = 1;
            modeWork->flags.ringing = 1;
            modeWork->timer = 0;
            modeWork->idleFrames = 0;
            modeWork->state = 6;
            snd_play_seq(39, &modeWork->sound);
            rumble_pattern_start(2, 0);
            power_alarm_intr();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         alarm_fade_in_message

  Description:  fades the message in once the button bar is out.

  Original:     0x02325E64
 *---------------------------------------------------------------------------*/
void alarm_fade_in_message(FWModeWork *modeWork)
{
    if (!bar_is_shown())
    {
        return;
    }
    if (modeWork->timer == 0)
    {
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_OBJ, modeWork->blendPlane, 0, 16);
        modeWork->flags.messageShown = 1;
        modeWork->timer++;
    }
    else if (modeWork->timer <= 15)
    {
        int     alpha = modeWork->timer * 16 / 15;

        G2S_ChangeBlendAlpha(alpha, 16 - alpha);
        modeWork->timer++;
    }
    else
    {
        modeWork->timer = 0;
        if (modeWork->flags.ringing)
        {
            modeWork->flags.sounding = 0;
            modeWork->state = 6;
        }
        else
        {
            power_set_alarm(modeWork);
            modeWork->state = 5;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         alarm_fade_in_planes

  Description:  fades the alarm planes in.

  Original:     0x02325EEC
 *---------------------------------------------------------------------------*/
void alarm_fade_in_planes(FWModeWork *modeWork)
{
    if (modeWork->timer == 0)
    {
        GXS_SetVisiblePlane(modeWork->plane | modeWork->blendPlane);
        G2S_SetBlendAlpha(modeWork->blendPlane, modeWork->plane, 0, 16);
        modeWork->timer++;
    }
    else if (modeWork->timer <= 15)
    {
        int     alpha = modeWork->timer * 16 / 15;

        G2S_ChangeBlendAlpha(alpha, 16 - alpha);
        modeWork->timer++;
    }
    else
    {
        modeWork->timer = 0;
        modeWork->state = 4;
    }
}

/*---------------------------------------------------------------------------*
  Name:         alarm_ask_on_off

  Description:  alarm on / off question.

  Original:     0x02325F64
 *---------------------------------------------------------------------------*/
void alarm_ask_on_off(void *touch, FWModeWork *modeWork)
{
    if (!popup_is_open())
    {
        modeWork->state = 0;
        modeWork->next = 3;
    }
    else if (!popup_close_requested())
    {
        if (bar_button_pushed(0))
        {
            snd_play_se(26);
            modeWork->flags.alarmOn = TRUE;
            popup_close();
            rumble_pattern_resume();
        }
        else if (bar_button_pushed(1))
        {
            snd_play_se(32);
            modeWork->flags.alarmOn = FALSE;
            popup_close();
            rumble_pattern_pause();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         mode_ask_confirm

  Description:  yes / No question of the menu sub-mode.

  Original:     0x02325FCC
 *---------------------------------------------------------------------------*/
int mode_ask_confirm(void *touch, FWModeWork *modeWork)
{
    int     quit = 0;

    if (!popup_is_open())
    {
        quit = modeWork->flags.quit;
        label_set_text(&modeWork->label, &gui_alarm_mode_texts, 94);
        modeWork->state = 0;
    }
    else if (!popup_close_requested())
    {
        if (bar_button_pushed(0))
        {
            snd_play_se(27);
            popup_close();
            if (CTRDG_IsBitID(1))
            {
                modeWork->next = 2;
            }
            else
            {
                modeWork->next = 3;
            }
        }
        else if (bar_button_pushed(1))
        {
            snd_play_se(32);
            modeWork->flags.quit = 1;
            popup_close();
        }
    }
    return quit;
}

/*---------------------------------------------------------------------------*
  Name:         mode_init

  Description:  initializes the sub-mode work.

  Original:     0x02326050
 *---------------------------------------------------------------------------*/
void mode_init(FWModeWork *modeWork, int plane, int blendPlane)
{
    modeWork->alarm = &FW_CONFIG->ncd.alarm;
    modeWork->plane = plane;
    modeWork->blendPlane = blendPlane;
    modeWork->flags.minuteDone = 1;
    modeWork->timer = 0;
    modeWork->idleFrames = 0;
    snd_init_handle(&modeWork->sound);
}

/*---------------------------------------------------------------------------*
  Name:         alarm_update_elapsed

  Description:  while the alarm rings, updates the "rings since" text once
                a minute.

  Original:     0x02326074
 *---------------------------------------------------------------------------*/
void alarm_update_elapsed(FWModeWork *modeWork)
{
    u16     digits[4];
    u16     str[256];
    const u16 *format;
    int     digit;
    int     elapsed;
    int     i;

    if (!modeWork->flags.ringing)
    {
        return;
    }
    if (modeWork->time.second == 0)
    {
        if (modeWork->flags.minuteDone)
        {
            return;
        }
        __clear(str, sizeof(str));
        format = msg_get(96);
        digit = 0;
        elapsed = (int)((modeWork->time.minute - modeWork->alarm->minute) + (modeWork->time.hour - modeWork->alarm->hour) * 60);
        if (modeWork->time.hour < modeWork->alarm->hour)
        {
            elapsed += 24 * 60;
        }
        (void)str_put_two_digits(&digits[0], elapsed / 60);
        (void)str_put_two_digits(&digits[2], elapsed % 60);
        for (i = 0; format[i] != 0 && i < 256; i++)
        {
            if (format[i] == FW_TEXT_DIGIT_MARK)
            {
                str[i] = digits[digit++];
            }
            else
            {
                str[i] = format[i];
            }
        }
        label_set_string(&modeWork->label, str);
        modeWork->flags.minuteDone = 1;
    }
    else
    {
        modeWork->flags.minuteDone = 0;
    }
}

/*---------------------------------------------------------------------------*
  Name:         mode_count_idle

  Description:  counts idle frames; after 300, dims the backlight.

  Original:     0x02326140
 *---------------------------------------------------------------------------*/
void mode_count_idle(FWModeWork *modeWork)
{
    if (modeWork->idleFrames > 300)
    {
        backlight_dim();
    }
    else
    {
        modeWork->idleFrames++;
    }
}

/*---------------------------------------------------------------------------*
  Name:         backlight_dim / backlight_restore

  Description:  backlight off / back on (backlightOn of the boot information).

  Original:     0x02326160, 0x02326190
 *---------------------------------------------------------------------------*/
void backlight_dim(void)
{
    if (boot_info_get()->backlightOn)
    {
        (void)PMi_WriteRegister(4, 0);
    }
    boot_info_get()->backlightOn = 0;
}

void backlight_restore(FWModeWork *modeWork)
{
    if (boot_info_get()->lidBacklight && !boot_info_get()->backlightOn)
    {
        backlight_on();
    }
    boot_info_get()->backlightOn = 1;
}

/*---------------------------------------------------------------------------*
  Name:         alarm_set_snooze

  Description:  snooze time = current time + minutes.

  Original:     0x023261CC
 *---------------------------------------------------------------------------*/
void alarm_set_snooze(FWModeWork *modeWork, int minutes)
{
    modeWork->snooze = modeWork->time;
    if (modeWork->snooze.minute + minutes >= 60)
    {
        if (modeWork->snooze.hour == 23)
        {
            modeWork->snooze.hour = 0;
        }
        else
        {
            modeWork->snooze.hour++;
        }
        modeWork->snooze.minute += minutes - 60;
    }
    else
    {
        modeWork->snooze.minute += minutes;
    }
}

/*---------------------------------------------------------------------------*
  Name:         alarm_snooze_reached

  Description:  TRUE at the snooze time.

  Original:     0x02326210
 *---------------------------------------------------------------------------*/
BOOL alarm_snooze_reached(FWModeWork *modeWork)
{
    if (modeWork->snooze.hour == modeWork->time.hour && modeWork->snooze.minute == modeWork->time.minute
        && modeWork->snooze.second == modeWork->time.second)
    {
        return TRUE;
    }
    return FALSE;
}
