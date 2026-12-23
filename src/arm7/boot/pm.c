/*
 * pm.c  --  Power management (PMIC) service of the ARM7 firmware (Part 2)
 *
 * Clean-room implementation from the behaviour spec:
 *   kameware/docs/spec/03_arm7_boot.md sections 3.7.1-3.7.5 (registers, LED,
 *   utilities, blink patterns, sleep) and
 *   kameware/docs/spec/05_pxi_shared_memory.md section 5.5 (PM requests, tag 8).
 *
 * The PMIC is SPI device 0. Register 0 (control) holds the sound amplifier,
 * volume control, both backlights, the two LED bits and the power-off bit.
 */

#include "fw_pm.h"

/* ---- Hardware registers used by the sleep sequence (GBATEK) ---- */
#define FW_REG_IME          (*(vu16 *)0x04000208)
#define FW_REG_KEYCNT       (*(vu16 *)0x04000132)
#define FW_REG_RCNT         (*(vu16 *)0x04000134)

#define FW_KEYCNT_IRQ_ENABLE    0x4000
#define FW_RCNT_MODE_MASK       0xC000
#define FW_RCNT_MODE_GPIO       0x8000
#define FW_RCNT_SI_OUTPUT       0x0040      /* SI pin direction (1 = output) */
#define FW_RCNT_SI_IRQ_ENABLE   0x0100

/* ---- SPI packet format (spec 05 section 5.1) ---- */
#define PM_PACKET_START         0x02000000u
#define PM_PACKET_END           0x01000000u
#define PM_PACKET_INDEX_SHIFT   16
#define PM_PACKET_INDEX_MASK    0x000F0000u
#define PM_PACKET_PAYLOAD_MASK  0x0000FFFFu
#define PM_PACKET_WORDS         16

#define PM_SPI_DEVICE           3           /* SPI service entry: power manager */
#define PM_PXI_TAG              8
#define PM_LED_PATTERN_MAX      15
#define PM_REG_READ_RESULT_BASE 0x70        /* REG_READ answers 0x70 + register */

/* Provided by the sound driver: sleep / wake-up sequences (spec 03 3.11.3). */
extern void SndPowerOff(void);
extern void SndPowerOn(void);

/* ---- Service state ---- */
static BOOL sPmInited;                      /* set by PM_Init                  */
static u16  sPacketWords[PM_PACKET_WORDS];  /* request being assembled         */
static u16  sLedPattern;                    /* VBlank-driven pattern 0..15     */
static u16  sLedState;                      /* last LED state written (PmLedState) */
static u32  sBlinkFrameCounter;             /* frame position in the pattern   */

/* Wait for the end of an SPI transfer. */
static inline void spi_wait_busy(void)
{
    while (REG_SPICNT & SPICNT_BUSY)
        SVC_WaitByLoop(1);
}

/* Original: PMi_ChangeSpiMode @ 0x0380453C
 * Asserts/releases the PMIC chip-select (SPICNT hold bit). */
void Pm_SetSpiChipSelect(int hold)
{
    REG_SPICNT = (u16)(hold ? (PM_SPICNT_BASE | SPICNT_HOLD) : PM_SPICNT_BASE);
}

/* Original: PMi_GetRegister @ 0x03804450
 * Reads a PMIC register: sends (reg | 0x80), then reads the byte. */
u16 Pm_ReadRegister(u16 reg)
{
    spi_wait_busy();
    Pm_SetSpiChipSelect(1);
    REG_SPIDATA = (reg & 0xFF) | 0x80;     /* bit 7 = read */
    spi_wait_busy();
    Pm_SetSpiChipSelect(0);
    REG_SPIDATA = 0;
    spi_wait_busy();
    return REG_SPIDATA & 0xFF;
}

/* Original: PMi_SetRegister @ 0x038044D8 */
void Pm_WriteRegister(u16 reg, u16 val)
{
    spi_wait_busy();
    Pm_SetSpiChipSelect(1);
    REG_SPIDATA = reg & 0x7F;              /* bit 7 = 0: write */
    spi_wait_busy();
    Pm_SetSpiChipSelect(0);
    REG_SPIDATA = val & 0xFF;
}

/* Original: PMi_ResetControl @ 0x03804418 -- clear bits of register 0. */
void Pm_ClearControlBits(u8 mask)
{
    u8 control = (u8)Pm_ReadRegister(PM_REG_CONTROL);
    Pm_WriteRegister(PM_REG_CONTROL, control & ~mask);
}

