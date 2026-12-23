# Session handoff — matching reconstruction of the DS firmware (phase 1)

Read this first in a fresh session. It captures the working method, the tools, the token rules
and the exact next steps. Chat with the user is in French; every project artifact is in English.

## 00. Current work (2026-10-05): clean-room behaviour specification — done

Phase 1 is closed: every function is MATCH, SDK-exact or PARTIAL; the 11 partials have the same
behaviour as the original (emulation suite, 0 failing) and are set aside (`docs/method/partial_matches.md`,
last section). The **behaviour specification** is complete in `kameware/docs/spec/` (index
`kameware/docs/spec/README.md`, 11 chapters, ~10 000 lines, English, no code from the firmware or the SDKs,
`Original: name @ 0xADDR` traceability, *(inferred)* marks, "Notes for the reimplementation" and
"Open points" at the end of each chapter). Written 2026-10-04 by one agent per chapter from the
phase-1 sources, the dumps and Ghidra, then checked for copied code.
It supersedes `docs/legacy/firmware_format.md` (wrong Huffman format, CRC rules and user-settings offsets
from 0x52: spec 02 §2.11) and `docs/legacy/arm9gui_analysis.md` (old base and names); both carry a banner.
Follow-ups done 2026-10-05: `tools/fw_extract` CRC checks fixed (crc16 takes the initial value;
header CRCs over the decompressed parts with init 0xFFFF; WiFi block and AP slots init 0; settings
init 0xFFFF): all 9 CRCs OK on FWA41808. ARM7 clean-room fixes from spec 03 §3.21 / 05 §13 /
09 §9.13 in `src/arm7` (PXI callback-ready mask at 0x027FFF8C, lock IDs, IF clear in
boot_Arm7Finalize, PM bits, wifi_* heap swap and misnamed functions, arm7boot.sym.txt regenerated).
ARM7 build: 19 objects, 0 warnings. Remaining ARM7 TODOs (spec too thin): WlIntrTxEndTask,
WlIntrRxEndTask, WlIntrMpEndTask, TakeoutRxFrame; timer-1 alarm service (PAD_InitXYButton samples
once); CTRDG_Init body; crt0 stacks; WStart per-mode IMR/BUF_SELECT/DS_MASK still DAT_ externs.
Assumption to check: lock bitmap at 0x027FFFB8 read MSB first (os_lock.c).
Spec chapter 12 (2026-10-06): the 7 Nintendo versions (DS fw1–fw5, DS Lite fw6–v7) projected with `tools/variants/` (outputs in `../dump/variants/`); DS vs DS Lite differences, RF types 2/3. Consistency review of 01–11: `docs/analysis/spec_work/review_2026-10-06.md`.
Open points (2026-10-07): `docs/analysis/spec_work/open_points.md` — 60 ids, all code-readable points settled (results in `op_results_{A,B,C}.md`); 21 left: 11 emulator (E), 4 hardware (H, incl. the only blocking one OP-51 = PMIC register 4 on a DS phat), 6 missing dumps (D). Ghidra to do: create functions 0x02330800 and 0x02330864 in arm9boot (Slot-2 handshake routine, OP-01).
Phase-2 scope: `kameware/docs/design/feature_catalogue.md` (decisions of 2026-10-06: strict parity first, core/UI separation with a modular UI, return to the menu, splash option, unsigned Download Play, Japanese, DS phat, SD access on flash cartridges with DSpico first).
Next: settle the open points of each chapter on an emulator (melonDS/no$gba with the original
firmware + BIOS) or hardware (bench: `tools/emu/`, results `kameware/docs/spec/emulator_tests.md`); `fw_pack` done 2026-10-06 (`tools/fw_pack/`, repacked FWA41808 boots in melonDS); then phase-2 implementation
from the spec.

**Phase-1 wrap-up (2026-10-10)**:
- `src/match` self-contained for headers: every SDK header used is in `src/match/sdk_include/`
  (`tools/match/vendor_headers.py`, 646 files); `check.py` no longer reads the SDK include trees
  (only the compiler + licence stay in `NIOUFW_SDKDIR`). Version guards `#if SDK_VERSION_MAJOR` /
  `NIOUFW_*` resolved to the firmware branch (`tools/match/resolve_guards.py`: 507 resolved, 47 left
  in dead code or unit-dependent `wm.h`/`wm_sp.h`). Proof: objsnap fingerprints of all 422 compiling
  units (sdk + user) unchanged; the 5 units that do not compile are stray copies in no MANIFEST.
- Link audit (`tools/match/link_audit.py`, explained in `src/match/README.md`): `check.py` never
  links, so `extern` callees defined in the other segment (veneers), firmware variables declared by
  address, CW runtime / SVC objects and per-part duplicate SDK copies are what a byte-identical
  relink would still need (LCF per program). Not started.
- Misleading names renamed (sources, TSVs, spec; objects unchanged, `check.py` OK):
  `led_*` → `rumble_pattern_*` (`boot_led.c` → `boot_rumble_pattern.c`), `name_*` → `logo_*`
  (`boot_nick.c` → `boot_logo.c`, data `fwLogo*`, `fwCardLogo`), `Wl_InitRfRegsFromCal` →
  `Wl_WakeUpRf`, `Wl_EnableRf` → `Wl_ShutdownRf` (also in `src/arm7`). Table:
  `tools/match/objsnap/renames_2026-10-10.tsv`.
- Placeholder names gone from `src/` (2026-10-10): `tools/progress/rename_legacy.py` renamed every
  function of the old raw decompilations (`src/legacy/arm9/source/arm9{boot,gui}_decomp.c`,
  `src/legacy/arm7gui/arm7gui_decomp.c`: 2004 functions, old bases converted, `xxx_func_N`/`FUN_`/`sub_`
  and wrong early guesses such as `menu_compute` = `gui_vblank_intr`, `sys_util_9` = veneer to
  `boot_SetStatusFlag`) and of the first reconstructions built from them (`src/legacy/arm9/source/*.c`,
  `src/legacy/arm7gui/gui_*.c`; there only placeholders and `name @ 0xOLD` references, by address).
  Veneers are decoded from the binaries; old-analysis fragments become `<function>_part_<offset>`.
  `tools/progress/rename_arm7boot_refs.py` did the same for `src/arm7/boot`; `name_ext_veneers.py`
  named the 79 `thunk_EXT_FUN_*` veneers of the TSVs (`thunk_gui_Startup`...). Report:
  `tools/progress/rename_legacy_report.txt`. src/arm7 and src/arm9 still compile (comments only in
  built files).
- Legacy archived (2026-10-10): `src/legacy/` (old ARM9 GUI reconstruction, raw decompilations,
  first ARM7 GUI reconstruction, libnds Makefile, postprocess/rename_vars) and `docs/legacy/`
  (firmware_format, arm9gui_analysis, arm7_firmware); references rewritten; gen_status ignores legacy.
