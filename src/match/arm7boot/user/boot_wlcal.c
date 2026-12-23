/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM7 boot (Part 2), matching reconstruction
  File:     boot_wlcal.c

  Firmware-specific code (non-SDK) of the boot part: WiFi calibration at boot.
  The calibration block stored in the firmware flash (checksum at 0x2A, size
  at 0x2C, RF init values at 0x40..0x43, BBP table from 0x64) is verified,
  then the baseband and the RF front end are programmed, with the WiFi power
  domain switched on only for the duration of the sequence.

  The RF/BBP accessors look like the Marionea WL ones (WaitLoop_RfAccess,
  RF_Write, BBP_Write, BBP_Read) but belong to an older driver generation:
  the wait loops count down from 0x2000 and return the remaining count, and
  the writes wait both before and after the access. They are therefore kept
  here under their descriptive names. InitBaseBand and calc_NextCRC are
  private copies of the WL functions (WlNic.c), with their own CRC table:
  the WL driver of Part 4 has the global ones, and in Part 2 these two copies
  sit between the functions of this unit and call its accessors (relink
  analysis of 2026-10-10, docs/method/link/arm7_link_plan.md).

  Original functions: 0x037FB010 .. 0x037FB340 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space (see docs/method/toolchain_identification.md).
  Check:    python tools/match/check.py --part arm7boot src/match/arm7boot/user/boot_wlcal.c --asm
 *---------------------------------------------------------------------------*/

#include <nitro.h>

/*---------------------------------------------------------------------------*
    WiFi MAC registers (Marionea WL local_inc/MAC.h: MAC_REG_RBASE + OFST_MREG_*).
    The WL private headers are not included by the boot code, hence FW_ names.
 *---------------------------------------------------------------------------*/
#define FW_MAC_REG(ofs)             (*(vu16 *)(0x04808000 + (ofs)))
#define FW_MREG_SHUTDOWN            FW_MAC_REG(0x036)
#define FW_MREG_BBP_CMD             FW_MAC_REG(0x158)
#define FW_MREG_BBP_WDAT            FW_MAC_REG(0x15A)
#define FW_MREG_BBP_RDAT            FW_MAC_REG(0x15C)
#define FW_MREG_BBP_STS             FW_MAC_REG(0x15E)
#define FW_MREG_SCF_DIRECT          FW_MAC_REG(0x168)
#define FW_MREG_RF_CMD              FW_MAC_REG(0x17C)
#define FW_MREG_RF_DAT              FW_MAC_REG(0x17E)
#define FW_MREG_RF_STS              FW_MAC_REG(0x180)
#define FW_MREG_RF_CFG              FW_MAC_REG(0x184)

#define FW_SRLDEV_STS_BUSY          0x0001      /* SRLDEV_STS_BUSY */
#define FW_SRLBBP_CMD_WRITE         0x5000      /* SRLBBP_CMD_WRITE */
#define FW_SRLBBP_CMD_READ          0x6000      /* SRLBBP_CMD_READ */
#define FW_WL_WAIT_LOOP             0x2000      /* busy-wait iterations */

/* EXMEMCNT_H WiFi wait states used while programming the RF (WW1 fields) */
#define FW_EXMEMCNT_H_WL_WAIT       0x0030

/* calibration block in the firmware flash */
#define FW_WL_CAL_CHECKSUM          0x2A        /* CRC16 of the block */
#define FW_WL_CAL_SIZE              0x2C        /* block size, then data */
#define FW_WL_CAL_SIZE_MAX          0x1D6
#define FW_WL_RF_INIT               0x40        /* 4 bytes: RF type, RF config, 2 more */

/* RF / baseband constants of the enable sequence */
#define FW_RF_TYPE_2958             2           /* RF types that need the extra RF command */
#define FW_RF_TYPE_3                3
#define FW_RF_CMD_2958_ENABLE       0xC008
#define FW_BBP_REG_1E               0x1E
#define FW_SCF_DIRECT_ENABLE        0x800D
#define FW_MREG_BBP_CFG             FW_MAC_REG(0x160)
#define FW_BBP_CFG_INIT             0x0100      /* SDV_RF_CLK_4M | SDV_RF_ADD_CLK */
#define FW_WL_BBP_INIT              0x64        /* BBP initial values in the calibration block */
#define FW_BBP_REG_SIZE             0x69        /* BBP_REG_SIZE */
#define FW_RF_WAKEUP_WAIT           0x51D23     /* OS_SpinWait() cycles */

