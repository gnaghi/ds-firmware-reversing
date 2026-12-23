/*
 * nvram.c  --  SPI flash (NVRAM) driver of the ARM7 firmware (Part 2)
 *
 * FUNCTIONAL RECONSTRUCTION (firmware "user" code, to be reconstructed).
 * Rewritten from the Ghidra decompilation (src/arm7/boot/user/nvram.c),
 * base 0x037FA800. The SDK code (OS_*, SVC_*, SPI_*, Spi_*, Tp_*) is provided
 * by the NitroSDK (to be linked) -- here it is only called.
 *
 * The NVRAM flash is a device on the SPI bus (firmware = device 1). Accessed via
 * SPICNT (0x040001C0) / SPIDATA (0x040001C2). Standard JEDEC commands.
 */

#include "fw_os.h"
#include "fw_spi.h"         /* Spi_*, SPIi_*, Tp_*: firmware SPI helpers */
#include "fw_nvram.h"       /* prototypes NVRAM_* / Nvram_* + ctx */

/* SPI registers (REG_SPICNT/SPIDATA, SPICNT_BUSY, SPICNT_FLASH_HOLD/LAST)
 * and volatile types: provided by fw_hw.h (via fw_spi.h). */

/* Flash commands (FLASH_CMD_*): defined in fw_spi.h. */

/* Wait for the end of an SPI transfer (SPICNT busy bit). */
static inline void spi_wait_busy(void)
{
    while (REG_SPICNT & SPICNT_BUSY)
        SVC_WaitByLoop(1);
}

/* Original: boot_ReadFirmwareHeader @ 0x037FAB60
 * Reads the 0x2C bytes of the firmware header (flash offset 0) via the worker
 * thread, then publishes the user settings offset (header[0x20] * 8). */
void boot_ReadFirmwareHeader(void)
{
    boot_PostNvramCommand(0, g_fwHeaderBuf, FW_HEADER_SIZE, FW_HEADER_SIZE, NVRAM_MODE_RAW);
    *g_userSettingsOffset = (u32)*(u16 *)(g_fwHeaderBuf + 0x20) << 3;
}

/* Original: boot_PostNvramCommand @ 0x037FAC50 (named Nvram_PostCommandAndWakeup)
 * Fills the worker command block and wakes the worker directly
 * (kameware/docs/spec/03_arm7_boot.md section 3.12). */
void boot_PostNvramCommand(u32 flashOffset, void *dst, u32 size, u32 maxLength, u32 mode)
{
    NvramCommand *cmd = g_nvramCmd;

    cmd->mode        = mode;
    cmd->flashOffset = flashOffset;
    cmd->dst         = dst;
    cmd->size        = size;
    cmd->maxLength   = maxLength;
    OS_WakeupThreadDirect(g_nvramThread);
}

/* Original: boot_NvramThread @ 0x037FAC78 (named Nvram_CommandThread)
 * Worker loop (spec 03 section 3.12). In part mode the 24-bit little-endian
 * word at the part offset holds the stored length * 4; it is read into the
 * size field itself, so callers find the stored length there afterwards. */
void boot_NvramThread(void *arg)
{
    NvramCommand *cmd = g_nvramCmd;

    (void)arg;
    for (;;) {
        SPI_Lock(g_nvramLockId);

        if (cmd->mode == NVRAM_MODE_PART) {
            cmd->size = 0;
            Spi_NvramRead(cmd->flashOffset, 3, &cmd->size);
            cmd->size >>= 2;
            if (cmd->size > cmd->maxLength) {
                for (;;)
                    ;                           /* corrupted length: hang, no report */
            }
        }
        Spi_NvramRead(cmd->flashOffset, cmd->size, cmd->dst);

        SPI_Unlock(g_nvramLockId);
        OS_SleepThread(NULL);
    }
}

/* Original: NvramCheckReadyToWrite @ 0x0380394C
 * Ready to write if WIP(bit0)=0 AND WEL(bit1)=0 in the status register. */
int NvramCheckReadyToWrite(void)
{
    u16 status[4];
    Spi_NvramReadStatus(status);
    if (status[0] & 1)          /* WIP: write in progress */
        return 0;
    if (status[0] & 2)          /* WEL: write-enable latch */
        return 0;
    return 1;
}

/* Original: NvramCheckReadyToRead @ 0x03803978
 * Ready to read if WIP(bit0)=0. */
BOOL NvramCheckReadyToRead(void)
{
    u16 status[4];
    Spi_NvramReadStatus(status);
    return (status[0] & 1) == 0;
}

