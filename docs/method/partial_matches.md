# Partial matches (functions reconstructed but not yet byte-exact)

Kept short on purpose: one entry per function, what differs, what was tried. Remove the entry
when the function becomes byte-exact (status MATCH in `docs/progress.md`). Ghidra plate marker:
`[partial]`.

| Part | Function | Address | Unit | Difference | Tried |
|---|---|---|---|---|---|
| arm7gui | `ClearPeriodicTimeOut` | 0x037FD158 | `src/match/arm7gui/sdk/libwl_sp/WlNic.c` | 2 pool bytes: offset of `wlMan->PeriodicAlarm` is 0x608 in the firmware, 0x5DC with the SDK 2.x headers (`nitro/version.h`, 2026-09-20). The WlMan fields before it (TX/RX/CAM managers with OSThread/OSMessageQueue members) are 44 bytes larger in the firmware WL version. Was exact by accident with the 3.x headers. | Part of the WL version adaptation (libwl_sp); not tried yet. |


> **ARM7 GUI addresses (2026-10-02).** Part 4 runs in main memory at **0x02300200** (one ARM7 link with
> Part 2, see `docs/method/session_handoff.md`); the `arm7gui.bin` Ghidra program and every tool now use that
> base. ARM7 GUI addresses written before that date in this file use the old base 0x037F8000: subtract
> **0x014F7E00** (0x037Fxxxx/0x0380xxxx -> 0x0230xxxx).

## SDK units that differ from the firmware (older SDK version), ARM7 boot — 2026-09-19 pass

`tools/match/collect_sdk_matches.py --part arm7boot`: 174 functions of the copied SDK units recompile
byte-exact, 61 differ. The differences point to an SDK **older than 3.0** for these libraries
(2026-09-20 update: the thread system, `OS_InitIrqTable` and `SPI_Init` are fixed by the private
`nitro/version.h` with `SDK_VERSION_MAJOR 2`, see below; 209 OK / 44 DIFF now):

| Unit | Functions that differ | Clue |
|---|---|---|
| `libos_sp/os_thread.c` | fixed 2026-09-20 (11/11 exact): `SDK_VERSION_MAJOR < 3` selects the pre-3.0 thread system in the 3.x sources (`#ifndef SDK_THREAD_INFINITY`); 4 small adaptations in the unit note | |
| `libos_sp/os_arena.c` | fixed 2026-09-23 with the 2.0 RC3 source (8/8 by address): the "hi[] then lo[]" layout was an artefact of **swapped Ghidra names** (OS_SetArenaLo/Hi at 0x037FE4B0/4BC and OS_GetArenaLo/Hi at 0x037FE550/55C are inverted; 0x037FE504 is OS_GetInitArenaHi, the Lo is at 0x037FE4C8); `OS_InitArenaHiAndLo` is out of line at 0x037FE594 | renames pending in Ghidra |
| `libos_sp/os_alarm.c` | fixed 2026-09-23: the firmware clears the high word of `period` too (single store, cast in the unit) | |
| `libos_sp/os_context.c` | OS_InitContext | 40 bytes |
| `libsnd_sp/snd_seq.c`, `snd_exchannel.c`, `snd_command.c`, `snd_alarm.c` | 30 (2026-09-23; `snd_channel.c` 9/9 fixed by dropping the master-pan feature) | **compiler, not source**: the firmware's ARM7 sound library was built with an older CodeWarrior than any of the 24 `mwccarm` versions available (read-modify-write of a struct field goes through a materialised address: `adds r1,r4,#1; ldrb; add; strb [r1]`; none of 1.2/base..dsi with -O1..-O4, space/speed, volatile or pointer forms reproduces it). Consistent with the NitroSDK 1.0 prebuilt `libsnd_sp` (compiler v1.0a1) matching 9 functions. Byte-exact recompilation is out of reach; `snd_exchannel.c` is nevertheless adapted to the 2.0 RC3 headers (directive `nioufw-include`, `#if SDK_VERSION_MAJOR >= 3` guards) which halves the diffs. |
| `libtp_sp/tp_sp.c` | TP_ExecuteProcess, TP_AnalyzeCommand, TP_Init | older touch-panel code |
| `libspi_sp/spi_sp.c` | fixed 2026-09-20 (`SDK_THREAD_INFINITY` branch in `spi_sp.h`) | |
| `libnvram_sp/nvram_sp.c` | NVRAM_AnalyzeCommand (1 pool byte) | constant |
| `libmi_sp/mi_dma.c`, `mi_memory.c` | MI_DmaFill16, MIi_CpuCopy32, MI_CpuFill8 | |

No NitroSDK 2.x source is available (`sdk/NitroSDK-3_1` only holds the NitroWireless add-in); these
units will need targeted adaptations of the 3.0 sources, guided by the firmware bytes.

## SDK units per part after the global pass (2026-09-20)

