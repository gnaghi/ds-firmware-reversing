/*
 * wifi_nic.c  --  Low-level WiFi (NIC: baseband / RF / calibration) ARM7
 *
 * FUNCTIONAL RECONSTRUCTION ("user" code). Rewritten from the Ghidra
 * decompilation (src/arm7/boot/user/wireless.c), base 0x037FA800. Matches the
 * Mitsumi WL driver (Marionea, src/WlNic.c / WaitLoop.c / Flash.c); see
 * docs/analysis/arm7_wifi_sdk_match.md. The SDK code called (MIi_*) is linked in.
 *
 * Canonical WL names kept (confirmed match): WaitLoop_*Access, BBP_*,
 * RF_Write, InitBaseBand, calc_NextCRC. Functions without a clear SDK
 * equivalent keep their reversed name (Wl_*).
 *
 * Boot calibration sequence: kameware/docs/spec/09_wifi.md section 9.4.1.
 */

/* ---- Registers used by the boot calibration (spec 09 sections 9.2.1-9.2.2) ---- */
#define REG_POWCNT2             (*(vu16 *)0x04000304)
#define REG_WIFIWAITCNT         (*(vu16 *)0x04000206)
#define MREG_SHUTDOWN           (*(vu16 *)0x04808036)
#define MREG_SCF_DIRECT         (*(vu16 *)0x04808168)

#define POWCNT2_WIFI_ON         0x0002
#define WIFIWAITCNT_FIRMWARE    0x0030
#define SCF_DIRECT_PARKED       0x800D      /* serial pins high: lowest current */
#define RF_TYPE_2               2
#define RF_WORD_HIBERNATE       0x00C008
#define BBP_REG_TX_POWER        0x1E
#define BBP_TX_POWER_LOWEST     0x3F
#define WAKEUP_DELAY_CYCLES     0x51D23     /* about 8 ms                       */
#define WIFI_CAL_MAX_SIZE       0x1D6

#include "fw_os.h"
#include "fw_hw.h"
#include "fw_wifi.h"

/* SDK / other user modules (to be linked). */
extern void MIi_CpuClear16(u16 data, void *dst, u32 size);
extern void firmware_flash_read(u32 addr, u32 len, void *dst);   /* boot/spi.c */

/* ------------------------------------------------------------------ */
/* WaitLoop_RfAccess  --  Original: Wl_WaitRfBusy @ 0x037FB0A8         */
/* Waits for the end of an RF access (busy bit) with a timeout.       */
/* ------------------------------------------------------------------ */
extern int          g_rfBusyTimeout;   /* DAT_037FB0C0 */
extern const vu16  *g_rfStatusReg;     /* DAT_037FB0C4 */

u32 WaitLoop_RfAccess(void)
{
    int count = g_rfBusyTimeout;
    while (count != 0 && (*g_rfStatusReg & 1))
        count--;
    return (u32)count;
}

/* ------------------------------------------------------------------ */
/* RF_Write  --  Original: Wl_RfWrite @ 0x037FB0C8                     */
/* ------------------------------------------------------------------ */
extern vu16 *g_rfDataLo;   /* DAT_037FB0E4 */
extern vu16 *g_rfDataHi;   /* DAT_037FB0E8 */

void RF_Write(u32 data)
{
    WaitLoop_RfAccess();
    *g_rfDataLo = (u16)data;
    *g_rfDataHi = (u16)(data >> 16);
    WaitLoop_RfAccess();
}

/* ------------------------------------------------------------------ */
/* WaitLoop_BbpAccess  --  Original: Wl_WaitBbBusy @ 0x037FB0EC        */
/* ------------------------------------------------------------------ */
extern int          g_bbpBusyTimeout;  /* DAT_037FB104 */
extern const vu16  *g_bbpStatusReg;    /* DAT_037FB108 */

u32 WaitLoop_BbpAccess(void)
{
    int count = g_bbpBusyTimeout;
    while (count != 0 && (*g_bbpStatusReg & 1))
        count--;
    return (u32)count;
}