/* Original: PMi_SetControl @ 0x03804434 -- set bits of register 0. */
void Pm_SetControlBits(u32 mask)
{
    u32 control = Pm_ReadRegister(PM_REG_CONTROL);
    Pm_WriteRegister(PM_REG_CONTROL, (u16)(control | mask));
}

/* Original: PMi_SetLED @ 0x03804550 (named Pm_SetBackLight before)
 * Writes an LED state to control bits 4-5 (spec 03 section 3.7.3). */
void PMi_SetLED(PmLedState ledState)
{
    switch (ledState) {
    case PM_LED_ON:
        Pm_ClearControlBits(PM_CTL_LED_BLINK);
        break;
    case PM_LED_BLINK_HIGH:
        Pm_SetControlBits(PM_CTL_LED_BLINK | PM_CTL_LED_FAST);
        break;
    case PM_LED_BLINK_LOW:
        Pm_ClearControlBits(PM_CTL_LED_FAST);
        Pm_SetControlBits(PM_CTL_LED_BLINK);
        break;
    default:
        return;                             /* not an LED state */
    }
    sLedState = (u16)ledState;
}

/* Original: PMi_SwitchUtilityProc @ 0x03804594 (named Pm_DoUtility before)
 * PM utility commands (spec 03 section 3.7.3, spec 05 section 5.5). */
void PMi_SwitchUtilityProc(u32 utility)
{
    switch (utility) {
    case PM_UTIL_LED_ON:
        PM_SetLEDPattern(PM_LED_PATTERN_ON);
        PMi_SetLED(PM_LED_ON);
        break;
    case PM_UTIL_LED_BLINK_HIGH:
        PM_SetLEDPattern(PM_LED_PATTERN_BLINK_HIGH);
        PMi_SetLED(PM_LED_BLINK_HIGH);
        break;
    case PM_UTIL_LED_BLINK_LOW:
        PM_SetLEDPattern(PM_LED_PATTERN_BLINK_LOW);
        PMi_SetLED(PM_LED_BLINK_LOW);
        break;
    case PM_UTIL_BOTTOM_BACKLIGHT_ON:  Pm_SetControlBits(PM_CTL_BACKLIGHT_BOTTOM);   break;
    case PM_UTIL_BOTTOM_BACKLIGHT_OFF: Pm_ClearControlBits(PM_CTL_BACKLIGHT_BOTTOM); break;
    case PM_UTIL_TOP_BACKLIGHT_ON:     Pm_SetControlBits(PM_CTL_BACKLIGHT_TOP);      break;
    case PM_UTIL_TOP_BACKLIGHT_OFF:    Pm_ClearControlBits(PM_CTL_BACKLIGHT_TOP);    break;
    case PM_UTIL_BOTH_BACKLIGHTS_ON:   Pm_SetControlBits(PM_CTL_BACKLIGHT_BOTH);     break;
    case PM_UTIL_BOTH_BACKLIGHTS_OFF:  Pm_ClearControlBits(PM_CTL_BACKLIGHT_BOTH);   break;
    case PM_UTIL_SOUND_AMP_ON:         Pm_SetControlBits(PM_CTL_SOUND_AMP);          break;
    case PM_UTIL_SOUND_AMP_OFF:        Pm_ClearControlBits(PM_CTL_SOUND_AMP);        break;
    case PM_UTIL_VOLUME_CTRL_ON:       Pm_SetControlBits(PM_CTL_VOLUME_CTRL);        break;
    case PM_UTIL_VOLUME_CTRL_OFF:      Pm_ClearControlBits(PM_CTL_VOLUME_CTRL);      break;
    case PM_UTIL_FORCE_POWER_OFF:
        SndPowerOff();
        Pm_ClearControlBits(PM_CTL_SOUND_AMP);
        Pm_SetControlBits(PM_CTL_POWER_OFF);
        break;
    case PM_UTIL_FORCE_POWER_ON:
        Pm_ClearControlBits(PM_CTL_POWER_OFF);
        break;
    default:
        break;
    }
}

/* ======================================================================== */
/* LED blink patterns (spec 03 section 3.7.4)                                */
/* ======================================================================== */

/* Patterns 4..15: bit string read MSB first (left-aligned in 64 bits), one
 * bit per `resolution` frames, `length` bits per cycle; 1 = ON, 0 = BLINK_LOW. */
