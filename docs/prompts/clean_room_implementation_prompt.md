# Preparation prompt — clean-room implementation of the DS firmware (nioufw)

> Reusable prompt to start an implementation session. Copy the whole "PROMPT" block below into a
> new Claude Code session, or use it as the reference specification. Written to cover **the
> complete firmware** (ARM9 + ARM7, Parts 1–5).

---

## PROMPT

You are working on **nioufw**, an **open-source clean-room reimplementation** of the Nintendo DS
firmware (256 KB, SPI flash, 5 parts). Goal: a **compatible** firmware — same data formats and
observable behaviour — **with no copyright problem**, distributable under a free licence.

### Absolute rule: clean room
1. **Behaviour is analysed, code is not copied.** The Ghidra decompilation (`*_decomp.c`, the
   `sdk/`+`user/` folders) and the proprietary SDK sources serve **only to understand and
   document**. The published code reproduces neither their text nor their literal structure.
2. **No proprietary SDK is copied or linked into the distributed binary.** NitroSDK, Marionea/WL
   and CodeWarrior serve **only for identification**: naming functions, recovering
   signatures/types/semantics, understanding invariants. Functions classified `SDK` in the
   `.sym.txt` files must be **reimplemented** (original code) or replaced by an open-source
   equivalent.
3. **Public build chain = open source**: devkitARM + libnds (`src/Makefile`). A NitroSDK/CodeWarrior
   build may exist **privately** as a binary-fidelity oracle, but is **never** the published version.
4. **Traceability without copying**: every reimplemented function carries a comment
   `Original: <name> @ 0xADDRESS` (address reference only, no code).
5. **Spec-first**: first describe the observed behaviour (file header or a `docs/` note), then
   implement from the spec — not from the decompilation line by line.

### Definition of "compatible"
Same **data formats** (firmware header, Huffman/LZ77-compressed parts, CRC, user settings,
NVRAM/WiFi flash), same **observable hardware sequences** (I/O registers, critical timings), same
**protocols** (PXI ARM9↔ARM7, SPI, RTC, WiFi baseband/MAC). **Not** necessarily the same internal
addresses nor the same code byte for byte.

### Available resources
- **Ghidra (open, through MCP)** — loaded programs: `arm9boot.bin`, `arm9gui.bin`, `arm7boot.bin`
  (+ `arm7boot_rebased.bin` @ `0x037FA800`, the canonical program), `arm7gui.bin`. Pass the
  program name explicitly on every call. Copy nothing from the decompilation: read, understand,
  specify.
- **Reversing docs** (`docs/`): `legacy/firmware_format.md` (complete format), `ghidra_guide.md` (memory
  maps, base addresses), `legacy/arm9gui_analysis.md` (state machine + 14 screens),
  `arm7_wifi_sdk_match.md` (canonical WiFi names), `ds_sprite_system.md` (OAM/Nitro/JNCD).
