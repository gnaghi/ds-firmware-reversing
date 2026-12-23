# Open points — results of batch A (2026-10-07)

Scope: category-C points OP-01..OP-15, OP-20, OP-21, OP-33, OP-48, OP-49 (chapters 01–05 and 11).
Chapters edited by this batch: 01, 02, 03, 04, 05, 11, plus `docs/legacy/arm7_firmware.md` (OP-04).
Chapters 06–10, 12 and `open_points.md` were **not** edited; the text to apply there is given per
point under "For other files".

Sources used: byte-exact sources in `src/match/*/user` and `src/match/*/sdk`, the part binaries in
`firmware/dump/dumped` (disassembled with devkitARM objdump), the retail BIOS dumps
`firmware/dump/BIOSNDS7.ROM` / `BIOSNDS9.ROM`, the boot ROM source (`sdk/ntr_bootrom-src`, prototype
TS1), the Marionea WL source, the NitroSDK headers, and the game ROMs in `firmware/roms`.

## Summary

| OP | Status | One-line answer |
|----|--------|-----------------|
| OP-01 | resolved | ITCM routine 0x01FF8084 = register handshake with one specific Slot-2 device (Nintendo maker, game code 0, 32-byte code signature at 0x08000180); writes no firmware state |
| OP-02 | resolved (meaning) / accepted (rationale) | "ac" = first bytes of the 0x88-byte authentication block ('a','c',1,0 + RSA-1024 + serial) appended after the used ROM area of signed cards (all Download Play cards among 6 ROMs); why it selects the in-place patch is not explained by code |
| OP-03 | resolved | greying reachable for a non-GBA Game Pak (Rumble Pak etc.); for a GBA cartridge only for one frame when the menu's probe sees the removal first, then termination |
| OP-04 | resolved | `docs/legacy/arm7_firmware.md` §3 already had 0x02358B20; row reordered and annotated |
| OP-05 | resolved | no reader of header 0x22/0x24 or 0x14 bits 13..15 anywhere (BIOS reads 0x00..0x1F, retail ARM7 BIOS uses bits 0..12 only); write as observed |
| OP-06 | accepted | top bytes 0x80 read by no code; ×4 is the encoding undone by the ARM7; intent not recoverable from code |
| OP-07 | resolved | retail BIOS = source: CRC error flag 0x027FF82C, 64 KB main RAM cleared, both CPUs hang (black screen) |
| OP-08 | resolved | nothing reads or modifies settings 0x56; carried unchanged in the 6-byte alarm block |
| OP-09 | resolved (was B) | RTC: CS active high, SCK idles high, data set while SCK low / latched on rising edge, LSB first; command byte = 0x06 \| reg code<<4 (bit-reversed reg no.) \| 0x80 read |
| OP-10 | resolved | IE bit 19 (card data transfer complete); the retail BIOS loader enables it itself (and forces IME = 1) and disables bits 19/20 at the end |
| OP-11 | resolved | BIOS takes no lock; exclusion by sequencing (bus with ARM7 since the ARM9's last unlock, ARM9 silent until CARD_LOADED) |
| OP-12 | resolved | yes, main thread blocked by preemption (worker prio 14 outranks main 16) |
| OP-13 | resolved | boot sequence ends with Marionea `WShutdown` (RF hibernate, BBP low current, SDO high, BBP off): power saving |
| OP-14 | resolved | ARM9 PM callback completes any pending request early with result 4 and releases the PM lock; otherwise no effect |
| OP-15 | resolved | region 2 never programmed (BIOS does not either); only its AP (none) and cache bits (off) written |
| OP-20 | resolved | halt ends on any FIFO receive; the word releases the PM lock; sleep-end flag never tested (old PM library) |
| OP-21 | resolved | order guaranteed by the PXI IPCSYNC start-up handshake; nothing outside the firmware reads the block |
| OP-33 | resolved | 0x027FF812 = BIOS "normal-mode-only card" flag; 0x027FF814 = BIOS "on debugger" flag (SDK debugger buffer 1), cleared so a downloaded program never sees "debugger" |
| OP-48 | resolved | SWI numbers verified; ARM9 IntrWait (0x04) and Halt (0x06) are not used, table corrected |
| OP-49 | resolved | ARM9: timer 0 tick, timer 1 alarms, timers 2/3 unused; DMA 3 graphics, DMA 2 wireless (WM/MB), DMA 0 Game Pak header copy, DMA 1 unused |

Proposed tracker update: all 21 points move to `settled (2026-10-07, …)`, except OP-02 (settled for
the meaning; rationale `accepted`) and OP-06 (`accepted (no reader; reproduce as observed)`). The
B count of category C drops by one (OP-09); OP-24 (the other C/B point) is outside this batch.

---

## OP-01 — ITCM routine 0x01FF8084

**Answer.** The ARM9 boot image has an ITCM autoload section (0x320 bytes at load address 0x023307E0,
copied to 0x01FF8000 by the start code; the crt0 module-params table at 0x023301F4 lists it, plus a
0x20-byte DTCM section from 0x02330B00). The routine at ITCM 0x01FF8084 (load 0x02330864):

1. gets a lock ID, locks the cartridge bus;
2. identification helper (ITCM 0x01FF8020): cartridge module info (0x027FFC30) says "GBA cartridge",
   module ID (+0) = 0, maker code (+6) = 0x3130 ("01"), game code (+8) = 0, and the 32 bytes at
   0x08000180 equal the 32 bytes at the start of the ITCM section (an ARM code fragment:
   E3A06902 E3A07403 E59F0068 E3A01009 E1C010B0 E1D010B0 E2511009 1AFFFFF9);
3. if identified, interrupts off: up to 25× {write 0x000B to 0x08010420, SVC WaitByLoop(1), read back
   until 0x000B}; up to 25× {wait, read 0x08010420 until bit 14 set}; write 0x0400 to 0x0801040A; up
   to 25× {wait, read until bit 0 clear}; restore interrupts;
4. unlock the cartridge, release the lock ID.

No firmware variable is written. The device is not named anywhere in the SDKs or the bootrom source
(no match for these register addresses); described as "a Nintendo-maker Slot-2 device with a blank
game code".

**Evidence.** `boot_update` state 2 (src/match/arm9boot/user/boot_main.c) calls `FUN_01ff8084` after
`ctrdg_init_module_info`; crt0 `do_autoload` @ 0x0232C798 with module params @ 0x023301F4;
disassembly of arm9boot.bin 0x107E0..0x10B00 (ITCM image). Callees: OS_GetLockID @ 0x0232B204,
OS_LockCartridge @ 0x0232B35C, OS_DisableInterrupts @ 0x0232C450, SVC_WaitByLoop @ 0x0232C74C,
OS_RestoreInterrupts @ 0x0232C464, OS_UnLockCartridge @ 0x0232B1F4, OS_ReleaseLockID @ 0x0232B25C.
Note: the Ghidra export has no function at 0x02330864/0x02330800 (worth creating in Ghidra).

**Edited.** 01 §2.4 + §11; 04 §4.1.2 (autoload row), §4.3 state 2, new §4.7.4, pitfalls, §4.19.

## OP-02 — "ac" mark / 0x027FF87A

**Answer.** The two bytes 'a','c' looked for at ROM offset = header +0x80 (total used ROM size) are
the start of a 0x88-byte block: 'a','c',0x01,0x00, 0x80-byte RSA signature, 4-byte serial — the same
layout as the Download Play authentication code (ch. 08 §8.8.1). Present on ASMJ, ASMP, A2DP, ABLJ,
AYAJ (all Download Play capable), absent on ADMP (Animal Crossing WW) and CGWE (Game & Watch
Collection 2) — neither offers Download Play. Why value 1 selects the in-place patch is a design
choice not visible in the code; the behaviour is fully specified (ch. 03 §3.17).

**Evidence.** `card_check_ac_mark` @ 0x02327058 (src/match/arm9boot/user/boot_system.c); byte dumps
of the 6 ROMs at header +0x80 (block ends exactly 0x88 bytes later, followed by 0xFF padding).

**Edited.** 01 §3.1 table + §11; 03 §3.22; 04 §4.2 step 6; 05 §10.1 table; 11 glossary.

**For other files.** ch. 08 §8.8.1 row 0x00: replace "*(inferred: the "ac" mark and a version, as
appended to multiboot-signed programs)*" by "'a','c',0x01,0x00 — the same 4 bytes that start the
0x88-byte block appended after the used ROM area of signed cards (ch. 04 §4.2 step 6)". This also
answers half of OP-32 (header bytes); the serial word meaning stays open there.