- **ARM7 relink in progress**: `docs/method/link/arm7_link_plan.md` (findings, mwldarm pitfalls, status).
  `python tools/match/relink.py --program arm7` links the whole ARM7 program (images produced);
  blocking point: the firmware has one veneer per call site, every available mwldarm shares them
  (decision pending: explicit stubs + relocation retargeting, or accept a non-identical layout).
  The relink found reconstruction errors invisible to check.py (wrong callees, misnamed Ghidra
  duplicates) — fixed: os_thread.c, boot_main.c, snd_main.c, boot_wlcal.c, TSV names.
- **Ghidra TODO (MCP was not connected)**: run `tools/ghidra_scripts/RenameDoc.java` with
  `tools/match/objsnap/rename_arm9boot.tsv` (arm9boot), `rename_arm7boot.tsv` (arm7boot_rebased) and
  `rename_arm7gui.tsv` (arm7gui), then re-export (MarkExport/ExportFuncs) and `gen_status.py`; create
  the functions missing from the programs (`MISSING_IN_GHIDRA` in rename_legacy.py):
  `slot2_device_identify` 0x02330800 and `slot2_device_handshake` 0x02330864 in arm9boot (ITCM
  routine, OP-01), `GetHeapBufNextAdrs` 0x037FB754 in arm7boot. Also: Ghidra sizes are sometimes too
  short (`WSetWepKey` 0x02306738 stops at its first call, the body runs to 0x02306784).

## 0. Readability pass (renaming, started 2026-10-03, `docs/prompts/prompt_renaming.md`)

Tools (all name-independent, nothing may change a generated byte):
- `tools/match/objsnap.py save|cmp --part P [units]`: fingerprint of every compiled unit (sections +
  relocations, symbols by rank, so consistent renames keep it). Snapshot taken before the pass in
  `tools/match/objsnap/<part>.json`; run `cmp` after every step (stronger than the OK counts).
- `tools/match/rename_funcs.py table.tsv` (part, addr, old, new, description): sources of both parts
  of the processor + export TSV + docs; writes `tools/match/objsnap/rename_<part>.tsv` for
  `tools/ghidra_scripts/RenameDoc.java` (renames, un-thunks, sets a `Role:` plate line).
- `tools/match/rename_locals.py spec.txt`: scoped renames (`[function]` / `[*]`, `.field` = member
  accesses only). `tools/match/scan_names.py FILES` lists the short / generic locals to rename.
- `tools/match/rename_fields.py --parts P,Q spec.txt` (header STRUCT old new comment): renames a
  field in its structure, then fixes exactly the accesses mwccarm rejects (caret column), so generic
  names shared by several structures (`w0`, `f8`) are safe.
- `tools/match/sync_protos.py DIRS`: copies parameter names of definitions into prototypes.
- `tools/match/add_descriptions.py tables --dirs DIRS`: fills missing `Description:` header lines.
- Never `python -` (hangs); several files are CRLF (the tools keep the line endings).

Done: **ARM9 boot** (lot 1, done first because the GUI calls ~150 boot functions): all 373 `FUN_`
and misleading names renamed in Ghidra + sources (`obj_*`, `label_*`, `font_*`, `canvas_*`,
`input_*`, `touch_*`, `bar_*`, `popup_*`, `top_*`/`page_*`/`alarm_view_*`/`calendar_*`/
`status_bar_*`/`user_list_*` = upper screen, `menu_*`/`startup_*`/`logo_anim_*` = boot menu,
`mode_*`/`alarm_*`, `boot_*`, `card_*`, `agb_*`, `settings_*`, `nvram_*`, `power_*`, `led_*`,
`rumble_*`, `snd_*`, `msg_*`, `date_*`); locals renamed; `FWBootInfo`, `FWMenuFlags`/`FWModeFlags`
(ex-`FWBootFlags`), `FWBootWork`, `FWModeWork`, `FWTouch*`, `FWItemParam`, `FWAlarmView` (ex-
`FWObj68`) fields named; `FW_STATUS_*` (boot status bits shared with the ARM7) and `FW_TOUCH_*`
macros. check.py OK counts and fingerprints unchanged.
**ARM9 GUI** (lot 2, 2026-10-04): every `FUN_` and misleading name renamed (493 functions): screen
callbacks `screenN_<screen>_{init,enter,run,leave}` (the old update / get_next / teardown were the
enter animation / main step / leave animation; screens: 1 menu, 2 agb_lcd, 4 language, 5 color,
6 touch_calib, 7 nickname, 8 message, 9 alarm, 10 time, 11 date, 12 birthday, 13 startup_mode,
14 setup_start, 15 setup_intro), `menu_*`, `agblcd_*`, `language_*`, `color_*` (ex-theme),
`calib_state_*`, `guide_*` (ex-dslite: setup guide on the main screen), `kbd_*`, `text_*`/`textbuf_*`,
`repeat_*` (ex-anim), `slide_*`/`arrow_*`, `melody_*`, `gui_heap_*`; PictoChat `chat_*`, `rooms_*`,
`board_*`, `log_*`, `name_cache_*`, `members_*`, `pen_sound_*`, `room_*`, `net_*`; Download Play
`dl_*`, `gamelist_*` (ex-render_*). Locals, statics and struct types renamed (GuideItem, ColorWork,
...). OK counts and fingerprints unchanged.
**Data symbols** (2026-10-04, `tools/match/rename_data.py table.tsv`): every symbol named by its
address renamed, and the boot / GUI names of one object unified (one link): `gui_<screen>_rects`,
`gui_<screen>_cell_tbl`, `gui_<screen>_texts`, `gui_*_chr` / `_scr` / `_pltt`, `gui_obj_cells`,
`gui_logo_cells`, `gui_chat_obj_cells`, `gui_font<n>_glyphs` / `_codes`, `gui_msg_<lang>`,
`gui_warning_texts_<lang>` / `gui_warning_cell_tbl_<lang>`, `gui_kbd_chars_<page>`, `gui_sound_archive`;
boot image: `fwGuiCode`, `fwGuiBssStart`, `fwFinalBootCode`, `fw*Backdrop`. Extern declarations are
one per line with the address in a comment, so `extract_gui_data.py` now finds 135 cut points (was
107; multi-declarator lines hid some) and every blob of `src/match/arm9gui/data` has a real name.
`GUI_SHARED_027FF864` was `FWBootParts.settingsBad` (`FW_BOOT_SETTINGS_BAD`).
**ARM7** (lot 3, 2026-10-04): the 6 user units already had meaningful names; locals renamed,
`FW_STATUS_*` names aligned with the ARM9 ones (0x1000 = GUI code parts 3-4 loaded, 0x2000 = GUI
data part 5 loaded), `boot_LoadGuiPart` -> `boot_LoadGuiData`, `boot_LoadArm9Parts` ->
`boot_LoadGuiCode`. OK counts and fingerprints unchanged.
**Types and headers** (2026-10-04, points 2-6): `FWBootWork.mode` is a real `FWModeWork`; `FWLabel`,
OAM / cell / text table types moved to `fw_boot9.h` (`boot_obj.h` / `boot_label.h` are thin); label
fields typed `FWLabel`; `FWTouchObj` starts with an `FWTouch`; `FWRect` uses `FWCoord` (ex-`FWPos` /
`GUIPos` removed); data tables typed (`FWRectTable`, `FWCellTbl`, `FWTextTable`, `FWCellData`).
**`fw_boot_api.h` / `gui_api.h`** are generated by `tools/match/gen_api_header.py` from the
definitions (real types) and replace the extern declarations of the units (`--prune`); functions
with unit-local types are listed in `tools/match/objsnap/api_skip_<part>.txt`. Regenerate both after
changing a definition. Known caller / definition mismatches of the original source kept as
declarations: `label_set_item` / `label_add_item` (u16 in the boot, int in the GUI: `gui9.h`),
`settings_copy_message` (void, but the GUI uses the pointer left in r0). Bonus: with the real
prototype `msg_set_language` gets its argument and **`menu_init` became byte-exact** (marked in
Ghidra). Codegen trap: a cell table declared as a structure object makes CW fold `+8` into the
literal (`boot_screen_cell.c` keeps a `u8[]` declaration). ARM7: `boot_*` names for the firmware
functions (`boot_ReadFirmwareFlash`, `boot_PostNvramCommand`...), load macros named after parts 3-5,
`FW_STATUS_ARM7_GUI_STARTED` (0x40000000, set by the ARM7 GUI).
Possible follow-ups: harmonise the mixed naming styles of the ARM7 unit (`calc_NextCRC`,
`firmware_flash_read`, `Nvram_*`); FWBootWork could hold a real `FWModeWork` member instead of the
split byte arrays (check with objsnap). The user's `C:\Users\Alexis\ghidra_scripts` contains 5
broken scripts that make every `run_ghidra_script` output long. Left in the boot: `FUN_01ff8084`
(ITCM code, not in the image).

