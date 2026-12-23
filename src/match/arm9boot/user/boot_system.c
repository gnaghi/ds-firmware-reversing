/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_system.c

  System helpers of the ARM9 boot: CRC checks of the boot parts, backlight,
  system area copies, Game Pak header (module information), Nintendo logo
  check, card header / banner reads, RTC adjust, touch panel calibration,
  user settings repair, LCDC VRAM clear.

  Original functions: 0x02326D74 .. 0x02327341 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt speed (as the SDK libraries), NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_system.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

#define FW_CTRDG_LOCK_ID        109
#define FW_BANNER_SIZE          0x840

#define FW_BOOT_CRC_DATA            (*(u16 *)(HW_RED_RESERVED + 0x74))
#define FW_BOOT_SETTINGS_BAD        (*(u32 *)(HW_RED_RESERVED + 0x64))
#define FW_BOOT_DOWNLOAD            (*(u8 *)(HW_RED_RESERVED + 0x7A))
#define FW_BOOT_RTC_LOST            (*(u8 *)(HW_RED_RESERVED + 0x18))
#define FW_ROM_HEADER_ROM_SIZE      (*(u32 *)(HW_ROM_HEADER_BUF + 0x80))
#define FW_ROM_HEADER_BANNER        (*(u32 *)(HW_ROM_HEADER_BUF + 0x68))
#define FW_ROM_HEADER_LOGO_CRC      (*(u16 *)(HW_ROM_HEADER_BUF + 0x15C))
#define FW_ROM_HEADER_HEADER_CRC    (*(u16 *)(HW_ROM_HEADER_BUF + 0x15E))
#define FW_SYS_HEADER_CRC           (*(u16 *)(HW_RED_RESERVED + 0x08))

extern u8 fwGuiCode[];                  /* 0x02358B20 */
extern u8 gui_data_start[];             /* 0x023A4760 */
extern u32      decomp_huffman(void *src, void *dst);

void            boot_check_gui_crc(void);
void            boot_check_data_crc(void);
void            backlight_on(void);
void            boot_copy_check_info(void);
void            ctrdg_init_module_info(void);
BOOL            logo_is_valid(const u16 *logo);
BOOL            card_header_is_valid(void);
void            boot_send_arm7(u32 data);
void            rtc_apply_clock_adjust(void);
void            tp_apply_calibration(void);
void            card_check_ac_mark(void);
void            card_read_banner(void);
BOOL            card_get_banner(void *dst);
BOOL            rtc_time_is_valid(const RTCTime *time);
BOOL            rtc_date_is_valid(const RTCDate *date);
void            settings_repair(void);
void            vram_clear_ab(void);

static BOOL     sBannerValid;           /* 0x02355604 */
/* Game Pak header copy (0x02355620). Two members on purpose: the DMA of the second part targets
   `tail`, an address the compiler cannot derive from the `chb` register (the original pools it as a
   literal), while the fields read afterwards go through `chb`. */
static struct
{
    u8      head[0x80];                     /* the part already read by the BIOS */
    u8      tail[sizeof(CTRDGHeader) - 0x80];       /* 0x023556A0: DMA'd from the Game Pak */
}
sCtrdgHeaderBuf ATTRIBUTE_ALIGN(32);
static u8       sCardBuf[FW_BANNER_SIZE] ATTRIBUTE_ALIGN(32);   /* 0x023556E0 */

/*---------------------------------------------------------------------------*
  Name:         boot_check_gui_crc / boot_check_data_crc

  Description:  CRC checks of the decoded boot data.

  Original:     0x02326D74, 0x02326DE4
 *---------------------------------------------------------------------------*/
