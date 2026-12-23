# Open points — category C results (chapter 09), 2026-10-07

Scope: OP-36, OP-38, OP-39, OP-40, OP-41 (category C) and OP-31 (category E, checked against the
OP-38 answer). Evidence is from the byte-exact WL/WM sources of `src/match/arm7gui` and
`src/match/arm7boot`, the Ghidra function lists `tools/progress/ghidra_funcs_arm7*.tsv` and the dumps
(`arm7gui.bin` @ 0x02300200, `FWA41808.BIN`). Chapter 09 was edited accordingly (§9.4.2 step 11,
§9.4.4, §9.9, §9.13.1, §9.13.2, §9.14).

## OP-36 — Calibration byte 0x162

**Answer.** Bytes 0x162–0x163 are covered by the CRC but are not part of the driver's calibration
table layout; no code of any part reads them.

**Evidence.**
- Driver table layout (from 0x2A): checksum, size, header fields, 105 baseband bytes, pad → RF union at
  0xCE (table offset 0xA4). The largest union member is the RF2958 table (36 init + 14×6 channel
  registers + 14 BB power + 14 RF power = 148 bytes), so the layout is 0x138 bytes and ends at 0x161.
  The minimum accepted size is 0xA4, the maximum 0x1D6 (`0x200 − 0x2A`).
- `FLASH_VerifyCheckSum` @ 0x0230D49C computes the CRC over `size` bytes starting **after** the
  checksum (0x2C); `FLASH_MakeImage` @ 0x0230D2F0 copies `size + 2` bytes from 0x2A. Reference image:
  CRC 0xA993, `size` = 0x138 → covered 0x2C..0x163, i.e. 2 bytes past the layout end. Content at
  0x162/0x163: `1C FF`.
- All calibration reads in Part 4 use the field-offset macro over this layout (MAC address, channels,
  operation flags, RF type/config/counts, MAC timing, baseband table, RF union members); the boot
  (Part 2) reads only the header (0..0x2B), the CRC area for its own check, 0x40..0x43, 0x64.. (baseband).
  ARM9 NVRAM requests only target the user settings. Nothing addresses 0x162.

**Status.** Resolved. Behaviour: preserve the bytes verbatim when building an image (CRC validity);
their factory meaning is not observable in the firmware.

**Text for other chapters.** `02_flash_image.md` §2.6 (WiFi block): add "The CRC range (`size` bytes
from 0x2C) may extend past the last field used by the driver: in the reference image `size` = 0x138
covers 0x162–0x163 (`1C FF`), which no firmware code reads; an image builder must copy them unchanged."

## OP-38 — MLME timeout units

**Answer.** Milliseconds.

**Evidence.** `SetupTimeOut(ms, fn)` @ 0x023053C8 cancels the WL alarm and arms `OS_SetAlarm` with
`ms × 33514 / 64` ticks (literal pool word at 0x02305404 = 0x000082EA = 33 514; Thumb `mul` then
`lsr #6`; 32-bit arithmetic of the SDK 2.0 tick macros). `SetupUsTimeOut` @ 0x02305370 uses
`us × 33514 / 64 / 1000`, `SetupPeriodicTimeOut` @ 0x02305480 the ms form. Callers in MLME: scan
(`TxPeriod`, i.e. `maxChannelTime` for passive scans), join/auth/assoc/reassoc `timeOut` (2000 from WM
→ 2 s), measure-channel `measureTime`. 1 tick = 64 / 33.51 MHz ≈ 1.91 µs; 1 ms ≈ 523.7 ticks.

**Status.** Resolved.

## OP-39 — Workaround bit 0x80 (MP NAV)

**Answer.** No effect in this firmware.

**Evidence.** The bit is `MAC_BUG_DISABLE_MP_NAV` in the WL operation-flag set. Every test of the
operation flags in both ARM7 parts was enumerated (bits 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40 have
users in RX/TX/MA/interrupt code); bit 0x80's only use in the driver — OR-ing "ignore NAV from key
response" (bit 5) into `MREG_NAV_ENABLE` at the end of `InitMac` — is commented out (annotated by the
authors as "not a bug"). `InitMac` @ 0x023056A4 (30 bytes, byte-identical) is only the table loop that
writes `NAV_ENABLE` = 0x3F03 (bit 5 clear).

**Status.** Resolved.

## OP-40 — Diagnostics vs WMStatus versions

**Answer.** The versions do not depend on the diagnostics. But a failed diagnostic has a much larger
effect than assumed: it disables the WL driver.

**Evidence.**
- `DEV_GetVerInfoReqCmd` @ 0x02308FD4: WL version = 8-byte driver constant, MAC version =
  `MREG_VERSION` (0x000), BBP version[0] = baseband register 0, BBP version[1] = `CalcBbpCRC()` (live
  CRC of the baseband registers, register 1 masked), RF version = RF type (calibration 0x40). WM
  copies them into `WMStatus` in the common idle (`WMSPi_CommonWlIdle` @ 0x023046F4).
- Diagnostic result bits are set by `DiagMacRegister` @ 0x02306CB4 (0x01), `DiagMacMemory`
  @ 0x02306C3C (0x02), `DiagMacDma` @ 0x02306BE8 (0x04), `DiagBaseBand` @ 0x02306A14 (0x08),
  `InitializeAlarm` (0x40), the CRC check in `WL_InitDriver` @ 0x023049A4 (0x80, followed by skipping
  the hardware set-up) and `TerminateWlTask` @ 0x02304DDC (0x8000). RF verify (0x100) / PLL lock
  (0x200) exist only in debug builds. The result is cleared only with the work area at init.