## OP-03 — GBA item greying reachability

**Answer.** Frame order (NitroMain loop): `system_update` (→ `power_update`) → `boot_update` →
`menu_update`. `CTRDG_IsPulledOut` is latched (detectPullOut) and returns FALSE forever when no
Game Pak was present at boot (module ID 0xFFFF). `power_update` terminates only if `FW_STATUS_AGB`
(valid GBA logo at boot) and pulled out. So greying is the normal visible result for a Game Pak
without a valid GBA logo (Rumble Pak, other Slot-2 devices); for a GBA cartridge it appears only if
the removal is first detected by the menu's own probe in the same frame, and the next frame's power
update terminates.

**Evidence.** boot_nitromain.c loop; boot_power.c `power_update` / `system_update`; boot_screen.c
`menu_update` (CTRDG_IsPulledOut → text 48, palette 4); SDK ctrdg.c `CTRDG_IsPulledOut`,
`CTRDG_IsExisting`; boot_agb.c `agb_is_inserted`.

**Edited.** 01 §11; 04 §4.14.3.

## OP-04 — wrong GUI address in docs/legacy/arm7_firmware.md

**Answer.** §3 already listed 0x02358B20 (fixed earlier) but as the first row, out of order; moved
after part 1, part 1 given as 0x02320000..0x02358B1F (image ..0x02330B43 then .bss), with a note that
0x02000000 was wrong.