## 1. Where we are (2026-09-20)

- **Update 2026-10-02**: 52.9 % byte-exact overall; ARM7 boot 99.0 % (only the 76 linker veneers
  left), ARM7 GUI 90.4 % (WM back-ported to the Sept. 2004 ipl_branch WM, WL table-called functions
  back-ported, lots 43-47 in `tools/progress/plates_en/`), ARM9 boot 38.8 %, ARM9 GUI 16.7 %.
  ARM7 GUI left: ~90 firmware USER functions, the 2 WL diagnostic functions (0x037FE8B0/0x037FE9E8),
  `SetupPeriodicTimeOut` (partial), the WM request table and API ID enum (see `partial_matches.md`).
  **ARM7 = one program, two load segments (2026-10-02)**: Part 2 in WRAM (0x037FA800) and Part 4 in
  main memory (**0x02300200**), linked together. The 76 ARM7 boot "veneers" (38 Thumb+ARM pairs) target
  Part 4 functions, and the 319 Part 4 veneers target Part 2 (renamed `thunk_<boot name>`, plate
  `[veneer]`); `gen_status.py` follows them across parts (`CROSS`) and excludes those whose target is
  exact. To relink identically, link both parts in ONE link (LCF with a WRAM and a main-memory
  segment); the veneers then regenerate, no source needed. The `arm7gui.bin` Ghidra program was moved
  to 0x02300200; tools converted (`check.py`, `gen_status.py`, `sdkmatch.py`, `object_pass.py`,
  `gen_hw_regmap.py`, `annotate_dats.py`, MANIFEST, lots, `matches.txt`, `Original:` lines). Older ARM7
  GUI addresses in docs/comments: subtract 0x014F7E00. The phase-2 files `src/legacy/arm7gui/*` still name
  callees `sub_037Fxxxx` with the old base (only their `Original:` lines were converted).
  **ARM7 boot and ARM7 GUI: 100 % byte-exact (2026-10-02)**, see `partial_matches.md`. Next: link
  phase for the ARM7 program (one link, reverse function order per unit, WRAM/main-memory sections),
  then ARM9 boot (38.8 %) and ARM9 GUI.
  How the ARM7 firmware works (with the BIOS): `docs/legacy/arm7_firmware.md`. Next session: start from
  `docs/prompts/arm9_continuation_prompt.md` (rebase of the ARM9 boot to 0x02320000 first).
  **ARM9 boot rebased to 0x02320000 (2026-10-02)**: Ghidra block moved (-0x1450); 273 references built
  from absolute values (pointers, `ldr rX,=f; bx rX` tail calls) were re-targeted to the real addresses,
  the 6 thunks re-targeted and renamed `thunk_<target>` (`thunk_decompress_and_load`,
  `thunk_NNS_SndMain`, `thunk_OS_UnlockCartridge`, `thunk_OS_UnlockCard`, `thunk_PXI_InitFifo`,
  `thunk_FUN_023220f0`), 8 bogus functions created by the wrong base removed (7 split bodies merged back,
  a Thumb `bl` at 0x02320C9E decoded as ARM), `NNS_SndHandleInit`/`NNS_SndPlayerStopSeq` found
  (0x0232A1F4/0x0232A1FC, exact). check.py OK/DIFF identical before/after (367/27). Data converted by
  `rebase_part.py`; older ARM9 boot addresses in free text: subtract 0x1450. The GUI holds 13 `ldr r3,=f; bx r3` tail calls into the boot (absolute, base independent).
  **ARM9 GUI rebased to 0x02358B20 (2026-10-02; was 0x02000000)**: the boot decompresses Part 3 from
  0x022C0000 to 0x02358B20 (`FUN_02328720(0x02358B20, 0x022C0000)`), GUI BSS starts at 0x02373AA0
  (= base + image size 0x1AF80); with this base 64 literal pointers land on GUI function starts (3 with
  0x02000000) and 2336/2346 `bl` leaving the image land on ARM9 boot function starts. ARM9 boot + GUI
  are **one link** (CROSS pair in `gen_status.py`). 1164 data references from literal words were added
  in Ghidra after the move. check.py OK/DIFF identical before/after (34/10). Older ARM9 GUI addresses
  in free text (docs/legacy/arm9gui_analysis.md, decomp files): add 0x358B20.

- Toolchain identified and calibrated: **mwccarm 1.2/base** (`sdk/mwccarm/1.2/base`, "Version 2.0
  build 72"), **NitroSDK 2.0 era libraries** (RC1/RC2, autumn 2004: older than the 2.0 RC3 patch of
  2004-12-10 for `OS_CreateThread`), Thumb libs, FINALROM, `-DSDK_SMALL_BUILD`. Flags per part are
  encoded in `tools/match/check.py` (`PARTS`). Details: `docs/method/toolchain_identification.md`.
- SDK trees in `sdk/`: `NITRO SDK v2.0RC3` and `NitroSDK-2_2a-050826` (sources + ARM9 libs, no ARM7
  `_sp` sources), `NitroSDK-2.2` (libs), 3.0, 3.2 (only ARM7 sources), 1.0 (oldest headers), 4.2.
  Source preference: 2.0 RC3 > 2.2a > 3.x, unit by unit, judged by `check.py`.
