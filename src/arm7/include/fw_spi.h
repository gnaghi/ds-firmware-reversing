/*
 * fw_spi.h  --  SPI subsystem of the ARM7 firmware (shared interface).
 *
 * The firmware multiplexes the 3 devices of the SPI bus (power management,
 * firmware flash/NVRAM, touchscreen) behind ARM7-side PXI servers.
 * This header declares the bus arbitration, the PXI protocol (result
 * codes) and the low-level flash primitives.
 *
 * Shared by Part 2 (arm7boot) and Part 4 (arm7gui) -- same protocol.
 * The code of the SDK functions (PXI_*, SPI_*) comes from the NitroSDK; only
 * the firmware-SPECIFIC helpers (prefixes Spi_/SPIi_/Tp_) are declared here.
 */
#ifndef FW_SPI_H
#define FW_SPI_H

#include "fw_hw.h"

/* SPI request block from the PXI dispatcher (command in field +0x04).
 * Layout shared by the device servers (NVRAM, PM, TP). */
typedef struct {
    u32   _pad0;    /* +0x00 */
    u32   command;  /* +0x04 */
    u32   arg1;     /* +0x08 */
    u32   arg2;     /* +0x0C */
    void *buf;      /* +0x10 */
} SpiRequest;

/* ---- NVRAM flash commands (JEDEC) ---- */
#define FLASH_CMD_WREN   0x06   /* Write enable                       */
#define FLASH_CMD_WRDI   0x04   /* Write disable                      */
#define FLASH_CMD_RDSR   0x05   /* Read status register               */
#define FLASH_CMD_READ   0x03   /* Read data (+3 address bytes)       */
#define FLASH_CMD_PW     0x0A   /* Page write (+3 address bytes)      */
#define FLASH_CMD_RDID   0x9F   /* Read silicon / JEDEC ID            */
#define FLASH_CMD_CE     0xC7   /* Chip erase                        */
#define FLASH_CMD_PE     0xDB   /* Page erase (+3 address bytes)      */

/* Flash status register bits */
#define FLASH_SR_WIP     0x01   /* Write in progress                  */
#define FLASH_SR_WEL     0x02   /* Write enable latch                 */

/* ---- Result codes returned to the ARM9 (SPIi_ReturnResult) ---- */
typedef enum {
    SPI_RESULT_OK         = 0,
    SPI_RESULT_BAD_CMD    = 1,
    SPI_RESULT_OUT_OF_RANGE = 2,
    SPI_RESULT_NOT_READY  = 3,
    SPI_RESULT_BUSY       = 4
} SpiResult;

/* ---- SPI bus arbitration (one device at a time) ---- */
BOOL Spi_IsDeviceFree(void);
void Spi_SetDeviceBusy(int busy);

/* Returns a command result to the ARM9 via PXI (cmd<<8 | result). */
void SPIi_ReturnResult(u32 command, SpiResult result);

/* Posts a command to a device's service thread (request queue). */
int  Spi_SendCommandToThread(int device, u32 command, u32 a, u32 b, u32 c);

/* ---- Command completion notifications (wake the PXI dispatcher) ---- */
void Tp_NotifyCommandDone(int device);

/* ---- Low-level flash primitives (firmware device) ---- */
void Spi_NvramRead(u32 addr, u32 len, void *dst);
void Spi_NvramPageWrite(u32 addr, u32 len, const void *src);
void Spi_NvramReadStatus(u16 *statusOut);   /* statusOut[0] : WIP(b0)/WEL(b1) */
void Spi_NvramWriteEnable(void);
void Spi_NvramWriteDisable(void);
int  Spi_NvramReadStatusRaw(void);
void Spi_PollDeviceStatusBusy(void);

#endif /* FW_SPI_H */