**Edited.** `docs/legacy/arm7_firmware.md` §3; 01 §11.

## OP-05 — header 0x22/0x24 and 0x14 bits 13..15

**Answer.** No reader. The BIOS `FlashHeader` is 0x20 bytes (source: one `ReadFlash` of
`sizeof(FlashHeader)`; the retail `SharedWork` keeps the copy at +0x30 and the BIOS CRC at +0x50, room
for exactly 0x20 bytes), so 0x22/0x24 are never read by the BIOS, and no firmware part reads them.
In the source, 0x14 bits 13..15 are "reserved 3 bits"; the retail ARM7 BIOS extracts bits 0..2/6..8/
9..11 and tests bit 12 only (0x2490..0x24DC). All seven images: 0x14 = 0x2CB2 (field 12..15 = 2,
consistent with "flash size 256 KB in 128 KB units", unverified). A brute-force CRC16 search (init 0
and 0xFFFF over every prefix of each part) found no meaningful match for 0x0B51/0x0DB3.

**Edited.** 02 §2.1.2, §2.2.1, §2.12.

**For other files.** ch. 12 §12.13 bullet "Header 0x22/0x24": append "No code reads them (BIOS reads
only 0x00..0x1F); settled 2026-10-07 (OP-05): keep the per-version values."

## OP-06 — Huffman part header top bytes

**Answer / status: accepted.** Word 0: the ARM7 reads 3 bytes and shifts right by 2
(`boot_NvramThread`, `words = size >> 2`); word 1: the ARM9 decoder clears bits 24..31
(boot_decomp_arm.c, `bic r4, r4, #0xff000000`). The 0x80 bytes are read by nothing; the ×4 is simply
the encoding. Authoring intent not recoverable from code. Reproduce as observed.

**Edited.** 02 §2.3.2, §2.12.

## OP-07 — retail BIOS on header-0x06 CRC mismatch

**Answer.** Retail = prototype: ARM7 BIOS compares header 0x06 with the CRC of the decompressed parts
and sets `SharedWork.flashCrcError` (0x027FF82C) = 1 (Thumb @ 0x2508..0x2512); later, if set, it clears
0x02000000..0x0200FFFF with a CpuFastSet fill (@ 0x136A → 0x25F0, literal 0x01004000); at the
jump to the firmware both CPUs test the flag and loop forever (`bne .`): ARM7 @ 0x2D30..0x2D38, ARM9
@ 0xFFFF01CC..0xFFFF01D4. The open-point text "ARM9 hangs, ARM7 clears" was incomplete: the ARM7 also
hangs.

