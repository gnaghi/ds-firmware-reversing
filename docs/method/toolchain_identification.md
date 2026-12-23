# Toolchain identification of the DS firmware (analysed dump)

Goal: know which compiler, SDK and options produced the firmware, so that a **byte-exact**
recompilation ("matching decomp") with the original toolchain can be attempted. Analysis of
2026-09-19 on the dump `firmware/dump/dumped/` (Ghidra project `reversingFW`).

## 1. Summary

| Question | Answer | Confidence |
|---|---|---|
| Console / build date | **DS Lite** (header: identifier `MACh`, console `0x20`), header timestamp **2006-03-08 11:19** | certain (header) |
| Compiler | **Metrowerks CodeWarrior for ARM, engine "2.0.0.74"** = product *CodeWarrior for NINTENDO DS 1.2* (SP1 according to Nintendo's notes). **Available reference version: `mwccarm` 1.2/base, "Version 2.0 build 72"** (657/661 ARM7 functions reproduced, section 6.1). Executables: `mwccarm.exe` / `mwasmarm.exe` / `mwldarm.exe` | strong (sections 3–4, 6.1) |
| Not CW 2.0 (engine 3.0.0.1xx) | Excluded: 0 function matches the 3.0.0.137 variant, 102 compiler-sensitive functions match the 2.0.0.74 variant; CW 2.0 was released after the build (transition notes dated April 2006, official NitroSDK 3.2 support in Sept. 2006) | strong |
| SDK | **NitroSDK 3.0 (060125) or 3.1**: the 3.0 library sources fit best (ARM9: 4 functions exist only in 3.0; 0 only in 3.2) | good |
| Instruction set of the SDK libs | **Thumb** (`NITRO_CODEGEN=THUMB`, `*.thumb.a` libs) on ARM7 and ARM9; crt0 / IRQ handlers / SVC in ARM | strong |
| Build type | **FINALROM** (`Rom` variant of the libs: asserts replaced by `OS_Terminate`, no `OS_Printf`) | strong |
| C runtime | CodeWarrior MSL: `_s32_div`, `_u32_div`, `_u32_div_nocheck`, `_ll_sdiv`, `_ull_div`… present in arm7boot | strong |
| Additional libraries | **NitroCrypto** (`libcrypto.thumb.a`, 55 functions in arm9gui), **NitroWireless / Marionea WL 2.78.00** (`libwl_sp.thumb.a`, 48 in arm7gui), **WM** (`libwm_sp.thumb.a`, 45 in arm7gui), **MB** (multiboot, ~20 in arm9gui) | strong |

**Update 2026-09-20 — SDK headers older than 3.0.** `nitro/os/common/thread.h` enables the
`SDK_THREAD_INFINITY` thread system only when `SDK_VERSION_MAJOR >= 3`. The firmware uses the
pre-3.0 system (16-bit `OSThreadQueue` bitmap, `OSThreadInfo.entry[16]`, `OSi_SearchFreeEntry`):
recompiling the 3.x sources with a private `nitro/version.h` (`SDK_VERSION_MAJOR 2`) makes 66 more
functions byte-exact in three parts (thread, message, interrupt, SPI, Marionea WL). The libraries
therefore come from a NitroSDK 2.x built with the same CodeWarrior 1.2 compiler.

**Update 2026-09-23 — flags and private headers.** `-DSDK_SMALL_BUILD` also holds for the ARM9 parts
(`OS_Init` of ARM9 boot has no `OS_InitReset` call). The private `nitro/version.h` of every part is
pinned to NitroSDK **2.0 RC2** (`SDK_VERSION_NUMBER(2, 0, 20200)`): several 2.0 RC3 sources carry
small additions the firmware lacks (`OS_ResetRequestIrqMask` in `PXI_InitFifo`, `profiler`/`joinQueue`
in `OS_CreateThread`), guarded in the copied units with
`#if SDK_CURRENT_VERSION_NUMBER >= SDK_VERSION_NUMBER(2, 0, 20301)`. The ARM9 sound command
numbering (`SNDCommandID`) is older than 2.0 RC3 too (`MASTER_VOLUME` = 19): a private
`nitro/snd/common/command.h` rebuilt from the firmware wrappers carries it.

**Update 2026-09-23 — WiFi driver version.** The 24 Marionea WL source trees of
`NitroSDK-3_2/add-ins/NitroWireless` (2.47 → 2.81) were each compiled against the ARM7 parts:
2.60 and 2.61 give the best result (181 of 195 named functions byte-exact, 2.78 gave 178, 2.47–2.59
170). The firmware WL driver is therefore Marionea 2.60/2.61 (mid-2005), consistent with the DS Lite
GUI part being newer than the boot parts.

**Update 2026-10-02 — the sound library compiler is found: mwccarm 2.0 build 56 (2004).** The "materialised
address" idiom of the sound library is the signature of "Metrowerks C/C++ for Embedded ARM, Version 2.0 build
56" (runtime built 2004-09-16), shipped in Metrowerks' public CodeWarrior for ARM ISA 2.1.1 update (October
2004) and identified by the sm64ds-decomp project. Recovered with `tools/sdk_match/recover_cw2004.py` (copy of
their script; installer extracted with 7-Zip, compiler verified by SHA-256
c6aafc21...6cdff0b7) into `sdk/mwccarm/2004/b56`. A unit selects it with `/* nioufw-cc: 2004/b56 */`
(or `NIOUFW_CC=2004/b56` for a sweep). Results: ARM7 boot `libsnd_sp` 77 of 97 functions exact (+10), ARM9
boot `libsnd` +2 (`snd_alarm.c`); every other library stays on 1.2/base (the OS/MI/PXI/CTRDG/MB units lose
functions under build 56). The 20 remaining ARM7 sound functions (mostly `snd_seq.c`) need an older
sequencer source (no mute API, no `pan_range`, no `prepared_flag`, `SNDPlayer.active_flag` a full byte).

