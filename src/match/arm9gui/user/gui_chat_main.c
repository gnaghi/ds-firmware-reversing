/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_chat_main.c

  PictoChat application loop: start-up (sub screen BGs, key repeat,
  expanded heap, wireless), modes 1 (room list) and 2 (chat room), each run
  as fade in, update, fade out; power callbacks.

  Original functions: 0x02363A00 .. 0x02363C97 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_chat_main.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define CHAT_MODE_ROOMS     1
#define CHAT_MODE_ROOM      2

#define CHAT_PHASE_IDLE     0
#define CHAT_PHASE_IN       1
#define CHAT_PHASE_UPDATE   2
#define CHAT_PHASE_OUT      3

#define CHAT_REPEAT_KEYS    (PAD_BUTTON_A | PAD_BUTTON_B | PAD_KEY_RIGHT | PAD_KEY_LEFT | PAD_KEY_UP | \
                             PAD_KEY_DOWN | PAD_BUTTON_R | PAD_BUTTON_L)

extern void     VBlankIntr(void);

void            chat_wake(void);
void            chat_sleep(void);
void            chat_init(void);
BOOL            chat_is_running(void);
int            *chat_get_room(void);
void            chat_main(void);

static int      sMode;                  /* 0x0237D04C */
static int      sPhase;                 /* 0x0237D050 */
static int      sNext;                  /* 0x0237D054: mode to start */
static int      sRoom;                  /* 0x0237D058: room chosen */

/*---------------------------------------------------------------------------*
  Name:         chat_wake

  Description:  power button callback: "end PictoChat?" pop-up.

  Original:     0x02363A00
 *---------------------------------------------------------------------------*/
void chat_wake(void)
{
    rooms_ask_end();
}

/*---------------------------------------------------------------------------*
  Name:         chat_sleep

  Description:  back to the room list.

  Original:     0x02363A08
 *---------------------------------------------------------------------------*/
void chat_sleep(void)
{
    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);
    chat_rooms_init();
    log_bar_out();
    sNext = 0;
    sMode = CHAT_MODE_ROOMS;
    sPhase = CHAT_PHASE_IN;
    net_reset(0);
    wm_shutdown();
}

/*---------------------------------------------------------------------------*
  Name:         chat_init

  Description:  start-up.

  Original:     0x02363A5C
 *---------------------------------------------------------------------------*/
void chat_init(void)
{
    input_init();
    repeat_set_keys(CHAT_REPEAT_KEYS);
    gui_heap_init();
    rumble_pattern_resume();
    chat_sound_init();
    G2S_SetBG0Offset(17, 25);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_512x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800,
                      GX_BG_CHARBASE_0x10000, GX_BG_EXTPLTT_01);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1800,
                      GX_BG_CHARBASE_0x08000, GX_BG_EXTPLTT_01);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2000,
                          GX_BG_CHARBASE_0x18000);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2800,
                          GX_BG_CHARBASE_0x04000);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(0);
    G2S_SetBG2Priority(1);
    G2S_SetBG3Priority(2);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0);
    log_init_screen();
    room_init_board();
    board_set_offsets();
    log_add_system_message(msg_get(10), 19);
    MI_CpuFill8(&sRoom, 0, sizeof(sRoom));
    net_init();
}

/*---------------------------------------------------------------------------*
  Name:         chat_is_running, chat_get_room

  Original:     0x02363B4C, 0x02363B60
 *---------------------------------------------------------------------------*/
BOOL chat_is_running(void)
{
    if (sPhase == CHAT_PHASE_UPDATE)
    {
        return TRUE;
    }
    return FALSE;
}

int *chat_get_room(void)
{
    return &sRoom;
}

/*---------------------------------------------------------------------------*
  Name:         chat_main

  Description:  main loop of PictoChat (does not return).

  Original:     0x02363B68
 *---------------------------------------------------------------------------*/
void chat_main(void)
{
    BOOL    done;

    sNext = CHAT_MODE_ROOMS;
    sMode = 0;
    sPhase = CHAT_PHASE_IDLE;
    OS_SetIrqFunction(OS_IE_V_BLANK, VBlankIntr);
    power_set_sleep_callback(chat_sleep);
    power_set_wake_callback(chat_wake);
    chat_init();
    SVC_WaitVBlankIntr();
    for (;;)
    {
        obj_begin_frame();
        input_update();
        repeat_update();
        if (sNext != 0 && sPhase == CHAT_PHASE_IDLE)
        {
            sMode = sNext;
            switch (sNext)
            {
            case CHAT_MODE_ROOMS:
                chat_rooms_init();
                log_update();
                break;
            case CHAT_MODE_ROOM:
                chat_room_init();
                break;
            }
            sNext = 0;
            sPhase = CHAT_PHASE_IN;
        }
        else
        {
            switch (sPhase)
            {
            case CHAT_PHASE_IN:
                switch (sMode)
                {
                case CHAT_MODE_ROOMS:
                    done = chat_rooms_enter();
                    break;
                case CHAT_MODE_ROOM:
                    done = chat_room_enter();
                    break;
                }
                if (done)
                {
                    sPhase = CHAT_PHASE_UPDATE;
                }
                break;
            case CHAT_PHASE_UPDATE:
                switch (sMode)
                {
                case CHAT_MODE_ROOMS:
                    sNext = chat_rooms_run();
                    break;
                case CHAT_MODE_ROOM:
                    sNext = chat_room_run();
                    break;
                }
                if (sNext)
                {
                    sPhase = CHAT_PHASE_OUT;
                }
                break;
            case CHAT_PHASE_OUT:
                switch (sMode)
                {
                case CHAT_MODE_ROOMS:
                    done = chat_rooms_leave();
                    break;
                case CHAT_MODE_ROOM:
                    done = chat_room_leave();
                    break;
                }
                if (done)
                {
                    sPhase = CHAT_PHASE_IDLE;
                }
                break;
            }
        }
        obj_end_frame();
        label_list_transfer(label_get_main_list());
        label_list_transfer(label_get_sub_list());
        system_update();
        chat_sound_update();
        if (sMode == CHAT_MODE_ROOM)
        {
            chat_room_vram_update();
        }
        obj_vblank_transfer();
    }
}