/* RF initialisation values read from the flash (0x40..0x43, one byte each) */
typedef struct FWRfInit
{
    u16     type;
    u16     cfg;
    u16     param2;
    u16     param3;
}
FWRfInit;

/* other units */
void    boot_ReadFirmwareFlash(u32 offset, u32 size, void *dst);        /* 0x037FB08C */
void    NVRAM_ReadStatusRegister(u32 *status);                       /* 0x03804050, nvram_instruction.c */
void    NVRAM_ReadDataBytes(u32 offset, u32 size, void *dst);        /* 0x03803F54, nvram_instruction.c */

/* CRC16 nibble table of calc_NextCRC (0x038050DC) */
static const u16 sCrc16Table[16] = {
    0x0000, 0xCC01, 0xD801, 0x1400, 0xF001, 0x3C00, 0x2800, 0xE401,
    0xA001, 0x6C00, 0x7800, 0xB401, 0x5000, 0x9C01, 0x8801, 0x4400
};

/* this unit */
BOOL    boot_LoadWifiCalibration(void);
void    boot_WaitFlashReady(void);
u32     Wl_WaitRfBusy(void);
void    Wl_RfWrite(u32 data);
u32     Wl_WaitBbBusy(void);
u32     Wl_BbWrite(u32 adrs, u32 data);
u32     Wl_BbRead(u32 adrs);
void    Wl_RfWriteData(FWRfInit *rfInit);
void    Wl_ReadRfInitFromFlash(FWRfInit *rfInit);
static void InitBaseBand(void);
static u16 calc_NextCRC(u8 data, u16 total);
BOOL    boot_CheckWifiCalibrationCrc(void);
void    Wl_ShutdownRf(u32 type);
void    Wl_WakeUpRf(void);

/*---------------------------------------------------------------------------*
  Name:         boot_LoadWifiCalibration

  Description:  Verifies the calibration block and, when valid, powers the
                WiFi block, programs the RF and the baseband from the flash
                values, then switches the WiFi power domain off again.

  Arguments:    None.

  Returns:      TRUE if the calibration CRC was valid.

  Original:     0x037FB010
 *---------------------------------------------------------------------------*/
