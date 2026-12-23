# Session prompt — hardware test on an original DS ("phat") and a DS Lite

Copy the block below as the first message of a new Claude Code session opened in
`D:\projets\programmation\DS\firmware\nioufw`. Prepared on 2026-10-07; to be run when an original DS
is at hand.

---

Read `docs/method/session_handoff.md` (section 00), `docs/analysis/spec_work/open_points.md` and
`kameware/docs/spec/12_versions_variants.md` §12.3–§12.4, §12.11, §12.13.

Goal: close the last **blocking** open point of the reverse engineering and the hardware data
needed to support the original DS in the replacement firmware:
- **OP-51 (blocking)** — PMIC register 4 on an original DS: what the register returns on a DS and
  on a DS Lite, whether writing it is harmless on a DS, and whether bit 6 reliably identifies a
  DS Lite (proposed runtime model detection, spec 12 §12.3.2, spec 11.G).
- **OP-53** — a real DS calibration block: the RF type byte (flash 0x40: 2 = RF2958 or 5?) and the
  RF tables, to check spec 12 §12.11 (type 2 sequences).
- Check whether the ARM9 can run anything useful after the switch to GBA mode (step 2 below).
- Optional, same run: OP-37 (RF chip name: photograph the radio chip of both consoles), and any
  value useful for spec 12 §12.4 (power-management control register value after boot: 0x0D on DS,
  0x01 on DS Lite expected; backlight state).

Work to do:
1. Extend the homebrew dumper `tools/fw_dumper` (devkitARM/libnds, writes the firmware flash to the
   SD card) into a "hardware report" build that, in one run:
   - dumps the whole 256 KB firmware flash (as now), plus the flash chip ID (JEDEC/RDID) and status
     register;
   - reads the power-management chip (PMIC) registers 0..4 through SPI (device 0, read bit 0x80)
     without writing them, and prints/saves them;
   - prints the header console type (flash 0x1D), the identifier (0x08), the RF type (0x40) and the
     calibration CRC check result;
   - saves everything in a text report next to the dump (`fw_report.txt`), with the console model
     the user enters (DS / DS Lite) for traceability.
   Read-only on the PMIC by default; a second, explicit menu entry may test a write of register 4
   on the DS (value read back, restored afterwards) only after asking for confirmation on screen.
2. Second, separate test program `tools/gbamode_arm9_test` (devkitARM/libnds): **does the ARM9 keep
   running after the switch to GBA mode, and can it still reach any hardware?** The original firmware
   halts the ARM9 for ever (interrupts off, wait-for-interrupt in ITCM) before the ARM7 calls the
   BIOS `SetPause2Agb` (spec 05 §12.3, spec 03 §3.18); public documentation says the ARM9 and the
   DS-only hardware are disabled in GBA mode, which has never been checked here.
   - Reproduce the original sequence (spec 05 §12.3: ARM9 state 9 / ARM7 state 10 handshake through
     0x027FF880/0x027FF884, EXMEMCNT bit 14, VCOUNT = 200, ARM7 BIOS switch) **except** that the ARM9
     does not halt: it runs from ITCM a loop that produces observable effects without needing main
     memory, and keeps a counter in DTCM.
   - Observable effects, tried one after the other (one build option each): power LED blinking or
     backlight change through the PMIC (SPI is on the ARM7 bus, so expect nothing; this checks the
     reasoning); Rumble Pak in slot 2 driven from the ARM9 (writes to 0x08000000-area, as spec 04
     §4.12); writes to the sub 2D engine / VRAM of the screen not used by the GBA picture; a pattern
     written to main memory and to ITCM/DTCM, read back after a warm reset if any survives (it will
     not survive a power cycle: document what can be read).
   - Run it with a real GBA cartridge (any game) and without one; on a DS Lite, and on an original DS
     if available. Record what happens (screen, LED, rumble, sound) and compare with the expected
     "ARM9 inert".
   - Result goes to spec 03 §3.18 / spec 05 §12.3 (state of the ARM9 after the switch) and to
     `kameware/docs/design/feature_catalogue.md` (G1 border, F11 GBARunner: confirms that anything active
     during a GBA game needs the emulation route).
3. Build both programs, give the user the `.nds` files and the instructions (run on a DS and on a
   DS Lite from a flash cartridge, copy back the dumps and reports, describe what was seen).
4. When the files come back: put the dumps in `D:\projets\programmation\DS\firmware\dump\` (outside
   the repo), extract them with `tools/fw_extract`, compare the code with `noflashme/fw5.bin`
   (`tools/variants/project.py`), decode the calibration block, and update spec 12 (§12.3, §12.11,
   §12.13), spec 11.G, `docs/analysis/spec_work/open_points.md` (OP-51, OP-53, OP-37), and the feature catalogue
   line T2 (`kameware/docs/design/feature_catalogue.md`).

Rules: project rules in `CLAUDE.md` (clean room, English in code and docs, French in chat); never run
`python -` from stdin; per-console data (MAC, calibration) stay out of the repository.
