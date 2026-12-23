# src/match — phase 1: *matching* reconstruction (original compiler)

**Private, not redistributable**: this directory contains Nintendo sources (NitroSDK, Marionea WL)
copied verbatim. It only serves as a behavioural reference and as the base for a byte-exact
recompilation. The published code is the phase 2 code (clean room, `src/arm7`, `src/arm9`, devkitPro).

## Layout

```
src/match/sdk_include/       every SDK header used by a unit (same relative path as in the SDK trees)
                             + stubs/ (std headers); tools/match/vendor_headers.py
src/match/<part>/            part = arm9boot | arm7boot | arm9gui | arm7gui
    sdk/MANIFEST.tsv         firmware address -> function -> SDK lib -> object -> source -> copy -> mode
    sdk/<lib>/<file>.c       SDK sources copied verbatim (tools/sdk_match/copy_sources.py)
    user/                    firmware-specific code, reconstructed by hand, one .c per unit
```

- Functions listed in `MANIFEST.tsv` are **already solved**: do not decompile them.
  `source = -` means the source does not exist in `sdk/` (NitroCrypto, a few v1.0 snd objects);
  the object of the given lib (column `lib`, member column `object`) will be linked as is.
- One SDK file may provide several functions; one copy per part.
- Toolchain: `mwccarm 1.2/base` (`sdk/mwccarm/1.2/base`), flags in
  `docs/method/toolchain_identification.md` §5 (ARM7 `-opt space`, ARM9 `-opt speed`, `-gccinc`,
  std header stubs in `src/match/sdk_include/stubs` through `MWCIncludes`).
- Check of a user unit: `python tools/match/check.py --part <part> src/match/<part>/user/<unit>.c --asm`
  compiles the unit and compares every function to the firmware bytes at its Ghidra address
  (code and literal pool, relocated words masked). `tools/objdiff/objdiff-cli.exe` can diff objects too.

## Rules for the user units (src/match/<part>/user)

1. **Same coding style as the original** (NitroSDK sources in `sdk/`): file banner
   `Project / File`, per-function banner `Name / Description / Arguments / Returns` plus an
   `Original: 0xADDR` line, 4-space indent, braces on their own line, aligned local declarations,
   `(void)` on ignored return values.
2. **Use the SDK headers first**: `HW_*` memory-map names (`HW_RED_RESERVED`, `HW_ROM_HEADER_BUF` +
   `CARDRomHeader`, `HW_INTR_CHECK_BUF`, `HW_PRV_WRAM_END`…), `reg_XX_YY` / `REG_XX_YY_ADDR` /
   `REG_..._MASK`, macros `SVC_CpuClearFast`, `OS_SetIrqCheckFlag`, `MI_DMA_SRC_FIX`… A raw
   constant is allowed only when no SDK name exists; it then gets a `FW_` macro and a comment.
3. **Everything in English.**
4. **Partial matches** (compiled but not byte-exact) are listed in `docs/method/partial_matches.md` and
   marked `[partial]` in Ghidra; byte-exact functions are marked `[match]` (status MATCH).
5. Before moving to a new batch, re-check the previous units against these rules.

## Regeneration

```
python tools/sdk_match/sdkmatch.py        # identification (SDK libs -> firmware)
python tools/sdk_match/copy_sources.py    # copy of the sources + MANIFEST.tsv
python tools/progress/gen_status.py       # docs/progress.md (src column)
```

## SDK units: recompile before decompiling