void boot_check_gui_crc(void)
{
    u32     size1 = decomp_huffman(fwGuiCode, (void *)0x022C0000);
    u32     size2 = decomp_huffman(fwBootParts.part4Dst, fwBootParts.part4Src);
    u16     crc;

    crc = SVC_GetCRC16(0xFFFF, fwGuiCode, size1);
    crc = SVC_GetCRC16(crc, fwBootParts.part4Dst, size2);
    DC_FlushAll();
    if (crc == fwBootParts.crcGui)
    {
        boot_set_status(FW_STATUS_GUI_CHECKED);
    }
    else
    {
        boot_set_status(FW_STATUS_GUI_CHECKED | FW_STATUS_GUI_BAD_CRC);
    }
}

void boot_check_data_crc(void)
{
    u32     size = decomp_huffman(gui_data_start, (void *)0x022C0000);
    u16     crc = SVC_GetCRC16(0xFFFF, gui_data_start, size);

    DC_FlushAll();
    if (crc == FW_BOOT_CRC_DATA)
    {
        boot_set_status(FW_STATUS_DATA_CRC_OK);
    }
}

/*---------------------------------------------------------------------------*
  Name:         backlight_on

  Description:  backlight back on at the user level.

  Original:     0x02326E28
 *---------------------------------------------------------------------------*/
void backlight_on(void)
{
    int     level = FW_CONFIG_OPTION.backLight;

    (void)PMi_WriteRegister(4, (u16)level);
    (void)PM_SetBackLight(PM_LCD_ALL, PM_BACKLIGHT_ON);
}

/*---------------------------------------------------------------------------*
  Name:         boot_copy_check_info

  Description:  copies the boot check information to the system area.

  Original:     0x02326E50
 *---------------------------------------------------------------------------*/
void boot_copy_check_info(void)
{
    MI_CpuCopyFast((void *)HW_RED_RESERVED, (void *)HW_BOOT_CHECK_INFO_BUF, 24);
    *(u16 *)(HW_BOOT_CHECK_INFO_BUF + 0x10) = *(u16 *)(HW_RED_RESERVED + 0x50);
    *(u8 *)(HW_BOOT_CHECK_INFO_BUF + 0x17) = *(u8 *)(HW_RED_RESERVED + 0x18);
}

/*---------------------------------------------------------------------------*
  Name:         ctrdg_init_module_info

  Description:  reads the Game Pak header and sets the cartridge module
                information (CTRDGi_InitModuleInfo of the firmware).

  Original:     0x02326E8C
 *---------------------------------------------------------------------------*/
void ctrdg_init_module_info(void)
{
    CTRDGHeader *const chb = (CTRDGHeader *)&sCtrdgHeaderBuf;
    OSIntrMode enabled;

    (void)OS_LockCartridge(FW_CTRDG_LOCK_ID);
    enabled = OS_DisableInterrupts();
    {
        MIProcessor proc = MI_GetMainMemoryPriority();
        MICartridgeRomCycle1st cycle1st = MI_GetCartridgeRomCycle1st();
        MICartridgeRomCycle2nd cycle2nd = MI_GetCartridgeRomCycle2nd();

        MI_SetCartridgeRomCycle1st(MI_CTRDG_ROMCYCLE1_18);
        MI_SetCartridgeRomCycle2nd(MI_CTRDG_ROMCYCLE2_6);
        MI_SetMainMemoryPriority(MI_PROCESSOR_ARM9);
        MI_DmaCopy16(0, (void *)(HW_CTRDG_ROM + 0x80), sCtrdgHeaderBuf.tail, sizeof(sCtrdgHeaderBuf.tail));
        MI_SetMainMemoryPriority(proc);
        MI_SetCartridgeRomCycle1st(cycle1st);
        MI_SetCartridgeRomCycle2nd(cycle2nd);
    }
    (void)OS_RestoreInterrupts(enabled);
    (void)OS_UnLockCartridge(FW_CTRDG_LOCK_ID);
    {
        CTRDGModuleInfo *cip = CTRDGi_GetModuleInfoAddr();
        int     i;

        cip->moduleID.raw = chb->moduleID;
        for (i = 0; i < 3; i++)
        {
            cip->exLsiID[i] = chb->exLsiID[i];
        }
        cip->makerCode = chb->makerCode;
        cip->gameCode = chb->gameCode;
    }
}