- Progress (bytes of code, all 2 723 Ghidra functions of the 4 parts, 2026-09-24): **29.5 % byte-exact**,
  49 % identified, 22 % unknown. Per part: ARM7 boot 54.8 %, ARM7 GUI 42.9 %, ARM9 boot 20.8 %,
  ARM9 GUI 16.1 %. Bars: `docs/progress.md` (+ `docs/progress.svg` in the README).
- Ghidra project `reversingFW` (MCP `http://127.0.0.1:8089`), programs: `arm7boot_rebased.bin`
  @0x037FA800, `arm7gui.bin` @**0x02300200** (main memory run address, rebased 2026-10-02; was 0x037F8000), `arm9boot.bin` @**0x02320000** (real base, rebased 2026-10-02; was 0x02321450), `arm9gui.bin` @**0x02358B20** (run address, rebased 2026-10-02; was 0x02000000).
  Ghidra is the reference: names + plate comments with markers `[sdkmatch`, `[match]`, `[partial]`,
  `[fuzzy]`, `[fuzzy-hint]`, `[srcref]`, `[decompimport]`, `[sdkid`.
- Source tree: `src/match/<part>/sdk/<lib>/*.c` (SDK sources copied, some hand-adapted with a
  leading `/* nioufw: ... */` note, never overwritten), `src/match/<part>/sdk/include/` (private SDK
  headers, `wl/` for Marionea), `src/match/<part>/user/*.c` (firmware-specific code, NitroSDK style).
  User units (ARM7 boot): `boot_load.c` (13 exact, `boot_Arm7Finalize` partial), `boot_main.c`
  (`NitroSpMain`, ex-`arm7_main`), `boot_wlcal.c` (13 exact: WiFi calibration + RF/BBP accessors).
- **SDK 2.x headers (2026-09-20)**: the firmware OS is pre-3.0. A private `nitro/version.h`
  (`SDK_VERSION_MAJOR 2`) in `src/match/{arm7boot,arm7gui,arm9boot,arm9gui}/sdk/include/nitro/`
  selects the old thread system in the 3.x sources. The private `version.h` is now **2.0 RC2**
  (`SDK_VERSION_NUMBER(2, 0, 20200)`): RC3-only code is guarded with
  `#if SDK_CURRENT_VERSION_NUMBER >= SDK_VERSION_NUMBER(2, 0, 20301)`. State 2026-09-23 (sweeps):
  arm7boot 246 OK / 42 DIFF, arm7gui 216 / 17, arm9boot 190 / 20, arm9gui 32 / 5.
  Details in `docs/method/partial_matches.md`.
  Batch marked in Ghidra on 2026-09-20 (68 MATCH plates; `[partial]`/`[fuzzy]` markers of those functions
  neutralised to `[was-partial]`/`[fuzzy-confirmed]` because `gen_status.py` gives them priority;
  `ClearPeriodicTimeOut` demoted to `[partial]`). Marking = inline Java through `run_script_inline`.
- Open items: `docs/method/partial_matches.md` (3 partial functions + the per-unit DIFF tables).

## 2. The method (cheapest first)

1. **Never decompile what has a source.** Search `sdk/` first (`tools/sdk_match/matches.txt`,
   `src/match/<part>/sdk/MANIFEST.tsv`, grep the SDK sources). The SDK-exact route is now
   exhausted: every remaining SDK function needs an *older-version adaptation*.
2. **Recompile, compare, iterate**: `python tools/match/check.py --part <part> <unit.c> [--asm]`
   compiles with the right flags and compares every function with the firmware bytes at its Ghidra
   address (code and literal pool separately, relocated words masked). `OK` = byte-exact. Names in C
   must equal the Ghidra names (export TSVs in `tools/progress/`).
3. **Adapt structure by structure, not function by function**: the DIFFs come from a few older
   structures (`OSAlarm` +0x20, arena table `hi[]` then `lo[]`, sound channels, WL). Fixing a
   structure/header fixes every function that uses it, in every part. First look for a **version
   switch** in the 3.x headers (`#if SDK_VERSION_MAJOR`, `#ifdef SDK_THREAD_INFINITY`) and for the
   old layout in `sdk/NitroSDK-1_0-040416/include`; then override the header privately under
   `src/match/<part>/sdk/include/nitro/`. Validate with `tools/match/sweep_part.py` before/after.
4. **User code by original unit** (contiguous address range), in NitroSDK style, SDK headers first
   (`HW_*`, `reg_*`, `SVC_CpuClearFast`, `OS_SetIrqCheckFlag`...), constants only with an `FW_` macro.
   Rules: `src/match/README.md`.
5. **Mark, save, export, regenerate** after each batch: MATCH/PARTIAL plate comments in Ghidra
   (`tools/ghidra_scripts/*.java` via MCP `run_script_inline`), `save_program`, `ExportFuncs.java`
   → `tools/progress/ghidra_funcs_<part>.tsv`, `python tools/progress/gen_status.py`.
6. **Batches of 5, shown to the user before marking** (the user validates).

## 3. Compiler lessons (mwccarm 1.2, -O4 -opt space Thumb)

- `-opt space` on ARM7, `-opt speed` on ARM9; `-gccinc`; `-DSDK_SMALL_BUILD` on both processors; std headers from
  `tools/sdk_match/cw_sweep/stubs` (`MWCIncludes`); licence `LM_LICENSE_FILE`.
- Literal-pool order = order of first materialisation: a relocated **symbol** is loaded before a
  global dereference; a constant address arithmetic (`base + 8`) is folded into a second literal
  unless reached through a **struct pointer variable**.
- `SVC_CpuClearFast(0, dst, size)` explains every "zero on the stack + SVC_CpuSetFast" pattern.
- Comparison direction shows in `cmp` operand order (`end > lo` vs `lo < end`), loop bound in the
  compare immediate (`i <= 3` → `cmp #3; ble`).
- Globals accessed directly vs through a local pointer change register numbering (r4/r5) and the
  hoisting order; an unused re-read after a call means a non-volatile global.
- `static inline` helpers are inlined; make a helper a plain function to keep the `bl`.
- Ghidra's function size may include the pool: `check.py` tolerates a shorter object (< 8 bytes).
- ARM-mode code calling a Thumb function: the linker turns the compiler's `bl` into `blx`;
  `check.py` masks the whole word (`mask_blx`, 2026-09-23).
- A unit can pull other SDK headers first with `/* nioufw-include: <dir relative to sdk/> */` in its
  first lines (used by `snd_exchannel.c` for the 2.0 RC3 headers).

## 4. Token rules that worked

- Scripts do the loops: one tool call per batch, never one call per function. Variants of a C
  formulation are tested in one Python harness call (`compile_unit` + masked compare), not one
  check per variant.
