/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_info.c

  Boot information: decisions taken at start-up from the user settings,
  the keys held, the card and its header (settings to enter, auto-boot,
  skip of the menu).

  Original functions: 0x02325734 .. 0x023259D7 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_info.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

/* ROM header of the inserted card, byte 0x1F (bit 2: start without the menu) */
typedef struct FWRomFlags
{
    u8      rsv0:2;
    u8      autoStart:1;
    u8      rsv3:5;
}
FWRomFlags;

#define FW_ROM_FLAGS                (*(FWRomFlags *)(HW_ROM_HEADER_BUF + 0x1F))

#define FW_KEYS_SETTINGS    (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_L | PAD_BUTTON_X | PAD_BUTTON_Y)
#define FW_KEYS_SKIP        (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_R | PAD_BUTTON_X | PAD_BUTTON_Y)

FWBootInfo     *boot_info_get(void);
void            boot_info_init(void);
void            boot_info_check_agb_start(void);
void            boot_info_compute(void);

static FWBootInfo sInfo;                /* 0x023549F0 */

/*---------------------------------------------------------------------------*
  Name:         boot_info_get

  Original:     0x02325734
 *---------------------------------------------------------------------------*/
FWBootInfo *boot_info_get(void)
{
    return &sInfo;
}

/*---------------------------------------------------------------------------*
  Name:         boot_info_init

  Description:  clears the boot information.

  Original:     0x0232573C
 *---------------------------------------------------------------------------*/
void boot_info_init(void)
{
    *(u32 *)&sInfo = 0;
    sInfo.frameCount = 0;
    sInfo.lidBacklight = 1;
    sInfo.backlightOn = 1;
}

/*---------------------------------------------------------------------------*
  Name:         boot_info_check_agb_start

  Description:  decides startAgb (GBA cartridge started at once): setup keys
                held, or auto mode with a GBA cartridge and no DS card or with
                B held for half a second.

  Original:     0x02325760
 *---------------------------------------------------------------------------*/
void boot_info_check_agb_start(void)
{
    FWBootInfo *info = boot_info_get();
    u16     keys = PAD_Read();

    if (info->startCard)
    {
        return;
    }
    if (info->needsSetup && (keys & FW_KEYS_SETTINGS) == FW_KEYS_SETTINGS)
    {
        info->startAgb = 1;
        return;
    }
    if (!FW_CONFIG_OPTION.autoBoot)
    {
        return;
    }
    if (!((FW_BOOT_STATUS & FW_STATUS_AGB) ? TRUE : FALSE))
    {
        return;
    }
    if (info->startHeld)
    {
        return;
    }
    if (!((FW_BOOT_STATUS & FW_STATUS_CARD) ? TRUE : FALSE))
    {
        info->startAgb = 1;
        return;
    }
    {
        int     i = 0;

        while (keys & PAD_BUTTON_B)
        {
            SVC_WaitVBlankIntr();
            keys = PAD_Read();
            if (++i >= 30)
            {
                info->startAgb = 1;
                return;
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         boot_info_compute

  Description:  computes the boot information from the user settings, the
                keys, the card.

  Original:     0x02325840
 *---------------------------------------------------------------------------*/
void boot_info_compute(void)
{
    FWBootInfo *info = boot_info_get();
    u16     keys = PAD_Read();
    BOOL    startCard;
    BOOL    cardStarts;

    info->settingsLost = FW_CONFIG_OPTION.settingsLost;
    info->settingsIncomplete = !(FW_CONFIG_OPTION.input_birthday & (FW_CONFIG_OPTION.input_rtc & (FW_CONFIG_OPTION.input_favoriteColor
                 & (FW_CONFIG_OPTION.input_language & FW_CONFIG_OPTION.input_nickname))));
    info->languageSet = FW_CONFIG_OPTION.input_language;
    info->needsSetup = info->settingsIncomplete | info->settingsLost;
    info->startHeld = (keys & PAD_BUTTON_START) ? 1 : 0;

    startCard = FALSE;
    cardStarts = FALSE;
    if (((FW_BOOT_STATUS & FW_STATUS_CARD) ? TRUE : FALSE) && info->needsSetup)
    {
        cardStarts = TRUE;
    }
    if (cardStarts && (keys & FW_KEYS_SKIP) == FW_KEYS_SKIP)
    {
        startCard = TRUE;
    }
    info->startCard = startCard;

    cardStarts = FALSE;
    if ((FW_BOOT_STATUS & FW_STATUS_CARD) ? TRUE : FALSE)
    {
        BOOL    romAutoStart = FALSE;

        if (((FW_BOOT_STATUS & FW_STATUS_CARD) ? TRUE : FALSE) && FW_ROM_FLAGS.autoStart)
        {
            romAutoStart = TRUE;
        }
        if (romAutoStart)
        {
            cardStarts = TRUE;
        }
    }
    info->startCard = info->startCard | cardStarts;

    {
        BOOL    autoBoot = FALSE;
        BOOL    autoBootSet = FALSE;

        if (FW_CONFIG_OPTION.autoBoot && ((FW_BOOT_STATUS & FW_STATUS_CARD) ? TRUE : FALSE))
        {
            autoBootSet = TRUE;
        }
        if (autoBootSet && !info->startHeld)
        {
            autoBoot = TRUE;
        }
        info->autoStart = autoBoot;
    }
}

