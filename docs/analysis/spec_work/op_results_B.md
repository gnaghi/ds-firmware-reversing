# Open points — results of batch B (2026-10-07)

Scope: category-C points OP-23, OP-24, OP-26, OP-27, OP-28, OP-30, OP-32, OP-42, OP-44, OP-45,
OP-46, OP-47, OP-59, OP-60. Chapters edited: 06, 07, 08, 10, 12 only. Changes wanted in other files
(01–05, 09, 11, `open_points.md`) are given at the end of each section and in the last section.

---

## OP-23 — Private-use glyph pictures

**Answer.** Rendered from the font 0 (9×12) and font 3 (11×15) bitmaps of part 5:
E000–E003 A/B/X/Y buttons; E004/E005 L/R; E006 + Control Pad; E007 alarm clock; E008–E00B faces
(smile, angry, surprised, neutral); E00C–E00F sun, cloud, umbrella, snowman; E010/E011 "!"/"?" in a
filled square; E012 envelope; E013 mobile phone; E014 calibration mark (small cross in a filled
square); E015–E018 spade, diamond, heart, club; E019–E01C thick arrows right/left/up/down;
E020–E027 (font 3 only) Download Play waiting animation frames; E028 thin ×; E029–E02C boxed A–D
(PictoChat room marks); E02D/E02E auto / manual start-up mode icons; E030–E035 PictoChat logo
letters P I C T H A (message 10 = P I C T {E008} C H A T); E036 square with diagonals, unused.
Advances recorded for a reimplementation.

**Evidence.** Font 0 code map 0x023A74A4 / glyphs 0x023A7E2C, font 3 0x023A73E4 / 0x023A7788 (part 5);
uses: messages 0–5, 10, 19, 25, 27, 31–42, 126, 163; code `CHAR_ROOM` 0xE029 (gui_chat_net.c),
`DL_DOT_CHAR` 0xE020 (gui_dlplay.c); E036 only in the font 0 code map.

**Chapters edited.** 06 §6.10.2 (table "Private-use glyph pictures"), §6.15 item 2.
**Status.** settled (2026-10-07, ch. 06 §6.10.2).

---

## OP-24 — Touch-screen calibration arithmetic (blocking)

**Answer.** Exact algorithm (NitroSDK 3.0 TP routines, older `TP_SetCalibrateParam` without
NULL/zero checks), now in ch. 06 §6.9.3:

1. Parameters from the two points (`TP_CalcCalibrateParam @ 0x0232EB78`): fail if a raw value
   ≥ 0x1000, a dx ≥ 256, a dy ≥ 192, or dx1 = dx2, dy1 = dy2, rx1 = rx2, ry1 = ry2.
   `xDot = trunc(((rx1 − rx2) << 8) / (dx1 − dx2))` (hardware divider, 32/32, truncation toward 0);
   fail if outside s16; `x0 = s16(((rx1 + rx2) << 8 − (dx1 + dx2)·xDot) >> 7)` (arithmetic shift, low
   16 bits). Same for y (x fields are already written when y fails). x0 = 4 × raw at pixel 0.
2. Apply (`TP_SetCalibrateParam @ 0x0232EDC0`): `xInv = trunc(0x10000000 / xDot)`, same for y; flag set.
3. Convert (`TP_GetCalibratedPoint @ 0x0232EAB0`): not calibrated → raw copy; touch = 0 → (0, 0);
   `px = ((4·raw.x − x0)·xInv) >> 22` (64-bit product), keep low 16 bits as s16, clamp 0..255
   (y: 0..191). touch and validity copied.
4. Stored values: raw = (4th + 5th stable sample) / 2 (floor), dx/dy fixed (32, 32), (224, 160).
5. Quirk: the three callers (`tp_apply_calibration @ 0x02326FF8`, `calib_state_move_target @
   0x0235C0E8`, `calib_apply_saved @ 0x0235C2E4`) ignore the failure result; on failure the local
   parameter block is applied uninitialised / half written (e.g. all-zero settings after defaults).
   Recommended fallback documented.

Games recompute their own conversion from the 12 stored bytes, so game compatibility depends only on
the stored values; the arithmetic fixes the firmware's own pointer positions.

