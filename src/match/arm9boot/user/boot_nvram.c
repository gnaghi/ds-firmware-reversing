/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_nvram.c

  User settings in the firmware flash: two copies of NVRAMConfig (CRC,
  save counter, field checks), read at boot and written alternately, through
  the NVRAM commands of the ARM7 (PXI tag 4).

  Original functions: 0x02327EEC, 0x02328288 .. 0x02328505 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt speed (as boot_system.c), NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_nvram.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

#define FW_NVRAM_TAG            4               /* PXI tag of the NVRAM commands */
/* nvram_run states */
#define FW_NVRAM_READ           1
#define FW_NVRAM_WRITE          2               /* write enable, then page write */
#define FW_NVRAM_PAGE_WRITE     3
#define FW_NVRAM_CHECK_WEL      4
#define FW_NVRAM_WAIT_WIP       5
#define FW_NVRAM_RESET          6

#define FW_NVRAM_SR_WIP         0x01            /* status: write in progress */
#define FW_NVRAM_SR_WEL         0x02            /* status: write enabled */
#define FW_NVRAM_SR_ERROR       0x20
#define FW_NVRAM_SETTINGS       (*(u32 *)(HW_RED_RESERVED + 0x68))  /* flash offset of the settings */
#define FW_CONFIG_VERSION       5
#define FW_CONFIG_OPTION_OF(c)  (*(FWConfigOption *)&(c)->ncd.option)

/* one copy of the settings in the flash: 256-byte apart, 128 bytes used */
typedef struct FWConfigBlock
{
    NVRAMConfigData ncd;                /* +0x00 */
    u16         saveCount;              /* +0x70 */
    u16         crc16;                  /* +0x72 */
    u8          pad74[12];
}
FWConfigBlock;


u16             nvram_pxi_callback(PXIFifoTag tag, u32 data, BOOL err);
BOOL            nvram_run(int state, u32 addr, u16 size, void *buf);
BOOL            settings_select_copy(FWConfigBlock *config);
void            settings_write(NVRAMConfig *config);
BOOL            settings_check_fields(const FWConfigBlock *config);
BOOL            settings_read(NVRAMConfig *config);

static u16      sCurrent = 0xFF;        /* 0x02330690: copy in use */
static u16      sPxiResult;             /* 0x02355F2C */
static u16      sSaveCount;             /* 0x02355F30 */
static BOOL     sPxiDone;               /* 0x02355F34 */
static FWConfigBlock sConfig[2] ATTRIBUTE_ALIGN(32);  /* 0x02355F40 */

/*---------------------------------------------------------------------------*
  Name:         nvram_pxi_callback

  Description:  PXI callback of the NVRAM commands.

  Original:     0x02327EEC
 *---------------------------------------------------------------------------*/
u16 nvram_pxi_callback(PXIFifoTag tag, u32 data, BOOL err)
{
#pragma unused(tag)
    sPxiResult = (u16)(data & 0xFF);
    sPxiDone = TRUE;
    if (err)
    {
        sPxiResult = 0xFF;
    }
    return sPxiResult;
}

/*---------------------------------------------------------------------------*
    NVRAM commands to the ARM7 (SPI PXI packets, as the NitroSDK tp.c / pm.c)
 *---------------------------------------------------------------------------*/