/* ------------------------------------------------------------------ */
/* BBP_Write  --  Original: Wl_BbWrite @ 0x037FB10C                    */
/* ------------------------------------------------------------------ */
extern vu16 *g_bbpWData;     /* DAT_037FB134 */
extern vu16 *g_bbpCmdWrite;  /* DAT_037FB13C : command register (write) */
extern u16   g_bbpWriteCmd;  /* DAT_037FB138 : WRITE command bits        */

u32 BBP_Write(u32 adrs, u32 data)
{
    WaitLoop_BbpAccess();
    *g_bbpWData    = (u16)data;
    *g_bbpCmdWrite = (u16)adrs | g_bbpWriteCmd;
    WaitLoop_BbpAccess();
    return 0;
}

/* ------------------------------------------------------------------ */
/* BBP_Read  --  Original: Wl_BbRead @ 0x037FB140                      */
/* ------------------------------------------------------------------ */
extern vu16 *g_bbpCmdRead;   /* DAT_037FB164 : command register (read)   */
extern u16   g_bbpReadCmd;   /* DAT_037FB160 : READ command bits         */
extern const vu16 *g_bbpRData;/* DAT_037FB168 : data read               */

u32 BBP_Read(u32 adrs)
{
    WaitLoop_BbpAccess();
    *g_bbpCmdRead = (u16)adrs | g_bbpReadCmd;
    WaitLoop_BbpAccess();
    return *g_bbpRData;
}

/* ------------------------------------------------------------------ */
/* Wl_RfWriteData  --  Original @ 0x037FB16C  (no SDK equivalent)      */
/* Masks the high byte (bit 7 -> bit 8 of the ext RF register).        */
/* ------------------------------------------------------------------ */
extern vu16 *g_rfExtReg;     /* DAT_037FB184 */

void Wl_RfWriteData(int rfInit)
{
    u16 v = *(u16 *)(rfInit + 2);
    *(u16 *)(rfInit + 2) = v & 0x7F;
    *g_rfExtReg = (u16)(((v >> 7) << 8) | *(u16 *)(rfInit + 2));
}

/* ------------------------------------------------------------------ */
/* InitBaseBand  --  Original: Wl_InitBbpFromFlash @ 0x037FB188        */
/* Programs the 105 baseband registers (bbpInitRegs) from flash.       */
/* ------------------------------------------------------------------ */
extern vu16 *g_bbpInitReg;   /* DAT_037FB1C4 */
extern u16   g_bbpInitVal;   /* DAT_037FB1C0 */

void InitBaseBand(void)
{
    u32 flashAddr = 100;     /* 0x64 : base of bbpInitRegs in flash */
    u32 i;
    u8  val = 0;

    *g_bbpInitReg = g_bbpInitVal;
    for (i = 0; i < 0x69; i++) {        /* 0x69 = 105 registers */
        firmware_flash_read(flashAddr, 1, &val);
        BBP_Write(i, val);
        flashAddr++;
    }
}

/* ------------------------------------------------------------------ */
/* Wl_ReadRfInitFromFlash  --  Original @ 0x037FB1C8 (no SDK equiv.)   */
/* Reads 4 RF init words (flash offsets 0x40..0x43) into an 8-byte buf.*/
/* ------------------------------------------------------------------ */
void Wl_ReadRfInitFromFlash(void *dst)
{
    MIi_CpuClear16(0, dst, 8);
    firmware_flash_read(0x40, 1, dst);
    firmware_flash_read(0x41, 1, (u8 *)dst + 2);
    firmware_flash_read(0x42, 1, (u8 *)dst + 4);
    firmware_flash_read(0x43, 1, (u8 *)dst + 6);
}

/* ------------------------------------------------------------------ */
/* calc_NextCRC  --  Original: crc16_update @ 0x037FB21C              */
/* Nibble-wise CRC16, 16-word table (identical to the SDK).           */
/* ------------------------------------------------------------------ */
extern const u16 *g_crcTable;  /* DAT_037FB26C : CRC16 table (16 words) */
extern u32        g_crcMask;   /* DAT_037FB270 : mask (0x0FFF)          */