/*---------------------------------------------------------------------------*
  Name:         logo_is_valid

  Description:  compares a Nintendo logo with the one of the ARM9 BIOS.

  Original:     0x02326F60
 *---------------------------------------------------------------------------*/
BOOL logo_is_valid(const u16 *logo)
{
    const u16 *rom = (const u16 *)CTRDG_SYSROM9_NINLOGO_ADR;
    u16     count = CTRDG_AGB_NINLOGO_SIZE / 2;

    while (count--)
    {
        if (*rom++ != *logo++)
        {
            return FALSE;
        }
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         card_header_is_valid

  Description:  TRUE when the card header is valid (logo CRC and header CRC).

  Original:     0x02326F9C
 *---------------------------------------------------------------------------*/
BOOL card_header_is_valid(void)
{
    if (FW_ROM_HEADER_LOGO_CRC == 0xCF56 && FW_ROM_HEADER_HEADER_CRC == FW_SYS_HEADER_CRC)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         boot_send_arm7

  Description:  sends a word to the ARM7 (PXI tag 2).

  Original:     0x02326FCC
 *---------------------------------------------------------------------------*/
void boot_send_arm7(u32 data)
{
    (void)PXI_SendWordByFifo(2, data, FALSE);
}

/*---------------------------------------------------------------------------*
  Name:         rtc_apply_clock_adjust

  Description:  sets the RTC clock adjust of the user settings.

  Original:     0x02326FDC
 *---------------------------------------------------------------------------*/
void rtc_apply_clock_adjust(void)
{
    RTCRawAdjust adjust;

    adjust.adjust = FW_CONFIG->ncd.option.rtcClockAdjust;
    (void)RTCi_SetRegAdjust(&adjust);
}

/*---------------------------------------------------------------------------*
  Name:         tp_apply_calibration

  Description:  sets the touch panel calibration of the user settings.

  Original:     0x02326FF8
 *---------------------------------------------------------------------------*/
void tp_apply_calibration(void)
{
    TPCalibrateParam param;

    (void)TP_CalcCalibrateParam(&param,
                                FW_CONFIG->ncd.tp.raw_x1, FW_CONFIG->ncd.tp.raw_y1,
                                FW_CONFIG->ncd.tp.dx1, FW_CONFIG->ncd.tp.dy1,
                                FW_CONFIG->ncd.tp.raw_x2, FW_CONFIG->ncd.tp.raw_y2,
                                FW_CONFIG->ncd.tp.dx2, FW_CONFIG->ncd.tp.dy2);
    TP_SetCalibrateParam(&param);
}

/*---------------------------------------------------------------------------*
  Name:         card_check_ac_mark

  Description:  checks the "ac" mark at the end of the card ROM.

  Original:     0x02327058
 *---------------------------------------------------------------------------*/
void card_check_ac_mark(void)
{
    u8     *buf = sCardBuf;
    u32     romEnd = FW_ROM_HEADER_ROM_SIZE;
    u32     blockAddr;
    s32     lockId;

    if (romEnd == 0)
    {
        romEnd = 0x01000000;
    }
    blockAddr = romEnd & ~0x1FF;
    if (!card_header_is_valid())
    {
        return;
    }
    lockId = OS_GetLockID();
    if (lockId != 0)
    {
        (void)OS_LockCard((u16)lockId);
        DC_FlushRange(buf, 0x200);
        card_read_rom(blockAddr, buf, 0x200);
        (void)OS_UnLockCard((u16)lockId);
        OS_ReleaseLockID((u16)lockId);
    }
    buf += romEnd & 0x1FF;
    if (buf[0] == 'a' && buf[1] == 'c')
    {
        FW_BOOT_DOWNLOAD = 1;
    }
    else
    {
        FW_BOOT_DOWNLOAD = 2;
    }
}

/*---------------------------------------------------------------------------*
  Name:         card_read_banner

  Description:  reads the card banner and checks its CRC.

  Original:     0x023270F4
 *---------------------------------------------------------------------------*/
void card_read_banner(void)
{
    u8     *buf = sCardBuf;
    s32     lockId;

    if (!card_header_is_valid() || FW_ROM_HEADER_BANNER == 0)
    {
        sBannerValid = FALSE;
        return;
    }
    lockId = OS_GetLockID();
    if (lockId != 0)
    {
        (void)OS_LockCard((u16)lockId);
        DC_FlushRange(buf, FW_BANNER_SIZE);
        card_read_rom(FW_ROM_HEADER_BANNER, buf, FW_BANNER_SIZE);
        (void)OS_UnLockCard((u16)lockId);
        OS_ReleaseLockID((u16)lockId);
    }
    if (*(u16 *)(buf + 2) != SVC_GetCRC16(0xFFFF, buf + 32, FW_BANNER_SIZE - 32))     /* banner CRC of bytes 32.. */
    {
        sBannerValid = FALSE;
        return;
    }
    sBannerValid = TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         card_get_banner

  Description:  copies the card banner when valid.

  Original:     0x02327194
 *---------------------------------------------------------------------------*/
BOOL card_get_banner(void *dst)
{
    if (!sBannerValid)
    {
        return FALSE;
    }
    MI_CpuCopy16(sCardBuf, dst, FW_BANNER_SIZE);
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         rtc_time_is_valid / rtc_date_is_valid

  Description:  validity of an RTC time / date.

  Original:     0x023271C8, 0x023271E4
 *---------------------------------------------------------------------------*/
BOOL rtc_time_is_valid(const RTCTime *time)
{
    if (time->hour > 23 || time->minute > 59 || time->second > 59)
    {
        return FALSE;
    }
    return TRUE;
}

BOOL rtc_date_is_valid(const RTCDate *date)
{
    if (date->year >= 100 || date->month < 1 || date->month > 12 || date->day < 1 || date->day > 31
        || date->week >= RTC_WEEK_MAX)
    {
        return FALSE;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         settings_repair

  Description:  repairs the user settings: defaults when they are invalid,
                date and time to enter again when the RTC lost them.

  Original:     0x0232720C
 *---------------------------------------------------------------------------*/
void settings_repair(void)
{
    RTCDate date;
    RTCTime time;

    FW_BOOT_SETTINGS_BAD = (u32)settings_read(FW_CONFIG);
    if (FW_BOOT_SETTINGS_BAD)
    {
        SVC_CpuClearFast(0, FW_CONFIG, sizeof(NVRAMConfigData));
        FW_CONFIG->ncd.version = 5;
        FW_CONFIG_OPTION.backLight = 2;
        FW_CONFIG_OPTION.language = NVRAM_CONFIG_LANG_ENGLISH;
        FW_CONFIG_OPTION.settingsLost = 1;
        FW_CONFIG->ncd.owner.birthday.month = 1;
        FW_CONFIG->ncd.owner.birthday.day = 1;
    }
    (void)RTC_GetDateTime(&date, &time);
    if (!rtc_date_is_valid(&date) || !rtc_time_is_valid(&time) || (FW_BOOT_RTC_LOST & 1))
    {
        FW_CONFIG_OPTION.input_rtc = 0;
        FW_CONFIG->ncd.option.rtcOffset = 0;
        FW_CONFIG->ncd.option.timezone = 0;
        settings_write(FW_CONFIG);
    }
}

/*---------------------------------------------------------------------------*
  Name:         vram_clear_ab

  Description:  clears VRAM A and B through the LCDC.

  Original:     0x02327324
 *---------------------------------------------------------------------------*/
void vram_clear_ab(void)
{
    GX_SetBankForLCDC(GX_VRAM_LCDC_A | GX_VRAM_LCDC_B);
    MI_CpuClearFast((void *)HW_LCDC_VRAM, 0x40000);
}