`tools/match/collect_sdk_matches.py` per part (copied units compiled with the part's flags):

| Part | OK | DIFF | Meaning |
|---|---|---|---|
| ARM7 boot | 174 → **226** | 61 → **42** | 2.x headers +12, then 2.0 RC3 units (`mi_dma.c`, `os_context.c`, `os_message.c`, `os_mutex.c`, `os_timer.c`, `os_valarm.c`) +17; left: sound 33, tp 3, arena 2, alarm 1, CreateAlarm/GetTickLo/PXI_Init/MI_CpuFill8/MIi_CpuCopy32 |
| ARM7 WiFi/GUI | 80 → **216** | 71 → **17** | the WL driver is **Marionea 2.60/2.61** (2026-09-23: 24-version sweep of `NitroSDK-3_2/add-ins/NitroWireless`, `tools/match/sweep_wl_version.py`; 2.60 and 2.61 tie at 181/195 named functions, 2.78 gives 178). Sources and headers replaced by 2.60 in both ARM7 parts (`copy_sources.py` WL root). 17 left: CAM_ReleaseAID, CAM_Search (1 pool byte), ClearPeriodicTimeOut (2 pool bytes), CopyTxFrmToMacBuf (1 pool byte), MA_DataReqCmd, MA_MpReqCmd (1 pool byte), RxAssReqFrame, RxManCtrlTask, RxMpAckFrame (1 pool byte), RxProbeReqFrame, SetManCtrlFrame, TxqPri, WCheckSSID, WL_InitDriver + 3 wmsp; the pool-only ones point at build constants of a 2.6x point release |
| ARM9 boot | 136 → **190** | 23 → **20** | 2026-09-23: 2.x header, 2.0 RC3 units (`os_cache.c`, `os_spinLock.c`, `mic.c`, `pm.c`, `os_thread.c` 10/10 with the 2.0 RC3 headers through `nioufw-include`), `bl`→`blx` masking, private `nitro/snd/common/command.h` with the firmware `SNDCommandID` numbering (10 `snd_interface.c` wrappers), private `nitro/mi/memory.h` (1.0 `MI_CpuFill32`, `OS_InitLock`), private `nitro/spi/common/pm_common.h` (2.0 RC3, `PMIC_REG_NUMS` 4, `PM_Init`), `PXI_InitFifo` statement order (RC2 guard), `-DSDK_SMALL_BUILD` also on ARM9 (`OS_Init`), `os_arena.c` from 2.0 RC3 with the out-of-line `OS_InitArenaHiAndLo` (5/5; the helper is still unnamed in Ghidra, `sdk_pass.py` will find it). Left: `snd_command.c` 7 (2.2a source same result), `RtcMakeAlarmParam`/`RtcCommonCallback`, `PMi_SetLCDPower`/`PM_GetAmpGain`, `ENV_SetResourceSet`, `disableBankForX_`, `SND_AssignWaveArc`, `SND_GetChannelStatus`, `SND_GetPlayerStatus`, `SNDi_GetFinishedCommandTag`, `SNDi_IncAlarmId`, `SNDi_SetAlarmHandler`, `SND_Init` |
| ARM9 GUI | 32 | 5 | unchanged by the 2.x header; the 3 new DIFF are the WM functions named by the 2.x libraries (`wm_mp.c` of 2.x does not build with the 3.0 headers) |

**2026-09-20 — the version switch.** `nitro/os/common/thread.h` defines `SDK_THREAD_INFINITY` only when
`SDK_VERSION_MAJOR >= 3` (`<nitro/version.h>`). A private `src/match/<part>/sdk/include/nitro/version.h`
with `SDK_VERSION_MAJOR 2` therefore rebuilds the 3.x sources with the pre-3.0 thread system: 16-bit
`OSThreadQueue` bitmap, `OSThreadInfo.entry[16]`, `OSi_SearchFreeEntry`, no `link`/`queue`/`specific`
in `OSThread`. Every structure that embeds a thread queue shrinks accordingly (OSMessageQueue, WL work
structures), which is why one header fixed 66 functions in three parts. `MI_CpuFill32` also needed
the NitroSDK 1.0 form (volatile temporary) in a private `nitro/mi/memory.h` (ARM7 parts).

The ARM7 sound library is compiler-limited (see the table above). The remaining SDK code (WL, tp) still needs adaptation of the 2.0 RC3 / 2.2a / 3.x
sources to the firmware's 2.0 RC1/RC2 build, structure by structure; check the 2.0 RC3 sources first
(`sdk/NITRO SDK v2.0RC3/build/libraries`), then the SDK 1.0 headers (`sdk/NitroSDK-1_0-040416/include`).
Units adopted from 2.0 RC3 on 2026-09-20 (all with a `nioufw:` note): ARM9 boot `os_cache.c` (6/6, was
4/6), `os_spinLock.c` (9/9), `mic.c` (1/1, new), `pm.c` (15/17, was 14/17); ARM7 boot `mi_dma.c` (2/2,
`MI_DmaFill16` fixed), `os_context.c` (3/3, `OS_InitContext` fixed), `os_message.c`, `os_mutex.c`,
`os_timer.c` (new units, 6/6). Still different with every version: `OS_CreateThread` (adapted by hand),
`OS_CreateAlarm`, `os_arena.c`, `OS_DisableInterrupts`, `OS_GetTickLo`, `PXI_Init`, `MIi_CpuCopy32`,
`MI_CpuFill8`, ARM9 `pm.c` (`PMi_SetLCDPower`, `PM_GetAmpGain`).

## 2026-09-24 — ARM7 boot structures and headers

- `WL_MAN` of the firmware WL has **no `KeyAlarm`** (ARM7 boot `WStart` reads `WlOperation` at 0x638,
  ARM7 GUI `InitializeAlarm` creates two alarms): `NIOUFW_WL_NO_KEY_ALARM` in the private `wl/Param.h` of
  both ARM7 parts, uses guarded in `WlIntr.c`/`WlNic.c`. `ClearPeriodicTimeOut` (ARM7 GUI) still reads
  0x608, i.e. `Alarm` in this layout: open.
- `SPI_Wait` of the older SDK calls `SVC_WaitByLoop(1)` in its loop (private `spi_sp.h`, `SDK_VERSION_MAJOR < 3`):
  9 NVRAM instructions + `TPi_DetectTouch` exact.
- `MI_CpuFill16` also uses the NitroSDK 1.0 volatile temporary (private `nitro/mi/memory.h`, both ARM7 parts).
- crt0 (`src/match/arm7boot/sdk/crt0/crt0.c`): older form under `SDK_VERSION_MAJOR < 3` (no ROM header copy,
  BSS cleared in `do_autoload`, `NitroSpMain` returns to 0x0380F818).
- RTC `control.c` (ARM7 boot): the 2.0 library has no alarm clearing or day-of-week fix in `RtcInitialize`, no
  re-entry guard in `RTC_Init`, polls the alarm (no `RTC_ALARM_CATCH_BY_INTR`), and has no READ/WRITE DATE, TIME
  or PULSE commands (`WRITE_DATETIME` accepted in FINALROM): 7/7 exact.
- ARM7 boot, 2026-09-24 (all through `SDK_VERSION_MAJOR < 3` guards or WL switches):
  TP library before 2004/12 (retry + range, `SetStability(retry, range)`, two-sample `TPi_DetectPos`), PM
  (`PMi_GetRegister`/`PMi_SetRegister` without the TP-mode switch, volume control not yet swapped, older
  `PMi_DoSleep`), NVRAM buffer limit 0x02400000, older `PXI_InitFifo` order, `OS_Terminate` without the
  vibration stop, `OS_SpinWait` unsigned division. WL of the ARM7 boot is an intermediate version
  (`NIOUFW_WL_BOOT` in `include/wl/Param.h`): `InitRxCtrl` without the final register resets,
  `SetParentTbttTxq` without the broadcast queue, and TxCtrl.o/RxCtrl.o use the 2.47 TX_CTRL layout
  (`NIOUFW_WL_TXCTRL_247`, defined per unit) while WlIntr.o/WlNic.o match with the 2.60 layout.
- Still different in the ARM7 boot: `WlIntrTbtt` (its TimeOutFrm is at TX_CTRL+0xB0, i.e. the 2.47 layout,
  while the other WlIntr.c functions need the 2.60 layout), `WlIntrRxEnd`, `WlIntrRxEndTask`,
  `RequestCmdTask`, two firmware-specific WL functions (0x037FCADC beacon match, 0x037FCF98), the
  sound library (older compiler) and the CodeWarrior runtime helpers (no reference library available).
- Resolved 2026-10-01: `boot_Arm7Finalize` (the linker symbol is declared as a function, like the SDK LCF
  symbols, and cast to `u32`); `SPIi_SetEntry` and the ARM9 GUI `WMi_CheckStateEx` (the stub
  `stdarg.h` now follows the CodeWarrior MSL: `va_start` rounds the last parameter address down to 4
  and adds 4); `MI_SwapWord` (new `mi_swap.c` copy). Two wrong 2026-09-23 adaptations were undone:
  `OS_CreateAlarm` (0x037FEC34) is the plain SDK form and 0x037FEFFC is `OS_CreateVAlarm`;
  `OS_DisableInterrupts` (0x037FF104) masks IRQ only and 0x037FF130 is `OS_DisableInterrupts_IrqAndFiq`.
- **Firmware WL driver, resolved 2026-10-02.** The WL of both ARM7 parts predates every Marionea source
  (2.47+) and is close to 2.47. One consistent set of switches, `src/match/<part>/sdk/include/wl/nioufw_wl.h`
  (identical in both parts), plus the private `nitro/wm/ARM7/wm_sp.h` (no `SDK_CPU_COPY_WL`):
  2.47 `TX_CTRL` layout (0xB4 bytes) compensated by a 12-byte `CAM_MAN` (no `NotSetTIM`/`dmm`;
  `NotSetTIM` is a separate variable), so everything after `CamMan` keeps the 2.60 offsets; no KeyAlarm;
  small build (`SDK_SMALL_BUILD_WL`); no `NullKeyMode` command; DMA copies; 40-byte `ELEMENT_CHECKER`
  (no "other elements"); older code under `NIOUFW_WL_OLD` (2.47 bodies of `WlIntrRxEnd`,
  `CAM_ReleaseAID`, `MA_DataReqCmd`, `RxManCtrlTask`, `RxProbeReqFrame`, `RxAssReqFrame`; no DCF/RX
  last-address resets; one frame lifetime; `MyBitmap` poll test; `SetParentTbttTxq` without broadcast
  queue; `SetManCtrlFrame` calls `TxqPri`; `WCheckSSID` without prefix match; `WL_InitDriver` without
  stack fill). The per-file 2.47 layout stopgap of 2026-10-01 is gone. Every WL function of both parts
  is now exact; ARM7 GUI: `WMSP_SetEntry` still differs (older WM: `WMStatus` layout and an accessor
  call); `WmspError`/`BBP_Read` sweep DIFFs are name collisions with other static copies (already exact).

- **Firmware NitroSystem (ARM9 boot), 2026-10-02.** The NNS library linked in the ARM9 boot
  (fnd/snd/g2d block 0x02329234-0x0232AF6C) predates both NitroSystem sources in `sdk/` (2005-09-01
  and 2.2): the CVS logs date it **before 2005-01-17** (`output_effect.c` rev 1.2 not yet in: no
  post-effect callback) and before 2005-04-27 (`heap.c` rev 1.23). Units are the 2.2 sources with the
  old forms under `NIOUFW_NNS_OLD` (`include/nnsys/nioufw_nns.h`, private `include/nnsys` copy):
  - build flag `-DNNS_FINALROM` (added to the ARM9 parts in `check.py`): removes the debug fills
    (`NNSi_FndInitHeapHead`, expheap `RecycleRegion`, ...);
  - `include_nns/nitro/mi/memory.h` (directive `nioufw-include-local: ../include_nns` in every
    `libnns*` unit): the library was built against NitroSDK 2.x headers, `MI_CpuFill16/32` go
    through a volatile temporary;
  - `NNSSndPlayer` without `allocChBitFlag`/`volume`; no prepared-sequence start in
    `NNSi_SndPlayerMain`; `NNS_SndArcPlayerSetup` does not set the allocatable channels;
  - `NNSSndArc` without `file_open`; `CaptureParam` without `blockSize` (recomputed as
    `bufLen / interval` in `AlarmCallback`, cache invalidated before the thread/callback branch),
    signed `samples`/`alarmOffset`, effect output selector `SND_OUTPUT_CHANNEL1_3` for both sides,
    `NNSi_SndCaptureStop` without the `activeFlag` guard;
  - `NNS_SndHeapClear`/state free always call `EraseSync` (no `doCallback`);
  - output effect: `CallbackInfo {type, cbFunc, cbArg, buffer}`, `StartOutputEffect` clears the buffer
    and sets the decay itself, `EffectCallback` switches on the type, `SurroundProc` flushes the
    buffers. **`SurroundProc` @0x02329234 still differs**: pre-"Optimized SurroundProc" (rev 1.5)
    body, index-based loops without strength reduction, clamp `>= 0x8000`; flags/compilers tried
    (`-O2/-O3/-O4,s`, `-opt nostrength/noloop/nounroll`, 2004/b56) without success.
  - remaining DIFF lines of `expheap.c` (`AllocFromTail/Head`) and `stream.c` (`BeginSleep`) are
    static-name collisions with other units (already exact at their own address).

- **ARM9 boot NitroSDK libraries older than 3.0, 2026-10-02.** Unit-local switches (defined at the top
  of each unit, old form under `#ifdef`):
  - `NIOUFW_OS_THREAD_OLD` (`os_thread.c`): `OS_CreateThread` before rev 1.69 (2004-10-04), no
    `profiler`/`joinQueue` initialization;
  - `NIOUFW_RTC_OLD` (`external.c`): no parameter checks (`RtcCheckDate/Time` convert only and return
    nothing; `RtcMakeAlarmParam` and the `Set*Async` test nothing), `if/else` on the alarm channel,
    `RtcCommonCallback` handles only `GET_DATETIME` among the get sequences and copies the raw week;
  - `NIOUFW_PM_OLD` (`pm.c`): no `PM_LED_NONE` test, `PM_GetBattery` masks `PMIC_STAT_VDET`,
    `PM_GoSleepMode` without callbacks, backlight/GX save and multiboot test;
  - `NIOUFW_TP_OLD` (`tp.c`): no auto-sampling notification, `TP_SetCalibrateParam` without NULL/zero
    checks.
  The firmware sound library (ARM9) is the prebuilt NITRO SDK v2.0RC3 `lib/NitroSystem` libsnd
  (exact by object, no source of that version: recompilation is a final task); `SND_CommandInit`
  (0x0232E500) and a command-0x16 setter (0x0232E014) are not in that archive (slightly newer lib).
  Ghidra names fixed: 0x0232F128 `PM_GetAmpGain` -> `PM_GetBattery`, 0x0232F598 `MicWaitBusy` ->
  `RtcWaitBusy`, 0x0232D358 `CARD_CheckPulledOut` -> `FX_Inv`; 0x0232C40C was the tail of
  `OS_InitVAlarm` (function removed, body fixed).

- **ARM9 boot after the rebase to 0x02320000, 2026-10-02 (evening).** ARM9 boot 38.8 % -> 42.2 %:
  - crt0: `src/match/arm9boot/sdk/crt0/crt0.c` = NITRO SDK 2.0 RC3 ARM9 crt0 under `NIOUFW_CRT0_OLD`
    (5/5: `_start`, `do_autoload` + static BSS clear, `_start_AutoloadDoneCallback`, `init_cp15` with a
    4MB region 1 and no region 2, `NitroStartUp`); `_start_ModuleParams` has 5 entries (0x023301F4);
    NitroMain (ex `boot_main_sequence`) returns to 0x023FEE00;
  - CodeWarrior runtime: `__call_static_initializers` (same rebuilt `static_init.c` as the ARM7 boot),
    `_fp_init`, `__ieee_status`, `__fp_status`, `__rt_fp_status_addr`, `__rt_fp_env_addr`, `_ll_udiv`,
    `_ll_sdiv`, `_ll_mul`, `_s32_div_f` (520 bytes), `_u32_div_f`, `_u32_div_not_0_f`: byte-identical to
    the ARM7 boot copies (bl -> blx); MSL `memcmp` rebuilt in `mem_funcs.c`;
  - `libsyscall.a` `_svc_mw.o` (RC3 ARM9-TS, 18 SVC stubs) found whole at 0x0232C748;
  - `gx_vramcnt.c` replaced by the RC3 source (no VRAM lock): `disableBankForX_` and 6
    `GX_DisableBankFor*` exact (twins told apart by the `gGXState` field, gGXState = 0x02356E90);
  - RC3 `mi_wram.c` (`MI_SetWramBank`), `os_emulator.c` (`OS_GetConsoleType` = 0x82000001,
    `OS_IsRunOnEmulator`), `OS_ReadOwnerOfLockWord`; `OS_InitArenaEx` is empty in the firmware 4MB build
    (`#ifndef SDK_4M` around the RC3 body);
  - NNS (`NIOUFW_NNS_OLD`): `NNS_SndInit` without sleep callbacks and driver info, `ForceStopSeq` without
    the fade-out mute, `NNS_SndPlayerSetPlayableSeqCount` exists (unguarded), `NNS_FndDestroyFrmHeap`,
    `NNS_SndArcGetCurrent`, `EndSleep`, `InitHeapSection`, `NNS_SndHandleInit`, `NNS_SndPlayerStopSeq`.
  - Not library code: 0x02329434-0x02329522 is an older, different vibration (Rumble) cartridge code
    (`CTRDG_IsBitID(1)`, cartridge lock, writes `on & 1`), no source: treat as firmware code.
  - Still open in the library area: `SurroundProc` (0x02329234), the sound DIFFs (b56 compiler, no
    source), 0x02329200/0x02329230 (`count at +6`, 6-byte records from +8: NNS g2d/font accessor?),
    0x0232D164 (byte clear (ptr, size), called by firmware code: CodeWarrior `__clear`?).

- **ARM9 boot firmware code, first unit (2026-10-02).** `src/match/arm9boot/user/boot_screen.c`
  (DS Lite main menu screen, 0x0232027C-0x02321CB5): 25 exact, 3 partial. Build: mwccarm 1.2/base
  with the unit directives `nioufw-flags: -opt space` (new `check.py` directive) and `nioufw-include:
  NITRO SDK v2.0RC3/include`; private declarations in `user/fw_boot9.h` (one BSS work struct
  `FWBootWork` at 0x023307E0, size 0x136C). Partial:
  - **Solved 2026-10-04**: `menu_init` is byte-exact once `msg_set_language(fwBootWork.language)` gets its
    argument (the local extern declared it without parameter). Old note: `menu_init` (9 bytes): r0/r1 swapped on `w135C = w1360 = 31; w1358 = language`; no
    statement order, declaration order or accessor form fixes it;
  - `logo_anim_draw_scaled`: passes a 2-byte struct by value through `[sp-4]` without moving sp, which only
    mwccarm 2004/b56 and 2.0 do (1.2 always moves sp); under b56 the rest still differs and other
    functions of the unit break (b56 materialises `&p->field` for `p->field++`). Open question: a
    2004 compiler build between 1.2 and b56, or units built with different compilers;
  - `logo_anim_interpolate`: register allocation of the two key searches.

- **ARM9 boot firmware code, units 0x02323D10-0x023259D7 (2026-10-02, evening).** New units in
  `src/match/arm9boot/user/` (all mwccarm 1.2/base `-opt space` + RC3 headers unless noted):
  `boot_obj.c` (OAM managers, 26/27), `boot_input.c` (keys, touch panel, touch tracking, 24/24),
  `boot_draw.c` (canvas pixels / lines, sub screen buffer, 6/7), `boot_label.c` (labels: texts drawn
  into OBJ characters, 17/17), `boot_label_text.c` (**2004/b56**: 2-byte coordinate by value, 2/2),
  `boot_text.c` (fonts, message files INF1/DAT1, UTF-8 decoding, 6/6), `boot_popup.c` (message
  window with Yes / No, 15/15), `boot_bar.c` (button bar of the lower screen, 17/17), `boot_info.c`
  (start-up decisions, 3/4). 20 functions that Ghidra had not defined (called only through pointers
  or tail calls) were created (`tools/match/find_gaps.py` lists the gaps). Partial:
  - `label_draw` (38 bytes) and `obj_draw_cell_entry`/`logo_anim_draw_scaled` (see above, b56);
  - `canvas_put_pixel_clip` (pixel plot, 25 bytes): the firmware loads the old pixel word before building the
    new colour nibble; every expression form, operand order and b56 give the opposite order;
  - `boot_info_compute` (12 bytes): register choice of two block-local BOOL flags.
  Lessons: `sBar.button + i` and `&sBar.button[i]` do not compile alike (only the first folds the
  member offset into the literal); a call result passed as a later argument of a call whose first
  argument is also a call must go through a local to get the firmware order; `int` locals receiving a
  `u16` return value make mwcc re-truncate at the call (`(u16)index`).

- **ARM9 boot firmware code, units 0x023259F8-0x02327341 (2026-10-02, night).** `boot_mode.c` (sub-modes:
  alarm clock, fades, 19/19), `boot_string.c` (dates / time / nickname strings, nickname OBJ, 10/11),
  `boot_power.c` (lid sleep, RTC alarm interrupt, 9/9; the flags word is `volatile`), `boot_rumble_pattern.c` (Rumble Pak vibration
  blink patterns, `volatile` state, 6/6), `boot_rtc.c` (cached date / time, Zeller, 6/6), `boot_gx.c`
  (firmware copies of `GX_SetBankForBG/OBJ/SubBG/SubOBJ` reduced to banks A-D, using the SDK
  `gxstate.h` through a second `nioufw-include`, 4/4), `boot_system.c` (**`-opt speed`**, like the SDK
  libraries: CRC checks, Game Pak module info, logo check, banner, settings repair, 16/17).
  `rtc_init` and `touchscreen_init` were wrong legacy names (renamed `font_init_all`, `power_init`);
  the SDK twins at 0x0232FAA8 / 0x0232FBF8 are `RTC_SetAlarmParam` / `RTCi_SetRegAdjust` (MANIFEST), which
  made 8 more `external.c` functions exact. Partial: `logo_obj_load` (OAM index order, 52 bytes),
  `ctrdg_init_module_info` (literal chosen for the DMA destination, 51 bytes). Lessons: `*(days + month - 1)` and
  `days[month - 1]` differ; `while (n--)` with a constant start keeps the first decrement at run time;
  `buf += off; buf[0], buf[1]` vs `buf[off]`; a struct at a fixed address read through base + offset
  literals is a linker-placed object (`extern FWBootParts fwBootParts`), not a cast constant.

- **ARM9 boot firmware code, 0x0232734C-0x02329230 and NitroMain (2026-10-02, night).** ARM9 boot 91.7 %
  (812/832 functions). New units: `boot_reset.c`, `boot_system_arm.c` (ARM reset stub run from the
  ITCM, `asm`), `boot_start.c`, `boot_main.c` (boot state machine shared with the ARM7), `boot_card.c`
  (direct card reads, removal check), `boot_card_arm.c` (final boot code copied to 0x023FEE00, ARM
  `asm`), `boot_nvram.c` (NVRAM settings: 2 copies, PXI NVRAM commands written as SDK-style inline
  functions, 770-byte state machine exact), `boot_agb.c` (GBA cartridge logo, Thumb `asm` hash),
  `boot_logo.c` (card Nintendo logo: Huffman from a stream, Thumb `asm`), `boot_decomp_arm.c` (ARM
  decompressor transcribed with the new `tools/match/arm2cw.py`: shared literal pool emitted with
  `dcd`), `boot_font.c` / `boot_font_text.c` (fonts, text, cell data, touch rectangles; b56 for the
  coordinate-by-value functions), `boot_rumble.c` (Rumble Pak: what boot_rumble_pattern.c drives is the rumble
  motor, not a LED), `boot_gx.c` / `boot_gx_arm.c` (BG2/BG3 getter copies, unsigned shifts),
  `boot_nitromain.c`. Most of this region is built with **`-opt speed`** (duplicate epilogues, leaf
  functions saving no lr), like the SDK libraries; the screen / menu units stay `-opt space`.
  Wrong names fixed in Ghidra: `irq_handler_main`, `wait_for_vblank`, `check_autoboot_game`,
  `spi_flash_init`, `touchscreen_init`, `rtc_init`; 0x023236D8 was a thunk auto-named
  `NNS_SndHandleInit`. Partial (bytes): `canvas_put_pixel_clip` / `canvas_put_pixel` (pixel plot, 25: operand order
  of the nibble merge), `boot_info_compute` (12), `logo_obj_load` (52), `ctrdg_init_module_info` (51), `agb_logo_is_valid`
  (44: hoisting of the mask of entry 77), `font_draw_glyph` (19: inner loop guard), `font_find_glyph` (75:
  two induction variables for the range table), `font_init_all` (19: the firmware loop jumps to its test
  first, not reproduced with for / while / b56 / speed).
  Lessons: `volatile` explains reloads of a static flag word (`sPowerFlags`, LED state); `if (x) {..}
  else return` vs early return decides where the epilogue goes; a constant base read through a local
  pointer (`u8 *red = (u8 *)HW_RED_RESERVED; red + 25`) is not folded; `(u8 *)buf += n` (CW cast
  lvalue) changes register allocation; RC3 `NVRAMConfig` is 0x74 bytes but the flash copies are 0x80;
  CodeWarrior `asm` needs pre-UAL mnemonics (`ldreqh`, `stmltia`), has no secondary `entry`, accepts
  `dcd`; Thumb `asm` functions assemble `mov rd, rs` as `adds rd, rs, #0` like the firmware.

- **Exhaustive archive sweep, 2026-10-02** (`tools/match/arsweep.py`, every non-exact function of the
  four parts against every symbol of every SDK archive and linked ELF, BL masked, code part only):
  - ARM7 boot: 18 sound sequencer functions (`snd_seq.c` / `snd_bank.c` / `snd_main.c`: `SND_StartSeq`,
    `SND_NoteOn`, `InitTrack`, `ReadArg`, ...) are byte-identical to the copies linked in
    `NITRO SDK v2.0RC3/components/ferret/ARM7-TEG.thumb/Debug/ferret.nef` -> SDK-exact (no source of
    that version: the units in `libsnd_sp/` still differ, recompilation is a final task). Still not
    exact: `SND_InvalidateWave`, `SND_ExChannelMain`, `SND_SetTrackMute`, `SND_PauseSeq`,
    `SND_ReadInstData`, `SND_CommandProc` (differ from every ferret copy: another version).
  - ARM7 GUI: `FLASH_ReadBytes` was `FLASH_Read` (WL Flash.c). The other hits are 8-byte collisions.
  - ARM9 GUI: functions named as firmware code were SDK: `MBi_SendMP`, `MBi_CheckWmErrcode`,
    `MBi_IsSendEnabled` (exact with the 3.0 `mb_wm_base.c`), `MBi_ChildPortCallback`,
    `WM_GetMPSendBufferSize`, `WMi_SetCallbackTable`, `TP_SetCallback` (identical to the NITRO SDK
    v2.0RC3 objects; the GUI WM layout is older than 3.0).
  - ARM9 boot: nothing new beyond lots 36-39 (only generic-shape collisions with demo libraries).
  - `.nef` files of the SDK components often carry symbols and DWARF only (segment file sizes 0); their
    code is in the `.sbin` beside them (static module + autoload blocks, no .bss). `elf_runtime.elf_syms`
    now maps such pairs (`sbin_image`) and skips empty sections (the earlier `OS_Init` hits were
    garbage read from empty sections). With it: `SND_ReadInstData` (ARM7 boot) = ferret_sub (Thumb).
  - `tools/match/dwarf_struct.py <nef> STRUCT...` prints structure layouts from the DWARF of a component:
    NITRO SDK v2.0RC3 `mongoose_sub.nef` gives the old WM layouts. The ARM7 GUI WM is of that era:
    `WMSPWork.wm7buf` at 0x1518, `WMStatus.pparam` at 0xE4, `WMSP_GetSystemWork` is a real function
    (0x037F86F8, named `Wfc_GetContext` in Ghidra); several `Wfc_*` names are WM functions
    (`WMSP_WlRequest`, `WMSP_CopyParentParam`, `WMSP_CheckMacAddress`, ...). `WMStatus` differs a lot
    from 3.2 (no `mp_parentSize`..., `resume_flag`, `mp_ackAlarm`...): only the 3.2 WM ARM7 source
    exists, so the ARM7 GUI WM needs a hand back-port (old layouts from DWARF).
  - ARM7 boot sound still to back-port by hand (between 2.0RC3 and 2.2a): `TrackSeqMain`,
    `NoteOnCommandProc`, `UpdateTrackChannel`, `UpdatePlayerChannel`, `ChannelCallback`,
    `ReleaseTrackChannelAll`, `SweepMain`, `InitAllocExChannel`, `SND_ExChannelMain`,
    `SND_SetTrackMute`, `SND_PauseSeq`, `SND_CommandProc`, `SND_InvalidateWave` (Ghidra names of the
    first ones are the hand-made `SndSeq*`).

- **ARM7 boot sound library, back-ported 2026-10-02** (`libsnd_sp`, mwccarm 2.0 build 56, NITRO SDK
  2.0RC3 headers + private `include_snd/` copies, switch `NIOUFW_SND_OLD`). The firmware library sits
  between 2.0RC3 (ferret, code in `ferret_sub.sbin`, used as a guide via `tools/match/refdis.py`) and 2.2:
  - `exchannel.h`: third callback status `SND_EX_CHANNEL_CALLBACK_RELEASE` (FINISH = 2);
    `command.h`: no `SND_COMMAND_MASTER_PAN` (30 commands, `COPY_WORK` kept);
  - `SND_ExChannelMain` still counts the note length (released with status RELEASE), user params added
    after the LFO, no `user_decay2`; `SweepMain` without `auto_sweep`; `InitAllocExChannel` sets the
    envelope fields directly; `SND_InvalidateWave` without the `active_flag` test;
  - `snd_seq.c`: old mute API (`SND_SetTrackMute(player, mask, BOOL)`), no prepare/start-prepared/skip,
    no `pan_range`, no `doNoteOn`, `TrackSeqMain(track, player)`; `ReleaseTrackChannelAll` releases and
    frees (no separate `FreeTrackChannelAll` in `CloseTrack`, `PauseSeq`, `SetTrackMute`, `TIE`), `PORTA`
    and `PORTA_SW` also release; `NoteOnCommandProc` converts the length from ticks to frames
    (`(len*240 + t - 1) / t`, `t = tempo*ratio >> 8`); `UpdateTrackChannel` single decay, no release;
    `InitPlayer` `tempo_counter = 0`; `RANDVAR` without negative handling.
  - Result: ARM7 boot 99.0 % (only the 76 veneers to main memory left). Still differing at source level
    but exact by object (ferret): `PlayerTempoMain`, `Read16`, `Read24`, `SNDi_SetTrackParam`,
    `SND_InvalidateSeq`, `SND_SetTrackAllocatableChannel`: inline expansion of `GetPlayerTrack` /
    `ReadByte` depends on the old file order (CodeWarrior inlines only bodies defined before the call).
- `sdk/allirisSDK` (Iris SDK snapshots 2003-12 .. 2004-01): only fx/gx/init/mi/os and early ARM7 sound
  channel code, no sequencer or WM; nothing matched there for the open functions.

- **ARM7 GUI WM, back-ported (2026-10-02).** The firmware WM is an ipl_branch build of about
  September 2004 (it has `WMSP_SetMPFrequency`, added 2004/09/13, and `WMSP_CopyMacAddressSwap`,
  removed 2004/10/05; no `WM_StartScanEx`), close to the NITRO SDK 2.0RC3 era
  (`NIOUFW_WM_OLD`, defined at the top of every `libwm_sp` unit):
  - private `include/nitro/wm/common/wm.h` = the 2.0RC3 header with `WMParentParam` without `padding`
    (`ggid` as two halfwords, read unaligned by the firmware) and `WMStatus.mp_limitCount/mp_resumeFlag`
    after `mp_count` (all other offsets +4 from 2.0RC3, as the firmware code shows); `WMArm7Buf` holds
    the V-Alarm (no request buffer);
  - `wmsp_private.h`: no `status` in `WMSPWork`, `WMSP_GetSystemWork` is a real function (0x023008F8,
    the `Wfc_GetContext` of the hand reversing), `WMSP_GetStatusStructure` goes through `wm7buf`;
  - old sources reach the status as `p = WMSP_GetSystemWork()->wm7buf; p->status->x` at every access:
    `tools/match/wm_oldify.py` writes that variant of a function;
  - `wmsp_valarm.c`: complete old implementation (single `WMSP_VAlarmIntr` handler dispatching on the
    V-Count line 200/210/211/240/260, static request word), 13/13 exact;
  - 69 functions that Ghidra had not created (request handlers called through tables) were added;
    many `Wfc_*` names of the hand reversing are WM functions (renamed when matched).
  Units of the 3.x WM that do not exist in that era were removed (`req_SetMPParameter`,
  `req_SetPowerSaveMode`, `req_Start/StopTestRxMode`); `req_SetMPFrequency.c` was written.
  Final state: every WM function located in the firmware is exact (lots 43-46 in
  `tools/progress/plates_en/`). Later corrections of the layout: `WMStatus` has `mp_contSend` after
  `mp_count` and `mp_recvBufClear` after `mp_recvBufSel` (2.0RC3 members, unused) instead of
  `mp_limitCount/mp_resumeFlag`; MAC addresses are `u16[3]` copied by `WMSP_CopyMacAddressSwap`;
  `WMSP_GetRssi8` is a real function; `WMSP_DisconnectCore(args, indicateFlag)`; old `WmInit(dmaNo,
  indPrio, reqPrio)`; old `WMSP_PutSendQueue` (no `childBitmap`, `u16` destBitmap); the MLME scan
  confirm buffer is 2 bytes shorter (no BSS descriptor count, as in the WL `MLME_ScanReqCmd`);
  `WMSPi_CommonInit` fills 0x200 bytes of `portSeqNo` (twice the array). Every function after
  `WmspGetTmptt` in `wmsp_port.c` is compiled with `#pragma optimize_for_size off` (set inside it).
  Open: the 40-entry request table at 0x0230D510 is Part 4 data (image offset 0xD310, it IS in the
  dump: to read and check against the handlers, it was believed out of the dump before the rebase); `WMSP_GetBuffer4Callback2Wm9` is in the ARM7 boot WRAM autoload (run 0x037F8370, reached by a
  veneer), `Wait4Wm9`/`ReturnResult2Wm9` probably there too;
  the special API IDs differ from the 2.0RC3 enum (AUTO_DEAUTH=34, AUTO_DISCONNECT=36,
  KICK_MP_PARENT/CHILD/RESUME=37/38/39; local `WMSP_APIID_*` in `wmsp_indicate.c`, shared enum not
  fixed yet); the order of the six static request words in `.bss` (0x0230FF3C-0x0230FF6B) is not
  checked (relocations are masked).
- **ARM7 GUI WL functions not referenced by name (2026-10-02, lot 47).** 27 functions reached only
  through tables or veneers were matched by instruction similarity (scratchpad `wlsim.py`) and
  back-ported under `NIOUFW_WL_OLD`. Some predate 2.47: `TxqEndManCtrl` (no DeAuth after a failed
  (Re)AssRes, MLME confirms always successful, no `FID_DEAUTH_IND`), `CAM_TimerTask` (no DeAuth
  frame on lifetime expiry), `ElementChecker` (no stealth SSID test, no IBSS case, DS case before
  SUPRATE), `WaitLoop_ClrAid` (MAC states 5-8), `RxKeyDataFrame`, `RxProbeResFrame`,
  `MLME_ScanReqCmd/JoinReqCmd`, `DEV_TestSignalReqCmd`; others are the 2.47 bodies (`RxDataFrameTask`,
  `RxMpFrame` duplicate check, `DeleteTxFrames`, `TxqBroadCast` restored, `RxBeaconFrame` rate set
  check, ...). The tick conversions use the 32-bit macros (`OS_*SecondsToTicks32`). `TxManCtrlFrame`
  does not exist in this WL (split from `SetManCtrlFrame` on 2005-04-05): under `NIOUFW_WL_OLD`,
  `TxCtrl.h` maps it to `SetManCtrlFrame` so the link has no extra symbol. `FLASH_Read` always reads
  the RAM image. Partial: `SetupPeriodicTimeOut` 0x02305480 (7 bytes, ms/pFunc in r5/r4 swapped).
  Not done: the two diagnostic functions 0x02306AB0 (MAC memory test through DMA) and 0x02306BE8
  (its caller), much older than `Diag.c` 2.47. Ghidra fixes: `timer_stop` was `CAM_SetStaState`,
  `fw_decompress_data` 0x02305488 was the tail of `SetupPeriodicTimeOut`, a bogus ARM function at
  0x0230CFB0 (from veneer computed jumps) broke `RxDataFrameTask`; split WM functions merged
  (0x023005B0, 0x02302F20, 0x02303814, 0x02303914).
  (The two diagnostic functions were matched afterwards with `SDK_SIMPLE_DIAG_WL`, see below.)

- **ARM7 boot and ARM7 GUI at 100 % (2026-10-02).** Every function of both ARM7 parts recompiles
  byte-exact (`check.py`: ARM7 boot 416 OK / 0 DIFF; ARM7 GUI all OK except the `WmspError`/`BBP_Read`
  name collisions, each static copy checked exact at its own address). Last steps:
  - ARM7 GUI start-up rebuilt in `src/match/arm7gui/user/gui_main.c` (ARM, new `/* nioufw-arm */`
    directive of `check.py`): `InitializeAllocateSystem` (0x02300200, older mongoose `main.c` form)
    and `gui_Startup` (0x023002EC: .bss clear, WlInit/WmInit, `WM_sp_init`, `boot_SetStatusFlag`);
    the ARM7 boot calls it (`boot_main.c`, was `boot_Arm9FlushStep`);
  - private `src/match/arm7gui/sdk/include/nitro/os/common/tick.h`: NITRO SDK 2.0 tick conversions
    (plain int arithmetic, no `(OSTick)`/`(u64)` casts): the 2.60 WL sources then match unchanged
    (`SetupPeriodicTimeOut` exact; the `*Ticks32` workarounds and `WMSP_MilliSecondsToTicks` removed);
  - `SDK_SIMPLE_DIAG_WL` added to `nioufw_wl.h`: the 5 `Diag.c` functions exact;
  - old forms: `WL_WriteByte`, `WSetAids` (2.47), `WSetDefaultParameters` (no NullKeyMode);
    `RxCfEndFrame`, 3 more static `WmspError` copies located (req_StartScan/StartConnect/Disconnect);
  - Ghidra: 13 bogus "functions" that were literal-pool words or function tails removed
    (`rtc_read_register`, `wifi_mac_read`, `irq_return`, `timer_start`, `wifi_tx_prepare`, ...);
  - ARM7 boot: `OS_ExitThread` (0x037FDF8C, created in Ghidra, 2.0RC3 body); the two `os_valarm.c`
    copies merged into `libos_sp/os_valarm.c` (2.0RC3 source, 15/15); `snd_seq.c`:
    `ReleaseTrackChannelAll` frees every channel, `Read16`/`Read24` explicit cache reads, older
    `PlayerTempoMain`, and `SNDi_SetTrackParam`, `SND_InvalidateSeq`, `SND_SetTrackAllocatableChannel`
    in inline assembler: the original compiler kept r2/r3 live across calls to the leaf
    `GetPlayerTrack` (interprocedural register allocation) and no available mwccarm (1.2 base..sp4,
    2.0 base..sp2p4, 2004 b56, with `-inline deferred`/`-ipa`) reproduces it;
  - `req_PowerOn.c`: its debug `BBP_Read` (not in the firmware) guarded out.
  Link-phase notes (not needed for the per-function match): the functions of a unit appear in REVERSE
  source order in the firmware (`snd_seq.c`, `Diag.c`); the WL/WM units are shared by both load
  segments (WRAM functions in Part 2, the others in Part 4), so the final link needs one object set
  with section placement, not the two `libwl_sp` copies; SDK functions absent from the firmware
  (whole units such as `req_EndDCF.c`, `req_SetBeaconPeriod.c`, `req_StopTestMode.c`) are
  dead-stripped by the linker.

- **ARM9 GUI firmware code, units 0x02358B20-0x023623DF (2026-10-02, night).** Part 3 rebased to its run
  address 0x02358B20 (`gui9.h`, units `gui_main.c` ... `gui_keyboard.c`, `gui_app_fade.c`, one `.c` per
  screen/subsystem). Remaining partial functions (behaviour identical, code nearly identical):
  - `language_input` (`gui_language.c`): literal pool load order;
  - `alarm_message_closed` (`gui_alarm.c`): one inverted branch (3 bytes);
  - `guide_fill_gauges`, `guide_draw_gauges` (`gui_dslite.c`): common sub-expression choice;
  - `melody_make_rests` (`gui_melody.c`): the original jumps to the loop test first (`b.n`), ours does not;
  - `kbd_draw_key_chars` (`gui_keyboard.c`, 0x02361FC4): call order now exact (`x` computed before the last
    `font_get_main()`); the register allocation still differs (original: kbd r6, layout r7, i r5, key r4;
    720 declaration orders tried, best 75 differing bytes).
  - `rooms_draw` (`gui_chat_rooms.c`): register allocation (original keeps `i * 100` in r7 and spills
    five zero copies; ours keeps one zero in r7);
  - `board_plot` (`gui_chat_draw.c`): the original loads the pixel word before building the
    mask (`bics`), ours builds the mask first (26 bytes);
  - `gui_chat_log.c`: `log_free_oldest` (1 byte, `cmp r0, r1` operand order), `log_draw_names` (the
    original spills the label pointer and keeps the inner counter in r7), `log_init_screen` (stack slots
    of the inlined `MI_CpuClearFast` zero arguments: the first clear uses the last slot).
  - `gui_chat_log_text.c` needs mwccarm 2004/b56 (FWCoord passed by value), like
    `boot_label_text.c`.
  - `gui_wm.c` (PictoChat wireless layer: WM states, room scan, parent lists, MP room, message transfer
    on ports 13/14, MP send queue; `-opt speed`, 142/145): `xfer_send_data_chunk` (3 bytes: branch layout
    of the `last` flag), `wm_set_member_mac` (the original
    reloads the local MAC copy from the stack in the compare loops, ours keeps it in registers),
    `wm_port_callback` (ours merges `state == 10 || state == 9` into one range test, the original
    compares each value). Notes: the parent records and the MAC tables are `volatile` (alarms and WM
    callbacks change them: reloads after each access), a 2-D `u16 [16][3]` table gives the
    `&table[0][k]` literals of the original, `GUI_WM_NEXT_RANDOM()` is inlined (not `wm_random()`).
  - `gui_acsign.c` / `gui_acsign_heap.c` (DS Download Play signature check, older NitroCrypto build):
    `acsign_digest` (the original computes `hashes + 20` / `+ 40` at run time: `add r0, sp, #4; adds
    r0, #20`), `acsign_alloc` (fixed 2026-10-03 by `tools/match/perm_decls.py`: declaration order). The heap file is built with `-O1` (its header
    reads are `volatile`); the rest with `-opt speed`. `gui_rtc.c` (RTC offset, DS Lite reset) needs
    `-opt speed` too: a `for` loop of an `-opt speed` unit tests its bound before entering (the
    `-opt space` units jump to the bottom test).
  - SDK: 0x02369EAC (`CARD_CheckEnabled`), 0x0236A024 (`CTRDG_Enable`/`TP_SetCallback`) and 0x0236C35C
    (`TP_SetCallback`) were false matches (`wm_scan_alarm`, `wm_set_parent_filter`,
    `xfer_set_recv_callback`); 0x0236A024 removed from `sdk/MANIFEST.tsv`. More `volatile` found in this
    module: `WMParentList.size`, `XferQueue.head/tail`, the send state/offset/size of the transfer.
  - SDK: 0x02361730 was a false `PXI_Init` match (byte-identical keyboard function, now `kbd_get_chr`
    in `gui_keyboard.c`; removed from `sdk/MANIFEST.tsv` and `tools/sdk_match/matches.txt`).
  Codegen notes found on the way: character lists accessed as `(u32)list + 2` (no relocation addend);
  `r == d ? c : r` must be written `if (r == d) r = c; return r;`; a 3-way `if/else` returning in each
  branch followed by a common `return` gives the original jump layout; functions taking `u16` that
  truncate in the callee are written with `int` parameters and explicit `(u16)` casts; two symbols
  with the same address (end of one array, start of the next) give two literals.

## 2026-10-03 — ARM9 GUI: firmware WM and MB libraries (DS Download Play child)

- **WM** (`src/match/arm9gui/sdk/libwm_old/`, 34 functions, all byte-exact): NITRO SDK 2.0RC3 sources
  with `#ifdef NIOUFW_WM_OLD` patches and modified private headers in `libwm_old/include/` (older
  `WMStatus`, `WMParentParam` with `u16 ggid[2]`, `WMScanParam` / `WMBssDesc` BSSID as `u16[3]`,
  `WM_NUM_OF_CALLBACK = WM_APIID_ASYNC_KIND_MAX - 4`, `SDK_VERSION_WL 21000`, old prototypes of
  `WM_SetGameInfo` / `WM_SetLifeTime` (no MP lifetime)). Unit header:
  `nioufw-include-local: include` + `#define NIOUFW_WM_OLD` + RC3 `wm/ARM9/inc` and `include`.
- **MB** (`src/match/arm9gui/sdk/libmb_old/`, 63 functions, all byte-exact; replaces the 3.0 copies
  of `sdk/libmb/`): an "IPL" variant of the RC3 child code, found by function order (the linker
  emits a unit in reverse source order) and `tools/match/objmatch.py` (mnemonic similarity between a
  compiled unit and the unmatched firmware functions). Differences, all under `NIOUFW_WM_OLD`:
  - `mb_block.c`: `req_data_piece` lives in `MB_CommCommonWork` (in place of
    `start_mp_busy` / `is_started_ex`), `req_data_piece_idx` in `MB_CommCWork._padding1`;
    `MBi_MakeChildSendBuffer` writes through its `sendbuf` parameter.
  - `mb_child.c`: `MB_IPL_VERSION` 2, nested positive tests in `MBi_CommChildRecvData`,
    `get_next_blockno` range test written `req > -1 && req < total`, the scan callback passes the
    MB callback type to `MB_CountGameInfoLifetime`.
  - `mb_gameinfo.c`: no `mbrsp` pointer (`#define mbrsp (&mbrs)`), list elements addressed directly
    (no `info` local), BSSID compared by a `u16` loop, scan lock through `MBw_SetScanBss` /
    `MBw_SetScanChannelSeek` / `MBw_SetMaxScanTime`, beacon of the last parent read by
    `MB_RecvGameInfoBeacon` itself, firmware additions `MB_SetGameInfoRecvLock` (freezes the game
    list while the user chooses) and `MB_GetBeaconRecvStatusCopy` (copy taken with IRQs off).
  - `tmp_lib_stub.c` (the RC3 ancestor of `mb_wm_base.c`): rewritten as the firmware child-only unit;
    `MBiParam` holds the WM system buffer, the WM status and the MP buffer pointers and a single
    parent information (`include/tmp_lib_stub.h`); no task thread; `MB_Init(work, user, ggidLow,
    ggidHigh, tgid, dma)`, `MB_End` returns the result, firmware addition `MB_IsEnd`;
    `MBi_ChildCallback` handles the end request first and tests `errcode == SUCCESS` positively.
  Codegen notes: `if (err) { cb(); return; }` vs `if (!err) {...} else cb();` changes the block
  layout; a local `info` pointer vs `mbrsp->list[i]` changes the induction variables; a `u8 *` view
  of a `u16` array cast at each access creates a separate induction pointer (declare the field
  `u16[3]` instead).
- `gui_acsign_sha1.c` (SHA-1 of ACSign, `-opt speed`, 2/4): `acsign_sha1_init` and `acsign_sha1_final`
  exact (OpenSSL md32 style; **the declaration order of the locals sets CW's register allocation**:
  try the permutations). `acsign_sha1_update` fixed: the full-block loop is written 4 words per
  iteration (`*words++`, counter 4..1) and the pointer is reset to `context->block` before the call
  (its uses give the pointer its register).
  `acsign_sha1_block` (rolled, 80 rounds, input words read until each one is replaced by the
  schedule) keeps many temporaries on the stack in the original (inline functions?), not reproduced.
- `gui_chat_log.c`: `log_free_oldest` fixed (the call result put in a local before the `!=` test).
- `gui_acsign_bn.c` (older NitroCrypto big-number code, `-opt speed`, 2/3): `BN_copy` and `bn_expand2`
  exact (NitroCrypto 1.0 `sign.o` code with the local `acsign_memcpy(dest, src)` instead of
  `MI_CpuCopy8(src, dest)`; `bn_wexpand` is a macro). `BN_mod_exp_mont` (1252 B, Ghidra body fixed)
  rewritten from the NitroCrypto 1.0 disassembly: 5 bytes left (the two stack slots 64/68 of the
  loop temporary `top * 4` and of the window table size are swapped). Notes: the stack slots follow
  the declaration order too; `value = pair[1]` after `bits += 2` with a copy of the old pointer
  reproduces the reuse of the condition's load; an `if (!(last)) {...} else {...; goto}` gives the
  original block order. New helper `tools/match/asmdiff.py` (instruction diff with branch / pool /
  call targets hidden, `--regs` hides register numbers).
- Tried without success (2026-10-03): `alarm_message_closed` / `net_send_info` (`x ? 0 : 1`: every C form,
  1.2/base, b56 and sp2 give the other block order), `guide_fill_gauges` (the original keeps the array
  base and the `i * 48` offset in two registers and does not reuse the element address).

## 2026-10-03 (later) — remaining-functions session: what was fixed, what is still open

This section supersedes the older notes above for the functions it names. ARM9 boot 91.7 % -> 94.4 %,
ARM9 GUI 94.2 % -> 95.1 % (check.py: no regression in any ARM9 user unit).

Fixed (byte-exact now), with the trick that did it:
- ARM9 SDK: the private ARM9 `nitro/snd/common/command.h` had a wrong `SNDCommandID` numbering. The
  real one is the ARM7 command processor's (2.0RC3 order without `SND_COMMAND_MASTER_PAN`: surround 19,
  master volume 20, output selector 21, lock 22, unlock 23, stop-unlocked 24, shared work 25 ...). With
  it `SND_CommandInit` (0x0232E500, was "not in the archive") and `SND_LockChannel` (0x0232E014) are
  exact; Ghidra names fixed: 0x0232DFF8 is `SND_UnlockChannel` (was `SND_LockChannel`), 0x0232DF20 is
  `SNDi_SetSurroundDecay` (was `SND_SetMasterVolume`; the MANIFEST already said so).