/* Original: NVRAM_ExecuteProcess @ 0x03803998
 * Executes an NVRAM command if the SPI device is free; otherwise returns
 * a "busy" result. Dispatches on the command code (context field +4). */
void NVRAM_ExecuteProcess(NvramReq *req)
{
    OSIntrMode intr;

    intr = OS_DisableInterrupts();
    if (!Spi_IsDeviceFree()) {
        OS_RestoreInterrupts(intr);
        SPIi_ReturnResult(req->command & 0xFFFF, 4 /*RESULT_BUSY*/);
        return;
    }
    Spi_SetDeviceBusy(1);
    OS_RestoreInterrupts(intr);

    switch (req->command) {
    case 0x20:  Spi_NvramWriteEnable();              break;
    case 0x21:  Spi_NvramWriteDisable();             break;
    case 0x22:  Spi_NvramReadStatus(req->buf);       break;

    case 0x23:  /* read */
        if (!NvramCheckReadyToRead()) {
            SPIi_ReturnResult(req->command & 0xFFFF, 3 /*NOT_READY*/);
            Tp_NotifyCommandDone(1);
            return;
        }
        Spi_NvramRead(req->addr, req->len, req->buf);
        break;

    case 0x25:  /* page write */
        if (!NvramCheckReadyToWrite()) {
            SPIi_ReturnResult(req->command & 0xFFFF, 3);
            Tp_NotifyCommandDone(1);
            return;
        }
        Spi_NvramPageWrite(req->addr, req->len & 0xFFFF, req->buf);
        break;

    case 0x27:  /* page erase */
        if (!NvramCheckReadyToWrite()) {
            SPIi_ReturnResult(req->command & 0xFFFF, 3);
            Tp_NotifyCommandDone(1);
            return;
        }
        NVRAM_PageErase(req->addr);
        break;

    case 0x2B:  /* chip erase */
        if (!NvramCheckReadyToWrite()) {
            SPIi_ReturnResult(req->command & 0xFFFF, 3);
            Tp_NotifyCommandDone(1);
            return;
        }
        NVRAM_ChipErase();
        break;

    case 0x2C:  NVRAM_ReadSiliconId(req->buf);       break;
    case 0x2D:  NVRAM_SoftwareReset();               break;

    default:
        Tp_NotifyCommandDone(1);
        SPIi_ReturnResult(req->command & 0xFFFF, 1 /*BAD_CMD*/);
        return;
    }

    SPIi_ReturnResult(req->command & 0xFFFF, 0 /*OK*/);
    Tp_NotifyCommandDone(1);
}

/* Original: NVRAM_SoftwareReset @ 0x03803C3C */
void NVRAM_SoftwareReset(void)
{
    spi_wait_busy();
    REG_SPICNT  = SPICNT_FLASH_LAST;
    REG_SPIDATA = 0xFF;             /* reset / release command (see original) */
    spi_wait_busy();
}

/* Original: NVRAM_ReadSiliconId @ 0x03803C88
 * RDID command (0x9F): reads 2 identifier bytes into buf[0..1]. */
void NVRAM_ReadSiliconId(u8 *buf)
{
    spi_wait_busy();
    REG_SPICNT  = SPICNT_FLASH_HOLD;
    REG_SPIDATA = FLASH_CMD_RDID;
    spi_wait_busy();

    REG_SPIDATA = 0;               /* read byte 0 */
    spi_wait_busy();
    buf[0] = (u8)REG_SPIDATA;

    REG_SPICNT  = SPICNT_FLASH_LAST;
    REG_SPIDATA = 0;               /* read byte 1, release CS */
    spi_wait_busy();
    buf[1] = (u8)REG_SPIDATA;
}

/* Original: NVRAM_ChipErase @ 0x03803D2C  --  CE command (0xC7). */
void NVRAM_ChipErase(void)
{
    spi_wait_busy();
    REG_SPICNT  = SPICNT_FLASH_LAST;
    REG_SPIDATA = FLASH_CMD_CE;
    spi_wait_busy();
}

/* Original: NVRAM_PageErase @ 0x03803D78
 * PE command (0xDB) + 3 address bytes (24 bits, masked by the geometry). */
void NVRAM_PageErase(u32 addr)
{
    u32 maskHi = (u32)g_flashAddrMaskHi >> 16;
    u32 maskMid = (u32)g_flashAddrMaskMid >> 8;

    spi_wait_busy();
    REG_SPICNT  = SPICNT_FLASH_HOLD;
    REG_SPIDATA = FLASH_CMD_PE;
    spi_wait_busy();

    REG_SPIDATA = (u16)((addr >> 16) & maskHi) & 0xFF;   /* A23..A16 */
    spi_wait_busy();
    REG_SPIDATA = (u16)((addr >> 8)  & maskMid) & 0xFF;  /* A15..A8  */
    spi_wait_busy();

    REG_SPICNT  = SPICNT_FLASH_LAST;
    REG_SPIDATA = (u16)addr & 0xFF;                      /* A7..A0   */
    spi_wait_busy();
}

