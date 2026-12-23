# Open points tracker

Single list of every open point of chapters 01–12 of the behaviour specification. Each chapter's
"Open points" section keeps its own text; every item there carries the `OP-NN` id(s) used here.
Ids are stable: a settled point keeps its id and changes status (never renumber).

**Status 2026-10-07.** Every category-C point is closed: 37 settled from code/data and OP-06
accepted, OP-02 settled for its meaning with its rationale accepted (evidence: `op_results_A.md`,
`op_results_B.md`, `op_results_C.md`). The two blocking C points are settled (OP-09 RTC transfer,
OP-24 touch calibration). **20 points remain open**, none of them answerable from the material at
hand:
- **E (melonDS bench, 11)**: OP-16, OP-17, OP-18, OP-19, OP-22, OP-25, OP-29, OP-31 (narrowed to
  measuring the WM/ARM9 per-scan round trip), OP-43, OP-50, OP-55.
- **H (real hardware, 4)**: OP-34, OP-35, OP-37, **OP-51** (PMIC register 4 on an original DS).
- **D (missing dumps/ROMs, 5)**: OP-53, OP-54, OP-56, OP-57, OP-58. OP-52 accepted (2026-10-07):
  iQue and Korean consoles are out of scope (no hardware to test on).

The only **B** point still open is **OP-51** (hardware). Per the definition of done below, reversing
also needs the 6 open U points (OP-16, 17, 25, 31, 43, 53) settled or explicitly accepted; they
need the bench or a DS phat dump.

**Definition of done.** Reversing is complete when no **B** point is open; **U** points are settled or
explicitly accepted; **A** points may stay open.

## Legend

| Field | Values |
|-------|--------|
| Category | **C** = can be settled by reading code/data we have (`src/match`, Ghidra exports, dumps in `firmware/dump` and `dump/variants`, ROMs in `firmware/roms`, BIOS dumps, `ntr_bootrom` source); **E** = needs the melonDS bench (`emulator_tests.md`); **H** = needs real hardware (DS Lite and/or original DS); **D** = needs a dump/image we do not have (iQue, Korean, a real DS flash with its calibration block, other game ROMs) |
| Importance | **B** = blocking (the clean-room firmware cannot behave correctly without it); **U** = useful (a detail, a default, an edge case); **A** = anecdotal (curiosity, original quirk not reproduced) |
| Status | `open` / `settled (date, where)` / `accepted (reason)` |

## Summary (2026-10-07, after the category-C pass)

Points still **open** (category × importance):

| Category \ Importance | B | U | A | Total |
|-----------------------|---|---|---|-------|
| C — code/data at hand | 0 | 0 | 0 | 0 |
| E — melonDS bench     | 0 | 5 | 6 | 11 |
| H — real hardware     | 1 | 0 | 3 | 4 |
| D — missing dump      | 0 | 1 | 4 | 5 |
| **Total**             | **1** | **6** | **13** | **20** |