- Read Ghidra disassembly/decompilation only after a `check.py` failure, and only the failing
  function. Read literal pools with one `read_memory` per pool, or better, resolve them in a script.
- `sdk_pass.py` (compile once per processor, search by bytes in both parts) replaces per-part,
  per-function work; `fuzzy_id.py` names FUN_ functions in seconds; `collect_sdk_matches.py`
  measures a part in one run.
- Ghidra script args must not contain spaces (the MCP splits them); use `_` and replace in Java.
- Bash heredocs with backslashes break: write Python helpers with the Write tool, then run them.
- Keep replies short; the numbers live in `docs/progress.md`; do not restate them.
- Do not spawn sub-agents for user code: the quality comes from accumulated conventions.

## 5. Tools (all under `tools/`)

| Tool | Purpose |
|---|---|
| `match/emucheck.py --part <p> UNIT.c FUNC [--args ...]` | behavioural check by emulation (Unicorn): the compiled function (relocations resolved from the firmware function) and the firmware function run from the same state with the same random arguments; return registers and all memory outside the stack must match. Options `--via CALLER` (redirect FUNC inside a real caller), `--pre`, `--stub`, `--set/--rand/--rint`; crt0 autoload, BIOS SWIs and immediate DMA emulated |
| `match/emusuite.py` | runs `match/emucheck_suite.txt` (one emucheck test per line: the non-exact ARM9 functions) |
| `match/osslsweep.py out.tsv` | compiles the `crypto/bn` files of every `sdk/openssl-*` / `sdk/ssleay-*` tree against the NitroCrypto configuration and compares each function with the ARM9 GUI firmware |
| `match/arsweep.py --part <p> [--min 8] [--out dir]` | sweep every non-exact function (FUN_, USER, SDK-name, FUZZY) against every symbol of every SDK archive (.a) and linked ELF (.nef/.axf/.elf), BL masked, code part; identical shapes give several candidates (tell them apart by callees / pools) |
| `match/dwarf_struct.py <nef> STRUCT...` | structure layouts (offsets, types) from the DWARF of an SDK component (.nef): old SDK layouts (2.0RC3 mongoose = WM ARM7, ferret = OS/SND/SPI ARM7) |
| `match/refdis.py <nef> NAME --part p --addr A --size N` | reference function (symbol-only .nef + .sbin, or ELF) disassembled next to the firmware one: guide for hand back-ports |
| `match/trybody.py <part> <unit.c> FUNC <variants.c> A,B,...` | try several source variants of one function (blocks `//== NAME`), report check.py per variant; the unit is restored |
| `progress/rebase_part.py --part p --old A --new B --image bin [--dry-run]` | convert the stored addresses of a part (MANIFEST, lots, matches.txt, `Original:` lines) after a Ghidra rebase |
| `match/check.py` | compile one unit, compare with the firmware, `--asm` diff. Unit directives (first 2000 chars): `nioufw-include:` (dir under SDKDIR), `nioufw-include-local:` (dir relative to the unit, searched first), `nioufw-cc:` (other compiler), `nioufw-proc:`; env `NIOUFW_CC`, `NIOUFW_FLAGS` (extra options, for experiments) |
| `match/sdk_pass.py --out <dir>` | global SDK pass, byte search, TSV for `ApplyMatch.java` |
| `match/collect_sdk_matches.py --part <p> --out <tsv>` | OK/DIFF count of the copied SDK units of a part + TSV of the new MATCH plates |
| `match/sweep_part.py --part <p> --out <tsv>` | one status line per SDK function of a part; diff two sweeps around a header change |
| `match/sweep_wl_version.py <out.tsv>` | compile every Marionea WL version of the 3.2 add-ins against the ARM7 parts (found 2.60) |
| `match/elf_runtime.py --part <p> NAME@ADDR:SIZE...` | compare runtime functions with the copies linked in the SDK .nef executables (BL masked) |
| `match/harness.py` | `run()`/`asm()` helpers for ad-hoc variant sweeps (extra compiler options, other SDK headers) |
| `match/locate.py --part <p> <unit.c>... [--tsv out] [--diff NAME@ADDR]` | find the compiled functions check.py cannot place (static or hand-named in Ghidra) by byte search; `--tsv` writes ApplyMatch rows; `--diff` compares one function with any firmware address. Beware of tiny identical functions: check the neighbours before marking |
| `match/swap_func.py --part <p> <unit.c> <other.c> FUNC ADDR` | compile the unit with FUNC taken from another source version (e.g. an older Marionea) and diff it |
| `sdk_match/object_pass.py --out <dir>` | whole-object identification: a library code section found once in a part names all its functions, tiny ones included (SVC stubs) |
| `sdk_match/gen_matches.py --out <dir>` | from `sdkmatch_details.json`: per-part TSV of the functions identified by the prebuilt libs and not yet marked (twins and name-elsewhere skipped) for `ApplySdkAnnot.java` |
| `match/fuzzy_id.py --out <dir>` | name FUN_ by instruction skeleton; filter to rename/hint, then `ApplyFuzzy.java` |
| `sdk_match/sdkmatch.py`, `copy_sources.py`, `copy_units_for_fuzzy.py` | identification against prebuilt libs, source copies + manifests |
| `sdk_match/cw_sweep/sweep.py`, `broad_sweep.py` | compiler-version sweeps (done) |
| `progress/gen_status.py` | `docs/progress.md` + `docs/progress.svg`; linker veneers whose decoded target is byte-exact in the same part get status VENEER and leave every count (2026-10-01) |
| `ghidra_scripts/ExportFuncs.java`, `ApplyMatch.java`, `ApplyFuzzy.java`, `ApplySdkAnnot.java`, `ApplyNames.java`, `AppendPlate.java` | Ghidra side (run through MCP `run_script_inline`, `program` argument mandatory) |
| `objdiff/objdiff-cli.exe` | optional object diff |

## 6. Next steps, in order of return

1. Batch 2 marked on 2026-09-20 (user validation): 171 functions = `sdk_pass.py` 132 (arm7boot 32,
   arm7gui 83, arm9boot 17) as `[match]` + `gen_matches.py` 39 (arm9boot 32, arm9gui 7) as `[sdkmatch`.
   Excluded on purpose (doubtful twins, still to check by reading): `WlIntrTxBeaconTask` 0x037FCDE8
   (Ghidra `Wl_RxNotifyArm9`) and `CheckKeyTxEnd` 0x037FCD9C (`Wl_RxCheckPending`) in arm7boot.
   `WlIntrRfWakeup` 0x037FEC3C (arm7gui) is a label only: Ghidra merged it into another function.
   Marking = inline `MarkBatch` Java (create/rename/comment + `[partial]`/`[fuzzy]` neutralised), see
   the 2026-09-20 session. Next pass: `sdk_pass.py --out <dir>` and `gen_matches.py --out <dir>`
   again after every source adaptation (both skip what is already marked).