- `GX_Init` (0x0232D4A8, was FUN_): `gx.c` with `NIOUFW_GX_OLD` (no VRAM lock ID, CPU fills only).
- **Optimization level per unit**: `-O2` (no level-3 loop transformations: a loop with constant bounds
  still jumps to its test first). `gui_chat_room.c` is a `-O2` unit (27/27, fixes `room_draw_own_name`);
  `melody_make_rests` (new `gui_melody_rest.c`) and `font_init_all` (new `boot_font_init.c`) are single
  `-O2` functions between `-O4` neighbours, hence their own units. `#pragma optimization_level` cannot
  do it inside one file: CodeWarrior generates a unit's code at its end (the reason for the reverse
  function order), so the pragma value at the end of the file applies to every function.
- Pixel plots `canvas_put_pixel_clip`, `canvas_put_pixel`, `board_plot`: take a pointer to the pixel word
  (`u16 *pixels = &chr[...]; *pixels = (*pixels & ~mask) | value;`): the word is then loaded first.
- `user_list_update`: a named local for one operand (`rowY = (i / 3) * 12; rowY + (12 - scroll)`) fixes
  the operand order of an addition.
- `boot_info_compute`: two fresh block-local flags instead of reusing a function-level one.
- `guide_fill_gauges` / `guide_draw_gauges`: `itemOffset = i * sizeof(DsliteItem)` kept in a local and the
  second element address written `(DsliteItem *)((u8 *)items + itemOffset)` (no CSE with `item`);
  `j = 0` set before `item` in `guide_draw_gauges`.