u16 calc_NextCRC(u8 data, u16 total)
{
    u32 t;

    t = (((u32)total >> 4) & g_crcMask & 0xFFFF)
        ^ g_crcTable[total & 0xF]
        ^ g_crcTable[data & 0xF];
    return (u16)(((t >> 4) & g_crcMask)
                 ^ g_crcTable[t & 0xF]
                 ^ g_crcTable[(data >> 4) & 0xF]);
}

/* ------------------------------------------------------------------ */
/* boot_CheckWifiCalibrationCrc  --  Original @ 0x037FB274              */
/* (named FLASH_VerifyCheckSum before). CRC16 of the calibration block: */
/* stored CRC at 0x2A, size at 0x2C, size < 0x1D6, data from 0x2C.      */
/* Returns TRUE when the CRC matches.                                   */
/* ------------------------------------------------------------------ */
u32 boot_CheckWifiCalibrationCrc(void)
{
    u16 storedCrc;
    u16 blockSize;
    u32 crc, i, flashOffset;
    u8  dataByte;

    firmware_flash_read(0x2A, 2, &storedCrc);
    firmware_flash_read(0x2C, 2, &blockSize);
    if (blockSize >= WIFI_CAL_MAX_SIZE)
        return 0;

    crc = 0;
    flashOffset = 0x2C;
    for (i = 0; i < blockSize; i++) {
        firmware_flash_read(flashOffset, 1, &dataByte);
        flashOffset++;
        crc = calc_NextCRC(dataByte, (u16)crc);
    }
    return (crc == storedCrc);
}

/* ------------------------------------------------------------------ */
/* Wl_ShutdownRadio  --  Original: Wl_ShutdownRf @ 0x037FB2DC             */
/* Power-down half of the driver's WShutdown (spec 09 section 9.4.5):   */
/* RF type 2 hibernate word, lowest baseband TX power, serial pins      */
/* parked, baseband shut down.                                          */
/* ------------------------------------------------------------------ */
void Wl_ShutdownRadio(int rfType)
{
    if (rfType == RF_TYPE_2)
        RF_Write(RF_WORD_HIBERNATE);
    BBP_Write(BBP_REG_TX_POWER, BBP_Read(BBP_REG_TX_POWER) | BBP_TX_POWER_LOWEST);
    MREG_SCF_DIRECT = SCF_DIRECT_PARKED;
    MREG_SHUTDOWN   = 1;
}

/* ------------------------------------------------------------------ */
/* Wl_WakeUpRadio  --  Original: Wl_WakeUpRf @ 0x037FB324      */
/* Start of the driver's WWakeUp (spec 09 section 9.4.5): baseband on,  */
/* about 8 ms, serial pins back to normal.                              */
/* ------------------------------------------------------------------ */
void Wl_WakeUpRadio(void)
{
    MREG_SHUTDOWN = 0;
    OS_SpinWait(WAKEUP_DELAY_CYCLES);
    MREG_SCF_DIRECT = 0;
}

/* ------------------------------------------------------------------ */
/* boot_LoadWifiCalibration  --  Original @ 0x037FB010                 */
/* (named wifi_load_calibration before). Spec 09 section 9.4.1: verify  */
/* the block, wake the baseband, program it from flash, then shut the  */
/* radio down again. Returns TRUE if the CRC is valid.                  */
/* ------------------------------------------------------------------ */
BOOL boot_LoadWifiCalibration(void)
{
    u16 rfInit[8];

    if (!boot_CheckWifiCalibrationCrc())
        return FALSE;

    REG_POWCNT2 |= POWCNT2_WIFI_ON;
    REG_WIFIWAITCNT = WIFIWAITCNT_FIRMWARE;

    Wl_ReadRfInitFromFlash(rfInit);
    Wl_WakeUpRadio();
    InitBaseBand();
    Wl_RfWriteData((int)rfInit);
    Wl_ShutdownRadio(rfInit[0]);

    REG_POWCNT2 &= ~POWCNT2_WIFI_ON;
    return TRUE;
}