typedef struct {
    u64 bits;
    u16 length;
    u16 resolution;
} PmBlinkPattern;

static const PmBlinkPattern sBlinkPatterns[PM_LED_PATTERN_MAX - PM_LED_PATTERN_FIRST_BITS + 1] = {
    { 0xAAull     << 56,  8, 1 },   /*  4 */
    { 0xCCull     << 56,  8, 1 },   /*  5 */
    { 0xE38ull    << 52, 12, 1 },   /*  6 */
    { 0xF0F0ull   << 48, 16, 1 },   /*  7 */
    { 0xF83Eull   << 48, 20, 1 },   /*  8 */
    { 0xFCull     << 56, 12, 1 },   /*  9 */
    { 0xFFull     << 56, 16, 1 },   /* 10 */
    { 0xFFCull    << 52, 20, 1 },   /* 11 */
    { 0xFFull     << 56, 32, 1 },   /* 12 */
    { 0xFF00FFull << 40, 32, 1 },   /* 13 */
    { 0xFFFFFFull << 40, 32, 1 },   /* 14 */
    { 0xC3ull     << 56, 40, 2 },   /* 15: wireless */
};

/* Queues an LED-state entry for the SPI thread. Returns FALSE if full. */
static BOOL PMi_QueueLedState(PmLedState ledState)
{
    return Spi_SendCommandToThread(PM_SPI_DEVICE, PM_CMD_SELF_BLINK, 1, ledState, 0) != 0;
}

/* Original: PM_SetLEDPattern @ 0x038047BC (named boot_SystemCmd66_SetState)
 * Patterns above 15 are ignored. */
void PM_SetLEDPattern(u32 pattern)
{
    if (pattern <= PM_LED_PATTERN_MAX) {
        sLedPattern = (u16)pattern;
        sBlinkFrameCounter = 0;
    }
}

/* Original: PM_GetLEDPattern @ 0x038047B0 */
u16 PM_GetLEDPattern(void)
{
    return sLedPattern;
}

/* Original: PM_SelfBlinkProc @ 0x038047D4 (named boot_SystemCmd66_SendState)
 * One pattern step, called from the VBlank interrupt. */
void PM_SelfBlinkProc(void)
{
    PmLedState wanted;

    if (sLedPattern == PM_LED_PATTERN_NONE) {
        /* Force the LED steady at the first VBlank after the service start. */
        if (PMi_QueueLedState(PM_LED_ON))
            PM_SetLEDPattern(PM_LED_PATTERN_ON);
        return;
    }

    if (sLedPattern < PM_LED_PATTERN_FIRST_BITS) {
        static const u8 sSteadyState[PM_LED_PATTERN_FIRST_BITS] = {
            0, PM_LED_ON, PM_LED_BLINK_LOW, PM_LED_BLINK_HIGH
        };
        wanted = (PmLedState)sSteadyState[sLedPattern];
    } else {
        const PmBlinkPattern *pattern = &sBlinkPatterns[sLedPattern - PM_LED_PATTERN_FIRST_BITS];
        u32 bitIndex = sBlinkFrameCounter / pattern->resolution;

        wanted = ((pattern->bits >> (63 - bitIndex)) & 1) ? PM_LED_ON : PM_LED_BLINK_LOW;

        sBlinkFrameCounter++;
        if (sBlinkFrameCounter >= (u32)pattern->length * pattern->resolution)
            sBlinkFrameCounter = 0;
    }

    if (wanted != (PmLedState)sLedState)
        PMi_QueueLedState(wanted);         /* full queue: retried next frame */
}

/* Original: boot_VBlankLedUpdate @ 0x037FACD8 (named Pm_UpdateLedBlink)
 * VBlank handler of the boot: LED pattern step once the PM service runs,
 * then the IRQ check flag that paces the service loop. */
void boot_VBlankLedUpdate(void)
{
    if (sPmInited)
        PM_SelfBlinkProc();
    OS_SetIrqCheckFlag(OS_IE_VBLANK);
}

/* Original: PM_Init @ 0x038043AC (named Pm_ResetPxiState) */
void PM_Init(void)
{
    int i;

    for (i = 0; i < PM_PACKET_WORDS; i++)
        sPacketWords[i] = 0;
    sPmInited = TRUE;
}

/* Original: PMi_SendPxiData @ 0x038043FC
 * Sends one word on the PM tag, retrying until the FIFO accepts it. */
