/*
 * fw_hw.h  --  ARM7 hardware registers used by the firmware (GBATEK).
 *
 * Shared by the two ARM7 binaries of the firmware (Part 2 boot, Part 4 gui).
 * NB: when built with the NitroSDK, these definitions can be replaced by
 * the equivalent macros from <nitro/hw/...>. A minimal, standalone set is
 * kept here for the reconstruction.
 */
#ifndef FW_HW_H
#define FW_HW_H

#include "fw_types.h"

#ifndef FW_VOLATILE_TYPES
#define FW_VOLATILE_TYPES
typedef volatile u8  vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
#endif

/* ---- SPI bus (firmware flash / touchscreen / power management) ---- */
#define REG_SPICNT     (*(vu16 *)0x040001C0)
#define REG_SPIDATA    (*(vu16 *)0x040001C2)

#define SPICNT_BAUD_4MHZ   0x0000
#define SPICNT_BUSY        0x0080   /* bit 7  : transfer in progress     */
#define SPICNT_DEV_POWER   0x0000   /* bits 8-9 : 0 = power management   */
#define SPICNT_DEV_FIRMWARE 0x0100  /*           1 = firmware flash      */
#define SPICNT_DEV_TOUCH   0x0200   /*           2 = touchscreen         */
#define SPICNT_HOLD        0x0800   /* bit 11 : keep chip-select asserted */
#define SPICNT_IRQ         0x4000   /* bit 14 : IRQ on completion        */
#define SPICNT_ENABLE      0x8000   /* bit 15 : bus enabled              */

/* Common combinations for the firmware flash (device 1) */
#define SPICNT_FLASH_HOLD  (SPICNT_ENABLE | SPICNT_DEV_FIRMWARE | SPICNT_HOLD)  /* 0x8900 */
#define SPICNT_FLASH_LAST  (SPICNT_ENABLE | SPICNT_DEV_FIRMWARE)               /* 0x8100 */

/* ---- RTC bus (bit-banged access, see rtc) ---- */
#define REG_RTC        (*(vu16 *)0x04000138)

/* ---- DS-Lite: TV video output block (undocumented, 16-bit, W) ----
 * See docs/analysis/tvout_patch_analysis.md. Absent on DS "phat" and DSi (writes
 * have no effect). When enabled, the SoC outputs a *digital* composite NTSC
 * signal (10 bits @ 16.76 MHz = 33.51 MHz / 2, 3 samples per pixel) on
 * lines of the top-screen connector, in place of the LCD data.
 *   TVCTL0 : the original firmware writes 0xFFFF here very early at boot,
 *            which disables the output (probably a lock until reset --
 *            hypothesis, to be confirmed on hardware).
 *   TVEN   : 1 = output enabled (value used by the ndstvout patch).
 *   TVMODE : configuration word; 0x4000 = value used by the ndstvout patch
 *            (bit meanings unknown). */
#define REG_DSL_TVCTL0  (*(vu16 *)0x04001080)
#define REG_DSL_TVEN    (*(vu16 *)0x04001090)
#define REG_DSL_TVMODE  (*(vu16 *)0x040010A0)

#define DSL_TVCTL0_OFF      0xFFFF
#define DSL_TVEN_ON         0x0001
#define DSL_TVMODE_DEFAULT  0x4000

#endif /* FW_HW_H */