**Chapters edited.** 06 §6.9.3 (rewritten), §6.15 item 3.
**Status.** settled (2026-10-07, ch. 06 §6.9.3).

**Text for other chapters.**
- ch. 04 §4.x boot state 2 (table row "2"): after "apply the touch-panel calibration of the settings
  (two calibration points → calibration parameters)" add: "(exact arithmetic and the
  failure quirk: ch. 06 §6.9.3; the result of the computation is not checked)".
- ch. 02 §2.8 (settings 0x58..0x63, "Touch calibration" bullet): replace "All zero after the
  defaults, which means uncalibrated." with "All zero after the defaults. Zero values make the
  parameter computation fail; the original then applies undefined parameters until the
  calibration screen runs (ch. 06 §6.9.3). Field types: raw X/Y u16, screen X/Y u8 (always 32, 32
  and 224, 160 when written by the firmware)."

---

## OP-26 — PictoChat alternative melodies

**Answer.** The four L+D-pad 26-byte blocks are byte-identical in fw1–fw7 (found at the projected
addresses of each version), and the sender (`net_send_drawing`), the receiver
(`chat_play_melody`, `melody_request` masked-identical) and the validation (`melody_note_count`
identical) are the same in all versions. So no version ever plays L+Up/Left/Right (rejected: frames
per note 0); L+Down has type 1 and plays the default melody. There is no older layout under which they
were valid on air. Read one byte earlier they would be valid (authoring offset error, inferred).
A reimplementation sends the bytes unchanged.

**Evidence.** v7 data 0x02373654/0x0237366E/0x02373688/0x023736A2; fw1 part 3 file offset 0x1A6F8
(+0x1C..), fw2 0x1A718, fw3 0x1AB38, fw4/fw5/fw7 0x1AB18, fw6 0x1AB58; `proj_fw*.tsv`.
**Chapters edited.** 07 §7.11.5 (table of the blocks), §7.15 item 1.
**Status.** settled (2026-10-07, ch. 07 §7.11.5).

---

## OP-27 — PictoChat CLOSE packet

**Answer.** Sent by `wm_send_close @ 0x0236ADB4` on each MP-end indication when the MP send queue is
idle (host side), carrying the current MAC table. Both receivers (`wm_child_port_recv @ 0x0236A91C`,
`wm_parent_port_recv @ 0x0236A9E4`) ignore type 5, and they are identical (masked) in fw1–fw7; fw1/fw2
use the same receivers behind a dispatcher without state check. No version reacts to it: filler /
keep-alive (purpose inferred); optional for interoperability.

**Chapters edited.** 07 §7.9.3 (CLOSE row), §7.15 item 2.
**Status.** settled (2026-10-07, ch. 07 §7.9.3).

---

## OP-28 — Exact message texts

**Answer.** All six BMG files decoded (part 5 0x023D6860..). English wording, placeholders
(U+2229 name, first occurrence; U+22BF room glyph, every occurrence) and users listed for ids 6,
8–14, 33–35, 37, 39, 41, 42, 59–63, 69–72, 74. Messages 64, 65 exist but are not opened by the
Download Play code. Only short UI strings quoted.

**Chapters edited.** 10 new §10.7.4; 07 §7.3.3 (pop-up texts), §7.4.8 (system message texts),
§7.15 item 3; 08 §8.12 item 1.
**Status.** settled (2026-10-07, ch. 10 §10.7.4).

---

## OP-30 — PictoChat with older firmware (fw1/fw2)

**Answer.** Frames, GGID, room-info version 4, kinds, channel rule, ports and packet layouts are the
same, so mixed rooms work. Differences: join search 1000 + 700 × (rand mod 5) ms; lone-parent join
delay ≈ 802 ms; lone-parent lifetime 3000 + 1000 × (rand mod 3) ms, no safety alarm; scan channel time
30 ms; beacon period fixed 200 (parent parameter template); random seeded from the MAC; fw1 lacks the
game-info-length test (fw2 has it); MP fixed-frequency off; port-12 handshake simpler (TABLE at MP
start and on each HELLO, no MP_PARENT/MP_CHILD states); re-forming keeps MAC slots (no entry-0 swap);
32-entry send queue. fw3–fw6 identical to v7. A v7-following reimplementation already accepts all of
it. Optional: two-instance emulator test (category E) to confirm on air.

