# DS firmware reversing

**Private repository.** Reverse engineering of the Nintendo DS Lite firmware (header timestamp
2006-03-08): analysis, and a C reconstruction that compiles to the same bytes with the original
compiler. `src/match/` holds Nintendo sources (NitroSDK, wireless driver): do not publish it.

The behaviour specification and the free firmware written from it are in the
[Kameware](../kameware) repository (`docs/spec/`, `docs/design/`). Paths written
`kameware/docs/...` here refer to it.

![Progress](docs/progress.svg)

98.1 % of the code bytes are identical after compilation (2548 of 2559 functions). Details:
[docs/progress.md](docs/progress.md). The 11 partial functions:
[docs/method/partial_matches.md](docs/method/partial_matches.md).

## No firmware here

No firmware, BIOS or game image is stored, not even in pieces. Provide your own files:
[dump/README.md](dump/README.md). The Blowfish tables needed to unpack parts 1 and 2 are in
`tools/fw_extract/src/blowfish.c`.

## Layout

| Path | Content |
|---|---|
| `src/match/` | byte-exact reconstruction, one directory per part, and the SDK headers it uses ([README](src/match/README.md)) |
| `src/arm7/`, `src/Makefile.arm7` | first ARM7 prototype and typed decompilation |
| `src/legacy/` | raw decompilations and first reconstructions, not built |
| `src/dat_map*.txt` | literal pool pointers → registers and data |
| `tools/match/` | compile a unit and compare it (`check.py`), renaming, link audit |
| `tools/sdk_match/`, `tools/progress/` | SDK function identification, progress report |
| `tools/ghidra_scripts/` | import, naming and export scripts for Ghidra |
| `tools/variants/` | comparison of the seven Nintendo versions |
| `tools/fw_dumper/`, `fw_extract/`, `fw_pack/`, `gfx_extract/`, `screen_render/` | dump, unpack, repack, graphics |
| `tools/emu/` | old melonDS scripts (PowerShell); the Python bench is in Kameware |
| `docs/method/` | how the work is done: hand-off, toolchain, Ghidra, link |
| `docs/analysis/` | WiFi, sprites, registers, TV-out, game patch; `spec_work/`: evidence behind the specification |
| `docs/prompts/`, `docs/legacy/` | past work orders, superseded documents |

## Set up

1. Put your dumps in `dump/` ([dump/README.md](dump/README.md)).
2. Copy `config.example` to `config.env`, adapt it, then `. ./config.env`.
3. PC tools: `make -C tools/fw_extract`, `make -C tools/fw_pack`.
4. Matching needs `mwccarm` 1.2/base and its licence file under `$NIOUFW_SDKDIR/mwccarm`, not stored
   here, and Windows (or an equivalent able to run it):

```
python tools/match/check.py --part arm7boot src/match/arm7boot/user/boot_load.c --asm
```

Not stored, get them apart if needed: [objdiff](https://github.com/encounter/objdiff) in
`tools/objdiff/`, [nitrogfx](https://github.com/red031000/nitrogfx) in `tools/nitrogfx/`.