/* Original: NVRAM_Init @ 0x03803C24  --  clears the command table (16 u16). */
void NVRAM_Init(void)
{
    int i;
    for (i = 0; i < 16; i++)
        g_nvramCmdTable[i] = 0;
}

/* ---- Globals of the NVRAM PXI command parser (firmware DAT_) ---- */
extern u16 *g_nvramPxiBuf;        /* DAT_03803C10: buffer of received PXI words   */
extern u32  g_nvramPxiResetBit;   /* DAT_03803C0C: "first word" bit -> reset buffer */
extern u32  g_nvramFlashAddrMin;  /* DAT_03803C0C: flash address lower bound      */
extern u32  g_nvramPxiIndexMask;  /* DAT_03803C14: index mask (>>16)              */
extern u32  g_nvramPxiLastBit;    /* DAT_03803C18: "last word" bit -> dispatch     */
extern u32  g_nvramPxiCmdMask;    /* DAT_03803C1C: command mask (>>8)             */
extern u32  g_nvramFlashAddrMax;  /* DAT_03803C20: flash address upper bound      */

/* NB: the decompilation shows the SAME symbol DAT_03803C0C used both as a
 * control bit (buffer reset) and as the lower address bound -- these are
 * most likely TWO distinct globals conflated by Ghidra. They are kept
 * separate here (g_nvramPxiResetBit / g_nvramFlashAddrMin): to be
 * disambiguated in the Ghidra program. */

/* Original: NVRAM_AnalyzeCommand @ 0x03803AEC
 * Parser for NVRAM PXI commands coming from the ARM9: accumulates the message
 * words, and on the final word decodes the command (READ_STATUS/READ_ID/READ/
 * PAGE_WRITE/PAGE_ERASE), checks the flash address bounds, then posts the
 * command to the NVRAM thread (device 1). */
void NVRAM_AnalyzeCommand(u32 msg, void *unused, u32 arg3, u32 arg4)
{
    u16 *buf = g_nvramPxiBuf;
    u32  word, command, addr;
    int  i;

    (void)unused;

    if ((msg & g_nvramPxiResetBit) != 0)         /* first word: reset buffer */
        for (i = 0; i < 16; i++)
            buf[i] = 0;

    buf[(msg & g_nvramPxiIndexMask) >> 16] = (u16)msg;

    if ((msg & g_nvramPxiLastBit) == 0)          /* incomplete message */
        return;

    word    = buf[0];
    command = (word & g_nvramPxiCmdMask) >> 8;
    switch (command) {
    case NVRAM_CMD_READ_STATUS:   /* 0x22 */
    case NVRAM_CMD_READ_ID:       /* 0x2C */
        addr = ((buf[2] & g_nvramPxiCmdMask) >> 8) | (word << 24) | ((u32)buf[1] << 8);
        if (addr < g_nvramFlashAddrMin || addr >= g_nvramFlashAddrMax) {
            SPIi_ReturnResult(command, SPI_RESULT_OUT_OF_RANGE);
            return;
        }
        break;
    case NVRAM_CMD_READ:          /* 0x23 */
        addr = ((u32)buf[4] << 16) | buf[5];
        if (addr < g_nvramFlashAddrMin || addr >= g_nvramFlashAddrMax) {
            SPIi_ReturnResult(command, SPI_RESULT_OUT_OF_RANGE);
            return;
        }
        arg4 = ((word & 0xFF) << 16) | buf[1];
        arg3 = ((u32)buf[2] << 16) | buf[3];
        break;
    case NVRAM_CMD_PAGE_WRITE:    /* 0x25 */
        addr = ((u32)buf[3] << 16) | buf[4];
        if (addr < g_nvramFlashAddrMin || addr >= g_nvramFlashAddrMax) {
            SPIi_ReturnResult(command, SPI_RESULT_OUT_OF_RANGE);
            return;
        }
        arg4 = ((word & 0xFF) << 16) | buf[1];
        arg3 = buf[2];
        break;
    case NVRAM_CMD_PAGE_ERASE:    /* 0x27 */
        arg4 = ((word & 0xFF) << 16) | buf[1];
        break;
    default:
        break;
    }

    if (Spi_SendCommandToThread(1, command, 3, arg4, arg3) == 0)
        SPIi_ReturnResult(command, SPI_RESULT_BUSY);
}