**Edited.** 02 intro note, §2.5.2 table, §2.12. (E confirmation in melonDS no longer needed.)

## OP-08 — reader of settings alarm flags (0x56)

**Answer.** None. All accesses to `ncd.alarm` in the four parts use `.hour`/`.minute` only
(boot_dialog.c, boot_mode.c, boot_power.c, boot_nvram.c, gui_alarm.c); the GUI copies the whole
6-byte `NVRAMConfigAlarm` (0x52..0x57) in (`screen9_alarm_init`) and out (`alarm_save`, CpuCopy of
sizeof) unchanged. The "alarm on" answer is kept in the boot's mode work, not in the settings. No ARM7
code touches the settings fields.

**Edited.** 02 §2.8.2, §2.12.

## OP-09 — RTC command byte and CS polarity (was blocking)

**Answer.** From the retail-identical library code (ARM, in part 2):
- `RTCi_GpioStart` @ 0x03802AF4: RCNT low bits := (x & ~0x77) | 0x72 (all outputs, CS 0, SCK 1, data
  0), wait 2 loops, CS := 1, wait 2 loops → **CS active high**, clock idles high.
- `RTCi_GpioSendCommand` @ 0x03802B68: byte = inst | param; low bits 0x74 (CS 1, SCK 0); 8 bits LSB
  first: data with SCK 0, wait 9, SCK 1, wait 9 → data latched on the rising edge.
- `RTCi_GpioSendData` @ 0x03802BD8: same per byte.
- `RTCi_GpioReceiveData` @ 0x03802C68: low bits 0x64 (data input); per bit SCK 0, wait 9, sample bit
  0, shift into bit 7 of a right-shifting accumulator (LSB first), SCK 1, wait 9.
- `RTCi_GpioEnd` @ 0x03802B34: wait, CS := 0, wait.
- `RtcGpioTransfer` @ 0x03802610 compares the instruction with 0x86 (read) / 0x06 (write); e.g.
  `RTC_ReadStatus1` @ 0x038028F0 passes (0x86, 0x00). Register codes (RTC ARM7 instruction.h): stat1
  0x00, stat2 0x40, date+time 0x20, time 0x60, alarm1/INT1 0x10, alarm2 0x50, adjust 0x30, free 0x70 —
  i.e. the chip's register number bit-reversed in bits 4..6 (GBATEK writes the byte MSB first).

**Edited.** 03 §3.10.1 (rewritten transfer + full command table), §3.22.

## OP-10 — IE bit of the BIOS card handler

**Answer.** IE bit 19 (0x00080000, SDK `MC`, card data transfer complete); the firmware installs
`CardIntr` on it (`OS_SetIrqFunction(REG_OS_IE_MC_MASK, …)`, boot_main.c). The retail BIOS loader
enables it itself: `CalledFormIPL2` (Thumb @ 0x145A, from SWI 0x1D @ 0x1188: r0 ^ 0x145B, CardIntr
0x1E75, SetPause2Agb 0x11A4…) → block start @ 0x1C0A → enable @ 0x1B8E (IME 0, check-word bit 19
cleared, IF = IE |= bit 19, **IME = 1**); `CardIntr` @ 0x1E74 (returns if POSTFLG bit 0) chains blocks
or sets check-word bit 19 at 0x0380FFF8; the wait steps poll that bit then call terminate @ 0x1EBA
(DMA 3 wait, IE &= ~(bits 19|20), IF ack). −2 is returned when POSTFLG bit 0 is set; step 6 sets it
(@ 0x119C) and returns −1.

**Edited.** 03 §3.4.3 table, §3.15.2 step 2, §3.22.

## OP-11 — card lock during the BIOS loader

**Answer.** The BIOS takes no lock: 0x027FFFE0 appears in both BIOSes only as a base for a
main-memory-size probe (ARM7 @ 0x2646, ARM9 @ 0xFFFF048A); the ARM7 cannot write EXMEMCNT. Bus
ownership rests on sequencing (ARM9's last card unlock gives the bus to the ARM7 before ARM9_GO;
`card_check_pulled_out` returns at once until CARD_LOADED).

