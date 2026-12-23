/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_input.c

  Input of the ARM9 boot: keys (trigger, press, release, key repeat), touch
  panel (touch state and position), touch tracking over a set of rectangles.

  Original functions: 0x0232405C .. 0x023243E3 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_input.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

/* touch states (FWInput.tpState) */
#define FW_TP_NONE      0
#define FW_TP_DOWN      1                  /* touched this frame */
#define FW_TP_HOLD      2
#define FW_TP_UP        3                  /* released this frame */

/* input state at 0x02333D84 */
typedef struct FWInput
{
    u32     repeat;                     /* +0x00: frames the repeat keys are held */
    u16     trigger;                    /* +0x04 */
    u16     press;                      /* +0x06 */
    u16     release;                    /* +0x08 */
    u16     repeatMask;                 /* +0x0A */
    TPData  tpLast;                     /* +0x0C */
    u16     tpX;                        /* +0x14 */
    u16     tpY;                        /* +0x16 */
    u32     tpFrames;                   /* +0x18: frames the touch is held */
    int     tpState;                    /* +0x1C */
    u16     tpTouch;                    /* +0x20 */
    u16     pad22;
    BOOL    tpEnable;                   /* +0x24 */
}
FWInput;


void            input_forget_keys(int key);
void            input_disable_touch(void);
void            input_enable_touch(void);
u32             input_get_repeat_frames(void);
void            input_set_repeat_mask(u16 mask);
u32             input_get_touch_frames(void);
u16             input_get_touch_y(void);
u16             input_get_touch_x(void);
int             input_get_touch_state(void);
u16             input_is_touching(void);
int             input_key_released(int mask);
int             input_key_held(int mask);
int             input_key_triggered(int mask);
void            input_update(void);
void            input_init(void);
void            input_clear(void);
int             touch_button_frame(FWTouch *touch, int id);
BOOL            touch_repeat(FWTouch *touch, int id);
BOOL            input_key_repeat(int mask);
int             touch_get_state(FWTouch *touch, int id);
BOOL            touch_just_pressed(FWTouch *touch, int id);
BOOL            touch_clicked(FWTouch *touch, int id);
void            touch_update(FWTouch *touch, void *rects);
void            touch_reset(FWTouch *touch);

static FWInput  sInput;                 /* 0x02333D84 */

/*---------------------------------------------------------------------------*
  Name:         input_forget_keys

  Description:  forgets keys until they are pressed again.

  Original:     0x0232405C
 *---------------------------------------------------------------------------*/
void input_forget_keys(int key)
{
    u16     mask = (u16)key;

    sInput.press &= ~mask;
    sInput.trigger &= ~mask;
    sInput.release &= ~mask;
}

/*---------------------------------------------------------------------------*
  Name:         input_disable_touch .. input_key_triggered

  Description:  accessors of the input state.

  Original:     0x0232407C .. 0x02324111
 *---------------------------------------------------------------------------*/
void input_disable_touch(void)
{
    sInput.tpEnable = FALSE;
}

void input_enable_touch(void)
{
    sInput.tpEnable = TRUE;
}

u32 input_get_repeat_frames(void)
{
    return sInput.repeat;
}

void input_set_repeat_mask(u16 mask)
{
    sInput.repeatMask = mask;
}

u32 input_get_touch_frames(void)
{
    return sInput.tpFrames;
}

u16 input_get_touch_y(void)
{
    return sInput.tpY;
}

u16 input_get_touch_x(void)
{
    return sInput.tpX;
}

int input_get_touch_state(void)
{
    return sInput.tpState;
}

u16 input_is_touching(void)
{
    return sInput.tpTouch;
}

int input_key_released(int mask)
{
    return sInput.release & mask;
}

int input_key_held(int mask)
{
    return sInput.press & mask;
}

int input_key_triggered(int mask)
{
    return sInput.trigger & mask;
}

/*---------------------------------------------------------------------------*
  Name:         input_update

  Description:  reads the keys and the touch panel (once per frame).

  Original:     0x02324118
 *---------------------------------------------------------------------------*/
void input_update(void)
{
    TPData  raw;
    TPData  tp;
    u16     keys = PAD_Read();
    u32     change = (u32)(keys ^ sInput.press);

    sInput.trigger = (u16)(keys & change);
    sInput.release = (u16)(~keys & change);
    sInput.press = keys;
    if (sInput.press & sInput.repeatMask)
    {
        sInput.repeat++;
    }
    else
    {
        sInput.repeat = 0;
    }

    if (sInput.tpEnable)
    {
        do
        {
            TP_RequestSamplingAsync();
        }
        while (TP_WaitRawResult(&raw));
        TP_GetCalibratedPoint(&tp, &raw);
        if (tp.validity)
        {
            tp = sInput.tpLast;
            tp.touch = 0;
        }
        if (tp.touch != sInput.tpLast.touch)
        {
            sInput.tpState = tp.touch ? FW_TP_DOWN : FW_TP_UP;
            sInput.tpFrames = 0;
        }
        else if (tp.touch)
        {
            sInput.tpState = FW_TP_HOLD;
            sInput.tpFrames++;
        }
        else
        {
            sInput.tpState = FW_TP_NONE;
        }
        if (tp.touch)
        {
            sInput.tpX = tp.x;
            sInput.tpY = tp.y;
        }
        sInput.tpTouch = tp.touch;
        sInput.tpLast = tp;
    }
}