**Evidence.** Per-function diffs (vdis.py) — addresses in ch. 12 §12.10.1 (fw1: wm_enter_room
0x0236B6B0, wm_parent_found 0x0236A2E8, wm_parent_started 0x0236B0FC, wm_beacon_sent 0x0236B078,
wm_set_scan_param 0x0236A3B8, template 0x0237367C (fw2 0x023736C0), wm_start_mp 0x0236AA34,
wm_mp_callback 0x0236A970, wm_port_callback 0x0236B160…).
**Chapters edited.** 12 new §12.10.1, §12.10 table PictoChat row, §12.13; 07 §7.15 item 7.
**Status.** settled (2026-10-07, ch. 12 §12.10.1); emulator interop test optional.

---

## OP-32 — Authentication code header and serial

**Answer.** In every signed image at hand the block (0x88 bytes at the ROM used-size offset) starts
with `61 63 01 00` ("ac", 1, 0); serials: AYAJ 0x02ABF11E, ABLJ 0x03A6594F, A2DP 0x145C1EA4, ASMP
0x01F2D56B, ASMJ 0x0189EC53, embedded NTRJ child (in ADMP and in ABLJ, same child) 0x034472AC; ADMP
card itself unsigned (0xFF). The serial is an opaque per-program number. The firmware ignores the
mark and uses the serial only as 4 bytes of the digest; nothing else to reproduce.

**Chapters edited.** 08 §8.8.1 table, new §8.8.6, §8.12 item 4.
**Status.** settled (2026-10-07, ch. 08 §8.8.6). (How the signing tool derives the serial is
unknown and irrelevant.)

**Info for OP-57/OP-58 owners.** ADMP and ABLJ both embed the same child "NINTENDO    " / `NTRJ`
(used size 0x5EC00, at ADMP 0x2A237D4, ABLJ 0x5EF064) — useful when attributing the fw6 `NTRJ` entry.

---

## OP-42 — JNCD +0x18 / JNLL +0x04

**Answer.** No code part reads either field. JNCD +0x18 = 2 in all four blobs, consistent with the
OBJ 1D boundary exponent (32 << 2 = 128 bytes, the unit of all OBJ names) *(inferred)*. JNLL +0x04:
0x000F (14 of 31 lists), 0x001F, 0x002F, 0x0046, 0x0069, 0x009D, 0x768B, 0xF7E0 — no relation to
counts, sizes or embedded strings: authoring-tool leftovers. Write 2 / any value.

**Chapters edited.** 10 §10.4.1, §10.5 header table, §10.12.
**Status.** settled (2026-10-07, ch. 10 §10.4.1/§10.5).

---

## OP-44 — Default allocation of players 8..15

**Answer.** `NNS_SndArcPlayerSetup @ 0x0232AE68` finds no player record and changes nothing;
`NNSi_SndPlayerInit @ 0x0232A378` (early NitroSystem, `NIOUFW_NNS_OLD`) leaves every one of the 32
players with playable count 1, no heap, no channel mask. Allocation (`NNSi_SndPlayerAllocSeqPlayer
@ 0x0232A0C8`, `AllocSeqPlayer @ 0x02329F1C`): same player busy → replace if new priority ≥ old, else
fail; 16 driver slots shared, steal the lowest priority (oldest among equals) if new ≥ it. SSAR player
priorities: 64 except seq 29 (50) and seq 43 (70).

**Chapters edited.** 10 §10.8.1, §10.12.
**Status.** settled (2026-10-07, ch. 10 §10.8.1).

---

## OP-45 — Text id → item table 0x023304A8

**Answer.** 164 u16, one per message id; read by `text_get_item_index @ 0x02324D90`, called only by
`label_add_text` / `label_set_text` (boot_label.c): when a label is created by message id the table
gives the index of the text item (anchors, gaps, font, colour, palette) in the list passed by the
caller. Full non-zero mapping in the chapter.

**Chapters edited.** 10 §10.5.4, §10.12.
**Status.** settled (2026-10-07, ch. 10 §10.5.4).

---

## OP-46 — Theme palette index 0 / grey palette index 11

