/*
 * fw_pm.h  --  Power management (PMIC) of the ARM7 firmware (interface).
 *
 * The PMIC is SPI device 0 (power). Register access via SPICNT/SPIDATA.
 * The firmware exposes a PXI service on tag 8 (sync, sleep, utilities,
 * register read/write, LED blink patterns).
 * Behaviour reference: kameware/docs/spec/03_arm7_boot.md section 3.7 and
 * kameware/docs/spec/05_pxi_shared_memory.md section 5.5.
 */
#ifndef FW_PM_H
#define FW_PM_H

#include "fw_os.h"
#include "fw_spi.h"

/* ---- PM request codes (ARM9 -> ARM7, tag 8) ---- */
typedef enum {
    PM_CMD_SYNC        = 0x60,
    PM_CMD_SLEEP_START = 0x61,
    PM_CMD_UTILITY     = 0x63,
    PM_CMD_REG_WRITE   = 0x64,
    PM_CMD_REG_READ    = 0x65,
    PM_CMD_SELF_BLINK  = 0x66,   /* also the internal "set LED state" entry */
    PM_CMD_GET_BLINK   = 0x67
} PmCommandCode;

/* ---- PMIC SPI settings: device 0, 1 MHz (0x8802 hold / 0x8002 last) ---- */
#define PM_SPICNT_BASE         0x8002

/* ---- PMIC registers ---- */
#define PM_REG_CONTROL         0
#define PM_REG_STATUS          1     /* bit 0: battery low                */
#define PM_REG_BACKLIGHT_LEVEL 4     /* DS Lite: 0..3                     */

/* ---- PMIC control register bits (register 0) ---- */
#define PM_CTL_SOUND_AMP        0x01   /* sound amplifier power           */
#define PM_CTL_VOLUME_CTRL      0x02   /* sound volume control            */
#define PM_CTL_BACKLIGHT_BOTTOM 0x04
#define PM_CTL_BACKLIGHT_TOP    0x08
#define PM_CTL_BACKLIGHT_BOTH   (PM_CTL_BACKLIGHT_BOTTOM | PM_CTL_BACKLIGHT_TOP)
#define PM_CTL_LED_BLINK        0x10   /* 0 = LED steady on               */
#define PM_CTL_LED_FAST         0x20   /* blink speed: 1 = fast           */
#define PM_CTL_POWER_OFF        0x40   /* system power off                */

/* ---- LED states (written to control bits 4-5) ---- */
typedef enum {
    PM_LED_ON         = 1,
    PM_LED_BLINK_LOW  = 2,
    PM_LED_BLINK_HIGH = 3
} PmLedState;

/* ---- LED patterns (VBlank driven, 0..15) ---- */
#define PM_LED_PATTERN_NONE        0
#define PM_LED_PATTERN_ON          1
#define PM_LED_PATTERN_BLINK_LOW   2
#define PM_LED_PATTERN_BLINK_HIGH  3
#define PM_LED_PATTERN_FIRST_BITS  4   /* 4..15: bit-string patterns */

/* ---- Utility numbers (PM_CMD_UTILITY) ---- */
enum {
    PM_UTIL_LED_ON               = 1,
    PM_UTIL_LED_BLINK_HIGH       = 2,
    PM_UTIL_LED_BLINK_LOW        = 3,
    PM_UTIL_BOTTOM_BACKLIGHT_ON  = 4,
    PM_UTIL_BOTTOM_BACKLIGHT_OFF = 5,
    PM_UTIL_TOP_BACKLIGHT_ON     = 6,
    PM_UTIL_TOP_BACKLIGHT_OFF    = 7,
    PM_UTIL_BOTH_BACKLIGHTS_ON   = 8,
    PM_UTIL_BOTH_BACKLIGHTS_OFF  = 9,
    PM_UTIL_SOUND_AMP_ON         = 10,
    PM_UTIL_SOUND_AMP_OFF        = 11,
    PM_UTIL_VOLUME_CTRL_ON       = 12,
    PM_UTIL_VOLUME_CTRL_OFF      = 13,
    PM_UTIL_FORCE_POWER_OFF      = 14,
    PM_UTIL_FORCE_POWER_ON       = 15
};

/* ---- Sleep wake-up trigger bits (SLEEP_START first parameter) ---- */
#define PM_WAKE_KEY        0x01    /* KEYCNT pattern, IE key           */
#define PM_WAKE_RTC_ALARM  0x02    /* RTC alarm on SI, IE bit 7        */
#define PM_WAKE_LID_OPEN   0x04    /* hinge opened, IE bit 22          */
#define PM_WAKE_CARD       0x08    /* card IREQ                        */
#define PM_WAKE_CARTRIDGE  0x10    /* GBA slot                         */

/* ---- Register access ---- */
void   Pm_SetSpiChipSelect(int hold);
u16    Pm_ReadRegister(u16 reg);
void   Pm_WriteRegister(u16 reg, u16 val);
void   Pm_ClearControlBits(u8 mask);
void   Pm_SetControlBits(u32 mask);

/* ---- Service ---- */
void   PM_Init(void);
void   PM_AnalyzeCommand(u32 tag, u32 data, BOOL err);   /* tag-8 FIFO callback */
void   PM_ExecuteProcess(SpiRequest *req);               /* SPI thread entry    */
void   PMi_SetLED(PmLedState ledState);
void   PMi_SwitchUtilityProc(u32 utility);
void   PMi_DoSleep(u16 wakeTriggers, u16 keyPattern);
void   PMi_SendPxiData(u32 data);

/* ---- LED patterns ---- */
void   PM_SetLEDPattern(u32 pattern);
u16    PM_GetLEDPattern(void);
void   PM_SelfBlinkProc(void);
void   boot_VBlankLedUpdate(void);                       /* VBlank IRQ handler  */

#endif /* FW_PM_H */
