/*
 * fw_boot.h  --  ARM7 boot sequence of the firmware (Part 2, interface).
 *
 * Groups the start-up code (crt0), the main initialisation, the service
 * loop driven by the boot requests (PXI tags 1 and 2) and the hand-over
 * clean-up. The runtime (OS_, SVC_, MIi_, PXI_) is provided by the
 * clean-room runtime of src/arm7/rt/ (fw_os.h).
 *
 * Behaviour reference: kameware/docs/spec/03_arm7_boot.md, kameware/docs/spec/05_pxi_shared_memory.md.
 */
#ifndef FW_BOOT_H
#define FW_BOOT_H

#include "fw_os.h"
#include "fw_hw.h"

/* ARM7 state word 0x027FF884 (kameware/docs/spec/01_overview.md section 5). */
enum {
    BOOT_ST_IDLE       = 2,   /* takes the pending request                    */
    BOOT_ST_WAIT_GO    = 3,   /* waits for ARM9_GO, then card load or idle    */
    BOOT_ST_LOAD_CARD  = 4,   /* BIOS card loader, once per frame             */
    BOOT_ST_LOAD_PARTS = 5,   /* reads parts 3 + 4                            */
    BOOT_ST_HANDOVER   = 6,   /* waits for ARM9 state 7, then hand-over       */
    BOOT_ST_LOADED     = 7,   /* parts loaded; behaves as IDLE                */
    BOOT_ST_START_GUI  = 8,   /* starts Part 4 (gui_Startup)                  */
    BOOT_ST_AGB_MODE   = 9    /* waits for ARM9 state 9, then GBA switch      */
};

/* Autoload table built by the linker (spec 03 section 3.2 step 4). */
typedef struct {
    u32 *runAddress;    /* section run address                  */
    u32  copySize;      /* bytes copied from the image          */
    u32  bssSize;       /* bytes zeroed after the copied data   */
} BootAutoloadEntry;

typedef struct {
    const BootAutoloadEntry *first;
    const BootAutoloadEntry *last;      /* end sentinel                   */
    const u32               *imageData; /* data following Part 2's code   */
    u32                     *staticBssStart;
    u32                     *staticBssEnd;
} BootAutoloadTable;

/* ---- Library inits called by NitroSpMain (argument = thread priority) ---- */
void SPI_Init(u32 priority);
void SND_Init(u32 priority);
void RTC_Init(u32 priority);

/* ---- Boot API ---- */
void  boot_Start(void);                      /* crt0 (_start)                  */
void  boot_DoAutoload(void);                 /* crt0 autoload + .bss           */
void  boot_DetectMainMemorySize(void);       /* 4 MB / 8 MB probe              */
void  boot_GetBiosProcs(void);               /* SWI 0x1D procedures            */
void  boot_EnterAgbMode(void);               /* GBA-mode routine (ARM, copied) */
void  boot_Arm7Finalize(void);               /* hand-over hardware clean-up    */
void  boot_LoadGuiCode(void);                /* parts 3 + 4                    */
void  boot_LoadGuiData(void);                /* part 5                         */
void  boot_ClearUnusedRam(void);             /* RAM around the card ARM9 image */
void  boot_RequestHandOver(void);            /* tag-1 hand-over callback       */
void  boot_PxiSystemCallback(u32 tag, u32 data, BOOL err); /* tag-2 requests   */
void  boot_SetStatusFlag(u32 flags);         /* locked OR into the status word */
void  NitroSpMain(void);                     /* main entry point (Thumb)       */

#endif /* FW_BOOT_H */