- `RequestCmdTask` @ 0x037FB758 (Part 2, byte-exact; `SDK_NOCHK_ERR_WL` is not defined in the
  firmware build) refuses every command while the result is non-zero: confirm length 1, result 6
  (`WL_CMDRES_REFUSE`), no execution.
- Hence, with any diagnostic failure or a bad calibration CRC, the first WL command of the WM common
  idle (device reboot 0x0304) is refused, Initialize/PowerOn return errcode 1 (failed) with
  `wlCmdID` 0x0304 / `wlResult` 6, and the version read is never reached.
- Correction to chapter 09: §9.13.1 stated that with a bad CRC "every WM state change fails with
  flash error"; the actual result is "refused" (6), and the fatal flash-error indication (WL result
  0x0E) is not raised in that case. The per-command CRC re-check (result 0x0E) can only trigger if the
  RAM image changes after a successful init.

**Status.** Resolved.

**Text for other chapters.** `05_pxi_shared_memory.md` (WM callbacks / `WMStatus`), if it describes
the version fields: "MAC version = MAC register 0x000, BBP version = {baseband register 0, CRC of the
baseband registers}, RF version = calibration byte 0x40, WL version = 8-byte driver constant; filled by
WM Initialize/PowerOn. If the WL driver failed a self-test or the calibration CRC at start-up, every WL
command is refused (WL result 6) and Initialize/PowerOn fail (errcode 1, WL command 0x0304)."
`emulator_tests.md`: an emulator test may corrupt the calibration CRC and expect WM Initialize to fail
with `wlResult` 6, not a fatal flash-error indication.

## OP-41 — `CheckPllLock` without caller

**Answer.** Dead code, not present in the firmware.

**Evidence.** All call sites in the WL sources are inside `#if (DEBUG)` (`DiagRF`, MLME scan) or in
commented-out blocks (TBTT interrupt, MLME measure channel). Neither `CheckPllLock` nor `RF_Read`
(its other users: debug code and the WM test-mode handler, which the firmware's API table replaces
by an empty function) appears in the Ghidra function lists of Part 2 or Part 4 (both 100 % covered).
Functions of `WlNic.c` are laid out in reverse source order (`InitMac` 0x023056A4, `WConfigDevice`
0x023056CC, `CalcBbpCRC` 0x0230572C, `RF_Write` 0x0230576C); the 20 bytes between `WConfigDevice` and
`CalcBbpCRC` (0x02305718) are a literal pool (0x0380FFF4, 0x05CC) and a Thumb→ARM veneer to
0x037FF31C — no room for `CheckPllLock`. The linker dead-stripped it.

**Status.** Resolved (close as dead code; not to be implemented).

## OP-31 (category E) — Real time of the Download Play lifetime/lock units

**What the code settles (given OP-38).** One unit = one completion of a one-channel **passive** WM
scan. In WL (`MLME_ScanTask` @ 0x0230810C, `MLME_ScanTimeOut` @ 0x023080CC): set channel, `WStart`,
arm one `maxChannelTime` ms timeout; a scan with room for one descriptor ends **as soon as one
beacon/probe response of any BSS on that channel is stored** (timeout cancelled, state FIN), otherwise
after the single timeout; then `WStop` and the confirm. So:
- "parent not found" completion: `maxChannelTime` = **10 ms** (normal) or **220 ms** (locked) plus
  overhead;
- "parent found" completion: earlier — at the first received beacon of any BSS on the channel (the
  BSSID filter is all-FF and no SSID is given, so foreign access points also end the window).
The 22 units per locked scan (220 ms) confirm the design intent of 10 ms per unit: lifetime 6001 ≈
60 s, lock 801 ≈ 8 s **as upper bounds** in a quiet environment.

**What code cannot settle.** The per-scan overhead (WM request handling, `WStart`/`WStop`, PXI
callback to the ARM9, the ARM9 MB callback issuing the next StartScan) and the found-early rate in a
given radio environment. These need a measurement.

**Proposed status.** Keep category E, narrowed: "nominal unit = 10 ms (≤ maxChannelTime + overhead,
shorter when a beacon is received on the scanned channel); measure only the per-scan overhead in
melonDS / on hardware". Priority can be lowered (the nominal value is now established).

**Text for other chapters.** `08_download_play.md` §8.4.7 / §8.12 point 2: replace "(the real time
depends on the scan callback rate, *(inferred)*)" with "a unit is one scan completion: at most
`maxChannelTime` (10 ms, or 220 ms = 22 units while locked) plus the WM/ARM9 round trip, and shorter
when any beacon is received on the scanned channel (the one-descriptor scan ends at the first BSS,
ch. 09 §9.9); so 6001 units ≤ about 60 s and 801 units ≤ about 8 s in a quiet environment." Open point
2 becomes: "per-scan overhead not measured (OP-31, E)".

## Summary

| OP | Status | Answer |
|---|---|---|
| OP-36 | resolved | 0x162–0x163 are CRC-covered padding past the driver's table layout (ends 0x161); read by nothing; keep verbatim |
| OP-38 | resolved | milliseconds: `ms × 33514 / 64` OS ticks (SetupTimeOut @ 0x023053C8) |
| OP-39 | resolved | bit 0x80 has no effect (its only use is compiled out of `InitMac`) |
| OP-40 | resolved | versions independent of diagnostics; any diagnostic/CRC failure makes WL refuse all commands (result 6), so versions are never read; ch. 09 "flash error" claim corrected |
| OP-41 | resolved | dead code, linker-stripped (absent from Parts 2 and 4) |
| OP-31 | narrowed, stays E | nominal unit = 10 ms upper bound (220 ms = 22 units locked), shorter when a beacon is heard; only the round-trip overhead remains to measure |
