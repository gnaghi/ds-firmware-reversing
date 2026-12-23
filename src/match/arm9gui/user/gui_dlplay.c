/* nioufw-flags: -opt space */
/* nioufw-include-local: ../sdk/libmb_old/include */
/* nioufw-include-local: ../sdk/libwm_old/include */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_dlplay.c

  DS Download Play: application loop, list of the games offered by the
  nearby consoles, event queue between the wireless callbacks and the loop.

  Original functions: 0x02367528 .. 0x02369487 (Thumb), in progress.
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_dlplay.c --asm
 *---------------------------------------------------------------------------*/

#define NIOUFW_WM_OLD   /* WM and MB libraries of the firmware (sdk/libwm_old, sdk/libmb_old) */
#include "gui9.h"

#define EVENT_QUEUE_SIZE    4
#define EVENT_NONE          (-1)

#define FW_BOOT_LOGO        ((const u16 *)(HW_ROM_HEADER_BUF + 0xC0))
#define DL_DOT_CHAR         0xE020      /* first of the 8 waiting dot pictures */
#define DL_GAME_SIZE        0x588       /* game info received from a parent */
#define DL_GAME_FLAGS(status)       (*(const u16 *)((status) + 2))  /* games received */
#define DL_GAME_INFO(status, game)  ((status) + 16 + (game) * DL_GAME_SIZE)
#define DL_INFO_LINK_LEVEL(info)    (*(const u16 *)((info) + 0x584))  /* signal level of the parent, 0-3 */

#define DL_BUTTON_A         0           /* buttons of the button bar */
#define DL_BUTTON_B         1

/* states of the application */
#define DL_STATE_NONE           (-1)
#define DL_STATE_FADE_IN        0
#define DL_STATE_START_CHILD    1
#define DL_STATE_WAIT_INIT      2
#define DL_STATE_SEARCH         3
#define DL_STATE_GAME_LIST      4
#define DL_STATE_CONFIRM        5
#define DL_STATE_CONNECT        6
#define DL_STATE_REQUEST        7
#define DL_STATE_DOWNLOAD       8
#define DL_STATE_DOWNLOAD_DONE  9
#define DL_STATE_WAIT_BOOT      10
#define DL_STATE_FADE_OUT       11
#define DL_STATE_BOOT_WAIT      12
#define DL_STATE_BOOT           13
#define DL_STATE_ERROR          14
#define DL_STATE_MEMBER_FULL    15      /* entered as DL_STATE_ERROR */
#define DL_STATE_CANCELLED      16      /* entered as DL_STATE_ERROR */
#define DL_STATE_QUIT_CONFIRM   17
#define DL_STATE_POWER_OFF      18
#define DL_STATE_LID_CLOSED     19
#define DL_STATE_POWER_CONFIRM  20
#define DL_STATE_CHANGE         21      /* enters nextState */

/* events posted by the multiboot child callback */
#define DL_EVENT_INIT_COMPLETE  0
#define DL_EVENT_CONNECTED      1
#define DL_EVENT_CONNECT_FAILED 2
#define DL_EVENT_ACCEPTED       3
#define DL_EVENT_REFUSED        4
#define DL_EVENT_MEMBER_FULL    5
#define DL_EVENT_CANCELLED      6
#define DL_EVENT_DISCONNECTED   7
#define DL_EVENT_RECV_COMPLETE  8
#define DL_EVENT_BOOT_READY     9
#define DL_EVENT_ERROR          10

/* waiting animation of the "searching" message */
typedef struct DLDots
{
    int         frame;                  /* +0x00 */
    int         dot;                    /* +0x04: picture 0-7 */
    int         dirty;                  /* +0x08: labels to place again */
    FWLabel     label[2];               /* +0x0C */
}
DLDots;

#define DL_GAMES_MAX        16
#define DL_VIEWS            4           /* games shown at once (icons in OBJ VRAM) */
#define DL_LIST_ROWS        3
#define DL_ROW_HIDDEN_ABOVE (-4 << FX32_SHIFT << 4)
#define DL_ROW_HIDDEN_BELOW (8 << FX32_SHIFT << 4)

/* list modes */
#define DL_LIST_IDLE        0
#define DL_LIST_SCROLL      1
#define DL_LIST_REMOVE      2

/* icon, title and parent name of a game shown, 0x2B4 bytes */
typedef struct DLGameView
{
    u32         chrOffset;              /* +0x000: OBJ characters of the icon */
    int         plttNo;                 /* +0x004 */
    int         used;                   /* +0x008 */
    int         loaded;                 /* +0x00C: icon to transfer */
    u8          iconChr[0x200];         /* +0x010 */
    u16         iconPltt[16];           /* +0x210 */
    FWLabel     label[3];               /* +0x230: title, parent, players */
}
DLGameView;

/* row of the list, 44 bytes */
typedef struct DLGameNode
{
    struct DLGameNode *next;            /* +0x00 */
    struct DLGameNode *prev;            /* +0x04 */
    DLGameView *view;                   /* +0x08: NULL when not shown */
    const u8   *info;                   /* +0x0C: game info received */
    fx32        targetY;                /* +0x10 */
    fx32        startY;                 /* +0x14 */
    fx32        y;                      /* +0x18 */
    int         game;                   /* +0x1C: index in the received games */
    int         row;                    /* +0x20 */
    int         used;                   /* +0x24 */
    int         removing;               /* +0x28 */
}
DLGameNode;

typedef struct DLNodeList
{
    DLGameNode *head;
    DLGameNode *tail;
}
DLNodeList;


/* list of the games offered, 0xDC8 bytes */
typedef struct DLGameList
{
    DLGameNode  nodes[DL_GAMES_MAX];    /* +0x000 */
    DLGameNode *head;                   /* +0x2C0 */
    DLGameNode *tail;                   /* +0x2C4 */
    int         count;                  /* +0x2C8 */
    FWRect     *rowRect;                /* +0x2CC: touch rectangle of a row */
    int         selected;               /* +0x2D0 */
    int         top;                    /* +0x2D4: first row shown */
    int         fadeStep;               /* +0x2D8 */
    FWTouch     touch;                  /* +0x2DC */
    int         arrowY[2];              /* +0x2E8: scroll arrows (0 shown) */
    int         cursorY;                /* +0x2F0 */
    int         mode;                   /* +0x2F4 */
    DLGameView  views[DL_VIEWS];        /* +0x2F8 */
}
DLGameList;

/* work of the application, 0x023897BC */
typedef struct DLWork
{
    const u8   *recvStatus;             /* +0x000: games received (MB) */
    MBUserInfo  user;                   /* +0x004: our name and color */
    u16         pad1A;
    DLGameList  list;                   /* +0x01C */
    DLDots      dots;                   /* +0xDE4 */
    int         state;                  /* +0xE48 */
    int         nextState;              /* +0xE4C */
    int         stateTimer;             /* +0xE50 */
    int         linkFrames;             /* +0xE54: frames since the link level was read */
    int         quit;                   /* +0xE58 */
    int         booting;                /* +0xE5C: screens faded out for the boot */
    int         bootable;               /* +0xE60: download checked and valid */
    int         connected;              /* +0xE64: download requested (link level read) */
    int         childActive;            /* +0xE68: multiboot child started */
    int         bootRequested;          /* +0xE6C: the parent asked us to boot */
    int         powerOff;               /* +0xE70: lid message shown */
    volatile int cancelling;            /* +0xE74: waiting for MB_COMM_CSTATE_CANCELLED */
    int         childEnded;             /* +0xE78 */
    volatile int initPending;           /* +0xE7C: waiting for MB_COMM_CSTATE_INIT_COMPLETE */
    FWSndHandle soundHandle;            /* +0xE80 */
}
DLWork;

/* events posted by the wireless callbacks, 0x0238A640 */
typedef struct DLEventQueue
{
    int         count;                  /* +0x00: events waiting */
    int         readIndex;              /* +0x04 */
    int         writeIndex;             /* +0x08 */
    int         events[EVENT_QUEUE_SIZE];   /* +0x0C */
}
DLEventQueue;

int             event_queue_peek(void);
int             event_queue_dequeue(void);
BOOL            queue_event(int event);
void            event_queue_reset(void);
void            dl_dots_update(void);
int             dl_signal_level(void);
void            dl_fill_user_info(MBUserInfo *user);
void            dl_draw(void);
void            dl_vblank(void);
void            dl_wake(void);
void            dl_sleep(void);
void            dl_main(void);
void            dl_init(void);

