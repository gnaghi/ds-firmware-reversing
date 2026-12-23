/*
 * pad.c  --  X/Y buttons, hinge and debug button sampling
 *            (clean-room reimplementation).
 *
 * Behaviour reference: kameware/docs/spec/03_arm7_boot.md section 3.9.
 * Every 4 ms: select GPIO mode in RCNT, read EXTKEYIN and publish the
 * halfword at 0x027FFFA8 that the ARM9 merges with KEYINPUT.
 */

#include "fw_os.h"

#define FW_REG_RCNT             (*(vu16 *)0x04000134)
#define FW_REG_EXTKEYIN         (*(vu16 *)0x04000136)
#define FW_RCNT_MODE_MASK       0xC000
#define FW_RCNT_MODE_GPIO       0x8000

#define FW_SHARED_XY_BUTTONS    (*(vu16 *)0x027FFFA8)

/* EXTKEYIN input bits. */
#define FW_EXTKEY_X             0x0001
#define FW_EXTKEY_Y             0x0002
#define FW_EXTKEY_DEBUG         0x0008
#define FW_EXTKEY_HINGE_CLOSED  0x0080

/* Published bits. */
#define FW_PAD_X                0x0400
#define FW_PAD_Y                0x0800
#define FW_PAD_DEBUG            0x2000
#define FW_PAD_FOLD             0x8000

#define FW_PAD_SAMPLING_PERIOD_MS  4

/* Original: PADi_XYButton_Callback @ 0x038020A4 */
static void PADi_XYButtonCallback(void)
{
    u16 extKeys;
    u16 published = 0;

    FW_REG_RCNT = (u16)((FW_REG_RCNT & ~FW_RCNT_MODE_MASK) | FW_RCNT_MODE_GPIO);
    extKeys = FW_REG_EXTKEYIN;

    if (extKeys & FW_EXTKEY_X)
        published |= FW_PAD_X;                  /* 0 = pressed */
    if (extKeys & FW_EXTKEY_Y)
        published |= FW_PAD_Y;
    if (extKeys & FW_EXTKEY_DEBUG)
        published |= FW_PAD_DEBUG;
    if (extKeys & FW_EXTKEY_HINGE_CLOSED)
        published |= FW_PAD_FOLD;

    FW_SHARED_XY_BUTTONS = published;
}

/* Original: PAD_InitXYButton @ 0x038020DC (named OSi_StartTickPeriodicAlarm) */
void PAD_InitXYButton(void)
{
    static BOOL sPadInited;

    if (sPadInited)
        return;                                 /* refuses to start twice */
    sPadInited = TRUE;

    /* First sample now, so 0x027FFFA8 is valid before the first period. */
    PADi_XYButtonCallback();

    /* TODO (spec 03 section 3.9): arm a periodic OS alarm calling
     * PADi_XYButtonCallback every FW_PAD_SAMPLING_PERIOD_MS ms (first expiry
     * 4 ms after this call) once the runtime alarm service (rt/os_tick.c)
     * exists. */
}
