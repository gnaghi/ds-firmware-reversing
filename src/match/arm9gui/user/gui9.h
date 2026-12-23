/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui9.h

  Private declarations shared by the firmware-specific units of the ARM9 GUI
  (src/match/arm9gui/user). The GUI is linked with the ARM9 boot (one link,
  run address 0x02358B20): it calls the boot functions directly, their
  declarations and shared types come from src/match/arm9boot/user.
 *---------------------------------------------------------------------------*/
#ifndef GUI9_H_
#define GUI9_H_

#include "fw_boot9.h"
#include "boot_obj.h"

/* FWBootParts.settingsBad: set by settings_repair (ARM9 boot) when the settings were reset to
   their defaults, cleared once a setting is saved */
#define FW_BOOT_SETTINGS_BAD        (*(vu32 *)(HW_RED_RESERVED + 0x64))

/* screen position */
typedef struct GUIPoint
{
    s16         x;
    s16         y;
}
GUIPoint;

/* slide of a screen part: y decreasing towards 0, x for the arrows */
typedef struct GUISlide
{
    fx32        y;
    int         x;
}
GUISlide;

/* gui_autoboot.c: sliding screen parts and arrows shared by the setting screens */

/* gui_calib.c */

/* callback of the characters dropped from the software keyboard (gui_keyboard.c) */
typedef void (*KbdReleaseCallback) (void *arg, u16 character, int x, int y);

/* screen state machine of gui_main / gui_screen_dispatch */
typedef struct GUIState
{
    int         cur;                    /* current screen */
    int         next;                   /* requested screen, 0: none */
    int         phase;                  /* 0 idle, 1 enter, 2 run, 3 leave */
}
GUIState;

/* ARM9 boot functions declared by the GUI with other types than their definitions (the original
   GUI units call them so: an int index, not a u16) */
extern void     label_set_item(FWLabel *label, void *textTable, int itemIndex);
extern void     label_add_item(FWLabelList *list, FWLabel *label, void *textTable, int itemIndex);
/* the copy of the user message leaves its address in r0 (void in boot_string.c) */
extern const u16 *settings_copy_message(void);

#include "gui_api.h"            /* real prototypes of the public functions of the GUI */

#endif /* GUI9_H_ */