- `font_draw_glyph`: `y + row` written in the call (hoisted after the inner loop guard).
- `wm_port_callback`: the old `GUI_WM_IN_ROOM(state = wm_get_state())` macro called `wm_get_state`
  twice; an early-return chain `if (s != 7 && s != 6 && s != 10 && s != 9) return;` also avoids CW's
  merge of `s == 10 || s == 9` into a range test.
- `acsign_digest`: `(u8 *)hashes + 20` (a cast keeps `base + offset` computed at run time).
- `logo_obj_load`: `(sLogoObj.oam + row * 13)[column]` and the outer loop reusing the counter of the
  first loop (`i`), the inner one `j`: CW ties a register to a variable across loops.

Improved, still open (bytes of code that differ):
| Function | Unit | Diff | Notes |
|---|---|---|---|
| `wm_set_member_mac` | gui_wm.c | 7 (was 221) | `volatile GUIWmMac entry` (re-read from the stack), member / table pointers; left: the `sMembers` literal register (r3 vs r4) |
| `font_find_glyph` | boot_font.c | 75 (was 81) | `i = 0` at the declaration; left: `font->ranges` reloaded in the return path |
| `__clear` | sdk/libruntime/clear.c (new) | 1 instr. | CW runtime (`= {0}` of a local aggregate calls it); the firmware copies `ptr` to r3 before the test, no C form / level / compiler reproduces it |