**Update 2026-09-23 — one library was built with an older compiler.** The ARM7 sound library
(`libsnd_sp`: snd_seq, snd_exchannel, snd_command, snd_alarm) shows a code-generation idiom that no
`mwccarm` of the collection produces with any option: a read-modify-write of a struct field goes
through a materialised address (`adds r1, r4, #1; ldrb r0, [r1]; adds; strb r0, [r1]`) where
mwccarm 1.2..dsi emit `ldrb r0, [r4, #1]` directly. Tested on `snd_exchannel.c`: 8 compilers
(1.2/base, sp2, sp2p3, sp3, sp4, 2.0/base, 2.0/sp2p4, dsi/1.1) × 5 optimisation settings, plus
volatile members / pointer forms in the source. This matches the NitroSDK 1.0 prebuilt `libsnd_sp`
(compiler "v1.0a1", 2004) being the only library that identifies some of these functions (9).
Conclusion: the sound library of the firmware predates CodeWarrior 1.2; its 30 remaining functions
cannot be recompiled byte-exact with the tools at hand and stay `SDK-name`.

**Update 2026-09-20 (evening) — NitroSDK 2.0 era, pinned with the 2.x trees.** Three more SDK trees
are now in `sdk/`: `NITRO SDK v2.0RC3` (2.0 RC3 + plus1 patch, 2004-12-10, sources + ARM9 libs),
`NitroSDK-2_2a-050826` (2.2a, sources + ARM9 libs) and `NitroSDK-2.2` (2.2 plus3 patch, libs only).
None has ARM7 library sources (`*_sp`), only the common OS/MI/PXI code. Findings:
- the prebuilt 2.x `libos.thumb.a` identifies 83 ARM9 boot functions against 67 for 3.0 (43 vs 39 on
  ARM7 boot through the common code); `libspi` 30 vs 28, `libmb` 24 vs 23. 60 functions are
  identified by the 2.x libraries only (ARM9 boot 50, mostly `SND_*`/`OS_*`; ARM9 GUI 7 `WM_*`; ARM7 boot 3);
- 2.0 RC3 and 2.2a give the same OS results, except `os_cache.c` (`DC_FlushAll`/`DC_FlushRange`) and
  `OS_InitThread` (`OSi_SYS_STACKSIZE` still `u32`) which only match with 2.0 RC3;