2. Done 2026-09-23 (batch 3, applied in Ghidra the same evening): `OS_CreateAlarm`, `OS_InitArena`,
   `OS_InitArenaHiAndLo` exact (`os_arena.c` = 2.0 RC3 source), 5 arena accessors renamed (Lo/Hi were
   swapped), `snd_channel.c` 9/9; 225 French plate comments rewritten in English (`ApplyPlates.java`,
   `tools/progress/plates_en/`); byte-search batch applied (arm7boot 8, arm7gui 8, arm9boot 5).
   Still excluded on purpose: `CheckKeyTxEnd` 0x037FCD9C and `WlIntrTxBeaconTask` 0x037FCDE8 (doubtful
   twins, `sdk_pass.py` keeps listing them). `WlIntrRfWakeup` 0x037FEC3C is a label inside another function.
2b. Done 2026-09-24 (ARM7 boot focus): crt0 (`_start`, `do_autoload`, `_start_AutoloadDoneCallback`,
   `detect_main_memory_size`, `NitroSpStartUp`) from the 3.2 crt0 in its older form; `NitroSpMain`
   (ex-`arm7_main`) and the WiFi calibration unit; `_fp_init`/`__call_static_initializers` named from
   the crt0 call slots; the 25 SVC stubs (`libsubpsyscall.a`, whole object); the NVRAM instructions
   (`SPI_Wait` of the older SDK waits with `SVC_WaitByLoop(1)`); `WStart` and 5 `WlIntr*` functions once
   `WL_MAN` has **no `KeyAlarm`** (both ARM7 parts; +11 in the ARM7 GUI). The two twins excluded on
   2026-09-20 (`CheckKeyTxEnd`, `WlIntrTxBeaconTask`) were verified against the Marionea source and marked.
2c. Done 2026-09-24 (continued): RTC `control.c` 7/7, TP 8/8, PM 5 (+`PMi_DoSleep` from a new
   `pm_sleep.c` copy), `NVRAM_AnalyzeCommand`, `PXI_InitFifo` (Ghidra had it as `PXI_Init`),
   `OS_Terminate`, `OS_SpinWait`, `OS_IsAlarmAvailable`/`OS_IsVAlarmAvailable`, `OS_InitMutex`, the 8
   `OSi_Irq*` stubs, and WL `InitRxCtrl`/`InitTxCtrl`/`SetParentTbttTxq` (new copies of RxCtrl.c,
   TxCtrl.c, WlIntrTask.c, WlCmdIf.c, TaskMan.c). Details of each older form: `docs/method/partial_matches.md`.
   ARM7 boot = 67.0 % byte-exact. Left: `WlIntrTbtt` (TX_CTRL layout conflict inside WlIntr.o),
   `WlIntrRxEnd`, `WlIntrRxEndTask`, `RequestCmdTask`, the firmware WL functions at 0x037FCADC and
   0x037FCF98, `boot_Arm7Finalize` (4 bytes), sound (closed) and the CodeWarrior runtime (no library).
2d. Done 2026-10-01: ARM7 boot 68.0 % (376/595; the 219 others = 149 linker veneers, 43 sound
   functions, 18 CodeWarrior runtime helpers, ~9 left). `boot_Arm7Finalize` exact (linker symbol declared
   as a function); stub `stdarg.h` now follows the CodeWarrior MSL (`SPIi_SetEntry`, `WMi_CheckStateEx`);
   two wrong 2026-09-23 adaptations undone (`OS_CreateAlarm`/`OS_CreateVAlarm`,
   `OS_DisableInterrupts`/`_IrqAndFiq`). ARM7 GUI 45.1 % (+15: CAM, timers, beacon frame, ...).
   **Next:** rebuild the pre-2.47 WL_MAN layout (TX_CTRL, CAM_MAN, maybe WlCounter/RF_CONFIG) of the
   firmware; see the 2026-10-01 note in `docs/method/partial_matches.md`.
2e. Done 2026-10-01 (evening): ARM7 boot 72.8 % of code bytes, 412/538 functions (+ 76 veneers to main
   memory kept counted until their targets are identified). New: the three autoload sections at the end
   of the image (table at 0x03805A8C) are rebuilt: `user/boot_patch.c` (run 0x037F8000: ARM7 code patch
   for programs built with an old NitroSDK, `boot_WramHandOver`), `user/boot_reset.c` (run 0x0380F600 /
   0x0380F6F8: hand-over PXI callback, segment loading, final boot sequence `boot_StartProgram` = the
   0x0380F818 crt0 returns to); CodeWarrior runtime identified against linked SDK executables
   (`tools/match/elf_runtime.py`: `_s32_div_f`, `_ll_*`, `_fp_init`, `__fp_status`, ...);
   `__call_static_initializers` rebuilt (`/* nioufw-proc: arm946e */`, new check.py directive);
   `__call_via_rN` from the SDK `interworking.c`. check.py no longer maps a name to a veneer.
   Left in the ARM7 boot: 43 sound functions (older compiler) and 7 WiFi functions (pre-2.47 WL_MAN).
2f. Done 2026-10-02: firmware WL driver rebuilt (see `docs/method/partial_matches.md`, "Firmware WL driver"):
   ARM7 boot 81.0 % (only sound and the 76 veneers to main memory remain), ARM7 GUI 53.7 %. New tools:
   `match/ndiff.py` (normalised diff), `match/adopt_func.py` (embed another source version of a function
   under a switch). Next in the ARM7 GUI: WM (`WMSP_SetEntry`, older `WMStatus`), the 108 `FUN_`.
2g. Done 2026-10-02: sound library compiler = mwccarm 2.0 build 56 (2004), see
   `docs/method/toolchain_identification.md`; ARM7 boot 84.4 %. Next for the sound: an older `snd_seq.c`.
2h. Done 2026-10-02: ARM9 boot NitroSystem (lots 30-35), ARM9 boot 27.5 % -> 32.0 %. The firmware NNS
   predates 2005-01-17; 2.2 sources + `NIOUFW_NNS_OLD`, `-DNNS_FINALROM`, NNS-only
   `include_nns/nitro/mi/memory.h` (new `nioufw-include-local:` directive; `NIOUFW_FLAGS` env for
   flag experiments). Details and the open `SurroundProc` in `docs/method/partial_matches.md`. Next: the
   unnamed block 0x02327B60-0x02329230 = firmware code (USER: PXI command loop to the ARM7, a
   Huffman+LZ decoder, font text drawing, touch-rectangle hit test), to rebuild in `user/`.
   The ARM9 GUI does not link NitroSystem (checked 2026-10-02: the old-NNS units place nothing there).
   Lot 36: OS lock wrappers (identical twins told apart by their pool targets), `OS_Halt`,
   `OSi_SetTimerReserved` (new `os_timer.c`), `MI_SwapWord` (new `mi_swap.c`), `FX_Inv` (0x0232D358 was
   wrongly named `CARD_CheckPulledOut`: same shape with BL masked), MSL C rebuilt in
   `sdk/libmsl/` (`memset`, `__fill_mem`, `wcscpy`, `wcsncpy`, `wcsncmp`, `wcschr`: no MSL library
   in the SDK trees) and the CW runtime named only (`_ll_udiv`, `_ll_mul`, `_s32_div_f`, `_u32_div_f`,
   `_u32_div_not_0_f`: no ARM9 runtime copy to compare with). ARM9 boot 32.8 %.
   Lots 37-39: 16 `GX(S)_LoadBGxChar/Scr` (the 8 BG2/BG3 getters they call are firmware copies:
   USER), old NNS `StartSeqArc`/`NNSi_SndPlayerStartSeq`, `OS_CreateThread`, RTC/PM/TP old forms
   (switches in docs/method/partial_matches.md), `SND_CountFree/ReservedCommand`. ARM9 boot 38.8 %.
