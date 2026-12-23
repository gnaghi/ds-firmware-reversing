# ARM7 relink (Part 2 + Part 4) — findings and status

Goal: rebuild the ARM7 program of the firmware (Part 2 image incl. its 3 autoloads, and Part 4) with
the original linker `mwldarm` from `src/match` alone, byte for byte. Tools: `tools/match/relink.py`
(objects, generated LCF, two-pass link, comparison), `tools/match/relink_diff.py` (layout drift),
`tools/match/link_map.py` (function → unit attribution, `docs/method/link/arm7_map.txt`),
`tools/match/link_audit.py`, `tools/match/cross_check.py`, `tools/match/fwsyms.py`,
`tools/match/rawfunc.py`. Output in `build/relink/arm7/`.

## How the original was linked (established 2026-10-10)

- **One link, two segments**, like the Marionea stand-alone driver (`Marionea-2.81.00/ARM7/ARM7.lsf`:
  a `Static` in WRAM and an `Overlay` in main memory): Part 2 = static at 0x037FA800, Part 4 =
  overlay at 0x02300200, plus 3 autoloads (WRAM 0x037F8000, 0x0380F600, 0x0380F6F8) and the autoload
  table at the end of the Part 2 image, exactly as the SDK 2.0 template
  `ARM7-TS.lcf.template` (static `.text`, `.rodata`, ..., data, bss over the autoload images).
- **Placement per function**: one source file can have functions in both segments (WL hot paths —
  TaskMan, BufMan, WlCmdIf, WlNic, WlIntr, WlIntrTask, TxCtrl, RxCtrl — in Part 2, the rest in Part
  4; `boot_reset` over two autoloads). The CodeWarrior LCF directive `OBJECT(function, file.o)` does
  exactly that (checked with mwldarm 1.2: the function goes to the segment, the rest of the object
  where its `(.text)` is listed, the veneer is added).
- Each WL file was compiled **once**: the 9 files present in both trees are identical and the
  `arm7gui` copy reproduces the functions of both segments (`cross_check.py`), so the `arm7boot`
  copies are left out of the link (`src/match/link/arm7_exclude.txt`). Duplicated definitions: 0.
- `InitBaseBand` and `calc_NextCRC` exist twice in the firmware: the Part 2 copies are private
  (`static`) copies inside the boot calibration source, calling its own accessors and with their
  own CRC table; now in `src/match/arm7boot/user/boot_wlcal.c` (byte-exact).
- Library code with neither source nor object: CodeWarrior runtime (`_ll_*`, `_s32_div_f`, FP
  status), the firmware's `snd_bank.o`, `PXI_Init` stub → `asm` functions holding the original bytes
  (`rawfunc.py`; `*_raw.c`), `_ll_mul`/`_ull_mul` (one body, two names) in `ll_mul.s` (mwasmarm).
  Objects copied from the SDK 3.2 libraries when byte-identical: `subpsyscall__subpsvc_mw.o`
  (the 25 `SVC_*`); `librtc_sp` `gpio.o` is identical too but replaced by `rtc_gpio_raw.c`.
- Symbols no object defines yet are read from the firmware through the relocations of their users
  (`fwsyms.py`) and defined in the LCF as PROVISIONAL: SDK stack sizes, arena bounds, `_ctors`, and
  the boot variables only declared `extern` (`bootRequestedState` 0x03805398, `fwHeader`,
  `nvramThread`...: the static BSS starts over the autoload images, as in the SDK template).

## Reconstruction errors found by the relink (check.py cannot see them: it masks call targets)

- Ghidra names: `OS_GetTickLo` → `OS_IsTickAvailable` (same code), `OSi_RescheduleThread` →
  `OS_RescheduleThread`, duplicate `SndAlarmCallback` @ 0x037FF9D0 → `SND_SendWakeupMessage`,
  `SND_StartSeq` @ 0x037FFA9C → `SND_Init`; missing in Ghidra: `OSi_AlarmHandler` 0x037FE99C,
  `GetHeapBufNextAdrs` 0x037FB754; the "veneer" at 0x03801E50 is the library's `PXI_Init` stub.
- Sources: `OS_ExitThread` & co. call the 2.0 `OS_RescheduleThread` body (3.x wrapper removed,
  `os_thread.c`); `NitroSpMain` waits with `OS_WaitInterrupt` (not `OS_WaitIrq`); the real
  `SndAlarmCallback` (0x037FF9A0) posts `SND_MESSAGE_PERIODIC` and calls the `OS_PutString` pointer
  (the SND library was not built FINALROM) — it had been "validated" against its identical-looking
  neighbour; `SND_Init` has no `initialized` guard. All now byte-exact.
- Lesson: a name present twice in a Ghidra export hides a function that check.py never compares;
  remaining duplicates are only legitimate statics (`WmspError` x15, ARM9 `AllocFromHead/Tail`).

## mwldarm pitfalls

- An LCF alias of a function (`X = Y;`) or a call to an absolute symbol → internal error
  (ELF_ARM.c line 330). `OBJECT()` on a static name used by several objects (`WmspError`) → crash;
  such objects are placed whole with `obj (.text)`.
- `OBJECT()` silently ignores `asm` functions (boot_reset `boot_CpuCopy32`, `boot_ClearForProgram`
  ...): to handle (place those objects whole, or by section).
- The map (.xMAP) does not list veneers.

## Status (first images produced)

The link completes (static image 53.5 KB, GUI 51.9 KB) but the layout drifts early:

1. **Veneers (blocking for byte identity).** The firmware has one linker veneer **per call site**
   (`InitializeAllocateSystem`: 9 calls, 9 veneers, `OS_GetArenaHi`/`Lo` twice each), placed right
   after the calling function. Every available mwldarm (1.2 base..sp4, 2.0 base..sp2p4, DSi 1.1..1.6)
   shares one veneer per target (often placed after another caller). The original linker (a 2004
   CodeWarrior for NITRO) is not available. Options: (a) reproduce the veneers as explicit stubs at
   their firmware addresses (raw functions placed with OBJECT) and retarget each call relocation of
   the objects to its stub (an object post-processing step of the relink, sources untouched);
   (b) accept a functionally equivalent but not byte-identical layout; (c) find the original linker.
   **Decision 2026-10-10: option (a)** (to implement; the phase-2 work comes first).
2. `wmsp_system` placed whole lands in the WRAM autoload: the whole-object `(.text)` must go to the
   run in the static/overlay segment (its WRAM functions are in `.wram`).
3. `asm` functions not placed by `OBJECT()` (point above).
4. Data: `.rodata`/`.data`/`.bss` order and the PROVISIONAL symbols (real definitions for the boot
   variables, LCF expressions for the SDK constants).