- `OS_CreateThread` matches neither: the firmware lacks the `profiler`/`joinQueue` initialisation that
  the 2.0 RC3 changelog dates to the RC3 patch ("initialize profiler and joinQueue member in
  OS_CreateThread"). The firmware OS library is therefore a **NitroSDK 2.0 RC1/RC2 build (autumn
  2004)**, consistent with the original DS launch; the DS Lite firmware (2006-03) kept it.
Practical rule: source preference is 2.0 RC3 > 2.2a > 3.0/3.2 (`tools/sdk_match/copy_sources.py`
keeps the 3.x copies that already match and takes 2.x for the rest); units adopted from 2.0 RC3 carry
a `nioufw:` note (`os_cache.c`, `os_spinLock.c`, `mic.c`, `pm.c` in ARM9 boot; `mi_dma.c`,
`os_context.c`, `os_message.c`, `os_mutex.c`, `os_timer.c` in ARM7 boot). The 1.0 headers
(`sdk/NitroSDK-1_0-040416/include`) remain the reference for the oldest layouts
(see `docs/method/partial_matches.md`).

## 2. Direct clues in the binary

- **ARM7 crt0** (`0x037FA800`): same sequence as the NitroSDK ARM7 `crt0.c` (IME=0, stack clear,
  SVC/IRQ/SYS modes, `detect_main_memory_size`, `bx` to `main`). `detect_main_memory_size` matches
  `lib/ARM7-TS/Rom/crt0.o` (SDK 3.2) byte for byte.
- **IRQ handler** `OS_IrqHandler @ 0x037FD7DC`, alarms/ticks/threads/heap (`OS_*`): 48 functions of
  `libos_sp.thumb.a` are identical.
- **MSL runtime** named in Ghidra (arm7boot): `_s32_div`, `_u32_div`, `_u32_div_nocheck`, `_ll_sdiv`,
  `_ull_div`. Those are the names exported by CodeWarrior's ARM runtime library (a GCC build would
  expose `__aeabi_idiv` / `_call_via_rX`, ADS `__rt_sdiv`).
- No "version" string in the 4 parts (stripped FINALROM build). Version information therefore comes
  from the **comparison with the SDK objects**.

## 3. Method: byte-for-byte comparison with the prebuilt libraries