Many "USER"-looking functions are SDK code of an older version. Before reconstructing anything,
compile the copied SDK source of the library with `check.py` (e.g.
`python tools/match/check.py --part arm7boot src/match/arm7boot/sdk/libos_sp/os_spinLock.c`): the
functions that report OK are done. When the 3.2 source differs, try the **NitroSDK 2.0 RC3** one
(`sdk/NITRO SDK v2.0RC3/build/libraries`, the closest to the firmware's 2.0 build), then 2.2a, then
3.0, then adapt minimally (a leading `/* nioufw: ... */` note describes the change; `copy_sources.py`
never overwrites such a file, and does not copy the same unit under another lib directory). A unit
copied from another version than 3.x also gets a `nioufw:` note naming that version. Private SDK headers go to `src/match/<part>/sdk/include/`; a header placed
under `include/nitro/...` shadows the SDK one for the whole part (`nitro/version.h` sets
`SDK_VERSION_MAJOR 2`, which selects the pre-3.0 thread system everywhere; `nitro/mi/memory.h` is the
3.2 header with the 1.0 `MI_CpuFill32`). Compare two sweeps of a part with `tools/match/sweep_part.py`
before keeping such a header (no regression allowed without an entry in `docs/method/partial_matches.md`).

## Self-contained tree (2026-10-10)

- **Headers**: `check.py` takes every include root inside `src/match/sdk_include` (the part roots
  `NitroSDK-3_2/include`, `NitroSDK-3_0-060125/NitroSDK/include`, the `nioufw-include:` directives,
  the std stubs). Only the compiler and its licence file are still taken from the SDK directory
  (`NIOUFW_SDKDIR`, see `config.example`). To add a header used by a new unit:
  `NIOUFW_EXTERNAL_INCLUDES=1 python tools/match/vendor_headers.py` (copies from the SDK trees what
  the compiler reports with `-M`). Check: `tools/match/objsnap.py cmp` over every unit, no change.
- **Version guards resolved**: `tools/match/resolve_guards.py` removed the `#if SDK_VERSION_MAJOR` /
  `NIOUFW_*` chains and kept the branch the firmware build uses (decided by the preprocessor on
  every unit, not by hand): 507 chains resolved, 47 left (dead code never reached, and two `wm.h` /
  `wm_sp.h` chains whose branch depends on the unit, `NIOUFW_WM_OLD` being set per unit). The
  `/* nioufw: ... */` comments of the directives stay where the code was removed. Every object of
  the 422 compiling units is unchanged (objsnap fingerprints).
- **Units that do not compile** (stray copies, in no `MANIFEST.tsv`, not part of the firmware):
  `arm7gui/sdk/libgx/gx_vramcnt.c`, `arm7gui/sdk/libwl_sp/spiEeprom.c`,
  `arm9boot/sdk/libctrdg/ctrdg_flash_common.c`, `arm9boot/sdk/libnnsg2d/g2di_SplitChar.c`,
  `arm9gui/sdk/libnnsg2d/g2di_SplitChar.c`.

## Why does it compile with `extern` functions defined nowhere? (link audit)

`check.py` never links. It compiles ONE unit into an object file and compares each function with the
firmware bytes; every call or address of another symbol is a **relocation** in the object (`bl`
with offset 0 + `R_ARM_PC24`/`R_ARM_THM_CALL`, or a literal-pool word + `R_ARM_ABS32`) and those
bytes are masked. So a unit compiles as soon as its callees are declared; where they are defined
only matters at link time. `python tools/match/link_audit.py --program arm7|arm9` compiles every
unit of a program and classifies each undefined reference:

| class | ARM7 | ARM9 | meaning |
|---|---|---|---|
| same part | 578 | 1068 | defined in another unit of the same part (ordinary C linkage) |
| cross-segment | 159 | 310 | defined in the **other part of the same program**: reached through a linker veneer |
| linker | 10 | 12 | `SDK_STATIC_BSS_START`, `SDK_AUTOLOAD_LIST`, stack sizes...: made by the linker from the LCF |
| not in src/match | 45 | 365 | see below |

**Veneers.** The ARM7 code is one program linked once with two load segments: Part 2 in WRAM
(0x037FA800) and Part 4 in main memory (0x02300200); the same holds for ARM9 Parts 1 and 3. A call
from one segment to the other cannot be a plain `bl`: the Thumb `bl` reaches only +/-4 MB, and on the
ARMv4T ARM7 an ARM caller cannot switch to a Thumb callee with `bl` (no `blx`). The linker then
writes a small stub, the veneer, next to the caller and makes the `bl` go to it. Example, Part 4
`gui_Startup` calls `boot_SetStatusFlag` (Thumb, Part 2, 0x037FAD40):

    02300398  bl   0x023003D8             ; compiled from: boot_SetStatusFlag(...)
    023003D8  ldr  r12, [pc]              ; veneer, written by the linker
    023003DC  bx   r12                    ; bx to an odd address = switch to Thumb
    023003E0  .word 0x037FAD41            ; boot_SetStatusFlag | 1

In the source the call is only `void boot_SetStatusFlag(u32 flags);` (an `extern` declaration in
`arm7gui/user/gui_main.c`): the function is DEFINED in `arm7boot/user/boot_load.c`. The veneer has
no source at all; it is regenerated by linking both parts in one link. That is why Ghidra marks the
395 ARM7 veneers (76 in Part 2, 319 in Part 4) as `thunk`, and why `check.py` never maps a name to
them.

**Not in src/match (yet)** - what a full link still needs:
- compiler runtime of CodeWarrior (`_ll_udiv`, `_s32_div_f`, `_u32_div_f`, `_fp_init`, `_ctors`...)
  and the SDK `SVC_*` system calls (assembly, `libsyscall`): library objects with no C source here;
- firmware variables declared `extern` with their address in a comment (`fwHeader`, `nvramThread`,
  `bootRequestedState`... in `arm7boot/user/boot_load.c`; the `fw*` / `gui_*` tables of the ARM9
  parts, whose bytes are in `arm9gui/data/*.bin`): the units that define them are not written, only
  the code that uses them was needed for byte matching;
- SDK functions called only by SDK functions that are NOT in the firmware (the copied SDK files are
  whole, the original linker dead-stripped the unused functions): they need no definition;
- a few names that differ between the SDK 3.x caller and the firmware (`PXI_Init` -> `PXI_InitFifo`).
Each SDK file is also copied once per part (201 ARM7 / 640 ARM9 duplicate definitions): a single
link must take each function from one copy only (the one of the segment where the firmware has it).

A byte-identical relink therefore needs: one LCF per program (segments, object order = firmware
address order), definitions for the firmware variables and tables, the runtime/SVC objects, and
the de-duplication above. Not done yet; `link_audit.py` measures what is left.