static inline BOOL NVRAMi_Read(u32 addr, u16 size, void *buf)
{
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG,
                               SPI_PXI_START_BIT | (0 << SPI_PXI_INDEX_SHIFT)
                               | (SPI_PXI_COMMAND_NVRAM_READ << 8) | ((addr >> 16) & 0x00ff), 0))
    {
        return FALSE;
    }
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG, (1 << SPI_PXI_INDEX_SHIFT) | (addr & 0x0000ffff), 0))
    {
        return FALSE;
    }
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG, (2 << SPI_PXI_INDEX_SHIFT) | ((size >> 16) & 0x0000ffff), 0))
    {
        return FALSE;
    }
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG, (3 << SPI_PXI_INDEX_SHIFT) | (size & 0x0000ffff), 0))
    {
        return FALSE;
    }
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG, (4 << SPI_PXI_INDEX_SHIFT) | ((u32)buf >> 16), 0))
    {
        return FALSE;
    }
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG,
                               SPI_PXI_END_BIT | (5 << SPI_PXI_INDEX_SHIFT) | ((u32)buf & 0x0000ffff), 0))
    {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL NVRAMi_WriteEnable(void)
{
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG,
                               SPI_PXI_START_BIT | SPI_PXI_END_BIT | (0 << SPI_PXI_INDEX_SHIFT)
                               | (SPI_PXI_COMMAND_NVRAM_WREN << 8), 0))
    {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL NVRAMi_PageWrite(u32 addr, u16 size, const void *buf)
{
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG,
                               SPI_PXI_START_BIT | (0 << SPI_PXI_INDEX_SHIFT)
                               | (SPI_PXI_COMMAND_NVRAM_PW << 8) | ((addr >> 16) & 0x00ff), 0))
    {
        return FALSE;
    }
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG, (1 << SPI_PXI_INDEX_SHIFT) | (addr & 0x0000ffff), 0))
    {
        return FALSE;
    }
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG, (2 << SPI_PXI_INDEX_SHIFT) | size, 0))
    {
        return FALSE;
    }
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG, (3 << SPI_PXI_INDEX_SHIFT) | ((u32)buf >> 16), 0))
    {
        return FALSE;
    }
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG,
                               SPI_PXI_END_BIT | (4 << SPI_PXI_INDEX_SHIFT) | ((u32)buf & 0x0000ffff), 0))
    {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL NVRAMi_ReadStatus(u8 *status)
{
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG,
                               SPI_PXI_START_BIT | (0 << SPI_PXI_INDEX_SHIFT)
                               | (SPI_PXI_COMMAND_NVRAM_RDSR << 8) | ((u32)status >> 24), 0))
    {
        return FALSE;
    }
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG, (1 << SPI_PXI_INDEX_SHIFT) | (((u32)status >> 8) & 0x0000ffff), 0))
    {
        return FALSE;
    }
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG,
                               SPI_PXI_END_BIT | (2 << SPI_PXI_INDEX_SHIFT) | (((u32)status << 8) & 0x0000ff00), 0))
    {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL NVRAMi_SoftwareReset(void)
{
    if (0 > PXI_SendWordByFifo(FW_NVRAM_TAG,
                               SPI_PXI_START_BIT | SPI_PXI_END_BIT | (0 << SPI_PXI_INDEX_SHIFT)
                               | (SPI_PXI_COMMAND_NVRAM_SR << 8), 0))
    {
        return FALSE;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         nvram_run

  Description:  runs an NVRAM operation on the ARM7: read, or write enable +
                page write + wait for the end of the write (4 s at most,
                software reset on error).

  Returns:      TRUE when done

  Original:     0x02327F18
 *---------------------------------------------------------------------------*/
BOOL nvram_run(int state, u32 addr, u16 size, void *buf)
{
    BOOL    sent = FALSE;
    OSTick  start;
    u8     *status = (u8 *)&sConfig[1];

    for (;;)
    {
        if (!sent)
        {
            sPxiDone = FALSE;
            switch (state)
            {
            case FW_NVRAM_READ:
                sent = NVRAMi_Read(addr, size, buf);
                break;
            case FW_NVRAM_WRITE:
                sent = NVRAMi_WriteEnable();
                break;
            case FW_NVRAM_PAGE_WRITE:
                sent = NVRAMi_PageWrite(addr, size, buf);
                start = OS_GetTick();
                break;
            case FW_NVRAM_CHECK_WEL:
            case FW_NVRAM_WAIT_WIP:
                sent = NVRAMi_ReadStatus(status);
                break;
            case FW_NVRAM_RESET:
                sent = NVRAMi_SoftwareReset();
                break;
            }
        }
        else if (sPxiDone == TRUE)
        {
            sent = FALSE;
            if (sPxiResult == SPI_PXI_RESULT_SUCCESS)
            {
                switch (state)
                {
                case FW_NVRAM_READ:
                    return TRUE;
                case FW_NVRAM_WRITE:
                    state = FW_NVRAM_CHECK_WEL;
                    break;
                case FW_NVRAM_PAGE_WRITE:
                    state = FW_NVRAM_WAIT_WIP;
                    break;
                case FW_NVRAM_CHECK_WEL:
                case FW_NVRAM_WAIT_WIP:
                    DC_InvalidateRange(status, 1);
                    if (state == FW_NVRAM_CHECK_WEL)
                    {
                        if (*status & FW_NVRAM_SR_WEL)
                        {
                            state = FW_NVRAM_PAGE_WRITE;
                        }
                        else
                        {
                            return FALSE;
                        }
                    }
                    else
                    {
                        if (!(*status & FW_NVRAM_SR_WIP))
                        {
                            return TRUE;
                        }
                        if ((*status & FW_NVRAM_SR_ERROR)
                            || OS_TicksToMilliSeconds(OS_GetTick() - start) > 4000)
                        {
                            state = FW_NVRAM_RESET;
                        }
                        else
                        {
                            SVC_WaitByLoop(0x4000);
                        }
                    }
                    break;
                case FW_NVRAM_RESET:
                    return sent;
                }
            }
            else
            {
                return sent;
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         settings_select_copy

  Description:  checks the two copies and selects the newest valid one.

  Returns:      TRUE when no copy is valid

  Original:     0x02328288
 *---------------------------------------------------------------------------*/
BOOL settings_select_copy(FWConfigBlock *config)
{
    u16     valid = 0;
    u16     i;

    for (i = 0; i < 2; i++)
    {
        FWConfigBlock *copy = &config[i];
        u16     crc = SVC_GetCRC16(0xFFFF, copy, sizeof(NVRAMConfigData));

        if (crc == copy->crc16
            && copy->saveCount < 0x80 && copy->ncd.version == FW_CONFIG_VERSION && settings_check_fields(copy))
        {
            valid |= 1 << i;
        }
    }
    if (valid == 3)
    {
        if ((u8)((config[0].saveCount + 1) & 0x7F) == config[1].saveCount)
        {
            sCurrent = 1;
        }
        else
        {
            sCurrent = 0;
        }
    }
    else if (valid)
    {
        for (sCurrent = 0; sCurrent < 2; sCurrent++)
        {
            if (valid & (1 << sCurrent))
            {
                break;
            }
        }
    }
    else
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         settings_write

  Description:  writes the settings to the other copy (8 tries).

  Original:     0x02328348
 *---------------------------------------------------------------------------*/
void settings_write(NVRAMConfig *config)
{
    FWConfigBlock *buf = sConfig;
    int     retry;

    if (sCurrent == 0xFF && settings_read(NULL))
    {
        sCurrent = 0;
    }
    config->ncd.version = FW_CONFIG_VERSION;
    buf->ncd = config->ncd;
    buf->crc16 = SVC_GetCRC16(0xFFFF, buf, sizeof(NVRAMConfigData));
    buf->saveCount = sSaveCount;
    sSaveCount = (u8)((sSaveCount + 1) & 0x7F);
    DC_FlushRange(buf, sizeof(FWConfigBlock));
    retry = 8;
    while (retry--)
    {
        sCurrent ^= 1;
        if (nvram_run(FW_NVRAM_WRITE, FW_NVRAM_SETTINGS + (sCurrent << 8), sizeof(FWConfigBlock), buf))
        {
            break;
        }
        SVC_WaitByLoop(0x4000);
    }
}

/*---------------------------------------------------------------------------*
  Name:         settings_check_fields

  Description:  checks the fields of a copy of the settings.

  Original:     0x023283FC
 *---------------------------------------------------------------------------*/
BOOL settings_check_fields(const FWConfigBlock *config)
{
    if (FW_CONFIG_OPTION_OF(config).input_language && FW_CONFIG_OPTION_OF(config).language >= NVRAM_CONFIG_LANG_CODE_MAX)
    {
        return FALSE;
    }
    if (FW_CONFIG_OPTION_OF(config).input_birthday
        && (config->ncd.owner.birthday.month > 12 || config->ncd.owner.birthday.day > 31))
    {
        return FALSE;
    }
    if (FW_CONFIG_OPTION_OF(config).input_nickname && config->ncd.owner.nickname.length > NVRAM_CONFIG_NICKNAME_LENGTH)
    {
        return FALSE;
    }
    if (config->ncd.owner.comment.length > NVRAM_CONFIG_COMMENT_LENGTH)
    {
        return FALSE;
    }
    if (config->ncd.alarm.hour > 23 || config->ncd.alarm.minute > 59)
    {
        return FALSE;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         settings_read

  Description:  reads both copies; copies the selected one to config.

  Returns:      TRUE when no copy is valid

  Original:     0x02328474
 *---------------------------------------------------------------------------*/
BOOL settings_read(NVRAMConfig *config)
{
    BOOL    noValidCopy = FALSE;
    FWConfigBlock *buf = sConfig;

    PXI_SetFifoRecvCallback(FW_NVRAM_TAG, (PXIFifoCallback)nvram_pxi_callback);
    while (!nvram_run(FW_NVRAM_READ, FW_NVRAM_SETTINGS, sizeof(FWConfigBlock), buf))
    {
    }
    while (!nvram_run(FW_NVRAM_READ, FW_NVRAM_SETTINGS + 0x100, sizeof(FWConfigBlock), buf + 1))
    {
    }
    DC_InvalidateRange(buf, sizeof(FWConfigBlock) * 2);
    if (settings_select_copy(buf))
    {
        noValidCopy = TRUE;
        sSaveCount = 1;
    }
    else
    {
        FWConfigBlock *copy = &buf[sCurrent];

        sSaveCount = (u8)((copy->saveCount + 1) & 0x7F);
        if (config)
        {
            SVC_CpuCopy(copy, config, sizeof(NVRAMConfigData), 16);
        }
    }
    return noValidCopy;
}