BOOL boot_LoadWifiCalibration(void)
{
    FWRfInit rfInit;

    if (!boot_CheckWifiCalibrationCrc())
    {
        return FALSE;
    }
    reg_SND_POWCNT |= REG_SND_POWCNT_EWL_MASK;
    reg_MI_EXMEMCNT_H = FW_EXMEMCNT_H_WL_WAIT;
    Wl_ReadRfInitFromFlash(&rfInit);
    Wl_WakeUpRf();
    InitBaseBand();
    Wl_RfWriteData(&rfInit);
    Wl_ShutdownRf(rfInit.type);
    reg_SND_POWCNT &= ~REG_SND_POWCNT_EWL_MASK;
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         boot_WaitFlashReady

  Description:  Waits until the firmware flash reports the end of the write
                in progress (status bit 1, WEL).

  Arguments:    None.

  Returns:      None.

  Original:     0x037FB068
 *---------------------------------------------------------------------------*/
void boot_WaitFlashReady(void)
{
    u32     status;

    status = 2;
    while (status & 2)
    {
        NVRAM_ReadStatusRegister(&status);
    }
}

/*---------------------------------------------------------------------------*
  Name:         boot_ReadFirmwareFlash

  Description:  Reads the firmware flash once the device is idle.

  Arguments:    offset      flash offset
                size        number of bytes
                dst         destination buffer

  Returns:      None.

  Original:     0x037FB08C
 *---------------------------------------------------------------------------*/
void boot_ReadFirmwareFlash(u32 offset, u32 size, void *dst)
{
    boot_WaitFlashReady();
    NVRAM_ReadDataBytes(offset, size, dst);
}

/*---------------------------------------------------------------------------*
  Name:         Wl_WaitRfBusy

  Description:  Waits for the RF serial interface to be idle.

  Arguments:    None.

  Returns:      Remaining iterations (0 = timeout).

  Original:     0x037FB0A8
 *---------------------------------------------------------------------------*/
u32 Wl_WaitRfBusy(void)
{
    u32     i;

    i = FW_WL_WAIT_LOOP;
    while (i != 0)
    {
        if ((FW_MREG_RF_STS & FW_SRLDEV_STS_BUSY) == 0)
        {
            break;
        }
        i--;
    }
    return i;
}

/*---------------------------------------------------------------------------*
  Name:         Wl_RfWrite

  Description:  Writes one 32-bit command to the RF chip (low half to RF_DAT,
                high half to RF_CMD, which starts the transfer).

  Arguments:    data        RF command word

  Returns:      None.

  Original:     0x037FB0C8
 *---------------------------------------------------------------------------*/
void Wl_RfWrite(u32 data)
{
    (void)Wl_WaitRfBusy();
    FW_MREG_RF_DAT = (u16)data;
    FW_MREG_RF_CMD = (u16)(data >> 16);
    (void)Wl_WaitRfBusy();
}

/*---------------------------------------------------------------------------*
  Name:         Wl_WaitBbBusy

  Description:  Waits for the baseband serial interface to be idle.

  Arguments:    None.

  Returns:      Remaining iterations (0 = timeout).

  Original:     0x037FB0EC
 *---------------------------------------------------------------------------*/
u32 Wl_WaitBbBusy(void)
{
    u32     i;

    i = FW_WL_WAIT_LOOP;
    while (i != 0)
    {
        if ((FW_MREG_BBP_STS & FW_SRLDEV_STS_BUSY) == 0)
        {
            break;
        }
        i--;
    }
    return i;
}

/*---------------------------------------------------------------------------*
  Name:         Wl_BbWrite

  Description:  Writes one baseband register.

  Arguments:    adrs        BBP register number
                data        value

  Returns:      0.

  Original:     0x037FB10C
 *---------------------------------------------------------------------------*/
u32 Wl_BbWrite(u32 adrs, u32 data)
{
    (void)Wl_WaitBbBusy();
    FW_MREG_BBP_WDAT = (u16)data;
    FW_MREG_BBP_CMD = (u16)(FW_SRLBBP_CMD_WRITE | adrs);
    (void)Wl_WaitBbBusy();
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         Wl_BbRead

  Description:  Reads one baseband register.

  Arguments:    adrs        BBP register number

  Returns:      Register value.

  Original:     0x037FB140
 *---------------------------------------------------------------------------*/
u32 Wl_BbRead(u32 adrs)
{
    (void)Wl_WaitBbBusy();
    FW_MREG_BBP_CMD = (u16)(FW_SRLBBP_CMD_READ | adrs);
    (void)Wl_WaitBbBusy();
    return FW_MREG_BBP_RDAT;
}

/*---------------------------------------------------------------------------*
  Name:         Wl_RfWriteData

  Description:  Programs the RF serial configuration from the flash value:
                bits 0-6 = transfer length, bit 7 = moved to bit 8.

  Arguments:    rf          RF initialisation values (cfg is updated)

  Returns:      None.

  Original:     0x037FB16C
 *---------------------------------------------------------------------------*/
void Wl_RfWriteData(FWRfInit *rfInit)
{
    u32     cfgHigh = ((u32)rfInit->cfg >> 7) << 8;

    rfInit->cfg &= 0x7F;
    FW_MREG_RF_CFG = (u16)(cfgHigh | rfInit->cfg);
}

/*---------------------------------------------------------------------------*
  Name:         InitBaseBand

  Description:  Programs the baseband configuration, then every BBP register
                from the calibration block of the firmware flash.

  Arguments:    None.

  Returns:      None.

  Original:     0x037FB188
 *---------------------------------------------------------------------------*/
static void InitBaseBand(void)
{
    u32     reg;
    u32     value;
    u32     flashOffset;

    FW_MREG_BBP_CFG = FW_BBP_CFG_INIT;
    flashOffset = FW_WL_BBP_INIT;
    for (reg = value = 0; reg < FW_BBP_REG_SIZE; flashOffset++, reg++)
    {
        boot_ReadFirmwareFlash(flashOffset, 1, &value);
        (void)Wl_BbWrite(reg, value);
    }
}

/*---------------------------------------------------------------------------*
  Name:         Wl_ReadRfInitFromFlash

  Description:  Reads the 4 RF initialisation bytes of the calibration block.

  Arguments:    rf          destination

  Returns:      None.

  Original:     0x037FB1C8
 *---------------------------------------------------------------------------*/
void Wl_ReadRfInitFromFlash(FWRfInit *rfInit)
{
    MI_CpuClear16(rfInit, sizeof(FWRfInit));
    boot_ReadFirmwareFlash(FW_WL_RF_INIT + 0, 1, &rfInit->type);
    boot_ReadFirmwareFlash(FW_WL_RF_INIT + 1, 1, &rfInit->cfg);
    boot_ReadFirmwareFlash(FW_WL_RF_INIT + 2, 1, &rfInit->param2);
    boot_ReadFirmwareFlash(FW_WL_RF_INIT + 3, 1, &rfInit->param3);
}

/*---------------------------------------------------------------------------*
  Name:         calc_NextCRC

  Description:  Adds one byte to a CRC16 (reflected polynomial 0x8005), one
                nibble at a time.

  Arguments:    data        next byte
                total       CRC so far

  Returns:      Updated CRC.

  Original:     0x037FB21C
 *---------------------------------------------------------------------------*/
static u16 calc_NextCRC(u8 data, u16 total)
{
    u16     tableValue;

    tableValue = sCrc16Table[total & 0xf];
    total = (u16)((total >> 4) & 0x0FFF);
    total = (u16)(total ^ tableValue ^ sCrc16Table[data & 0xf]);

    tableValue = sCrc16Table[total & 0xf];
    total = (u16)((total >> 4) & 0x0fff);
    total = (u16)(total ^ tableValue ^ sCrc16Table[(data >> 4) & 0xf]);

    return total;
}

/*---------------------------------------------------------------------------*
  Name:         boot_CheckWifiCalibrationCrc

  Description:  Checks the CRC16 of the calibration block (size read at 0x2C,
                data following it) against the value stored at 0x2A.

  Arguments:    None.

  Returns:      TRUE if the block size is plausible and the CRC matches.

  Original:     0x037FB274
 *---------------------------------------------------------------------------*/
BOOL boot_CheckWifiCalibrationCrc(void)
{
    u8      data;
    u16     checksum;
    u16     size;
    u32     adrs;
    u32     i;
    u16     crc;

    adrs = FW_WL_CAL_CHECKSUM;
    boot_ReadFirmwareFlash(adrs, 2, &checksum);
    adrs += 2;
    boot_ReadFirmwareFlash(adrs, 2, &size);
    if (size < FW_WL_CAL_SIZE_MAX)
    {
        crc = 0;
        for (i = 0; i < size; i++)
        {
            boot_ReadFirmwareFlash(adrs++, 1, &data);
            crc = calc_NextCRC(data, crc);
        }
        if (crc == checksum)
        {
            return TRUE;
        }
        else
        {
            return FALSE;
        }
    }
    else
    {
        return FALSE;
    }
}

/*---------------------------------------------------------------------------*
  Name:         Wl_ShutdownRf

  Description:  Enables the RF front end: RF type 2 needs one extra RF
                command, then baseband register 0x1E gets its low 6 bits set,
                the serial direct output is configured and the MAC leaves
                shutdown.

  Arguments:    type        RF type from the calibration block

  Returns:      None.

  Original:     0x037FB2DC
 *---------------------------------------------------------------------------*/
void Wl_ShutdownRf(u32 type)
{
    u32     data;

    switch (type)
    {
    case FW_RF_TYPE_2958:
        Wl_RfWrite(FW_RF_CMD_2958_ENABLE);
        break;
    case FW_RF_TYPE_3:
        break;
    }
    data = Wl_BbRead(FW_BBP_REG_1E) | 0x3F;
    (void)Wl_BbWrite(FW_BBP_REG_1E, data);
    FW_MREG_SCF_DIRECT = FW_SCF_DIRECT_ENABLE;
    FW_MREG_SHUTDOWN = 1;
}

/*---------------------------------------------------------------------------*
  Name:         Wl_WakeUpRf

  Description:  Takes the MAC out of shutdown for the RF reset: shutdown off,
                calibrated delay, serial direct output cleared.

  Arguments:    None.

  Returns:      None.

  Original:     0x037FB324
 *---------------------------------------------------------------------------*/
void Wl_WakeUpRf(void)
{
    FW_MREG_SHUTDOWN = 0;
    OS_SpinWait(FW_RF_WAKEUP_WAIT);
    FW_MREG_SCF_DIRECT = 0;
}
