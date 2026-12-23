/*
 * fw_svc.h  --  ARM7 BIOS calls (SWI) used by the firmware.
 *
 * Implementation: rt/os_asm.s (original THUMB stubs, 2-4 instructions).
 * SWI numbers VERIFIED on 2026-07-11 against the stub encodings of the
 * original binary (arm7boot_rebased.bin, region 0x038048D4..0x0380494B) and the
 * GBATEK "BIOS Functions" doc. Canonical NitroSDK names (systemCall.h).
 *
 *   swi 0x03  WaitByLoop        swi 0x0B  CpuSet
 *   swi 0x04  IntrWait          swi 0x0C  CpuSetFast
 *   swi 0x05  VBlankIntrWait    swi 0x1A  GetSinTable
 *   swi 0x06  Halt              swi 0x1B  GetPitchTable
 *   swi 0x07  Sleep (NDS7)      swi 0x1C  GetVolumeTable
 *   swi 0x08  SoundBias(level r0, delay r1) (NDS7)
 */
#ifndef FW_SVC_H
#define FW_SVC_H

#include "fw_types.h"

/* Calibrated wait: ~4 cycles per iteration. Original: SVC_WaitByLoop @ 0x038048D4 */
void SVC_WaitByLoop(s32 count);

/* Halts the CPU until the next IRQ. Original: SVC_Halt @ 0x038048EE */
void SVC_Halt(void);

/* Deep sleep mode (NDS7 only). Original: SVC_Sleep @ 0x038048F2 */
void SVC_Sleep(void);

/* Sound bias -> 0x200 (gradual ramp up, `stepLoops` wait loops per
 * step). Original: SVC_SetSoundBias @ 0x038048FA (swi 8, r0=1) */
void SVC_SetSoundBias(s32 stepLoops);

/* Sound bias -> 0 (gradual ramp down). Original: SVC_ResetSoundBias
 * @ 0x03804902 (swi 8, r0=0) */
void SVC_ResetSoundBias(s32 stepLoops);

/* BIOS memory copy/fill. dmaCntData: bits 0-20 = number of
 * units, bit 24 = fill (fixed source), bit 26 = 32-bit units (CpuSet).
 * CpuSetFast works in 32-byte blocks. GBATEK "CpuSet/CpuFastSet".
 * Originals: SVC_CpuSet @ 0x03804914, SVC_CpuSetFast @ 0x03804918 */
void SVC_CpuSet(const void *srcp, void *destp, u32 dmaCntData);
void SVC_CpuSetFast(const void *srcp, void *destp, u32 dmaCntData);

/* NDS7 BIOS sound tables. Originals @ 0x03804940/44/48 */
s16 SVC_GetSinTable(int index);
u16 SVC_GetPitchTable(int index);
u8  SVC_GetVolumeTable(int index);

#endif /* FW_SVC_H */