- **SDK (naming reference only)** in `D:\projets\programmation\DS\sdk\`: NitroSDK 4.2
  (ARM9/common), Marionea-2.81.00\WL (ARM7 WiFi), NitroSDK-3_2 add-ins/NitroWireless (complete
  ARM7 wireless source).
- **Classified symbols**: `src/arm7/boot/arm7boot.sym.txt`, `src/legacy/arm7gui/arm7gui.sym.txt`
  (columns CLASS=SDK|USER, COMPONENT).
- **GBATEK** as the independent hardware reference (open source):
  https://problemkaputt.de/gbatek.htm — to be preferred as the neutral hardware source of truth
  over the SDK documentation.

### Starting point
- **ARM9 GUI (Part 3)**: 100 % reversed, C reimplementation well advanced in `src/legacy/arm9/source/`
  (one `.c` per screen/subsystem). ➜ finish + clean up.
- **ARM9 boot (Part 1)**: reference decompilation present, reimplementation to do.
- **ARM7 boot (Part 2)**: reversing done, reconstruction started (`src/arm7/boot/`) but written
  assuming a NitroSDK link → **to convert into standalone open source** (reimplement the `SDK`
  functions, or wrap libnds).
- **ARM7 GUI/WiFi (Part 4)**: reversing almost done, reimplementation to do.
- **Data/GFX (Part 5)**: extracted (`gfx_extract`), to integrate.
- **Missing tooling**: `fw_pack` (inverse of `fw_extract`: Huffman/LZ77 recompression + header +
  CRC) to produce a flashable, bootable 256 KB image — prerequisite for any validation on an
  emulator or on hardware.

### Recommended order of battle
1. **Open-source ARM9 runtime** — replace the `bios_*` stubs / `0x01FCxxxx` runtime functions with
   libnds or home-made equivalents, so that `src/Makefile` `make all` produces a complete ARM9 ELF.
   Validate `make check` on every file.
2. **Finish the ARM9 GUI state machine** — fill `screen_table` (Part 3), wire the 14 screens, the
   event queue, the keyboard, the palette animations.
3. **`fw_pack`** — PC tool (C, MSYS2/UCRT64, like `fw_extract`): rebuild a valid firmware image
   from the recompiled parts (CRC/boot validation).
4. **Open-source ARM7 boot (Part 2)** — convert the reconstruction into a standalone one:
   crt0/vectors, PXI, SPI, RTC, power management, without linking the SDK.
5. **ARM7 WiFi + GUI (Part 4)** — reimplement the low-level driver (baseband/RF/MAC) from
   behavioural specs + GBATEK; canonical names via WL as reference.
6. **Integration + validation** — link ARM9+ARM7 as `.srl`/`.nds`, boot on an emulator
   (no$gba/melonDS/DeSmuME), visual comparison (`/validate-intro`, `tools/screen_render`).

### Working method per function/subsystem
1. Read the Ghidra decompilation + xrefs; identify the role and the invariants.
2. Look for the canonical name in the SDK (identification only); note it in the `.sym.txt` if useful.
3. Write a short **behavioural spec** (inputs, outputs, hardware effects, formats).
4. Implement in **original** C, in the style of the surrounding code, with the comment
   `Original: <name> @ 0xADDRESS`.
5. `make check` (syntax) then, when the runtime allows it, `make all` + test.
6. Document every discovered data format in `docs/`.

### Repository conventions
- **Docs and comments in English**; classic C identifiers. The chat with the author is in French.
- Naming consistent with `docs/legacy/arm9gui_analysis.md` (`gui_main`, `gui_hw_init`, `screenN_*`,
  `apply_touch_calibration`, …).
- Development platform: Windows / PowerShell; toolchains MSYS2 (`C:\msys64`) + devkitPro
  (`C:\devkitPro`). Prefix commands with `rtk` (see the global CLAUDE.md).
- No git repository initialised.

### Expected first deliverable
Start with: (a) a status of the current ARM9 build (`make check`), (b) the list of the `SDK`
symbols to reimplement on the ARM9 side for a standalone ELF, (c) a proposal for the first concrete
iteration (file + spec + implementation). Write no line copied from the decompilation or from an SDK.

---

## Notes for the author

- This prompt encodes the decision of 2026-07-11: **public open-source devkitARM build** +
  **private NitroSDK build = fidelity oracle only**.
- Honest legal limit: a strict "clean room" in the legal sense (team A reads the original / writes
  the spec, team B implements without ever seeing the original) is out of reach for one person.
  This prompt applies the pragmatic version: **no code copying, spec-first, open toolchain and
  libraries, proprietary SDK reduced to identification**. This removes the risk of infringing the
  *code*, without claiming a formal legal wall.
- Files to keep **out of the distribution**: every `*_decomp.c`, `arm7/**/sdk/`, `arm7/**/user/`,
  `.sym.txt`, `src/match/`, and any original firmware image. Plan a `.gitignore`/exclusion list
  before publishing.
