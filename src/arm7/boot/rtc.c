/*
 * rtc.c  --  RTC init of the ARM7 firmware (Part 2)
 *
 * FUNCTIONAL RECONSTRUCTION ("user" code). Rewritten from the Ghidra
 * decompilation (src/arm7/boot/user/rtc.c), base 0x037FA800.
 *
 * Most of the RTC driver (RTC_*, RTCi_*, Rtc*) is NitroSDK code (to be linked):
 * only the firmware-specific init sequence is reconstructed here.
 */

#include "fw_os.h"
#include "fw_hw.h"

/* RTCi_*: raw RTC registers -- provided by the NitroSDK (to be linked). */
extern void RTCi_ReadRawStatus2(u16 *status);
extern void RTCi_WriteRawStatus2(const u16 *status);
extern void RTCi_WriteRawAlarm1(const void *alarm);
extern void RTCi_WriteRawAlarm2(const void *alarm);

/* Init value of the alarm registers (zeroed buffer of the firmware). */
extern const void *g_rtcAlarmInit;   /* DAT_037FAC4C */

/* Original: boot_InitRtcStatus @ 0x037FABFC (named rtc_init_status_regs before)
 * Configures STATUS2 (bits 0x44 = INT1 steady/alarm1 mode), clears both
 * alarm registers, then resets the interrupt bits of STATUS2. */
void boot_InitRtcStatus(void)
{
    u16 status2[4];

    RTCi_ReadRawStatus2(status2);
    status2[0] = (status2[0] & 0xFFF0) | 0x44;
    RTCi_WriteRawStatus2(status2);

    RTCi_WriteRawAlarm1(g_rtcAlarmInit);
    RTCi_WriteRawAlarm2(g_rtcAlarmInit);

    status2[0] &= 0xFFB0;
    RTCi_WriteRawStatus2(status2);
}
