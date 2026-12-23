/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_rumble_pattern.c

  Vibration patterns of the Rumble Pak (Game Pak slot): 32-step bit
  patterns, one bit per frame (motor on / off), once or repeated, paused on
  request. The historical name of this unit was "LED": it drives the motor
  through boot_rumble.c, never the power LED.

  Original functions: 0x0232690C .. 0x02326A27 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_rumble_pattern.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

#define FW_RUMBLE_PATTERN_ON           0x0001          /* pattern running */
#define FW_RUMBLE_PATTERN_PAUSE        0x0002
#define FW_RUMBLE_PATTERN_ONCE         0x0004          /* stop after 32 steps */

typedef struct FWRumblePattern
{
    u32     flags;                      /* +0x00 */
    int     step;                       /* +0x04: 0..31 */
    int     pattern;                    /* +0x08 */
}
FWRumblePattern;

extern const u32 fwRumblePatterns[];        /* 0x02330198 */

void            rumble_pattern_resume(void);
void            rumble_pattern_pause(void);
void            rumble_pattern_stop(void);
void            rumble_pattern_start(int pattern, BOOL once);
void            rumble_pattern_update(void);
void            rumble_pattern_init(void);

static volatile FWRumblePattern sRumblePattern;             /* 0x023555DC */

/*---------------------------------------------------------------------------*
  Name:         rumble_pattern_resume .. rumble_pattern_stop

  Description:  resume, pause, stop the pattern.

  Original:     0x0232690C, 0x0232691C, 0x02326934
 *---------------------------------------------------------------------------*/
void rumble_pattern_resume(void)
{
    sRumblePattern.flags &= ~FW_RUMBLE_PATTERN_PAUSE;
}

void rumble_pattern_pause(void)
{
    sRumblePattern.flags |= FW_RUMBLE_PATTERN_PAUSE;
    rumble_set(0);
}

void rumble_pattern_stop(void)
{
    sRumblePattern.flags &= ~FW_RUMBLE_PATTERN_ON;
    rumble_set(0);
}

/*---------------------------------------------------------------------------*
  Name:         rumble_pattern_start

  Description:  starts a pattern (restarted when nothing runs or when a
                different one-shot pattern is asked).

  Original:     0x0232694C
 *---------------------------------------------------------------------------*/
void rumble_pattern_start(int pattern, BOOL once)
{
    if ((once && sRumblePattern.pattern != pattern) || (sRumblePattern.flags & FW_RUMBLE_PATTERN_ON) != FW_RUMBLE_PATTERN_ON)
    {
        sRumblePattern.step = 0;
        sRumblePattern.flags |= FW_RUMBLE_PATTERN_ON;
    }
    if (once)
    {
        sRumblePattern.flags |= FW_RUMBLE_PATTERN_ONCE;
    }
    else
    {
        sRumblePattern.flags &= ~FW_RUMBLE_PATTERN_ONCE;
    }
    sRumblePattern.pattern = pattern;
}

/*---------------------------------------------------------------------------*
  Name:         rumble_pattern_update

  Description:  per-frame step of the pattern.

  Original:     0x0232699C
 *---------------------------------------------------------------------------*/
void rumble_pattern_update(void)
{
    if ((sRumblePattern.flags & FW_RUMBLE_PATTERN_ON) == FW_RUMBLE_PATTERN_ON && (sRumblePattern.flags & FW_RUMBLE_PATTERN_PAUSE) != FW_RUMBLE_PATTERN_PAUSE)
    {
        rumble_set((u16)((fwRumblePatterns[sRumblePattern.pattern] >> sRumblePattern.step) & 1));
        sRumblePattern.step++;
        if (sRumblePattern.step >= 32 && (sRumblePattern.flags & FW_RUMBLE_PATTERN_ONCE) == FW_RUMBLE_PATTERN_ONCE)
        {
            rumble_pattern_stop();
        }
        else
        {
            sRumblePattern.step %= 32;
        }
    }
    else
    {
        rumble_set(0);
    }
}

/*---------------------------------------------------------------------------*
  Name:         rumble_pattern_init

  Description:  initializes the vibration pattern and the Rumble Pak access.

  Original:     0x02326A10
 *---------------------------------------------------------------------------*/
void rumble_pattern_init(void)
{
    MI_CpuFill8((void *)&sRumblePattern, 0, sizeof(sRumblePattern));
    rumble_init();
}
