/* nioufw-arm */
/*---------------------------------------------------------------------------*
  Project:  nioufw - phase 1 matching reconstruction
  File:     gui_main.c

  ARM7 GUI part (Part 4) start-up. Part 4 is the main-memory load segment
  (run address 0x02300200) of the ARM7 program whose WRAM segment is the
  ARM7 boot (Part 2); the boot jumps to gui_Startup once the part is loaded.
  ARM code. Modelled on the NitroSDK ARM7 component main (mongoose
  main.c: InitializeAllocateSystem, WM_sp_init), older form.
 *---------------------------------------------------------------------------*/
/* the firmware WM (see sdk/include/wmsp_private.h) */
#define NIOUFW_WM_OLD

#include    <nitro_sp.h>
#include    <nitro/wm/ARM7/wm_sp.h>
#include    "WlLib.h"

/*---------------------------------------------------------------------------*
    Constants
 *---------------------------------------------------------------------------*/
#define GUI_HEAP_ARENA          OS_ARENA_WRAM_SUBPRIV

#define GUI_WL_STACK_SIZE       0x600
#define GUI_WL_PRIORITY         10
#define GUI_WL_DMA_MAX_SIZE     0x40
#define GUI_WL_CAM_SIZE         0x1C0

#define GUI_WM_DMA_NO           3
#define GUI_WM_IND_PRIORITY     9
#define GUI_WM_REQ_PRIORITY     11

/* status flag raised in the ARM7 boot once the GUI part runs */
#define FW_STATUS_ARM7_GUI_STARTED      0x40000000

/*---------------------------------------------------------------------------*
    External symbols
 *---------------------------------------------------------------------------*/
/* .bss of this load segment (linker-defined) */
extern u8 SDK_STATIC_BSS_START[];
extern u8 SDK_STATIC_BSS_SIZE[];

/* ARM7 boot (Part 2), reached through linker veneers */
void    boot_SetStatusFlag(u32 flags);

/*---------------------------------------------------------------------------*
    Static variables
 *---------------------------------------------------------------------------*/
static u8  guiWlCam[GUI_WL_CAM_SIZE];
static u32 guiWlStack[GUI_WL_STACK_SIZE / sizeof(u32)];
static u8  guiWlWork[1];

/*---------------------------------------------------------------------------*
    Internal functions
 *---------------------------------------------------------------------------*/
static OSHeapHandle InitializeAllocateSystem(void);
void    gui_Startup(void);

/*---------------------------------------------------------------------------*
  Name:         InitializeAllocateSystem

  Description:  Initializes the memory allocation system on the WRAM
                sub-private arena.

  Arguments:    None.

  Returns:      Heap handle.

  Original:     0x02300200
 *---------------------------------------------------------------------------*/
static OSHeapHandle InitializeAllocateSystem(void)
{
    void   *tempLo;
    void   *arenaHi;
    OSHeapHandle heapHandle;

    arenaHi = OS_GetArenaHi(GUI_HEAP_ARENA);
    tempLo = OS_InitAlloc(GUI_HEAP_ARENA, OS_GetArenaLo(GUI_HEAP_ARENA), arenaHi, 1);
    OS_SetArenaLo(GUI_HEAP_ARENA, tempLo);
    arenaHi = OS_GetArenaHi(GUI_HEAP_ARENA);
    heapHandle = OS_CreateHeap(GUI_HEAP_ARENA, OS_GetArenaLo(GUI_HEAP_ARENA), arenaHi);
    if (heapHandle < 0)
    {
        OS_Panic("ARM7: Fail to create heap.\n");
    }
    (void)OS_SetCurrentHeap(GUI_HEAP_ARENA, heapHandle);
    return heapHandle;
}

/*---------------------------------------------------------------------------*
  Name:         gui_Startup

  Description:  Entry of the GUI part: clears its .bss, starts the wireless
                (WL driver + WM) and tells the ARM7 boot that the part runs.

  Arguments:    None.

  Returns:      None.

  Original:     0x023002EC
 *---------------------------------------------------------------------------*/
void gui_Startup(void)
{
    WlInit  wlInit;
    WmInit  wmInit;

    if ((u32)SDK_STATIC_BSS_SIZE != 0)
    {
        SVC_CpuClearFast(0, SDK_STATIC_BSS_START, (u32)SDK_STATIC_BSS_SIZE);
    }

    wlInit.workingMemAdrs = (u32)guiWlWork;
    wlInit.stack = guiWlStack + GUI_WL_STACK_SIZE / sizeof(u32);
    wlInit.stacksize = GUI_WL_STACK_SIZE;
    wlInit.priority = GUI_WL_PRIORITY;
    wlInit.heapType = 0;
    wlInit.heapFunc.os.id = GUI_HEAP_ARENA;
    wlInit.heapFunc.os.heapHandle = InitializeAllocateSystem();
    wlInit.camAdrs = guiWlCam;
    wlInit.camSize = GUI_WL_CAM_SIZE;
    wmInit.dmaNo = GUI_WM_DMA_NO;
    wlInit.dmaMaxSize = GUI_WL_DMA_MAX_SIZE;
    wmInit.indPrio = GUI_WM_IND_PRIORITY;
    wmInit.reqPrio = GUI_WM_REQ_PRIORITY;
    WM_sp_init(&wlInit, &wmInit);

    boot_SetStatusFlag(FW_STATUS_ARM7_GUI_STARTED);
}
