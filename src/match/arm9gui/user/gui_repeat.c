/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_repeat.c

  Key repeat: a counter fires at the delay and then at every period, and the
  pad trigger with repeat of the PictoChat application (keys held 40 frames,
  then every 5 frames).

  Original functions: 0x02362E48 .. 0x02362F6F (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_repeat.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define REPEAT_DELAY        40
#define REPEAT_RATE         5
#define REPEAT_KEYS         0x2FFF

/* repeat counter, 8 bytes */
typedef struct GUIRepeat
{
    u16         frame;                  /* +0x00 */
    u16         delay;                  /* +0x02: first repeat */
    u16         end;                    /* +0x04: end of the period */
    u16         fire;                   /* +0x06: the counter reached a repeat */
}
GUIRepeat;

/* 0x0237C840 */
typedef struct GUIPadRepeat
{
    GUIRepeat   rep;                    /* +0x00 */
    u16         mask;                   /* +0x08: keys that repeat */
    u16         held;                   /* +0x0A: keys being repeated */
}
GUIPadRepeat;


u16             repeat_get_keys(void);
u16             repeat_get_repeated(void);
void            repeat_update(void);
void            repeat_set_keys(u16 mask);
u16             repeat_counter_fired(GUIRepeat *rep);
BOOL            repeat_counter_is_firing(GUIRepeat *rep);
void            repeat_counter_reset(GUIRepeat *rep);
void            repeat_counter_step(GUIRepeat *rep);
void            repeat_counter_init(GUIRepeat *rep, u16 delay, u16 rate);
void            repeat_counter_init_default(GUIRepeat *rep);

static GUIPadRepeat sPad;               /* 0x0237C840 */

/*---------------------------------------------------------------------------*
  Name:         repeat_get_keys

  Description:  keys pressed this frame, or repeated.

  Original:     0x02362E48
 *---------------------------------------------------------------------------*/
u16 repeat_get_keys(void)
{
    if (input_key_triggered(REPEAT_KEYS))
    {
        return (u16)input_key_triggered(REPEAT_KEYS);
    }
    return repeat_get_repeated();
}

/*---------------------------------------------------------------------------*
  Name:         repeat_get_repeated

  Description:  keys repeated this frame.

  Original:     0x02362E70
 *---------------------------------------------------------------------------*/
u16 repeat_get_repeated(void)
{
    return (u16)(repeat_counter_is_firing(&sPad.rep) ? input_key_held(sPad.held) : 0);
}

/*---------------------------------------------------------------------------*
  Name:         repeat_update

  Description:  per frame.

  Original:     0x02362E98
 *---------------------------------------------------------------------------*/
void repeat_update(void)
{
    if (sPad.held == 0 && input_key_triggered(sPad.mask))
    {
        sPad.held = (u16)input_key_triggered(sPad.mask);
    }
    else if (input_key_held(sPad.held))
    {
        repeat_counter_step(&sPad.rep);
    }
    else
    {
        repeat_counter_reset(&sPad.rep);
        sPad.held = 0;
    }
}

/*---------------------------------------------------------------------------*
  Name:         repeat_set_keys

  Description:  keys that repeat.

  Original:     0x02362EE8
 *---------------------------------------------------------------------------*/
void repeat_set_keys(u16 mask)
{
    repeat_counter_init_default(&sPad.rep);
    sPad.mask = mask;
    sPad.held = 0;
}

/*---------------------------------------------------------------------------*
  Name:         repeat_counter_fired .. repeat_counter_init_default

  Description:  repeat counter.

  Original:     0x02362F04, 0x02362F08, 0x02362F20, 0x02362F28, 0x02362F50,
                0x02362F60
 *---------------------------------------------------------------------------*/
u16 repeat_counter_fired(GUIRepeat *rep)
{
    return rep->fire;
}

BOOL repeat_counter_is_firing(GUIRepeat *rep)
{
    if (rep->frame == rep->delay || rep->frame == rep->end)
    {
        return TRUE;
    }
    return FALSE;
}

void repeat_counter_reset(GUIRepeat *rep)
{
    rep->frame = 0;
    rep->fire = 0;
}

void repeat_counter_step(GUIRepeat *rep)
{
    rep->frame++;
    if (rep->frame == rep->delay || rep->frame == rep->end)
    {
        rep->fire = 1;
    }
    if (rep->frame > rep->end)
    {
        rep->frame = (u16)(rep->delay + 1);
    }
}

void repeat_counter_init(GUIRepeat *rep, u16 delay, u16 rate)
{
    rep->frame = 0;
    rep->fire = 0;
    rep->delay = delay;
    rep->end = (u16)(delay + rate);
}

void repeat_counter_init_default(GUIRepeat *rep)
{
    rep->frame = 0;
    rep->fire = 0;
    rep->delay = REPEAT_DELAY;
    rep->end = REPEAT_DELAY + REPEAT_RATE;
}