void PMi_SendPxiData(u32 data)
{
    while (PXI_SendWordByFifo(PM_PXI_TAG, data, FALSE) < 0)
        ;
}

/* ======================================================================== */
/* PMi_DoSleep  --  Original @ 0x03804664 (named Pm_GoSleepMode before)      */
/* Sleep sequence (spec 03 section 3.7.5).                                   */
/* ======================================================================== */

void PMi_DoSleep(u16 wakeTriggers, u16 keyPattern)
{
    u16        savedIme;
    OSIntrMode savedCpsr;
    OSIrqMask  savedIe;
    u16        savedControl;
    u16        savedRcnt = 0;
    BOOL       rcntSaved = FALSE;

    /* 1. Save and disable IME, CPSR IRQ and IE. */
    savedIme = FW_REG_IME;
    FW_REG_IME = 0;
    savedCpsr = OS_DisableInterrupts();
    savedIe = OS_SetIrqMask(0);

    /* 2-4. Save the control register, dim the LED, sound off. */
    savedControl = Pm_ReadRegister(PM_REG_CONTROL);
    PM_SetLEDPattern(PM_LED_PATTERN_BLINK_LOW);
    PMi_SetLED(PM_LED_BLINK_LOW);
    PMi_SetLED(PM_LED_BLINK_LOW);
    SndPowerOff();
    Pm_ClearControlBits(PM_CTL_SOUND_AMP);

    /* 5. Arm the requested wake-up sources. */
    if (wakeTriggers & PM_WAKE_KEY) {
        FW_REG_KEYCNT = (u16)(FW_KEYCNT_IRQ_ENABLE | keyPattern);
        OS_EnableIrqMask(OS_IE_KEY);
    }
    if (wakeTriggers & PM_WAKE_LID_OPEN)
        OS_EnableIrqMask(OS_IE_UNFOLD);
    if (wakeTriggers & PM_WAKE_RTC_ALARM) {
        savedRcnt = FW_REG_RCNT;
        rcntSaved = TRUE;
        FW_REG_RCNT = (u16)((FW_REG_RCNT & ~FW_RCNT_MODE_MASK) | FW_RCNT_MODE_GPIO);
        FW_REG_RCNT = (u16)(FW_REG_RCNT & ~FW_RCNT_SI_OUTPUT);  /* SI = input */
        FW_REG_RCNT = (u16)(FW_REG_RCNT | FW_RCNT_SI_IRQ_ENABLE);
        OS_EnableIrqMask(OS_IE_RTC);
    }
    if (wakeTriggers & PM_WAKE_CARD)
        OS_EnableIrqMask(OS_IE_CARD_IREQ);
    if (wakeTriggers & PM_WAKE_CARTRIDGE)
        OS_EnableIrqMask(OS_IE_CARTRIDGE);

    /* 6. Interrupts back on, sleep until an enabled interrupt. */
    OS_EnableInterrupts();
    FW_REG_IME = 1;
    SVC_Sleep();

    /* 7. Restore the PMIC control (backlights + LED), RCNT, sound. */
    Pm_WriteRegister(PM_REG_CONTROL, savedControl);
    if (rcntSaved)
        FW_REG_RCNT = savedRcnt;
    Pm_SetControlBits(PM_CTL_SOUND_AMP);
    SndPowerOn();

    /* 8. Wake-up notification: one PM word whose data field is 0. */
    PMi_SendPxiData(0);

    /* 9. Re-enable the saved IE bits (OR: wake-up sources stay enabled). */
    FW_REG_IME = 0;
    OS_EnableIrqMask(savedIe);
    OS_RestoreInterrupts(savedCpsr);
    FW_REG_IME = savedIme;
}

/* ======================================================================== */
/* PM_ExecuteProcess  --  Original @ 0x03804168 (named Pm_PxiCommandDispatch)*/
/* Runs a queued PM entry in the SPI thread, unless the device is busy.      */
/* ======================================================================== */

