# Discrepancies of the older clean-room code

Sections taken out of the published specification (Kameware `kameware/docs/spec/`): they compare the older
`src/arm7/` and `src/legacy/arm9/source/` files with the firmware.

## From 03_arm7_boot.md

Discrepancies found in the older clean-room code `src/arm7/`:

| File / function | Problem | Firmware behaviour |
|---|---|---|
| `boot/boot.c` `boot_Arm7Finalize` | ends with `OS_SetIrqMask(0xFFFFFFFF)`, which **enables every interrupt** (writes IE) | writes IF = 0xFFFFFFFF (acknowledge); IE was already 0 |
| `boot/boot.c` `boot_ComputeSyncSeed` | XORs its own arguments | SWI 0x1D result registers r0/r1/r3 unmasked with the 'I2' key (§3.15.1); rename `boot_GetBiosProcs` |
| `boot/boot.c` `boot_SyncJumpThread` | waits for "ack = 200" on a memory word | waits for VCOUNT = 200; it is the GBA-mode routine (§3.18) |
| `boot/boot.c` `boot_LoadArm9Parts` | part 4 address from "header +0xC" | from the worker command block's size field (stored length of part 3) |
| `boot/boot.c` `arm7_main` | `OSi_StartTickPeriodicAlarm` | is `PAD_InitXYButton` (4 ms X/Y alarm); `*g_mainFlagsA |= 8` = DISPSTAT VBlank IRQ; state names RESET/SLEEP are START_GUI (8) / AGB_MODE (9); `Arm9SharedNotify_023002ec` = part 4 `gui_Startup` |
| `boot/boot.c` `boot_SystemCmd66_*` | "backlight/LED state" | `PM_SetLEDPattern` / `PM_SelfBlinkProc` (§3.7.4) |
| `boot/pm.c` `Pm_SetBackLight` + `PM_CTL_BACKLIGHT_*` (0x10/0x20/0x30) | treated as backlight levels | LED state (bits 4/5, §3.7.3); backlights are bits 2/3 |
| `boot/pm.c` `Pm_DoUtility` 1–3 | backlight levels | LED patterns ON / BLINK_HIGH / BLINK_LOW |
| `include/fw_pm.h` `PM_CTL_SOUND_MUTE` 0x40 | "mute" | bit 6 = power off |
| `include/fw_pm.h` `PM_WAKE_*` | 0x04 card, 0x08 "IF2", no lid | 0x04 = **lid open** (IE bit 22), 0x08 card, 0x10 cartridge — the current code **cannot wake on lid open** |
| `boot/pm.c` `Pm_GoSleepMode` | sends PM command 0x62 | sends a word with data field 0 (`05` §5.5); restores IE by OR |
| `boot/nvram.c` `Nvram_CommandThread` | uses the mode field as the flash address, reads the length to a scratch buffer | separate mode/offset fields; length read into the size field itself (§3.12) |
| `boot/spi.c` `Spi_PollDeviceStatusBusy` | consistent with the firmware (WEL) | see pitfall 7 |
| `boot/boot.c` `OS_SetArenaHi/Lo(8, …)` | arena id 8 "to be confirmed" | the `WRAM_SUBPRIV` arena of the SDK 2.x enum; the value must match what part 4 (`gui_Startup`) uses |

(The shared WRAM addresses of chapter 05 §12.1 and §12.3 were corrected to 0x037F8000 on 2026-10-04.)

## From 05_pxi_shared_memory.md

### 13. Notes for `src/arm7/rt`

Comparison of the clean-room runtime (`src/arm7/rt/pxi.c`, `os_lock.c`) and of
`src/arm7/boot/boot.c` with the behaviour above:

1. **Callback-ready mask not published (blocking).** `PXI_SetFifoRecvCallback` keeps the mask in a
   private variable. The ARM9 polls 0x027FFF8C (§2.6) in its OS init (PM), TP, RTC, sound and WM
   inits: the mask must be stored there (and cleared to 0 by the FIFO init).
2. **Send error check.** `PXI_SendWordByFifo` tests "send full" twice and acknowledges the error bit
   on "full". The firmware tests the **error bit (0x4000)** first (acknowledge, fail), then "full"
   with interrupts off. A pending FIFO error is never cleared by the current code except by chance.
3. **Return convention.** The runtime returns TRUE on success; the firmware returns 0 / -1 / -2 and
   its callers loop on "< 0". Ported callers must invert their test.
4. **Receive handler.** The firmware checks and acknowledges the error bit before each read; the
   runtime does not. The runtime also calls `OS_SetIrqCheckFlag(FIFO_RECV)` at the end; the
   firmware handler does not *(check that the runtime's IRQ dispatcher does not rely on it
   elsewhere)*.
5. **Handshake wait.** The ARM7 count-down waits ~1000 CPU cycles per step (`OS_SpinWait(1000)`);
   the runtime uses `boot_WaitByLoopScaled(64)` — verify the duration is comparable (too short is
   harmless only if the ARM9 still mirrors in time).