2i. Done 2026-10-02 (evening, after the ARM9 boot rebase): ARM9 boot firmware code 0x0232027C-0x023259D7
   rebuilt in `src/match/arm9boot/user/` (units listed in `docs/method/partial_matches.md`), ARM9 boot 70.4 %.
   Workflow per unit: `tools/match/fwdis.py` (disassembly with names), write the unit, `check.py`,
   variants for the last bytes, then `tools/match/mark_rows.py` + Ghidra `MarkExport.java` (marks the
   rows and re-exports the TSV in one run; `-` as rows file = export only). Functions Ghidra never
   defined (pointer / tail-call targets): create them as Thumb (inline script: set `TMode`, disassemble,
   `createFunction`), `tools/match/find_gaps.py` / `find_missing_funcs.py` list candidates.
   Continued through 0x02329230 and NitroMain the same night: ARM9 boot 91.7 % (812/832). Left in the
   ARM9 boot: the partials listed in `docs/method/partial_matches.md`, `SurroundProc` (NNS), a few SDK leftovers
   (0x0232D164, 0x0232D4A8, 0x0232E014, 0x0232E500). New helper `tools/match/arm2cw.py` (ARM asm
   transcription). **Next:** the ARM9 GUI (§4 of the continuation prompt).
2j. Done 2026-10-02 (night): ARM9 GUI rebased to 0x02358B20 (see §1), SDK sweep empty (arsweep:
   only shape-alike hits), then the firmware code 0x02358B20-0x023602F7 rebuilt screen by screen in
   `src/match/arm9gui/user/` (gui_main, gui_menu, gui_agblcd, gui_language, gui_theme, gui_calib (+ the
   common screen callbacks), gui_nickname, gui_textbuf, gui_message, gui_alarm, gui_time, gui_date,
   gui_birthday, gui_autoboot (+ shared slide / arrow helpers), gui_splash; shared types in `gui9.h`,
   keyboard API in `gui_kbd.h`): ARM9 GUI 53.2 %. Same compiler and directives as the ARM9 boot user
   code (mwccarm 1.2/base, `-opt space`, RC3 headers, `nioufw-include-local: ../../arm9boot/user`).
   Partials: `language_save` (literal load order), `alarm_helper` (inverted branch, 3 bytes).
   `bdiff.py --align` (new) diffs the instruction lists to find where a length difference starts.
   Continued the same night through 0x02363C97: gui_dslite, gui_melody, gui_keyboard (+ `kbd_compute_2`),
   gui_app_fade, gui_chat_rooms (PictoChat room list), gui_repeat (key repeat `anim_*`),
   gui_chat_input / gui_chat_draw (drawing board, struct `ChatBoard` in `gui_chat.h`), gui_chat_main
   (PictoChat loop at 0x02363B68): ARM9 GUI 53.6 % -> ~55 %. 0x02361730 was a false `PXI_Init` SDK
   match (now `kbd_get_chr`, removed from `sdk/MANIFEST.tsv`/`matches.txt`). Ghidra: 0x0236240C
   body extended over a bogus split, 0x02363A00 un-thunked (`chat_power_button`).
   Later the same night: gui_chat_log.c (+ gui_chat_log_text.c, b56), gui_chat_names.c (6/6) and
   gui_chat_members.c (4/7: FUN_02365444/5634/5754 still DIFF, register/stack order) written; ARM9 GUI 58 %+.
   Part 5 (gui_data.bin) runs at **0x023A4760** (proved: the keyboard character lists start with the BOM
   0xFEFF that the code skips with `+2`, and the screen rect tables start right at the base).
   `tools/match/extract_gui_data.py` splits it into `src/match/arm9gui/data/*.bin` at every address the
   reconstructed code names (MANIFEST.tsv; the blobs concatenate back to gui_data.bin, checked);
   `tools/match/preview_gui_data.py` writes PNG previews (tile sheets, palettes) to `data/png/`. Re-run
   both after each new unit (new extern addresses refine the split).
   2026-10-03: gui_chat_members (7/7), gui_chat_sound (9/9), gui_chat_room (+_text, 28/29), gui_chat_net
   (32/33) and **gui_dlplay.c = DS Download Play, 0x02367528-0x02369487, 65/65** (state machine with
   named states DL_STATE_*/events DL_EVENT_*, game list DLGameList/DLGameNode/DLGameView, the 24 state
   handlers renamed `dl_*` in Ghidra). ARM9 GUI **72.9 %** (619/857). Since 2026-10-03 the code uses
   meaningful local names (CLAUDE.md rule); older units get the same treatment after the reversing.
   Tricks of this unit: CW lays out a switch's case bodies in source order, so a mismatching jump
   table / case layout is fixed by reordering the cases (`tools/match/reorder_cases.py` / `perm_cases.py`
   brute-forces the order); a 2-case switch gives a `cmp/beq` chain where `if/else if` gives `bne`;
   `x <= 15` vs `x < 16` changes `bgt`/`bge`; reading struct fields into named locals before a
   computation reproduces an early load order.
   Then `gui_wm.c` (0x02369488-0x0236C6F3, PictoChat wireless layer, `-opt speed`, 142/145, shared
   types in `gui_wm.h`): WM state machine (`wm_*`), room scan and parent lists (`wm_parents_*`), MP room
   hosting/joining with the MAC table (port 12), message transfer with grants (`xfer_*`, ports 13/14) and
   the MP send queue (`mp_send*`); all functions renamed in Ghidra and in the gui_chat_* units. ARM9 GUI
   **83.6 %** (758/857). New helper `tools/match/fwpool.py` (literal pool words of a function, to read the
   `DAT_` values of a decompilation). `MarkExport.java` can be run with `run_ghidra_script` and its full
   path (no need to paste it inline).
   Then `gui_rtc.c` (download boot, RTC offset, DS Lite reset, 7/7, `-opt speed`), `gui_acsign.c`
   (signature check of Download Play, 10/11) and `gui_acsign_heap.c` (`-O1`, 2/3): ARM9 GUI **84.8 %**
   (775/857). The BN code around them is NitroCrypto `sign.o` (SDK-exact, static functions: arsweep
   only sees global symbols); a few BN functions are an older build (`BN_copy` uses a local memcpy).
   New Ghidra helper `tools/ghidra_scripts/RenameTsv.java` (addr, old, new; run by full path).
   Then the firmware **WM library** (`sdk/libwm_old/`, 34 functions) and **MB library**
   (`sdk/libmb_old/`, 63 functions, replaces the 3.0 copies of `sdk/libmb/`), all byte-exact: NITRO SDK
   2.0RC3 sources + modified private headers + `#ifdef NIOUFW_WM_OLD` patches (details and codegen notes
   in `docs/method/partial_matches.md`, 2026-10-03). The MB is a child-only "IPL" variant (statics moved into
   the work areas, single parent information, firmware additions `MB_SetGameInfoRecvLock`,
   `MB_GetBeaconRecvStatusCopy`, `MB_IsEnd`); `tmp_lib_stub.c` was rewritten as that variant. Finding the
   source of a function: CW emits a unit in **reverse source order**, so the address order of the
   unmatched functions gives the source order; `tools/match/objmatch.py --part P unit.c` ranks the
   firmware candidates of each compiled function by mnemonic similarity. `gui_wm.c` and `gui_dlplay.c`
   now use the real WM/MB API (`nioufw-include-local: ../sdk/libwm_old/include` (+ libmb_old) and
   `#define NIOUFW_WM_OLD`). ARM9 GUI **92.6 %** (832/857). Then `gui_acsign_sha1.c` (SHA-1 init/final exact,
   update = register allocation only, block function not reproduced) and a gui_chat_log fix: **93.2 %**
   (835/857). CW lesson: the declaration order of the locals drives the register allocation.
   Then `acsign_alloc` (declaration order, `tools/match/perm_decls.py`) and `gui_acsign_bn.c`
   (`BN_copy`, `bn_expand2` exact; `BN_mod_exp_mont` 5 bytes off), `acsign_sha1_update` exact: **94.2 %** (839/857).
   Tools: `perm_decls.py`, `asmdiff.py`.
   Ready-made session prompts: `docs/prompts/prompt_renaming.md` (readability pass) and
   `docs/prompts/prompt_remaining_functions.md` (functions still not byte-exact).
   Then (2026-10-03, remaining-functions session, `docs/prompts/prompt_remaining_functions.md`): ARM9 boot
   **96.4 %** (825/832), ARM9 GUI **95.4 %** (847/857), 21 more functions exact. Main findings (details
   in the last section of `docs/method/partial_matches.md`): the ARM9 SND command numbering is the ARM7 one
   (fixes `SND_CommandInit`, `SND_LockChannel`, two Ghidra names); old `GX_Init`; some units / single
   functions are built with **`-O2`** (loops with constant bounds keep the jump to the test; a
   `#pragma optimization_level` cannot isolate one function because CW generates a unit's code at its
   end); `__clear` is the CW runtime routine called for `= {0}` locals. New helpers `linetry.py`,
   `movedecl.py`, `subtry.py` (`--asm`), `ccsweep.py`, `asmdiff.py --score`.
   **Next:** the open list of `docs/method/partial_matches.md` (last section): `wm_set_member_mac` (7),
   `FUN_0232373c` (12), the `x ? 0 : 1` trio (3), `BN_mod_exp_mont` (5), `gui_display_init` (9), then
   the large ones (`acsign_sha1_block`, `FUN_02364f5c`, `FUN_02321ba8`, `FUN_023640b4`, b56 functions).
   The SHA-1 of ACSign (`mem_dispatch*`, `FUN_0236f6bc`) is OpenSSL md32-style update/final with a
   rolled transform: left for later. (Done before:) the PictoChat message log unit from 0x02363C98 (BSS 0x0237D05C..: ring of 28-byte
   entries at [0x0237D064], 1 MB BG1 character pages at [0x0237D068], screens at [0x0237D06C],
   scroll 0x0237D070, head/tail 0x0237D074/78/7C), then the rest of the GUI (res_*, state_*, misc_*,
   spi_*...). Partials of these units are listed in `docs/method/partial_matches.md`.
   Tips: `variants.py` (scratchpad) replaces one function only; operand order of `+` matters
   (`i + x0` vs `x0 + i`); a `for (; j < n; j++)` with `j = 0` set before other initialisations
   reproduces an early `movs rX, #0`; declare loop counters at function level to change spills.
   Then (2026-10-03, later): the NitroCrypto big numbers are source-level C in
   `src/match/arm9gui/sdk/libcrypto_ossl/` (OpenSSL 0.9.6m files + `NIOUFW_NITROCRYPTO` forms in an
   OpenSSL 0.9.4 frame + `sign.c`): 53/56 `sign.o` functions byte-exact from source, `BN_gen_exp_string`
   and `BN_div_recp` behaviourally equal (notes). See the README there and `docs/method/partial_matches.md`.
   Workflow that worked: Ghidra decompile + `fwdis.py`, write the body, `subtry.py --asm` variants,
   `perm_decls.py` (now handles OpenSSL-style braces) for the register order. Never use `python -`
   (stdin from a heredoc / `/dev/null` makes Python 3.14 open its REPL and loop): write scripts to files.