Unchanged after ~10 variants each (see the older notes): `alarm_message_closed`, `net_send_info`,
`xfer_send_data_chunk` (3, `x ? 0 : 1` block order: the ternary is canonicalised whatever the form),
`BN_mod_exp_mont` (5, the loop temporary `top * 4` gets the lower stack slot; every declaration move
and stride form tried), `menu_init` (9; with `(vu16 *)` + `& 7` the registers come right but the
mask becomes `movs/ands`), `language_input` (36), `agb_logo_is_valid` (44), `ctrdg_init_module_info` (51),
`kbd_draw_key_chars` (71 with `i = 0` before `half`; the original spills `c` and `x`, keeps
`key` in r4), `logo_anim_interpolate` (161; the original keeps `prev`/`next` in r7/r6 and spills `i * 4`),
`log_draw_names` (137), `log_init_screen` (390), `acsign_sha1_block` (761), and the b56 functions
`logo_anim_draw_scaled` (19), `calendar_build` (264).
New helpers (run from the repository root): `tools/match/linetry.py PART UNIT FUNC variants.txt`
(replace one text block by each variant), `tools/match/movedecl.py PART UNIT FUNC "decl" [--apply]`
(move one declaration through the declaration block), `tools/match/subtry.py PART UNIT FUNC v.py`
(Python substitutions over the whole unit, `VARIANTS = {key: fn}`).

