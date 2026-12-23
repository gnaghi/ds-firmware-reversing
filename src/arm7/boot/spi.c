/*
 * spi.c  --  Low-level NVRAM flash access of the ARM7 firmware (Part 2)
 *
 * FUNCTIONAL RECONSTRUCTION ("user" code). Rewritten from the
 * Ghidra decompilation (src/arm7/boot/user/spi.c), base 0x037FA800.
 * JEDEC command sequences on the flash device (SPI device 1), via
 * SPICNT/SPIDATA. Documented hardware protocol (GBATEK + JEDEC).
 */

#include "fw_spi.h"
#include "fw_nvram.h"      /* g_flashAddrMask*, g_flashPageSize */

static inline void spi_wait_busy(void)
{
    while (REG_SPICNT & SPICNT_BUSY)
        SVC_WaitByLoop(1);
}

/* Builds the 3 address bytes (24 bits, masked by the flash geometry). */
static void flash_addr3(u32 addr, u16 a[3])
{
    a[0] = (u16)(addr >> 16) & (u16)(g_flashAddrMaskHi  >> 16);
    a[1] = (u16)(addr >> 8)  & (u16)(g_flashAddrMaskMid >> 8);
    a[2] = (u16)addr & 0xFF;
}

/* Original: Spi_NvramReadStatus @ 0x03804050  --  RDSR command (0x05). */
void Spi_NvramReadStatus(u16 *statusOut)
{
    spi_wait_busy();
    REG_SPICNT  = SPICNT_FLASH_HOLD;
    REG_SPIDATA = FLASH_CMD_RDSR;
    spi_wait_busy();
    REG_SPICNT  = SPICNT_FLASH_LAST;
    REG_SPIDATA = 0;
    spi_wait_busy();
    *(u8 *)statusOut = (u8)REG_SPIDATA;   /* only the status byte is written */
}

/* Original: Spi_PollDeviceStatusBusy @ 0x037FB068
 * Waits for the WEL status bit to clear (end of a write operation). */
void Spi_PollDeviceStatusBusy(void)
{
    u32 status = FLASH_SR_WEL;
    while (status & FLASH_SR_WEL)
        Spi_NvramReadStatus((u16 *)&status);
}

/* Original: firmware_flash_read @ 0x037FB08C
 * Flash read preceded by a wait for readiness. */
void firmware_flash_read(u32 addr, u32 len, void *dst)
{
    Spi_PollDeviceStatusBusy();
    Spi_NvramRead(addr, len, dst);
}

/* Original: Spi_NvramRead @ 0x03803F54  --  READ command (0x03) + 3 address bytes. */
void Spi_NvramRead(u32 addr, u32 len, void *dst)
{
    u8 *out = (u8 *)dst;
    u16 a[3];
    u32 i;

    if (len == 0)
        return;

    flash_addr3(addr, a);

    spi_wait_busy();
    REG_SPICNT  = SPICNT_FLASH_HOLD;
    REG_SPIDATA = FLASH_CMD_READ;
    for (i = 0; i < 3; i++) {
        spi_wait_busy();
        REG_SPIDATA = a[i];
    }
    spi_wait_busy();

    for (i = 0; i < len - 1; i++) {          /* len-1 bytes, CS held */
        REG_SPIDATA = 0;
        spi_wait_busy();
        out[i] = (u8)REG_SPIDATA;
    }
    REG_SPICNT  = SPICNT_FLASH_LAST;         /* last byte, release CS */
    REG_SPIDATA = 0;
    spi_wait_busy();
    out[i] = (u8)REG_SPIDATA;
}

/* Original: Spi_NvramPageWrite @ 0x03803E48  --  PW command (0x0A) + 3 address bytes.
 * Truncates the write at the page boundary (the flash does not wrap on write). */
void Spi_NvramPageWrite(u32 addr, u32 len, const void *src)
{
    const u8 *in = (const u8 *)src;
    u16 a[3];
    u32 i;

    if (len == 0)
        return;

    /* Clamp to the page if the write crosses it. */
    if ((addr >> 8) < ((addr + len - 1) >> 8))
        len = (g_flashPageSize - (addr & 0xFF)) & 0xFFFF;

    flash_addr3(addr, a);

    spi_wait_busy();
    REG_SPICNT  = SPICNT_FLASH_HOLD;
    REG_SPIDATA = FLASH_CMD_PW;
    for (i = 0; i < 3; i++) {
        spi_wait_busy();
        REG_SPIDATA = a[i];
    }
    for (i = 0; i < len - 1; i++) {
        spi_wait_busy();
        REG_SPIDATA = in[i];
    }
    spi_wait_busy();
    REG_SPICNT  = SPICNT_FLASH_LAST;
    REG_SPIDATA = in[i];                      /* last byte, release CS */
    spi_wait_busy();
}

/* Original: Spi_NvramWriteEnable @ 0x0380411C  --  WREN command (0x06). */
void Spi_NvramWriteEnable(void)
{
    spi_wait_busy();
    REG_SPICNT  = SPICNT_FLASH_LAST;
    REG_SPIDATA = FLASH_CMD_WREN;
    spi_wait_busy();
}

/* Original: Spi_NvramWriteDisable @ 0x038040D0  --  WRDI command (0x04).
 * NB: the Ghidra decompilation of this function is corrupted ("unreachable"
 * blocks, in_lr artifacts / invalid pointer arithmetic).
 * The clear intent is reconstructed from the flash protocol: a plain
 * WRDI. To be re-validated if a hardware trace becomes available. */
void Spi_NvramWriteDisable(void)
{
    spi_wait_busy();
    REG_SPICNT  = SPICNT_FLASH_LAST;
    REG_SPIDATA = FLASH_CMD_WRDI;
    spi_wait_busy();
}