/*---------------------------------------------------------------------------*
  Name:         input_init

  Description:  clears the input state and enables the touch panel.

  Original:     0x02324218
 *---------------------------------------------------------------------------*/
void input_init(void)
{
    input_clear();
    sInput.tpEnable = TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         input_clear

  Description:  clears the input state.

  Original:     0x02324230
 *---------------------------------------------------------------------------*/
void input_clear(void)
{
    MI_CpuClearFast(&sInput, sizeof(sInput));
}

/*---------------------------------------------------------------------------*
  Name:         touch_button_frame

  Description:  frame of the button graphics for the touch state of id.

  Original:     0x0232424C
 *---------------------------------------------------------------------------*/
int touch_button_frame(FWTouch *touch, int id)
{
    switch (touch_get_state(touch, id))
    {
    case 0:
    case 1:
        return 3;
    case 2:
        return 15;
    }
    return 2;
}

/*---------------------------------------------------------------------------*
  Name:         touch_repeat

  Description:  TRUE when id is touched, then every 10 frames after 30.

  Original:     0x02324274
 *---------------------------------------------------------------------------*/
BOOL touch_repeat(FWTouch *touch, int id)
{
    if (touch_just_pressed(touch, id)
        || (touch_get_state(touch, id) == 1 && input_get_touch_frames() > 30 && (input_get_touch_frames() - 30) % 10 == 0))
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         input_key_repeat

  Description:  TRUE when a key is pressed, then every 10 frames after 30.

  Original:     0x023242B8
 *---------------------------------------------------------------------------*/
BOOL input_key_repeat(int mask)
{
    if (input_key_triggered(mask)
        || (input_key_held(mask) && input_get_repeat_frames() > 30 && (input_get_repeat_frames() - 30) % 10 == 0))
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         touch_get_state

  Description:  touch state of id, -1 when id is not the touched rectangle.

  Original:     0x023242F4
 *---------------------------------------------------------------------------*/
int touch_get_state(FWTouch *touch, int id)
{
    int     state = -1;

    if (touch->pressedRect == id)
    {
        state = (int)touch->state;
    }
    return state;
}

/*---------------------------------------------------------------------------*
  Name:         touch_just_pressed

  Description:  TRUE when id has just been touched.

  Original:     0x02324304
 *---------------------------------------------------------------------------*/
BOOL touch_just_pressed(FWTouch *touch, int id)
{
    if (touch->state == FW_TOUCH_DOWN && touch->pressedRect == id)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         touch_clicked

  Description:  TRUE when id has just been released inside (clicked).

  Original:     0x02324318
 *---------------------------------------------------------------------------*/
BOOL touch_clicked(FWTouch *touch, int id)
{
    if (touch->state == FW_TOUCH_CLICKED && touch->currentRect == id)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         touch_update

  Description:  tracks the touch over the rectangles: pressedRect = rectangle
                touched first, currentRect = rectangle under the pen, state =
                FW_TOUCH_* (down, held inside / outside, clicked, none).

  Original:     0x0232432C
 *---------------------------------------------------------------------------*/
void touch_update(FWTouch *touch, void *rects)
{
    u16     x = input_get_touch_x();
    u16     y = input_get_touch_y();

    if (input_get_touch_state() == FW_TP_DOWN)
    {
        touch->pressedRect = touch->currentRect = (u32)rect_table_hit_test(rects, x, y);
        touch->state = touch->pressedRect != FW_TOUCH_NONE ? FW_TOUCH_DOWN : FW_TOUCH_NONE;
    }
    else if (touch->pressedRect != FW_TOUCH_NONE && input_get_touch_state() == FW_TP_HOLD)
    {
        touch->currentRect = (u32)rect_table_hit_test(rects, x, y);
        touch->state = touch->pressedRect == touch->currentRect ? FW_TOUCH_HELD_IN : FW_TOUCH_HELD_OUT;
    }
    else if (touch->pressedRect != FW_TOUCH_NONE && input_get_touch_state() == FW_TP_UP)
    {
        touch->currentRect = (u32)rect_table_hit_test(rects, x, y);
        touch->state = touch->pressedRect == touch->currentRect ? FW_TOUCH_CLICKED : FW_TOUCH_HELD_OUT;
    }
    else
    {
        touch_reset(touch);
    }
}

/*---------------------------------------------------------------------------*
  Name:         touch_reset

  Description:  forgets the tracked touch.

  Original:     0x023243D8
 *---------------------------------------------------------------------------*/
void touch_reset(FWTouch *touch)
{
    touch->pressedRect = FW_TOUCH_NONE;
    touch->currentRect = FW_TOUCH_NONE;
    touch->state = FW_TOUCH_NONE;
}