Lot 3 (same day): `label_draw` exact (the loop temporaries `charName`, `objY`, `palette`, `shape`
declared at function level, in that order: CW gives stack slots / registers differently to function-
and block-level locals) and `rooms_draw` exact (`roomOffset = i * sizeof(Room)` kept in a local and
the second element address rebuilt from it, as in `guide_draw_gauges`). Tried without success:
`wm_set_member_mac` (7: the `sMembers` literal is loaded before the multiply), `ctrdg_init_module_info` (51: CW
reuses `chb` for the DMA destination and a literal for `moduleID`, the original the other way round;
every address form tried), `log_draw_names` (137: the original spills `label` and keeps `j` in r7; block
and function-level declaration orders, volatile, `int j` tried), `log_init_screen` (390, mostly a 2-byte
shift: the original's inner `k` loop jumps to its test first because its `k = 0` comes from a hoisted,
spilled zero; and the first `MI_CpuClearFast` temporary gets the last stack slot), `logo_anim_draw_scaled` (19,
b56: insensitive to declaration order; `ent`/`oam` registers swapped), `kbd_draw_key_chars`, the `x ? 0 : 1` trio.

Lot 4 (same day, "heavier" pass): `tools/match/ccsweep.py` (every mwccarm version x extra flags for a
list of functions) and `asmdiff.py --score` (number of differing instruction lines, exact and with the
registers hidden; `subtry.py --asm` prints it per variant: a finer guide than the byte count once code
shifts). Results:
- `SurroundProc` (0x02329234, NNS) exact: old index-loop body, clamp written `>= S16_MAX + 1`, and the
  shifted indexes through a temporary (`long j = i - 2; lp[j]`): written inline, CW folds the `- 2` into
  the load displacement, the firmware does not. Renamed in Ghidra (was FUN_02329234).