**Answer.** Neither is visible. The theme block is only loaded as palette 15 (BG/OBJ, all loads:
gui_theme.c, gui_main.c, gui_menu.c, gui_calib.c, gui_chat_rooms.c, gui_dlplay.c, boot_dialog.c,
boot_screen.c; plus a 2-byte copy of index 8 for the user list), so colour 0 is never the backdrop
and is transparent. Index 11: no part 5 screen with palette 15 over the common characters, no
common/PictoChat cell OBJ in palette 15 with pixel 11 (only logo OBJ, whose palette 15 is the logo
fade palette), no text item with palette 15 and colour 11, no code drawing colour 11 with the theme
palette (PictoChat log colour 11 uses PictoChat palettes).

**Chapters edited.** 10 §10.2.3 (rows 0 and 11), §10.12.
**Status.** settled (2026-10-07, ch. 10 §10.2.3).

---

## OP-47 — Trailing data of the PictoChat log screen

**Answer.** Rows 3..31 of the 2048-byte screen at 0x023BB320 are never read (the code references only
the row addresses 0x023BB320/60/A0) and contain only character 0 entries (palette 0 or 8); character 0
of the PictoChat character block is blank. Export leftovers, invisible; not to be reproduced.

**Chapters edited.** 10 §10.3.2, §10.12.
**Status.** settled (2026-10-07, ch. 10 §10.3.2).

---

## OP-59 — Part 5 sound bytes field names

**Answer.** The 3 bytes are in the SSAR sequence records (SSAR at part 5 0x07198, records at 0x071B8,
12 bytes: offset, bank, volume, channel priority, player priority, player number, reserved):
0x0731D = seq 29 (cursor move) player number 10 → 8; **0x073B9** (not 0x073BC as previously written)
= seq 42 (clock second tick) player 15 → 14; 0x073C4 = seq 43 (hour chime) player priority 64 → 70.
Effect explained with the OP-44 rules.

**Chapters edited.** 12 §12.9.2 (rewritten), §12.13.
**Status.** settled (2026-10-07, ch. 12 §12.9.2).

---

## OP-60 — PictoChat backdrop colour fw1–fw3

**Answer.** fw1/fw2: `log_init_screen` (0x02365628 / 0x02365648) and `room_init_board` (0x02367128 /
0x02367148) load the PictoChat BG palettes but write no backdrop, so BG colour 0 = first colour of the
PictoChat BG palette block = 0x3D06. fw3: 0x01E0 (data 0x02373BA8); fw4: 0x03FF (0x02373C48); fw5:
0x741B (same address 0x02373C48, different contents); fw6 0x741B (0x02373CC8); v7 0x741B (0x023739A8).

**Chapters edited.** 12 §12.9.1 (table row + Original line), §12.13.
**Status.** settled (2026-10-07, ch. 12 §12.9.1).

---

## Changes for `open_points.md` (other agent)

| Id | New status |
|---|---|
| OP-23 | settled (2026-10-07, ch. 06 §6.10.2) |
| OP-24 | settled (2026-10-07, ch. 06 §6.9.3) — B point closed |
| OP-26 | settled (2026-10-07, ch. 07 §7.11.5) |
| OP-27 | settled (2026-10-07, ch. 07 §7.9.3) |
| OP-28 | settled (2026-10-07, ch. 10 §10.7.4) |
| OP-30 | settled (2026-10-07, ch. 12 §12.10.1; optional two-instance emulator test) |
| OP-32 | settled (2026-10-07, ch. 08 §8.8.6) |
| OP-42 | settled (2026-10-07, ch. 10 §10.4.1, §10.5) |
| OP-44 | settled (2026-10-07, ch. 10 §10.8.1) |
| OP-45 | settled (2026-10-07, ch. 10 §10.5.4) |
| OP-46 | settled (2026-10-07, ch. 10 §10.2.3) |
| OP-47 | settled (2026-10-07, ch. 10 §10.3.2) |
| OP-59 | settled (2026-10-07, ch. 12 §12.9.2) |
| OP-60 | settled (2026-10-07, ch. 12 §12.9.1) |

Other files: ch. 04 and ch. 02 wording for OP-24 (see OP-24 above). ch. 11 (annexes, timings): if
it lists PictoChat timings or default values, add a pointer to ch. 12 §12.10.1 for the fw1/fw2 values.