6. **Lock IDs.** `OSi_AllocFromBitmap64` allocates from 0x40 with a private bitmap. ARM7 IDs are
   **0x80..0xBF** from the shared bitmap at **0x027FFFB8** (initialised by the init-lock protocol).
   The firmware itself uses fixed IDs 0xAE and 0xAC plus one allocated ID for the NVRAM device.
7. **Lock retry wait.** `OS_LockByWord` pumps `boot_SpinWaitDispatch` between tries; the firmware
   waits 0x1000 loop iterations (SVC wait-by-loop). Confirm what `boot_SpinWaitDispatch` does.
8. **Misnamed functions in `boot.c`.** `boot_IpcRegisterHandlerExit/Enter(0xAC)` are the ARM7
   **card-bus unlock/lock** with ID 0xAC (§11.2); `boot_InitMsgQueueOnce` is the ARM7 half of the
   **init-lock handshake** (§11.1); `arm7_init_subsystems` is the OS init (FIFO init, init lock, IRQ
   table, tick, alarms, threads, cartridge common init); `boot_IpcEarlyInit_0380f618` is the
   tag-1 hand-over registration (§4.2). Renaming them after this chapter avoids re-implementing
   them as something else.
9. **FIFO shut-down value.** At hand-over the FIFO control must be written 0x4008 (send clear + error
   acknowledge, FIFOs and IRQs disabled), not merely "flushed".
10. Services the runtime does **not** need: MIC (tag 9), OS reset (tag 12), CTRDG (tag 13), FS, CARD.
    A word arriving on those tags must be echoed with err = 1 (generic handler behaviour, §2.5).

## From 06_gui_screens.md

### 6.14.3 Discrepancies with the older reimplementation (`src/legacy/arm9/source`)

The older clean-room code (written against the old base 0x02000000 and early names) differs from
the firmware on many points:

| File | Old assumption | Firmware behaviour |
|---|---|---|
| gui_main.c | screen 14 first "on DS Lite" (system-info test), screen 1 "on original DS" | screen 14 when `needsSetup`, screen 1 otherwise. No console-type test |
| gui_main.c | callback table with only screen 1 filled | 14 screens (1, 2, 4..15), common hooks, pre-dispatch bar/window |
| screen_settings.c | screen 2 = "settings list" hub | screen 2 = GBA screen choice; the hub is screen 1 (menu with 4 groups) |
| screen_gba.c | GBA screen = screen 13 | GBA screen = 2; 13 = start-up mode (auto start) |
| screen_clock.c | screen 11 = clock/time; offset = new − RTC | 11 = date, 10 = time; the RTC is **written** and the offset **accumulates** (§6.8.4) |
| screen_alarm.c | toggles an "alarm enable" field (+0x56); screen 10 = alarm ringing | +0x56 is never modified by the GUI; on/off and ringing are the boot's alarm sub-mode inside screen 9; screen 10 = time |
| screen_splash.c | 14 = health & safety splash, 15 = power off | 14 = setup start dispatcher, 15 = setup introduction message; health & safety belongs to the boot |
| screen_dslite.c | per-frame DS Lite brightness management | that unit is the **setup guide** on the main screen. Brightness is not handled by the GUI |
| keyboard.c / screen_nickname.c | pages lower case / upper case / digits / symbols / kana | pages Latin (with shift and caps lock), Kana (hiragana/katakana), Accented, Symbols, Pictograms; tab order depends on the language |
| screen_language.c | vertical list | 2×3 grid with a fixed button order (§6.6.1) |
| screen_birthday.c | validates against the month (Feb 29) | same (correct); also field order per language and LEFT/RIGHT keys |
| heap.c | own block allocator with guard words | NITRO expanded heap 0x02004000..0x0217FFFF, created by PictoChat only |
| event_queue.c | generic GUI event queue | Download Play only; the settings screens poll their state directly |
| palette_anim.c, anim.c | GUI-wide palette/tween systems | not found in the settings screens. The fades are blend-register fades, and the colour preview is a palette reload in VBlank |

## From 09_wifi.md

### 9.13.3 Discrepancies of the older clean-room files `src/arm7/boot/wifi_*.c`

Checked against the byte-exact driver. Systemic problems: most functions carry the names of the stale
`src/arm7/boot/arm7boot.sym.txt` (shifted by one entry against Ghidra/`docs/progress.md`); calls named
`thunk_arm9_*` / `arm9_ipc_*` are veneers to **Part 4 ARM7 code**, not ARM9 calls; every register and
constant is an undefined `extern DAT_*`, so no value is actually encoded.