**Edited.** 05 §11.2, §14.

## OP-12 — main thread blocking during worker reads

**Answer.** Yes. `boot_PostNvramCommand` @ 0x037FAC50 calls `OS_WakeupThreadDirect`, which reschedules
immediately; the worker (priority 14) outranks the launcher thread (16, `OS_THREAD_LAUNCHER_PRIORITY`),
so the main thread (ready, not sleeping) runs again only when the worker sleeps. `boot_ReadFirmwareHeader`
uses the buffer right after posting and relies on this. Only an SPI device lock held by an SPI request
(`SPI_Lock` @ 0x03802F38 sleeps) could let the main thread run early; nothing issues one at that
time *(inferred)*. The old chapter text ("higher priority number … sleeps while it waits") was wrong.

**Edited.** 03 §3.3 note, §3.12, §3.22.

## OP-13 — purpose of the boot-time radio programming

**Answer.** Step 8 of the boot sequence is exactly Marionea `WShutdown` (WL/src/WlNic.c): RF type 2
hibernate (RF write 0xC008), BBP register 30 |= 0x3F ("lower BBP current"), `MREG_SCF_DIRECT` =
0x800D ("SDO high reduces module current"), `MREG_SHUTDOWN` = 1 (BBP off). The boot brings the
module up, programs it from the calibration block and leaves it in its lowest-power state for the
menu. The step was mislabelled "RF enable" in ch. 03 (fixed).

**Edited.** 03 §3.13, §3.22.

**For other files.** ch. 09: if it describes the boot calibration step 8 as an "enable", rename it
"shutdown (same as WShutdown)".

## OP-14 — ARM9 reaction to the unsolicited (0x66, 4) PM word

**Answer.** `PMi_CommonCallback` (ARM9 SDK pm.c, part 1 @ 0x0232F41C) ends every received word with
`PMi_CallCallbackAndUnlock(result)`: the PM lock is cleared and a registered callback is called once
with the result and cleared (0x60/0x62/0x67/0x70..0x73 additionally set a flag or buffer). So the
0x66/4 word completes a pending ARM9 PM request early with result 4 (`SPI_PXI_RESULT_EXCLUSIVE`) or
does nothing if none is pending; the real answer later completes nothing or a newer request.

**Edited.** 03 §3.7.4, §3.22.

## OP-15 — CP15 region 2

**Answer.** `init_cp15` @ 0x0232C80C writes c6 regions 0, 1, 3, 4, 5, 6, 7 only (values 0x04000033,
0x0200002B, 0x08000035, 0x0300001B, 0x0100002F, 0xFFFF001D, 0x027FF017); region 2 is never written.
The retail ARM9 BIOS writes no protection region at all (only c1, c7, c9), so region 2 keeps its
reset state. Region 2 gets AP "none" in both permission registers (0x05100011 instr., 0x15111011
data) and no cache/write-buffer bit (0x42/0x42/0x02). Replacement: write region 2 disabled.

**Edited.** 04 §4.1.2 (CP15 row rewritten with verified numbering), §4.19.

## OP-20 — ARM9 resume on the all-zero PM word

**Answer.** The firmware uses the old PM library (`NIOUFW_PM_OLD`, `PM_GoSleepMode` @ 0x0232F040,
180 bytes): IE := FIFO receive only, SLEEP_START sent, `OS_Halt` (CP15 WFI), then 100 ms spin,
LCD on, IE/CPSR/IME restored. `PMi_SleepEndFlag` is never tested in that version. Any FIFO receive
ends the halt; the received tag-8 word releases the PM lock taken by `PMi_SendSleepStart`. No
hardware test needed.

**Edited.** 05 §5.5 step 6, §14.

## OP-21 — boot-block clearing order