- `calendar_build` (calendar, b56) exact at **b56 -O1** with `first = 0;` assigned just before its use
  (no copy propagation at -O1: the zero stays in a register and is subtracted).
- The b56 units are really b56 (checked: 1.2/base at -O1/-O2 does not match them).
- `acsign_sha1_block` restructured after OpenSSL `sha_locl.h` (macros `F_00_19`..., `f += e + K +
  ROTATE(a,5) + F`, Xupdate `X[t] ^ X[t+2] ^ X[t+8] ^ X[t+13]`, each phase loop restarting `t`,
  pointers declared `wordsMinus3, wordsMinus14, wordsMinus8, t, wordsMinus16`): instruction score with
  registers hidden 586 -> 182; the remaining difference is the register colouring of `a..e`
  (insensitive to their declaration order) and a few stack slots.
- No gain from other compilers (`ccsweep`: 1.2 sp2-sp4, 2.0, dsi) or -O1 for the other open functions.

## Behavioural verification of the non-exact ARM9 functions (2026-10-03)

Every ARM9 function that is not yet byte-exact was checked by emulation with `tools/match/emucheck.py`
(suite `tools/match/emucheck_suite.txt`, runner `tools/match/emusuite.py`): the compiled C function
(relocations resolved from the firmware function: k-th call / k-th pool word) and the firmware
function run in Unicorn from the same ARM9 memory image (boot + GUI + GUI data, crt0 autoload done,
BIOS SWIs and immediate DMA emulated, ARM7 waits stubbed) with the same random arguments and global
state; return registers and all memory outside the stack must be identical.
Result: 27 tests, 0 failing, all trials identical with normal returns, for the 17 functions
`__clear`, `acsign_sha1_block` (also through `acsign_digest`), `BN_mod_exp_mont` (through
`acsign_decrypt`, odd and even moduli), `alarm_message_closed`, `net_send_info`, `xfer_send_data_chunk`,
`wm_set_member_mac` (add / swap / remove paths), `language_input`, `kbd_draw_key_chars` (several layouts),
`log_init_screen`, `log_draw_names` (random log), `menu_init`, `logo_anim_interpolate`, `agb_logo_is_valid`
(match, mismatch, masked bytes), `ctrdg_init_module_info`, `font_find_glyph` (four fonts), `logo_anim_draw_scaled`.
Their remaining differences are code generation only (registers, stack slots, block and load order):
the reconstructed C is behaviourally equivalent. Re-run the suite after editing any of these units.
Limits: hardware is not emulated beyond DMA/SWIs (ARM7 replies are stubbed identically in both runs),
and random states cannot prove equivalence on every input.

### Same day: notes in the sources, and the sound library back-ported

- The 17 functions above keep their C; each header has a `Note:` saying it is not byte-identical
  (with the code-generation reason) and that its behaviour is checked by `emucheck.py`.
- ARM9 boot sound library (exact so far only through the prebuilt NITRO SDK 2.0RC3 `libsnd` object):
  the 3.0 sources now carry the 2.0RC3 forms under `NIOUFW_SND_OLD` (`snd_command.c`, `snd_main.c`,
  `snd_work.c`, `snd_bank.c`: no interrupt locks / mutex, `OS_IsRunOnEmulator()` tested directly,
  plain retry loops, the whole shared work invalidated, `flags == SND_COMMAND_NOBLOCK` tests):
  15 functions recompile byte-exact (`emucheck_snd.txt` also passes). 0x0232E27C was misnamed
  `SND_IsFinishedPortTag`: it is `SND_IsFinishedCommandTag` (renamed in Ghidra).