3. ARM7 boot sound: **reopened 2026-10-02** (build 56 compiler found, 20 functions left; was closed) — older compiler, not recompilable (see `docs/method/toolchain_identification.md`
   2026-09-23). Do not spend time on `snd_seq.c`/`snd_exchannel.c`/`snd_command.c`/`snd_alarm.c`.
4. ARM9 boot: 20 DIFF left (`docs/method/partial_matches.md`): `snd_command.c` (7), `rtc/external.c` (2),
   `pm.c` (2), then the 140 `[fuzzy-hint]` candidates.
5. ARM7 GUI: WL driver = **Marionea 2.60** (installed 2026-09-23 in both ARM7 parts, +3 exact);
   17 DIFF left (see `docs/method/partial_matches.md`), several are single pool constants → look for the
   2.6x point release / build defines (`SDK_VERSION_WL` is 26000 in the private `wl/version_wl.h`).
   `tools/match/sweep_wl_version.py` (scratchpad copy in `tools/progress/plates_en/`) redoes the sweep.
6. User code by unit: finish ARM7 boot (`arm7_main` and the WiFi/RF init around 0x037FB0xx),
   then ARM9 GUI (documented in `docs/legacy/arm9gui_analysis.md`), ARM9 boot, ARM7 GUI.

## 7. Prompt to start the next session

```
Read CLAUDE.md, the project memory and docs/method/session_handoff.md. Context: phase 1 = matching
reconstruction of the DS firmware with mwccarm 1.2/base (compiler and flags already calibrated),
Ghidra is the reference, every project artifact is in English, NitroSDK style and SDK headers first.
Continue with the next step of docs/method/session_handoff.md §6, in batches of 5 functions, with
tools/match/check.py as the only judge; mark every byte-exact function in Ghidra without asking,
report the renames of hand-named functions. Follow the token rules of §4: scripts for the loops,
no disassembly reading before a check failure, variants tested in one run.
(The chat itself may be in French.)
```