| File / function | Actual firmware role and the discrepancy |
|---|---|
| `wifi_nic.c` `Wl_ShutdownRf` (0x037FB2DC) | is the power-down half of `WShutdown` (RF type 2 hibernate word 0x00C008, BB 0x1E |= 0x3F, SCF_DIRECT 0x800D, SHUTDOWN 1) |
| `wifi_nic.c` `Wl_WakeUpRf` (0x037FB324) | is the start of `WWakeUp` (SHUTDOWN 0, ≈10 ms, SCF_DIRECT 0) |
| `wifi_nic.c` `wifi_load_calibration` | order correct; registers anonymous (`g_wlCalFlag`/`g_wlCalReg` = POWCNT2 bit 1 and 0x04000206 = 0x0030) |
| `wifi_nic.c` wait loops, BBP/RF access, `InitBaseBand`, CRC check, RF config | behaviour correct (boot variants: 0x2000 polls, wait before and after) |
| `wifi_mac.c` `WStart` | `RND_init` second argument must be a third read of `MREG_MSEQ16` (the file passes the register address); power-save branch must call `WSetPowerState(2)` (file passes 0); the call labelled `WSetDefaultParameters` is `WStop`; mode 0 is TEST; per-mode IMR/BUF_SELECT/DS_MASK values (§9.7.2) are hidden behind DATs |
| `wifi_mac.c` `WSetDefaultParameters` (0x037FBDA0) | is `WStop` (§9.7.2); the real default-parameter routine is in Part 4 |
| `wifi_mac.c` `WSetPowerState` (0x037FBE78) | is `WSetStaState` (station states 0/0x10/0x20/0x40, §9.4.5); its "wake-up delay 0x40" is the `WIntervalTimer` callback; the real `WSetPowerState` (writes `MREG_SET_POWER`) is a Part 4 veneer target |
| `wifi_mac.c` `WlIntr` | dispatch order right, bit names wrong (see §9.8) |
| `wifi_mac.c` handlers | `Wl_HandleBeaconInterrupt` = `WlIntrPreTbtt`; "WlIntrPreTbtt" (0x037FC34C) = `WlIntrCntOvf` (update counters, CNTOVF_ISR 0xFFFF, ISR 0x30); "WlIntrRfWakeup" (0x037FCA5C) = `WlIntrStartTx`; `Wl_HandleBeaconMatchInterrupt` (0x037FCADC) = `WlIntrStartRx` — it must reload the saved key-out value **from `MREG_KEYOUT_ADRS` (0x098)**, the file stores a constant |
| `wifi_mac.c` `Wl_ConfigMacPhyByMode` / `Wl_ConfigTimingByMode` | are `InitTxCtrl` / `InitRxCtrl` (TX queues + markers; RX ring) — behaviour right, names wrong |
| `wifi_rxtx.c` names | shifted: "WlIntrTxEnd" = `WlIntrTxErr` (the register written 0 then 0x8000 is `MREG_WEP_CONFIG` 0x032, not TXQ_CLOSE); "WlIntrMpEnd" = `WlIntrRxCntup`; "WlIntrRxEnd" = `WlIntrTxEnd`; "WlIntrRxEndTask" = the `WlIntrRxEnd` interrupt handler; `Wl_SendMpReply` = `WlIntrMpEnd(flag)`; `Wl_FlushTxQueues` = `SetParentTbttTxq`; `Wl_PollAndSendMpReply` = `MacBugTxMp`; `Wl_RxCheckPending` = `CheckKeyTxEnd`; `Wl_RxNotifyArm9` = `WlIntrTxBeaconTask` |
| `wifi_rxtx.c` `WlIntrRxCntup` | ring recovery (DIFF_CURR flag, counter bits 0x60 and `RXBUF_CUR` outside the ring) must write `RXBUF_WCUR` ← `RXBUF_BNR` and `MDP_CONFIG` = 0x8001 then check the TX buffers; the file's "MP timing" code is a decompiler artefact |
| `wifi_rxtx.c` `WlIntrTxEnd` | after an MP reset the firmware calls the MP-end handler with argument 2; the file calls the reply routine with 0 (skips the work-around). Test-mode check is station state 0x12, not the mode |
| `wifi_rxtx.c` `WlIntrRxEnd` | must read TSF0,TSF1,TSF0,TSF1 and keep the consistent pair (§9.5.3); the file drops it |
| `fw_wifi.h` | `WlIntrMpEnd` takes a u32 (0 from the work-around timer, 1 from the IRQ, 2 from TX end) |
| `wifi_task.c` heap buffers | `AddHeapBuf` (0x037FB6F0, checks buffer ID **0xBF1D** and flag) and `NewHeapBuf` (0x037FB500, unchecked, stamps ID 0xBF1D) are swapped; `ExecuteMessage` must use the unchecked insert, otherwise WM request buffers (no ID) are rejected and no command ever runs; the file also stamps the IRQ mask instead of 0xBF1D |
| `wifi_task.c` task manager | bodies correct; header comment offsets wrong (EnQ[4] +0, DeQ[4] +8, NextPri +0x10, TaskPri +0x12, CurrTaskID +0x14, table +0x90, 8 bytes per entry) |
| `wifi_task.c` `SendMessageToWmDirect` | is exactly the driver logic (the "differs" note is wrong): if the pending to-WM list is non-empty append and post task 19, else try a non-blocking send, keep the buffer on failure |
| missing | `WlIntrTxEndTask`, `WlIntrRxEndTask` (the real task), `WlIntrMpEndTask`, `TakeoutRxFrame`, and everything of Part 4 |

The stale `arm7boot.sym.txt` should be regenerated from Ghidra before reusing these files.