**Answer.** `NitroMain` calls `boot_init` (clear 0x027FF860..0x027FF8CB and 0x027FF819..0x027FF84F)
before `OS_Init` (PXI_Init IPCSYNC handshake, then OS_InitLock); the ARM7 `NitroSpMain` writes no
block word before its own `OS_Init` (first block write: 0x027FF868 after the header read). So the
order is enforced by the handshake. Readers outside the firmware: none (BIOS SharedWork ends at
+0x52; the SDK defines nothing in 0x027FF860..0x027FF8CB). A marker is optional.

**Edited.** 05 §10.2, §14.

## OP-33 — BIOS words 0x027FF812 / 0x027FF814

**Answer.** Prototype `SharedWork` +0x12 = `enableCardNormalOnly`, +0x14 = `isOnDebugger`; the retail
ARM7 BIOS matches: +0x12 := 1 when the decrypted card NORMAL-mode key equals the BIOS constant
(Thumb @ 0x1F50, compares SecureWork words with BIOS 0x1088) → the card is run in NORMAL mode only,
no secure-area load (development cards); +0x14 := 0 then 1 if the debugger probe succeeds (@ 0x26CA,
only with 8 MB main memory); `CalledFormIPL2` tests +0x14 == 1 before loading a debugger monitor.
The SDK names 0x027FF814 `HW_CHECK_DEBUGGER_BUF1`; `OSi_IsRunOnDebugger` reads BUF1 when
`HW_CHECK_DEBUGGER_SW` (0x027FFC10) is 0, else BUF2 (0x027FFC14). The firmware copies
0x027FF800..817 to 0x027FFC00 and puts the BIOS CRC (0x027FF850) at 0x027FFC10, so programs normally
read the copy at 0x027FFC14. The firmware: 0x027FF812 == 1 → card treated as bad logo
(`boot_select_card`); 0x027FF814 == 0 → ROM header card control |= 0x00406000 (KEY2 data/command
bits, GBATEK names) in `boot_init`; the GUI clears 0x027FF814 before a Download Play boot
(gui_rtc.c, `DL_BOOT_FLAG`) so that a downloaded program consulting buffer 1 never sees "debugger"
*(intent inferred)*.

**Edited.** 05 §10.1 table; 11 §11.G rows + 11.B shared-words row (0x027FFC00) + §11.H.

**For other files.** ch. 08 §8.12 open point mentioning 0x027FF812/814: mark resolved with
"0x027FF814 is the BIOS/SDK 'running on a debugger' flag (debugger buffer 1); the GUI clears it before
the download boot so that the child never takes debugger paths; see ch. 05 §10.1, ch. 11 §11.G".

## OP-48 — ARM9 SWI encodings

**Answer.** Scan of every Ghidra-listed function of parts 1 and 3 for `swi` and of all BL/BLX call
sites to the stubs: stubs 0x0232C748..0x0232C794 = SWI 0x00, 0x03, 0x04, 0x05, 0x06, 0x09 (×2), 0x0B,
0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15 as the SDK names say; inline:
`swi 0x30000` in reset_handover_stub (ARM), SWI 0x18 in svc_diff16_unfilter. Part 3 has no `swi`.
Called: 0x03, 0x05, 0x0B, 0x0C, 0x0E, 0x10, 0x13, 0x18. Never called: 0x00, 0x04, 0x06, 0x09, 0x0D,
0x0F, 0x11, 0x12, 0x14, 0x15 (the old table listed IntrWait and Halt as used by the OS — wrong for
the ARM9).

**Edited.** 11 §11.E intro + E.1, §11.H.

## OP-49 — ARM9 timers and DMA channels

**Answer.** Timers: OS tick = timer 0, OS alarms = timer 1 (SDK os_tick.c / os_alarm.c, prescaler 64);
the only timer-register literals in part 1 are 0x04000100/102/104/106 (OS code), none in part 3;
alarms are initialised only by the GUI wireless init (`wm_init` @ 0x023699D8). DMA: graphics default
channel variable at 0x023307CC = 3 (never changed; used by GX loads e.g. GX_LoadBG0Char @ 0x0232DA34
and by NNS G2D); WM for PictoChat `wm_init(2, …)`, MB for Download Play `MB_Init(…, 2)` → DMA 2;
Game Pak header tail copy DMA 0; DMA 1 unused; all four stopped before a program start.

**Edited.** 11 §11.A.3, §11.H.