Script: `tools/sdk_match/sdkmatch.py` (Python, no dependency). For every `.a` / `crt0.o` of the SDKs
present in `D:\projets\programmation\DS\sdk\`, it extracts every ELF function, **masks the bytes
covered by a relocation** (`bl`, absolute addresses in literal pools), then searches the pattern in
the 4 parts. Detailed result: `tools/sdk_match/matches.txt` (469 functions identified with address,
size ≥ 24 bytes).

`.comment` section of the objects: every CodeWarrior object carries the compiler version.
Inventory of the available SDKs:

| Package | `.comment` of the objects | Matching Nintendo product |
|---|---|---|
| IrisSDK / NitroSDK 1.0 (2004-04) | `Metrowerks C/C++ for ARM v1.0a1` (+ a few **ARM ADS 1.2** objects in `libirissubpsyscall_arm.a`) | CodeWarrior for NITRO 0.x |
| NitroSDK 3.0 (2006-01-25) | `2.0.0.74` (add-ins: `2.0b0057`, `2.0b0068`, `2.0.0.73`) | CW for NINTENDO DS **1.2 SP1** (Readme 3.0, note 32-07) |
| NitroSDK 3.2 (2006-09-01) | `Rom`/`Debug` libs = `2.0.0.74`; `Release` libs = `3.0.0.137` | CW for NINTENDO DS **2.0** (official support in 3.2) |
| NitroSDK 4.2 (2007-12) / NitroWiFi | `3.0.0.126` / `3.0.0.127` | CW 2.0 SPx |
| TwlSDK | `4.0.0.1028` | CW for DSi |

Scores (distinct functions ≥ 24 bytes found in the firmware, per library variant):

| Lib | arm9boot | arm9gui | arm7boot | arm7gui |
|---|---|---|---|---|
| NitroSDK 3.2 `Rom` thumb (2.0.0.74 objects) | 135 | 16 | **156** | **66** |
| NitroSDK 3.0 `Rom` thumb (2.0.0.74) | **137** | **35** | 26 (*) | – |
| NitroSDK 3.2 `Release` thumb (3.0.0.137) | 32 | 4 | 58 | 5 |
| NitroSDK 1.0 `Rom` thumb (v1.0a1) | 45 | 1 | 20 | – |
| NitroSDK 4.2 `Rom` thumb (3.0.0.127) | 11 | 2 | 3 | – |
| All **ARM** (non-Thumb) libs together | ≤ 24 | 0 | ≤ 16 | 0 |
| NitroCrypto thumb | 1 | 55 | – | – |

(*) NitroSDK 3.0 has no ARM7 libs in the repository; the 26 hits come from the OS code common to
ARM7/ARM9.

Total identified: arm7boot 163, arm9boot 147, arm9gui 92, arm7gui 67 functions.

## 4. Telling the compiler apart (the decisive point)

SDK 3.2 provides **the same source** compiled by both engines: `Rom` / `Debug` with 2.0.0.74 and
`Release` with 3.0.0.137. To remove the FINALROM effect, keep only the functions whose code is
identical between `Rom` and `Debug` (no assert / printf), then compare `Rom` (2.0.0.74) and
`Release` (3.0.0.137):

| Category (ARM7 libs: os, snd, rtc, pm, wm, spi, pxi, mi, nvram) | Count |
|---|---|
| identical code whatever the compiler | 73 |
| **code differs with the compiler, and the firmware = 2.0.0.74** | **102** |
| code differs with the compiler, and the firmware = 3.0.0.137 | **0** |

Example (`SND_SetOutputSelector`, `snd_global.o`, firmware @ `0x037FF404`):

```
2.0.0.74 (= firmware)              3.0.0.137
push {r4,r5,r6,lr}                 push {r3,r4,r5,lr}
ldr  r4,[pc,#44] ; ldrb r5,[r4]    ldr  r4,[pc,#40] ; ldrb r5,[r4]
movs r4,#128 ; ands r5,r4          movs r4,#128 ; tst r4,r5
cmp  r5,#0 ; beq …                 beq …
movs r6,#1 / movs r6,#0            movs r4,#1 / movs r4,#0
lsls r5,r1,#2 ; lsls r4,r2,#4      lsls r5,r2,#4 ; lsls r4,r4,#7
lsls r2,r6,#7 ; lsls r1,r3,#5      lsls r2,r3,#5 ; orrs r2,r4
orrs r2,r1 ; orrs r4,r2            lsls r1,r1,#2 ; orrs r2,r5
orrs r5,r4 ; orrs r0,r5            orrs r1,r2 ; orrs r1,r0
ldr  r1,[pc,#8] ; strb r0,[r1]     ldr  r0,[pc,#8] ; strb r1,[r0]
```

Moreover, 11 functions only match the **NitroSDK 1.0** libs (`MI_WaitDma`, `SNDi_SndSinIdx`,
`DC_FlushAll`, `DC_FlushRange`, `OSi_DoLockByWord`, `SND_SetMasterVolume`…): old SDK code kept as is
in the firmware code base (or source unchanged between 1.0 and 3.0 and compiled identically).

## 5. Probable compilation options (from `build/buildtools/commondefs.cctype.CW`)

The SDK libs are built with (CW 1.2, `NITRO_BUILD_TYPE=FINALROM`, `NITRO_CODEGEN=THUMB`):

```
mwccarm -lang c -gccinc -proc arm7tdmi -thumb -nopic -nopid -interworking
        -O4 -opt space -inline on,noauto          (ARM7: -opt space ; ARM9: -opt speed)
        -msgstyle std -w all -enc ascii -char signed
        -stdinc -enum int -stdkeywords off
        -DSDK_TS -DSDK_4M -DSDK_ARM7 -DSDK_CODE_THUMB -DSDK_CW -DSDK_FINALROM -DSDK_SMALL_BUILD
```

(`-DSDK_SMALL_BUILD` is proven for the ARM7 boot part: `OS_Init` is byte-exact only with it, the
`OS_InitReset()` call being compiled out. `-gccinc` = the `-I` directories also serve the `<…>` includes; that is what `modulerules.cctype.CW`
does. The `mwccarm` collection does not include the MSL headers: `tools/sdk_match/cw_sweep/stubs/`
provides minimal `stdio.h`/`stdarg.h`/`stddef.h`, and `MWCIncludes` must point at it.)

ARM9: `-proc arm946e` (+ `-avoid_byte strb -warn_byte none` on old CW versions for the STRB bug of
the TEG boards), ARM: `-nothumb`, assembler `mwasmarm -proc arm4T|arm5TE -16|-32`, linker
`mwldarm -nopic -nopid -interworking -stdlib -map closure -main _start` (+ LCF generated by
`makelcf`). These are the options of the libs; the firmware's own code (GUI, boot, WiFi) must be
**validated by sweeping** (`-O4,p` vs `-O4 -opt speed`, `-ipa file` absent in 1.2, etc.).

## 6. Mapping to the community naming (`mwccarm.zip`)

The community (DS decomp, decomp.me) names the compilers by **product folder** and **engine build
number** (`mwccarm -version` → "Version 2.0 build NN"):

| decomp.me id | Product | Note |
|---|---|---|
| `mwcc_20_56` | "2004/b56" | pre-1.2, used by SM64DS (Nov. 2004) |
| `mwcc_20_72` | **1.2/base** | "Version 2.0 build 72" |
| `mwcc_20_79`, `_82`, `_84`, `_87` | 1.2/sp2, sp2p3, sp3, sp4 | |
| `mwcc_30_114` … `mwcc_30_139` | 2.0/base … 2.0/sp2p4 | engine 3.0 |
| `mwcc_40_10xx` | dsi/1.x | engine 4.0 |

The firmware and the SDK 3.0 libs are in **2.0.0.74**, between `base` (72) and `sp2` (79).

### 6.1 Actual sweep (2026-09-19) — the collection is in `D:\projets\programmation\DS\sdk\mwccarm`

24 versions present (`1.2/{base,sp2,sp2p3,sp3,sp4}` = 2.0 build 72/79/82/84/87;
`2.0/{base…sp2p4}` = 3.0 build 114…139; `dsi/*` = 4.0 build 1018…1051), licence `license.dat`.
Scripts: `tools/sdk_match/cw_sweep/sweep.py` (one file) and `broad_sweep.py` (all the libs).
Target = `lib/ARM7-TS/Rom/*.thumb.a` objects of SDK 3.2 (2.0.0.74) and `lib/ARM9-TS/Rom` of
SDK 3.0, source = the `.c` of the same SDK, flags of section 5 (**`-opt space` for ARM7**,
`-opt speed` for ARM9, `-gccinc` for the includes).

| Compiler | ARM7: NitroSDK 3.2, 40 files, `-opt space` | ARM9: NitroSDK 3.0, ~110 files, `-opt speed` |
|---|---|---|
| **1.2/base — Version 2.0 build 72** | **657 / 661** | **1808 / 1821** |
| 1.2/sp2, sp2p3 (build 79, 82) | 639 / 661 | 1780 / 1821 |
| 1.2/sp3, sp4 (build 84, 87) | 639 / 661 | 858 / 1821 |
| 2.0/* (build 114–139) and dsi/* | ≈ 174 / 661 | ≈ 512 / 1821 |

(ARM7: sp2+ differ on rtc, snd_exchannel/seq/midiplayer/bank/work/command, std_string; ARM9: the
residual differences of `1.2/base` are in `os_printf`, `std_string`, `os_arena`… and 25 files did
not compile for lack of includes: `wm_*`, `wbt_*`, `tp`, `os_entropy`, `utest_cui`.)

**Chosen reference: `mwccarm` 1.2/base (2.0 build 72)** (decomp.me id `mwcc_20_72`), the closest to
Nintendo's internal build 74. Important finding of the sweep: with `-opt speed` instead of
`-opt space`, even the right compiler only matches 10/15 on `os_alarm`; the `-opt space` (ARM7) /
`-opt speed` (ARM9) choice is imposed by `commondefs.cctype.CW` and must be respected.

## 7. ds-decomp (`dsd`, AetiasHax) — applicability study

**What it is**: a Rust toolkit for *matching* decompilations of DS games. Subcommands:
`rom extract/build/config`, `init` (generates `config.yaml`, `symbols.txt`, `relocs.txt`,
`delinks.txt` per module, with automatic detection of functions and relocations), `delink` (splits
the binary into relocatable ELF objects per translation unit), `dis` (reference assembly), `objdiff`
(config for the objdiff tool), `lcf` (linker command file for `mwldarm`), `check modules/symbols`,
`apply` (re-injects the symbols of an ELF), `sig apply/list` (SDK function signatures, e.g.
`FS_LoadOverlay`), `format`, `diff new/apply`. Ghidra extension `dsd-ghidra` (ROM loader + script
`SyncDsd.java` that synchronises Ghidra names/functions with `symbols.txt`).

**Formats** (repository docs):
- `symbols.txt`: `NAME kind:function(thumb,size=0x30) addr:0x02000c30 [local|weak|ambiguous]`,
  kinds `function`, `label`, `data(byte|short|word|any[N])`, `bss`.
- `delinks.txt`: module sections (`.text start:… end:… kind:code align:…`) then, per source file,
  the ranges it covers; option `complete` = use the compiled object.

**Limits for the firmware**:
1. `dsd` is designed for a **.nds** (arm9 + overlays + arm7). The firmware = 4 code images
   (arm9boot @0x02320000 (rebased 2026-10-02, was 0x02321450), arm9gui @0x02358B20 (rebased 2026-10-02, was 0x02000000), arm7boot @0x037FA800, arm7gui @0x02300200, main-memory run address since 2026-10-02) without
   ROM header. `fw2nds` (`firmware/fw2nds/firmware.nds`) builds a .nds but with wrong bases (arm9
   @0x02100000, arm7 @0x037FA600): unusable as is for `dsd init`. A synthetic .nds per part (part 3
   as arm9, part 4 as arm7 at the right bases, parts 1/2 in a second .nds) or hand-written
   `config.yaml` / `delinks.txt` would be needed.
2. ARM7 support in `dsd` is not documented (README centred on arm9/overlays): to be tested.
3. The `sig` signatures target the SDK functions of games (FS/overlays), of little use here;
   `sdkmatch.py` already plays that role with the real libs.

**Directly reusable**: `objdiff` (comparison compiled object ↔ target bytes, independent of `dsd`),
the `symbols.txt` format (exportable from Ghidra through `dsd-ghidra` or a home-made script from
`matches.txt` + Ghidra names), the LCF generator, and the project conventions (one `.c` per unit,
`delinks.txt`, progress tracking).

## 8. Next steps

1. ~~Find the exact SP~~ **Done**: `mwccarm` 1.2/base (2.0 build 72), flags of section 5 (6.1).
2. ~~ARM9 calibration~~ **Done** (6.1, same verdict). ~~objdiff~~ **Installed**: `tools/objdiff/`
   (`objdiff-cli.exe` + GUI `objdiff.exe`, v3.8.1). Remaining: the SDK files with include errors
   (`wm_*`, `wbt_*`, `tp`, `os_entropy`; `wmsp_*`, `spi_sp`, `wvr_sp` on the ARM7 side) if 100 % of
   the libs is wanted.
3. Import `matches.txt` into Ghidra — **done** (`tools/ghidra_scripts/ApplySdkAnnot.java`), then
   generate `symbols.txt` per part.
4. Decide the project format: `dsd` with a synthetic .nds, or a home-made structure (Makefile
   `mwccarm` + `objdiff.json`), keeping one `.c` per unit as today. Current choice:
   `src/match/<part>/{sdk,user}` + `tools/match/check.py`.
5. `CLAUDE.md` updated: phase 1 = matching with the original compiler, phase 2 = clean room with
   devkitPro.
