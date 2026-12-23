/*
 * fw_nvram.h  --  NVRAM flash driver of the ARM7 firmware (interface).
 *
 * The firmware flash (SPI device 1) is served by an ARM7-side worker thread
 * that executes posted commands (read/write/erase) and by a parser for PXI
 * commands coming from the ARM9. Structures, global state and prototypes.
 *
 * Reusable by arm7gui if Part 4 also accesses the NVRAM.
 */
#ifndef FW_NVRAM_H
#define FW_NVRAM_H

#include "fw_os.h"
#include "fw_spi.h"

/* ---- NVRAM command codes (ARM9<->ARM7 PXI protocol) ---- */
typedef enum {
    NVRAM_CMD_WRITE_ENABLE   = 0x20,
    NVRAM_CMD_WRITE_DISABLE  = 0x21,
    NVRAM_CMD_READ_STATUS    = 0x22,
    NVRAM_CMD_READ           = 0x23,
    NVRAM_CMD_PAGE_WRITE     = 0x25,
    NVRAM_CMD_PAGE_ERASE     = 0x27,
    NVRAM_CMD_CHIP_ERASE     = 0x2B,
    NVRAM_CMD_READ_ID        = 0x2C,
    NVRAM_CMD_SOFT_RESET     = 0x2D
} NvramCommandCode;

/* Command block consumed by the boot worker thread (g_nvramCmd),
 * kameware/docs/spec/03_arm7_boot.md section 3.12. */
typedef struct {
    u32   mode;         /* NVRAM_MODE_RAW or NVRAM_MODE_PART                    */
    u32   flashOffset;  /* flash byte offset                                    */
    void *dst;          /* destination buffer                                   */
    u32   size;         /* raw: bytes to read; part: stored length after read   */
    u32   maxLength;    /* part: maximum accepted stored length                 */
} NvramCommand;

#define NVRAM_MODE_RAW   0      /* read `size` bytes                            */
#define NVRAM_MODE_PART  1      /* read a packed part: length from its header   */

#define FW_HEADER_SIZE   0x2C

/* NVRAM request from the PXI dispatcher (offset +4 = command code). */
typedef struct {
    u32   _pad0;    /* +0x00 */
    u32   command;  /* +0x04 : NvramCommandCode (low bits) */
    u32   addr;     /* +0x08 : flash address */
    u32   len;      /* +0x0C : length */
    void *buf;      /* +0x10 : buffer */
} NvramReq;

/* ---- Global state (matches the firmware's DAT_ values, in ARM7 RAM) ---- */
extern NvramCommand *g_nvramCmd;        /* DAT_037FAC70 */
extern OSThread     *g_nvramThread;     /* DAT_037FAC74 : worker thread */
extern u8           *g_fwHeaderBuf;     /* DAT_037FAB84 : firmware header buffer */
extern u32          *g_userSettingsOffset; /* DAT_037FAB88 */
extern u16           g_nvramLockId;     /* OS lock ID of the boot worker (OS_GetLockID) */
extern u16           g_nvramCmdTable[16]; /* DAT_03803C38 : PXI command table */
extern u32           g_flashAddrMaskHi;  /* address mask (flash geometry) */
extern u32           g_flashAddrMaskMid;
extern u32           g_flashPageSize;    /* page size (0x100) */

/* ---- SPI device-exclusive lock for ARM7-internal users (spec 03 3.6.2).
 * Originals: SPI_Lock @ 0x03802F38, SPI_Unlock @ 0x03802EF0 ---- */
void SPI_Lock(u16 lockId);
void SPI_Unlock(u16 lockId);

/* ---- API NVRAM ---- */
void boot_ReadFirmwareHeader(void);
void boot_PostNvramCommand(u32 flashOffset, void *dst, u32 size, u32 maxLength, u32 mode);
void boot_NvramThread(void *arg);                  /* worker thread entry point */
int  NvramCheckReadyToWrite(void);
BOOL NvramCheckReadyToRead(void);
void NVRAM_ExecuteProcess(NvramReq *req);
void NVRAM_AnalyzeCommand(u32 word, void *a, u32 b, u32 c); /* PXI parser (2nd pass) */
void NVRAM_Init(void);
void NVRAM_SoftwareReset(void);
void NVRAM_ReadSiliconId(u8 *buf);
void NVRAM_ChipErase(void);
void NVRAM_PageErase(u32 addr);

#endif /* FW_NVRAM_H */