Open: 20. Settled: 38 (all category C, 2026-10-07; OP-02's rationale accepted). Accepted: 2 (OP-06; OP-52 out of scope).
Total: 60. (Before this pass: 60 open — C 2/20/17, E 0/5/6, H 1/0/3, D 0/2/4.)

## Points

Locations link to the chapter's "Open points" section; the section the question is about is given
in the description when it helps.

[c01]: 01_overview.md#11-open-points-of-this-chapter
[c02]: 02_flash_image.md#212-open-points
[c03]: 03_arm7_boot.md#322-open-points
[c04]: 04_arm9_boot.md#419-open-points
[c05]: 05_pxi_shared_memory.md#14-open-points
[c06]: 06_gui_screens.md#615-open-points
[c07]: 07_pictochat.md#715-open-points
[c08]: 08_download_play.md#812-open-points
[c09]: 09_wifi.md#914-open-points
[c10]: 10_gui_data.md#1012-open-points
[c11]: 11_annexes.md#11h-open-points
[c12]: 12_versions_variants.md#1213-open-points

### System, boot and flash image (chapters 01–05)

| ID | Where | Title | Description | Cat | Imp | Status / method hint |
|----|-------|-------|-------------|-----|-----|----------------------|
| OP-01 | [01 §11][c01], [04 §4.19][c04] | ITCM routine 0x01FF8084 | Role of the ITCM routine placed by the crt0 autoload and called once at ARM9 boot state 2. | C | U | settled (2026-10-07, ch. 04 §4.7.4): register handshake with one Slot-2 device (Nintendo maker, game code 0, 32-byte code signature at 0x08000180); writes no firmware state. |
| OP-02 | [01 §11][c01], [03 §3.22][c03], [11 §11.H][c11] | Meaning of the "ac" mark / 0x027FF87A | What the "ac" mark of a card means and why it selects the in-place old-game WiFi patch (0x027FF87A = 1, ch. 03 §3.17). | C | A | settled (2026-10-07, ch. 04 §4.2 step 6, ch. 03 §3.17): "ac" = start of the 0x88-byte authentication block ('a','c',1,0 + RSA-1024 + serial) appended after the used ROM area of signed (Download Play) cards. Rationale for the in-place patch: accepted (not explained by code). |
| OP-03 | [01 §11][c01] | GBA item greying reachability | The main menu greys the GBA item on Game Pak removal, but the power update stops the ARM9 first when a GBA cartridge was detected: greying looks reachable only for a non-GBA Game Pak. | C | A | settled (2026-10-07, ch. 04 §4.14.3): greying reachable for a non-GBA Game Pak; for a GBA cartridge only for one frame, then termination. |
| OP-04 | [01 §11][c01] | Wrong GUI address in `docs/legacy/arm7_firmware.md` | `docs/legacy/arm7_firmware.md` §3 lists the ARM9 GUI at 0x02000000 instead of its run address 0x02358B20. | C | A | settled (2026-10-07, `docs/legacy/arm7_firmware.md` §3): already 0x02358B20; row reordered and annotated. |
| OP-05 | [02 §2.12][c02], [12 §12.13][c12] | Header 0x22/0x24 and 0x14 bits 13..15 | Meaning of header halfwords 0x22/0x24 (0x7EC0/0x7E40 in fw1/fw2, other values later) and of bits 13..15 of 0x14; no firmware code reads them. | C | U | settled (2026-10-07, ch. 02 §2.1.2, ch. 12 §12.13): no reader anywhere (BIOS reads 0x00..0x1F, retail ARM7 BIOS uses bits 0..12 of 0x14); write the per-version values. |
| OP-06 | [02 §2.12][c02] | Huffman part header top bytes | Meaning of the 0x80 top bytes of words 0 and 1 of the Huffman part header and of the ×4 stored length (unused by the code). | C | A | accepted (2026-10-07, ch. 02 §2.3.2): top bytes read by no code, ×4 is the encoding the ARM7 undoes; intent not recoverable; reproduce as observed. |
| OP-07 | [02 §2.12][c02] | Retail BIOS on header-0x06 CRC mismatch | Retail BIOS behaviour when the header 0x06 CRC does not match (prototype source: ARM9 hangs, ARM7 clears the card secure area). | C | U | settled (2026-10-07, ch. 02 §2.5.2): retail BIOS = source: error flag 0x027FF82C, 64 KB main RAM cleared, both CPUs hang (black screen). |
| OP-08 | [02 §2.12][c02] | Reader of the settings alarm flags (0x56) | Whether anything in the menu reads the alarm flags at user-settings 0x56 (only hour/minute readers were found). | C | U | settled (2026-10-07, ch. 02 §2.8.2): nothing reads or modifies 0x56; carried unchanged in the alarm block. |
| OP-09 | [03 §3.22][c03] | RTC command byte and CS polarity | Exact RTC command-byte bit layout and CS polarity of the library GPIO routines (only start and command routines inspected). | C | B | settled (2026-10-07, ch. 03 §3.10.1): CS active high, SCK idles high, data latched on the rising edge, LSB first; command = 0x06 | bit-reversed register code << 4 | 0x80 for read. B point closed. |
| OP-10 | [03 §3.22][c03] | IE bit of the BIOS card handler | Which IE bit the BIOS card handler uses during the background load, and whether the BIOS loader enables it itself. | C | U | settled (2026-10-07, ch. 03 §3.4.3, §3.15.2): IE bit 19 (card transfer complete); the retail BIOS loader enables it (and IME = 1) and disables bits 19/20 at the end. |
| OP-11 | [05 §14][c05] | Card lock during the BIOS loader | Card bus ownership while the BIOS loader runs (ch. 05 §11.2): does the BIOS take the card lock itself? | C | U | settled (2026-10-07, ch. 05 §11.2): the BIOS takes no lock; exclusion by sequencing. |
| OP-12 | [03 §3.22][c03] | Main thread blocking during worker reads | Whether the main thread really blocks while the worker reads (direct wake-up of a lower-priority thread in the pre-3.0 thread system); timing only. | C | A | settled (2026-10-07, ch. 03 §3.3, §3.12): yes, by preemption (worker priority 14 outranks main 16). |
| OP-13 | [03 §3.22][c03] | Purpose of the boot-time radio programming | Why the ARM7 boot programs the radio (power state left to the RF chip); behaviour itself is specified (ch. 09). | C | A | settled (2026-10-07, ch. 03 §3.13, ch. 09 §9.4.1): the sequence ends with the WL `WShutdown` — the module is left in its lowest-power state (a shutdown, not an enable). |
| OP-14 | [03 §3.22][c03] | ARM9 reaction to the unsolicited (0x66, 4) PM word | What the ARM9 does when it receives the unsolicited PM word of ch. 03 §3.7.4. | C | U | settled (2026-10-07, ch. 03 §3.7.4): completes any pending ARM9 PM request early with result 4 and releases the PM lock; otherwise no effect. |
| OP-15 | [04 §4.19][c04] | CP15 region 2 | The CP15 region table (ch. 04 §4.1.2) read from literals lacks region 2 (SDK "sound data"); confirm. | C | U | settled (2026-10-07, ch. 04 §4.1.2): region 2 never programmed (BIOS neither); only AP none and cache off written. Replacement: write it disabled. |
| OP-16 | [04 §4.19][c04] | Alarm texts 94/95 swapped | The English alarm label texts 94/95 look swapped with respect to their use (waiting vs ringing). | E | U | open — melonDS: set the alarm, screenshot waiting and ringing states. |
| OP-17 | [04 §4.19][c04] | Pop-up Yes/No order | The "yes" label receives text 53 ("No") and vice versa; the on-screen order (No left, Yes right) is inferred from rectangles. | E | U | open — melonDS screenshot of the pop-up. |
| OP-18 | [04 §4.19][c04] | Picture after card/Game Pak removal | Visual result of the termination after a card or Game Pak removal while awake (frozen picture or black). | E | A | open — melonDS cart eject while in the menu. |
| OP-19 | [04 §4.19][c04] | Invalid card banner | An invalid card banner leaves an empty title and blank icon (derived, not observed). | E | A | open — melonDS with a ROM whose banner CRC is corrupted. |
| OP-20 | [05 §14][c05] | ARM9 resume on the all-zero PM word | Confirm that ARM9 resume on the all-zero PM wake-up word (ch. 05 §5.5 step 6) does not depend on the "sleep end" flag. | C | U | settled (2026-10-07, ch. 05 §5.5): halt ends on any FIFO receive; the word releases the PM lock; sleep-end flag never tested (old PM library). |
| OP-21 | [05 §14][c05] | Boot-block clearing order | Whether a replacement must keep the ARM9-clears-boot-block-first ordering (ch. 05 §10.2) or may add an explicit marker. | C | U | settled (2026-10-07, ch. 05 §10.2): order guaranteed by the PXI start-up handshake; no external reader; a marker is optional. |

### GUI, PictoChat, Download Play, WiFi, data (chapters 06–10)

| ID | Where | Title | Description | Cat | Imp | Status / method hint |
|----|-------|-------|-------------|-----|-----|----------------------|
| OP-22 | [06 §6.15][c06] | Bar "frame hidden" offset | Visual role of the bar "frame hidden" offset (ch. 06 §6.3.5) beyond the flag and the 24-px slide. | E | A | open — melonDS screenshots with the flag set. |
| OP-23 | [06 §6.15][c06] | Private-use glyph pictures | What the private-use glyphs depict (their keyboard order is known, §6.10.2). | C | A | settled (2026-10-07, ch. 06 §6.10.2): buttons, faces, weather, suits, arrows, room letters, start-up mode icons, PictoChat logo letters, Download Play waiting frames. |
| OP-24 | [06 §6.15][c06] | Touch-screen calibration arithmetic | Exact two-point calibration arithmetic (rounding, fixed-point scale); only a linear formula is given, and saved values must give identical pointer positions in games. | C | B | settled (2026-10-07, ch. 06 §6.9.3): exact TP arithmetic (8-bit fixed-point dot size, origin ×4, reciprocal 2^28/dot, `>> 22` conversion, clamping); callers ignore a failed computation. B point closed. |
| OP-25 | [06 §6.15][c06] | Settings "Turn Alarm On" path | Confirm that the alarm path from the settings (Rumble Pak detection, sub-mode timings) behaves like the boot menu alarm. | E | U | open — melonDS with the Rumble Pak add-on. |
| OP-26 | [07 §7.15][c07] | PictoChat alternative melodies | Three of the four L+D-pad melody blocks are rejected by the player (zero note length), suggesting a layout shifted by one byte, possibly from older firmware. | C | U | settled (2026-10-07, ch. 07 §7.11.5): blocks, sender and validation identical fw1–v7; no version plays L+Up/Left/Right; send the bytes unchanged. |
| OP-27 | [07 §7.15][c07] | PictoChat CLOSE packet | Purpose of the CLOSE packet (ch. 07 §7.9.3), sent on MP-end and ignored by every receiver. | C | A | settled (2026-10-07, ch. 07 §7.9.3): ignored by every version's receivers; keep-alive filler, optional. |
| OP-28 | [07 §7.15][c07], [08 §8.12][c08] | Exact message texts | Exact wording of PictoChat texts 6, 8–14, 34, 59–61, 70, 72 and Download Play messages 62, 63, 69–72, 74 and button labels 35, 37, 39, 41, 42. | C | U | settled (2026-10-07, ch. 10 §10.7.4): all six message files decoded; wording and placeholders recorded. |
| OP-29 | [07 §7.15][c07] | PictoChat 2-dot display offset | BG1 is shown at vertical offset 18 while canvas row 0 is touch y 16 (pen/ink shift?). | E | A | open — melonDS: draw at a known touch point and compare. |
| OP-30 | [07 §7.15][c07], [12 §12.13][c12] | PictoChat with older firmware | On-air behaviour with older firmware (original DS) assumed identical; the fw1/fw2 state machine was compared only at packet level, timings (search/host periods) not extracted. | C | U | settled (2026-10-07, ch. 12 §12.10.1): same frames/formats, mixed rooms work; fw1/fw2 timing and handshake differences listed. Two-instance emulator interop test optional. |
| OP-31 | [08 §8.12][c08] (§8.4.7) | Real time of lifetime/lock units | Download Play "lifetime" and "lock" units are counted per scan completion; their real duration depends on the WM scan behaviour. | E | U | open, narrowed (2026-10-07, ch. 08 §8.4.7, ch. 09 §9.9): one unit = one passive one-channel scan completion, ≤ `maxChannelTime` (10 ms; 220 ms = 22 units while locked) + overhead, shorter when a beacon is heard; 6001 ≈ ≤ 60 s, 801 ≈ ≤ 8 s. Remaining: measure the WM/ARM9 per-scan round-trip overhead (melonDS / hardware). |
| OP-32 | [08 §8.12][c08] | Authentication code header and serial | Meaning of the first 4 bytes of the authentication code and of the serial word *(inferred: "ac" mark + version, per-program serial)*. | C | A | settled (2026-10-07, ch. 08 §8.8.1, §8.8.6): header always `61 63 01 00` ('a','c',1,0, cf. OP-02); the serial is an opaque per-program number used only inside the digest. |
| OP-33 | [08 §8.12][c08], [11 §11.H][c11] (05 §10.1) | BIOS words 0x027FF812/814 | Meaning of the BIOS words 0x027FF812/0x027FF814 and why 0x027FF814 is cleared before the hand-over (card control bits at the next ARM9 start, ch. 05 §10.1). | C | U | settled (2026-10-07, ch. 05 §10.1, ch. 11 §11.G, ch. 08 §8.12): 0x027FF812 = BIOS "normal-mode-only card" flag; 0x027FF814 = BIOS/SDK "on debugger" flag (debugger buffer 1), cleared so a downloaded child never takes debugger paths. |
| OP-34 | [09 §9.14][c09] | MP-ACK content | The u16 at MP-ACK body +0 ("tmptt") and the hardware rule for the bitmap at +2 (frame generated by the MAC). | H | A | open — capture on hardware; matters for emulators, not for the firmware. |
| OP-35 | [09 §9.14][c09] | Null reply conditions | Conditions under which the MAC sends the 0x0158 null frame are inferred, not traced. | H | A | open — hardware capture. |
| OP-36 | [09 §9.14][c09] | Calibration byte 0x162 | The covered calibration area ends at 0x163 but the type-3 tables end at 0x133; byte 0x162 is read by no traced path. | C | A | settled (2026-10-07, ch. 09 §9.14, ch. 02 §2.6): 0x162–0x163 are CRC-covered bytes past the driver table layout (ends 0x161); read by nothing; copy verbatim. |
| OP-37 | [09 §9.14][c09] | RF type 3 chip name | The reference block (41 init entries, 2 channel registers) matches MM3218 constants while handled as type 3 (MM3156); the chip name is uncertain. | H | A | open — behaviour fully defined by the block; identify the chip on a board. |
| OP-38 | [09 §9.14][c09] | MLME timeout units | Units of the MLME timeouts (2000 for join/auth/assoc, `maxChannelTime`) assumed to be milliseconds. | C | U | settled (2026-10-07, ch. 09 §9.9): milliseconds, `ms × 33514 / 64` OS ticks (SetupTimeOut). |
| OP-39 | [09 §9.14][c09] | Workaround bit 0x80 (MP NAV) | Effect of WL workaround bit 0x80 not traced. | C | U | settled (2026-10-07, ch. 09 §9.14): no effect (its only use is compiled out of `InitMac`). |
| OP-40 | [09 §9.14][c09] | Diagnostics vs WMStatus versions | Effect of the diagnostics on the MAC/RF/BBP versions reported to the ARM9 not checked. | C | A | settled (2026-10-07, ch. 09 §9.9, ch. 05 §8.1): versions independent of diagnostics; any self-test/CRC failure makes WL refuse every command (result 6) and WM Initialize fail (errcode 1, command 0x0304), not a flash error. |
| OP-41 | [09 §9.14][c09] | `CheckPllLock` without caller | `CheckPllLock` exists in the WL sources but no firmware caller was found. | C | A | settled (2026-10-07, ch. 09 §9.14): dead code, linker-stripped (absent from parts 2 and 4); not to be implemented. |
| OP-42 | [10 §10.12][c10] | JNCD +0x18 / JNLL +0x04 | Meaning of `JNCD` +0x18 (= 2) and of `JNLL` header +0x04 (varying, never read). | C | A | settled (2026-10-07, ch. 10 §10.4.1, §10.5): neither field read; write 2 / any value. |
| OP-43 | [10 §10.12][c10] | Roles of some sound sequences | Roles of sequences 0, 24, 46 and the distinction between 7/9/11 (keyboard) and 21–23 (log messages). | E | U | open — trace variable call sites (C), then listen in melonDS. |
| OP-44 | [10 §10.12][c10] | Default allocation of players 8..15 | No PLAYER info in the archive; confirm the default allocation used by the sound library for players 8..15. | C | U | settled (2026-10-07, ch. 10 §10.8.1): no player record; early-library defaults (one sequence per player) and priority/stealing rules documented. |
| OP-45 | [10 §10.12][c10] | Text id → item table 0x023304A8 | Role of the 16-bit table read by `text_get_item_index` (part 1). | C | U | settled (2026-10-07, ch. 10 §10.5.4): per-message index of the text item used when a label is created by message id. |
| OP-46 | [10 §10.12][c10] | Theme palette 0 / grey palette 11 | Whether theme palette index 0 (0x0014) and grey palette index 11 are visible anywhere. | C | A | settled (2026-10-07, ch. 10 §10.2.3): neither colour is ever visible. |
| OP-47 | [10 §10.12][c10] | Trailing data of the PictoChat log screen | Origin of the data after row 2 of the PictoChat log screen (likely authoring leftovers). | C | A | settled (2026-10-07, ch. 10 §10.3.2): blank character-0 entries, never read; export leftovers, not reproduced. |

### Annexes and versions (chapters 11–12)

| ID | Where | Title | Description | Cat | Imp | Status / method hint |
|----|-------|-------|-------------|-----|-----|----------------------|
| OP-48 | [11 §11.H][c11] | ARM9 SWI stub encodings | SWI encodings of the ARM9 stubs are assumed from the SDK, not re-verified one by one (11.E.1). | C | U | settled (2026-10-07, ch. 11 §11.E): SWI numbers verified; ARM9 IntrWait (0x04) and Halt (0x06) unused; table corrected. |
| OP-49 | [11 §11.H][c11] | ARM9 timer and DMA channels | Timer and DMA channel assignment on the ARM9 (tick, alarms, graphics DMA) follows the SDK convention, not traced per call (11.A.3). | C | U | settled (2026-10-07, ch. 11 §A.3): timer 0 tick, timer 1 alarms, timers 2/3 unused; DMA 3 graphics, DMA 2 wireless, DMA 0 Game Pak header copy, DMA 1 unused. |
| OP-50 | [11 §11.H][c11] | Settings save failing 8 times | Visible result of a settings save that fails 8 times (no UI path found, 11.D D10). | E | A | open — confirm no UI path in code, or inject flash write failures in melonDS. |
| OP-51 | [11 §11.H][c11], [12 §12.13][c12] | PMIC register 4 on a DS | PMIC register 4 writes on non-Lite hardware, the value read on a DS, and the reliability of bit 6 as a DS Lite flag (ch. 12 §12.3.2, ch. 11.G). | H | B | open, DS Lite done (2026-10-17, `RECOVERY.NDS`): register 4 reads 0x4B, bit 6 stays set when 0 is written (read-only model bit), bit 0 is writable, the value restores. Remaining: an original DS (same test, `kameware/docs/design/hardware_test_procedure.md` step G). |
| OP-52 | [12 §12.13][c12] | Missing firmware dumps | iQue DS / DS Lite, Korean DS Lite, later DS Lite revisions, any DS revision not in the pack: console type values and model-specific code unknown. | D | U | accepted (2026-10-07): iQue and Korean consoles out of scope, no hardware to test on; later DS Lite revisions welcome if a dump appears. |
| OP-53 | [12 §12.13][c12] | Real DS calibration block | Every image in the pack has a blank wireless block; a real DS block is needed to confirm RF type (2 or 5) and table contents, and to test §12.11. | D | U | open — dump the flash of an original DS with `tools/fw_dumper`. |
| OP-54 | [12 §12.13][c12] | Super Mario 64 DS records not checked | `ASME` record not checked against an image (pointers inferred), Rev 1 and `ASMK` not examined (§12.6.2). | D | A | open — needs those ROMs. |
| OP-55 | [12 §12.13][c12] | Super Mario 64 DS overlay check | Why the overlay check stops after overlay 0x66, and whether 0x02005000..0x020052B7 are really unused by the child. | E | A | open — run the child in melonDS with breakpoints. |
| OP-56 | [12 §12.13][c12] | fw6 second words, other games | The fw6 second words (null-key mode 1, §12.6.3) are verified on `ADMP`/`ABLJ` only; `ADMJ`/`ADME`, `ADMx` Rev 1 and `AM9J` inferred. | D | A | open — needs those ROMs. |
| OP-57 | [12 §12.13][c12] | fw6 `NTRJ` / GGID 0x51 entry | Attribution to the Sonic Rush Download Play child rests on the shared patch address only; the child's GGID was not checked. | D | A | open — needs the game ROM. |
| OP-58 | [12 §12.13][c12] | Game titles and SDK versions | `ASME`, `ATGJ`, `ASCx`, `AM9J`, other `ADMx`/`AYAJ` revisions and the Sonic Rush child identified from No-Intro only, SDK versions unread. | D | A | open — needs those ROMs. |
| OP-59 | [12 §12.13][c12] | Part 5 sound bytes field names | Exact field names of the SDAT information table bytes (§12.9.2). | C | A | settled (2026-10-07, ch. 12 §12.9.2): SSAR sequence records — player number of seq 29 and seq 42 (offset 0x073B9), player priority of seq 43. |
| OP-60 | [12 §12.13][c12] | PictoChat backdrop colour fw1–fw3 | The backdrop colour constant moved in fw1–fw3 and its projection is ambiguous. | C | A | settled (2026-10-07, ch. 12 §12.9.1): fw1/fw2 write no backdrop (0x3D06 stays), fw3 0x01E0, fw4 0x03FF, fw5–v7 0x741B. |