void PM_ExecuteProcess(SpiRequest *req)
{
    OSIntrMode intr;
    u32 value;

    intr = OS_DisableInterrupts();
    if (!Spi_IsDeviceFree()) {
        OS_RestoreInterrupts(intr);
        SPIi_ReturnResult(req->command & 0xFFFF, SPI_RESULT_BUSY);
        return;
    }
    Spi_SetDeviceBusy(PM_SPI_DEVICE);
    OS_RestoreInterrupts(intr);

    switch (req->command) {
    case PM_CMD_SLEEP_START:
        PMi_DoSleep((u16)req->arg1, (u16)req->arg2);
        break;

    case PM_CMD_UTILITY:
        PMi_SwitchUtilityProc(req->arg1);
        SPIi_ReturnResult(PM_CMD_UTILITY, SPI_RESULT_OK);
        break;

    case PM_CMD_REG_WRITE:
        Pm_WriteRegister(req->arg1 & 0xFFFF, req->arg2 & 0xFF);
        SPIi_ReturnResult(PM_CMD_REG_WRITE, SPI_RESULT_OK);
        break;

    case PM_CMD_REG_READ:
        value = Pm_ReadRegister(req->arg1 & 0xFFFF);
        SPIi_ReturnResult((PM_REG_READ_RESULT_BASE + (req->arg1 & 0xFFFF)) & 0xFFFF,
                          (SpiResult)value);
        break;

    case PM_CMD_SELF_BLINK:                 /* LED-state entry from the VBlank step */
        PMi_SetLED((PmLedState)req->arg1);
        break;

    default:
        SPIi_ReturnResult(req->command & 0xFFFF, SPI_RESULT_BAD_CMD);
        break;
    }
    Tp_NotifyCommandDone(PM_SPI_DEVICE);
}

/* ======================================================================== */
/* PM_AnalyzeCommand  --  Original @ 0x03804264 (named Pm_PxiRecvCallback)   */
/* Tag-8 receive callback (interrupt context): assembles the packet (spec 05 */
/* section 5.1), answers at once or queues an entry for the SPI thread.      */
/* ======================================================================== */

void PM_AnalyzeCommand(u32 tag, u32 data, BOOL err)
{
    u32 firstWord;
    u32 command;
    u32 firstParam;

    (void)tag;
    (void)err;

    if (data & PM_PACKET_START) {
        int i;
        for (i = 0; i < PM_PACKET_WORDS; i++)
            sPacketWords[i] = 0;
    }
    sPacketWords[(data & PM_PACKET_INDEX_MASK) >> PM_PACKET_INDEX_SHIFT] =
        (u16)(data & PM_PACKET_PAYLOAD_MASK);

    if ((data & PM_PACKET_END) == 0)
        return;                             /* more words to come */

    firstWord  = sPacketWords[0];
    command    = (firstWord >> 8) & 0xFF;
    firstParam = firstWord & 0xFF;

    switch (command) {
    case PM_CMD_SYNC:
        SPIi_ReturnResult(PM_CMD_SYNC, SPI_RESULT_OK);
        break;

    case PM_CMD_SLEEP_START:                /* triggers, key logic + pattern */
        if (!Spi_SendCommandToThread(PM_SPI_DEVICE, command, 2, firstParam, sPacketWords[1]))
            SPIi_ReturnResult(command, SPI_RESULT_BUSY);
        break;

    case PM_CMD_UTILITY:                    /* utility number bits 23-16 | 15-0 */
        if (!Spi_SendCommandToThread(PM_SPI_DEVICE, command, 1,
                                     (firstParam << 16) | sPacketWords[1], 0))
            SPIi_ReturnResult(command, SPI_RESULT_BUSY);
        break;

    case PM_CMD_REG_WRITE:                  /* register, value */
        if (!Spi_SendCommandToThread(PM_SPI_DEVICE, command, 2, firstParam, sPacketWords[1]))
            SPIi_ReturnResult(command, SPI_RESULT_BUSY);
        break;

    case PM_CMD_REG_READ:                   /* register */
        if (!Spi_SendCommandToThread(PM_SPI_DEVICE, command, 1, firstParam, 0))
            SPIi_ReturnResult(command, SPI_RESULT_BUSY);
        break;

    case PM_CMD_SELF_BLINK:                 /* pattern > 15 ignored, still success */
        PM_SetLEDPattern(firstParam);
        SPIi_ReturnResult(PM_CMD_SELF_BLINK, SPI_RESULT_OK);
        break;

    case PM_CMD_GET_BLINK:
        SPIi_ReturnResult(PM_CMD_GET_BLINK, (SpiResult)PM_GetLEDPattern());
        break;

    default:
        SPIi_ReturnResult(command, SPI_RESULT_BAD_CMD);
        break;
    }
}