/* states of the application */
void            dl_change_state(DLWork *dl);
void            dl_state_power_confirm(DLWork *dl);
void            dl_state_lid_closed(DLWork *dl);
void            dl_state_power_off(DLWork *dl);
void            dl_state_quit_confirm(DLWork *dl);
void            dl_state_error(DLWork *dl);
void            dl_state_boot(DLWork *dl);
void            dl_state_boot_wait(DLWork *dl);
void            dl_state_fade_out(DLWork *dl);
void            dl_state_wait_boot(DLWork *dl);
void            dl_state_download_done(DLWork *dl);
void            dl_state_download(DLWork *dl);
void            dl_state_request(DLWork *dl);
void            dl_state_connect(DLWork *dl);
void            dl_state_confirm(DLWork *dl);
void            dl_state_game_list(DLWork *dl);
void            dl_state_search(DLWork *dl);
void            dl_state_wait_init(DLWork *dl);
void            dl_state_start_child(DLWork *dl);
void            dl_state_fade_in(DLWork *dl);
BOOL            dl_boot_brightness_step(DLWork *dl);
void            dl_cancel(void);
void            dl_end_child(void);
void            dl_child_state_callback(u32 status, void *arg);

/* multiboot child (libmb) */
/* firmware variant of the library (sdk/libmb_old): GGID given as two halves, MB_End returns the
   result, MB_IsEnd / MB_SetGameInfoRecvLock are firmware additions */
extern int      MB_StartChild(void);
extern void     MB_SetGameInfoRecvLock(BOOL lock);
extern void     MB_CommSetChildStateCallback(MBCommCStateCallbackFunc callback);
extern int      MB_CommDownloadRequest(int index);
extern BOOL     MB_CommStartDownload(void);
extern int      acsign_decrypt_info(void *hash, const void *info);
extern int      acsign_check_digest(void *hash, const void *info);

extern const u8 *MB_GetBeaconRecvStatusCopy(void);
extern void     gamelist_move_cursor(DLGameList *list);
extern void     gamelist_init(DLGameList *list);

extern void     top_show_banner(const u8 *banner);
BOOL            gamelist_choose(DLGameList *list);
int             gamelist_selected_game(DLGameList *list);
void            gamelist_draw(DLGameList *list);
void            gamelist_update(DLGameList *list, const u8 *const *recvStatus);
void            gamelist_move_cursor(DLGameList *list);
void            gamelist_unlink(DLGameList *list, DLNodeList *nodes, DLGameNode *node);
void            gamelist_append(DLGameList *list, DLNodeList *nodes, DLGameNode *node);
void            gamelist_clear_node(DLGameNode *node);
void            gamelist_remove_all(DLGameList *list);
void            gamelist_empty(DLGameList *list);
void            gamelist_init(DLGameList *list);
void            gamelist_reset_ui(DLGameList *list);
void            gamelist_vblank(DLGameList *list);
void            gamelist_remove_step(DLGameList *list);
void            gamelist_scroll_step(DLGameList *list);
void            gamelist_idle(DLGameList *list, const u8 *const *recvStatus);
BOOL            gamelist_place_rows(DLGameList *list);
void            gamelist_add_game(DLGameList *list, const u8 *const *recvStatus, int game);
void            gamelist_show_row(DLGameList *list, DLGameNode *node);
void            gamelist_update_players(DLGameList *list, const u8 *const *recvStatus);
void            gamelist_number_rows(DLGameList *list);
void            gamelist_keep_selection(DLGameList *list);
void            gamelist_keep_top(DLGameList *list);
DLGameNode     *gamelist_node_at(DLGameList *list, int row);
void            gamelist_cursor_step(DLGameNode *node, int *cursorY);
void            gamelist_cursor_reset(int *cursorY);
void            gamelist_arrows_step(int *arrowY, int top, int count);
void            gamelist_arrows_reset(int *arrowY);
extern const u8 gui_dl_label_item[3];   /* 0x02373460 */

/* GUI data (Part 5) */
extern FWRectTable gui_dl_rects;        /* 0x023A490C: touch rectangles of the list */
extern FWCellTbl gui_dl_cell_tbl;       /* 0x023A4F24: cells of the list */
extern FWTextTable gui_dl_texts;        /* 0x023A5958: text items */
extern u8 gui_bg_chr[];                 /* 0x023AE3A0: sub BG0 characters */
extern u8 gui_bg_chr_end[];             /* 0x023AFFA0 */
extern u8 gui_bg_scr[];                 /* 0x023B6B20: sub BG0 screen */
extern u8 gui_color_scr[];              /* 0x023B7320 */
extern u8 gui_bg_pltt[];                /* 0x023BBB20: BG palettes */
extern u8 gui_chat_bg_pltt[];           /* 0x023BBD20 */
extern u8 gui_obj_pltt[];               /* 0x023BC320: OBJ palettes */
extern u8 gui_obj_pltt_menu[];          /* 0x023BC520 */
extern u8 gui_color_pltt[];             /* 0x023BC720: palettes of the favorite colors */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8: OBJ */
extern FWCellTbl gui_logo_cell_tbl;     /* 0x023A54FC: cells */
extern FWCellData gui_logo_cells;       /* 0x023D3970: OBJ */

static const u16 sNoText[2] = { 0, 0 };    /* 0x023739E4 */
static const u16 sBlack = 0;            /* 0x02373464 */
static DLWork   sDL;                    /* 0x023897BC */
static volatile DLEventQueue sEventQueue;   /* 0x0238A640 */
static u16      sTgid;                  /* 0x0238A65C */
static u8       sBootInfo[0x14];        /* 0x0238A660 */
static u8       sDownloadInfo[0xE4];    /* 0x0238A674: MB_COMM_CSTATE_DLINFO_ACCEPTED */
static u8       sMbWork[0x6000];        /* 0x0238A758: multiboot child work */   /* 0x0238A640: also written by the wireless callbacks */

/*---------------------------------------------------------------------------*
  Name:         event_queue_peek

  Description:  next event without removing it.

  Returns:      the event, EVENT_NONE if the queue is empty

  Original:     0x02367B20
 *---------------------------------------------------------------------------*/
int event_queue_peek(void)
{
    int     event = EVENT_NONE;

    if (sEventQueue.count != 0)
    {
        event = sEventQueue.events[sEventQueue.readIndex];
    }
    return event;
}

/*---------------------------------------------------------------------------*
  Name:         event_queue_dequeue

  Description:  removes the next event (interrupts disabled).

  Returns:      the event, EVENT_NONE if the queue is empty

  Original:     0x02367B40
 *---------------------------------------------------------------------------*/
int event_queue_dequeue(void)
{
    int     event = EVENT_NONE;
    OSIntrMode savedIntr = OS_DisableInterrupts();

    if (sEventQueue.count != 0)
    {
        event = sEventQueue.events[sEventQueue.readIndex++];
        if (sEventQueue.readIndex >= EVENT_QUEUE_SIZE)
        {
            sEventQueue.readIndex = 0;
        }
        sEventQueue.count--;
    }
    (void)OS_RestoreInterrupts(savedIntr);
    return event;
}

/*---------------------------------------------------------------------------*
  Name:         queue_event

  Description:  posts an event (interrupts disabled).

  Returns:      FALSE if the queue is full

  Original:     0x02367B88
 *---------------------------------------------------------------------------*/
BOOL queue_event(int event)
{
    BOOL    queued = FALSE;
    OSIntrMode savedIntr = OS_DisableInterrupts();

    if (sEventQueue.count < EVENT_QUEUE_SIZE)
    {
        sEventQueue.events[sEventQueue.writeIndex++] = event;
        if (sEventQueue.writeIndex >= EVENT_QUEUE_SIZE)
        {
            sEventQueue.writeIndex = 0;
        }
        sEventQueue.count++;
        queued = TRUE;
    }
    (void)OS_RestoreInterrupts(savedIntr);
    return queued;
}

/*---------------------------------------------------------------------------*
  Name:         event_queue_reset

  Original:     0x02367BD4
 *---------------------------------------------------------------------------*/