- ARM7 boot `ReadByte` (0x03801178) already recompiled exact from `snd_seq.c` (plate updated).
- The NitroCrypto big-number code of the ARM9 GUI is now source-level (see "NitroCrypto source
  forms" below).

### NitroCrypto = OpenSSL 0.9.6 (2026-10-03)

Reference trees cloned in `sdk/` (OpenSSL 0.9.5a, 0.9.6, 0.9.6g, 0.9.6m, 0.9.7d, SSLeay 0.9.0b) and
compared with `tools/match/osslsweep.py`: the ARM9 GUI big-number code is OpenSSL 0.9.6 (20 functions
byte-exact as copied, all three 0.9.6 releases alike; 0.9.7d gives 5). Sources and configuration in
`src/match/arm9gui/sdk/libcrypto_ossl/` (README). 35 functions are still exact only through the object:
the NitroCrypto additions and the 0.9.6 functions it modified.

### NitroCrypto source forms (2026-10-03, later)

The 35 NitroCrypto functions are now written as C under `#ifdef NIOUFW_NITROCRYPTO` in
`src/match/arm9gui/sdk/libcrypto_ossl/` (README): 53 of the 56 `sign.o` functions recompile
byte-exact from source (marked `[match]` in Ghidra, MANIFEST source column filled). Findings:
- an OpenSSL **0.9.4** frame (temporaries `&ctx->bn[ctx->tos++]`, `TABLE_SIZE` 16, no error queue)
  around 0.9.6 code; `BN_div` uses the SSLeay quotient estimate (both `d1*q` and `d0*q` by `mul64`);
- new `sign.c`: `ParseSignHash`, `ASN1Skip` (DER DigestInfo); `bn_mont.c`: `BN_mod_inverse_word`
  (inverse of 2^32 mod a word), `BN_MONT_CTX_set_word`, `bn_from_montgomery_words`; `bn_exp.c`:
  `BN_gen_exp_bits` (precomputed strings for e = 3, 17, 65537), `BN_gen_exp_string`;
- `BN_MONT_CTX` fields renamed from their use: +0 `use_word` (set by `BN_MONT_CTX_set_word`),
  +8 `ri` (size of R in words).
Not byte-identical (behaviour checked, `Note:` in the comments): `BN_gen_exp_string` (p/bits
registers swapped; emulated, 4 lines in `emucheck_suite.txt`), `BN_div_recp` (stack slots of `tos`
and `half` swapped, instructions otherwise identical). `BN_mod_exp_mont` stays in
`user/gui_acsign_bn.c` (two slots swapped, already noted).
Tool fixes: `perm_decls.py` finds the end of OpenSSL-style functions (indented closing brace);
`bodyswap.py`'s `find_def` takes the first definition, so for `BN_div` it compared the `#if 0` one
(hence the identical 793 everywhere).

### 2026-10-03 (night) — three stubborn partials fixed from C

- `wm_set_member_mac` (`gui_wm.c`, 144/145): the member MAC compared in the loop must be the array
  element itself (`GUI_WM_MAC(sMembers, aid).v[k]`, a struct lvalue), not a pointer assigned before
  the loop: CW hoists the loop-invariant element address out of the loop in the *lvalue* shape
  (multiply first, then the `sMembers` literal, which reuses the register of the constant 6), while
  `member = sMembers[aid]` materialises the literal first (every pointer / cast / offset form tried
  gives the same). The final store `GUI_WM_MAC(sMembers, aid) = entry` is CSE'd with the hoisted address.
- `BN_div_recp` (`sdk/libcrypto_ossl/bn_recp.c`, 6/6): `volatile int half;`. A volatile local gets its
  stack slot *after* the locals spilled by the register allocator (`tos`), whatever the declaration
  order; the instructions were already identical (the loads/stores of `half` were already on the stack).
  The same trick may apply to `BN_mod_exp_mont` (slots 64/68 swapped, `user/gui_acsign_bn.c`).
- `alarm_message_closed` (`gui_alarm.c`, 11/11): `x ? 0 : 1` (and every `if`/`!x`/`== 0` form) is canonicalised
  by the optimiser (any level >= 1; -O0 gives the original order but breaks the rest of the unit) into
  `!x`, whose blocks come out swapped. A `switch (x) { default: return 0; case FALSE: return 1; }` keeps
  the source block order (default block first) and is byte-exact. The switch needs a plain value: for
  `xfer_send_data_chunk` (`remaining - length > 0 ? FALSE : TRUE`) a switch on the comparison
  materialises the boolean (still open, 3 bytes), same for `net_send_info`.

### 2026-10-03 (night, second pass) — the 16 remaining partials revisited from C

Fixed (byte-exact), with the trick:
- `net_send_info` (`gui_chat_net.c`, 33/33): the `switch (join) { default: kind = NET_JOIN; case FALSE:
  kind = NET_INFO; }` form of alarm_message_closed, through a local `u8 kind` (the direct stores in the cases
  give two `strb`).
- `ctrdg_init_module_info` (`boot_system.c`, 17/17): the Game Pak header copy is a struct of two members
  `head[0x80]` / `tail[]`; the DMA targets `tail`, an address CW cannot derive from the `chb` register
  (the original pools it as a literal), while `chb->moduleID` (+190) is read through the register with
  `CTRDGHeader *const chb`. With a single object every pointer / cast / alias form gave `chb + 0x80`.

Improved, still open (bytes of code that differ, emulation suite re-run and passing):
| Function | Unit | Diff | Notes |
|---|---|---|---|
| `BN_mod_exp_mont` | gui_acsign_bn.c | 2 (was 5) | `volatile int scratchWords` gives it the slot after the hoisted `top * 4` loop temporary; a volatile read is always evaluated at its source position, so `bn_wexpand` is written dmax-first to keep the load order, and only the compare operands differ (`cmp scratch, dmax; bgt` vs `cmp dmax, scratch; blt`). The slot order of the late spills is insensitive to declaration position, type, `register` and address-taken forms. |
| `BN_gen_exp_string` | sdk/libcrypto_ossl/bn_exp.c | 69 (was 289) | the end mark written `*(p--)=hi; *(p--)=hi;` gives the original address arithmetic (`subs r2, r3, #2` / `subs r1, r3, #1`); every instruction is now identical, `p`/`bits` are r2/r1 in the firmware and r1/r2 here (declaration order has no effect at all in this function). |
| `xfer_send_data_chunk` | gui_wm.c | 1 (was 3) | `switch (remaining - length) { default: FALSE; case 0: TRUE; }` keeps the block order but tests equality (`bne` for the original `ble`; the difference is never negative on that path). Every `?:` / if-else / goto / `!` / `^ 1` / `== 0` form is canonicalised with the blocks swapped; a switch on the comparison materialises it. |
| `kbd_draw_key_chars` | gui_keyboard.c | 6 (was 71) | `key` and `x` declared at function level (`key` in r4, `c` spilled, as the original), `half` declared before `first` (slot of `first`), and the named left operand `keyX = keys[first + i].x` (evaluation order of the `x` sum). Left: the slot of `c` (12 in the firmware, after `first`/`half` here); `volatile` on `first`/`half` reorders their loads. |
| `logo_anim_draw_scaled` | boot_screen_cell.c (b56) | 4 (was 19) | both offsets read through `ent` (`ent->ox`, `ent->oy`) give the original ent/oam registers. Left: the registers of `shape` and of the position word in the `attr01` OR, insensitive to association, named operands, definition order and declaration level. |

Unchanged after this pass (variants tried, all equal or worse): `menu_init` (9: the constant 31 and
the `&fwBootWork` base swap registers; chained assignment, a local, hex, u16 temporaries, `& 7`, pointer
to the work, volatile), `language_input` (36: `gui_lang_items` literal before `sLang.sel * 32`; pointer
arithmetic, `&a[i]`, `*(a[i].link + k)`, byte-offset casts, flattened index), `font_find_glyph` (75: a
`ranges` pointer at any position / in the loop only / in the return only / an element pointer),
`agb_logo_is_valid` (44: the hoisted `(u16)(mask ^ 3)` of entry 77; a function-level `all` mask folds the
XOR into a literal, `mask77` hoisted by hand too; not a level effect, -O1..-O4 same or worse),
`logo_anim_interpolate` (161: declaration orders, element pointer, pointer arithmetic, second counter, count
local), `__clear` (1 instruction, not retried), `log_draw_names`, `log_init_screen`, `acsign_sha1_block`
(not retried). Tools of this pass in the scratchpad: `diffvar.py` (apply one `subtry` variant, print
`asmdiff`, restore) and the `v_*.py` variant files.

## 2026-10-04: three medium functions tried by Sonnet agents

- **`agb_logo_is_valid` solved** (boot_agb.c): indexed access `(logo[i] & mask) != rom[i]` instead of
  `*logo` / `*rom` with `rom++; logo++;`: with the pointer increments mwccarm hoisted only the first
  mask constant; with the indexes it hoists the `0xFFFF ^ 3` of entry 77 too, as the original.
- `font_find_glyph` (75, unchanged): only the early return differs: the original keeps the hoisted
  `font->ranges` in r2 across the return, ours reloads it from the stack (~60 variants: declaration
  orders, loop forms, return associations, `ranges` locals, casts).
- `language_input` (36, unchanged): the literal is `&gui_lang_items[0].link[k]` (link at +0x10); the
  original loads it before `sLang.sel * 32`, every equivalent address form (~45) is normalised to the
  other order. Untried: another declaration / type of `LangItem.link`.

## 2026-10-04: remaining functions set aside as partial

Decision: the 11 functions that are still not byte-exact are **accepted as partial** and set aside.
`tools/match/emusuite.py` (tests in `tools/match/emucheck_suite.txt`) shows the same behaviour as the
original for all of them (0 failing test); only register allocation / scheduling / literal order differ.
Their Ghidra plates carry a `PARTIAL: <source>, N bytes differ; same behaviour ... [partial]` line
(rows in `tools/match/objsnap/partial_arm9boot.tsv` / `partial_arm9gui.tsv`).

| Part | Function | Bytes differing |
|---|---|---|
| ARM9 boot | `font_find_glyph` | 79 |
| ARM9 boot | `__clear` | 22 |
| ARM9 boot | `logo_anim_draw_scaled`, `logo_anim_interpolate` (marked earlier) | see above |
| ARM9 GUI | `language_input` | 36 |
| ARM9 GUI | `kbd_draw_key_chars` | 6 |
| ARM9 GUI | `log_draw_names` | 137 |
| ARM9 GUI | `log_init_screen` | 390 |
| ARM9 GUI | `xfer_send_data_chunk` | 1 |
| ARM9 GUI | `BN_mod_exp_mont` | 2 |
| ARM9 GUI | `acsign_sha1_block` | 781 |