void event_queue_reset(void)
{
    int     i;

    sEventQueue.count = sEventQueue.readIndex = sEventQueue.writeIndex = 0;
    for (i = 0; i < EVENT_QUEUE_SIZE; i++)
    {
        sEventQueue.events[i] = EVENT_NONE;
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_dots_update

  Description:  next picture of the waiting dots.

  Original:     0x02367528
 *---------------------------------------------------------------------------*/
void dl_dots_update(void)
{
    DLDots *dots = &sDL.dots;
    u16     dotText[2] = { 0, 0 };

    dots->dirty = 1;
    dots->frame++;
    if ((dots->frame & 3) == 0)
    {
        dots->dot++;
        dots->dot %= 8;
    }
    dotText[0] = (u16)(dots->dot + DL_DOT_CHAR);
    label_set_string(&dots->label[0], dotText);
    label_set_string(&dots->label[1], dotText);
}

/*---------------------------------------------------------------------------*
  Name:         dl_signal_level

  Description:  signal strength of the selected game (or of the link once
                connected, read every 60 frames).

  Original:     0x02367588
 *---------------------------------------------------------------------------*/
int dl_signal_level(void)
{
    int     level;
    int     game;

    if (sDL.connected)
    {
        if (sDL.linkFrames >= 60)
        {
            return WM_GetLinkLevel();
        }
        game = gamelist_selected_game(&sDL.list);
        if (game >= 0)
        {
            level = DL_INFO_LINK_LEVEL(DL_GAME_INFO(sDL.recvStatus, game));
        }
        else
        {
            level = 0;
        }
        sDL.linkFrames++;
    }
    else
    {
        game = gamelist_selected_game(&sDL.list);
        if (game >= 0)
        {
            level = DL_INFO_LINK_LEVEL(DL_GAME_INFO(sDL.recvStatus, game));
        }
        else
        {
            level = 0;
        }
        sDL.linkFrames = 0;
    }
    return level;
}

/*---------------------------------------------------------------------------*
  Name:         dl_fill_user_info

  Description:  our user info sent to the parent (name, favorite color).

  Original:     0x02367968
 *---------------------------------------------------------------------------*/
void dl_fill_user_info(MBUserInfo *user)
{
    const NVRAMConfigNickname *nickname = &FW_CONFIG->ncd.owner.nickname;

    MI_CpuCopy16(settings_get_nickname(), user->name, sizeof(user->name));
    user->nameLength = nickname->length;
    user->playerNo = 0;
    user->favoriteColor = FW_CONFIG->ncd.owner.favoriteColor;
}

/*---------------------------------------------------------------------------*
  Name:         dl_draw

  Description:  draws the sub screen (waiting dots, game list, download
                icon).

  Original:     0x023679A8
 *---------------------------------------------------------------------------*/
void dl_draw(void)
{
    DLDots *dots = &sDL.dots;

    if (dots->dirty)
    {
        label_draw(&dots->label[0], 0, 0, 0, 0);
        label_draw(&dots->label[1], 0, 0, 0, 0);
        dots->dirty = 0;
    }
    bar_draw();
    popup_draw();
    gamelist_draw(&sDL.list);
    if (sDL.booting)
    {
        logo_obj_draw(75, 85, -1);
        (void)obj_draw_cell_pltt(obj_get_main_mgr(), &gui_logo_cells, &gui_logo_cell_tbl, 11, 61, 78, 15);
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_vblank, dl_wake

  Description:  V-blank interrupt; empty power callback.

  Original:     0x02367A30, 0x02367A70
 *---------------------------------------------------------------------------*/
void dl_vblank(void)
{
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
    gamelist_vblank(&sDL.list);
    if (!sDL.booting)
    {
        top_vblank();
    }
    obj_vblank_transfer();
}

void dl_wake(void)
{
}

/*---------------------------------------------------------------------------*
  Name:         dl_sleep

  Description:  lid / power callback: back to the start of the application.

  Original:     0x02367A74
 *---------------------------------------------------------------------------*/
void dl_sleep(void)
{
    GX_SetMasterBrightness(0);
    GXS_SetMasterBrightness(0);
    if (sDL.powerOff)
    {
        sDL.stateTimer = 0;
        sDL.state = DL_STATE_CHANGE;
        sDL.nextState = DL_STATE_LID_CLOSED;
        popup_reset();
        gamelist_empty(&sDL.list);
    }
    else if (sDL.childActive && !sDL.booting && !sDL.quit && !sDL.bootRequested)
    {
        event_queue_reset();
        sDL.quit = 0;
        sDL.booting = 0;
        sDL.bootable = 0;
        sDL.connected = 0;
        sDL.childActive = 0;
        sDL.stateTimer = 0;
        sDL.state = DL_STATE_CHANGE;
        sDL.nextState = DL_STATE_LID_CLOSED;
        popup_reset();
        gamelist_empty(&sDL.list);
        snd_stop_seq(&sDL.soundHandle);
        top_show_banner(0);
        if (!sDL.childEnded)
        {
            while (sDL.initPending)
            {
            }
            dl_end_child();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_main

  Description:  main loop of DS Download Play (until the user quits).

  Original:     0x02367604
 *---------------------------------------------------------------------------*/
void dl_main(void)
{
    dl_init();
    do
    {
        obj_end_frame();
        label_list_transfer(label_get_main_list());
        label_list_transfer(label_get_sub_list());
        system_update();
        sDL.recvStatus = MB_GetBeaconRecvStatusCopy();
        input_update();
        obj_begin_frame();
        if (!sDL.booting)
        {
            top_update();
        }
        bar_update();
        popup_update();
        gamelist_move_cursor(&sDL.list);
        switch (sDL.state)
        {
        case DL_STATE_FADE_IN:
            dl_state_fade_in(&sDL);
            break;
        case DL_STATE_START_CHILD:
            dl_state_start_child(&sDL);
            break;
        case DL_STATE_WAIT_INIT:
            dl_state_wait_init(&sDL);
            break;
        case DL_STATE_SEARCH:
            dl_state_search(&sDL);
            break;
        case DL_STATE_GAME_LIST:
            dl_state_game_list(&sDL);
            break;
        case DL_STATE_CONFIRM:
            dl_state_confirm(&sDL);
            break;
        case DL_STATE_CONNECT:
            dl_state_connect(&sDL);
            break;
        case DL_STATE_REQUEST:
            dl_state_request(&sDL);
            break;
        case DL_STATE_DOWNLOAD:
            dl_state_download(&sDL);
            break;
        case DL_STATE_DOWNLOAD_DONE:
            dl_state_download_done(&sDL);
            break;
        case DL_STATE_ERROR:
            dl_state_error(&sDL);
            break;
        case DL_STATE_WAIT_BOOT:
            dl_state_wait_boot(&sDL);
            break;
        case DL_STATE_FADE_OUT:
            dl_state_fade_out(&sDL);
            break;
        case DL_STATE_BOOT_WAIT:
            dl_state_boot_wait(&sDL);
            break;
        case DL_STATE_BOOT:
            dl_state_boot(&sDL);
            break;
        case DL_STATE_QUIT_CONFIRM:
            dl_state_quit_confirm(&sDL);
            break;
        case DL_STATE_POWER_OFF:
            dl_state_power_off(&sDL);
            break;
        case DL_STATE_LID_CLOSED:
            dl_state_lid_closed(&sDL);
            break;
        case DL_STATE_POWER_CONFIRM:
            dl_state_power_confirm(&sDL);
            break;
        case DL_STATE_CHANGE:
            dl_change_state(&sDL);
            break;
        }
        if (popup_get_state() == 1 && (sDL.state == 3 || (u32)(sDL.state - 6) <= 2))
        {
            dl_dots_update();
        }
        dl_draw();
        snd_main();
    }
    while (!sDL.quit);
}

/*---------------------------------------------------------------------------*
  Name:         dl_init

  Description:  start of DS Download Play (interrupts, sub screen, labels,
                wireless).

  Original:     0x02367768
 *---------------------------------------------------------------------------*/
void dl_init(void)
{
    int     color = FW_CONFIG->ncd.owner.favoriteColor;

    OS_SetIrqFunction(OS_IE_V_BLANK, dl_vblank);
    (void)OS_EnableIrqMask(OS_IE_V_BLANK);
    (void)OS_EnableIrq();
    (void)GX_VBlankIntr(FALSE);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000,
                      GX_BG_CHARBASE_0x10000, GX_BG_EXTPLTT_01);
    G2S_SetBG0Priority(2);
    G2S_SetBG0Offset(0, 0);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_512x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800,
                      GX_BG_CHARBASE_0x10000, GX_BG_EXTPLTT_01);
    G2S_SetBG1Priority(3);
    G2S_SetBG1Offset(17, 25);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0, GX_BLEND_PLANEMASK_BG1, 0, 16);
    GXS_LoadBG0Char(gui_bg_chr, 0, (u32)(gui_bg_chr_end - gui_bg_chr));
    GXS_LoadBGPltt(gui_bg_pltt, 0, (u32)(gui_chat_bg_pltt - gui_bg_pltt));
    GXS_LoadBG0Scr(gui_bg_scr, 0, (u32)(gui_color_scr - gui_bg_scr));
    GXS_LoadOBJPltt(gui_obj_pltt, 0, (u32)(gui_obj_pltt_menu - gui_obj_pltt));
    {
        const u8 *colorPltt = gui_color_pltt + color * 32;

        GXS_LoadBGPltt(colorPltt, 0x1E0, 32);
        GXS_LoadOBJPltt(colorPltt, 0x1E0, 32);
    }
    obj_reset_mgr(obj_get_sub_mgr());
    obj_load_cell_chars(obj_get_sub_mgr(), &gui_obj_cells);
    bar_setup(37, 42, 4);
    bar_hide();
    popup_reset();
    MI_CpuClearFast(&sDL, sizeof(sDL));
    {
        void   *labels = label_get_sub_list();
        DLDots *dots = &sDL.dots;

        label_list_init(labels, cell_data_chr_size(&gui_obj_cells));
        bar_init_labels(labels);
        popup_init_labels(labels);
        label_add_item(labels, &dots->label[0], &gui_dl_texts, 3);
        label_add_item(labels, &dots->label[1], &gui_dl_texts, 4);
    }
    snd_init_handle(&sDL.soundHandle);
    dl_fill_user_info(&sDL.user);
    gamelist_init(&sDL.list);
    gui_pxi_init(0);
    top_start_pages();
    page_set(15);
    input_init();
    input_set_repeat_mask(PAD_KEY_UP | PAD_KEY_DOWN);
    power_set_sleep_callback(dl_sleep);
    power_set_wake_callback(dl_wake);
    (void)GX_VBlankIntr(TRUE);
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_choose

  Description:  touch / OK button on the game list.

  Returns:      TRUE when a game is chosen (list->selected)

  Original:     0x02367BF8
 *---------------------------------------------------------------------------*/
BOOL gamelist_choose(DLGameList *list)
{
    BOOL    chosen = FALSE;

    if (list->mode == DL_LIST_IDLE)
    {
        if (bar_button_pushed(0))
        {
            chosen = TRUE;
        }
        else
        {
            int     row;

            for (row = list->top; row < list->top + DL_LIST_ROWS && row < list->count; row++)
            {
                list->rowRect->y.v = (row - list->top) * 32 + 48;
                if (input_get_touch_state() == 1 && rect_table_hit_test(&gui_dl_rects, input_get_touch_x(), input_get_touch_y()) == 0)
                {
                    list->selected = row;
                    chosen = TRUE;
                    break;
                }
            }
        }
    }
    return chosen;
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_selected_game

  Description:  game of the selected row.

  Returns:      its index in the received games, -1 if none

  Original:     0x02367CA0
 *---------------------------------------------------------------------------*/
int gamelist_selected_game(DLGameList *list)
{
    int     game = -1;
    DLGameNode *node = gamelist_node_at(list, list->selected);

    if (node)
    {
        game = node->game;
    }
    return game;
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_draw

  Description:  draws the game list (cursor, scroll arrows, icons, frames,
                labels).

  Original:     0x02367CC0
 *---------------------------------------------------------------------------*/
void gamelist_draw(DLGameList *list)
{
    int     frameCell;
    FWOamMgr *oam = obj_get_sub_mgr();
    DLGameNode *node;

    if (gamelist_node_at(list, list->selected))
    {
        (void)obj_draw_cell(oam, &gui_obj_cells, &gui_dl_cell_tbl, 7, 0, list->cursorY);
    }
    (void)obj_draw_cell_pltt(oam, &gui_obj_cells, &gui_dl_cell_tbl, 2, 0, list->arrowY[0],
                       touch_button_frame(&list->touch, 1));
    (void)obj_draw_cell_pltt(oam, &gui_obj_cells, &gui_dl_cell_tbl, 1, 0, list->arrowY[1],
                       touch_button_frame(&list->touch, 2));
    for (node = list->head; node; node = node->next)
    {
        int     y = node->y >> FX32_SHIFT;
        DLGameView *view = node->view;

        if (view)
        {
            int     fading;
            GXOamAttr icon;
            int     i;

            if (node->removing)
            {
                fading = 1;
            }
            else
            {
                fading = 0;
            }
            {
                int     plttNo = view->plttNo;
                u32     charName = view->chrOffset >> 7;

                icon.attr01 = (u32)(((y + 48) & 0xFF) | (fading << 10) | 0x800F0000);
                icon.attr2 = (u16)((plttNo << 12) | charName);
            }
            (void)obj_append_oam(obj_get_sub_mgr(), &icon, NULL);
            switch (DL_INFO_LINK_LEVEL(node->info))
            {
            case 0:
                frameCell = 3;
                break;
            case 1:
                frameCell = 4;
                break;
            case 2:
                frameCell = 5;
                break;
            case 3:
                frameCell = 6;
                break;
            }
            (void)obj_draw_cell_mode(oam, &gui_obj_cells, &gui_dl_cell_tbl, frameCell, 0, y, fading);
            if (node->view)
            {
                for (i = 0; i < 3; i++)
                {
                    label_draw(&node->view->label[i], 0, y, 0, fading);
                }
            }
            (void)obj_draw_cell_mode(oam, &gui_obj_cells, &gui_dl_cell_tbl, 0, 0, y, fading);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_update

  Description:  per frame: list update (idle, scrolling or fading out).

  Original:     0x02367E3C
 *---------------------------------------------------------------------------*/
void gamelist_update(DLGameList *list, const u8 *const *recvStatus)
{
    switch (list->mode)
    {
    case DL_LIST_IDLE:
        gamelist_idle(list, recvStatus);
        break;
    case DL_LIST_SCROLL:
        gamelist_scroll_step(list);
        break;
    case DL_LIST_REMOVE:
        gamelist_remove_step(list);
        break;
    }
    gamelist_update_players(list, recvStatus);
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_move_cursor

  Description:  moves the scroll arrows and the cursor.

  Original:     0x02367E7C
 *---------------------------------------------------------------------------*/
void gamelist_move_cursor(DLGameList *list)
{
    gamelist_arrows_step(list->arrowY, list->top, list->count);
    gamelist_cursor_step(gamelist_node_at(list, list->selected), &list->cursorY);
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_unlink, gamelist_append, gamelist_clear_node

  Description:  removes / appends a node; clears a node.

  Original:     0x02367EBC, 0x02367F18, 0x02367F54
 *---------------------------------------------------------------------------*/
void gamelist_unlink(DLGameList *list, DLNodeList *nodes, DLGameNode *node)
{
    if (nodes->head == node && nodes->tail == node)
    {
        nodes->head = nodes->tail = NULL;
    }
    else if (nodes->head == node)
    {
        node->next->prev = NULL;
        nodes->head = node->next;
    }
    else if (nodes->tail == node)
    {
        node->prev->next = NULL;
        nodes->tail = node->prev;
    }
    else
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    list->count--;
}

void gamelist_append(DLGameList *list, DLNodeList *nodes, DLGameNode *node)
{
    gamelist_clear_node(node);
    if (nodes->head)
    {
        nodes->tail->next = node;
        node->prev = nodes->tail;
        nodes->tail = node;
    }
    else
    {
        nodes->head = nodes->tail = node;
    }
    list->count++;
}

void gamelist_clear_node(DLGameNode *node)
{
    MI_CpuClearFast(node, sizeof(DLGameNode));
    node->targetY = DL_ROW_HIDDEN_BELOW;
    node->y = node->targetY;
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_remove_all

  Description:  starts fading out the whole list.

  Original:     0x02367F7C
 *---------------------------------------------------------------------------*/
void gamelist_remove_all(DLGameList *list)
{
    DLGameNode *node;

    G2S_ChangeBlendAlpha(16, 0);
    for (node = list->head; node; node = node->next)
    {
        node->removing = 1;
    }
    list->mode = DL_LIST_REMOVE;
    list->fadeStep = 0;
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_empty

  Description:  empties the list.

  Original:     0x02367FB0
 *---------------------------------------------------------------------------*/
void gamelist_empty(DLGameList *list)
{
    DLGameView *views;
    int     i;

    for (i = 0; i < DL_GAMES_MAX; i++)
    {
        gamelist_clear_node(&list->nodes[i]);
    }
    list->head = NULL;
    list->tail = NULL;
    list->count = 0;
    list->selected = 0;
    list->top = 0;
    list->fadeStep = 0;
    views = list->views;
    for (i = 0; i < DL_VIEWS; i++)
    {
        views[i].used = 0;
        views[i].loaded = 0;
    }
    gamelist_reset_ui(list);
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_init

  Description:  creation (labels and OBJ characters of the 4 game views).

  Original:     0x02368028
 *---------------------------------------------------------------------------*/
void gamelist_init(DLGameList *list)
{
    void   *labels = label_get_sub_list();
    int     viewIndex;

    MI_CpuClearFast(list, sizeof(DLGameList));
    for (viewIndex = 0; viewIndex < DL_VIEWS; viewIndex++)
    {
        int     labelIndex;

        for (labelIndex = 0; labelIndex < 3; labelIndex++)
        {
            label_add_item(labels, &list->views[viewIndex].label[labelIndex], &gui_dl_texts,
                         gui_dl_label_item[labelIndex]);
        }
        list->views[viewIndex].chrOffset = viewIndex * 0x200 + 0x1F800;
        list->views[viewIndex].plttNo = viewIndex + 10;
    }
    gamelist_reset_ui(list);
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_reset_ui

  Description:  arrows, cursor and touch rectangles back to their start.

  Original:     0x023680C0
 *---------------------------------------------------------------------------*/
void gamelist_reset_ui(DLGameList *list)
{
    gamelist_arrows_reset(list->arrowY);
    gamelist_cursor_reset(&list->cursorY);
    touch_reset(&list->touch);
    list->rowRect = rect_table_get(&gui_dl_rects, 0);
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_vblank

  Description:  V-blank: transfers the icons of the views just filled.

  Original:     0x02368104
 *---------------------------------------------------------------------------*/
void gamelist_vblank(DLGameList *list)
{
    int     i;

    for (i = 0; i < DL_VIEWS; i++)
    {
        DLGameView *view = &list->views[i];

        if (view->loaded && view->chrOffset)
        {
            GXS_LoadOBJ(view->iconChr, view->chrOffset, sizeof(view->iconChr));
            GXS_LoadOBJPltt(view->iconPltt, view->plttNo * 32, sizeof(view->iconPltt));
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_remove_step

  Description:  fade out of the removed games (10 frames), then removes
                them from the list.

  Original:     0x0236815C
 *---------------------------------------------------------------------------*/
void gamelist_remove_step(DLGameList *list)
{
    if (++list->fadeStep <= 10)
    {
        int     alpha = list->fadeStep * 16 / 10;

        G2S_ChangeBlendAlpha(16 - alpha, alpha);
    }
    else
    {
        DLGameNode *node;
        DLGameNode *next;

        list->fadeStep = 0;
        for (node = list->head; node; node = next)
        {
            next = node->next;
            if (node->removing)
            {
                if (node->view)
                {
                    node->view->used = 0;
                }
                node->view = NULL;
                node->used = 0;
                node->removing = 0;
                gamelist_unlink(list, (DLNodeList *)&list->head, node);
            }
        }
        list->mode = DL_LIST_IDLE;
    }
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_scroll_step

  Description:  scroll animation (16 frames), then frees the views of the
                rows no longer shown.

  Original:     0x023681D4
 *---------------------------------------------------------------------------*/
void gamelist_scroll_step(DLGameList *list)
{
    DLGameNode *node;

    if (++list->fadeStep <= 16)
    {
        for (node = list->head; node; node = node->next)
        {
            if (node->y != node->targetY)
            {
                node->y = (node->targetY * list->fadeStep + node->startY * (16 - list->fadeStep)) / 16;
            }
        }
    }
    else
    {
        for (node = list->head; node; node = node->next)
        {
            if (node->row < list->top || node->row >= list->top + DL_LIST_ROWS)
            {
                if (node->view)
                {
                    node->view->used = 0;
                    node->view = NULL;
                }
            }
        }
        input_forget_keys(PAD_KEY_UP | PAD_KEY_DOWN);
        list->mode = DL_LIST_IDLE;
    }
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_idle

  Description:  idle list: adds the new games, removes the lost ones,
                pad / scroll arrows.

  Original:     0x02368264
 *---------------------------------------------------------------------------*/
void gamelist_idle(DLGameList *list, const u8 *const *recvStatus)
{
    const u8 *status = *recvStatus;
    BOOL    removed = FALSE;
    int     game;
    DLGameNode *node;
    DLGameNode *next;

    for (game = 0; game < DL_GAMES_MAX; game++)
    {
        if (DL_GAME_FLAGS(status) & (1 << game))
        {
            BOOL    listed = FALSE;

            for (node = list->head; node; node = node->next)
            {
                if (node->game == game)
                {
                    listed = TRUE;
                }
            }
            if (!listed)
            {
                snd_play_se(34);
                gamelist_add_game(list, recvStatus, game);
            }
        }
    }
    for (node = list->head; node; node = next)
    {
        next = node->next;
        if (!(DL_GAME_FLAGS(status) & (1 << node->game)))
        {
            removed = TRUE;
            node->removing = removed;
        }
    }
    gamelist_number_rows(list);
    if (removed)
    {
        list->fadeStep = 0;
        list->mode = DL_LIST_REMOVE;
        return;
    }
    touch_update(&list->touch, &gui_dl_rects);
    if (list->selected > 0 && input_key_repeat(PAD_KEY_UP))
    {
        snd_play_se(29);
        list->selected--;
        gamelist_keep_top(list);
    }
    else if (list->selected < list->count - 1 && input_key_repeat(PAD_KEY_DOWN))
    {
        snd_play_se(29);
        list->selected++;
        gamelist_keep_top(list);
    }
    else if (list->count - list->top > DL_LIST_ROWS && list->arrowY[1] == 0 && touch_repeat(&list->touch, 2))
    {
        snd_play_se(29);
        list->top++;
        gamelist_keep_selection(list);
    }
    else if (list->top && list->arrowY[0] == 0 && touch_repeat(&list->touch, 1))
    {
        snd_play_se(29);
        list->top--;
        gamelist_keep_selection(list);
    }
    if (gamelist_place_rows(list))
    {
        list->fadeStep = 0;
        list->mode = DL_LIST_SCROLL;
    }
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_place_rows

  Description:  target positions of the rows after a change.

  Returns:      TRUE if a row has to move

  Original:     0x02368404
 *---------------------------------------------------------------------------*/
BOOL gamelist_place_rows(DLGameList *list)
{
    BOOL    moved = FALSE;
    DLGameNode *node;

    if (list->count == 0)
    {
        list->selected = 0;
    }
    if (list->selected >= list->count && list->selected > 0)
    {
        list->selected = list->count - 1;
    }
    if (list->top && list->count - list->top < DL_LIST_ROWS)
    {
        if (list->count > DL_LIST_ROWS)
        {
            list->top = list->count - DL_LIST_ROWS;
        }
        else
        {
            list->top = 0;
        }
    }
    for (node = list->head; node; node = node->next)
    {
        if (node->row < list->top)
        {
            if (node->targetY != DL_ROW_HIDDEN_ABOVE)
            {
                node->startY = node->targetY;
                node->targetY = DL_ROW_HIDDEN_ABOVE;
                moved = TRUE;
            }
        }
        else if (node->row > list->top + 2)
        {
            if (node->targetY != DL_ROW_HIDDEN_BELOW)
            {
                node->startY = node->targetY;
                node->targetY = DL_ROW_HIDDEN_BELOW;
                moved = TRUE;
            }
        }
        else if (node->targetY != (node->row - list->top) << 17)
        {
            if (!node->view)
            {
                gamelist_show_row(list, node);
            }
            node->startY = node->targetY;
            node->targetY = (node->row - list->top) << 17;
            moved = TRUE;
        }
    }
    return moved;
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_add_game

  Description:  adds a received game to the list.

  Original:     0x023684D8
 *---------------------------------------------------------------------------*/
void gamelist_add_game(DLGameList *list, const u8 *const *recvStatus, int game)
{
    const u8 *status = *recvStatus;
    int     i;

    for (i = 0; i < DL_GAMES_MAX; i++)
    {
        DLGameNode *node = &list->nodes[i];

        if (!node->used)
        {
            gamelist_append(list, (DLNodeList *)&list->head, node);
            node->used = 1;
            node->game = game;
            node->info = status + 16 + game * DL_GAME_SIZE;
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_show_row

  Description:  gives a free view to a row coming into sight (icon, title,
                parent name).

  Original:     0x02368524
 *---------------------------------------------------------------------------*/
void gamelist_show_row(DLGameList *list, DLGameNode *node)
{
    int     viewIndex;

    for (viewIndex = 0; viewIndex < DL_VIEWS; viewIndex++)
    {
        if (list->views[viewIndex].used == 0)
        {
            const u8 *info = node->info;
            u16     parentName[11];
            u16     title[49];
            int     i;

            node->view = &list->views[viewIndex];
            MI_CpuCopyFast(info + 32, node->view->iconChr, sizeof(node->view->iconChr));
            MI_CpuCopyFast(info, node->view->iconPltt, sizeof(node->view->iconPltt));
            for (i = 0; i < 49; i++)
            {
                title[i] = 0;
            }
            for (i = 0; i < 11; i++)
            {
                parentName[i] = 0;
            }
            for (i = 0; i < 48; i++)
            {
                title[i] = ((const u16 *)(info + 0x238))[i];
            }
            for (i = 0; i < 10; i++)
            {
                parentName[i] = ((const u16 *)(info + 0x222))[i];
            }
            label_set_string(&list->views[viewIndex].label[0], title);
            label_set_string(&list->views[viewIndex].label[1], parentName);
            label_set_string(&list->views[viewIndex].label[2], sNoText);
            node->view->used = 1;
            node->view->loaded = 1;
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_update_players

  Description:  "players / maximum" label of each game shown.

  Original:     0x0236861C
 *---------------------------------------------------------------------------*/
void gamelist_update_players(DLGameList *list, const u8 *const *recvStatus)
{
    DLGameNode *node;
    const u8 *status = *recvStatus;

    for (node = list->head; node; node = node->next)
    {
        if (node->view && (DL_GAME_FLAGS(status) & (1 << node->game)))
        {
            const u8 *info = node->info;
            u16     players[6];

            str_put_two_digits(&players[0], info[0x358]);
            str_put_two_digits(&players[3], info[0x236]);
            players[2] = '/';
            players[5] = 0;
            label_set_string(&node->view->label[2], players);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         gamelist_number_rows .. gamelist_arrows_reset

  Description:  row numbers; selection / top row kept in view; node of a
                row; cursor and arrow movement.

  Original:     0x02368688, 0x023686A0, 0x023686C8, 0x023686F0, 0x0236870C,
                0x0236873C, 0x02368744, 0x02368794
 *---------------------------------------------------------------------------*/
void gamelist_number_rows(DLGameList *list)
{
    int     row = 0;
    DLGameNode *node;

    for (node = list->head; node; node = node->next, row++)
    {
        node->row = row;
    }
}

void gamelist_keep_selection(DLGameList *list)
{
    int     top = list->top;
    int     selected = list->selected;

    if (selected - top >= DL_LIST_ROWS)
    {
        list->selected = selected - 1;
    }
    else if (selected < top)
    {
        list->selected = selected + 1;
    }
}

void gamelist_keep_top(DLGameList *list)
{
    int     top = list->top;
    int     selected = list->selected;

    if (selected - top >= DL_LIST_ROWS)
    {
        list->top = top + 1;
    }
    else if (top > selected)
    {
        list->top = top - 1;
    }
}

DLGameNode *gamelist_node_at(DLGameList *list, int row)
{
    DLGameNode *node;

    for (node = list->head; node; node = node->next)
    {
        if (node->row == row)
        {
            return node;
        }
    }
    return NULL;
}

void gamelist_cursor_step(DLGameNode *node, int *cursorY)
{
    if (node)
    {
        int     targetY = node->targetY >> FX32_SHIFT;

        if (*cursorY < targetY)
        {
            *cursorY += 8;
        }
        else if (*cursorY > targetY)
        {
            *cursorY -= 8;
        }
    }
    else
    {
        gamelist_cursor_reset(cursorY);
    }
}

void gamelist_cursor_reset(int *cursorY)
{
    *cursorY = 128;
}

void gamelist_arrows_step(int *arrowY, int top, int count)
{
    int     targetY[2];
    int     i;

    if (top)
    {
        targetY[0] = 0;
    }
    else
    {
        targetY[0] = -48;
    }
    if (top + DL_LIST_ROWS < count)
    {
        targetY[1] = 0;
    }
    else
    {
        targetY[1] = 48;
    }
    for (i = 0; i < 2; i++)
    {
        if (arrowY[i] < targetY[i])
        {
            arrowY[i] += 4;
        }
        else if (arrowY[i] > targetY[i])
        {
            arrowY[i] -= 4;
        }
    }
}

void gamelist_arrows_reset(int *arrowY)
{
    arrowY[0] = -48;
    arrowY[1] = 48;
}

/*---------------------------------------------------------------------------*
  Name:         dl_change_state

  Description:  DL_STATE_CHANGE: enters dl->nextState (texts of the message
                window and of the buttons, sounds, wireless requests).

  Original:     0x023687A0
 *---------------------------------------------------------------------------*/
void dl_change_state(DLWork *dl)
{
    switch (dl->nextState)
    {
    case DL_STATE_START_CHILD:
        bar_show_back();
        bar_set_button_text(42, 1);
        dl->state = DL_STATE_START_CHILD;
        break;
    case DL_STATE_SEARCH:
        popup_open(74, 1);
        bar_hide_ok();
        bar_show_back();
        dl->state = DL_STATE_SEARCH;
        break;
    case DL_STATE_GAME_LIST:
        top_show_banner(NULL);
        bar_set_button_text(35, 0);
        bar_show_ok();
        dl->state = DL_STATE_GAME_LIST;
        break;
    case DL_STATE_CONFIRM:
        {
            int     game = gamelist_selected_game(&dl->list);

            snd_stop_seq(&dl->soundHandle);
            top_show_banner(DL_GAME_INFO(dl->recvStatus, game));
            popup_open(69, 1);
            bar_show_ok();
            bar_show_back();
            dl->state = DL_STATE_CONFIRM;
        }
        break;
    case DL_STATE_CONNECT:
        snd_play_seq(31, &dl->soundHandle);
        (void)MB_CommDownloadRequest(gamelist_selected_game(&dl->list));
        bar_hide_ok();
        bar_show_back();
        bar_set_button_text(39, 1);
        popup_open(62, 1);
        dl->connected = 1;
        dl->state = DL_STATE_CONNECT;
        break;
    case DL_STATE_REQUEST:
        (void)event_queue_dequeue();
        dl->state = DL_STATE_REQUEST;
        break;
    case DL_STATE_DOWNLOAD:
        if (acsign_decrypt_info(sBootInfo, sDownloadInfo) == 0)
        {
            dl->bootable = 0;
        }
        (void)event_queue_dequeue();
        (void)MB_CommStartDownload();
        dl->state = DL_STATE_DOWNLOAD;
        break;
    case DL_STATE_DOWNLOAD_DONE:
        if (dl->bootable && acsign_check_digest(sBootInfo, sDownloadInfo) == 0)
        {
            dl->bootable = 0;
        }
        (void)event_queue_dequeue();
        dl->state = DL_STATE_DOWNLOAD_DONE;
        break;
    case DL_STATE_FADE_OUT:
        snd_stop_seq(&dl->soundHandle);
        snd_play_se(33);
        dl->stateTimer = 0;
        dl->state = DL_STATE_FADE_OUT;
        break;
    case DL_STATE_CANCELLED:
        gamelist_remove_all(&dl->list);
        snd_stop_seq(&dl->soundHandle);
        top_show_banner(NULL);
        (void)event_queue_dequeue();
        bar_hide_ok();
        bar_hide_back();
        popup_open(63, 0);
        dl->state = DL_STATE_ERROR;
        break;
    case DL_STATE_ERROR:
        gamelist_remove_all(&dl->list);
        snd_stop_seq(&dl->soundHandle);
        snd_play_se(35);
        top_show_banner(NULL);
        (void)event_queue_dequeue();
        bar_hide_ok();
        bar_hide_back();
        popup_open(71, 0);
        dl->state = DL_STATE_ERROR;
        break;
    case DL_STATE_MEMBER_FULL:
        gamelist_remove_all(&dl->list);
        snd_stop_seq(&dl->soundHandle);
        snd_play_se(35);
        top_show_banner(NULL);
        (void)event_queue_dequeue();
        bar_hide_ok();
        bar_hide_back();
        popup_open(71, 0);
        dl->state = DL_STATE_ERROR;
        break;
    case DL_STATE_QUIT_CONFIRM:
        snd_stop_seq(&dl->soundHandle);
        popup_open(72, 1);
        bar_set_button_text(37, 0);
        bar_set_button_text(39, 1);
        bar_show_ok();
        bar_show_back();
        dl->state = DL_STATE_QUIT_CONFIRM;
        break;
    case DL_STATE_LID_CLOSED:
        popup_open(70, 1);
        bar_show_ok();
        bar_show_back();
        bar_set_button_text(37, 0);
        bar_set_button_text(41, 1);
        dl->powerOff = 1;
        dl->state = DL_STATE_LID_CLOSED;
        break;
    case DL_STATE_POWER_CONFIRM:
        popup_open(72, 1);
        bar_set_button_text(37, 0);
        bar_set_button_text(39, 1);
        bar_show_ok();
        bar_show_back();
        dl->state = DL_STATE_POWER_CONFIRM;
        break;
    }
    dl->nextState = DL_STATE_NONE;
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_power_confirm

  Description:  "turn the power off?": A powers off, B goes back.

  Original:     0x02368A70
 *---------------------------------------------------------------------------*/
void dl_state_power_confirm(DLWork *dl)
{
    if (!popup_is_open())
    {
        dl->state = DL_STATE_CHANGE;
    }
    else if (!popup_close_requested())
    {
        if (bar_button_pushed(DL_BUTTON_A))
        {
            snd_play_se(28);
            dl->stateTimer = 0;
            dl->state = DL_STATE_POWER_OFF;
        }
        else if (bar_button_pushed(DL_BUTTON_B))
        {
            snd_play_se(32);
            popup_close();
            dl->nextState = DL_STATE_LID_CLOSED;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_lid_closed

  Description:  message shown after the lid was closed: A starts again,
                B asks to turn the power off.

  Original:     0x02368AD8
 *---------------------------------------------------------------------------*/
void dl_state_lid_closed(DLWork *dl)
{
    if (!popup_is_open())
    {
        dl->state = DL_STATE_CHANGE;
    }
    else if (!popup_close_requested())
    {
        if (bar_button_pushed(DL_BUTTON_A))
        {
            snd_play_se(26);
            popup_close();
            dl->nextState = DL_STATE_START_CHILD;
        }
        else if (bar_button_pushed(DL_BUTTON_B))
        {
            snd_play_se(32);
            popup_close();
            dl->nextState = DL_STATE_POWER_CONFIRM;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_power_off

  Description:  fades both screens to black (30 frames), then turns the
                power off.

  Original:     0x02368B38
 *---------------------------------------------------------------------------*/
void dl_state_power_off(DLWork *dl)
{
    if (++dl->stateTimer <= 30)
    {
        int     brightness = -16 * dl->stateTimer / 30;

        GX_SetMasterBrightness(brightness);
        GXS_SetMasterBrightness(brightness);
    }
    else
    {
        PM_ForceToPowerOff();
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_quit_confirm

  Description:  "quit DS Download Play?": A turns the power off, B goes back
                to the game list.

  Original:     0x02368B80
 *---------------------------------------------------------------------------*/
void dl_state_quit_confirm(DLWork *dl)
{
    if (!popup_is_open())
    {
        if (DL_GAME_FLAGS(dl->recvStatus) != 0)
        {
            dl->nextState = DL_STATE_GAME_LIST;
            dl->state = DL_STATE_CHANGE;
        }
        else
        {
            dl->nextState = DL_STATE_SEARCH;
            dl->state = DL_STATE_CHANGE;
        }
    }
    else if (!popup_close_requested())
    {
        if (bar_button_pushed(DL_BUTTON_A))
        {
            snd_play_se(28);
            dl->stateTimer = 0;
            dl->state = DL_STATE_POWER_OFF;
        }
        else if (bar_button_pushed(DL_BUTTON_B))
        {
            snd_play_seq(30, &dl->soundHandle);
            snd_play_se(32);
            bar_set_button_text(42, 1);
            bar_set_button_text(35, 0);
            if (DL_GAME_FLAGS(dl->recvStatus) == 0)
            {
                bar_hide_ok();
            }
            popup_close();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_error

  Description:  error message: waits for the list to fade out and for the
                message to be closed, then starts again.

  Original:     0x02368C28
 *---------------------------------------------------------------------------*/
void dl_state_error(DLWork *dl)
{
    if (!popup_is_open())
    {
        if (dl->list.mode != DL_LIST_REMOVE)
        {
            dl->nextState = DL_STATE_START_CHILD;
            dl->state = DL_STATE_CHANGE;
        }
        else
        {
            gamelist_update(&dl->list, &dl->recvStatus);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_boot

  Description:  screens off, end of the application: the downloaded program
                is started.

  Original:     0x02368C68
 *---------------------------------------------------------------------------*/
void dl_state_boot(DLWork *dl)
{
    GX_DispOff();
    GXS_DispOff();
    dl_boot_downloaded();
    dl->quit = 1;
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_boot_wait

  Description:  brightness sequence before the boot, then checks the logo of
                the downloaded program.

  Original:     0x02368C98
 *---------------------------------------------------------------------------*/
void dl_state_boot_wait(DLWork *dl)
{
    if (dl_boot_brightness_step(dl) && dl->bootable && logo_is_valid(FW_BOOT_LOGO))
    {
        dl->state = DL_STATE_BOOT;
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_fade_out

  Description:  fades both screens out (30 frames), then clears them and
                shows the download icon only.

  Original:     0x02368CD0
 *---------------------------------------------------------------------------*/
void dl_state_fade_out(DLWork *dl)
{
    if (++dl->stateTimer <= 30)
    {
        int     brightness = (dl->stateTimer << 4) / 30;

        GX_SetMasterBrightness(brightness);
        GXS_SetMasterBrightness(brightness);
    }
    else
    {
        logo_obj_load();
        GX_SetVisiblePlane(GX_PLANEMASK_OBJ);
        GXS_SetVisiblePlane(GX_PLANEMASK_NONE);
        GX_LoadBGPltt(&sBlack, 0, sizeof(sBlack));
        GXS_LoadBGPltt(&sBlack, 0, sizeof(sBlack));
        obj_reset_mgr(obj_get_main_mgr());
        obj_load_cell_chars(obj_get_main_mgr(), &gui_logo_cells);
        dl->booting = 1;
        dl->stateTimer = 0;
        dl->state = DL_STATE_BOOT_WAIT;
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_wait_boot

  Description:  download done, waits for the parent to send the boot
                request (B cancels).

  Original:     0x02368D84
 *---------------------------------------------------------------------------*/
void dl_state_wait_boot(DLWork *dl)
{
    if (!popup_is_open())
    {
        dl->state = DL_STATE_CHANGE;
    }
    else if (!popup_close_requested())
    {
        switch (event_queue_peek())
        {
        case DL_EVENT_BOOT_READY:
            popup_close();
            dl->nextState = DL_STATE_FADE_OUT;
            break;
        case DL_EVENT_CANCELLED:
            popup_close();
            dl->nextState = DL_STATE_CANCELLED;
            break;
        case EVENT_NONE:
            if (!dl->bootRequested && bar_button_pushed(DL_BUTTON_B))
            {
                dl_cancel();
            }
            break;
        default:
            (void)event_queue_dequeue();
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_download_done

  Original:     0x02368DFC
 *---------------------------------------------------------------------------*/
void dl_state_download_done(DLWork *dl)
{
    dl->state = DL_STATE_WAIT_BOOT;
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_download

  Description:  receiving the program (B cancels).

  Original:     0x02368E08
 *---------------------------------------------------------------------------*/
void dl_state_download(DLWork *dl)
{
    if (!popup_is_open())
    {
        dl->state = DL_STATE_CHANGE;
    }
    else if (!popup_close_requested())
    {
        switch (event_queue_peek())
        {
        case DL_EVENT_CONNECT_FAILED:
        case DL_EVENT_REFUSED:
        case DL_EVENT_DISCONNECTED:
        case DL_EVENT_ERROR:
            dl_end_child();
            popup_close();
            dl->nextState = DL_STATE_ERROR;
            break;
        case DL_EVENT_RECV_COMPLETE:
            dl->nextState = DL_STATE_DOWNLOAD_DONE;
            dl->state = DL_STATE_CHANGE;
            break;
        case DL_EVENT_CANCELLED:
            popup_close();
            dl->nextState = DL_STATE_CANCELLED;
            break;
        case EVENT_NONE:
            if (bar_button_pushed(DL_BUTTON_B))
            {
                dl_cancel();
            }
            break;
        default:
            (void)event_queue_dequeue();
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_request

  Description:  waits for the parent to accept our download request
                (B cancels).

  Original:     0x02368EA0
 *---------------------------------------------------------------------------*/
void dl_state_request(DLWork *dl)
{
    if (!popup_is_open())
    {
        dl->state = DL_STATE_CHANGE;
    }
    else if (!popup_close_requested())
    {
        switch (event_queue_peek())
        {
        case DL_EVENT_ACCEPTED:
            dl->nextState = DL_STATE_DOWNLOAD;
            dl->state = DL_STATE_CHANGE;
            break;
        case DL_EVENT_CONNECT_FAILED:
        case DL_EVENT_REFUSED:
        case DL_EVENT_DISCONNECTED:
        case DL_EVENT_ERROR:
            dl_end_child();
            popup_close();
            dl->nextState = DL_STATE_ERROR;
            break;
        case DL_EVENT_MEMBER_FULL:
            dl_end_child();
            popup_close();
            dl->nextState = DL_STATE_MEMBER_FULL;
            break;
        case DL_EVENT_CANCELLED:
            popup_close();
            dl->nextState = DL_STATE_CANCELLED;
            break;
        case EVENT_NONE:
            if (bar_button_pushed(DL_BUTTON_B))
            {
                dl_cancel();
            }
            break;
        default:
            (void)event_queue_dequeue();
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_connect

  Description:  connecting to the parent (B cancels).

  Original:     0x02368F48
 *---------------------------------------------------------------------------*/
void dl_state_connect(DLWork *dl)
{
    if (!popup_is_open())
    {
        dl->state = DL_STATE_CHANGE;
    }
    else if (!popup_close_requested())
    {
        switch (event_queue_peek())
        {
        case DL_EVENT_CONNECT_FAILED:
        case DL_EVENT_REFUSED:
        case DL_EVENT_DISCONNECTED:
        case DL_EVENT_ERROR:
            dl_end_child();
            popup_close();
            dl->nextState = DL_STATE_ERROR;
            break;
        case DL_EVENT_CONNECTED:
            dl->nextState = DL_STATE_REQUEST;
            dl->state = DL_STATE_CHANGE;
            break;
        case DL_EVENT_CANCELLED:
            popup_close();
            dl->nextState = DL_STATE_CANCELLED;
            break;
        case EVENT_NONE:
            if (bar_button_pushed(DL_BUTTON_B))
            {
                dl_cancel();
            }
            break;
        default:
            (void)event_queue_dequeue();
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_confirm

  Description:  "download this game?": A connects, B goes back to the list.

  Original:     0x02368FE0
 *---------------------------------------------------------------------------*/
void dl_state_confirm(DLWork *dl)
{
    if (!popup_is_open())
    {
        dl->state = DL_STATE_CHANGE;
    }
    else if (!popup_close_requested())
    {
        if (bar_button_pushed(DL_BUTTON_A))
        {
            snd_play_se(26);
            popup_close();
            dl->nextState = DL_STATE_CONNECT;
        }
        else if (bar_button_pushed(DL_BUTTON_B))
        {
            int     game = gamelist_selected_game(&dl->list);

            if (!(DL_GAME_FLAGS(dl->recvStatus) & (1 << game)))
            {
                gamelist_remove_all(&dl->list);
            }
            snd_play_se(32);
            snd_play_seq(30, &dl->soundHandle);
            bar_set_button_text(42, 1);
            bar_set_button_text(35, 0);
            popup_close();
            dl->nextState = DL_STATE_GAME_LIST;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_game_list

  Description:  list of the games offered: a game is chosen (touch or A),
                B asks to quit; back to the search when no game is left.

  Original:     0x0236907C
 *---------------------------------------------------------------------------*/
void dl_state_game_list(DLWork *dl)
{
    gamelist_update(&dl->list, &dl->recvStatus);
    MB_SetGameInfoRecvLock(FALSE);
    if (bar_ok_is_shown() && gamelist_choose(&dl->list))
    {
        MB_SetGameInfoRecvLock(TRUE);
        snd_play_se(26);
        bar_set_button_text(41, 1);
        bar_set_button_text(37, 0);
        dl->nextState = DL_STATE_CONFIRM;
        dl->state = DL_STATE_CHANGE;
    }
    else if (bar_ok_is_shown() && bar_button_pushed(DL_BUTTON_B))
    {
        snd_play_se(26);
        dl->nextState = DL_STATE_QUIT_CONFIRM;
        dl->state = DL_STATE_CHANGE;
    }
    else if (DL_GAME_FLAGS(dl->recvStatus) == 0)
    {
        dl->nextState = DL_STATE_SEARCH;
        dl->state = DL_STATE_CHANGE;
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_search

  Description:  searching for parents; B asks to quit.

  Original:     0x02369114
 *---------------------------------------------------------------------------*/
void dl_state_search(DLWork *dl)
{
    gamelist_update(&dl->list, &dl->recvStatus);
    if (!popup_is_open())
    {
        bar_hide();
        dl->state = DL_STATE_CHANGE;
    }
    else if (!popup_close_requested())
    {
        if (DL_GAME_FLAGS(dl->recvStatus) != 0)
        {
            popup_close();
            dl->nextState = DL_STATE_GAME_LIST;
        }
        else if (bar_button_pushed(DL_BUTTON_B))
        {
            snd_play_se(26);
            popup_close();
            dl->nextState = DL_STATE_QUIT_CONFIRM;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_wait_init

  Description:  waits for the end of the wireless start.

  Original:     0x02369178
 *---------------------------------------------------------------------------*/
void dl_state_wait_init(DLWork *dl)
{
    int     event = event_queue_peek();

    if (event != EVENT_NONE)
    {
        if (event == DL_EVENT_INIT_COMPLETE)
        {
            snd_play_seq(30, &dl->soundHandle);
            (void)event_queue_dequeue();
            dl->nextState = DL_STATE_SEARCH;
            dl->state = DL_STATE_CHANGE;
        }
        else
        {
            (void)event_queue_dequeue();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_start_child

  Description:  starts the multiboot child (new tgid each time).

  Original:     0x023691C0
 *---------------------------------------------------------------------------*/
void dl_state_start_child(DLWork *dl)
{
    event_queue_reset();
    gamelist_empty(&dl->list);
    sTgid++;
    (void)MB_Init(sMbWork, &dl->user, 0, 0, sTgid, 2);
    MB_CommSetChildStateCallback(dl_child_state_callback);
    if (MB_StartChild() == 0)
    {
        OSIntrMode enabled = OS_DisableInterrupts();

        dl->bootable = 1;
        dl->childActive = 1;
        dl->initPending = 1;
        dl->powerOff = 0;
        dl->connected = 0;
        sDL.childEnded = 0;
        dl->stateTimer = 0;
        dl->state = DL_STATE_WAIT_INIT;
        (void)OS_RestoreInterrupts(enabled);
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_state_fade_in

  Description:  blends the sub screen in (15 frames).

  Original:     0x02369260
 *---------------------------------------------------------------------------*/
void dl_state_fade_in(DLWork *dl)
{
    if (++dl->stateTimer <= 15)
    {
        int     alpha = (dl->stateTimer << 4) / 15;

        G2S_ChangeBlendAlpha(alpha, 16 - alpha);
    }
    else
    {
        snd_stop_capture();
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG0, 16, 0);
        dl->stateTimer = 0;
        dl->state = DL_STATE_START_CHILD;
    }
}

/*---------------------------------------------------------------------------*
  Name:         dl_boot_brightness_step

  Description:  brightness before the boot: fade in, hold, fade out.

  Returns:      TRUE when the sequence is over

  Original:     0x023692DC
 *---------------------------------------------------------------------------*/
BOOL dl_boot_brightness_step(DLWork *dl)
{
    BOOL    done = FALSE;
    int     frame = ++dl->stateTimer;

    if (frame <= 15)
    {
        int     brightness = (frame << 4) / 30;

        GX_SetMasterBrightness(16 - brightness);
        GXS_SetMasterBrightness(16 - brightness);
    }
    else if (frame <= 75)
    {
        GX_SetMasterBrightness(0);
        GXS_SetMasterBrightness(0);
    }
    else if (frame <= 90)
    {
        int     brightness = ((frame - 75) << 4) / 30;

        GX_SetMasterBrightness(brightness);
        GXS_SetMasterBrightness(brightness);
    }
    else
    {
        done = TRUE;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         dl_cancel, dl_end_child

  Description:  B: cancels the download; stops the multiboot child and waits
                until it is cancelled.

  Original:     0x02369360, 0x02369374
 *---------------------------------------------------------------------------*/
void dl_cancel(void)
{
    snd_play_se(32);
    dl_end_child();
}

void dl_end_child(void)
{
    OSIntrMode enabled = OS_DisableInterrupts();

    if (MB_IsEnd() == 0)
    {
        sDL.cancelling = 1;
        if (MB_End() == 0)
        {
            (void)OS_RestoreInterrupts(enabled);
            while (sDL.cancelling)
            {
            }
            sDL.childEnded = 1;
            return;
        }
    }
    sDL.cancelling = 0;
    (void)OS_RestoreInterrupts(enabled);
}

/*---------------------------------------------------------------------------*
  Name:         dl_child_state_callback

  Description:  multiboot child state callback: posts the events for the
                state handlers.

  Original:     0x023693BC
 *---------------------------------------------------------------------------*/
void dl_child_state_callback(u32 status, void *arg)
{
    switch (status)
    {
    case MB_COMM_CSTATE_CANCELLED:
        (void)queue_event(DL_EVENT_CANCELLED);
        sDL.cancelling = 0;
        break;
    case MB_COMM_CSTATE_ERROR:
        (void)queue_event(DL_EVENT_ERROR);
        break;
    }
    if (!sDL.cancelling)
    {
        switch (status)
        {
        case MB_COMM_CSTATE_INIT_COMPLETE:
            (void)queue_event(DL_EVENT_INIT_COMPLETE);
            sDL.initPending = 0;
            break;
        case MB_COMM_CSTATE_CONNECT:
            (void)queue_event(DL_EVENT_CONNECTED);
            break;
        case MB_COMM_CSTATE_CONNECT_FAILED:
            (void)queue_event(DL_EVENT_CONNECT_FAILED);
            break;
        case MB_COMM_CSTATE_DLINFO_ACCEPTED:
            (void)queue_event(DL_EVENT_ACCEPTED);
            MI_CpuCopy16(arg, sDownloadInfo, sizeof(sDownloadInfo));
            break;
        case MB_COMM_CSTATE_REQ_REFUSED:
            (void)queue_event(DL_EVENT_REFUSED);
            break;
        case MB_COMM_CSTATE_RECV_COMPLETE:
            (void)queue_event(DL_EVENT_RECV_COMPLETE);
            break;
        case MB_COMM_CSTATE_BOOTREQ_ACCEPTED:
            sDL.bootRequested = 1;
            break;
        case MB_COMM_CSTATE_BOOT_READY:
            (void)queue_event(DL_EVENT_BOOT_READY);
            break;
        case MB_COMM_CSTATE_DISCONNECTED_BY_PARENT:
            (void)queue_event(DL_EVENT_DISCONNECTED);
            break;
        case MB_COMM_CSTATE_MEMBER_FULL:
            (void)queue_event(DL_EVENT_MEMBER_FULL);
            break;
        }
    }
}
