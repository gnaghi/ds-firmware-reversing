# Reversing / reconstruction progress (generated)

Generated on 2026-10-10 by `tools/progress/gen_status.py` from the Ghidra exports `tools/progress/ghidra_funcs_*.tsv` (regenerate them with `tools/ghidra_scripts/ExportFuncs.java`), the `src/match/*/sdk/MANIFEST.tsv` files and the `Original: <name> @ 0xADDR` comments in `src/`.

Status: **SDK-exact** = byte-identical to a NitroSDK library (source in `sdk/`, see `tools/sdk_match/matches.txt`); **SDK-name** = SDK-style name without exact match (check the source); **USER** = named function (firmware-specific or manual identification); **MATCH** = reconstructed in `src/match/<part>/user` and byte-exact after recompilation; **PARTIAL** = reconstructed but not byte-exact yet (`docs/method/partial_matches.md`); **FUZZY** = probable SDK function of an older version, named by skeleton similarity (`tools/match/fuzzy_id.py`); **thunk** = veneer still counted; **VENEER** = linker veneer to a byte-exact function, left out of every count (the linker regenerates it); **TODO** = still `FUN_`. Column `src` = source already available: `src/match/<part>/sdk/...` (copied SDK source, phase 1), `object:<lib>` (no source, link the library object), `src/match/<part>/user/...` (matching reconstruction) or `src/arm*/...` (clean-room reconstruction, phase 2).

## Summary

| Part | Ghidra program | Functions | SDK-exact | SDK-name | FUZZY | USER | MATCH | PARTIAL | thunk | VENEER (excluded) | TODO | in src/ | commented |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Part 1 - ARM9 boot | `arm9boot.bin @ 0x02320000` | 832 | 169 | 0 | 0 | 0 | 659 | 4 | 0 | 0 | 0 (0 %) | 184 | 832 |
| Part 2 - ARM7 boot | `arm7boot_rebased.bin @ 0x037FA800` | 616 | 194 | 0 | 0 | 0 | 270 | 0 | 0 | 152 | 0 (0 %) | 213 | 465 |
| Part 3 - ARM9 GUI | `arm9gui.bin @ 0x02358B20` | 857 | 1 | 0 | 0 | 0 | 849 | 7 | 0 | 0 | 0 (0 %) | 93 | 857 |
| Part 4 - ARM7 WiFi/GUI | `arm7gui.bin @ 0x02300200` | 729 | 63 | 0 | 0 | 0 | 343 | 0 | 0 | 323 | 0 (0 %) | 66 | 728 |

## Progress bar (weighted by code bytes)

Every function of the four Ghidra programs counts, except the linker veneers whose target is byte-exact (status VENEER; the remaining thunks still count). `#` = byte-exact (MATCH or SDK-exact), `+` = partial, `-` = identified (named, not recompiled), `.` = to do.

| Part | Bar | Byte-exact | Partial | Identified | To do | Functions (exact / total) |
|---|---|---|---|---|---|---|
| All parts | `[#######################################+]` | **98.1 %** | 1.9 % | 0.0 % | 0.0 % | 2548 / 2559 |
| Part 1 - ARM9 boot | `[########################################]` | **99.0 %** | 1.0 % | 0.0 % | 0.0 % | 828 / 832 |
| Part 2 - ARM7 boot | `[########################################]` | **100.0 %** | 0.0 % | 0.0 % | 0.0 % | 464 / 464 |
| Part 3 - ARM9 GUI | `[######################################++]` | **96.0 %** | 4.0 % | 0.0 % | 0.0 % | 850 / 857 |
| Part 4 - ARM7 WiFi/GUI | `[########################################]` | **100.0 %** | 0.0 % | 0.0 % | 0.0 % | 406 / 406 |

Code bytes: 233106 total, 228704 byte-exact. SVG version: `docs/progress.svg`.

## Milestones

- Toolchain identified and calibrated: see `docs/method/toolchain_identification.md` (mwccarm 1.2/base, flags in section 5).
- SDK functions: do not decompile, take the source from `sdk/` (NitroSDK 3.0/3.2 `build/libraries`, Marionea WL, NitroCrypto).
- Matching reconstruction (phase 1): `src/match/<part>/user`, checked with `tools/match/check.py`; objdiff in `tools/objdiff/`.

## Complete function list

## Part 1 - ARM9 boot (arm9boot.bin @ 0x02320000)

| Address | Name | Size | Mode | Status | src | Comment (start) |
|---|---|---|---|---|---|---|
| 02320000 | `_start` | 140 | arm | MATCH | src/match/arm9boot/sdk/crt0/crt0.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/crt0/crt0.c (NITRO SDK 2.0 RC3 cr... |
| 023200a0 | `NitroMain` | 392 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_nitromain.c with mwccarm 1.... |
| 02320264 | `VBlankIntr` | 16 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_china.c | SDK VBlankIntr — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, NitroSDK... |
| 0232027c | `menu_update` | 326 | thumb | MATCH |  | Role: Per-frame update of the boot menu, returns the action for NitroMain. / MATCH: recomp... |
| 02320410 | `menu_scroll_up` | 32 | thumb | MATCH |  | Role: Scrolls the menu back up after the alarm sub-mode. / MATCH: recompiled byte-exact fr... |
| 0232043c | `menu_start_mode` | 154 | thumb | MATCH |  | Role: Starts the requested sub-mode of the menu. / MATCH: recompiled byte-exact from src/m... |
| 023204e0 | `menu_scroll_down` | 50 | thumb | MATCH |  | Role: Scrolls the menu down and opens the alarm question. / MATCH: recompiled byte-exact f... |
| 02320524 | `menu_fade_to_black` | 72 | thumb | MATCH |  | Role: Fades both screens to black before starting a cartridge. / MATCH: recompiled byte-ex... |
| 02320578 | `menu_launch_selected` | 130 | thumb | MATCH |  | Role: Slides the selected item out and returns its action. / MATCH: recompiled byte-exact ... |
| 02320614 | `menu_input` | 384 | thumb | MATCH |  | Role: Menu input: item selection, alarm, backlight. / MATCH: recompiled byte-exact from sr... |
| 023207b0 | `menu_select_item` | 22 | thumb | MATCH |  | Role: Plays the selection sound and starts launching the item. / MATCH: recompiled byte-ex... |
| 023207cc | `menu_fade_in_items` | 58 | thumb | MATCH |  | Role: Fades the menu items in. / MATCH: recompiled byte-exact from src/match/arm9boot/user... |
| 02320818 | `menu_show_items` | 82 | thumb | MATCH |  | Role: Fades the menu in and shows its items. / MATCH: recompiled byte-exact from src/match... |
| 02320880 | `startup_fade_out` | 194 | thumb | MATCH |  | Role: Fades the start-up screen out and decides what follows. / MATCH: recompiled byte-exa... |
| 0232096c | `startup_wait` | 286 | thumb | MATCH |  | Role: Start-up screen: waits for a key or the touch panel. / MATCH: recompiled byte-exact ... |
| 02320aa8 | `startup_fade_in` | 64 | thumb | MATCH |  | Role: Fades the start-up screen in. / MATCH: recompiled byte-exact from src/match/arm9boot... |
| 02320af8 | `menu_draw` | 664 | thumb | MATCH |  | Role: Draws the boot menu (items, cursor, OBJ). / MATCH: recompiled byte-exact from src/ma... |
| 02320dd8 | `menu_init` | 1238 | thumb | MATCH |  | Role: Initializes the boot menu: work area, items, BG / OBJ of both engines, V-blank. / MA... |
| 02321450 | `startup_play_jingle` | 50 | thumb | MATCH |  | Role: Start-up jingle (the birthday one on the owner's birthday). / MATCH: recompiled byte... |
| 02321488 | `banner_get_title` | 108 | thumb | MATCH |  | Role: Title of the card banner in the current language (or a fallback one). / MATCH: recom... |
| 02321514 | `menu_lid_opened` | 60 | thumb | MATCH |  | Role: Lid opened: resets the idle count and the backlight. / MATCH: recompiled byte-exact ... |
| 02321558 | `menu_vblank` | 216 | thumb | MATCH |  | Role: V-blank interrupt handler of the boot menu. / MATCH: recompiled byte-exact from src/... |
| 02321668 | `menu_move_cursor` | 424 | thumb | MATCH |  | Role: Moves the menu cursor with the +Control Pad and its corners towards the target. / MA... |
| 02321830 | `menu_init_cursor` | 106 | thumb | MATCH |  | Role: Initial menu cursor and corners. / MATCH: recompiled byte-exact from src/match/arm9b... |
| 023218ac | `logo_anim_start_fade` | 30 | thumb | MATCH |  | Role: Starts the fade out of the start-up logo. / MATCH: recompiled byte-exact from src/ma... |
| 023218d0 | `logo_anim_update` | 98 | thumb | MATCH |  | Role: Per-frame update of the start-up logo animation. / MATCH: recompiled byte-exact from... |
| 02321938 | `logo_anim_load` | 164 | thumb | MATCH |  | Role: Loads the keys of the start-up logo animation. / MATCH: recompiled byte-exact from s... |
| 023219e0 | `logo_anim_draw` | 198 | thumb | MATCH |  | Role: Draws the 20 elements of the start-up logo animation. / MATCH: recompiled byte-exact... |
| 02321abc | `logo_anim_draw_scaled` | 220 | thumb | PARTIAL |  | Role: Draws one cell as scaled affine OBJ. / PARTIAL: src/match/arm9boot/user/boot_screen_... |
| 02321ba8 | `logo_anim_interpolate` | 186 | thumb | PARTIAL |  | Role: Interpolates an element between the keys around a frame. / PARTIAL: src/match/arm9bo... |
| 02321c64 | `anim_ease` | 82 | thumb | MATCH |  | Role: Eased interpolation between two keys. / MATCH: recompiled byte-exact from src/match/... |
| 02321cbc | `menu_touch_state` | 4 | thumb | MATCH |  | Role: Touch state of a menu rectangle. / MATCH: recompiled byte-exact from src/match/arm9b... |
| 02321cc4 | `menu_touch_pressed` | 4 | thumb | MATCH |  | Role: TRUE when a menu rectangle has just been touched. / MATCH: recompiled byte-exact fro... |
| 02321ccc | `menu_touch_clicked` | 4 | thumb | MATCH |  | Role: TRUE when a menu rectangle has been clicked. / MATCH: recompiled byte-exact from src... |
| 02321cd4 | `menu_touch_update` | 54 | thumb | MATCH |  | Role: Updates the menu touch tracking and the bar button state. / MATCH: recompiled byte-e... |
| 02321d10 | `menu_touch_reset` | 20 | thumb | MATCH |  | Role: Resets the menu touch tracking. / MATCH: recompiled byte-exact from src/match/arm9bo... |
| 02321d24 | `top_update_fade_out` | 142 | thumb | MATCH |  | Role: Per-frame update of the upper screen while it fades out. / MATCH: recompiled byte-ex... |
| 02321dd4 | `top_start_fade_out` | 32 | thumb | MATCH |  | Role: Starts the fade out of the upper screen. / MATCH: recompiled byte-exact from src/mat... |
| 02321dfc | `top_init` | 54 | thumb | MATCH |  | Role: Initializes the upper screen: BG, status bar, calendar, clock, user list, alarm view... |
| 02321e44 | `top_get_scroll` | 64 | thumb | MATCH |  | Role: Vertical scroll of the upper screen for the current page. / MATCH: recompiled byte-e... |
| 02321e8c | `top_show_banner` | 116 | thumb | MATCH |  | Role: Shows a banner (icon and titles) on the upper screen, or hides it. / MATCH: recompil... |
| 02321f1c | `top_init_bg` | 340 | thumb | MATCH |  | Role: Sets the main engine BG and OBJ of the upper screen. / MATCH: recompiled byte-exact ... |
| 023220f0 | `page_go` | 90 | thumb | MATCH |  | Role: Goes to a page (forward, or starts going back). / MATCH: recompiled byte-exact from ... |
| 02322168 | `page_refresh_labels` | 78 | thumb | MATCH |  | Role: Sets the labels of the current page. / MATCH: recompiled byte-exact from src/match/a... |
| 023221cc | `page_update` | 486 | thumb | MATCH |  | Role: Per-frame page animation and drawing. / MATCH: recompiled byte-exact from src/match/... |
| 023223e8 | `page_init` | 70 | thumb | MATCH |  | Role: Starts the page layer: first page, labels. / MATCH: recompiled byte-exact from src/m... |
| 02322440 | `alarm_view_brightness` | 66 | thumb | MATCH |  | Role: Brightness of the upper screen for the state of the alarm view. / MATCH: recompiled ... |
| 02322498 | `alarm_view_is_shown` | 34 | thumb | MATCH |  | Role: TRUE while the alarm view replaces the upper screen. / MATCH: recompiled byte-exact ... |
| 023224cc | `alarm_view_apply_planes` | 86 | thumb | MATCH |  | Role: Visible planes and brightness for the state of the alarm view. / MATCH: recompiled b... |
| 02322548 | `alarm_view_update` | 580 | thumb | MATCH |  | Role: Per-frame update of the alarm view: fades, countdown, current and alarm time. / MATC... |
| 0232279c | `alarm_format_countdown` | 152 | thumb | MATCH |  | Role: Writes h:m:s until the alarm (mode 0) or since the alarm (mode 1). / MATCH: recompil... |
| 02322840 | `alarm_view_init` | 116 | thumb | MATCH |  | Role: Initializes the alarm view. / MATCH: recompiled byte-exact from src/match/arm9boot/u... |
| 023228b8 | `alarm_view_set_mode` | 6 | thumb | MATCH |  | Role: Sets the countdown mode of the alarm view. / MATCH: recompiled byte-exact from src/m... |
| 023228c4 | `top_vblank` | 72 | thumb | MATCH |  | Role: V-blank part of the upper screen: BG scroll and planes. / MATCH: recompiled byte-exa... |
| 02322924 | `top_redraw_texts` | 26 | thumb | MATCH |  | Role: Redraws the calendar and the page labels (language change). / MATCH: recompiled byte... |
| 02322944 | `top_update` | 104 | thumb | MATCH |  | Role: Per-frame update of the upper screen: fade in, alarm view, pages, clock. / MATCH: re... |
| 023229bc | `page_get_current` | 6 | thumb | MATCH |  | Role: Current page. / MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_dialo... |
| 023229c8 | `page_set` | 4 | thumb | MATCH |  | Role: Goes to a page. / MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_dia... |
| 023229d0 | `alarm_view_show` | 52 | thumb | MATCH |  | Role: Shows (TRUE) or hides the alarm view. / MATCH: recompiled byte-exact from src/match/... |
| 02322a14 | `top_start_pages` | 4 | thumb | MATCH |  | Role: Starts the page layer of the upper screen. / MATCH: recompiled byte-exact from src/m... |
| 02322a1c | `top_start` | 26 | thumb | MATCH |  | Role: Loads the OBJ palette and initializes the upper screen. / MATCH: recompiled byte-exa... |
| 02322a40 | `clock_draw` | 508 | thumb | MATCH |  | Role: Analog clock: ticking sounds, dial and hands (affine OBJ). / MATCH: recompiled byte-... |
| 02322c78 | `clock_init_hands` | 140 | thumb | MATCH |  | Role: Draws the clock hands into OBJ characters. / MATCH: recompiled byte-exact from src/m... |
| 02322d14 | `calendar_update` | 86 | thumb | MATCH |  | Role: Rebuilds the calendar when the date changed, then draws the day marker. / MATCH: rec... |
| 02322d74 | `calendar_set_header_rows` | 74 | thumb | MATCH |  | Role: Copies the calendar header block (five or six rows variant) into the BG2 screen. / M... |
| 02322dc4 | `calendar_needs_six_rows` | 64 | thumb | MATCH |  | Role: TRUE when the month needs six calendar rows. / MATCH: recompiled byte-exact from src... |
| 02322e08 | `calendar_build` | 580 | thumb | MATCH |  | Role: Builds the calendar of the current month into the BG1 characters. / MATCH: recompile... |
| 02323088 | `top_calendar_update` | 6 | thumb | MATCH |  | Role: Updates the calendar of the upper screen. / MATCH: recompiled byte-exact from src/ma... |
| 02323098 | `top_calendar_redraw` | 6 | thumb | MATCH |  | Role: Rebuilds the calendar of the upper screen. / MATCH: recompiled byte-exact from src/m... |
| 023230a8 | `top_calendar_init` | 6 | thumb | MATCH |  | Role: Builds the calendar of the upper screen. / MATCH: recompiled byte-exact from src/mat... |
| 023230b8 | `status_bar_update` | 450 | thumb | MATCH |  | Role: Status bar of the upper screen: time, date, name, battery, icons. / MATCH: recompile... |
| 023232a4 | `status_bar_init` | 64 | thumb | MATCH |  | Role: Initializes the status bar. / MATCH: recompiled byte-exact from src/match/arm9boot/u... |
| 023232f8 | `status_bar_draw` | 4 | thumb | MATCH |  | Role: Updates and draws the status bar. / MATCH: recompiled byte-exact from src/match/arm9... |
| 02323300 | `status_bar_set_name` | 22 | thumb | MATCH |  | Role: Sets the owner name label. / MATCH: recompiled byte-exact from src/match/arm9boot/us... |
| 0232331c | `status_bar_start` | 8 | thumb | MATCH |  | Role: Starts sliding the status bar in. / MATCH: recompiled byte-exact from src/match/arm9... |
| 02323328 | `status_bar_setup` | 4 | thumb | MATCH |  | Role: Initializes the status bar. / MATCH: recompiled byte-exact from src/match/arm9boot/u... |
| 02323330 | `user_list_raw_scroll` | 40 | thumb | MATCH |  | Role: Scroll of the user list (may be negative). / MATCH: recompiled byte-exact from src/m... |
| 0232335c | `user_list_row_count` | 28 | thumb | MATCH |  | Role: Number of rows of the user list (at least 1). / MATCH: recompiled byte-exact from sr... |
| 0232337c | `user_list_set_entry` | 96 | thumb | MATCH |  | Role: Sets an entry of the user list (name and favorite color). / MATCH: recompiled byte-e... |
| 023233ec | `user_list_update` | 248 | thumb | MATCH |  | Role: Per-frame update of the user list: slides, draws the names in three columns. / MATCH... |
| 02323504 | `user_list_hide` | 8 | thumb | MATCH |  | Role: Slides the user list out. / MATCH: recompiled byte-exact from src/match/arm9boot/use... |
| 02323510 | `user_list_show` | 94 | thumb | MATCH |  | Role: Shows the users of a game. / MATCH: recompiled byte-exact from src/match/arm9boot/us... |
| 02323584 | `user_list_get_scroll` | 26 | thumb | MATCH |  | Role: Scroll of the user list (0 at least). / MATCH: recompiled byte-exact from src/match/... |
| 023235a0 | `user_list_init` | 64 | thumb | MATCH |  | Role: Initializes the user list. / MATCH: recompiled byte-exact from src/match/arm9boot/us... |
| 023235f0 | `snd_capture_watchdog` | 100 | thumb | MATCH |  | Role: Restarts the sound output effect after 40 silent frames. / MATCH: recompiled byte-ex... |
| 0232365c | `snd_update_capture` | 22 | thumb | MATCH |  | Role: Per-frame check of the sound output effect. / MATCH: recompiled byte-exact from src/... |
| 02323678 | `snd_stop_capture` | 10 | thumb | MATCH |  | Role: Stops the sound output effect for good. / MATCH: recompiled byte-exact from src/matc... |
| 0232368c | `snd_restart_capture` | 36 | thumb | MATCH |  | Role: Restarts the sound output effect. / MATCH: recompiled byte-exact from src/match/arm9... |
| 023236bc | `snd_stop_seq` | 6 | thumb | MATCH |  | Role: Stops the sequence of a sound handle. / MATCH: recompiled byte-exact from src/match/... |
| 023236c8 | `snd_play_seq` | 10 | thumb | MATCH |  | Role: Starts sequence index of the sequence archive 0 on a sound handle. / MATCH: recompil... |
| 023236d8 | `snd_init_handle` | 4 | thumb | MATCH |  | Role: Initializes a sound handle. / MATCH: recompiled byte-exact from src/match/arm9boot/u... |
| 023236e0 | `snd_play_se` | 10 | thumb | MATCH |  | Role: Plays sound effect index of the sequence archive 0. / MATCH: recompiled byte-exact f... |
| 023236f4 | `snd_main` | 4 | thumb | MATCH |  | Role: Per-frame sound update (NNS_SndMain). / MATCH: recompiled byte-exact from src/match/... |
| 023236fc | `snd_init` | 44 | thumb | MATCH |  | Role: Initializes the sound: NitroSystem, output effect, sound archive, player. / MATCH: r... |
| 0232373c | `label_draw` | 172 | thumb | MATCH |  | Role: Draws the OBJ row of a label at (x, y) with an OBJ priority and mode. / MATCH: recom... |
| 023237ec | `obj_shape_width` | 132 | thumb | MATCH |  | Role: Width in dots of an OBJ shape. / MATCH: recompiled byte-exact from src/match/arm9boo... |
| 0232389c | `obj_shape_char_count` | 146 | thumb | MATCH |  | Role: Number of 8x8 characters of an OBJ shape. / MATCH: recompiled byte-exact from src/ma... |
| 0232395c | `obj_append_oam` | 132 | thumb | MATCH |  | Role: Appends an OBJ (and its affine parameters) to a software OAM buffer. / MATCH: recomp... |
| 023239f0 | `obj_draw_cell_all` | 44 | thumb | MATCH |  | Role: Draws a cell at (x, y) with palette, OBJ mode and priority. / MATCH: recompiled byte... |
| 02323a1c | `obj_draw_cell_mode_prio` | 46 | thumb | MATCH |  | Role: Draws a cell at (x, y) with OBJ mode and priority. / MATCH: recompiled byte-exact fr... |
| 02323a4c | `obj_draw_cell_pltt_prio` | 46 | thumb | MATCH |  | Role: Draws a cell at (x, y) with palette and priority. / MATCH: recompiled byte-exact fro... |
| 02323a7c | `obj_draw_cell_origin_pltt_prio` | 42 | thumb | MATCH |  | Role: Draws a cell at its own position with palette and priority. / MATCH: recompiled byte... |
| 02323aa8 | `obj_draw_cell_prio` | 44 | thumb | MATCH |  | Role: Draws a cell at (x, y) with an OBJ priority. / MATCH: recompiled byte-exact from src... |
| 02323ad4 | `obj_draw_cell_origin_prio` | 40 | thumb | MATCH |  | Role: Draws a cell at its own position with an OBJ priority. / MATCH: recompiled byte-exac... |
| 02323afc | `obj_draw_cell_pltt_mode` | 46 | thumb | MATCH |  | Role: Draws a cell at (x, y) with palette and OBJ mode. / MATCH: recompiled byte-exact fro... |
| 02323b2c | `obj_draw_cell_mode` | 44 | thumb | MATCH |  | Role: Draws a cell at (x, y) with an OBJ mode. / MATCH: recompiled byte-exact from src/mat... |
| 02323b58 | `obj_draw_cell_origin_mode` | 40 | thumb | MATCH |  | Role: Draws a cell at its own position with an OBJ mode. / MATCH: recompiled byte-exact fr... |
| 02323b80 | `obj_draw_all_cells_mode` | 38 | thumb | MATCH |  | Role: Draws every cell of a cell table with an OBJ mode. / MATCH: recompiled byte-exact fr... |
| 02323ba8 | `obj_draw_cell_pltt` | 44 | thumb | MATCH |  | Role: Draws a cell at (x, y) with a palette. / MATCH: recompiled byte-exact from src/match... |
| 02323bd4 | `obj_draw_cell_origin_pltt` | 40 | thumb | MATCH |  | Role: Draws a cell at its own position with a palette. / MATCH: recompiled byte-exact from... |
| 02323bfc | `obj_draw_cell` | 42 | thumb | MATCH |  | Role: Draws a cell of a cell table at (x, y). / MATCH: recompiled byte-exact from src/matc... |
| 02323c28 | `obj_draw_cell_origin` | 38 | thumb | MATCH |  | Role: Draws a cell of a cell table at its own position. / MATCH: recompiled byte-exact fro... |
| 02323c50 | `obj_draw_cell_table` | 86 | thumb | MATCH |  | Role: Draws every cell of a cell table (common body). / MATCH: recompiled byte-exact from ... |
| 02323ca8 | `obj_draw_cell_entry` | 102 | thumb | MATCH |  | Role: Draws one cell of a cell table at (x, y), anchored by the entry offsets (common body... |
| 02323d10 | `obj_append_cell` | 258 | thumb | MATCH |  | Role: Appends the OBJ of a cell, moved and recoloured, to a software OAM buffer. / MATCH: ... |
| 02323e38 | `obj_get_sub_mgr` | 4 | thumb | MATCH |  | Role: Software OAM buffer of the sub engine. / MATCH: recompiled byte-exact from src/match... |
| 02323e40 | `obj_get_main_mgr` | 4 | thumb | MATCH |  | Role: Software OAM buffer of the main engine. / MATCH: recompiled byte-exact from src/matc... |
| 02323e48 | `obj_vblank_transfer` | 38 | thumb | MATCH |  | Role: V-blank: transfers both software OAM buffers to the OAM. / MATCH: recompiled byte-ex... |
| 02323e80 | `obj_end_frame` | 176 | thumb | MATCH |  | Role: Ends a frame: hides unused OBJ, writes affine parameters, flushes, waits for V-blank... |
| 02323f60 | `obj_begin_frame` | 18 | thumb | MATCH |  | Role: Starts a frame: empties both software OAM buffers. / MATCH: recompiled byte-exact fr... |
| 02323f7c | `obj_load_cell_chars` | 126 | thumb | MATCH |  | Role: Loads the OBJ characters of cell data after those already loaded. / MATCH: recompile... |
| 02324010 | `obj_reset_mgr` | 50 | thumb | MATCH |  | Role: Resets a software OAM buffer and its character allocation. / MATCH: recompiled byte-... |
| 0232405c | `input_forget_keys` | 26 | thumb | MATCH |  | Role: Forgets keys until they are pressed again. / MATCH: recompiled byte-exact from src/m... |
| 0232407c | `input_disable_touch` | 8 | thumb | MATCH |  | Role: Stops reading the touch panel. / MATCH: recompiled byte-exact from src/match/arm9boo... |
| 02324088 | `input_enable_touch` | 8 | thumb | MATCH |  | Role: Starts reading the touch panel. / MATCH: recompiled byte-exact from src/match/arm9bo... |
| 02324094 | `input_get_repeat_frames` | 6 | thumb | MATCH |  | Role: Frames the repeat keys have been held. / MATCH: recompiled byte-exact from src/match... |
| 023240a0 | `input_set_repeat_mask` | 6 | thumb | MATCH |  | Role: Sets the keys that count as repeat keys. / MATCH: recompiled byte-exact from src/mat... |
| 023240ac | `input_get_touch_frames` | 6 | thumb | MATCH |  | Role: Frames the touch panel has been held. / MATCH: recompiled byte-exact from src/match/... |
| 023240b8 | `input_get_touch_y` | 6 | thumb | MATCH |  | Role: Last touched y. / MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_inp... |
| 023240c4 | `input_get_touch_x` | 6 | thumb | MATCH |  | Role: Last touched x. / MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_inp... |
| 023240d0 | `input_get_touch_state` | 6 | thumb | MATCH |  | Role: Touch state of the frame (FW_TP_*). / MATCH: recompiled byte-exact from src/match/ar... |
| 023240dc | `input_is_touching` | 6 | thumb | MATCH |  | Role: Non-zero while the touch panel is touched. / MATCH: recompiled byte-exact from src/m... |
| 023240e8 | `input_key_released` | 10 | thumb | MATCH |  | Role: Keys of a mask released this frame. / MATCH: recompiled byte-exact from src/match/ar... |
| 023240f8 | `input_key_held` | 10 | thumb | MATCH |  | Role: Keys of a mask held. / MATCH: recompiled byte-exact from src/match/arm9boot/user/boo... |
| 02324108 | `input_key_triggered` | 10 | thumb | MATCH |  | Role: Keys of a mask pressed this frame. / MATCH: recompiled byte-exact from src/match/arm... |
| 02324118 | `input_update` | 234 | thumb | MATCH |  | Role: Reads the keys and the touch panel (once per frame). / MATCH: recompiled byte-exact ... |
| 02324218 | `input_init` | 20 | thumb | MATCH |  | Role: Clears the input state and enables the touch panel. / MATCH: recompiled byte-exact f... |
| 02324230 | `input_clear` | 24 | thumb | MATCH |  | Role: Clears the input state. / MATCH: recompiled byte-exact from src/match/arm9boot/user/... |
| 0232424c | `touch_button_frame` | 38 | thumb | MATCH |  | Role: Frame of a button graphic for the touch state of its rectangle. / MATCH: recompiled ... |
| 02324274 | `touch_repeat` | 66 | thumb | MATCH |  | Role: TRUE when a rectangle is touched, then every 10 frames after 30. / MATCH: recompiled... |
| 023242b8 | `input_key_repeat` | 58 | thumb | MATCH |  | Role: TRUE when a key is pressed, then every 10 frames after 30. / MATCH: recompiled byte-... |
| 023242f4 | `touch_get_state` | 16 | thumb | MATCH |  | Role: Touch state of a rectangle, -1 when it is not the touched one. / MATCH: recompiled b... |
| 02324304 | `touch_just_pressed` | 20 | thumb | MATCH |  | Role: TRUE when a rectangle has just been touched. / MATCH: recompiled byte-exact from src... |
| 02324318 | `touch_clicked` | 20 | thumb | MATCH |  | Role: TRUE when the pen has just been released inside the rectangle it touched. / MATCH: r... |
| 0232432c | `touch_update` | 170 | thumb | MATCH |  | Role: Tracks the touch over the rectangles of a rectangle table. / MATCH: recompiled byte-... |
| 023243d8 | `touch_reset` | 12 | thumb | MATCH |  | Role: Forgets the tracked touch. / MATCH: recompiled byte-exact from src/match/arm9boot/us... |
| 023243e4 | `canvas_fill_rect` | 48 | thumb | MATCH |  | Role: Fills a rectangle of a canvas. / MATCH: recompiled byte-exact from src/match/arm9boo... |
| 02324414 | `canvas_draw_line` | 180 | thumb | MATCH |  | Role: Draws a line into a canvas, last point excluded. / MATCH: recompiled byte-exact from... |
| 023244c8 | `abs_diff` | 12 | thumb | MATCH |  | Role: Absolute difference of two integers. / MATCH: recompiled byte-exact from src/match/a... |
| 023244d4 | `canvas_put_pixel_clip` | 130 | thumb | MATCH |  | Role: Writes a 4-bit pixel into a canvas (inclusive clipping). / MATCH: recompiled byte-ex... |
| 02324558 | `screen_get_buffer` | 4 | thumb | MATCH |  | Role: Screen buffer of the sub engine BG. / MATCH: recompiled byte-exact from src/match/ar... |
| 02324560 | `screen_load` | 74 | thumb | MATCH |  | Role: Loads the screen buffer to the screen of a sub engine BG. / MATCH: recompiled byte-e... |
| 023245c4 | `screen_clear` | 32 | thumb | MATCH |  | Role: Clears the screen buffer. / MATCH: recompiled byte-exact from src/match/arm9boot/use... |
| 023245ec | `label_setup` | 330 | thumb | MATCH |  | Role: Sets up a label from a text table item (position, size, text) and draws its text. / ... |
| 02324740 | `label_draw_text_part` | 288 | thumb | MATCH |  | Role: Draws one OBJ-sized part of a label text into its characters. / MATCH: recompiled by... |
| 02324868 | `text_item_get_bounds` | 116 | thumb | MATCH |  | Role: Position and size of the text of a text table item. / MATCH: recompiled byte-exact f... |
| 023248dc | `label_shape_for_size` | 92 | thumb | MATCH |  | Role: OBJ shape used for a label of the given size. / MATCH: recompiled byte-exact from sr... |
| 0232494c | `obj_shape_size` | 196 | thumb | MATCH |  | Role: Size in dots of an OBJ shape. / MATCH: recompiled byte-exact from src/match/arm9boot... |
| 02324a3c | `label_list_transfer` | 48 | thumb | MATCH |  | Role: Transfers the characters of the labels of a list not yet transferred. / MATCH: recom... |
| 02324a6c | `label_transfer` | 106 | thumb | MATCH |  | Role: Transfers the characters of a label to the OBJ VRAM. / MATCH: recompiled byte-exact ... |
| 02324ad8 | `label_set_string_color` | 36 | thumb | MATCH |  | Role: Redraws a label with a string and a color. / MATCH: recompiled byte-exact from src/m... |
| 02324b00 | `label_set_string` | 38 | thumb | MATCH |  | Role: Redraws a label with a string. / MATCH: recompiled byte-exact from src/match/arm9boo... |
| 02324b2c | `label_set_item` | 42 | thumb | MATCH |  | Role: Redraws a label with the text of a text table item. / MATCH: recompiled byte-exact f... |
| 02324b5c | `label_set_text` | 52 | thumb | MATCH |  | Role: Redraws a label with a text of the message table. / MATCH: recompiled byte-exact fro... |
| 02324b90 | `label_add_item` | 32 | thumb | MATCH |  | Role: Adds a label for a text table item to a label list. / MATCH: recompiled byte-exact f... |
| 02324bb4 | `label_add_text` | 52 | thumb | MATCH |  | Role: Adds a label for a message to a label list. / MATCH: recompiled byte-exact from src/... |
| 02324be8 | `label_list_init` | 56 | thumb | MATCH |  | Role: Initializes a label list whose characters start at a VRAM byte offset. / MATCH: reco... |
| 02324c28 | `label_get_sub_list` | 14 | thumb | MATCH |  | Role: Label list of the sub engine. / MATCH: recompiled byte-exact from src/match/arm9boot... |
| 02324c44 | `label_get_main_list` | 12 | thumb | MATCH |  | Role: Label list of the main engine. / MATCH: recompiled byte-exact from src/match/arm9boo... |
| 02324c58 | `font_get_alt` | 4 | thumb | MATCH |  | Role: Second font (fwFont[1]). / MATCH: recompiled byte-exact from src/match/arm9boot/user... |
| 02324c60 | `font_get_main` | 4 | thumb | MATCH |  | Role: Main font (fwFont[0]). / MATCH: recompiled byte-exact from src/match/arm9boot/user/b... |
| 02324c68 | `font_get_label` | 4 | thumb | MATCH |  | Role: Font of the labels (fwFont[0]). / MATCH: recompiled byte-exact from src/match/arm9bo... |
| 02324c70 | `font_init_all` | 72 | thumb | MATCH |  | Role: Initializes the four fonts of the firmware. / MATCH: recompiled byte-exact from src/... |
| 02324cec | `msg_decode` | 146 | thumb | MATCH |  | Role: Decodes a message of a language (UTF-8) into the message buffer. / MATCH: recompiled... |
| 02324d90 | `text_get_item_index` | 8 | thumb | MATCH |  | Role: Text table item of a text id. / MATCH: recompiled byte-exact from src/match/arm9boot... |
| 02324d9c | `msg_get` | 8 | thumb | MATCH |  | Role: Message of a text id in the current language. / MATCH: recompiled byte-exact from sr... |
| 02324dac | `msg_set_language` | 6 | thumb | MATCH |  | Role: Sets the language of the messages. / MATCH: recompiled byte-exact from src/match/arm... |
| 02324db8 | `msg_init` | 64 | thumb | MATCH |  | Role: Sets up the message tables of the six languages. / MATCH: recompiled byte-exact from... |
| 02324e08 | `msg_parse_file` | 60 | thumb | MATCH |  | Role: Finds the INF1 and DAT1 blocks of a message file. / MATCH: recompiled byte-exact fro... |
| 02324e4c | `popup_get_state` | 6 | thumb | MATCH |  | Role: State of the message window. / MATCH: recompiled byte-exact from src/match/arm9boot/... |
| 02324e58 | `popup_redraw_yes_no` | 30 | thumb | MATCH |  | Role: Redraws the Yes / No labels (language change). / MATCH: recompiled byte-exact from s... |
| 02324e84 | `popup_get_answer` | 162 | thumb | MATCH |  | Role: Yes / No input of the message window (1 Yes, 0 No, -1 none yet). / MATCH: recompiled... |
| 02324f34 | `popup_update` | 222 | thumb | MATCH |  | Role: Per-frame update of the message window. / MATCH: recompiled byte-exact from src/matc... |
| 02325018 | `popup_is_open` | 16 | thumb | MATCH |  | Role: TRUE while a message window is shown. / MATCH: recompiled byte-exact from src/match/... |
| 0232502c | `popup_close_requested` | 6 | thumb | MATCH |  | Role: TRUE when the close of the window was requested. / MATCH: recompiled byte-exact from... |
| 02325038 | `popup_close` | 8 | thumb | MATCH |  | Role: Requests the close of the message window. / MATCH: recompiled byte-exact from src/ma... |
| 02325044 | `popup_open_string` | 22 | thumb | MATCH |  | Role: Opens the message window with a string. / MATCH: recompiled byte-exact from src/matc... |
| 02325060 | `popup_open` | 26 | thumb | MATCH |  | Role: Opens the message window with a message. / MATCH: recompiled byte-exact from src/mat... |
| 02325088 | `popup_prepare` | 44 | thumb | MATCH |  | Role: Resets the message window for a new message of a type. / MATCH: recompiled byte-exac... |
| 023250b8 | `popup_draw` | 228 | thumb | MATCH |  | Role: Draws the message window. / MATCH: recompiled byte-exact from src/match/arm9boot/use... |
| 023251b8 | `popup_init_labels` | 64 | thumb | MATCH |  | Role: Sets up the labels of the message window. / MATCH: recompiled byte-exact from src/ma... |
| 02325208 | `popup_reset` | 34 | thumb | MATCH |  | Role: Closes the message window at once. / MATCH: recompiled byte-exact from src/match/arm... |
| 02325238 | `popup_init_bg` | 58 | thumb | MATCH |  | Role: Sets up the sub BG3 of the message window. / MATCH: recompiled byte-exact from src/m... |
| 02325284 | `popup_move_cursor` | 32 | thumb | MATCH |  | Role: Moves the Yes / No cursor toward the selection. / MATCH: recompiled byte-exact from ... |
| 023252ac | `bar_disable` | 8 | thumb | MATCH |  | Role: Disables the buttons of the button bar. / MATCH: recompiled byte-exact from src/matc... |
| 023252b8 | `bar_enable` | 8 | thumb | MATCH |  | Role: Enables the buttons of the button bar. / MATCH: recompiled byte-exact from src/match... |
| 023252c4 | `bar_is_shown` | 22 | thumb | MATCH |  | Role: TRUE when the button bar is fully shown. / MATCH: recompiled byte-exact from src/mat... |
| 023252e0 | `bar_ok_is_shown` | 26 | thumb | MATCH |  | Role: TRUE when the OK (A) button is shown and in place. / MATCH: recompiled byte-exact fr... |
| 02325300 | `bar_hide_back` | 28 | thumb | MATCH |  | Role: Slides the Back (B) button out. / MATCH: recompiled byte-exact from src/match/arm9bo... |
| 02325324 | `bar_show_back` | 28 | thumb | MATCH |  | Role: Slides the Back (B) button in. / MATCH: recompiled byte-exact from src/match/arm9boo... |
| 02325348 | `bar_hide_ok` | 28 | thumb | MATCH |  | Role: Slides the OK (A) button out. / MATCH: recompiled byte-exact from src/match/arm9boot... |
| 0232536c | `bar_show_ok` | 28 | thumb | MATCH |  | Role: Slides the OK (A) button in. / MATCH: recompiled byte-exact from src/match/arm9boot/... |
| 02325390 | `bar_show` | 12 | thumb | MATCH |  | Role: Slides the button bar in. / MATCH: recompiled byte-exact from src/match/arm9boot/use... |
| 023253a0 | `bar_hide` | 12 | thumb | MATCH |  | Role: Slides the button bar out. / MATCH: recompiled byte-exact from src/match/arm9boot/us... |
| 023253b0 | `bar_button_pushed` | 88 | thumb | MATCH |  | Role: TRUE when a button of the bar is pushed (touched or its key). / MATCH: recompiled by... |
| 02325420 | `bar_set_button_text` | 22 | thumb | MATCH |  | Role: Changes the text of a button of the bar (slides it out and in). / MATCH: recompiled ... |
| 02325444 | `bar_update` | 160 | thumb | MATCH |  | Role: Per-frame update of the button bar. / MATCH: recompiled byte-exact from src/match/ar... |
| 023254fc | `bar_draw` | 172 | thumb | MATCH |  | Role: Draws the button bar. / MATCH: recompiled byte-exact from src/match/arm9boot/user/bo... |
| 023255c0 | `bar_init_labels` | 62 | thumb | MATCH |  | Role: Sets up the labels of the bar buttons. / MATCH: recompiled byte-exact from src/match... |
| 0232560c | `bar_setup` | 112 | thumb | MATCH |  | Role: Sets up the button bar: texts of the OK and Back buttons, shown parts. / MATCH: reco... |
| 0232568c | `bg_draw_text_page` | 138 | thumb | MATCH |  | Role: Draws a text table into a sub engine BG used as a bitmap. / MATCH: recompiled byte-e... |
| 02325734 | `boot_info_get` | 4 | thumb | MATCH |  | Role: Boot information (keys, settings and cards at power-on). / MATCH: recompiled byte-ex... |
| 0232573c | `boot_info_init` | 22 | thumb | MATCH |  | Role: Clears the boot information. / MATCH: recompiled byte-exact from src/match/arm9boot/... |
| 02325760 | `boot_info_check_agb_start` | 198 | thumb | MATCH |  | Role: Decides whether the GBA cartridge is started at once (no menu). / MATCH: recompiled ... |
| 02325840 | `boot_info_compute` | 406 | thumb | MATCH |  | Role: Computes the boot information from the user settings, the keys and the card. / MATCH... |
| 023259f8 | `str_put_number` | 34 | thumb | MATCH |  | Role: Writes a number (one digit under 10, else two) and returns the end of the string. / ... |
| 02325a20 | `str_put_two_digits` | 60 | thumb | MATCH |  | Role: Writes a number on two digits and returns the end of the string. / MATCH: recompiled... |
| 02325a60 | `alarm_show_message` | 108 | thumb | MATCH |  | Role: Shows the alarm message with the alarm time. / MATCH: recompiled byte-exact from src... |
| 02325ad8 | `mode_fade_out` | 124 | thumb | MATCH |  | Role: Fades the sub-mode message out and goes back to the menu. / MATCH: recompiled byte-e... |
| 02325b64 | `alarm_ring_input` | 180 | thumb | MATCH |  | Role: Input of the ringing alarm message: stop or snooze. / MATCH: recompiled byte-exact f... |
| 02325c1c | `alarm_fade_to_message` | 104 | thumb | MATCH |  | Role: Fades the menu out and shows the alarm stop message. / MATCH: recompiled byte-exact ... |
| 02325c8c | `alarm_ringing` | 288 | thumb | MATCH |  | Role: Alarm ringing: stopped by any key or the touch panel, ends after an hour, snoozes. /... |
| 02325db8 | `alarm_waiting` | 164 | thumb | MATCH |  | Role: Alarm waiting: starts ringing at the alarm time. / MATCH: recompiled byte-exact from... |
| 02325e64 | `alarm_fade_in_message` | 126 | thumb | MATCH |  | Role: Fades the alarm message in once the button bar is out. / MATCH: recompiled byte-exac... |
| 02325eec | `alarm_fade_in_planes` | 104 | thumb | MATCH |  | Role: Fades the alarm planes in. / MATCH: recompiled byte-exact from src/match/arm9boot/us... |
| 02325f64 | `alarm_ask_on_off` | 104 | thumb | MATCH |  | Role: Alarm on / off question. / MATCH: recompiled byte-exact from src/match/arm9boot/user... |
| 02325fcc | `mode_ask_confirm` | 128 | thumb | MATCH |  | Role: Yes / No question of the menu sub-mode. / MATCH: recompiled byte-exact from src/matc... |
| 02326050 | `mode_init` | 28 | thumb | MATCH |  | Role: Initializes the sub-mode work of the menu. / MATCH: recompiled byte-exact from src/m... |
| 02326074 | `alarm_update_elapsed` | 186 | thumb | MATCH |  | Role: While the alarm rings, updates the elapsed time text once a minute. / MATCH: recompi... |
| 02326140 | `mode_count_idle` | 28 | thumb | MATCH |  | Role: Counts idle frames; after 300, dims the backlight. / MATCH: recompiled byte-exact fr... |
| 02326160 | `backlight_dim` | 44 | thumb | MATCH |  | Role: Dims the backlight (lowest level). / MATCH: recompiled byte-exact from src/match/arm... |
| 02326190 | `backlight_restore` | 54 | thumb | MATCH |  | Role: Restores the backlight after a dim. / MATCH: recompiled byte-exact from src/match/ar... |
| 023261cc | `alarm_set_snooze` | 68 | thumb | MATCH |  | Role: Snooze time = current time + minutes. / MATCH: recompiled byte-exact from src/match/... |
| 02326210 | `alarm_snooze_reached` | 32 | thumb | MATCH |  | Role: TRUE at the snooze time. / MATCH: recompiled byte-exact from src/match/arm9boot/user... |
| 02326230 | `date_get_short_format` | 58 | thumb | MATCH |  | Role: Short date format of the language. / MATCH: recompiled byte-exact from src/match/arm... |
| 02326288 | `date_get_long_format` | 66 | thumb | MATCH |  | Role: Long date format of the language. / MATCH: recompiled byte-exact from src/match/arm9... |
| 023262ec | `date_fill_format` | 100 | thumb | MATCH |  | Role: Replaces YY, MM and DD of a date format. / MATCH: recompiled byte-exact from src/mat... |
| 02326350 | `date_format_birthday` | 28 | thumb | MATCH |  | Role: Birthday of the user as a short date. / MATCH: recompiled byte-exact from src/match/... |
| 02326370 | `date_format_today_short` | 38 | thumb | MATCH |  | Role: Today's date, short format. / MATCH: recompiled byte-exact from src/match/arm9boot/u... |
| 02326398 | `date_format_today_long` | 38 | thumb | MATCH |  | Role: Today's date, long format. / MATCH: recompiled byte-exact from src/match/arm9boot/us... |
| 023263c0 | `time_format_now` | 40 | thumb | MATCH |  | Role: Current time as HH:MM. / MATCH: recompiled byte-exact from src/match/arm9boot/user/b... |
| 023263e8 | `settings_get_color` | 16 | thumb | MATCH |  | Role: Favorite color of the user (1 when invalid). / MATCH: recompiled byte-exact from src... |
| 023263fc | `settings_copy_message` | 40 | thumb | MATCH |  | Role: Copies the user message as a terminated string. / MATCH: recompiled byte-exact from ... |
| 0232642c | `settings_get_nickname` | 34 | thumb | MATCH |  | Role: Nickname of the user as a terminated string. / MATCH: recompiled byte-exact from src... |
| 02326458 | `logo_obj_draw` | 122 | thumb | MATCH |  | Role: Draws the nickname OBJ at (x, y). / MATCH: recompiled byte-exact from src/match/arm9... |
| 023264ec | `logo_obj_load` | 136 | thumb | MATCH |  | Role: Decodes the nickname characters and loads them with their OBJ. / MATCH: recompiled b... |
| 023265a0 | `power_set_lid_callback` | 6 | thumb | MATCH |  | Role: Sets the callback of the lid opening. / MATCH: recompiled byte-exact from src/match/... |
| 023265ac | `power_set_wake_callback` | 6 | thumb | MATCH |  | Role: Sets the callback of the wake-up. / MATCH: recompiled byte-exact from src/match/arm9... |
| 023265b8 | `power_set_sleep_callback` | 6 | thumb | MATCH |  | Role: Sets the callback of the sleep. / MATCH: recompiled byte-exact from src/match/arm9bo... |
| 023265c4 | `power_cancel_alarm` | 48 | thumb | MATCH |  | Role: Cancels the alarm interrupt and its ringing state. / MATCH: recompiled byte-exact fr... |
| 023265f8 | `power_stop_alarm_ring` | 40 | thumb | MATCH |  | Role: Clears the ringing state of the alarm. / MATCH: recompiled byte-exact from src/match... |
| 02326624 | `power_set_alarm` | 80 | thumb | MATCH |  | Role: Sets the RTC alarm interrupt at the alarm time. / MATCH: recompiled byte-exact from ... |
| 02326684 | `power_alarm_intr` | 22 | thumb | MATCH |  | Role: RTC alarm interrupt: the alarm rings. / MATCH: recompiled byte-exact from src/match/... |
| 023266a0 | `power_update` | 476 | thumb | MATCH |  | Role: Per-frame power management: lid, sleep, card removal. / MATCH: recompiled byte-exact... |
| 023268b4 | `power_init` | 40 | thumb | MATCH |  | Role: Initializes the power management and disables both RTC alarms. / MATCH: recompiled b... |
| 023268ec | `system_update` | 32 | thumb | MATCH |  | Role: Per-frame system update: power, LED, sound, frame counter. / MATCH: recompiled byte-... |
| 0232690c | `rumble_pattern_resume` | 12 | thumb | MATCH |  | Role: Resumes the LED pattern. / MATCH: recompiled byte-exact from src/match/arm9boot/user... |
| 0232691c | `rumble_pattern_pause` | 16 | thumb | MATCH |  | Role: Pauses the LED pattern. / MATCH: recompiled byte-exact from src/match/arm9boot/user/... |
| 02326934 | `rumble_pattern_stop` | 16 | thumb | MATCH |  | Role: Stops the LED pattern. / MATCH: recompiled byte-exact from src/match/arm9boot/user/b... |
| 0232694c | `rumble_pattern_start` | 76 | thumb | MATCH |  | Role: Starts an LED pattern, optionally once. / MATCH: recompiled byte-exact from src/matc... |
| 0232699c | `rumble_pattern_update` | 106 | thumb | MATCH |  | Role: Per-frame step of the LED pattern. / MATCH: recompiled byte-exact from src/match/arm... |
| 02326a10 | `rumble_pattern_init` | 24 | thumb | MATCH |  | Role: Initializes the LED pattern and the Rumble Pak access. / MATCH: recompiled byte-exac... |
| 02326a2c | `rtc_get_date` | 24 | thumb | MATCH |  | Role: Current date (read every 20 frames). / MATCH: recompiled byte-exact from src/match/a... |
| 02326a48 | `rtc_get_time` | 24 | thumb | MATCH |  | Role: Current time (read every 20 frames). / MATCH: recompiled byte-exact from src/match/a... |
| 02326a64 | `rtc_update` | 60 | thumb | MATCH |  | Role: Reads the RTC every 20 frames. / MATCH: recompiled byte-exact from src/match/arm9boo... |
| 02326aa8 | `date_day_of_week` | 94 | thumb | MATCH |  | Role: Day of the week of a date (0: Sunday). / MATCH: recompiled byte-exact from src/match... |
| 02326b0c | `date_days_in_month` | 60 | thumb | MATCH |  | Role: Number of days of a month. / MATCH: recompiled byte-exact from src/match/arm9boot/us... |
| 02326b50 | `date_is_leap_year` | 48 | thumb | MATCH |  | Role: TRUE for a leap year. / MATCH: recompiled byte-exact from src/match/arm9boot/user/bo... |
| 02326b84 | `G2S_GetBG3CharPtr` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_gx.c with mwccarm 1.2/base ... |
| 02326ba0 | `G2_GetBG3CharPtr` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_gx.c with mwccarm 1.2/base ... |
| 02326bd0 | `G2S_GetBG2CharPtr` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_gx.c with mwccarm 1.2/base ... |
| 02326bec | `G2_GetBG2CharPtr` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_gx.c with mwccarm 1.2/base ... |
| 02326c1c | `G2S_GetBG3ScrPtr` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_gx.c with mwccarm 1.2/base ... |
| 02326c3c | `G2_GetBG3ScrPtr` | 48 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_gx_arm.c with mwccarm 1.2/b... |
| 02326c70 | `G2S_GetBG2ScrPtr` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_gx.c with mwccarm 1.2/base ... |
| 02326c90 | `G2_GetBG2ScrPtr` | 48 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_gx_arm.c with mwccarm 1.2/b... |
| 02326cc4 | `gx_set_bank_sub_obj` | 36 | thumb | MATCH |  | Role: GX_SetBankForSubOBJ for VRAM D. / MATCH: recompiled byte-exact from src/match/arm9bo... |
| 02326cf0 | `gx_set_bank_sub_bg` | 36 | thumb | MATCH |  | Role: GX_SetBankForSubBG for VRAM C. / MATCH: recompiled byte-exact from src/match/arm9boo... |
| 02326d1c | `gx_set_bank_obj` | 36 | thumb | MATCH |  | Role: GX_SetBankForOBJ for VRAM B. / MATCH: recompiled byte-exact from src/match/arm9boot/... |
| 02326d48 | `gx_set_bank_bg` | 36 | thumb | MATCH |  | Role: GX_SetBankForBG for VRAM A. / MATCH: recompiled byte-exact from src/match/arm9boot/u... |
| 02326d74 | `boot_check_gui_crc` | 88 | thumb | MATCH |  | Role: Decompresses the GUI parts and checks their CRC. / MATCH: recompiled byte-exact from... |
| 02326de4 | `boot_check_data_crc` | 46 | thumb | MATCH |  | Role: Decompresses the GUI data part and checks its CRC. / MATCH: recompiled byte-exact fr... |
| 02326e28 | `backlight_on` | 36 | thumb | MATCH |  | Role: Backlight back on at the user level. / MATCH: recompiled byte-exact from src/match/a... |
| 02326e50 | `boot_copy_check_info` | 36 | thumb | MATCH |  | Role: Copies the boot check information to the system area. / MATCH: recompiled byte-exact... |
| 02326e8c | `ctrdg_init_module_info` | 180 | thumb | MATCH |  | Role: Reads the Game Pak header and sets the cartridge module information. / MATCH: recomp... |
| 02326f60 | `logo_is_valid` | 54 | thumb | MATCH |  | Role: Compares a Nintendo logo with the one of the ARM9 BIOS. / MATCH: recompiled byte-exa... |
| 02326f9c | `card_header_is_valid` | 30 | thumb | MATCH |  | Role: TRUE when the card header is valid (logo CRC and header CRC). / MATCH: recompiled by... |
| 02326fcc | `boot_send_arm7` | 10 | thumb | MATCH |  | Role: Sends a boot command word to the ARM7. / MATCH: recompiled byte-exact from src/match... |
| 02326fdc | `rtc_apply_clock_adjust` | 24 | thumb | MATCH |  | Role: Sets the RTC clock adjust of the user settings. / MATCH: recompiled byte-exact from ... |
| 02326ff8 | `tp_apply_calibration` | 64 | thumb | MATCH |  | Role: Sets the touch panel calibration of the user settings. / MATCH: recompiled byte-exac... |
| 02327058 | `card_check_ac_mark` | 128 | thumb | MATCH |  | Role: Checks the ac mark at the end of the card ROM. / MATCH: recompiled byte-exact from s... |
| 023270f4 | `card_read_banner` | 136 | thumb | MATCH |  | Role: Reads the card banner and checks its CRC. / MATCH: recompiled byte-exact from src/ma... |
| 02327194 | `card_get_banner` | 38 | thumb | MATCH |  | Role: Copies the card banner when valid. / MATCH: recompiled byte-exact from src/match/arm... |
| 023271c8 | `rtc_time_is_valid` | 26 | thumb | MATCH |  | Role: Validity of an RTC time. / MATCH: recompiled byte-exact from src/match/arm9boot/user... |
| 023271e4 | `rtc_date_is_valid` | 40 | thumb | MATCH |  | Role: Validity of an RTC date. / MATCH: recompiled byte-exact from src/match/arm9boot/user... |
| 0232720c | `settings_repair` | 156 | thumb | MATCH |  | Role: Repairs the user settings: defaults when invalid, date and time to enter again when ... |
| 023272d4 | `reset_handover_stub` | 68 | arm | MATCH |  | Role: Reset hand-over to the ARM7, runs from the ITCM. / MATCH: recompiled byte-exact from... |
| 02327324 | `vram_clear_ab` | 30 | thumb | MATCH |  | Role: Clears VRAM A and B through the LCDC. / MATCH: recompiled byte-exact from src/match/... |
| 0232734c | `system_shutdown_to_agb` | 180 | thumb | MATCH |  | Role: Turns the system off and resets into GBA mode through the ITCM stub. / MATCH: recomp... |
| 02327430 | `system_reset_hw` | 178 | thumb | MATCH |  | Role: Resets the interrupts, VRAM, OAM, palettes and the 2D / DIV registers. / MATCH: reco... |
| 0232752c | `boot_status_test` | 18 | thumb | MATCH |  | Role: TRUE when one of the boot status bits is set. / MATCH: recompiled byte-exact from sr... |
| 02327544 | `card_check_entries` | 46 | thumb | MATCH |  | Role: Stops when the entry points of the card header are out of range. / MATCH: recompiled... |
| 02327590 | `boot_prepare_start` | 124 | thumb | MATCH |  | Role: Prepares the start of a program and waits for the ARM7. / MATCH: recompiled byte-exa... |
| 02327638 | `boot_arm7_intr` | 16 | thumb | MATCH |  | Role: ARM7 interrupt during boot_prepare_start. / MATCH: recompiled byte-exact from src/ma... |
| 02327654 | `boot_set_status` | 36 | thumb | MATCH |  | Role: Sets boot status bits (shared with the ARM7). / MATCH: recompiled byte-exact from sr... |
| 0232767c | `boot_select_settings` | 6 | thumb | MATCH |  | Role: Selects the start of the settings. / MATCH: recompiled byte-exact from src/match/arm... |
| 0232768c | `boot_select_download_play` | 6 | thumb | MATCH |  | Role: Selects the start of DS Download Play. / MATCH: recompiled byte-exact from src/match... |
| 0232769c | `boot_select_pictochat` | 6 | thumb | MATCH |  | Role: Selects the start of PictoChat. / MATCH: recompiled byte-exact from src/match/arm9bo... |
| 023276ac | `boot_select_agb` | 6 | thumb | MATCH |  | Role: Selects the start of the GBA cartridge. / MATCH: recompiled byte-exact from src/matc... |
| 023276bc | `boot_select_card` | 52 | thumb | MATCH |  | Role: Selects the start of the DS card after checking its Nintendo logo. / MATCH: recompil... |
| 023276fc | `boot_check_gui_ready` | 38 | thumb | MATCH |  | Role: Reports the GUI ready once its parts are checked. / MATCH: recompiled byte-exact fro... |
| 02327730 | `boot_update` | 478 | thumb | MATCH |  | Role: One step of the boot state machine. / MATCH: recompiled byte-exact from src/match/ar... |
| 02327980 | `boot_wait_arm7` | 86 | thumb | MATCH |  | Role: Waits for the ARM7, then repairs the user settings and reads the card information. /... |
| 023279f0 | `segment_clamp` | 38 | thumb | MATCH |  | Role: Clamps a load segment to a memory range. / MATCH: recompiled byte-exact from src/mat... |
| 02327a18 | `card_check_segments` | 114 | thumb | MATCH |  | Role: Checks the load segments of the card header. / MATCH: recompiled byte-exact from src... |
| 02327ab8 | `boot_init` | 118 | thumb | MATCH |  | Role: Initializes the boot sequence. / MATCH: recompiled byte-exact from src/match/arm9boo... |
| 02327b60 | `card_send_command` | 46 | thumb | MATCH |  | Role: Writes an 8-byte card command. / MATCH: recompiled byte-exact from src/match/arm9boo... |
| 02327b98 | `card_read_block` | 80 | thumb | MATCH |  | Role: Reads a block of the card ROM. / MATCH: recompiled byte-exact from src/match/arm9boo... |
| 02327c04 | `card_read_rom` | 56 | thumb | MATCH |  | Role: Reads the card ROM by blocks of 512 bytes. / MATCH: recompiled byte-exact from src/m... |
| 02327c40 | `card_start_read_id` | 36 | thumb | MATCH |  | Role: Starts reading the card chip ID. / MATCH: recompiled byte-exact from src/match/arm9b... |
| 02327c74 | `card_is_loaded` | 20 | thumb | MATCH |  | Role: TRUE when the ARM7 has loaded the card. / MATCH: recompiled byte-exact from src/matc... |
| 02327c90 | `card_is_reading_id` | 16 | thumb | MATCH |  | Role: TRUE while a chip ID read is running. / MATCH: recompiled byte-exact from src/match/... |
| 02327ca4 | `card_finish_read_id` | 30 | thumb | MATCH |  | Role: Completes a running chip ID read. / MATCH: recompiled byte-exact from src/match/arm9... |
| 02327cc4 | `card_check_pulled_out` | 132 | thumb | MATCH |  | Role: One step of the card removal check. / MATCH: recompiled byte-exact from src/match/ar... |
| 02327d60 | `card_init_check` | 24 | thumb | MATCH |  | Role: Initializes the card removal check. / MATCH: recompiled byte-exact from src/match/ar... |
| 02327d80 | `boot_final_jump` | 128 | arm | MATCH |  | Role: Final boot: synchronizes with the ARM7, resets the ARM9 and jumps to the program. / ... |
| 02327e0c | `cp15_reset` | 36 | arm | MATCH |  | Role: Resets the CP15 state (caches, protection region 5). / MATCH: recompiled byte-exact ... |
| 02327e34 | `boot_reset_stacks` | 112 | arm | MATCH |  | Role: Sets the stacks in the DTCM and clears the ITCM and the DTCM. / MATCH: recompiled by... |
| 02327eb0 | `mem_clear32` | 56 | arm | MATCH |  | Role: Clears memory by 32-byte blocks. / MATCH: recompiled byte-exact from src/match/arm9b... |
| 02327eec | `nvram_pxi_callback` | 34 | thumb | MATCH |  | Role: PXI callback of the NVRAM commands. / MATCH: recompiled byte-exact from src/match/ar... |
| 02327f18 | `nvram_run` | 770 | thumb | MATCH |  | Role: Runs an NVRAM operation on the ARM7 (read, or write with checks). / MATCH: recompile... |
| 02328288 | `settings_select_copy` | 182 | thumb | MATCH |  | Role: Checks both copies of the settings and selects the newest valid one. / MATCH: recomp... |
| 02328348 | `settings_write` | 156 | thumb | MATCH |  | Role: Writes the settings to the other copy in the flash. / MATCH: recompiled byte-exact f... |
| 023283fc | `settings_check_fields` | 120 | thumb | MATCH |  | Role: Checks the fields of a copy of the settings. / MATCH: recompiled byte-exact from src... |
| 02328474 | `settings_read` | 146 | thumb | MATCH |  | Role: Reads both copies of the settings and copies the selected one. / MATCH: recompiled b... |
| 02328520 | `agb_logo_hash` | 36 | thumb | MATCH |  | Role: 2-bit hash of the cartridge header bytes. / MATCH: recompiled byte-exact from src/ma... |
| 02328544 | `agb_copy_logo_block` | 18 | thumb | MATCH |  | Role: Copies a 20-byte block of the cartridge logo. / MATCH: recompiled byte-exact from sr... |
| 02328560 | `agb_read_logo` | 106 | thumb | MATCH |  | Role: Reads the cartridge logo with the dummy reads of the header check. / MATCH: recompil... |
| 023285e4 | `agb_logo_is_valid` | 72 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/user/boot_agb.c with mwccarm 1.2/base... |
| 02328634 | `agb_is_inserted` | 36 | thumb | MATCH |  | Role: TRUE when a GBA cartridge with a valid logo is inserted. / MATCH: recompiled byte-ex... |
| 0232865c | `logo_decode` | 66 | thumb | MATCH |  | Role: Decodes the nickname bitmap (Huffman stream, difference filter, unpacking). / MATCH:... |
| 023286b0 | `svc_diff16_unfilter` | 4 | thumb | MATCH |  | Role: BIOS 16-bit difference filter (SWI 0x18). / MATCH: recompiled byte-exact from src/ma... |
| 023286b4 | `logo_stream_init` | 4 | thumb | MATCH |  | Role: Stream callback: header word. / MATCH: recompiled byte-exact from src/match/arm9boot... |
| 023286b8 | `logo_stream_read_byte` | 4 | thumb | MATCH |  | Role: Stream callback: one byte. / MATCH: recompiled byte-exact from src/match/arm9boot/us... |
| 023286bc | `logo_stream_close` | 4 | thumb | MATCH |  | Role: Stream callback: end. / MATCH: recompiled byte-exact from src/match/arm9boot/user/bo... |
| 023286c0 | `logo_stream_read_word` | 26 | thumb | MATCH |  | Role: Stream callback: one word. / MATCH: recompiled byte-exact from src/match/arm9boot/us... |
| 023286dc | `logo_decode_chars` | 52 | thumb | MATCH |  | Role: Decodes the nickname bitmap to characters of a given depth. / MATCH: recompiled byte... |
| 02328720 | `decomp_huffman` | 872 | arm | MATCH |  | Role: Huffman decoder of the GUI parts (hand-written ARM). / MATCH: recompiled byte-exact ... |
| 02328a88 | `decomp_huffman_abort` | 8 | arm | MATCH |  | Role: Returns from decomp_huffman on a bad size. / MATCH: recompiled byte-exact from src/m... |
| 02328a90 | `decomp_huffman_get_bits` | 168 | arm | MATCH |  | Role: Reads n bits from the Huffman stream. / MATCH: recompiled byte-exact from src/match/... |
| 02328b58 | `font_set_default_glyph` | 32 | thumb | MATCH |  | Role: Sets the glyph drawn for codes missing from a font. / MATCH: recompiled byte-exact f... |
| 02328b78 | `font_glyph_left` | 20 | thumb | MATCH |  | Role: Left offset of the glyph of a code. / MATCH: recompiled byte-exact from src/match/ar... |
| 02328b8c | `font_text_height` | 30 | thumb | MATCH |  | Role: Height of a text (lines separated by newlines). / MATCH: recompiled byte-exact from ... |
| 02328bac | `font_text_width` | 52 | thumb | MATCH |  | Role: Width of the widest line of a text. / MATCH: recompiled byte-exact from src/match/ar... |
| 02328be0 | `font_measure_line` | 98 | thumb | MATCH |  | Role: Measures one line of a text, returns the next line. / MATCH: recompiled byte-exact f... |
| 02328c44 | `font_glyph_advance` | 22 | thumb | MATCH |  | Role: Advance of the glyph of a code. / MATCH: recompiled byte-exact from src/match/arm9bo... |
| 02328c5c | `font_draw_text` | 270 | thumb | MATCH |  | Role: Draws a multi-line text aligned on (x, y) into a canvas. / MATCH: recompiled byte-ex... |
| 02328d6c | `text_line_align_offset` | 50 | thumb | MATCH |  | Role: Offset of a line of the given width for the line alignment of a coordinate. / MATCH:... |
| 02328da0 | `font_draw_glyph` | 156 | thumb | MATCH |  | Role: Draws a glyph into a canvas. / MATCH: recompiled byte-exact from src/match/arm9boot/... |
| 02328e3c | `font_draw_char` | 50 | thumb | MATCH |  | Role: Draws the glyph of a code into a canvas. / MATCH: recompiled byte-exact from src/mat... |
| 02328e70 | `canvas_plot` | 18 | thumb | MATCH |  | Role: Plots a pixel unless the canvas only measures. / MATCH: recompiled byte-exact from s... |
| 02328e84 | `canvas_put_pixel` | 126 | thumb | MATCH |  | Role: Writes a 4-bit pixel into the characters of a canvas. / MATCH: recompiled byte-exact... |
| 02328f04 | `font_find_glyph` | 120 | thumb | PARTIAL |  | Role: Glyph index of a code (ranges, then sorted code list). / PARTIAL: src/match/arm9boot... |
| 02328f7c | `font_search_code` | 58 | thumb | MATCH |  | Role: Binary search of a code in the sorted code list of a font. / MATCH: recompiled byte-... |
| 02328fbc | `canvas_init` | 16 | thumb | MATCH |  | Role: Initializes a canvas over a character buffer. / MATCH: recompiled byte-exact from sr... |
| 02328fcc | `font_init` | 112 | thumb | MATCH |  | Role: Sets up a font from its glyph and code data. / MATCH: recompiled byte-exact from src... |
| 0232903c | `coord_align_y` | 54 | thumb | MATCH |  | Role: Top of a box of the given height from an aligned coordinate. / MATCH: recompiled byt... |
| 02329074 | `coord_align_x` | 54 | thumb | MATCH |  | Role: Left of a box of the given width from an aligned coordinate. / MATCH: recompiled byt... |
| 023290ac | `text_item_draw` | 70 | thumb | MATCH |  | Role: Draws the text of a text table item into a canvas. / MATCH: recompiled byte-exact fr... |
| 023290f4 | `text_table_draw_all` | 54 | thumb | MATCH |  | Role: Draws every text of a text table into a canvas. / MATCH: recompiled byte-exact from ... |
| 0232912c | `text_table_get_item` | 24 | thumb | MATCH |  | Role: Item of a text table (NULL out of range). / MATCH: recompiled byte-exact from src/ma... |
| 02329144 | `cell_data_get_cell` | 12 | thumb | MATCH |  | Role: Cell definition of cell data. / MATCH: recompiled byte-exact from src/match/arm9boot... |
| 02329150 | `cell_data_chr_size` | 4 | thumb | MATCH |  | Role: Size of the characters of cell data. / MATCH: recompiled byte-exact from src/match/a... |
| 02329154 | `cell_data_get_chr` | 6 | thumb | MATCH |  | Role: Characters of cell data. / MATCH: recompiled byte-exact from src/match/arm9boot/user... |
| 0232915c | `cell_data_get_oams` | 24 | thumb | MATCH |  | Role: First OBJ of a cell of cell data. / MATCH: recompiled byte-exact from src/match/arm9... |
| 02329174 | `cell_data_oam_count` | 14 | thumb | MATCH |  | Role: Number of OBJ of a cell of cell data. / MATCH: recompiled byte-exact from src/match/... |
| 02329184 | `rect_table_hit_test` | 122 | thumb | MATCH |  | Role: Rectangle of a rectangle table containing a point (-1: none). / MATCH: recompiled by... |
| 02329200 | `rect_table_get` | 46 | thumb | MATCH |  | Role: Rectangle of a rectangle table (NULL out of range). / MATCH: recompiled byte-exact f... |
| 02329230 | `rect_table_count` | 4 | thumb | MATCH |  | Role: Number of rectangles of a rectangle table. / MATCH: recompiled byte-exact from src/m... |
| 02329234 | `SurroundProc` | 318 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libnnssnd/output_effect.c with mw... |
| 02329380 | `EffectCallback` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/output_effect.c with mwcc... |
| 023293b8 | `NNS_SndCaptureStopOutputEffect` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/output_effect.c with mwcc... |
| 023293d8 | `NNS_SndCaptureStartOutputEffect` | 72 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/output_effect.c with mwcc... |
| 02329434 | `rumble_is_inserted` | 6 | thumb | MATCH |  | Role: TRUE when a Rumble Pak is inserted. / MATCH: recompiled byte-exact from src/match/ar... |
| 02329440 | `rumble_set` | 74 | thumb | MATCH |  | Role: Sets the Rumble Pak motor. / MATCH: recompiled byte-exact from src/match/arm9boot/us... |
| 0232948c | `rumble_init` | 36 | thumb | MATCH |  | Role: Initializes the cartridge access for the Rumble Pak. / MATCH: recompiled byte-exact ... |
| 023294b4 | `rumble_write_port` | 26 | thumb | MATCH |  | Role: Writes the motor port. / MATCH: recompiled byte-exact from src/match/arm9boot/user/b... |
| 023294d4 | `rumble_unlock` | 36 | thumb | MATCH |  | Role: Unlocks the cartridge bus and releases the lock ID. / MATCH: recompiled byte-exact f... |
| 023294f8 | `rumble_lock` | 42 | thumb | MATCH |  | Role: Gets a lock ID and locks the cartridge bus. / MATCH: recompiled byte-exact from src/... |
| 02329524 | `NNS_FndGetPrevListObject` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnsfnd/list.c with mwccarm 1.2/b... |
| 02329534 | `NNS_FndGetNextListObject` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnsfnd/list.c with mwccarm 1.2/b... |
| 02329544 | `NNS_FndRemoveListObject` | 62 | thumb | SDK-exact |  | SDK NNS_FndRemoveListObject -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/lib... |
| 02329584 | `NNS_FndInsertListObject` | 74 | thumb | SDK-exact |  | SDK NNS_FndInsertListObject -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/lib... |
| 023295d0 | `NNS_FndPrependListObject` | 50 | thumb | SDK-exact |  | SDK NNS_FndPrependListObject -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/li... |
| 02329604 | `NNS_FndAppendListObject` | 52 | thumb | SDK-exact |  | SDK NNS_FndAppendListObject -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/lib... |
| 02329638 | `SetFirstObject` | 30 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnsfnd/list.c with mwccarm 1.2/b... |
| 02329658 | `NNS_FndInitList` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnsfnd/list.c with mwccarm 1.2/b... |
| 02329664 | `NNSi_FndFinalizeHeap` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnsfnd/heapcommon.c with mwccarm... |
| 02329678 | `NNSi_FndInitHeapHead` | 86 | thumb | SDK-exact |  | SDK NNSi_FndInitHeapHead -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Rom/libnnsfnd.... |
| 023296dc | `FindListContainHeap` | 28 | thumb | SDK-exact |  | SDK FindListContainHeap -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnsf... |
| 023296fc | `FindContainHeap` | 74 | thumb | SDK-exact |  | SDK FindContainHeap -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnsfnd.t... |
| 02329748 | `NNS_FndFreeToExpHeap` | 46 | thumb | SDK-exact |  | SDK NNS_FndFreeToExpHeap -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnns... |
| 02329778 | `NNS_FndAllocFromExpHeapEx` | 42 | thumb | SDK-exact |  | SDK NNS_FndAllocFromExpHeapEx -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/l... |
| 023297a4 | `NNS_FndCreateExpHeapEx` | 42 | thumb | SDK-exact |  | SDK NNS_FndCreateExpHeapEx -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libn... |
| 023297d0 | `RecycleRegion` | 142 | thumb | SDK-exact |  | SDK RecycleRegion -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Rom/libnnsfnd.thumb.a... |
| 02329864 | `AllocFromTail` | 134 | thumb | SDK-exact |  | SDK AllocFromTail -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnsfnd.thu... |
| 023298ec | `AllocFromHead` | 134 | thumb | SDK-exact |  | SDK AllocFromHead -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnsfnd.thu... |
| 02329974 | `AllocUsedBlockFromFreeBlock` | 250 | thumb | SDK-exact |  | SDK AllocUsedBlockFromFreeBlock -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Rom/lib... |
| 02329a80 | `InitExpHeap` | 74 | thumb | SDK-exact |  | SDK InitExpHeap -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnsfnd.thumb... |
| 02329ad4 | `InitMBlock` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnsfnd/expheap.c with mwccarm 1.... |
| 02329af0 | `InsertMBlock` | 32 | thumb | SDK-exact |  | SDK InsertMBlock -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnsfnd.thum... |
| 02329b10 | `RemoveMBlock` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnsfnd/expheap.c with mwccarm 1.... |
| 02329b2c | `GetRegionOfMBlock` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnsfnd/expheap.c with mwccarm 1.... |
| 02329b48 | `NNS_FndFreeToFrmHeap` | 44 | thumb | SDK-exact |  | SDK NNS_FndFreeToFrmHeap -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnns... |
| 02329b74 | `NNS_FndAllocFromFrmHeapEx` | 44 | thumb | SDK-exact |  | SDK NNS_FndAllocFromFrmHeapEx -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/l... |
| 02329ba0 | `NNS_FndDestroyFrmHeap` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libnnsfnd/frameheap.c (NitroSyste... |
| 02329ba8 | `NNS_FndCreateFrmHeapEx` | 42 | thumb | SDK-exact |  | SDK NNS_FndCreateFrmHeapEx -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libn... |
| 02329bd4 | `FreeTail` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnsfnd/frameheap.c with mwccarm ... |
| 02329bf0 | `FreeHead` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnsfnd/frameheap.c with mwccarm ... |
| 02329c00 | `AllocFromTail` | 78 | thumb | SDK-exact |  | SDK AllocFromTail -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Rom/libnnsfnd.thumb.a... |
| 02329c50 | `AllocFromHead` | 80 | thumb | SDK-exact |  | SDK AllocFromHead -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Rom/libnnsfnd.thumb.a... |
| 02329ca0 | `InitFrameHeap` | 46 | thumb | SDK-exact |  | SDK InitFrameHeap -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnsfnd.thu... |
| 02329cd4 | `EndSleep` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libnnssnd/main.c (static, NitroSy... |
| 02329cdc | `BeginSleep` | 42 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libnnssnd/main.c (static; the str... |
| 02329d08 | `NNS_SndMain` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/main.c with mwccarm 1.2/b... |
| 02329d2c | `NNS_SndInit` | 38 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libnnssnd/main.c (NitroSystem 2.2... |
| 02329d58 | `NNS_SndFreeAlarm` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/resource_mgr.c with mwcca... |
| 02329d6c | `NNS_SndAllocAlarm` | 40 | thumb | SDK-exact |  | SDK NNS_SndAllocAlarm -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnssnd... |
| 02329d98 | `NNS_SndUnlockCapture` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/resource_mgr.c with mwcca... |
| 02329da8 | `NNS_SndLockCapture` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/resource_mgr.c with mwcca... |
| 02329dc4 | `NNS_SndUnlockChannel` | 28 | thumb | SDK-exact |  | SDK NNS_SndUnlockChannel -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnns... |
| 02329de4 | `NNS_SndLockChannel` | 58 | thumb | SDK-exact |  | SDK NNS_SndLockChannel -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnssn... |
| 02329e24 | `NNSi_SndInitResourceMgr` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/resource_mgr.c with mwcca... |
| 02329e40 | `SetPlayerPriority` | 62 | thumb | SDK-exact |  | SDK SetPlayerPriority -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnssnd... |
| 02329e84 | `PlayerHeapDisposeCallback` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 02329ec0 | `ShutdownPlayer` | 84 | thumb | SDK-exact |  | SDK ShutdownPlayer -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnssnd.th... |
| 02329f1c | `AllocSeqPlayer` | 84 | thumb | SDK-exact |  | SDK AllocSeqPlayer -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnssnd.th... |
| 02329f78 | `ForceStopSeq` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libnnssnd/player.c (static; NIOUF... |
| 02329f90 | `InsertPrioList` | 66 | thumb | SDK-exact |  | SDK InsertPrioList -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnssnd.th... |
| 02329fd8 | `InsertPlayerList` | 66 | thumb | SDK-exact |  | SDK InsertPlayerList -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnssnd.... |
| 0232a01c | `InitPlayer` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a05c | `NNSi_SndPlayerStopSeq` | 62 | thumb | SDK-exact |  | SDK NNSi_SndPlayerStopSeq -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnn... |
| 0232a09c | `NNSi_SndPlayerStartSeq` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a0c0 | `NNSi_SndPlayerFreeSeqPlayer` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a0c8 | `NNSi_SndPlayerAllocSeqPlayer` | 114 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a140 | `NNS_SndPlayerSetSeqArcNo` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a15c | `NNS_SndPlayerSetTrackModDepth` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a174 | `NNS_SndPlayerSetTrackPitch` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a18c | `NNS_SndPlayerSetChannelPriority` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a1a4 | `NNS_SndPlayerMoveVolume` | 34 | thumb | SDK-exact |  | SDK NNS_SndPlayerMoveVolume -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/lib... |
| 0232a1c8 | `NNS_SndPlayerSetInitialVolume` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a1d4 | `NNS_SndPlayerCountPlayingSeqByPlayerNo` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a1e4 | `NNS_SndHandleReleaseSeq` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a1f4 | `NNS_SndHandleInit` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a1fc | `NNS_SndPlayerStopSeq` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a208 | `NNS_SndPlayerCreateHeap` | 100 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a274 | `NNS_SndPlayerSetPlayableSeqCount` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libnnssnd/player.c (NitroSystem 2... |
| 0232a288 | `NNSi_SndPlayerMain` | 228 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a378 | `NNSi_SndPlayerInit` | 100 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/player.c with mwccarm 1.2... |
| 0232a3ec | `AlarmCallback` | 146 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/capture.c with mwccarm 1.... |
| 0232a490 | `NNSi_SndCaptureEndSleep` | 90 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/capture.c with mwccarm 1.... |
| 0232a4f0 | `NNSi_SndCaptureBeginSleep` | 58 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/capture.c with mwccarm 1.... |
| 0232a530 | `NNSi_SndCaptureStop` | 142 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/capture.c with mwccarm 1.... |
| 0232a5c8 | `NNSi_SndCaptureStart` | 540 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/capture.c with mwccarm 1.... |
| 0232a7f0 | `NNS_SndCaptureStopEffect` | 28 | thumb | SDK-exact |  | SDK NNS_SndCaptureStopEffect -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/li... |
| 0232a810 | `NNS_SndCaptureStartEffect` | 108 | thumb | SDK-exact |  | SDK NNS_SndCaptureStartEffect -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/l... |
| 0232a880 | `NNSi_SndCaptureMain` | 90 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/capture.c with mwccarm 1.... |
| 0232a8e0 | `NNSi_SndCaptureInit` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/capture.c with mwccarm 1.... |
| 0232a8f4 | `NNS_SndArcGetFileAddress` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/sndarc.c with mwccarm 1.2... |
| 0232a910 | `NNS_SndArcGetPlayerInfo` | 70 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/sndarc.c with mwccarm 1.2... |
| 0232a95c | `NNS_SndArcGetWaveArcInfo` | 70 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/sndarc.c with mwccarm 1.2... |
| 0232a9a8 | `NNS_SndArcGetBankInfo` | 70 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/sndarc.c with mwccarm 1.2... |
| 0232a9f4 | `NNS_SndArcGetSeqArcInfo` | 70 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/sndarc.c with mwccarm 1.2... |
| 0232aa40 | `NNS_SndArcGetCurrent` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libnnssnd/sndarc.c (NitroSystem 2... |
| 0232aa4c | `NNS_SndArcInitOnMemory` | 124 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/sndarc.c with mwccarm 1.2... |
| 0232aacc | `EraseSync` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/heap.c with mwccarm 1.2/b... |
| 0232aae8 | `NewSection` | 54 | thumb | SDK-exact |  | SDK NewSection -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnssnd.thumb.... |
| 0232ab20 | `InitHeap` | 48 | thumb | SDK-exact |  | SDK InitHeap -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnssnd.thumb.a ... |
| 0232ab50 | `InitHeapSection` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libnnssnd/heap.c (static, NitroSy... |
| 0232ab5c | `NNS_SndHeapAlloc` | 82 | thumb | SDK-exact |  | SDK NNS_SndHeapAlloc -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnssnd.... |
| 0232abb0 | `NNS_SndHeapClear` | 114 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/heap.c with mwccarm 1.2/b... |
| 0232ac24 | `NNS_SndHeapDestroy` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/heap.c with mwccarm 1.2/b... |
| 0232ac38 | `NNS_SndHeapCreate` | 108 | thumb | SDK-exact |  | SDK NNS_SndHeapCreate -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnssnd... |
| 0232aca4 | `StartSeqArc` | 218 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/sndarc_player.c with mwcc... |
| 0232ad84 | `NNS_SndArcPlayerStartSeqArcEx` | 124 | thumb | SDK-exact |  | SDK NNS_SndArcPlayerStartSeqArcEx -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Relea... |
| 0232ae00 | `NNS_SndArcPlayerStartSeqArc` | 102 | thumb | SDK-exact |  | SDK NNS_SndArcPlayerStartSeqArc -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release... |
| 0232ae68 | `NNS_SndArcPlayerSetup` | 100 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/sndarc_player.c with mwcc... |
| 0232aecc | `NNSi_SndSeqArcGetSeqInfo` | 42 | thumb | SDK-exact |  | SDK NNSi_SndSeqArcGetSeqInfo -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/li... |
| 0232aef8 | `NNSi_SndFaderIsFinished` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/fader.c with mwccarm 1.2/... |
| 0232af08 | `NNSi_SndFaderUpdate` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/fader.c with mwccarm 1.2/... |
| 0232af18 | `NNSi_SndFaderGet` | 40 | thumb | SDK-exact |  | SDK NNSi_SndFaderGet -- whole object NitroSystem-2_2-051115/lib/ARM9-TS/Release/libnnssnd.... |
| 0232af40 | `NNSi_SndFaderSet` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/fader.c with mwccarm 1.2/... |
| 0232af5c | `NNSi_SndFaderInit` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnnssnd/fader.c with mwccarm 1.2/... |
| 0232af6c | `OS_WaitIrq` | 116 | arm | SDK-exact | src/match/arm9boot/sdk/libos/os_irqHandler.c | SDK OS_WaitIrq — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, NitroSDK... |
| 0232afec | `OSi_IrqTimer3` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_irqTable.c with mwccarm 1.... |
| 0232aff8 | `OSi_IrqTimer2` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_irqTable.c with mwccarm 1.... |
| 0232b004 | `OSi_IrqTimer1` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_irqTable.c with mwccarm 1.... |
| 0232b010 | `OSi_IrqTimer0` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_irqTable.c with mwccarm 1.... |
| 0232b01c | `OSi_IrqDma3` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_irqTable.c with mwccarm 1.... |
| 0232b028 | `OSi_IrqDma2` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_irqTable.c with mwccarm 1.... |
| 0232b04c | `OSi_IrqCallback` | 44 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_irqTable.c | SDK OSi_IrqCallback — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, Nit... |
| 0232b0b0 | `OS_ResetRequestIrqMask` | 30 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_interrupt.c | SDK OS_ResetRequestIrqMask — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-0601... |
| 0232b0d8 | `OS_DisableIrqMask` | 30 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_interrupt.c | SDK OS_DisableIrqMask — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, N... |
| 0232b100 | `OS_EnableIrqMask` | 30 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_interrupt.c | SDK OS_EnableIrqMask — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, Ni... |
| 0232b128 | `OS_SetIrqMask` | 30 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_interrupt.c | SDK OS_SetIrqMask — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, Nitro... |
| 0232b150 | `OSi_EnterTimerCallback` | 40 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_interrupt.c | SDK OSi_EnterTimerCallback — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSD... |
| 0232b184 | `OS_SetIrqFunction` | 92 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_interrupt.c | SDK OS_SetIrqFunction — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, N... |
| 0232b1e8 | `OS_InitIrqTable` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_interrupt.c with mwccarm 1... |
| 0232b1f4 | `OS_UnLockCartridge` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_spinLock.c with mwccarm ... |
| 0232b1fc | `OS_UnLockCard` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_spinLock.c with mwccarm ... |
| 0232b204 | `OS_GetLockID` | 80 | arm | MATCH | src/match/arm9boot/sdk/libos/os_spinLock.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_spinLock.c with mwccarm ... |
| 0232b25c | `OS_ReleaseLockID` | 44 | arm | MATCH | src/match/arm9boot/sdk/libos/os_spinLock.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_spinLock.c with mwccarm ... |
| 0232b28c | `OSi_WaitByLoop` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b29c | `OS_ReadOwnerOfLockWord` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_spinLock.c with mwccarm ... |
| 0232b2a0 | `OSi_FreeCardBus` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b2b4 | `OSi_AllocateCardBus` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b2c8 | `OS_TryLockCard` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b2dc | `OS_UnlockCard` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b2f0 | `OS_LockCard` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b304 | `OSi_FreeCartridgeBus` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b314 | `OSi_AllocateCartridgeBus` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b324 | `OS_TryLockCartridge` | 20 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_spinLock.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b340 | `OS_UnlockCartridge` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b35c | `OS_LockCartridge` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b378 | `OS_TryLockByWord` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b388 | `OSi_DoTryLockByWord` | 80 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_spinLock.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_spinLock.c with mwccarm ... |
| 0232b3d8 | `OS_UnLockByWord` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b3e8 | `OS_UnlockByWord` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b3f8 | `OSi_DoUnlockByWord` | 88 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_spinLock.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b450 | `OS_LockByWord` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_spinLock.c with mwccarm 1.... |
| 0232b460 | `OSi_DoLockByWord` | 48 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_spinLock.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_spinLock.c with mwccarm ... |
| 0232b490 | `OS_InitLock` | 118 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_spinLock.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_spinLock.c with mwccarm ... |
| 0232b528 | `OSi_IdleThreadProc` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_thread.c with mwccarm 1.2/... |
| 0232b538 | `OS_SetSwitchThreadCallback` | 30 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_thread.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_thread.c with mwccarm 1.2/... |
| 0232b55c | `OS_RescheduleThread` | 100 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_thread.c | SDK OS_RescheduleThread — byte-identical (relocations masked), 112 B, to NITRO SDK v2.0RC3... |
| 0232b5cc | `OS_SelectThread` | 20 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_thread.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_thread.c with mwccarm 1.2/... |
| 0232b5e4 | `OS_WakeupThread` | 68 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_thread.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_thread.c with mwccarm 1.2/... |
| 0232b62c | `OS_SleepThread` | 60 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_thread.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_thread.c with mwccarm 1.2/... |
| 0232b66c | `OS_ExitThread` | 56 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_thread.c | SDK OS_ExitThread — byte-identical (relocations masked), 64 B, to NITRO SDK v2.0RC3/libos.... |
| 0232b6ac | `OS_CreateThread` | 164 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_thread.c with mwccarm 1.2/... |
| 0232b760 | `OS_InitThread` | 174 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_thread.c | SDK OS_InitThread — byte-identical (relocations masked), 244 B, to NITRO SDK v2.0RC3/libos... |
| 0232b854 | `OSi_RemoveThreadFromList` | 38 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_thread.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_thread.c with mwccarm 1.2/... |
| 0232b880 | `OSi_InsertThreadToList` | 52 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_thread.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_thread.c with mwccarm 1.... |
| 0232b8b8 | `OSi_SearchFreeEntry` | 24 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_thread.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_thread.c with mwccarm 1.2/... |
| 0232b8d4 | `OS_InitContext` | 100 | arm | SDK-exact | src/match/arm9boot/sdk/libos/os_context.c | SDK OS_InitContext — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-06... |
| 0232b938 | `OS_SaveContext` | 72 | arm | SDK-exact | src/match/arm9boot/sdk/libos/os_context.c | SDK OS_SaveContext — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, Nitr... |
| 0232b984 | `OS_LoadContext` | 64 | arm | SDK-exact | src/match/arm9boot/sdk/libos/os_context.c | SDK OS_LoadContext — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, Nitr... |
| 0232b9c8 | `OS_GetConsoleType` | 8 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_emulator.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_emulator.c (NITRO SDK 2.... |
| 0232b9d8 | `OS_IsRunOnEmulator` | 4 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_emulator.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_emulator.c (NITRO SDK 2.... |
| 0232b9dc | `OS_ReceiveMessage` | 114 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_message.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_message.c with mwccarm 1... |
| 0232ba50 | `OS_SendMessage` | 104 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_message.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_message.c with mwccarm 1... |
| 0232bab8 | `OS_InitMessageQueue` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_message.c with mwccarm 1.2... |
| 0232bac8 | `OSi_DequeueHead` | 36 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_mutex.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_mutex.c with mwccarm 1.2/b... |
| 0232baec | `OSi_UnlockAllMutex` | 42 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_mutex.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_mutex.c with mwccarm 1.2/b... |
| 0232bb18 | `OS_InitMutex` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_mutex.c with mwccarm 1.2/b... |
| 0232bb24 | `DC_StoreAll` | 44 | arm | SDK-exact | src/match/arm9boot/sdk/libos/os_cache.c | SDK DC_StoreAll — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, NitroSD... |
| 0232bb50 | `DC_FlushAll` | 44 | arm | SDK-exact | src/match/arm9boot/sdk/libos/os_cache.c | SDK DC_FlushAll — libos (NitroSDK-1_0-040416) — byte-identical (relocations masked), 44 B,... |
| 0232bb7c | `DC_InvalidateRange` | 28 | arm | SDK-exact | src/match/arm9boot/sdk/libos/os_cache.c | SDK DC_InvalidateRange — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, ... |
| 0232bb98 | `DC_StoreRange` | 28 | arm | SDK-exact | src/match/arm9boot/sdk/libos/os_cache.c | SDK DC_StoreRange — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, Nitro... |
| 0232bbb4 | `DC_FlushRange` | 28 | arm | SDK-exact | src/match/arm9boot/sdk/libos/os_cache.c | SDK DC_FlushRange — libos (NitroSDK-1_0-040416) — byte-identical (relocations masked), 28 ... |
| 0232bbd0 | `DC_WaitWriteBufferEmpty` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_cache.c with mwccarm 1.2/b... |
| 0232bbdc | `OS_Init` | 56 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_init.c | SDK OS_Init — byte-identical (relocations masked), 56 B, to NITRO SDK v2.0RC3/libos.thumb.... |
| 0232bc14 | `OS_SetArenaLo` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_arena.c with mwccarm 1.2/b... |
| 0232bc20 | `OS_SetArenaHi` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_arena.c with mwccarm 1.2/b... |
| 0232bc2c | `OS_GetInitArenaLo` | 46 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_arena.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_arena.c with mwccarm 1.2/b... |
| 0232bc7c | `OS_GetInitArenaHi` | 80 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_arena.c | SDK OS_GetInitArenaHi — byte-identical (relocations masked), 132 B, to NITRO SDK v2.0RC3/l... |
| 0232bd00 | `OS_InitArenaEx` | 2 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_arena.c (RC3 body disabl... |
| 0232bd04 | `OS_InitArena` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libos/os_arena.c with mwccarm 1.2... |
| 0232bd4c | `OS_InitArenaHiAndLo` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_arena.c with mwccarm 1.2/b... |
| 0232bd90 | `OSi_ExceptionHandler` | 4 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_exception.c | SDK OSi_ExceptionHandler — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125... |
| 0232be04 | `OSi_GetAndDisplayContext` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_exception.c with mwccarm 1... |
| 0232be18 | `OSi_SetExContext` | 4 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_exception.c | SDK OSi_SetExContext — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, Ni... |
| 0232bea8 | `OSi_DisplayExContext` | 8 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_exception.c | SDK OSi_DisplayExContext — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125... |
| 0232bf14 | `OS_InitException` | 74 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_exception.c | SDK OS_InitException — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125) — ... |
| 0232bf80 | `OSi_SetTimerReserved` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_timer.c with mwccarm 1.2/b... |
| 0232bf94 | `OS_GetTick` | 104 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_tick.c | SDK OS_GetTick — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-060125... |
| 0232c010 | `OSi_CountUpTick` | 58 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_tick.c | SDK OSi_CountUpTick — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-0... |
| 0232c060 | `OS_InitTick` | 68 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_tick.c | SDK OS_InitTick — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-06012... |
| 0232c0cc | `OS_CancelAlarms` | 76 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_alarm.c | SDK OS_CancelAlarms — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-0... |
| 0232c120 | `OSi_ArrangeTimer` | 158 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_alarm.c | SDK OSi_ArrangeTimer — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, Ni... |
| 0232c1d0 | `OS_CancelAlarm` | 92 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_alarm.c | SDK OS_CancelAlarm — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-06... |
| 0232c230 | `OS_SetAlarm` | 78 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_alarm.c | SDK OS_SetAlarm — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-06012... |
| 0232c280 | `OSi_InsertAlarm` | 212 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_alarm.c | SDK OSi_InsertAlarm — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-0... |
| 0232c358 | `OS_CreateAlarm` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_alarm.c with mwccarm 1.2/b... |
| 0232c360 | `OS_InitAlarm` | 40 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_alarm.c | SDK OS_InitAlarm — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-0601... |
| 0232c390 | `OSi_SetTimer` | 88 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_alarm.c | SDK OSi_SetTimer — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-0601... |
| 0232c3fc | `OS_InitVAlarm` | 46 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_valarm.c | SDK OS_InitVAlarm — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-060... |
| 0232c43c | `OS_EnableInterrupts` | 20 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_system.c with mwccarm 1.2/... |
| 0232c450 | `OS_DisableInterrupts` | 20 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_system.c with mwccarm 1.2/... |
| 0232c464 | `OS_RestoreInterrupts` | 24 | arm | SDK-exact | src/match/arm9boot/sdk/libos/os_system.c | SDK OS_RestoreInterrupts — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-... |
| 0232c47c | `OS_DisableInterrupts_IrqAndFiq` | 20 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_system.c with mwccarm 1.2/... |
| 0232c490 | `OS_RestoreInterrupts_IrqAndFiq` | 24 | arm | SDK-exact | src/match/arm9boot/sdk/libos/os_system.c | SDK OS_RestoreInterrupts_IrqAndFiq — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp ... |
| 0232c4a8 | `OS_GetProcMode` | 12 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_system.c with mwccarm 1.2/... |
| 0232c4b4 | `OS_Halt` | 12 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_terminate_proc.c with mwcc... |
| 0232c4c0 | `OS_SpinWait` | 12 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_system.c with mwccarm 1.2/... |
| 0232c4cc | `OS_Terminate` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_terminate_proc.c with mwcc... |
| 0232c4f0 | `CTRDGi_UnlockByProcessor` | 26 | thumb | SDK-exact | src/match/arm9boot/sdk/libctrdg/ctrdg.c | SDK CTRDGi_UnlockByProcessor — libctrdg, libctrdg_sp (NitroSDK-3_0-060125, NitroSDK-3_2) —... |
| 0232c50c | `CTRDGi_LockByProcessor` | 66 | thumb | SDK-exact | src/match/arm9boot/sdk/libctrdg/ctrdg.c | SDK CTRDGi_LockByProcessor — libctrdg (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical... |
| 0232c554 | `CTRDGi_RestoreAccessCycle` | 40 | thumb | SDK-exact | src/match/arm9boot/sdk/libctrdg/ctrdg.c | SDK CTRDGi_RestoreAccessCycle — libctrdg (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identi... |
| 0232c580 | `CTRDGi_ChangeLatestAccessCycle` | 46 | thumb | SDK-exact | src/match/arm9boot/sdk/libctrdg/ctrdg.c | SDK CTRDGi_ChangeLatestAccessCycle — libctrdg (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-i... |
| 0232c5b4 | `CTRDG_IsExisting` | 164 | thumb | SDK-exact | src/match/arm9boot/sdk/libctrdg/ctrdg.c | SDK CTRDG_IsExisting — libctrdg (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical (relo... |
| 0232c66c | `CTRDG_IsPulledOut` | 50 | thumb | SDK-exact | src/match/arm9boot/sdk/libctrdg/ctrdg.c | SDK CTRDG_IsPulledOut — libctrdg (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical (rel... |
| 0232c6a8 | `CTRDGi_IsBitIDAtInit` | 40 | thumb | SDK-exact | src/match/arm9boot/sdk/libctrdg/ctrdg.c | SDK CTRDGi_IsBitIDAtInit — libctrdg (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical (... |
| 0232c6d8 | `CTRDG_IsBitID` | 38 | thumb | SDK-exact | src/match/arm9boot/sdk/libctrdg/ctrdg.c | SDK CTRDG_IsBitID/CTRDG_IsNumberID — libctrdg (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-i... |
| 0232c700 | `CTRDGi_InitCommon` | 32 | thumb | SDK-exact | src/match/arm9boot/sdk/libctrdg/ctrdg.c | SDK CTRDGi_InitCommon — libctrdg, libctrdg_sp (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-i... |
| 0232c728 | `CTRDG_Init` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libctrdg/ctrdg_proc.c with mwccarm ... |
| 0232c748 | `SVC_SoftReset` | 4 | thumb | SDK-exact |  | SDK SVC_SoftReset -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM9-TS... |
| 0232c74c | `SVC_WaitByLoop` | 4 | thumb | SDK-exact |  | SDK SVC_WaitByLoop -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM9-T... |
| 0232c750 | `SVC_WaitIntr` | 6 | thumb | SDK-exact |  | SDK SVC_WaitIntr -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM9-TS/... |
| 0232c756 | `SVC_WaitVBlankIntr` | 6 | thumb | SDK-exact |  | SDK SVC_WaitVBlankIntr -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/AR... |
| 0232c75c | `SVC_Halt` | 4 | thumb | SDK-exact |  | SDK SVC_Halt -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM9-TS/etc)... |
| 0232c760 | `SVC_Div` | 4 | thumb | SDK-exact |  | SDK SVC_Div -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM9-TS/etc),... |
| 0232c764 | `SVC_DivRem` | 6 | thumb | SDK-exact |  | SDK SVC_DivRem -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM9-TS/et... |
| 0232c76a | `SVC_CpuSet` | 4 | thumb | SDK-exact |  | SDK SVC_CpuSet -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM9-TS/et... |
| 0232c76e | `SVC_CpuSetFast` | 4 | thumb | SDK-exact |  | SDK SVC_CpuSetFast -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM9-T... |
| 0232c772 | `SVC_Sqrt` | 4 | thumb | SDK-exact |  | SDK SVC_Sqrt -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM9-TS/etc)... |
| 0232c776 | `SVC_GetCRC16` | 4 | thumb | SDK-exact |  | SDK SVC_GetCRC16 -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM9-TS/... |
| 0232c77a | `IsMmemExpanded` | 4 | thumb | SDK-exact |  | SDK IsMmemExpanded -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM9-T... |
| 0232c77e | `SVC_UnpackBits` | 4 | thumb | SDK-exact |  | SDK SVC_UnpackBits -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM9-T... |
| 0232c782 | `SVC_UncompressLZ8` | 4 | thumb | SDK-exact |  | SDK SVC_UncompressLZ8 -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM... |
| 0232c786 | `SVC_UncompressLZ16FromDevice` | 4 | thumb | SDK-exact |  | SDK SVC_UncompressLZ16FromDevice -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0... |
| 0232c78a | `SVC_UncompressHuffmanFromDevice` | 4 | thumb | SDK-exact |  | SDK SVC_UncompressHuffmanFromDevice -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v... |
| 0232c78e | `SVC_UncompressRL8` | 4 | thumb | SDK-exact |  | SDK SVC_UncompressRL8 -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0RC3 lib/ARM... |
| 0232c792 | `SVC_UncompressRL16FromDevice` | 4 | thumb | SDK-exact |  | SDK SVC_UncompressRL16FromDevice -- whole object _svc_mw.o of libsyscall.a (NITRO SDK v2.0... |
| 0232c798 | `do_autoload` | 108 | arm | MATCH | src/match/arm9boot/sdk/crt0/crt0.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/crt0/crt0.c (NITRO SDK 2.0 RC3 cr... |
| 0232c808 | `_start_AutoloadDoneCallback` | 4 | arm | MATCH | src/match/arm9boot/sdk/crt0/crt0.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/crt0/crt0.c (NITRO SDK 2.0 RC3 cr... |
| 0232c80c | `init_cp15` | 176 | arm | MATCH | src/match/arm9boot/sdk/crt0/crt0.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/crt0/crt0.c (NITRO SDK 2.0 RC3 cr... |
| 0232c8e8 | `NitroStartUp` | 4 | arm | MATCH | src/match/arm9boot/sdk/crt0/crt0.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/crt0/crt0.c (NITRO SDK 2.0 RC3 cr... |
| 0232c8ec | `memcmp` | 64 | thumb | MATCH | src/match/arm9boot/sdk/libmsl/mem_funcs.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libmsl/mem_funcs.c (CodeWarrior M... |
| 0232c92c | `memset` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmsl/mem_funcs.c with mwccarm 1.2... |
| 0232c93c | `__fill_mem` | 132 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmsl/mem_funcs.c with mwccarm 1.2... |
| 0232c9c0 | `wcschr` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmsl/wstring.c with mwccarm 1.2/b... |
| 0232c9e4 | `wcsncmp` | 46 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmsl/wstring.c with mwccarm 1.2/b... |
| 0232ca3c | `wcsncpy` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmsl/wstring.c with mwccarm 1.2/b... |
| 0232ca74 | `wcscpy` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmsl/wstring.c with mwccarm 1.2/b... |
| 0232caa4 | `_ll_udiv` | 64 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the ARM7 bo... |
| 0232cafc | `_ll_sdiv` | 424 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the ARM7 bo... |
| 0232ccac | `_ll_mul` | 32 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the ARM7 bo... |
| 0232cccc | `_s32_div_f` | 520 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the ARM7 bo... |
| 0232ced8 | `_u32_div_f` | 8 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the ARM7 bo... |
| 0232cee0 | `_u32_div_not_0_f` | 80 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the ARM7 bo... |
| 0232d0bc | `_fp_init` | 52 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL/BLX masked, pool aside... |
| 0232d0f0 | `__ieee_status` | 40 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL/BLX masked, pool aside... |
| 0232d118 | `__fp_status` | 76 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL/BLX masked, pool aside... |
| 0232d164 | `__clear` | 24 | thumb | PARTIAL |  | PARTIAL: src/match/arm9boot/sdk/libruntime/clear.c, 22 bytes differ; same behaviour (tools... |
| 0232d17c | `__call_static_initializers` | 26 | thumb | MATCH | src/match/arm9boot/sdk/libruntime/static_init.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libruntime/static_init.c with mwc... |
| 0232d19c | `__rt_fp_status_addr` | 4 | thumb | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL/BLX masked, pool aside... |
| 0232d1a4 | `__rt_fp_env_addr` | 4 | thumb | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL/BLX masked, pool aside... |
| 0232d1ac | `MTX_Scale22_` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libfx/fx_mtx22.c with mwccarm 1.2/b... |
| 0232d1b8 | `MTX_Rot22_` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libfx/fx_mtx22.c with mwccarm 1.2/b... |
| 0232d1c4 | `MTX_Concat22` | 252 | thumb | SDK-exact | src/match/arm9boot/sdk/libfx/fx_mtx22.c | SDK MTX_Concat22 — libfx (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical (relocations... |
| 0232d2c0 | `FX_DivS32` | 40 | thumb | SDK-exact | src/match/arm9boot/sdk/libfx/fx_cp.c | SDK FX_DivS32 — libfx (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical (relocations ma... |
| 0232d2fc | `FX_InvAsync` | 24 | thumb | SDK-exact | src/match/arm9boot/sdk/libfx/fx_cp.c | SDK FX_InvAsync — libfx (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical (relocations ... |
| 0232d324 | `FX_GetDivResult` | 34 | thumb | SDK-exact | src/match/arm9boot/sdk/libfx/fx_cp.c | SDK FX_GetDivResult — libfx (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-040416) — byt... |
| 0232d358 | `FX_Inv` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libfx/fx_cp.c with mwccarm 1.2/base... |
| 0232d36c | `FX_MulFunc` | 28 | arm | SDK-exact | src/match/arm9boot/sdk/libfx/fx.c | SDK FX_MulFunc — libfx (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-040416) — byte-ide... |
| 0232d388 | `GXx_SetMasterBrightness_` | 32 | thumb | MATCH | src/match/arm9boot/sdk/libgx/gx.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libgx/gx.c with mwccarm 1.2/base ... |
| 0232d3b0 | `GXS_SetGraphicsMode` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx.c with mwccarm 1.2/base (s... |
| 0232d3c4 | `GX_SetGraphicsMode` | 60 | thumb | MATCH | src/match/arm9boot/sdk/libgx/gx.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libgx/gx.c with mwccarm 1.2/base ... |
| 0232d410 | `GX_DispOn` | 42 | thumb | MATCH | src/match/arm9boot/sdk/libgx/gx.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libgx/gx.c with mwccarm 1.2/base ... |
| 0232d450 | `GX_DispOff` | 30 | thumb | MATCH | src/match/arm9boot/sdk/libgx/gx.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libgx/gx.c with mwccarm 1.2/base ... |
| 0232d484 | `GX_VBlankIntr` | 30 | thumb | MATCH | src/match/arm9boot/sdk/libgx/gx.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libgx/gx.c with mwccarm 1.2/base ... |
| 0232d4a8 | `GX_Init` | 118 | thumb | MATCH | src/match/arm9boot/sdk/libgx/gx.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libgx/gx.c with mwccarm 1.2/base ... |
| 0232d568 | `GX_InitGXState` | 52 | thumb | SDK-exact | src/match/arm9boot/sdk/libgx/gxstate.c | SDK GX_InitGXState — libgx (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical (relocatio... |
| 0232d5b4 | `GX_DisableBankForSubOBJ` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libgx/gx_vramcnt.c (NITRO SDK 2.0... |
| 0232d5c4 | `GX_DisableBankForSubBG` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libgx/gx_vramcnt.c (NITRO SDK 2.0... |
| 0232d5d4 | `GX_DisableBankForLCDC` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libgx/gx_vramcnt.c (NITRO SDK 2.0... |
| 0232d5e4 | `GX_DisableBankForARM7` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libgx/gx_vramcnt.c (NITRO SDK 2.0... |
| 0232d5f4 | `GX_DisableBankForOBJ` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libgx/gx_vramcnt.c (NITRO SDK 2.0... |
| 0232d604 | `GX_DisableBankForBG` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libgx/gx_vramcnt.c (NITRO SDK 2.0... |
| 0232d614 | `disableBankForX_` | 152 | thumb | MATCH | src/match/arm9boot/sdk/libgx/gx_vramcnt.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libgx/gx_vramcnt.c once the NITRO... |
| 0232d6d4 | `GX_SetBankForLCDC` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_vramcnt.c with mwccarm 1.2... |
| 0232d6e8 | `GX_VRAMCNT_SetLCDC_` | 142 | thumb | SDK-exact | src/match/arm9boot/sdk/libgx/gx_vramcnt.c | SDK GX_VRAMCNT_SetLCDC_ — libgx (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical (relo... |
| 0232d7a0 | `G2S_GetBG1CharPtr` | 18 | thumb | SDK-exact | src/match/arm9boot/sdk/libgx/gx_bgcnt.c | SDK G2S_GetBG1CharPtr — libgx (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-040416) — b... |
| 0232d7bc | `G2_GetBG1CharPtr` | 32 | thumb | SDK-exact | src/match/arm9boot/sdk/libgx/gx_bgcnt.c | SDK G2_GetBG1CharPtr — libgx (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-040416) — by... |
| 0232d7ec | `G2S_GetBG0CharPtr` | 18 | thumb | SDK-exact | src/match/arm9boot/sdk/libgx/gx_bgcnt.c | SDK G2S_GetBG0CharPtr — libgx (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-040416) — b... |
| 0232d808 | `G2_GetBG0CharPtr` | 32 | thumb | SDK-exact | src/match/arm9boot/sdk/libgx/gx_bgcnt.c | SDK G2_GetBG0CharPtr — libgx (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-040416) — by... |
| 0232d838 | `G2S_GetBG1ScrPtr` | 18 | thumb | SDK-exact | src/match/arm9boot/sdk/libgx/gx_bgcnt.c | SDK G2S_GetBG1ScrPtr — libgx (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-040416) — by... |
| 0232d858 | `G2_GetBG1ScrPtr` | 32 | thumb | SDK-exact | src/match/arm9boot/sdk/libgx/gx_bgcnt.c | SDK G2_GetBG1ScrPtr — libgx (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-040416) — byt... |
| 0232d88c | `G2S_GetBG0ScrPtr` | 18 | thumb | SDK-exact | src/match/arm9boot/sdk/libgx/gx_bgcnt.c | SDK G2S_GetBG0ScrPtr — libgx (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-040416) — by... |
| 0232d8ac | `G2_GetBG0ScrPtr` | 32 | thumb | SDK-exact | src/match/arm9boot/sdk/libgx/gx_bgcnt.c | SDK G2_GetBG0ScrPtr — libgx (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-040416) — byt... |
| 0232d8e0 | `G2x_SetBlendBrightness_` | 26 | thumb | SDK-exact | src/match/arm9boot/sdk/libgx/g2.c | SDK G2x_SetBlendBrightness_ — libgx (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-04041... |
| 0232d8fc | `G2x_SetBlendAlpha_` | 30 | thumb | SDK-exact | src/match/arm9boot/sdk/libgx/g2.c | SDK G2x_SetBlendAlpha_ — libgx (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-040416) — ... |
| 0232d91c | `GXS_LoadBG3Char` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232d944 | `GX_LoadBG3Char` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232d96c | `GXS_LoadBG2Char` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232d994 | `GX_LoadBG2Char` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232d9bc | `GXS_LoadBG1Char` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232d9e4 | `GX_LoadBG1Char` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232da0c | `GXS_LoadBG0Char` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232da34 | `GX_LoadBG0Char` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232da5c | `GXS_LoadBG3Scr` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232da84 | `GX_LoadBG3Scr` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232daac | `GXS_LoadBG2Scr` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232dad4 | `GX_LoadBG2Scr` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232dafc | `GXS_LoadBG1Scr` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232db24 | `GX_LoadBG1Scr` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232db4c | `GXS_LoadBG0Scr` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232db74 | `GX_LoadBG0Scr` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232db9c | `GXS_LoadOBJ` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232dbc4 | `GX_LoadOBJ` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232dbec | `GXS_LoadOAM` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232dc14 | `GX_LoadOAM` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232dc3c | `GXS_LoadOBJPltt` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232dc64 | `GX_LoadOBJPltt` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232dc8c | `GXS_LoadBGPltt` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232dcb4 | `GX_LoadBGPltt` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libgx/gx_load2d.c with mwccarm 1.2/... |
| 0232dcdc | `MI_SetWramBank` | 6 | thumb | MATCH | src/match/arm9boot/sdk/libmi/mi_wram.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libmi/mi_wram.c (NITRO SDK 2.0 RC... |
| 0232dce8 | `MI_StopDma` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmi/mi_dma.c with mwccarm 1.2/bas... |
| 0232dd28 | `MI_DmaCopy16` | 56 | thumb | MATCH | src/match/arm9boot/sdk/libmi/mi_dma.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmi/mi_dma.c with mwccarm 1.2/bas... |
| 0232dd68 | `MI_DmaCopy32` | 56 | thumb | MATCH | src/match/arm9boot/sdk/libmi/mi_dma.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmi/mi_dma.c with mwccarm 1.2/bas... |
| 0232ddac | `MIi_CpuClear16` | 24 | arm | SDK-exact | src/match/arm9boot/sdk/libmi/mi_memory.c | SDK MIi_CpuClear16 — libmi, libmi_sp (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-0404... |
| 0232ddc4 | `MIi_CpuCopy16` | 28 | arm | SDK-exact | src/match/arm9boot/sdk/libmi/mi_memory.c | SDK MIi_CpuCopy16 — libmi, libmi_sp (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-04041... |
| 0232dde0 | `MIi_CpuClear32` | 20 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmi/mi_memory.c with mwccarm 1.2/... |
| 0232ddf4 | `MIi_CpuCopy32` | 24 | arm | SDK-exact | src/match/arm9boot/sdk/libmi/mi_memory.c | SDK MIi_CpuCopy32 — libmi, libmi_sp (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-04041... |
| 0232de0c | `MIi_CpuClearFast` | 76 | arm | SDK-exact | src/match/arm9boot/sdk/libmi/mi_memory.c | SDK MIi_CpuClearFast — libmi, libmi_sp (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identica... |
| 0232de58 | `MIi_CpuCopyFast` | 56 | arm | SDK-exact | src/match/arm9boot/sdk/libmi/mi_memory.c | SDK MIi_CpuCopyFast — libmi, libmi_sp (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical... |
| 0232de90 | `MI_CpuFill8` | 24 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmi/mi_memory.c with mwccarm 1.2/... |
| 0232dea8 | `MI_CpuCopy8` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmi/mi_memory.c with mwccarm 1.2/... |
| 0232dec4 | `MI_SwapWord` | 8 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmi/mi_swap.c with mwccarm 1.2/ba... |
| 0232decc | `SND_Init` | 30 | thumb | MATCH | object:libsnd.thumb.a | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_main.c with mwccarm 20... |
| 0232def0 | `PushCommand_impl` | 46 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_interface.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_interface.c with mwcca... |
| 0232df20 | `SNDi_SetSurroundDecay` | 24 | thumb | MATCH | object:libsnd.thumb.a | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_interface.c with mwcca... |
| 0232df38 | `SNDi_SetTrackParam` | 36 | thumb | MATCH | object:libsnd.thumb.a | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_interface.c with mwcca... |
| 0232df5c | `SNDi_SetPlayerParam` | 32 | thumb | MATCH | object:libsnd.thumb.a | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_interface.c with mwcca... |
| 0232df7c | `SND_SetOutputSelector` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd/snd_interface.c with mwccarm... |
| 0232df9c | `SND_SetupChannelPcm` | 46 | thumb | MATCH | object:libsnd.thumb.a | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_interface.c with mwcca... |
| 0232dfd8 | `SND_SetChannelVolume` | 32 | thumb | MATCH | object:libsnd.thumb.a | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_interface.c with mwcca... |
| 0232dff8 | `SND_UnlockChannel` | 28 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_interface.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_interface.c with mwcca... |
| 0232e014 | `SND_LockChannel` | 28 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_interface.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_interface.c with mwcca... |
| 0232e030 | `SND_SetupAlarm` | 40 | thumb | MATCH | object:libsnd.thumb.a | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_interface.c with mwcca... |
| 0232e058 | `SND_SetupCapture` | 58 | thumb | MATCH | object:libsnd.thumb.a | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_interface.c with mwcca... |
| 0232e094 | `SND_StopTimer` | 70 | thumb | MATCH | object:libsnd.thumb.a | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_interface.c with mwcca... |
| 0232e0dc | `SND_StartTimer` | 32 | thumb | MATCH | object:libsnd.thumb.a | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_interface.c with mwcca... |
| 0232e0fc | `SND_SetTrackModDepth` | 22 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd/snd_interface.c with mwccarm... |
| 0232e114 | `SND_SetTrackPitch` | 22 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd/snd_interface.c with mwccarm... |
| 0232e12c | `SND_SetPlayerChannelPriority` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd/snd_interface.c with mwccarm... |
| 0232e140 | `SND_SetPlayerVolume` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd/snd_interface.c with mwccarm... |
| 0232e154 | `SND_StopSeq` | 24 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_interface.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_interface.c with mwcca... |
| 0232e16c | `SND_StartSeq` | 32 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_interface.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd/snd_interface.c with mwccarm... |
| 0232e18c | `AllocCommand` | 28 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e1b0 | `RequestCommandProc` | 30 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e1d0 | `InitPXI` | 60 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e210 | `PxiFifoCallback` | 32 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e230 | `SND_CountWaitingCommand` | 24 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e24c | `SND_CountReservedCommand` | 20 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e264 | `SND_CountFreeCommand` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e27c | `SND_IsFinishedCommandTag` | 40 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e2ac | `SND_GetCurrentCommandTag` | 20 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e2cc | `SND_WaitForCommandProc` | 76 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e318 | `SND_FlushCommand` | 166 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e3e0 | `SND_PushCommand` | 26 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e404 | `SND_AllocCommand` | 106 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e470 | `SND_RecvCommandReply` | 120 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e500 | `SND_CommandInit` | 122 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_command.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_command.c with mwccarm... |
| 0232e5b4 | `SNDi_CallAlarmHandler` | 42 | thumb | SDK-exact | src/match/arm9boot/sdk/libsnd/snd_alarm.c | SDK SNDi_CallAlarmHandler — libsnd (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical (r... |
| 0232e5e4 | `SNDi_SetAlarmHandler` | 34 | thumb | MATCH | object:libsnd.thumb.a | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd/snd_alarm.c with mwccarm 2.0... |
| 0232e60c | `SNDi_IncAlarmId` | 18 | thumb | MATCH | object:libsnd.thumb.a | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd/snd_alarm.c with mwccarm 2.0... |
| 0232e624 | `SND_AlarmInit` | 22 | thumb | SDK-exact | src/match/arm9boot/sdk/libsnd/snd_alarm.c | SDK SND_AlarmInit — libsnd (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical (relocatio... |
| 0232e640 | `SNDi_InitSharedWork` | 72 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_work.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_work.c with mwccarm 20... |
| 0232e690 | `SNDi_GetFinishedCommandTag` | 26 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_work.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_work.c with mwccarm 20... |
| 0232e6b4 | `SND_GetChannelStatus` | 26 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_work.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_work.c with mwccarm 20... |
| 0232e6d8 | `SND_GetPlayerStatus` | 26 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_work.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_work.c with mwccarm 20... |
| 0232e6fc | `SND_AssignWaveArc` | 122 | thumb | MATCH | src/match/arm9boot/sdk/libsnd/snd_bank.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libsnd/snd_bank.c with mwccarm 20... |
| 0232e778 | `PXI_Init` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/libpxi/pxi_init.c with mwccarm 1.... |
| 0232e780 | `PXIi_HandlerRecvFifoNotEmpty` | 186 | thumb | SDK-exact | src/match/arm9boot/sdk/libpxi/pxi_fifo.c | SDK PXIi_HandlerRecvFifoNotEmpty — libpxi (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-ident... |
| 0232e858 | `PXI_SendWordByFifo` | 128 | thumb | SDK-exact | src/match/arm9boot/sdk/libpxi/pxi_fifo.c | SDK PXI_SendWordByFifo — libpxi (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical (relo... |
| 0232e8ec | `PXI_IsCallbackReady` | 36 | thumb | SDK-exact | src/match/arm9boot/sdk/libpxi/pxi_fifo.c | SDK PXI_IsCallbackReady — libpxi (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical (rel... |
| 0232e918 | `PXI_SetFifoRecvCallback` | 68 | thumb | SDK-exact | src/match/arm9boot/sdk/libpxi/pxi_fifo.c | SDK PXI_SetFifoRecvCallback — libpxi (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical ... |
| 0232e968 | `PXI_InitFifo` | 134 | thumb | SDK-exact | src/match/arm9boot/sdk/libpxi/pxi_fifo.c | SDK PXI_InitFifo — byte-identical (relocations masked), 176 B, to NITRO SDK v2.0RC3/libpxi... |
| 0232ea18 | `CP_RestoreContext` | 44 | thumb | SDK-exact | src/match/arm9boot/sdk/libcp/cp_context.c | SDK CP_RestoreContext — libcp (NitroSDK-3_0-060125) — byte-identical (relocations masked),... |
| 0232ea58 | `CP_SaveContext` | 32 | thumb | SDK-exact | src/match/arm9boot/sdk/libcp/cp_context.c | SDK CP_SaveContext — libcp (NitroSDK-3_0-060125) — byte-identical (relocations masked), 72... |
| 0232eaa0 | `TP_WaitBusy` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi/tp.c with mwccarm 1.2/base (... |
| 0232eab0 | `TP_GetCalibratedPoint` | 192 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/tp.c | SDK TP_GetCalibratedPoint — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3_0-0... |
| 0232eb78 | `TP_CalcCalibrateParam` | 394 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/tp.c | SDK TP_CalcCalibrateParam — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3_0-0... |
| 0232ed24 | `TP_WaitRawResult` | 46 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/tp.c | SDK TP_WaitRawResult — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3_0-060125... |
| 0232ed58 | `TP_RequestSamplingAsync` | 96 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/tp.c | SDK TP_RequestSamplingAsync — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3_0... |
| 0232edc0 | `TP_SetCalibrateParam` | 132 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi/tp.c with mwccarm 1.2/base (... |
| 0232ee60 | `TP_Init` | 70 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/tp.c | SDK TP_Init — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3_0-060125, NitroSD... |
| 0232eeb4 | `TPi_TpCallback` | 234 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi/tp.c with mwccarm 1.2/base (... |
| 0232efbc | `PMi_SetLCDPower` | 118 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi/pm.c with mwccarm 1.2/base (... |
| 0232f040 | `PM_GoSleepMode` | 180 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi/pm.c with mwccarm 1.2/base (... |
| 0232f10c | `PMi_SendPxiData` | 28 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/pm.c | SDK PMi_SendPxiData — libpm_sp, libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3... |
| 0232f128 | `PM_GetBattery` | 40 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi/pm.c with mwccarm 1.2/base (... |
| 0232f150 | `PM_ForceToPowerOff` | 28 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/pm.c | SDK PM_ForceToPowerOff — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3_0-0601... |
| 0232f170 | `PM_ForceToPowerOffAsync` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi/pm.c with mwccarm 1.2/base (... |
| 0232f180 | `PM_SetBackLight` | 28 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/pm.c | SDK PM_SetBackLight/PMi_ReadRegister/PMi_WriteRegister — libspi, libspi_TS0, libspi_TS100,... |
| 0232f1a0 | `PM_SetBackLightAsync` | 84 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/pm.c | SDK PM_SetBackLightAsync — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3_0-06... |
| 0232f1f8 | `PMi_SetLED` | 28 | thumb | MATCH | src/match/arm9boot/sdk/libspi/pm.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi/pm.c with mwccarm 1.2/base (... |
| 0232f218 | `PMi_SetLEDAsync` | 48 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/pm.c | SDK PMi_SetLEDAsync — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3_0-060125,... |
| 0232f254 | `PMi_WriteRegister` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi/pm.c with mwccarm 1.2/base (... |
| 0232f274 | `PMi_WriteRegisterAsync` | 74 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/pm.c | SDK PMi_WriteRegisterAsync — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3_0-... |
| 0232f2d0 | `PMi_ReadRegister` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi/pm.c with mwccarm 1.2/base (... |
| 0232f2f0 | `PMi_ReadRegisterAsync` | 66 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/pm.c | SDK PMi_ReadRegisterAsync — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3_0-0... |
| 0232f348 | `PM_SendUtilityCommandAsync` | 66 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/pm.c | SDK PM_SendUtilityCommandAsync — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-... |
| 0232f39c | `PMi_SendSleepStart` | 102 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/pm.c | SDK PMi_SendSleepStart — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3_0-0601... |
| 0232f41c | `PMi_CommonCallback` | 126 | thumb | MATCH | src/match/arm9boot/sdk/libspi/pm.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi/pm.c with mwccarm 1.2/base (... |
| 0232f4b4 | `PM_Init` | 90 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/pm.c | SDK PM_Init — byte-identical (relocations masked), 120 B, to NITRO SDK v2.0RC3/libspi.thum... |
| 0232f52c | `PMi_CallCallbackAndUnlock` | 36 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/pm.c | SDK PMi_CallCallbackAndUnlock — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3... |
| 0232f558 | `PMi_WaitBusy` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi/pm.c with mwccarm 1.2/base (... |
| 0232f568 | `PMi_Lock` | 44 | thumb | SDK-exact | src/match/arm9boot/sdk/libspi/pm.c | SDK PMi_Lock — libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3_0-060125, NitroS... |
| 0232f598 | `RtcWaitBusy` | 20 | arm | MATCH | src/match/arm9boot/sdk/librtc/external.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/librtc/external.c with mwccarm 1.... |
| 0232f5b0 | `RtcGetResultCallback` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/external.c with mwccarm 1.2/... |
| 0232f5bc | `RtcCheckTime` | 102 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/external.c with mwccarm 1.2/... |
| 0232f62c | `RtcCheckDate` | 86 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/external.c with mwccarm 1.2/... |
| 0232f690 | `RtcMakeAlarmParam` | 140 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/external.c with mwccarm 1.2/... |
| 0232f730 | `RtcHEX2BCD` | 68 | thumb | MATCH | src/match/arm9boot/sdk/librtc/external.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/librtc/external.c with mwccarm 1.... |
| 0232f778 | `RtcBCD2HEX` | 72 | thumb | MATCH | src/match/arm9boot/sdk/librtc/external.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/librtc/external.c with mwccarm 1.... |
| 0232f7c0 | `RtcCommonCallback` | 680 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/external.c with mwccarm 1.2/... |
| 0232faa8 | `RTC_SetAlarmParam` | 34 | thumb | MATCH | src/match/arm9boot/sdk/librtc/external.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/librtc/external.c with mwccarm 1.... |
| 0232fad4 | `RTC_SetAlarmParamAsync` | 118 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/external.c with mwccarm 1.2/... |
| 0232fb54 | `RTC_SetAlarmStatus` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/external.c with mwccarm 1.2/... |
| 0232fb80 | `RTC_SetAlarmStatusAsync` | 104 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/external.c with mwccarm 1.2/... |
| 0232fbec | `RTC_SetAlarmInterrupt` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/external.c with mwccarm 1.2/... |
| 0232fbf8 | `RTCi_SetRegAdjust` | 34 | thumb | MATCH | src/match/arm9boot/sdk/librtc/external.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/librtc/external.c with mwccarm 1.... |
| 0232fc24 | `RTCi_SetRegAdjustAsync` | 90 | thumb | MATCH | src/match/arm9boot/sdk/librtc/external.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/librtc/external.c with mwccarm 1.... |
| 0232fc88 | `RTC_SetDateTime` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/external.c with mwccarm 1.2/... |
| 0232fcb4 | `RTC_SetDateTimeAsync` | 92 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/external.c with mwccarm 1.2/... |
| 0232fd1c | `RTC_GetDateTime` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/external.c with mwccarm 1.2/... |
| 0232fd48 | `RTC_GetDateTimeAsync` | 92 | thumb | MATCH | src/match/arm9boot/sdk/librtc/external.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/librtc/external.c with mwccarm 1.... |
| 0232fda8 | `RTC_Init` | 66 | thumb | MATCH | src/match/arm9boot/sdk/librtc/external.c | MATCH: recompiled byte-exact from src/match/arm9boot/sdk/librtc/external.c with mwccarm 1.... |
| 0232fdf8 | `RtcSendPxiCommand` | 40 | thumb | SDK-exact | src/match/arm9boot/sdk/librtc/internal.c | SDK RtcSendPxiCommand — librtc (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identical (reloc... |
| 0232fe24 | `RTCi_WriteRawAdjustAsync` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/internal.c with mwccarm 1.2/... |
| 0232fe30 | `RTCi_WriteRawStatus2Async` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/internal.c with mwccarm 1.2/... |
| 0232fe3c | `RTCi_ReadRawStatus2Async` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/internal.c with mwccarm 1.2/... |
| 0232fe48 | `RTCi_WriteRawAlarm2Async` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/internal.c with mwccarm 1.2/... |
| 0232fe54 | `RTCi_WriteRawAlarm1Async` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/internal.c with mwccarm 1.2/... |
| 0232fe60 | `RTCi_WriteRawDateTimeAsync` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/internal.c with mwccarm 1.2/... |
| 0232fe6c | `RTCi_ReadRawDateTimeAsync` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc/internal.c with mwccarm 1.2/... |
| 02330910 | `OS_IrqHandler` | 8 | thumb | SDK-exact | src/match/arm9boot/sdk/libos/os_irqHandler.c | SDK OS_IrqHandler — libos, libos_TS0, libos_TS100, libos_TS200 (NitroSDK-3_0-060125, Nitro... |
| 02330968 | `OS_IrqHandler_ThreadSwitch` | 144 | thumb | MATCH | src/match/arm9boot/sdk/libos/os_irqHandler.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_irqHandler.c with mwccarm ... |
| 02330abc | `MIi_DmaSetParams_wait` | 46 | thumb | MATCH | src/match/arm9boot/sdk/libmi/mi_dma.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmi/mi_dma.c with mwccarm 1.2/bas... |

## Part 2 - ARM7 boot (arm7boot_rebased.bin @ 0x037FA800)

| Address | Name | Size | Mode | Status | src | Comment (start) |
|---|---|---|---|---|---|---|
| 037fa800 | `_start` | 136 | arm | MATCH | src/arm7/boot/boot.c, src/arm7/boot/user/boot.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/crt0/crt0.c (NitroSDK 3.2 crt0 in... |
| 037fa8ac | `__call_static_initializers` | 8 | arm | VENEER |  |  |
| 037fa8b8 | `do_autoload` | 112 | arm | MATCH | src/arm7/boot/boot.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/crt0/crt0.c (NitroSDK 3.2 crt0 in... |
| 037fa928 | `_start_AutoloadDoneCallback` | 4 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/crt0/crt0.c (NitroSDK 3.2 crt0 in... |
| 037fa92c | `detect_main_memory_size` | 56 | arm | SDK-exact | src/arm7/boot/boot.c, src/match/arm7boot/sdk/crt0/crt0.c | SDK detect_main_memory_size — crt0.o (NitroSDK-3_2) — byte-identical (relocations masked),... |
| 037fa968 | `NitroSpStartUp` | 4 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/crt0/crt0.c (NitroSDK 3.2 crt0 in... |
| 037fa96c | `boot_GetBiosProcs` | 28 | thumb | MATCH |  | MATCH: reconstructed in src/match/arm7boot/user/boot_load.c, byte-exact after recompilatio... |
| 037fa998 | `boot_EnterAgbMode` | 64 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_load.c with mwccarm 1.2/base ... |
| 037fa9e4 | `boot_Arm7Finalize` | 116 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_load.c with mwccarm 1.2/base ... |
| 037faa90 | `boot_LoadGuiCode` | 98 | thumb | MATCH | src/arm7/boot/boot.c | Role: Loads parts 3 and 4 (GUI code) from the flash, then raises FW_STATUS_GUI_LOADED. / M... |
| 037fab20 | `boot_LoadGuiData` | 42 | thumb | MATCH | src/arm7/boot/boot.c | Role: Loads part 5 (GUI data) from the flash, then raises FW_STATUS_DATA_LOADED. / MATCH: ... |
| 037fab60 | `boot_ReadFirmwareHeader` | 34 | thumb | MATCH | src/arm7/boot/nvram.c | MATCH: reconstructed in src/match/arm7boot/user/boot_load.c, byte-exact after recompilatio... |
| 037fab8c | `boot_ClearUnusedRam` | 88 | thumb | MATCH |  | MATCH: reconstructed in src/match/arm7boot/user/boot_load.c, byte-exact after recompilatio... |
| 037fabfc | `boot_InitRtcStatus` | 80 | thumb | MATCH | src/arm7/boot/rtc.c | Role: Resets the RTC interrupt configuration at boot. / MATCH: reconstructed in src/match/... |
| 037fac50 | `boot_PostNvramCommand` | 32 | thumb | MATCH | src/arm7/boot/nvram.c | Role: Fills the NVRAM command block and wakes the worker thread. / MATCH: reconstructed in... |
| 037fac78 | `boot_NvramThread` | 84 | thumb | MATCH | src/arm7/boot/nvram.c | Role: Worker thread executing the posted NVRAM commands. / MATCH: reconstructed in src/mat... |
| 037facd8 | `boot_VBlankLedUpdate` | 32 | thumb | MATCH | src/arm7/boot/pm.c | Role: V-blank LED update, then sets the V-blank flag of the IRQ check. / MATCH: reconstruc... |
| 037fad00 | `boot_RequestHandOver` | 8 | thumb | MATCH | src/arm7/boot/boot.c | MATCH: reconstructed in src/match/arm7boot/user/boot_load.c, byte-exact after recompilatio... |
| 037fad0c | `boot_PxiSystemCallback` | 48 | thumb | MATCH | src/arm7/boot/boot.c | MATCH: reconstructed in src/match/arm7boot/user/boot_load.c, byte-exact after recompilatio... |
| 037fad40 | `boot_SetStatusFlag` | 36 | thumb | MATCH | src/arm7/boot/boot.c | MATCH: reconstructed in src/match/arm7boot/user/boot_load.c, byte-exact after recompilatio... |
| 037fad68 | `NitroSpMain` | 498 | thumb | MATCH |  | Renamed 2026-09-23 (was arm7_main): the function crt0 _start jumps to (ldr r1, =NitroSpMai... |
| 037fafec | `OS_GetLockID` | 2 | thumb | VENEER |  |  |
| 037faff0 | `OS_GetLockID` | 4 | arm | VENEER |  |  |
| 037faff8 | `OS_EnableInterrupts` | 2 | thumb | VENEER |  |  |
| 037faffc | `OS_EnableInterrupts` | 4 | arm | VENEER |  |  |
| 037fb004 | `thunk_gui_Startup` | 2 | thumb | VENEER |  |  |
| 037fb008 | `thunk_gui_Startup` | 4 | arm | VENEER |  |  |
| 037fb010 | `boot_LoadWifiCalibration` | 78 | thumb | MATCH |  | Role: Verifies the WiFi calibration block and initialises the RF from it. / MATCH: reconst... |
| 037fb068 | `boot_WaitFlashReady` | 34 | thumb | MATCH | src/arm7/boot/spi.c | Role: Waits until the firmware flash reports the end of the write. / MATCH: reconstructed ... |
| 037fb08c | `boot_ReadFirmwareFlash` | 28 | thumb | MATCH | src/arm7/boot/spi.c | Role: Reads the firmware flash once the device is idle. / MATCH: reconstructed in src/matc... |
| 037fb0a8 | `Wl_WaitRfBusy` | 24 | thumb | MATCH | src/arm7/boot/wifi_nic.c | MATCH: reconstructed in src/match/arm7boot/user/boot_wlcal.c, byte-exact after recompilati... |
| 037fb0c8 | `Wl_RfWrite` | 28 | thumb | MATCH | src/arm7/boot/wifi_nic.c | MATCH: reconstructed in src/match/arm7boot/user/boot_wlcal.c, byte-exact after recompilati... |
| 037fb0ec | `Wl_WaitBbBusy` | 24 | thumb | MATCH | src/arm7/boot/wifi_nic.c | MATCH: reconstructed in src/match/arm7boot/user/boot_wlcal.c, byte-exact after recompilati... |
| 037fb10c | `Wl_BbWrite` | 38 | thumb | MATCH | src/arm7/boot/wifi_nic.c | MATCH: reconstructed in src/match/arm7boot/user/boot_wlcal.c, byte-exact after recompilati... |
| 037fb140 | `Wl_BbRead` | 30 | thumb | MATCH | src/arm7/boot/wifi_nic.c | MATCH: reconstructed in src/match/arm7boot/user/boot_wlcal.c, byte-exact after recompilati... |
| 037fb16c | `Wl_RfWriteData` | 22 | thumb | MATCH |  | MATCH: reconstructed in src/match/arm7boot/user/boot_wlcal.c, byte-exact after recompilati... |
| 037fb188 | `InitBaseBand` | 54 | thumb | MATCH | src/arm7/boot/wifi_nic.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 037fb1c8 | `Wl_ReadRfInitFromFlash` | 70 | thumb | MATCH |  | MATCH: reconstructed in src/match/arm7boot/user/boot_wlcal.c, byte-exact after recompilati... |
| 037fb210 | `MIi_CpuClear16` | 2 | thumb | VENEER |  |  |
| 037fb214 | `MIi_CpuClear16` | 4 | arm | VENEER |  |  |
| 037fb21c | `calc_NextCRC` | 80 | thumb | SDK-exact | src/arm7/boot/wifi_nic.c, src/match/arm7boot/sdk/libwl_sp/WlNic.c | SDK calc_NextCRC — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 88 B, Th... |
| 037fb274 | `boot_CheckWifiCalibrationCrc` | 100 | thumb | MATCH |  | Role: Checks the CRC16 of the WiFi calibration block. / MATCH: reconstructed in src/match/... |
| 037fb2dc | `Wl_ShutdownRf` | 54 | thumb | MATCH | src/arm7/boot/wifi_nic.c | MATCH: reconstructed in src/match/arm7boot/user/boot_wlcal.c, byte-exact after recompilati... |
| 037fb324 | `Wl_WakeUpRf` | 28 | thumb | MATCH | src/arm7/boot/wifi_nic.c | MATCH: reconstructed in src/match/arm7boot/user/boot_wlcal.c, byte-exact after recompilati... |
| 037fb34c | `MainTaskRoutine` | 102 | thumb | MATCH | src/arm7/boot/wifi_task.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TaskMan.c with mwccarm 1.2... |
| 037fb3c4 | `AddTask` | 122 | thumb | MATCH | src/arm7/boot/wifi_task.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TaskMan.c with mwccarm 1.2... |
| 037fb450 | `DeleteTask` | 72 | thumb | MATCH | src/arm7/boot/wifi_task.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TaskMan.c with mwccarm 1.2... |
| 037fb4a4 | `LowestIdleTask` | 40 | thumb | MATCH | src/arm7/boot/wifi_task.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TaskMan.c with mwccarm 1.2... |
| 037fb4d4 | `ExecuteMessage` | 36 | thumb | MATCH | src/arm7/boot/wifi_task.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TaskMan.c with mwccarm 1.2... |
| 037fb500 | `NewHeapBuf` | 72 | thumb | SDK-exact | src/match/arm7boot/sdk/libwl_sp/BufMan.c | SDK NewHeapBuf — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 80 B, Thum... |
| 037fb550 | `DeleteHeapBuf` | 130 | thumb | SDK-exact | src/arm7/boot/wifi_task.c, src/match/arm7boot/sdk/libwl_sp/BufMan.c | SDK DeleteHeapBuf — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 140 B, ... |
| 037fb5dc | `AllocateHeapBuf` | 94 | thumb | MATCH | src/arm7/boot/wifi_task.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/BufMan.c with mwccarm 1.2/... |
| 037fb648 | `ReleaseHeapBuf` | 74 | thumb | MATCH | src/arm7/boot/wifi_task.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/BufMan.c with mwccarm 1.2/... |
| 037fb6a0 | `MoveHeapBuf` | 70 | thumb | SDK-exact | src/arm7/boot/wifi_task.c, src/match/arm7boot/sdk/libwl_sp/BufMan.c | SDK MoveHeapBuf — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 80 B, Thu... |
| 037fb6f0 | `AddHeapBuf` | 90 | thumb | SDK-exact | src/match/arm7boot/sdk/libwl_sp/BufMan.c | SDK AddHeapBuf — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 100 B, Thu... |
| 037fb758 | `RequestCmdTask` | 456 | thumb | MATCH | src/arm7/boot/wifi_task.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlCmdIf.c with mwccarm 1.2... |
| 037fb960 | `SendMessageToWmDirect` | 88 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlCmdIf.c with mwccarm 1.2... |
| 037fb9c8 | `WStart` | 660 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libwl_sp/WlNic.c (Marionea 2.60 s... |
| 037fbd18 | `thunk_RND_init` | 2 | thumb | VENEER |  |  |
| 037fbd1c | `thunk_RND_init` | 8 | arm | VENEER |  |  |
| 037fbd28 | `thunk_InitCAM` | 2 | thumb | VENEER |  |  |
| 037fbd2c | `thunk_InitCAM` | 8 | arm | VENEER |  |  |
| 037fbd38 | `thunk_InitApList` | 2 | thumb | VENEER |  |  |
| 037fbd3c | `thunk_InitApList` | 8 | arm | VENEER |  |  |
| 037fbd48 | `_ll_udiv` | 2 | thumb | VENEER |  |  |
| 037fbd4c | `_ll_udiv` | 4 | arm | VENEER |  |  |
| 037fbd54 | `_ll_mul` | 2 | thumb | VENEER |  |  |
| 037fbd58 | `_ll_mul` | 4 | arm | VENEER |  |  |
| 037fbd60 | `thunk_StartBeaconFrame` | 2 | thumb | VENEER |  |  |
| 037fbd64 | `thunk_StartBeaconFrame` | 8 | arm | VENEER |  |  |
| 037fbd70 | `thunk_WDisableTmpttPowerSave` | 2 | thumb | VENEER |  |  |
| 037fbd74 | `thunk_WDisableTmpttPowerSave` | 8 | arm | VENEER |  |  |
| 037fbd80 | `thunk_WSetPowerState` | 2 | thumb | VENEER |  |  |
| 037fbd84 | `thunk_WSetPowerState` | 8 | arm | VENEER |  |  |
| 037fbd90 | `thunk_WaitLoop_Rxpe` | 2 | thumb | VENEER |  |  |
| 037fbd94 | `thunk_WaitLoop_Rxpe` | 8 | arm | VENEER |  |  |
| 037fbda0 | `WStop` | 92 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 037fbe28 | `thunk_ClearPeriodicTimeOut` | 2 | thumb | VENEER |  |  |
| 037fbe2c | `thunk_ClearPeriodicTimeOut` | 8 | arm | VENEER |  |  |
| 037fbe38 | `thunk_ClearTimeOut` | 2 | thumb | VENEER |  |  |
| 037fbe3c | `thunk_ClearTimeOut` | 8 | arm | VENEER |  |  |
| 037fbe48 | `thunk_StopBeaconFrame` | 2 | thumb | VENEER |  |  |
| 037fbe4c | `thunk_StopBeaconFrame` | 8 | arm | VENEER |  |  |
| 037fbe58 | `thunk_DeleteAllTxFrames` | 2 | thumb | VENEER |  |  |
| 037fbe5c | `thunk_DeleteAllTxFrames` | 8 | arm | VENEER |  |  |
| 037fbe68 | `thunk_ReleaseAllWlHeapBuf` | 2 | thumb | VENEER |  |  |
| 037fbe6c | `thunk_ReleaseAllWlHeapBuf` | 8 | arm | VENEER |  |  |
| 037fbe78 | `WSetStaState` | 92 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 037fbee0 | `thunk_WShutdown` | 2 | thumb | VENEER |  |  |
| 037fbee4 | `thunk_WShutdown` | 8 | arm | VENEER |  |  |
| 037fbef0 | `thunk_WSetForcePowerState` | 2 | thumb | VENEER |  |  |
| 037fbef4 | `thunk_WSetForcePowerState` | 8 | arm | VENEER |  |  |
| 037fbf00 | `thunk_WWakeUp` | 2 | thumb | VENEER |  |  |
| 037fbf04 | `thunk_WWakeUp` | 8 | arm | VENEER |  |  |
| 037fbf10 | `thunk_WEnableTmpttPowerSave` | 2 | thumb | VENEER |  |  |
| 037fbf14 | `thunk_WEnableTmpttPowerSave` | 8 | arm | VENEER |  |  |
| 037fbf20 | `thunk_SetupPeriodicTimeOut` | 2 | thumb | VENEER |  |  |
| 037fbf24 | `thunk_SetupPeriodicTimeOut` | 8 | arm | VENEER |  |  |
| 037fbf30 | `WlIntr` | 206 | thumb | SDK-exact | src/match/arm7boot/sdk/libwl_sp/WlIntr.c | SDK WlIntr — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 244 B, Thumb. ... |
| 037fc024 | `thunk_WlIntrRfWakeup` | 2 | thumb | VENEER |  |  |
| 037fc028 | `thunk_WlIntrRfWakeup` | 8 | arm | VENEER |  |  |
| 037fc034 | `WlIntrPreTbtt` | 104 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 037fc0ac | `WlIntrTbtt` | 500 | thumb | MATCH | src/arm7/boot/wifi_mac.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 037fc2e4 | `thunk_WL_WriteByte` | 2 | thumb | VENEER |  |  |
| 037fc2e8 | `thunk_WL_WriteByte` | 8 | arm | VENEER |  |  |
| 037fc2f4 | `WlIntrActEnd` | 62 | thumb | MATCH | src/arm7/boot/wifi_mac.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 037fc34c | `WlIntrCntOvf` | 26 | thumb | SDK-exact | src/match/arm7boot/sdk/libwl_sp/WlIntr.c | SDK WlIntrCntOvf — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 40 B, Th... |
| 037fc374 | `thunk_WUpdateCounter` | 2 | thumb | VENEER |  |  |
| 037fc378 | `thunk_WUpdateCounter` | 8 | arm | VENEER |  |  |
| 037fc384 | `WlIntrTxErr` | 174 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 037fc460 | `WlIntrRxCntup` | 250 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 037fc5a8 | `_s32_div_f` | 2 | thumb | VENEER |  |  |
| 037fc5ac | `_s32_div_f` | 4 | arm | VENEER |  |  |
| 037fc5b4 | `_s32_div_f` | 2 | thumb | VENEER |  |  |
| 037fc5b8 | `_s32_div_f` | 4 | arm | VENEER |  |  |
| 037fc5c0 | `thunk_WCheckTxBuf` | 2 | thumb | VENEER |  |  |
| 037fc5c4 | `thunk_WCheckTxBuf` | 8 | arm | VENEER |  |  |
| 037fc5d0 | `WlIntrTxEnd` | 374 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 037fc798 | `thunk_IntrCarrierSuppresionSignal` | 2 | thumb | VENEER |  |  |
| 037fc79c | `thunk_IntrCarrierSuppresionSignal` | 8 | arm | VENEER |  |  |
| 037fc7a8 | `WlIntrRxEnd` | 412 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 037fc98c | `thunk_SetFatalErr` | 2 | thumb | VENEER |  |  |
| 037fc990 | `thunk_SetFatalErr` | 8 | arm | VENEER |  |  |
| 037fc99c | `WlIntrMpEnd` | 138 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 037fca4c | `thunk_SetupUsTimeOut` | 2 | thumb | VENEER |  |  |
| 037fca50 | `thunk_SetupUsTimeOut` | 8 | arm | VENEER |  |  |
| 037fca5c | `WlIntrStartTx` | 96 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 037fcadc | `WlIntrStartRx` | 382 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 037fccb0 | `thunk_MultiPollRevicedClearSeq` | 2 | thumb | VENEER |  |  |
| 037fccb4 | `thunk_MultiPollRevicedClearSeq` | 8 | arm | VENEER |  |  |
| 037fccc0 | `SetParentTbttTxq` | 86 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 037fcd20 | `thunk_ResetTxqPri` | 2 | thumb | VENEER |  |  |
| 037fcd24 | `thunk_ResetTxqPri` | 8 | arm | VENEER |  |  |
| 037fcd30 | `MacBugTxMp` | 58 | thumb | SDK-exact | src/match/arm7boot/sdk/libwl_sp/WlIntr.c | SDK MacBugTxMp — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 76 B, Thum... |
| 037fcd7c | `AdjustRingPointer` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 037fcd9c | `CheckKeyTxEnd` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 037fcdd8 | `thunk_CheckKeyTxEndMain` | 2 | thumb | VENEER |  |  |
| 037fcddc | `thunk_CheckKeyTxEndMain` | 8 | arm | VENEER |  |  |
| 037fcde8 | `WlIntrTxBeaconTask` | 46 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntrTask.c with mwccarm ... |
| 037fce24 | `thunk_UpdateGameInfoElement` | 2 | thumb | VENEER |  |  |
| 037fce28 | `thunk_UpdateGameInfoElement` | 8 | arm | VENEER |  |  |
| 037fce34 | `thunk_MLME_IssueBeaconSendIndication` | 2 | thumb | VENEER |  |  |
| 037fce38 | `thunk_MLME_IssueBeaconSendIndication` | 8 | arm | VENEER |  |  |
| 037fce44 | `WlIntrTxEndTask` | 306 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntrTask.c with mwccarm ... |
| 037fcf98 | `WlIntrRxEndTask` | 576 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntrTask.c with mwccarm ... |
| 037fd248 | `thunk_RxBeaconFrame` | 2 | thumb | VENEER |  |  |
| 037fd24c | `thunk_RxBeaconFrame` | 8 | arm | VENEER |  |  |
| 037fd258 | `thunk_RxKeyDataFrame` | 2 | thumb | VENEER |  |  |
| 037fd25c | `thunk_RxKeyDataFrame` | 8 | arm | VENEER |  |  |
| 037fd268 | `thunk_RxMpFrame` | 2 | thumb | VENEER |  |  |
| 037fd26c | `thunk_RxMpFrame` | 8 | arm | VENEER |  |  |
| 037fd278 | `thunk_RxMpAckFrame` | 2 | thumb | VENEER |  |  |
| 037fd27c | `thunk_RxMpAckFrame` | 8 | arm | VENEER |  |  |
| 037fd288 | `WlIntrMpEndTask` | 164 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntrTask.c with mwccarm ... |
| 037fd3c0 | `thunk_TxqBroadCast` | 2 | thumb | VENEER |  |  |
| 037fd3c4 | `thunk_TxqBroadCast` | 8 | arm | VENEER |  |  |
| 037fd3d0 | `thunk_TxqPri` | 2 | thumb | VENEER |  |  |
| 037fd3d4 | `thunk_TxqPri` | 8 | arm | VENEER |  |  |
| 037fd3e0 | `TakeoutRxFrame` | 78 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntrTask.c with mwccarm ... |
| 037fd438 | `thunk_DMA_Read` | 2 | thumb | VENEER |  |  |
| 037fd43c | `thunk_DMA_Read` | 8 | arm | VENEER |  |  |
| 037fd448 | `InitTxCtrl` | 438 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 037fd6d4 | `MIi_CpuClear32` | 2 | thumb | VENEER |  |  |
| 037fd6d8 | `MIi_CpuClear32` | 4 | arm | VENEER |  |  |
| 037fd6e0 | `thunk_MakeBeaconFrame` | 2 | thumb | VENEER |  |  |
| 037fd6e4 | `thunk_MakeBeaconFrame` | 8 | arm | VENEER |  |  |
| 037fd6f0 | `InitRxCtrl` | 136 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 037fd7d0 | `MIi_CpuClear32` | 2 | thumb | VENEER |  |  |
| 037fd7d4 | `MIi_CpuClear32` | 4 | arm | VENEER |  |  |
| 037fd7dc | `OS_IrqHandler` | 76 | arm | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_irqHandler.c | SDK OS_IrqHandler — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 84 B, T... |
| 037fd830 | `OS_IrqHandler_ThreadSwitch` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_irqHandler.c with mwcca... |
| 037fd94c | `OSi_IrqVBlank` | 40 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_irqTable.c | SDK OSi_IrqVBlank — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 52 B, T... |
| 037fd980 | `OSi_IrqTimer3` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_irqTable.c with mwccarm... |
| 037fd98c | `OSi_IrqTimer2` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_irqTable.c with mwccarm... |
| 037fd998 | `OSi_IrqTimer1` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_irqTable.c with mwccarm... |
| 037fd9a4 | `OSi_IrqTimer0` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_irqTable.c with mwccarm... |
| 037fd9b0 | `OSi_IrqDma3` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_irqTable.c with mwccarm... |
| 037fd9bc | `OSi_IrqDma2` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_irqTable.c with mwccarm... |
| 037fd9c8 | `OSi_IrqDma1` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_irqTable.c with mwccarm... |
| 037fd9d4 | `OSi_IrqDma0` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_irqTable.c with mwccarm... |
| 037fd9e0 | `OSi_IrqCallback` | 70 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_irqTable.c | SDK OSi_IrqCallback — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 92 B,... |
| 037fda40 | `OS_ResetRequestIrqMask` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_interrupt.c | SDK OS_ResetRequestIrqMask — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked)... |
| 037fda64 | `OS_DisableIrqMask` | 36 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_interrupt.c | SDK OS_DisableIrqMask — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 44 ... |
| 037fda90 | `OS_EnableIrqMask` | 36 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_interrupt.c | SDK OS_EnableIrqMask — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 44 B... |
| 037fdabc | `OS_SetIrqMask` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_interrupt.c | SDK OS_SetIrqMask — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 36 B, T... |
| 037fdae0 | `OSi_EnterTimerCallback` | 40 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_interrupt.c | SDK OSi_EnterTimerCallback — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSD... |
| 037fdb14 | `OS_SetIrqFunction` | 106 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_interrupt.c | SDK OS_SetIrqFunction — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 120... |
| 037fdb8c | `OS_InitIrqTable` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_interrupt.c with mwcc... |
| 037fdba0 | `OS_LockCard` | 4 | thumb | VENEER |  |  |
| 037fdba8 | `OS_GetLockID` | 144 | arm | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_spinLock.c | SDK OS_GetLockID — libos_sp (NitroSDK-3_2, NitroSDK-1_0-040416) — byte-identical (relocati... |
| 037fdc40 | `OSi_WaitByLoop` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos sp/os spinLock.c (NitroSDK ... |
| 037fdc50 | `OSi_AllocateCardBus` | 1 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_spinLock.c with mwcca... |
| 037fdc54 | `OSi_FreeCardBus` | 1 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_spinLock.c with mwcca... |
| 037fdc58 | `OS_LockCard` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_spinLock.c with mwcca... |
| 037fdc6c | `OS_UnlockCard` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_spinLock.c with mwcca... |
| 037fdc80 | `OSi_DoTryLockByWord` | 82 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_spinLock.c | SDK OSi_DoTryLockByWord — libos_sp (NitroSDK-3_2, NitroSDK-1_0-040416) — byte-identical (r... |
| 037fdcd4 | `OS_DisableInterrupts_IrqAndFiq` | 2 | thumb | VENEER |  |  |
| 037fdcd8 | `OS_DisableInterrupts_IrqAndFiq` | 4 | arm | VENEER |  |  |
| 037fdce0 | `thunk_OS_DisableInterrupts` | 2 | thumb | VENEER |  |  |
| 037fdce4 | `OS_DisableInterrupts` | 4 | arm | VENEER |  |  |
| 037fdcec | `MI_SwapWord` | 2 | thumb | VENEER |  |  |
| 037fdcf0 | `MI_SwapWord` | 4 | arm | VENEER |  |  |
| 037fdcf8 | `OS_RestoreInterrupts_IrqAndFiq` | 2 | thumb | VENEER |  |  |
| 037fdcfc | `OS_RestoreInterrupts_IrqAndFiq` | 4 | arm | VENEER |  |  |
| 037fdd04 | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  |  |
| 037fdd08 | `OS_RestoreInterrupts` | 4 | arm | VENEER |  |  |
| 037fdd10 | `OS_UnlockByWord` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_spinLock.c with mwcca... |
| 037fdd30 | `OSi_DoUnlockByWord` | 84 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_spinLock.c | SDK OSi_DoUnlockByWord — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 84... |
| 037fdd84 | `OS_LockByWord` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_spinLock.c with mwcca... |
| 037fdd94 | `OSi_DoLockByWord` | 42 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_spinLock.c with mwcca... |
| 037fddc0 | `OS_InitLock` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_spinLock.c with mwcca... |
| 037fde10 | `OS_SetSwitchThreadCallback` | 30 | thumb | MATCH | src/match/arm7boot/sdk/libos_sp/os_thread.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_thread.c with mwccarm... |
| 037fde34 | `OS_RescheduleThread` | 100 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_thread.c with mwccarm... |
| 037fdea4 | `OS_GetProcMode` | 2 | thumb | VENEER |  |  |
| 037fdea8 | `OS_GetProcMode` | 4 | arm | VENEER |  |  |
| 037fdeb0 | `OS_SaveContext` | 2 | thumb | VENEER |  |  |
| 037fdeb4 | `OS_SaveContext` | 4 | arm | VENEER |  |  |
| 037fdebc | `OS_LoadContext` | 2 | thumb | VENEER |  |  |
| 037fdec0 | `OS_LoadContext` | 4 | arm | VENEER |  |  |
| 037fdec8 | `OS_SelectThread` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_thread.c with mwccarm... |
| 037fdee0 | `OS_WakeupThreadDirect` | 34 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_thread.c | SDK OS_WakeupThreadDirect — libos, libos_sp (NitroSDK-3_2, NitroSDK-1_0-040416) — byte-ide... |
| 037fdf04 | `OS_WakeupThread` | 66 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_thread.c with mwccarm... |
| 037fdf4c | `OS_SleepThread` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_thread.c with mwccarm... |
| 037fdf8c | `OS_ExitThread` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_thread.c with mwccarm 1... |
| 037fdfcc | `OS_CreateThread` | 136 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_thread.c with mwccarm... |
| 037fe064 | `OS_InitContext` | 2 | thumb | VENEER |  |  |
| 037fe068 | `OS_InitContext` | 4 | arm | VENEER |  |  |
| 037fe070 | `MIi_CpuClear32` | 2 | thumb | VENEER |  |  |
| 037fe074 | `MIi_CpuClear32` | 4 | arm | VENEER |  |  |
| 037fe07c | `OS_InitThread` | 138 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_thread.c with mwccarm... |
| 037fe13c | `OSi_RemoveThreadFromList` | 38 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_thread.c with mwccarm... |
| 037fe168 | `OSi_InsertThreadToList` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_thread.c with mwccarm... |
| 037fe1a4 | `OSi_SearchFreeEntry` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_thread.c with mwccarm... |
| 037fe1c4 | `OS_InitContext` | 100 | arm | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_context.c | SDK OS_InitContext — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-06... |
| 037fe228 | `OS_SaveContext` | 52 | arm | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_context.c | SDK OS_SaveContext — libos, libos_sp (NitroSDK-3_2, NitroSDK-1_0-040416) — byte-identical ... |
| 037fe25c | `OS_LoadContext` | 44 | arm | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_context.c | SDK OS_LoadContext — libos, libos_sp (NitroSDK-3_2, NitroSDK-1_0-040416) — byte-identical ... |
| 037fe288 | `OS_ReceiveMessage` | 106 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_message.c with mwccarm ... |
| 037fe2f4 | `_s32_div_f` | 2 | thumb | VENEER |  |  |
| 037fe2f8 | `_s32_div_f` | 4 | arm | VENEER |  |  |
| 037fe300 | `OS_SendMessage` | 92 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_message.c with mwccarm ... |
| 037fe35c | `OS_InitMessageQueue` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_message.c with mwccarm ... |
| 037fe36c | `OSi_DequeueHead` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_mutex.c with mwccarm 1.... |
| 037fe384 | `OSi_DequeueItem` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_mutex.c with mwccarm 1.... |
| 037fe3a0 | `OSi_EnqueueTail` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_mutex.c with mwccarm 1.... |
| 037fe3b8 | `OSi_UnlockAllMutex` | 38 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_mutex.c with mwccarm 1.... |
| 037fe3e0 | `OS_UnlockMutex` | 64 | thumb | MATCH | src/match/arm7boot/sdk/libos_sp/os_mutex.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_mutex.c with mwccarm 1.... |
| 037fe424 | `OS_LockMutex` | 80 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_mutex.c with mwccarm 1.... |
| 037fe478 | `OS_InitMutex` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_mutex.c with mwccarm 1.... |
| 037fe484 | `OS_Init` | 42 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos sp/os init.c (NitroSDK 3.0,... |
| 037fe4b0 | `OS_SetArenaLo` | 8 | thumb | MATCH |  | Renamed 2026-09-23: the Lo/Hi names of the four arena accessors were swapped (NitroSDK 2.0... |
| 037fe4bc | `OS_SetArenaHi` | 8 | thumb | MATCH |  | Renamed 2026-09-23: the Lo/Hi names of the four arena accessors were swapped (NitroSDK 2.0... |
| 037fe4c8 | `OS_GetInitArenaLo` | 46 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_arena.c | SDK OS_GetInitArenaLo — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 60 ... |
| 037fe504 | `OS_GetInitArenaHi` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_arena.c (NitroSDK 2.0... |
| 037fe550 | `OS_GetArenaLo` | 8 | thumb | MATCH |  | Renamed 2026-09-23: the Lo/Hi names of the four arena accessors were swapped (NitroSDK 2.0... |
| 037fe55c | `OS_GetArenaHi` | 8 | thumb | MATCH |  | Renamed 2026-09-23: the Lo/Hi names of the four arena accessors were swapped (NitroSDK 2.0... |
| 037fe568 | `OS_InitArena` | 38 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_arena.c (NitroSDK 2.0... |
| 037fe594 | `OS_InitArenaHiAndLo` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_arena.c (NitroSDK 2.0... |
| 037fe5b8 | `OS_CreateHeap` | 110 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alloc.c | SDK OS_CreateHeap — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 116 B, ... |
| 037fe62c | `OS_InitAlloc` | 120 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alloc.c | SDK OS_InitAlloc — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 124 B, T... |
| 037fe6a8 | `OS_SetCurrentHeap` | 36 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alloc.c | SDK OS_SetCurrentHeap — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0... |
| 037fe6d0 | `OS_FreeToHeap` | 72 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alloc.c | SDK OS_FreeToHeap — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-060... |
| 037fe71c | `OS_AllocFromHeap` | 168 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alloc.c | SDK OS_AllocFromHeap — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 172 ... |
| 037fe7c8 | `DLInsert` | 96 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alloc.c | SDK DLInsert — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 96 B, Thumb.... |
| 037fe828 | `DLExtract` | 26 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alloc.c | SDK DLExtract — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-060125,... |
| 037fe844 | `DLAddFront` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_alloc.c with mwccarm 1.... |
| 037fe854 | `OSi_SetTimerReserved` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_timer.c with mwccarm 1.... |
| 037fe868 | `OS_GetTick` | 104 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_tick.c | SDK OS_GetTick — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-060125... |
| 037fe8e4 | `OSi_CountUpTick` | 58 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_tick.c | SDK OSi_CountUpTick — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-0... |
| 037fe934 | `OS_IsTickAvailable` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos sp/os tick.c (NitroSDK 3.0,... |
| 037fe940 | `OS_InitTick` | 68 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_tick.c | SDK OS_InitTick — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-06012... |
| 037fe9ac | `boot_CallIndirectVector` | 8 | arm | VENEER |  | Linker veneer (ldr ip, [pc] ; bx ip) to OSi_ArrangeTimer; former hand name boot_CallIndire... |
| 037fe9b8 | `OSi_ArrangeTimer` | 150 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alarm.c | SDK OSi_ArrangeTimer — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 164 ... |
| 037fea5c | `OS_CancelAlarm` | 86 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alarm.c | SDK OS_CancelAlarm — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 92 B, ... |
| 037feab8 | `OS_SetPeriodicAlarm` | 80 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alarm.c | SDK OS_SetPeriodicAlarm — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3... |
| 037feb08 | `OS_SetAlarm` | 78 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alarm.c | SDK OS_SetAlarm — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-06012... |
| 037feb58 | `OSi_InsertAlarm` | 192 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alarm.c | SDK OSi_InsertAlarm — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 196 B... |
| 037fec1c | `_ll_udiv` | 2 | thumb | VENEER |  |  |
| 037fec20 | `_ll_udiv` | 4 | arm | VENEER |  |  |
| 037fec28 | `_ll_mul` | 2 | thumb | VENEER |  |  |
| 037fec2c | `_ll_mul` | 4 | arm | VENEER |  |  |
| 037fec34 | `OS_CreateAlarm` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_alarm.c with mwccarm 1.... |
| 037fec3c | `OS_IsAlarmAvailable` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_alarm.c with mwccarm 1.... |
| 037fec48 | `OS_InitAlarm` | 40 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alarm.c | SDK OS_InitAlarm — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-0601... |
| 037fec78 | `OSi_SetTimer` | 88 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_alarm.c | SDK OSi_SetTimer — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-0601... |
| 037fece4 | `OSi_GetVFrame` | 42 | thumb | MATCH | src/match/arm7boot/sdk/libos_sp/os_valarm.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos/os_valarm.c with mwccarm 1.2/... |
| 037fed18 | `OSi_CompareVCount` | 50 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_valarm.c | SDK OSi_CompareVCount — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0... |
| 037fed50 | `OSi_VAlarmHandler` | 224 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_valarm.c | SDK OSi_VAlarmHandler — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 248... |
| 037fee48 | `OS_CancelVAlarms` | 78 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_valarm.c | SDK OS_CancelVAlarms — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 84 B... |
| 037fee9c | `OS_CancelVAlarm` | 52 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_valarm.c | SDK OS_CancelVAlarm — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 52 B,... |
| 037feed0 | `OS_SetVAlarmTag` | 30 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_valarm.c | SDK OS_SetVAlarmTag — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-0... |
| 037feef0 | `OSi_SetNextVAlarm` | 64 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_valarm.c | SDK OSi_SetNextVAlarm — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 76 ... |
| 037fef3c | `OS_SetPeriodicVAlarm` | 90 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_valarm.c | SDK OS_SetPeriodicVAlarm — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-... |
| 037fef9c | `OS_SetVAlarm` | 90 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_valarm.c | SDK OS_SetVAlarm — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-0601... |
| 037feffc | `OS_CreateVAlarm` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_valarm.c with mwccarm... |
| 037ff008 | `OSi_DetachVAlarm` | 34 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_valarm.c | SDK OSi_DetachVAlarm — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-... |
| 037ff030 | `OSi_AppendVAlarm` | 36 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_valarm.c | SDK OSi_AppendVAlarm — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 40 B... |
| 037ff058 | `OSi_InsertVAlarm` | 72 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_valarm.c | SDK OSi_InsertVAlarm — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 76 B... |
| 037ff0a4 | `OS_IsVAlarmAvailable` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_valarm.c with mwccarm 1... |
| 037ff0b0 | `OS_InitVAlarm` | 46 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_valarm.c | SDK OS_InitVAlarm — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-3_0-060... |
| 037ff0f0 | `OS_EnableInterrupts` | 20 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_system.c with mwccarm... |
| 037ff104 | `OS_DisableInterrupts` | 20 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_system.c with mwccarm 1... |
| 037ff118 | `OS_RestoreInterrupts` | 24 | arm | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_system.c | SDK OS_RestoreInterrupts — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp (NitroSDK-... |
| 037ff130 | `OS_DisableInterrupts_IrqAndFiq` | 20 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_system.c with mwccarm... |
| 037ff144 | `OS_RestoreInterrupts_IrqAndFiq` | 24 | arm | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_system.c | SDK OS_RestoreInterrupts_IrqAndFiq — libos, libos_TS0, libos_TS100, libos_TS200, libos_sp ... |
| 037ff15c | `OS_GetProcMode` | 12 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libos_sp/os_system.c with mwccarm... |
| 037ff168 | `OS_WaitInterrupt` | 86 | thumb | SDK-exact | src/match/arm7boot/sdk/libos_sp/os_system.c | SDK OS_WaitInterrupt — libos_sp (NitroSDK-3_2) — byte-identical (relocations masked), 96 B... |
| 037ff1c8 | `OS_SpinWait` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_system.c with mwccarm 1... |
| 037ff1d4 | `OS_Terminate` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libos_sp/os_terminate_sp.c with mwc... |
| 037ff1e4 | `MI_StopDma` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmi_sp/mi_dma.c with mwccarm 1.2/... |
| 037ff224 | `MI_WaitDma` | 24 | thumb | SDK-exact | src/match/arm7boot/sdk/libmi_sp/mi_dma.c | SDK MI_WaitDma — libmi, libmi_sp (NitroSDK-1_0-040416) — byte-identical (relocations maske... |
| 037ff244 | `MI_DmaCopy16` | 90 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmi_sp/mi_dma.c with mwccarm 1.2/... |
| 037ff2a8 | `MI_DmaFill16` | 98 | thumb | SDK-exact | src/match/arm7boot/sdk/libmi_sp/mi_dma.c | SDK MI_DmaFill16 — libmi_sp (NitroSDK-3_2) — byte-identical (relocations masked), 116 B, T... |
| 037ff31c | `MIi_CpuClear16` | 24 | arm | SDK-exact | src/match/arm7boot/sdk/libmi_sp/mi_memory.c | SDK MIi_CpuClear16 — libmi, libmi_sp (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-0404... |
| 037ff334 | `MIi_CpuCopy16` | 4 | thumb | SDK-exact | src/match/arm7boot/sdk/libmi_sp/mi_memory.c | SDK MIi_CpuCopy16 — libmi, libmi_sp (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-04041... |
| 037ff350 | `MIi_CpuClear32` | 20 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libmi_sp/mi_memory.c with mwccarm... |
| 037ff364 | `MIi_CpuCopy32` | 24 | arm | SDK-exact | src/match/arm7boot/sdk/libmi_sp/mi_memory.c | SDK MIi_CpuCopy32 — libmi, libmi_sp (NitroSDK-3_0-060125, NitroSDK-3_2, NitroSDK-1_0-04041... |
| 037ff37c | `MIi_CpuClearFast` | 8 | thumb | SDK-exact | src/match/arm7boot/sdk/libmi_sp/mi_memory.c | SDK MIi_CpuClearFast — libmi, libmi_sp (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-identica... |
| 037ff3c8 | `MI_CpuFill8` | 24 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmi_sp/mi_memory.c with mwccarm 1... |
| 037ff3e0 | `MI_CpuCopy8` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmi_sp/mi_memory.c with mwccarm 1... |
| 037ff3fc | `MI_SwapWord` | 8 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmi_sp/mi_swap.c with mwccarm 1.2... |
| 037ff404 | `SND_SetOutputSelector` | 46 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_global.c | SDK SND_SetOutputSelector — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked)... |
| 037ff438 | `SND_SetMasterVolume` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_global.c with mwcca... |
| 037ff444 | `SND_EndSleep` | 40 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_global.c | SDK SND_EndSleep — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 52 B, T... |
| 037ff478 | `SND_BeginSleep` | 42 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_global.c | SDK SND_BeginSleep — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 52 B,... |
| 037ff4ac | `SND_Disable` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_global.c with mwccarm... |
| 037ff4bc | `SND_Enable` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_global.c with mwccarm... |
| 037ff4cc | `CalcSurroundDecay` | 60 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_channel.c | SDK CalcSurroundDecay — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 68... |
| 037ff510 | `SNDi_SetSurroundDecay` | 54 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_channel.c | SDK SNDi_SetSurroundDecay — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked)... |
| 037ff55c | `SND_IsChannelActive` | 22 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_channel.c | SDK SND_IsChannelActive — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), ... |
| 037ff578 | `SND_SetChannelPan` | 46 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_channel.c with mwccar... |
| 037ff5bc | `SND_SetChannelTimer` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_channel.c with mwccar... |
| 037ff5d0 | `SND_SetChannelVolume` | 66 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_channel.c | SDK SND_SetChannelVolume — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked),... |
| 037ff628 | `SND_StopChannel` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_channel.c | SDK SND_StopChannel — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 40 B... |
| 037ff650 | `SND_SetupChannelNoise` | 74 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_channel.c with mwcc... |
| 037ff6b8 | `SND_SetupChannelPsg` | 80 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_channel.c with mwcc... |
| 037ff724 | `SND_SetupChannelPcm` | 106 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_channel.c with mwcc... |
| 037ff7b4 | `SND_CalcRandom` | 22 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_util.c | SDK SND_CalcRandom — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 36 B,... |
| 037ff7d8 | `SND_SinIdx` | 60 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_util.c | SDK SND_SinIdx/SNDi_SndSinIdx — libsnd_sp (NitroSDK-3_2, NitroSDK-1_0-040416) — byte-ident... |
| 037ff818 | `SND_CalcChannelVolume` | 80 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_util.c | SDK SND_CalcChannelVolume — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked)... |
| 037ff870 | `SND_CalcTimer` | 170 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_util.c | SDK SND_CalcTimer — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 184 B,... |
| 037ff928 | `_ll_ushr` | 2 | thumb | VENEER |  |  |
| 037ff92c | `_ll_ushr` | 4 | arm | VENEER |  |  |
| 037ff934 | `_ll_shl` | 2 | thumb | VENEER |  |  |
| 037ff938 | `_ll_shl` | 4 | arm | VENEER |  |  |
| 037ff940 | `SndThread` | 94 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_main.c | SDK SndThread — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 94 B, Thum... |
| 037ff9a0 | `SndAlarmCallback` | 34 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_main.c | SDK SndAlarmCallback — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 48 ... |
| 037ff9d0 | `SND_SendWakeupMessage` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd sp/snd main.c (NitroSDK 3.... |
| 037ff9e4 | `SND_WaitForIntervalTimer` | 22 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_main.c | SDK SND_WaitForIntervalTimer — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations mask... |
| 037ffa00 | `SND_StartIntervalTimer` | 46 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_main.c | SDK SND_StartIntervalTimer — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked... |
| 037ffa40 | `SND_InitIntervalTimer` | 26 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_main.c | SDK SND_InitIntervalTimer — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked)... |
| 037ffa68 | `SND_CreateThread` | 34 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_main.c | SDK SND_CreateThread — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 52 ... |
| 037ffa9c | `SND_Init` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 1.... |
| 037ffab0 | `SND_IsCaptureActive` | 20 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_capture.c | SDK SND_IsCaptureActive — libsnd_sp (NitroSDK-3_2, NitroSDK-1_0-040416) — byte-identical (... |
| 037ffac8 | `SND_SetupCapture` | 60 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_capture.c | SDK SND_SetupCapture — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 72 ... |
| 037ffb10 | `LfoMain` | 114 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c | SDK LfoMain — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 114 B, Thumb... |
| 037ffb84 | `_ll_mul` | 2 | thumb | VENEER |  |  |
| 037ffb88 | `_ll_mul` | 4 | arm | VENEER |  |  |
| 037ffb90 | `SweepMain` | 66 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_exchannel.c with mwcc... |
| 037ffbd4 | `_ll_sdiv` | 2 | thumb | VENEER |  |  |
| 037ffbd8 | `_ll_sdiv` | 4 | arm | VENEER |  |  |
| 037ffbe0 | `SND_UpdateExChannelEnvelope` | 110 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_exchannel.c with mwcc... |
| 037ffc5c | `CompareExChannelVolume` | 64 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c | SDK CompareExChannelVolume — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked... |
| 037ffca0 | `CalcRelease` | 56 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c | SDK CalcRelease — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 68 B, Th... |
| 037ffce4 | `StartExChannel` | 48 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_exchannel.c with mwcc... |
| 037ffd18 | `InitAllocExChannel` | 78 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_exchannel.c with mwcc... |
| 037ffd68 | `SND_GetLfoValue` | 50 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c | SDK SND_GetLfoValue — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 50 B... |
| 037ffd9c | `SND_UpdateLfo` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_exchannel.c with mwcc... |
| 037ffde0 | `SND_StartLfo` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c with mw... |
| 037ffde8 | `SND_InitLfoParam` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c with mw... |
| 037ffdfc | `SND_InvalidateWave` | 74 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_exchannel.c with mwcc... |
| 037ffe4c | `SND_UnlockChannel` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c | SDK SND_UnlockChannel — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 36... |
| 037ffe70 | `SND_LockChannel` | 158 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_exchannel.c with mwcc... |
| 037fff1c | `SND_StopUnlockedChannel` | 122 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_exchannel.c with mwcc... |
| 037fffa0 | `SND_FreeExChannel` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c with mw... |
| 037fffac | `SND_AllocExChannel` | 178 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_exchannel.c with mwcc... |
| 03800070 | `SND_IsExChannelActive` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c with mw... |
| 03800078 | `SND_ReleaseExChannel` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c with mw... |
| 03800080 | `SND_SetExChannelRelease` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c with mw... |
| 03800094 | `SND_SetExChannelSustain` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c with mw... |
| 03800098 | `SND_SetExChannelDecay` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c with mw... |
| 038000ac | `SND_SetExChannelAttack` | 24 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c | SDK SND_SetExChannelAttack — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked... |
| 038000c8 | `SND_StartExChannelNoise` | 42 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c | SDK SND_StartExChannelNoise — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations maske... |
| 038000f8 | `SND_StartExChannelPsg` | 46 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c | SDK SND_StartExChannelPsg — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked)... |
| 0380012c | `SND_StartExChannelPcm` | 40 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_exchannel.c | SDK SND_StartExChannelPcm — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked)... |
| 03800154 | `SND_ExChannelMain` | 480 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_exchannel.c with mwcc... |
| 03800344 | `SND_UpdateExChannel` | 312 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_exchannel.c with mwcc... |
| 03800484 | `SND_ExChannelInit` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_exchannel.c with mwcc... |
| 038004c4 | `AllocTrack` | 48 | thumb | MATCH | src/match/arm7boot/sdk/libsnd_sp/snd_seq.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 038004f8 | `GetVariablePtr` | 44 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 0380052c | `PlayerSeqMain` | 76 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03800578 | `TrackSeqMain` | 1496 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03800ba4 | `NoteOnCommandProc` | 336 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03800d10 | `UpdatePlayerChannel` | 40 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03800d38 | `UpdateTrackChannel` | 124 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03800db8 | `ChannelCallback` | 80 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03800e08 | `FinishPlayer` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 03800e2c | `ClosePlayerTrack` | 50 | thumb | MATCH | src/match/arm7boot/sdk/libsnd_sp/snd_seq.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 03800e64 | `CloseTrack` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03800e70 | `GetPlayerTrack` | 28 | thumb | MATCH | src/match/arm7boot/sdk/libsnd_sp/snd_seq.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 03800e90 | `PlayerTempoMain` | 100 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03800ef8 | `ReleaseTrackChannelAll` | 80 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03800f48 | `InitPlayer` | 92 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03800fac | `StartTrack` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 03800fb8 | `InitTrack` | 142 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 0380104c | `ReadArg` | 110 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 038010c4 | `ReadVar` | 52 | thumb | MATCH | src/match/arm7boot/sdk/libsnd_sp/snd_seq.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 038010f8 | `Read24` | 72 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03801140 | `Read16` | 54 | thumb | MATCH | object:libsnd_sp.thumb.a | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03801178 | `ReadByte` | 24 | thumb | MATCH | object:libsnd_sp.thumb.a | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 03801190 | `GetByteCache` | 40 | thumb | MATCH | src/match/arm7boot/sdk/libsnd_sp/snd_seq.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 038011c0 | `InitCache` | 32 | thumb | MATCH | src/match/arm7boot/sdk/libsnd_sp/snd_seq.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 038011e4 | `SNDi_SetTrackParam` | 88 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03801240 | `SNDi_SetPlayerParam` | 44 | thumb | MATCH | src/match/arm7boot/sdk/libsnd_sp/snd_seq.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 03801270 | `SND_InvalidateBank` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 038012ac | `SND_InvalidateSeq` | 82 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03801304 | `SND_SetTrackAllocatableChannel` | 76 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 03801354 | `SND_SetTrackMute` | 98 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 038013bc | `SND_PauseSeq` | 52 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_seq.c with mwccarm 2.... |
| 038013f4 | `SND_StopSeq` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 03801430 | `SND_StartSeq` | 194 | thumb | SDK-exact |  | SDK SND_StartSeq — byte-identical (BL masked, code part) to the copy linked in NITRO SDK v... |
| 03801500 | `SND_SeqMain` | 84 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 0380155c | `SND_SeqInit` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_seq.c with mwccarm ... |
| 0380159c | `SND_GetWaveData` | 34 | thumb | SDK-exact |  | SDK SND_GetWaveData — byte-identical (BL masked, code part) to the copy linked in NITRO SD... |
| 038015c0 | `SND_NoteOn` | 168 | thumb | SDK-exact |  | SDK SND_NoteOn — byte-identical (BL masked, code part) to the copy linked in NITRO SDK v2.... |
| 03801674 | `SND_ReadInstData` | 208 | thumb | SDK-exact |  | SDK SND_ReadInstData — byte-identical (BL masked, code part) to the copy in NITRO SDK v2.0... |
| 03801750 | `SND_UpdateSharedWork` | 100 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_work.c | SDK SND_UpdateSharedWork — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked),... |
| 038017b8 | `SND_SetPlayerGlobalVariable` | 14 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_work.c | SDK SND_SetPlayerGlobalVariable — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations m... |
| 038017d0 | `SND_SetPlayerLocalVariable` | 24 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_work.c | SDK SND_SetPlayerLocalVariable — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations ma... |
| 038017ec | `AlarmHandler` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_alarm.c | SDK AlarmHandler — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 28 B, T... |
| 03801808 | `SND_StopAlarm` | 40 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_alarm.c with mwccarm ... |
| 03801834 | `SND_StartAlarm` | 138 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_alarm.c | SDK SND_StartAlarm — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 148 B... |
| 038018c8 | `SND_SetupAlarm` | 62 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_alarm.c | SDK SND_SetupAlarm — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 68 B,... |
| 0380190c | `SND_AlarmInit` | 36 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_alarm.c | SDK SND_AlarmInit — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 48 B, ... |
| 0380193c | `StopTimer` | 132 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_command.c | SDK StopTimer — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 140 B, Thu... |
| 038019c8 | `StartTimer` | 166 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_command.c with mwccar... |
| 03801a80 | `SetChannelPan` | 50 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_command.c | SDK SetChannelPan/SetChannelTimer — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations... |
| 03801ab4 | `SetChannelVolume` | 54 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_command.c | SDK SetChannelVolume — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 54 ... |
| 03801aec | `SetChannelTimer` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_command.c with mwcc... |
| 03801b20 | `InitPXI` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libsnd_sp/snd_command.c with mwcc... |
| 03801b30 | `PxiFifoCallback` | 52 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_command.c | SDK PxiFifoCallback — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 60 B... |
| 03801b6c | `SND_CommandProc` | 592 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libsnd_sp/snd_command.c with mwccar... |
| 03801e18 | `MIi_CpuCopy32` | 2 | thumb | VENEER |  |  |
| 03801e1c | `MIi_CpuCopy32` | 4 | arm | VENEER |  |  |
| 03801e24 | `SND_CommandInit` | 30 | thumb | SDK-exact | src/match/arm7boot/sdk/libsnd_sp/snd_command.c | SDK SND_CommandInit — libsnd_sp (NitroSDK-3_2) — byte-identical (relocations masked), 44 B... |
| 03801e50 | `PXI_InitFifo` | 4 | thumb | VENEER |  |  |
| 03801e58 | `PXIi_HandlerRecvFifoNotEmpty` | 188 | thumb | SDK-exact | src/match/arm7boot/sdk/libpxi_sp/pxi_fifo.c | SDK PXIi_HandlerRecvFifoNotEmpty — libpxi_sp (NitroSDK-3_2) — byte-identical (relocations ... |
| 03801f30 | `PXI_SendWordByFifo` | 116 | thumb | SDK-exact | src/arm7/rt/pxi.c, src/match/arm7boot/sdk/libpxi_sp/pxi_fifo.c | SDK PXI_SendWordByFifo — libpxi_sp (NitroSDK-3_2) — byte-identical (relocations masked), 1... |
| 03801fb8 | `PXI_SetFifoRecvCallback` | 68 | thumb | SDK-exact | src/match/arm7boot/sdk/libpxi_sp/pxi_fifo.c | SDK PXI_SetFifoRecvCallback — libpxi_sp (NitroSDK-3_2) — byte-identical (relocations maske... |
| 03802008 | `PXI_InitFifo` | 114 | thumb | MATCH | src/arm7/rt/pxi.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libpxi_sp/pxi_fifo.c with mwccarm 1... |
| 038020a4 | `PADi_XYButton_Callback` | 44 | thumb | SDK-exact | src/arm7/rt/pad.c, src/match/arm7boot/sdk/libpad_sp/pad_xyButton.c | SDK PADi_XYButton_Callback — libpad_sp (NitroSDK-3_2) — byte-identical (relocations masked... |
| 038020dc | `PAD_InitXYButton` | 88 | thumb | SDK-exact | src/arm7/rt/pad.c, src/match/arm7boot/sdk/libpad_sp/pad_xyButton.c | SDK PAD_InitXYButton — libpad_sp (NitroSDK-3_2) — byte-identical (relocations masked), 104... |
| 03802144 | `EXIi_SelectRcnt` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc_sp/gpio.c with mwccarm 1.2/b... |
| 03802158 | `EXIi_SetBitRcnt0L` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc_sp/gpio.c with mwccarm 1.2/b... |
| 0380216c | `RtcInitialize` | 78 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc_sp/control.c (NitroSDK 3.2 a... |
| 038021bc | `RtcPollingAlarm` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc_sp/control.c (NitroSDK 3.2 a... |
| 038021cc | `RtcPollingThread` | 146 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc_sp/control.c (NitroSDK 3.2 a... |
| 03802268 | `RtcThread` | 442 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc_sp/control.c (NitroSDK 3.2 a... |
| 0380245c | `RtcReturnResult` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc_sp/control.c (NitroSDK 3.2 a... |
| 03802484 | `RtcPxiCallback` | 124 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc_sp/control.c (NitroSDK 3.2 a... |
| 03802538 | `RTC_Init` | 156 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/librtc_sp/control.c (NitroSDK 3.2 a... |
| 03802610 | `RtcGpioTransfer` | 62 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RtcGpioTransfer — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 62 B... |
| 03802650 | `RTCi_GpioStart` | 2 | thumb | VENEER |  |  |
| 03802654 | `RTCi_GpioStart` | 4 | arm | VENEER |  |  |
| 0380265c | `RTCi_GpioSendCommand` | 2 | thumb | VENEER |  |  |
| 03802660 | `RTCi_GpioSendCommand` | 4 | arm | VENEER |  |  |
| 03802668 | `RTCi_GpioReceiveData` | 2 | thumb | VENEER |  |  |
| 0380266c | `RTCi_GpioReceiveData` | 4 | arm | VENEER |  |  |
| 03802674 | `RTCi_GpioSendData` | 2 | thumb | VENEER |  |  |
| 03802678 | `RTCi_GpioSendData` | 4 | arm | VENEER |  |  |
| 03802680 | `RTCi_GpioEnd` | 2 | thumb | VENEER |  |  |
| 03802684 | `RTCi_GpioEnd` | 4 | arm | VENEER |  |  |
| 0380268c | `RtcChangeAlarmFormat12to24` | 102 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RtcChangeAlarmFormat12to24 — librtc_sp (NitroSDK-3_2) — byte-identical (relocations ma... |
| 03802748 | `RtcChangeAlarmFormat24to12` | 114 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RtcChangeAlarmFormat24to12 — librtc_sp (NitroSDK-3_2) — byte-identical (relocations ma... |
| 03802810 | `RTC_WriteFree` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_WriteFree — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32 B, ... |
| 03802830 | `RTC_ReadFree` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_ReadFree — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32 B, T... |
| 03802850 | `RTC_WriteAdjust` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_WriteAdjust — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32 B... |
| 03802870 | `RTC_ReadAdjust` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_ReadAdjust — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32 B,... |
| 03802890 | `RTC_WriteStatus2` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_WriteStatus2 — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32 ... |
| 038028b0 | `RTC_ReadStatus2` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_ReadStatus2 — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32 B... |
| 038028d0 | `RTC_WriteStatus1` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_WriteStatus1 — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32 ... |
| 038028f0 | `RTC_ReadStatus1` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_ReadStatus1 — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32 B... |
| 03802910 | `RTC_WriteAlarm2` | 50 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_WriteAlarm2 — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 50 B... |
| 03802944 | `RTC_ReadAlarm2` | 50 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_ReadAlarm2 — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 50 B,... |
| 03802978 | `RTC_WriteAlarm1` | 50 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_WriteAlarm1 — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 50 B... |
| 038029ac | `RTC_ReadAlarm1` | 50 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_ReadAlarm1 — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 50 B,... |
| 038029e0 | `RTC_WriteDateTime` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_WriteDateTime — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32... |
| 03802a00 | `RTC_ReadDateTime` | 28 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_ReadDateTime — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32 ... |
| 03802a20 | `RTC_SetHourFormat` | 168 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_SetHourFormat — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 16... |
| 03802ac8 | `RTC_Reset` | 38 | thumb | SDK-exact | src/match/arm7boot/sdk/librtc_sp/instruction.c | SDK RTC_Reset — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 44 B, Thum... |
| 03802af4 | `RTCi_GpioStart` | 64 | arm | SDK-exact | src/match/arm7boot/sdk/librtc_sp/gpio.c | SDK RTCi_GpioStart — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 64 B,... |
| 03802b34 | `RTCi_GpioEnd` | 52 | arm | SDK-exact | src/match/arm7boot/sdk/librtc_sp/gpio.c | SDK RTCi_GpioEnd — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 52 B, T... |
| 03802b68 | `RTCi_GpioSendCommand` | 112 | arm | SDK-exact | src/match/arm7boot/sdk/librtc_sp/gpio.c | SDK RTCi_GpioSendCommand — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked),... |
| 03802bd8 | `RTCi_GpioSendData` | 144 | arm | SDK-exact | src/match/arm7boot/sdk/librtc_sp/gpio.c | SDK RTCi_GpioSendData — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked), 14... |
| 03802c68 | `RTCi_GpioReceiveData` | 184 | arm | SDK-exact | src/match/arm7boot/sdk/librtc_sp/gpio.c | SDK RTCi_GpioReceiveData — librtc_sp (NitroSDK-3_2) — byte-identical (relocations masked),... |
| 03802d20 | `SpiPxiCallback` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi_sp/spi_sp.c with mwccarm 1.2... |
| 03802d54 | `SpiCommonThread` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi_sp/spi_sp.c with mwccarm 1.2... |
| 03802d90 | `SPIi_SetEntry` | 144 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi_sp/spi_sp.c with mwccarm 1.2... |
| 03802e38 | `SPIi_ReleaseException` | 32 | thumb | SDK-exact | src/match/arm7boot/sdk/libspi_sp/spi_sp.c | SDK SPIi_ReleaseException — libspi_sp (NitroSDK-3_2) — byte-identical (relocations masked)... |
| 03802e60 | `SPIi_GetException` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi_sp/spi_sp.c with mwccarm 1.2... |
| 03802e70 | `SPIi_CheckException` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi_sp/spi_sp.c with mwccarm 1.2... |
| 03802e84 | `SPIi_ReturnResult` | 102 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libspi_sp/spi_sp.c with mwccarm 1... |
| 03802ef0 | `SPI_Unlock` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi_sp/spi_sp.c with mwccarm 1.2... |
| 03802f38 | `SPI_Lock` | 58 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libspi_sp/spi_sp.c with mwccarm 1.2... |
| 03802f80 | `SPI_Init` | 146 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libspi_sp/spi_sp.c with mwccarm 1... |
| 03803040 | `MI_CpuFill8` | 2 | thumb | VENEER |  |  |
| 03803044 | `MI_CpuFill8` | 4 | arm | VENEER |  |  |
| 0380304c | `SetStability` | 52 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libtp_sp/tp_sp.c (NitroSDK 3.2 adap... |
| 03803084 | `TpVAlarmHandler` | 70 | thumb | SDK-exact | src/match/arm7boot/sdk/libtp_sp/tp_sp.c | SDK TpVAlarmHandler — libtp_sp (NitroSDK-3_2) — byte-identical (relocations masked), 88 B,... |
| 038030dc | `TP_ExecuteProcess` | 322 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libtp_sp/tp_sp.c (NitroSDK 3.2 adap... |
| 0380323c | `_u32_div_f` | 2 | thumb | VENEER |  |  |
| 03803240 | `_u32_div_f` | 4 | arm | VENEER |  |  |
| 03803248 | `TP_AnalyzeCommand` | 280 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libtp_sp/tp_sp.c (NitroSDK 3.2 adap... |
| 03803380 | `TP_Init` | 196 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libtp_sp/tp_sp.c (NitroSDK 3.2 adap... |
| 03803460 | `TP_ExecSampling` | 360 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libtp_sp/tp_sampling.c (NitroSDK 3.... |
| 038035fc | `TPi_DetectPos` | 514 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libtp_sp/tp_sampling.c (NitroSDK 3.... |
| 03803814 | `TPi_DetectTouch` | 282 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libtp_sp/tp_sampling.c (NitroSDK ... |
| 0380394c | `NvramCheckReadyToWrite` | 44 | thumb | SDK-exact | src/arm7/boot/nvram.c, src/match/arm7boot/sdk/libnvram_sp/nvram_sp.c | SDK NvramCheckReadyToWrite — libnvram_sp (NitroSDK-3_2) — byte-identical (relocations mask... |
| 03803978 | `NvramCheckReadyToRead` | 30 | thumb | SDK-exact | src/arm7/boot/nvram.c, src/match/arm7boot/sdk/libnvram_sp/nvram_sp.c | SDK NvramCheckReadyToRead — libnvram_sp (NitroSDK-3_2) — byte-identical (relocations maske... |
| 03803998 | `NVRAM_ExecuteProcess` | 310 | thumb | MATCH | src/arm7/boot/nvram.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libnvram_sp/nvram_sp.c with mwcca... |
| 03803aec | `NVRAM_AnalyzeCommand` | 266 | thumb | MATCH | src/arm7/boot/nvram.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libnvram_sp/nvram_sp.c (2.0 buffer ... |
| 03803c24 | `NVRAM_Init` | 18 | thumb | SDK-exact | src/arm7/boot/nvram.c, src/match/arm7boot/sdk/libnvram_sp/nvram_sp.c | SDK NVRAM_Init — libnvram_sp (NitroSDK-3_2) — byte-identical (relocations masked), 24 B, T... |
| 03803c3c | `NVRAM_SoftwareReset` | 62 | thumb | MATCH | src/arm7/boot/nvram.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libnvram_sp/nvram_instruction.c (... |
| 03803c88 | `NVRAM_ReadSiliconId` | 146 | thumb | MATCH | src/arm7/boot/nvram.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libnvram_sp/nvram_instruction.c (... |
| 03803d2c | `NVRAM_ChipErase` | 62 | thumb | MATCH | src/arm7/boot/nvram.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libnvram_sp/nvram_instruction.c (... |
| 03803d78 | `NVRAM_PageErase` | 184 | thumb | MATCH | src/arm7/boot/nvram.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libnvram_sp/nvram_instruction.c (... |
| 03803e48 | `NVRAM_PageWrite` | 240 | thumb | MATCH | src/arm7/boot/spi.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libnvram_sp/nvram_instruction.c (... |
| 03803f54 | `NVRAM_ReadDataBytes` | 226 | thumb | MATCH | src/arm7/boot/spi.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libnvram_sp/nvram_instruction.c (... |
| 03804050 | `NVRAM_ReadStatusRegister` | 110 | thumb | MATCH | src/arm7/boot/spi.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libnvram_sp/nvram_instruction.c (... |
| 038040d0 | `NVRAM_WriteDisable` | 62 | thumb | MATCH | src/arm7/boot/spi.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libnvram_sp/nvram_instruction.c (... |
| 0380411c | `NVRAM_WriteEnable` | 62 | thumb | MATCH | src/arm7/boot/spi.c | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libnvram_sp/nvram_instruction.c (... |
| 03804168 | `PM_ExecuteProcess` | 222 | thumb | SDK-exact | src/match/arm7boot/sdk/libpm_sp/pm_sp.c | SDK PM_ExecuteProcess — libpm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 252... |
| 03804264 | `PM_AnalyzeCommand` | 288 | thumb | SDK-exact | src/match/arm7boot/sdk/libpm_sp/pm_sp.c | SDK PM_AnalyzeCommand — libpm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 328... |
| 038043ac | `PM_Init` | 26 | thumb | SDK-exact | src/arm7/boot/pm.c, src/match/arm7boot/sdk/libpm_sp/pm_sp.c | SDK PM_Init — libpm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 36 B, Thumb. ... |
| 038043d0 | `PMi_SendPxiCommand` | 26 | thumb | SDK-exact | src/match/arm7boot/sdk/libpm_sp/pm_send.c | SDK PMi_SendPxiCommand — libpm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 44... |
| 038043fc | `PMi_SendPxiData` | 28 | thumb | SDK-exact | src/arm7/boot/pm.c, src/match/arm7boot/sdk/libpm_sp/pm_send.c | SDK PMi_SendPxiData — libpm_sp, libspi, libspi_TS0, libspi_TS100, libspi_TS200 (NitroSDK-3... |
| 03804418 | `PMi_ResetControl` | 28 | thumb | SDK-exact | src/arm7/boot/pm.c, src/match/arm7boot/sdk/libpm_sp/pm_pmic.c | SDK PMi_ResetControl — libpm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 28 B... |
| 03804434 | `PMi_SetControl` | 26 | thumb | SDK-exact | src/arm7/boot/pm.c, src/match/arm7boot/sdk/libpm_sp/pm_pmic.c | SDK PMi_SetControl — libpm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 26 B, ... |
| 03804450 | `PMi_GetRegister` | 128 | thumb | MATCH | src/arm7/boot/pm.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libpm_sp/pm_pmic.c with mwccarm 1.2... |
| 038044d8 | `PMi_SetRegister` | 90 | thumb | MATCH | src/arm7/boot/pm.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libpm_sp/pm_pmic.c with mwccarm 1.2... |
| 0380453c | `PMi_ChangeSpiMode` | 12 | thumb | MATCH | src/arm7/boot/pm.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libpm_sp/pm_pmic.c with mwccarm 1.2... |
| 03804550 | `PMi_SetLED` | 62 | thumb | SDK-exact | src/arm7/boot/pm.c, src/match/arm7boot/sdk/libpm_sp/pm_utility.c | SDK PMi_SetLED — libpm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 68 B, Thum... |
| 03804594 | `PMi_SwitchUtilityProc` | 206 | thumb | MATCH | src/arm7/boot/pm.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libpm_sp/pm_utility.c with mwccarm ... |
| 03804664 | `PMi_DoSleep` | 274 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libpm_sp/pm_sleep.c with mwccarm 1.... |
| 038047b0 | `PM_GetLEDPattern` | 6 | thumb | MATCH | src/arm7/boot/pm.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libpm_sp/pm_selfBlink.c with mwccar... |
| 038047bc | `PM_SetLEDPattern` | 16 | thumb | SDK-exact | src/arm7/boot/pm.c, src/match/arm7boot/sdk/libpm_sp/pm_selfBlink.c | SDK PM_SetLEDPattern — libpm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 24 B... |
| 038047d4 | `PM_SelfBlinkProc` | 158 | thumb | SDK-exact | src/arm7/boot/pm.c, src/match/arm7boot/sdk/libpm_sp/pm_selfBlink.c | SDK PM_SelfBlinkProc — libpm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 180 ... |
| 03804888 | `CTRDGi_InitCommon` | 32 | thumb | SDK-exact | src/match/arm7boot/sdk/libctrdg_sp/ctrdg.c | SDK CTRDGi_InitCommon — libctrdg, libctrdg_sp (NitroSDK-3_0-060125, NitroSDK-3_2) — byte-i... |
| 038048b0 | `CTRDG_Init` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7boot/sdk/libctrdg sp/ctrdg sp.c (CTRDG Ini... |
| 038048d0 | `SVC_SoftReset` | 4 | thumb | SDK-exact |  | SDK SVC_SoftReset -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, object ... |
| 038048d4 | `SVC_WaitByLoop` | 4 | thumb | SDK-exact |  | SDK SVC_WaitByLoop -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, object... |
| 038048d8 | `SVC_WaitIntr` | 10 | thumb | SDK-exact |  | SDK SVC_WaitIntr -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, object o... |
| 038048e8 | `SVC_WaitVBlankIntr` | 6 | thumb | SDK-exact |  | SDK SVC_WaitVBlankIntr -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, ob... |
| 038048ee | `SVC_Halt` | 4 | thumb | SDK-exact |  | SDK SVC_Halt -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, object only,... |
| 038048f2 | `SVC_Sleep` | 4 | thumb | SDK-exact |  | SDK SVC_Sleep -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, object only... |
| 038048f6 | `SVC_ChangeSoundBias` | 4 | thumb | SDK-exact |  | SDK SVC_ChangeSoundBias -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, o... |
| 038048fa | `SVC_SetSoundBias` | 8 | thumb | SDK-exact |  | SDK SVC_SetSoundBias -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, obje... |
| 03804902 | `SVC_ResetSoundBias` | 8 | thumb | SDK-exact |  | SDK SVC_ResetSoundBias -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, ob... |
| 0380490a | `SVC_Div` | 4 | thumb | SDK-exact |  | SDK SVC_Div -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, object only, ... |
| 0380490e | `SVC_DivRem` | 6 | thumb | SDK-exact |  | SDK SVC_DivRem -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, object onl... |
| 03804914 | `SVC_CpuSet` | 4 | thumb | SDK-exact |  | SDK SVC_CpuSet -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, object onl... |
| 03804918 | `SVC_CpuSetFast` | 4 | thumb | SDK-exact |  | SDK SVC_CpuSetFast -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, object... |
| 0380491c | `SVC_Sqrt` | 4 | thumb | SDK-exact |  | SDK SVC_Sqrt -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, object only,... |
| 03804920 | `SVC_GetCRC16` | 4 | thumb | SDK-exact |  | SDK SVC_GetCRC16 -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, object o... |
| 03804924 | `IsMmemExpanded` | 4 | thumb | SDK-exact |  | SDK IsMmemExpanded -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, object... |
| 03804928 | `SVC_UnpackBits` | 4 | thumb | SDK-exact |  | SDK SVC_UnpackBits -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, object... |
| 0380492c | `SVC_UncompressLZ8` | 4 | thumb | SDK-exact |  | SDK SVC_UncompressLZ8 -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, obj... |
| 03804930 | `SVC_UncompressLZ16FromDevice` | 4 | thumb | SDK-exact |  | SDK SVC_UncompressLZ16FromDevice -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsv... |
| 03804934 | `SVC_UncompressHuffmanFromDevice` | 4 | thumb | SDK-exact |  | SDK SVC_UncompressHuffmanFromDevice -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_sub... |
| 03804938 | `SVC_UncompressRL8` | 4 | thumb | SDK-exact |  | SDK SVC_UncompressRL8 -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, obj... |
| 0380493c | `SVC_UncompressRL16FromDevice` | 4 | thumb | SDK-exact |  | SDK SVC_UncompressRL16FromDevice -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsv... |
| 03804940 | `SVC_GetSinTable` | 4 | thumb | SDK-exact |  | SDK SVC_GetSinTable -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, objec... |
| 03804944 | `SVC_GetPitchTable` | 4 | thumb | SDK-exact |  | SDK SVC_GetPitchTable -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, obj... |
| 03804948 | `SVC_GetVolumeTable` | 4 | thumb | SDK-exact |  | SDK SVC_GetVolumeTable -- NitroSDK-3_2/lib/ARM7-TS/Rom/libsubpsyscall.a (_subpsvc_mw.o, ob... |
| 0380494c | `_ll_udiv` | 64 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the copy li... |
| 038049a4 | `_ll_sdiv` | 424 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the copy li... |
| 03804b54 | `_ll_mul` | 32 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the copy li... |
| 03804b74 | `_ll_shl` | 48 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the copy li... |
| 03804ba4 | `_s32_div_f` | 520 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the copy li... |
| 03804db0 | `_u32_div_f` | 8 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the copy li... |
| 03804db8 | `_u32_div_not_0_f` | 80 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the copy li... |
| 03804f94 | `_ll_ushr` | 48 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the copy li... |
| 03804fc4 | `_fp_init` | 52 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior runtime library function, byte-identical (BL masked) to the copy li... |
| 03804ff8 | `__ieee_status` | 40 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior floating-point runtime function, byte-identical (BL masked) to the ... |
| 03805020 | `__fp_status` | 76 | arm | SDK-exact |  | SDK-EXACT: CodeWarrior floating-point runtime function, byte-identical (BL masked) to the ... |
| 0380506c | `__rt_fp_status_addr` | 8 | arm | VENEER |  |  |
| 03805078 | `__rt_fp_env_addr` | 8 | arm | VENEER |  |  |
| 03805084 | `__call_via_r0` | 2 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libstubs/interworking.c (NitroSDK C... |
| 03805088 | `__call_via_r1` | 2 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libstubs/interworking.c (NitroSDK C... |
| 0380508c | `__call_via_r2` | 2 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libstubs/interworking.c (NitroSDK C... |
| 03805090 | `__call_via_r3` | 2 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libstubs/interworking.c (NitroSDK C... |
| 03805094 | `__call_via_r4` | 2 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libstubs/interworking.c (NitroSDK C... |
| 03805098 | `__call_via_r5` | 2 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libstubs/interworking.c (NitroSDK C... |
| 0380509c | `__call_static_initializers` | 22 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libruntime/static_init.c with mwcca... |
| 038050bc | `__rt_fp_status_addr` | 4 | thumb | SDK-exact |  | SDK-EXACT: CodeWarrior floating-point runtime function, byte-identical (BL masked) to the ... |
| 038050c4 | `__rt_fp_env_addr` | 4 | thumb | SDK-exact |  | SDK-EXACT: CodeWarrior floating-point runtime function, byte-identical (BL masked) to the ... |
| 03805398 | `boot_PatchEntryStub` | 40 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_patch.c with mwccarm 1.2/base... |
| 038053c0 | `boot_BuildPatchStub` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_patch.c with mwccarm 1.2/base... |
| 03805404 | `boot_FindCodePattern` | 118 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_patch.c with mwccarm 1.2/base... |
| 03805494 | `boot_IsPatchNeeded` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_patch.c with mwccarm 1.2/base... |
| 038054e0 | `boot_WramHandOver` | 106 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_patch.c with mwccarm 1.2/base... |
| 03805708 | `WMSP_GetBuffer4Callback2Wm9` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 0380574c | `WMSP_Wait4Wm9` | 42 | thumb | SDK-exact | src/match/arm7boot/sdk/libwm_sp/wmsp_system.c | SDK WMSP_Wait4Wm9 — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 56 B, T... |
| 03805784 | `WMSP_ReturnResult2Wm9` | 48 | thumb | SDK-exact | src/match/arm7boot/sdk/libwm_sp/wmsp_system.c | SDK WMSP_ReturnResult2Wm9 — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked),... |
| 038057bc | `boot_CpuCopy32` | 24 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_reset.c with mwccarm 1.2/base... |
| 038057d4 | `boot_SetHandOverCallback` | 38 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_reset.c with mwccarm 1.2/base... |
| 03805808 | `boot_ReloadDownloadSegments` | 4 | thumb | VENEER |  |  |
| 03805810 | `boot_HandOverPxiCallback` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_reset.c with mwccarm 1.2/base... |
| 03805834 | `boot_ReloadDownloadSegments` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_reset.c with mwccarm 1.2/base... |
| 03805854 | `boot_LoadSegments` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_reset.c with mwccarm 1.2/base... |
| 0380588c | `boot_CpuCopy32` | 2 | thumb | VENEER |  |  |
| 03805898 | `boot_LoadAllSegments` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_reset.c with mwccarm 1.2/base... |
| 038058b0 | `boot_ClearForProgram` | 4 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_reset.c with mwccarm 1.2/base... |
| 03805930 | `boot_ResetStacksAndClear` | 80 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_reset.c with mwccarm 1.2/base... |
| 038059d0 | `boot_StartProgram` | 8 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_reset.c with mwccarm 1.2/base... |
| 03805a58 | `boot_CallViaR1` | 4 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_reset.c with mwccarm 1.2/base... |
| 03805a5c | `boot_ClearRange` | 48 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/boot_reset.c with mwccarm 1.2/base... |

## Part 3 - ARM9 GUI (arm9gui.bin @ 0x02358B20)

| Address | Name | Size | Mode | Status | src | Comment (start) |
|---|---|---|---|---|---|---|
| 02358b20 | `gui_main` | 126 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_main.c with mwccarm 1.2/base ... |
| 02358ba0 | `gui_screen_dispatch` | 602 | thumb | MATCH |  | Role: One step of the screen state machine (init, enter, run, leave). / MATCH: recompiled ... |
| 02358e7c | `gui_hw_init` | 192 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_main.c with mwccarm 1.2/base ... |
| 02358f74 | `gui_vblank_intr` | 54 | thumb | MATCH |  | Role: V-blank interrupt handler of the GUI: OAM, upper screen, registered functions. / MAT... |
| 02358fb8 | `gui_add_vblank_func` | 14 | thumb | MATCH |  | Role: Adds a function to call from the V-blank interrupt. / MATCH: recompiled byte-exact f... |
| 02358fcc | `gui_clear_vblank_funcs` | 20 | thumb | MATCH |  | Role: Empties the list of V-blank functions. / MATCH: recompiled byte-exact from src/match... |
| 02358fe4 | `screen1_menu_leave` | 78 | thumb | MATCH |  | Role: Screen 1 (settings menu): leave animation, TRUE when done. / MATCH: recompiled byte-... |
| 0235904c | `screen1_menu_run` | 198 | thumb | MATCH |  | Role: Screen 1 (settings menu): main step, returns the next screen (0: stay). / MATCH: rec... |
| 02359144 | `screen1_menu_enter` | 84 | thumb | MATCH |  | Role: Screen 1 (settings menu): enter animation, TRUE when done. / MATCH: recompiled byte-... |
| 023591a4 | `screen1_menu_init` | 214 | thumb | MATCH |  | Role: Screen 1 (settings menu): init callback. / MATCH: recompiled byte-exact from src/mat... |
| 023592bc | `menu_first_init` | 106 | thumb | MATCH |  | Role: Initial state of the settings menu (first screen of the GUI). / MATCH: recompiled by... |
| 02359334 | `menu_draw_items` | 184 | thumb | MATCH |  | Role: Draws the cursor and the active items of the settings menu. / MATCH: recompiled byte... |
| 02359408 | `menu_leave_to_screen` | 130 | thumb | MATCH |  | Role: Fades the menu out towards a settings screen. / MATCH: recompiled byte-exact from sr... |
| 023594a4 | `menu_leave_scroll` | 138 | thumb | MATCH |  | Role: Scrolls the menu items out (leaving the GUI). / MATCH: recompiled byte-exact from sr... |
| 02359548 | `menu_enter_scroll` | 148 | thumb | MATCH |  | Role: Scrolls the menu items back in. / MATCH: recompiled byte-exact from src/match/arm9gu... |
| 023595f4 | `menu_enter_from_screen` | 164 | thumb | MATCH |  | Role: Fades the menu in when coming back from a settings screen. / MATCH: recompiled byte-... |
| 023596b8 | `menu_enter_slide` | 116 | thumb | MATCH |  | Role: Moves the four group icons to their place, then shows the other items. / MATCH: reco... |
| 02359730 | `menu_power_off_fade` | 58 | thumb | MATCH |  | Role: Fades both screens out, then powers off. / MATCH: recompiled byte-exact from src/mat... |
| 02359778 | `menu_power_off_ask` | 100 | thumb | MATCH |  | Role: Power off confirmation. / MATCH: recompiled byte-exact from src/match/arm9gui/user/g... |
| 023597e4 | `menu_close_user_group` | 50 | thumb | MATCH |  | Role: Closes the user group (items 10-13). / MATCH: recompiled byte-exact from src/match/a... |
| 0235981c | `menu_user_group_input` | 450 | thumb | MATCH |  | Role: Input in the user group (items 10-13). / MATCH: recompiled byte-exact from src/match... |
| 023599f4 | `menu_open_user_group` | 28 | thumb | MATCH |  | Role: Opens the user group (items 10-13). / MATCH: recompiled byte-exact from src/match/ar... |
| 02359a14 | `menu_close_date_group` | 50 | thumb | MATCH |  | Role: Closes the date / time group (items 7-9). / MATCH: recompiled byte-exact from src/ma... |
| 02359a4c | `menu_date_group_input` | 392 | thumb | MATCH |  | Role: Input in the date / time group (items 7-9). / MATCH: recompiled byte-exact from src/... |
| 02359be4 | `menu_open_date_group` | 28 | thumb | MATCH |  | Role: Opens the date / time group (items 7-9). / MATCH: recompiled byte-exact from src/mat... |
| 02359c04 | `menu_close_options_group` | 48 | thumb | MATCH |  | Role: Closes the options group (items 4-6). / MATCH: recompiled byte-exact from src/match/... |
| 02359c38 | `menu_options_group_input` | 380 | thumb | MATCH |  | Role: Input in the options group (items 4-6). / MATCH: recompiled byte-exact from src/matc... |
| 02359dc4 | `menu_open_options_group` | 28 | thumb | MATCH |  | Role: Opens the options group (items 4-6). / MATCH: recompiled byte-exact from src/match/a... |
| 02359de4 | `menu_groups_input` | 472 | thumb | MATCH |  | Role: Input on the group icons (row 0). / MATCH: recompiled byte-exact from src/match/arm9... |
| 02359fd0 | `menu_items_close` | 196 | thumb | MATCH |  | Role: Moves the items of a group onto their icon, then to their closed place. / MATCH: rec... |
| 0235a094 | `menu_items_open` | 102 | thumb | MATCH |  | Role: Moves the items of a group to their place in the open group. / MATCH: recompiled byt... |
| 0235a0fc | `menu_update_frames` | 300 | thumb | MATCH |  | Role: Frame cell of each item from the touch and the selection. / MATCH: recompiled byte-e... |
| 0235a240 | `menu_cursor_step` | 110 | thumb | MATCH |  | Role: Moves the menu cursor one step along its path. / MATCH: recompiled byte-exact from s... |
| 0235a2b0 | `menu_cursor_set_path` | 210 | thumb | MATCH |  | Role: Path of the menu cursor to an item, through the group icons. / MATCH: recompiled byt... |
| 0235a38c | `menu_down_on` | 46 | thumb | MATCH |  | Role: TRUE when DOWN is pressed on an item. / MATCH: recompiled byte-exact from src/match/... |
| 0235a3c0 | `menu_up_on` | 46 | thumb | MATCH |  | Role: TRUE when UP is pressed on an item. / MATCH: recompiled byte-exact from src/match/ar... |
| 0235a3f4 | `menu_ok_on` | 46 | thumb | MATCH |  | Role: TRUE when the OK button is pushed on an item. / MATCH: recompiled byte-exact from sr... |
| 0235a428 | `menu_move_selection` | 216 | thumb | MATCH |  | Role: Moves the selection with the +Control Pad. / MATCH: recompiled byte-exact from src/m... |
| 0235a504 | `screen2_agb_lcd_leave` | 60 | thumb | MATCH |  | Role: Screen 2 (GBA screen choice): leave animation, TRUE when done. / MATCH: recompiled b... |
| 0235a550 | `screen2_agb_lcd_run` | 80 | thumb | MATCH |  | Role: Screen 2 (GBA screen choice): main step, returns the next screen (0: stay). / MATCH:... |
| 0235a5a8 | `screen2_agb_lcd_enter` | 50 | thumb | MATCH |  | Role: Screen 2 (GBA screen choice): enter animation, TRUE when done. / MATCH: recompiled b... |
| 0235a5e0 | `screen2_agb_lcd_init` | 208 | thumb | MATCH |  | Role: Screen 2 (GBA screen choice): init callback. / MATCH: recompiled byte-exact from src... |
| 0235a6f4 | `agblcd_leave_slide` | 58 | thumb | MATCH |  | Role: Fades and slides the GBA screen choice out. / MATCH: recompiled byte-exact from src/... |
| 0235a73c | `agblcd_leave_fade` | 90 | thumb | MATCH |  | Role: Cross-fades the GBA screen choice before it slides out. / MATCH: recompiled byte-exa... |
| 0235a7b0 | `agblcd_wait_message` | 22 | thumb | MATCH |  | Role: TRUE once the message window is closed. / MATCH: recompiled byte-exact from src/matc... |
| 0235a7c8 | `agblcd_input` | 226 | thumb | MATCH |  | Role: Input of the GBA screen choice: pad / touch screen, OK saves it. / MATCH: recompiled... |
| 0235a8c4 | `agblcd_enter_slide` | 82 | thumb | MATCH |  | Role: Slides the GBA screen pictures in. / MATCH: recompiled byte-exact from src/match/arm... |
| 0235a928 | `agblcd_enter_fade` | 112 | thumb | MATCH |  | Role: Fades the GBA screen choice in. / MATCH: recompiled byte-exact from src/match/arm9gu... |
| 0235a9b8 | `agblcd_draw` | 266 | thumb | MATCH |  | Role: Draws the frame, the labels and the screen pictures of the GBA screen choice. / MATC... |
| 0235aae0 | `screen4_language_leave` | 78 | thumb | MATCH |  | Role: Screen 4 (language choice): leave animation, TRUE when done. / MATCH: recompiled byt... |
| 0235ab3c | `screen4_language_run` | 154 | thumb | MATCH |  | Role: Screen 4 (language choice): main step, returns the next screen (0: stay). / MATCH: r... |
| 0235abec | `screen4_language_enter` | 136 | thumb | MATCH |  | Role: Screen 4 (language choice): enter animation, TRUE when done. / MATCH: recompiled byt... |
| 0235ac88 | `screen4_language_init` | 208 | thumb | MATCH |  | Role: Screen 4 (language choice): init callback. / MATCH: recompiled byte-exact from src/m... |
| 0235ad84 | `language_input` | 382 | thumb | PARTIAL |  | Role: Input of the language: pad / touch screen, OK saves it. / PARTIAL: src/match/arm9gui... |
| 0235af34 | `language_wait_message` | 156 | thumb | MATCH |  | Role: Waits for the message window (Yes / No during the setup). / MATCH: recompiled byte-e... |
| 0235afd8 | `language_slide_pair` | 106 | thumb | MATCH |  | Role: Slides the current pair of language buttons in. / MATCH: recompiled byte-exact from ... |
| 0235b05c | `language_draw` | 168 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_language.c with mwccarm 1.2/b... |
| 0235b118 | `language_of_button` | 42 | thumb | MATCH |  | Role: Language of a button. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui... |
| 0235b148 | `language_button_of` | 42 | thumb | MATCH |  | Role: Button of a language. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui... |
| 0235b17c | `language_next_screen` | 30 | thumb | MATCH |  | Role: Next screen once the language is saved. / MATCH: recompiled byte-exact from src/matc... |
| 0235b19c | `screen5_color_leave` | 148 | thumb | MATCH |  | Role: Screen 5 (favorite color choice): leave animation, TRUE when done. / MATCH: recompil... |
| 0235b24c | `screen5_color_run` | 54 | thumb | MATCH |  | Role: Screen 5 (favorite color choice): main step, returns the next screen (0: stay). / MA... |
| 0235b288 | `screen5_color_enter` | 134 | thumb | MATCH |  | Role: Screen 5 (favorite color choice): enter animation, TRUE when done. / MATCH: recompil... |
| 0235b324 | `color_hide_tile` | 122 | thumb | MATCH |  | Role: Hides one tile of the color grid (reverse order). / MATCH: recompiled byte-exact fro... |
| 0235b3b0 | `color_show_tile` | 148 | thumb | MATCH |  | Role: Shows one tile of the color grid. / MATCH: recompiled byte-exact from src/match/arm9... |
| 0235b45c | `color_scroll_in` | 28 | thumb | MATCH |  | Role: Scrolls the color screen in (decelerating). / MATCH: recompiled byte-exact from src/... |
| 0235b484 | `color_fade_out` | 48 | thumb | MATCH |  | Role: Fade out step of the color screen. / MATCH: recompiled byte-exact from src/match/arm... |
| 0235b4bc | `color_fade_in` | 48 | thumb | MATCH |  | Role: Fade in step of the color screen. / MATCH: recompiled byte-exact from src/match/arm9... |
| 0235b4f4 | `screen5_color_init` | 242 | thumb | MATCH |  | Role: Screen 5 (favorite color choice): init callback. / MATCH: recompiled byte-exact from... |
| 0235b630 | `color_wait_message` | 60 | thumb | MATCH |  | Role: Waits for the message window, then gives the next screen. / MATCH: recompiled byte-e... |
| 0235b674 | `color_input` | 382 | thumb | MATCH |  | Role: Input of the favorite color: pad / touch screen, OK saves it. / MATCH: recompiled by... |
| 0235b80c | `color_draw_sample` | 92 | thumb | MATCH |  | Role: Big sample (4x4 characters) of the selected color. / MATCH: recompiled byte-exact fr... |
| 0235b878 | `color_draw` | 84 | thumb | MATCH |  | Role: Draws the color screen label and cursor. / MATCH: recompiled byte-exact from src/mat... |
| 0235b8e4 | `color_move_cursor` | 64 | thumb | MATCH |  | Role: Moves the cursor towards the selected color. / MATCH: recompiled byte-exact from src... |
| 0235b92c | `color_vblank` | 112 | thumb | MATCH |  | Role: V-blank: screen of the grid and palettes of the selected color. / MATCH: recompiled ... |
| 0235b9b0 | `color_next_screen_cancel` | 30 | thumb | MATCH |  | Role: Next screen when leaving without saving. / MATCH: recompiled byte-exact from src/mat... |
| 0235b9d0 | `color_next_screen_saved` | 30 | thumb | MATCH |  | Role: Next screen once the color is saved. / MATCH: recompiled byte-exact from src/match/a... |
| 0235b9f0 | `screen6_touch_calib_leave` | 138 | thumb | MATCH |  | Role: Screen 6 (touch screen calibration): leave animation, TRUE when done. / MATCH: recom... |
| 0235ba88 | `screen6_touch_calib_run` | 400 | thumb | MATCH |  | Role: Screen 6 (touch screen calibration): main step, returns the next screen (0: stay). /... |
| 0235bc48 | `screen6_touch_calib_enter` | 16 | thumb | MATCH |  | Role: Screen 6 (touch screen calibration): enter animation, TRUE when done. / MATCH: recom... |
| 0235bc58 | `screen6_touch_calib_init` | 132 | thumb | MATCH |  | Role: Screen 6 (touch screen calibration): init callback. / MATCH: recompiled byte-exact f... |
| 0235bd08 | `calib_draw` | 326 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_calib.c with mwccarm 1.2/base... |
| 0235be70 | `calib_state_retry` | 42 | thumb | MATCH |  | Role: Calibration state 5 (retry): hides the test buttons. / MATCH: recompiled byte-exact ... |
| 0235bea0 | `calib_state_test` | 142 | thumb | MATCH |  | Role: Calibration state 4: test; OK saves, B cancels, X retries. / MATCH: recompiled byte-... |
| 0235bf34 | `calib_state_show_test` | 116 | thumb | MATCH |  | Role: Calibration state 3: target out, test buttons in. / MATCH: recompiled byte-exact fro... |
| 0235bfac | `calib_state_wait_message` | 42 | thumb | MATCH |  | Role: Calibration state 6: leaves once the message is closed. / MATCH: recompiled byte-exa... |
| 0235bfd8 | `calib_state_next_point` | 62 | thumb | MATCH |  | Role: Calibration state 2: next point, or end of the sampling. / MATCH: recompiled byte-ex... |
| 0235c01c | `calib_state_sample` | 192 | thumb | MATCH |  | Role: Calibration state 1: samples the touched point. / MATCH: recompiled byte-exact from ... |
| 0235c0e8 | `calib_state_move_target` | 150 | thumb | MATCH |  | Role: Calibration state 0: moves the target to the next point, waits for the pen up. / MAT... |
| 0235c18c | `calib_sample_raw` | 168 | thumb | MATCH |  | Role: Averages a stable raw touch sample. / MATCH: recompiled byte-exact from src/match/ar... |
| 0235c238 | `calib_slide_title` | 42 | thumb | MATCH |  | Role: Slides the calibration title in / out. / MATCH: recompiled byte-exact from src/match... |
| 0235c264 | `calib_start_cross_fade` | 14 | thumb | MATCH |  | Role: Starts the cross-fade of the help texts / test buttons. / MATCH: recompiled byte-exa... |
| 0235c27c | `calib_cross_fade` | 92 | thumb | MATCH |  | Role: Cross-fades the help texts / test buttons. / MATCH: recompiled byte-exact from src/m... |
| 0235c2e4 | `calib_apply_saved` | 54 | thumb | MATCH |  | Role: Applies the calibration of the settings. / MATCH: recompiled byte-exact from src/mat... |
| 0235c320 | `calib_save` | 76 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_calib.c with mwccarm 1.2/base... |
| 0235c380 | `calib_reset` | 36 | thumb | MATCH |  | Role: Resets the calibration work. / MATCH: recompiled byte-exact from src/match/arm9gui/u... |
| 0235c3a8 | `gui_set_bar_drawn` | 6 | thumb | MATCH |  | Role: Sets whether gui_pre_dispatch draws the button bar. / MATCH: recompiled byte-exact f... |
| 0235c3b4 | `gui_pre_dispatch` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_calib.c with mwccarm 1.2/base... |
| 0235c3dc | `gui_screen_common_leave` | 2 | thumb | MATCH |  | Role: Common leave step of the screens (empty). / MATCH: recompiled byte-exact from src/ma... |
| 0235c3e0 | `gui_screen_common_run` | 2 | thumb | MATCH |  | Role: Common run step of the screens (empty). / MATCH: recompiled byte-exact from src/matc... |
| 0235c3e4 | `gui_screen_common_enter` | 2 | thumb | MATCH |  | Role: Common enter step of the screens (empty). / MATCH: recompiled byte-exact from src/ma... |
| 0235c3e8 | `gui_screen_common_init` | 94 | thumb | MATCH |  | Role: Common setup before the init callback of a screen. / MATCH: recompiled byte-exact fr... |
| 0235c468 | `nickname_cancel_pushed` | 68 | thumb | MATCH |  | Role: User name screen: cancel key touched or pressed. / MATCH: recompiled byte-exact from... |
| 0235c4b0 | `nickname_ok_pushed` | 88 | thumb | MATCH |  | Role: User name screen: OK key touched or pressed (refused for an empty name). / MATCH: re... |
| 0235c50c | `nickname_fade_out_coef` | 22 | thumb | MATCH |  | Role: Blending coefficient of a fade out. / MATCH: recompiled byte-exact from src/match/ar... |
| 0235c524 | `nickname_fade_in_coef` | 20 | thumb | MATCH |  | Role: Blending coefficient of a fade in. / MATCH: recompiled byte-exact from src/match/arm... |
| 0235c538 | `nickname_draw_keyboard` | 778 | thumb | MATCH |  | Role: Draws the keyboard OBJ of the user name screen. / MATCH: recompiled byte-exact from ... |
| 0235c864 | `nickname_update_labels` | 86 | thumb | MATCH |  | Role: One character of the user name per label. / MATCH: recompiled byte-exact from src/ma... |
| 0235c8c0 | `nickname_setup` | 112 | thumb | MATCH |  | Role: Labels and keyboard setup of the user name screen. / MATCH: recompiled byte-exact fr... |
| 0235c948 | `nickname_next_screen` | 30 | thumb | MATCH |  | Role: Next screen of the user name screen. / MATCH: recompiled byte-exact from src/match/a... |
| 0235c968 | `screen7_nickname_leave` | 134 | thumb | MATCH |  | Role: Screen 7 (user name entry): leave animation, TRUE when done. / MATCH: recompiled byt... |
| 0235ca10 | `screen7_nickname_enter` | 126 | thumb | MATCH |  | Role: Screen 7 (user name entry): enter animation, TRUE when done. / MATCH: recompiled byt... |
| 0235cab0 | `screen7_nickname_run` | 444 | thumb | MATCH |  | Role: Screen 7 (user name entry): main step, returns the next screen (0: stay). / MATCH: r... |
| 0235cc90 | `screen7_nickname_init` | 180 | thumb | MATCH |  | Role: Screen 7 (user name entry): init callback. / MATCH: recompiled byte-exact from src/m... |
| 0235cd70 | `message_fade_out_coef` | 22 | thumb | MATCH |  | Role: Blending coefficient of a fade out. / MATCH: recompiled byte-exact from src/match/ar... |
| 0235cd88 | `message_fade_in_coef` | 20 | thumb | MATCH |  | Role: Blending coefficient of a fade in. / MATCH: recompiled byte-exact from src/match/arm... |
| 0235cd9c | `message_cancel_pushed` | 68 | thumb | MATCH |  | Role: Message screen: cancel key touched or pressed. / MATCH: recompiled byte-exact from s... |
| 0235cde4 | `message_ok_pushed` | 64 | thumb | MATCH |  | Role: Message screen: OK key touched or pressed. / MATCH: recompiled byte-exact from src/m... |
| 0235ce28 | `message_update_labels` | 86 | thumb | MATCH |  | Role: One character of the message per label. / MATCH: recompiled byte-exact from src/matc... |
| 0235ce84 | `message_setup` | 112 | thumb | MATCH |  | Role: Labels and keyboard setup of the message screen. / MATCH: recompiled byte-exact from... |
| 0235cf0c | `message_draw_keyboard` | 776 | thumb | MATCH |  | Role: Draws the keyboard OBJ of the message screen. / MATCH: recompiled byte-exact from sr... |
| 0235d234 | `screen8_message_leave` | 130 | thumb | MATCH |  | Role: Screen 8 (user message entry): leave animation, TRUE when done. / MATCH: recompiled ... |
| 0235d2d8 | `screen8_message_enter` | 126 | thumb | MATCH |  | Role: Screen 8 (user message entry): enter animation, TRUE when done. / MATCH: recompiled ... |
| 0235d378 | `screen8_message_run` | 380 | thumb | MATCH |  | Role: Screen 8 (user message entry): main step, returns the next screen (0: stay). / MATCH... |
| 0235d520 | `screen8_message_init` | 138 | thumb | MATCH |  | Role: Screen 8 (user message entry): init callback. / MATCH: recompiled byte-exact from sr... |
| 0235d5e0 | `textbuf_last_char` | 18 | thumb | MATCH |  | Role: Last character of an edited text, 0 for none. / MATCH: recompiled byte-exact from sr... |
| 0235d5f4 | `textbuf_toggle_small` | 44 | thumb | MATCH |  | Role: Converts the last character to / from its small kana. / MATCH: recompiled byte-exact... |
| 0235d620 | `textbuf_toggle_semi_voiced` | 44 | thumb | MATCH |  | Role: Converts the last character to / from its semi-voiced kana. / MATCH: recompiled byte... |
| 0235d64c | `textbuf_toggle_voiced` | 44 | thumb | MATCH |  | Role: Converts the last character to / from its voiced kana. / MATCH: recompiled byte-exac... |
| 0235d678 | `textbuf_delete` | 28 | thumb | MATCH |  | Role: Deletes the last character of an edited text. / MATCH: recompiled byte-exact from sr... |
| 0235d694 | `textbuf_append` | 42 | thumb | MATCH |  | Role: Appends a character (replaces the last one when full). / MATCH: recompiled byte-exac... |
| 0235d6c0 | `textbuf_set` | 28 | thumb | MATCH |  | Role: Sets an edited text and its maximum length. / MATCH: recompiled byte-exact from src/... |
| 0235d6dc | `text_cycle_kana` | 50 | thumb | MATCH |  | Role: X button on the kana page: next form of the last character. / MATCH: recompiled byte... |
| 0235d714 | `text_is_cursor_at` | 42 | thumb | MATCH |  | Role: TRUE for the position of the input cursor. / MATCH: recompiled byte-exact from src/m... |
| 0235d744 | `text_backspace` | 6 | thumb | MATCH |  | Role: Deletes the last character of the edited text. / MATCH: recompiled byte-exact from s... |
| 0235d754 | `text_has_visible_char` | 42 | thumb | MATCH |  | Role: TRUE when the edited text has a character other than spaces. / MATCH: recompiled byt... |
| 0235d788 | `text_get_length` | 6 | thumb | MATCH |  | Role: Length of the edited text. / MATCH: recompiled byte-exact from src/match/arm9gui/use... |
| 0235d794 | `text_get_chars` | 4 | thumb | MATCH |  | Role: Characters of the edited text. / MATCH: recompiled byte-exact from src/match/arm9gui... |
| 0235d79c | `text_apply_key` | 76 | thumb | MATCH |  | Role: Applies the key typed on the software keyboard to the edited text. / MATCH: recompil... |
| 0235d7f8 | `text_edit_message` | 34 | thumb | MATCH |  | Role: Edits the user message of the settings. / MATCH: recompiled byte-exact from src/matc... |
| 0235d824 | `text_edit_nickname` | 30 | thumb | MATCH |  | Role: Edits the user name of the settings. / MATCH: recompiled byte-exact from src/match/a... |
| 0235d84c | `screen9_alarm_leave` | 38 | thumb | MATCH |  | Role: Screen 9 (alarm setting): leave animation, TRUE when done. / MATCH: recompiled byte-... |
| 0235d87c | `screen9_alarm_run` | 216 | thumb | MATCH |  | Role: Screen 9 (alarm setting): main step, returns the next screen (0: stay). / MATCH: rec... |
| 0235d980 | `screen9_alarm_enter` | 76 | thumb | MATCH |  | Role: Screen 9 (alarm setting): enter animation, TRUE when done. / MATCH: recompiled byte-... |
| 0235d9d8 | `screen9_alarm_init` | 226 | thumb | MATCH |  | Role: Screen 9 (alarm setting): init callback. / MATCH: recompiled byte-exact from src/mat... |
| 0235db0c | `alarm_message_closed` | 24 | thumb | MATCH |  | Role: 1 once the message window is closed. / MATCH: recompiled byte-exact from src/match/a... |
| 0235db24 | `alarm_input` | 702 | thumb | MATCH |  | Role: Input of the alarm screen: test requests, time setting, OK saves. / MATCH: recompile... |
| 0235de00 | `alarm_draw_screen` | 636 | thumb | MATCH |  | Role: Draws the alarm time, arrows and labels. / MATCH: recompiled byte-exact from src/mat... |
| 0235e0b4 | `alarm_slide_title` | 42 | thumb | MATCH |  | Role: Slides the alarm test title in / out. / MATCH: recompiled byte-exact from src/match/... |
| 0235e0e4 | `alarm_test_end` | 32 | thumb | MATCH |  | Role: End of the alarm test: bar texts and title back. / MATCH: recompiled byte-exact from... |
| 0235e108 | `alarm_save` | 30 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_alarm.c with mwccarm 1.2/base... |
| 0235e134 | `alarm_lid_opened` | 60 | thumb | MATCH |  | Role: Lid callback of the alarm screen: resets the idle count and the backlight. / MATCH: ... |
| 0235e178 | `screen10_time_leave` | 24 | thumb | MATCH |  | Role: Screen 10 (time setting): leave animation, TRUE when done. / MATCH: recompiled byte-... |
| 0235e198 | `screen10_time_run` | 62 | thumb | MATCH |  | Role: Screen 10 (time setting): main step, returns the next screen (0: stay). / MATCH: rec... |
| 0235e1e4 | `screen10_time_enter` | 70 | thumb | MATCH |  | Role: Screen 10 (time setting): enter animation, TRUE when done. / MATCH: recompiled byte-... |
| 0235e234 | `screen10_time_init` | 186 | thumb | MATCH |  | Role: Screen 10 (time setting): init callback. / MATCH: recompiled byte-exact from src/mat... |
| 0235e31c | `time_wait_message` | 26 | thumb | MATCH |  | Role: Leaves the time screen once the message is closed. / MATCH: recompiled byte-exact fr... |
| 0235e338 | `time_input` | 556 | thumb | MATCH |  | Role: Input of the time setting, OK stores the new RTC offset. / MATCH: recompiled byte-ex... |
| 0235e57c | `time_draw` | 486 | thumb | MATCH |  | Role: Draws the time, arrows and labels. / MATCH: recompiled byte-exact from src/match/arm... |
| 0235e784 | `time_next_screen_cancel` | 30 | thumb | MATCH |  | Role: Next screen when leaving the time screen without saving. / MATCH: recompiled byte-ex... |
| 0235e7a4 | `time_next_screen_saved` | 30 | thumb | MATCH |  | Role: Next screen once the time is saved. / MATCH: recompiled byte-exact from src/match/ar... |
| 0235e7c4 | `screen11_date_leave` | 24 | thumb | MATCH |  | Role: Screen 11 (date setting): leave animation, TRUE when done. / MATCH: recompiled byte-... |
| 0235e7e4 | `screen11_date_run` | 62 | thumb | MATCH |  | Role: Screen 11 (date setting): main step, returns the next screen (0: stay). / MATCH: rec... |
| 0235e830 | `screen11_date_enter` | 72 | thumb | MATCH |  | Role: Screen 11 (date setting): enter animation, TRUE when done. / MATCH: recompiled byte-... |
| 0235e884 | `screen11_date_init` | 702 | thumb | MATCH |  | Role: Screen 11 (date setting): init callback. / MATCH: recompiled byte-exact from src/mat... |
| 0235ebac | `date_wait_message` | 26 | thumb | MATCH |  | Role: Leaves the date screen once the message is closed. / MATCH: recompiled byte-exact fr... |
| 0235ebc8 | `date_input` | 886 | thumb | MATCH |  | Role: Input of the date setting, OK stores the new RTC offset. / MATCH: recompiled byte-ex... |
| 0235ef60 | `date_draw` | 660 | thumb | MATCH |  | Role: Draws the date, arrows and labels. / MATCH: recompiled byte-exact from src/match/arm... |
| 0235f218 | `date_next_screen_cancel` | 30 | thumb | MATCH |  | Role: Next screen when leaving the date screen without saving. / MATCH: recompiled byte-ex... |
| 0235f238 | `date_next_screen_saved` | 30 | thumb | MATCH |  | Role: Next screen once the date is saved. / MATCH: recompiled byte-exact from src/match/ar... |
| 0235f258 | `screen12_birthday_leave` | 24 | thumb | MATCH |  | Role: Screen 12 (birthday entry): leave animation, TRUE when done. / MATCH: recompiled byt... |
| 0235f278 | `screen12_birthday_run` | 84 | thumb | MATCH |  | Role: Screen 12 (birthday entry): main step, returns the next screen (0: stay). / MATCH: r... |
| 0235f2e0 | `screen12_birthday_enter` | 70 | thumb | MATCH |  | Role: Screen 12 (birthday entry): enter animation, TRUE when done. / MATCH: recompiled byt... |
| 0235f330 | `screen12_birthday_init` | 536 | thumb | MATCH |  | Role: Screen 12 (birthday entry): init callback. / MATCH: recompiled byte-exact from src/m... |
| 0235f598 | `birthday_power_off_fade` | 54 | thumb | MATCH |  | Role: End of the setup: fades both screens out, then powers off. / MATCH: recompiled byte-... |
| 0235f5dc | `birthday_finish_setup_ask` | 190 | thumb | MATCH |  | Role: End of setup question: OK marks every setting entered and powers off. / MATCH: recom... |
| 0235f6c8 | `birthday_wait_message` | 84 | thumb | MATCH |  | Role: Once the message is closed, leaves or asks for the end of the setup. / MATCH: recomp... |
| 0235f720 | `birthday_input` | 566 | thumb | MATCH |  | Role: Input of the birthday, OK saves it. / MATCH: recompiled byte-exact from src/match/ar... |
| 0235f970 | `birthday_draw` | 426 | thumb | MATCH |  | Role: Draws the birthday, arrows and labels. / MATCH: recompiled byte-exact from src/match... |
| 0235fb34 | `birthday_next_screen_cancel` | 30 | thumb | MATCH |  | Role: Next screen when leaving the birthday screen without saving. / MATCH: recompiled byt... |
| 0235fb54 | `screen13_startup_mode_leave` | 60 | thumb | MATCH |  | Role: Screen 13 (start-up mode choice): leave animation, TRUE when done. / MATCH: recompil... |
| 0235fb98 | `screen13_startup_mode_run` | 80 | thumb | MATCH |  | Role: Screen 13 (start-up mode choice): main step, returns the next screen (0: stay). / MA... |
| 0235fbf0 | `screen13_startup_mode_enter` | 126 | thumb | MATCH |  | Role: Screen 13 (start-up mode choice): enter animation, TRUE when done. / MATCH: recompil... |
| 0235fc84 | `screen13_startup_mode_init` | 138 | thumb | MATCH |  | Role: Screen 13 (start-up mode choice): init callback. / MATCH: recompiled byte-exact from... |
| 0235fd3c | `autostart_wait_message` | 22 | thumb | MATCH |  | Role: TRUE once the message window is closed. / MATCH: recompiled byte-exact from src/matc... |
| 0235fd54 | `autostart_input` | 240 | thumb | MATCH |  | Role: Input of the start-up mode choice, OK saves it. / MATCH: recompiled byte-exact from ... |
| 0235fe58 | `autostart_draw` | 324 | thumb | MATCH |  | Role: Draws the frame and the two start-up mode choices. / MATCH: recompiled byte-exact fr... |
| 0235ffbc | `slide_leave` | 62 | thumb | MATCH |  | Role: Fades out and slides a screen part down. / MATCH: recompiled byte-exact from src/mat... |
| 02360004 | `slide_arrows_in` | 20 | thumb | MATCH |  | Role: Slides the arrows in. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui... |
| 02360018 | `slide_enter` | 82 | thumb | MATCH |  | Role: Fades in and slides a screen part up. / MATCH: recompiled byte-exact from src/match/... |
| 02360078 | `slide_init` | 10 | thumb | MATCH |  | Role: Initial position of a sliding screen part. / MATCH: recompiled byte-exact from src/m... |
| 02360088 | `arrow_pltt` | 56 | thumb | MATCH |  | Role: OBJ palette of an arrow (idle, pressed, pen inside). / MATCH: recompiled byte-exact ... |
| 023600c0 | `arrow_pushed` | 44 | thumb | MATCH |  | Role: Key repeat or touch repeat on an arrow. / MATCH: recompiled byte-exact from src/matc... |
| 023600ec | `screen14_setup_start_leave` | 16 | thumb | MATCH |  | Role: Screen 14 (start of the setup (first boot)): leave animation, TRUE when done. / MATC... |
| 023600fc | `screen14_setup_start_run` | 80 | thumb | MATCH |  | Role: Screen 14 (start of the setup (first boot)): main step, returns the next screen (0: ... |
| 0236014c | `screen14_setup_start_enter` | 56 | thumb | MATCH |  | Role: Screen 14 (start of the setup (first boot)): enter animation, TRUE when done. / MATC... |
| 02360190 | `screen14_setup_start_init` | 172 | thumb | MATCH |  | Role: Screen 14 (start of the setup (first boot)): init callback. / MATCH: recompiled byte... |
| 0236028c | `screen15_setup_intro_leave` | 4 | thumb | MATCH |  | Role: Screen 15 (setup introduction message): leave animation, TRUE when done. / MATCH: re... |
| 02360290 | `screen15_setup_intro_run` | 60 | thumb | MATCH |  | Role: Screen 15 (setup introduction message): main step, returns the next screen (0: stay)... |
| 023602d0 | `screen15_setup_intro_enter` | 4 | thumb | MATCH |  | Role: Screen 15 (setup introduction message): enter animation, TRUE when done. / MATCH: re... |
| 023602d4 | `screen15_setup_intro_init` | 36 | thumb | MATCH |  | Role: Screen 15 (setup introduction message): init callback. / MATCH: recompiled byte-exac... |
| 023602f8 | `guide_fade_out_coef` | 22 | thumb | MATCH |  | Role: Blending coefficient of a fade out. / MATCH: recompiled byte-exact from src/match/ar... |
| 02360310 | `guide_fade_in_coef` | 20 | thumb | MATCH |  | Role: Blending coefficient of a fade in. / MATCH: recompiled byte-exact from src/match/arm... |
| 02360324 | `guide_current_step` | 14 | thumb | MATCH |  | Role: Pointer position and texts of the current step of the setup guide. / MATCH: recompil... |
| 0236033c | `guide_gauge_full` | 18 | thumb | MATCH |  | Role: TRUE when the gauge of a guide step is full. / MATCH: recompiled byte-exact from src... |
| 02360350 | `guide_gauge_start` | 12 | thumb | MATCH |  | Role: Starts the gauge of a guide step. / MATCH: recompiled byte-exact from src/match/arm9... |
| 0236035c | `guide_fill_gauges` | 146 | thumb | MATCH |  | Role: Fills the gauges of the guide; a full gauge shows the value set. / MATCH: recompiled... |
| 023603fc | `guide_draw_gauges` | 150 | thumb | MATCH |  | Role: Draws the gauges of the guide and the values set. / MATCH: recompiled byte-exact fro... |
| 023604a4 | `guide_update_steps` | 552 | thumb | MATCH |  | Role: Settings steps of the guide: moves the pointer, draws the guide. / MATCH: recompiled... |
| 023606e8 | `guide_page_fade_out` | 280 | thumb | MATCH |  | Role: Intro pages of the guide: fade out of a page. / MATCH: recompiled byte-exact from sr... |
| 02360818 | `guide_draw_page` | 94 | thumb | MATCH |  | Role: Intro pages of the guide: labels of the page. / MATCH: recompiled byte-exact from sr... |
| 02360884 | `guide_page_fade_in` | 68 | thumb | MATCH |  | Role: Intro pages of the guide: fade in of a page. / MATCH: recompiled byte-exact from src... |
| 023608d0 | `guide_go_to_step` | 20 | thumb | MATCH |  | Role: Requests a step of the setup guide. / MATCH: recompiled byte-exact from src/match/ar... |
| 023608e8 | `guide_update` | 120 | thumb | MATCH |  | Role: Per-frame update of the setup guide on the main screen. / MATCH: recompiled byte-exa... |
| 02360974 | `guide_complete_step` | 36 | thumb | MATCH |  | Role: Starts the gauge of the current step when going further. / MATCH: recompiled byte-ex... |
| 023609a0 | `guide_start` | 382 | thumb | MATCH |  | Role: Starts the setup guide (mode 0: from the intro pages). / MATCH: recompiled byte-exac... |
| 02360b94 | `melody_set_note_length` | 76 | thumb | MATCH |  | Role: Length of the current note of a voice (swing: long / short). / MATCH: recompiled byt... |
| 02360be4 | `melody_update` | 310 | thumb | MATCH |  | Role: Per frame: next note of each melody voice. / MATCH: recompiled byte-exact from src/m... |
| 02360d24 | `melody_start_requested` | 136 | thumb | MATCH |  | Role: Starts the requested melody on a free voice (or on the oldest one). / MATCH: recompi... |
| 02360db8 | `melody_note_count` | 72 | thumb | MATCH |  | Role: Checks a melody, returns its number of notes (0: not valid). / MATCH: recompiled byt... |
| 02360e00 | `melody_request` | 44 | thumb | MATCH |  | Role: Requests a melody (the default one for type 1). / MATCH: recompiled byte-exact from ... |
| 02360e34 | `melody_make_rests` | 48 | thumb | MATCH |  | Role: Empty melody of rests. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gu... |
| 02360e64 | `melody_init` | 58 | thumb | MATCH |  | Role: Initializes the melody voices. / MATCH: recompiled byte-exact from src/match/arm9gui... |
| 02360eac | `gui_heap_free` | 10 | thumb | MATCH |  | Role: Frees a block of the GUI expanded heap. / MATCH: recompiled byte-exact from src/matc... |
| 02360ec0 | `gui_heap_alloc_aligned` | 14 | thumb | MATCH |  | Role: Allocates an aligned block from the GUI expanded heap. / MATCH: recompiled byte-exac... |
| 02360ed8 | `gui_heap_alloc` | 12 | thumb | MATCH |  | Role: Allocates a block from the GUI expanded heap. / MATCH: recompiled byte-exact from sr... |
| 02360eec | `gui_heap_init` | 32 | thumb | MATCH |  | Role: Creates the GUI expanded heap (main memory 0x02004000-0x02180000). / MATCH: recompil... |
| 02360f18 | `kbd_update_pending` | 62 | thumb | MATCH |  | Role: Character released on the touched key (pen moved away). / MATCH: recompiled byte-exa... |
| 02360f58 | `kbd_play_key_sound` | 98 | thumb | MATCH |  | Role: Sound of a key. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_keybo... |
| 02360fc0 | `kbd_convert_pair` | 74 | thumb | MATCH |  | Role: Converts a character with a pair of conversion lists. / MATCH: recompiled byte-exact... |
| 02361010 | `kbd_draw_nothing` | 2 | thumb | MATCH |  | Role: Draw callback of the keyboard pages without shift keys. / MATCH: recompiled byte-exa... |
| 02361014 | `kbd_update_shift` | 128 | thumb | MATCH |  | Role: Shift keys of the Latin page. / MATCH: recompiled byte-exact from src/match/arm9gui/... |
| 02361098 | `kbd_draw_nothing_2` | 2 | thumb | MATCH |  | Role: Draw callback of the keyboard pages without shift keys. / MATCH: recompiled byte-exa... |
| 0236109c | `kbd_draw_latin` | 36 | thumb | MATCH |  | Role: Draw callback of the Latin page. / MATCH: recompiled byte-exact from src/match/arm9g... |
| 023610c4 | `kbd_draw_kana` | 56 | thumb | MATCH |  | Role: Draw callback of the kana page (hiragana / katakana keys). / MATCH: recompiled byte-... |
| 02361104 | `kbd_select_pictograms` | 12 | thumb | MATCH |  | Role: Selects the pictogram page. / MATCH: recompiled byte-exact from src/match/arm9gui/us... |
| 02361118 | `kbd_select_symbols` | 12 | thumb | MATCH |  | Role: Selects the symbol page. / MATCH: recompiled byte-exact from src/match/arm9gui/user/... |
| 0236112c | `kbd_select_accented` | 12 | thumb | MATCH |  | Role: Selects the accented letter page. / MATCH: recompiled byte-exact from src/match/arm9... |
| 02361140 | `kbd_select_kana` | 16 | thumb | MATCH |  | Role: Selects the kana page. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gu... |
| 02361158 | `kbd_select_latin` | 12 | thumb | MATCH |  | Role: Selects the Latin page. / MATCH: recompiled byte-exact from src/match/arm9gui/user/g... |
| 0236116c | `kbd_find_key_towards` | 348 | thumb | MATCH |  | Role: Next key in a +Control Pad direction. / MATCH: recompiled byte-exact from src/match/... |
| 023612d4 | `kbd_place_cursor` | 86 | thumb | MATCH |  | Role: Puts the cursor on the key at the place of the cursor key. / MATCH: recompiled byte-... |
| 02361334 | `kbd_tint_rect` | 170 | thumb | MATCH |  | Role: Adds a color to the dots of a rectangle of a 4-bit character buffer. / MATCH: recomp... |
| 023613e0 | `kbd_tint_char` | 188 | thumb | MATCH |  | Role: Adds a color to the dots of a part of a character, skipping transparent dots. / MATC... |
| 023614cc | `kbd_press_cursor_key` | 8 | thumb | MATCH |  | Role: A button: presses the key under the cursor. / MATCH: recompiled byte-exact from src/... |
| 023614d8 | `kbd_is_small` | 30 | thumb | MATCH |  | Role: TRUE for a small kana. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gu... |
| 023614fc | `kbd_is_semi_voiced` | 30 | thumb | MATCH |  | Role: TRUE for a semi-voiced kana. / MATCH: recompiled byte-exact from src/match/arm9gui/u... |
| 02361520 | `kbd_is_voiced` | 30 | thumb | MATCH |  | Role: TRUE for a voiced kana. / MATCH: recompiled byte-exact from src/match/arm9gui/user/g... |
| 02361544 | `kbd_next_kana_form` | 112 | thumb | MATCH |  | Role: Next form of a kana (plain, voiced, semi-voiced, small). / MATCH: recompiled byte-ex... |
| 023615bc | `kbd_toggle_small` | 60 | thumb | MATCH |  | Role: Small kana of a character, or its normal form. / MATCH: recompiled byte-exact from s... |
| 02361600 | `kbd_toggle_semi_voiced` | 60 | thumb | MATCH |  | Role: Semi-voiced kana of a character, or its normal form. / MATCH: recompiled byte-exact ... |
| 02361644 | `kbd_toggle_voiced` | 94 | thumb | MATCH |  | Role: Voiced kana of a character, or its normal form. / MATCH: recompiled byte-exact from ... |
| 023616ac | `kbd_get_cursor_corners` | 110 | thumb | MATCH |  | Role: Corners of the cursor key. / MATCH: recompiled byte-exact from src/match/arm9gui/use... |
| 02361728 | `kbd_chr_size` | 4 | thumb | MATCH |  | Role: Size of the keyboard characters. / MATCH: recompiled byte-exact from src/match/arm9g... |
| 02361730 | `kbd_get_chr` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_keyboard.c with mwccarm 1.2/b... |
| 0236174c | `kbd_is_key_touched` | 16 | thumb | MATCH |  | Role: TRUE while a key is touched. / MATCH: recompiled byte-exact from src/match/arm9gui/u... |
| 02361760 | `kbd_key_to_char` | 112 | thumb | MATCH |  | Role: Character of a key (special keys: backspace, enter, space, kana conversions). / MATC... |
| 023617e8 | `kbd_get_char` | 6 | thumb | MATCH |  | Role: Character typed this frame. / MATCH: recompiled byte-exact from src/match/arm9gui/us... |
| 023617f4 | `kbd_update` | 788 | thumb | MATCH |  | Role: Per-frame update of the keyboard: buttons, pad cursor, touch, key repeat. / MATCH: r... |
| 02361b20 | `kbd_get_page` | 6 | thumb | MATCH |  | Role: Page shown on the keyboard. / MATCH: recompiled byte-exact from src/match/arm9gui/us... |
| 02361b2c | `kbd_next_page` | 76 | thumb | MATCH |  | Role: Y button: next keyboard page. / MATCH: recompiled byte-exact from src/match/arm9gui/... |
| 02361b80 | `kbd_select_tab` | 74 | thumb | MATCH |  | Role: Page of a keyboard tab. / MATCH: recompiled byte-exact from src/match/arm9gui/user/g... |
| 02361bd4 | `kbd_show_page` | 112 | thumb | MATCH |  | Role: Shows a keyboard page. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gu... |
| 02361c58 | `kbd_load_palette` | 28 | thumb | MATCH |  | Role: Loads the keyboard palette (favorite color). / MATCH: recompiled byte-exact from src... |
| 02361c7c | `kbd_setup` | 292 | thumb | MATCH |  | Role: Places the keyboard (first time: initializes it). / MATCH: recompiled byte-exact fro... |
| 02361df4 | `kbd_get_pending` | 6 | thumb | MATCH |  | Role: Character released on the touched key. / MATCH: recompiled byte-exact from src/match... |
| 02361e00 | `kbd_build_screen` | 90 | thumb | MATCH |  | Role: Screen of the keyboard (25 x 11 characters). / MATCH: recompiled byte-exact from src... |
| 02361e64 | `kbd_key_held` | 44 | thumb | MATCH |  | Role: TRUE while the pen stays on the touched key. / MATCH: recompiled byte-exact from src... |
| 02361e90 | `kbd_set_release_callback` | 8 | thumb | MATCH |  | Role: Sets the callback of the released characters. / MATCH: recompiled byte-exact from sr... |
| 02361e9c | `kbd_refresh_display` | 282 | thumb | MATCH |  | Role: Characters shown: shift key and touched key highlighted. / MATCH: recompiled byte-ex... |
| 02361fc4 | `kbd_draw_key_chars` | 204 | thumb | PARTIAL |  | Role: Draws the characters of the page on the key pictures. / PARTIAL: src/match/arm9gui/u... |
| 02362098 | `kbd_key_at` | 150 | thumb | MATCH |  | Role: Key at a screen position. / MATCH: recompiled byte-exact from src/match/arm9gui/user... |
| 0236213c | `kbd_first_char_key` | 50 | thumb | MATCH |  | Role: First character key of a page. / MATCH: recompiled byte-exact from src/match/arm9gui... |
| 02362170 | `chat_room_vram_update` | 18 | thumb | MATCH |  | Role: Chat room: transfers the board, the keyboard and the log rows. / MATCH: recompiled b... |
| 02362184 | `chat_room_fade_out_coef` | 22 | thumb | MATCH |  | Role: Blending coefficient of a fade out. / MATCH: recompiled byte-exact from src/match/ar... |
| 0236219c | `chat_room_fade_in_coef` | 20 | thumb | MATCH |  | Role: Blending coefficient of a fade in. / MATCH: recompiled byte-exact from src/match/arm... |
| 023621b0 | `chat_room_run` | 84 | thumb | MATCH |  | Role: Chat room: per frame; TRUE when the user leaves the room. / MATCH: recompiled byte-e... |
| 02362208 | `chat_room_leave` | 160 | thumb | MATCH |  | Role: Chat room: fade back to the room list picture. / MATCH: recompiled byte-exact from s... |
| 023622c0 | `chat_room_enter` | 160 | thumb | MATCH |  | Role: Chat room: fade in from the room list picture. / MATCH: recompiled byte-exact from s... |
| 02362378 | `chat_room_init` | 82 | thumb | MATCH |  | Role: Chat room: entry (board, members, own entry message). / MATCH: recompiled byte-exact... |
| 023623e0 | `rooms_fade_out_coef` | 22 | thumb | MATCH |  | Role: Blending coefficient of a fade out. / MATCH: recompiled byte-exact from src/match/ar... |
| 023623f8 | `rooms_fade_in_coef` | 20 | thumb | MATCH |  | Role: Blending coefficient of a fade in. / MATCH: recompiled byte-exact from src/match/arm... |
| 0236240c | `rooms_draw` | 246 | thumb | MATCH |  | Role: Draws the room list. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_... |
| 02362520 | `rooms_update_bar` | 18 | thumb | MATCH |  | Role: Updates the button bar and the message window. / MATCH: recompiled byte-exact from s... |
| 02362534 | `rooms_input` | 314 | thumb | MATCH |  | Role: Input of the room list or of the pop-up shown. / MATCH: recompiled byte-exact from s... |
| 02362680 | `rooms_bar_join_texts` | 34 | thumb | MATCH |  | Role: Button texts of the room list (join / quit). / MATCH: recompiled byte-exact from src... |
| 023626a4 | `rooms_bar_yes_no_texts` | 34 | thumb | MATCH |  | Role: Button texts of a Yes / No question. / MATCH: recompiled byte-exact from src/match/a... |
| 023626c8 | `rooms_bar_end_texts` | 34 | thumb | MATCH |  | Role: Button texts of the end question. / MATCH: recompiled byte-exact from src/match/arm9... |
| 023626ec | `rooms_list_input` | 426 | thumb | MATCH |  | Role: Input of the room list: pad, L/R, touch, side buttons. / MATCH: recompiled byte-exac... |
| 023628bc | `rooms_check_errors` | 142 | thumb | MATCH |  | Role: Error pop-ups of the wireless state. / MATCH: recompiled byte-exact from src/match/a... |
| 02362950 | `rooms_update_members` | 168 | thumb | MATCH |  | Role: Scans the rooms and updates their member counts and signal icons. / MATCH: recompile... |
| 02362a0c | `rooms_cursor_y` | 6 | thumb | MATCH |  | Role: Y of the smoothed room cursor. / MATCH: recompiled byte-exact from src/match/arm9gui... |
| 02362a14 | `rooms_cursor_step` | 28 | thumb | MATCH |  | Role: Moves the smoothed room cursor towards its target. / MATCH: recompiled byte-exact fr... |
| 02362a30 | `rooms_cursor_set` | 10 | thumb | MATCH |  | Role: Sets the target room of the cursor. / MATCH: recompiled byte-exact from src/match/ar... |
| 02362a40 | `rooms_cursor_reset` | 8 | thumb | MATCH |  | Role: Resets the room cursor. / MATCH: recompiled byte-exact from src/match/arm9gui/user/g... |
| 02362a4c | `chat_rooms_run` | 110 | thumb | MATCH |  | Role: Room list: per frame; returns 2 when a room is entered. / MATCH: recompiled byte-exa... |
| 02362acc | `chat_rooms_leave` | 82 | thumb | MATCH |  | Role: Room list: fade out. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_... |
| 02362b28 | `chat_rooms_enter` | 354 | thumb | MATCH |  | Role: Room list: fade in (title slides down). / MATCH: recompiled byte-exact from src/matc... |
| 02362cbc | `rooms_ask_end` | 10 | thumb | MATCH |  | Role: Asks whether to end PictoChat. / MATCH: recompiled byte-exact from src/match/arm9gui... |
| 02362cd0 | `chat_rooms_init` | 300 | thumb | MATCH |  | Role: Room list: entry (labels, bar, cursor). / MATCH: recompiled byte-exact from src/matc... |
| 02362e48 | `repeat_get_keys` | 36 | thumb | MATCH |  | Role: Keys pressed this frame, or repeated. / MATCH: recompiled byte-exact from src/match/... |
| 02362e70 | `repeat_get_repeated` | 36 | thumb | MATCH |  | Role: Keys repeated this frame. / MATCH: recompiled byte-exact from src/match/arm9gui/user... |
| 02362e98 | `repeat_update` | 74 | thumb | MATCH |  | Role: Per-frame update of the key repeat. / MATCH: recompiled byte-exact from src/match/ar... |
| 02362ee8 | `repeat_set_keys` | 24 | thumb | MATCH |  | Role: Sets the keys that repeat. / MATCH: recompiled byte-exact from src/match/arm9gui/use... |
| 02362f04 | `repeat_counter_fired` | 4 | thumb | MATCH |  | Role: TRUE once a repeat counter fired. / MATCH: recompiled byte-exact from src/match/arm9... |
| 02362f08 | `repeat_counter_is_firing` | 22 | thumb | MATCH |  | Role: TRUE on the frames a repeat counter fires. / MATCH: recompiled byte-exact from src/m... |
| 02362f20 | `repeat_counter_reset` | 8 | thumb | MATCH |  | Role: Resets a repeat counter. / MATCH: recompiled byte-exact from src/match/arm9gui/user/... |
| 02362f28 | `repeat_counter_step` | 40 | thumb | MATCH |  | Role: Advances a repeat counter by one frame. / MATCH: recompiled byte-exact from src/matc... |
| 02362f50 | `repeat_counter_init` | 14 | thumb | MATCH |  | Role: Initializes a repeat counter with a delay and a rate. / MATCH: recompiled byte-exact... |
| 02362f60 | `repeat_counter_init_default` | 16 | thumb | MATCH |  | Role: Initializes a repeat counter with the default delay and rate. / MATCH: recompiled by... |
| 02362f70 | `board_update_idle` | 80 | thumb | MATCH |  | Role: Idle timer of the pen on the drawing area. / MATCH: recompiled byte-exact from src/m... |
| 02362fc4 | `board_last_char` | 34 | thumb | MATCH |  | Role: Last character of the line being written (0 if none). / MATCH: recompiled byte-exact... |
| 02362ff4 | `point_distance` | 58 | thumb | MATCH |  | Role: Distance between two points. / MATCH: recompiled byte-exact from src/match/arm9gui/u... |
| 02363044 | `chat_abs_diff` | 12 | thumb | MATCH |  | Role: Absolute difference of two integers. / MATCH: recompiled byte-exact from src/match/a... |
| 02363050 | `board_in_draw_area` | 50 | thumb | MATCH |  | Role: TRUE for a point of the drawing area (outside the name box). / MATCH: recompiled byt... |
| 02363084 | `board_in_text_area` | 50 | thumb | MATCH |  | Role: TRUE for a point where a dragged character can be dropped. / MATCH: recompiled byte-... |
| 023630b8 | `buffer_is_empty` | 30 | thumb | MATCH |  | Role: TRUE when a buffer is all zero. / MATCH: recompiled byte-exact from src/match/arm9gu... |
| 023630d8 | `board_used_pages` | 186 | thumb | MATCH |  | Role: Used part of a drawing (skips the empty pages at both ends). / MATCH: recompiled byt... |
| 0236319c | `board_drop_char` | 92 | thumb | MATCH |  | Role: Character dropped from the keyboard: starts a new message at that place. / MATCH: re... |
| 023631f8 | `board_type_char` | 74 | thumb | MATCH |  | Role: Character typed on the keyboard (conversions, backspace, new line). / MATCH: recompi... |
| 0236324c | `board_toggle_small` | 46 | thumb | MATCH |  | Role: Converts the last character to / from its small kana. / MATCH: recompiled byte-exact... |
| 0236327c | `board_toggle_semi_voiced` | 46 | thumb | MATCH |  | Role: Converts the last character to / from its semi-voiced kana. / MATCH: recompiled byte... |
| 023632ac | `board_toggle_voiced` | 46 | thumb | MATCH |  | Role: Converts the last character to / from its voiced kana. / MATCH: recompiled byte-exac... |
| 023632dc | `board_add_char` | 178 | thumb | MATCH |  | Role: Adds a character to the message (next line if the line is full). / MATCH: recompiled... |
| 023633a4 | `board_new_line` | 22 | thumb | MATCH |  | Role: New line of the message. / MATCH: recompiled byte-exact from src/match/arm9gui/user/... |
| 023633c0 | `board_start_message` | 82 | thumb | MATCH |  | Role: New message at (x, y). / MATCH: recompiled byte-exact from src/match/arm9gui/user/gu... |
| 02363428 | `board_erase_char` | 208 | thumb | MATCH |  | Role: Erases the last character of the message. / MATCH: recompiled byte-exact from src/ma... |
| 0236350c | `board_cycle_kana` | 54 | thumb | MATCH |  | Role: Next form of the last kana. / MATCH: recompiled byte-exact from src/match/arm9gui/us... |
| 02363544 | `buffer_or` | 56 | thumb | MATCH |  | Role: ORs a buffer into another and flushes it. / MATCH: recompiled byte-exact from src/ma... |
| 0236357c | `board_init_screen` | 62 | thumb | MATCH |  | Role: Screen of sub BG1 (the board characters in order). / MATCH: recompiled byte-exact fr... |
| 023635c4 | `board_set_offsets` | 14 | thumb | MATCH |  | Role: Position of the board on the sub screen. / MATCH: recompiled byte-exact from src/mat... |
| 023635e4 | `board_clear` | 86 | thumb | MATCH |  | Role: Clears the board. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_cha... |
| 0236363c | `board_create` | 182 | thumb | MATCH |  | Role: Creates the board (buffers, canvases, pen). / MATCH: recompiled byte-exact from src/... |
| 02363700 | `board_transfer` | 28 | thumb | MATCH |  | Role: Transfers the board to sub BG1. / MATCH: recompiled byte-exact from src/match/arm9gu... |
| 0236371c | `board_pen_update` | 292 | thumb | MATCH |  | Role: Pen on the board: dots and lines, pen sound. / MATCH: recompiled byte-exact from src... |
| 02363848 | `board_brush_dot` | 142 | thumb | MATCH |  | Role: One brush dot of the current tool and size. / MATCH: recompiled byte-exact from src/... |
| 023638d8 | `board_brush_line` | 172 | thumb | MATCH |  | Role: Line of brush dots. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_c... |
| 02363984 | `board_plot` | 122 | thumb | MATCH |  | Role: One dot of the board (not over the name box). / MATCH: recompiled byte-exact from sr... |
| 02363a00 | `chat_wake` | 4 | thumb | MATCH |  | Role: Wake-up callback of PictoChat: asks whether to end PictoChat. / MATCH: recompiled by... |
| 02363a08 | `chat_sleep` | 60 | thumb | MATCH |  | Role: Sleep callback of PictoChat: back to the room list. / MATCH: recompiled byte-exact f... |
| 02363a5c | `chat_init` | 178 | thumb | MATCH |  | Role: Start-up of PictoChat: heap, sound, sub screen, board, log, wireless. / MATCH: recom... |
| 02363b4c | `chat_is_running` | 16 | thumb | MATCH |  | Role: TRUE while the current mode runs (not fading). / MATCH: recompiled byte-exact from s... |
| 02363b60 | `chat_get_room` | 4 | thumb | MATCH |  | Role: Room chosen (0-3). / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_ch... |
| 02363b68 | `chat_main` | 280 | thumb | MATCH |  | Role: Main loop of PictoChat (does not return). / MATCH: recompiled byte-exact from src/ma... |
| 02363c98 | `log_view_newest` | 14 | thumb | MATCH |  | Role: Puts the view on the newest message. / MATCH: recompiled byte-exact from src/match/a... |
| 02363cb4 | `log_alloc` | 82 | thumb | MATCH |  | Role: Allocates the buffers of the message log. / MATCH: recompiled byte-exact from src/ma... |
| 02363d28 | `log_transfer_rows` | 194 | thumb | MATCH |  | Role: Transfers the visible rows of the log to main BG1 / BG2. / MATCH: recompiled byte-ex... |
| 02363e08 | `log_view_step` | 296 | thumb | MATCH |  | Role: View on the next or previous message of the log. / MATCH: recompiled byte-exact from... |
| 02363f40 | `log_update` | 332 | thumb | MATCH |  | Role: Per frame: smooth scroll, scroll bar, frames and names of the log. / MATCH: recompil... |
| 023640b4 | `log_draw_names` | 260 | thumb | PARTIAL |  | Role: Name labels and frames of the visible messages. / PARTIAL: src/match/arm9gui/user/gu... |
| 023641c8 | `log_first_last_rows` | 50 | thumb | MATCH |  | Role: Oldest and newest rows of the log. / MATCH: recompiled byte-exact from src/match/arm... |
| 02364208 | `log_draw_frames` | 362 | thumb | MATCH |  | Role: Frames of the messages around the view. / MATCH: recompiled byte-exact from src/matc... |
| 02364384 | `log_draw_frame_row` | 98 | thumb | MATCH |  | Role: Frame cell of a log row. / MATCH: recompiled byte-exact from src/match/arm9gui/user/... |
| 023643f4 | `log_keep_tail_visible` | 126 | thumb | MATCH |  | Role: Keeps the newest message visible. / MATCH: recompiled byte-exact from src/match/arm9... |
| 0236447c | `log_tail_rows` | 150 | thumb | MATCH |  | Role: Rows of the messages before the tail. / MATCH: recompiled byte-exact from src/match/... |
| 02364524 | `log_view_rows` | 106 | thumb | MATCH |  | Role: Rows at the top and bottom of the view. / MATCH: recompiled byte-exact from src/matc... |
| 0236459c | `log_message_visible` | 102 | thumb | MATCH |  | Role: TRUE when a message ending at a row is visible. / MATCH: recompiled byte-exact from ... |
| 0236460c | `log_copy_top_message` | 128 | thumb | MATCH |  | Role: Copies the message at the top of the view into a drawing. / MATCH: recompiled byte-e... |
| 0236469c | `log_add_message` | 54 | thumb | MATCH |  | Role: Adds a message to the log. / MATCH: recompiled byte-exact from src/match/arm9gui/use... |
| 023646d4 | `log_advance_head` | 72 | thumb | MATCH |  | Role: Moves the head of the log after a new message. / MATCH: recompiled byte-exact from s... |
| 02364730 | `log_rows_since_oldest` | 22 | thumb | MATCH |  | Role: Rows from a row back to the oldest one. / MATCH: recompiled byte-exact from src/matc... |
| 02364754 | `log_free_oldest` | 300 | thumb | MATCH |  | Role: Frees the oldest rows when the log is full. / MATCH: recompiled byte-exact from src/... |
| 023648a0 | `log_erase_message` | 142 | thumb | MATCH |  | Role: Erases the message at a row. / MATCH: recompiled byte-exact from src/match/arm9gui/u... |
| 02364940 | `log_message_rows` | 84 | thumb | MATCH |  | Role: Rows of the message at a row. / MATCH: recompiled byte-exact from src/match/arm9gui/... |
| 02364998 | `log_set_entries` | 154 | thumb | MATCH |  | Role: Entries of a new message after the head. / MATCH: recompiled byte-exact from src/mat... |
| 02364a40 | `log_set_screen_rows` | 288 | thumb | MATCH |  | Role: Screen rows of a new message (frame, sender palette). / MATCH: recompiled byte-exact... |
| 02364b88 | `log_copy_chars` | 86 | thumb | MATCH |  | Role: Copies the characters of a new message after the head. / MATCH: recompiled byte-exac... |
| 02364bec | `log_prev_row` | 12 | thumb | MATCH |  | Role: Previous row of the log ring. / MATCH: recompiled byte-exact from src/match/arm9gui/... |
| 02364bfc | `log_next_row` | 12 | thumb | MATCH |  | Role: Next row of the log ring. / MATCH: recompiled byte-exact from src/match/arm9gui/user... |
| 02364c0c | `log_wrap_row` | 28 | thumb | MATCH |  | Role: Row number wrapped into the log ring. / MATCH: recompiled byte-exact from src/match/... |
| 02364c2c | `log_unwrap_row` | 26 | thumb | MATCH |  | Role: Row number counted from the oldest row. / MATCH: recompiled byte-exact from src/matc... |
| 02364c58 | `log_bar_pos` | 6 | thumb | MATCH |  | Role: Position of the scroll bar knob. / MATCH: recompiled byte-exact from src/match/arm9g... |
| 02364c64 | `log_bar_update` | 26 | thumb | MATCH |  | Role: Moves the scroll bar knob towards its target. / MATCH: recompiled byte-exact from sr... |
| 02364c84 | `log_bar_reset` | 10 | thumb | MATCH |  | Role: Puts the scroll bar knob out. / MATCH: recompiled byte-exact from src/match/arm9gui/... |
| 02364c94 | `log_draw_rainbow_text` | 230 | thumb | MATCH |  | Role: Draws a text with a rainbow first line. / MATCH: recompiled byte-exact from src/matc... |
| 02364d84 | `log_add_system_message` | 410 | thumb | MATCH |  | Role: Adds a system message to the log (join, leave, rainbow, plain). / MATCH: recompiled ... |
| 02364f44 | `log_bar_out` | 8 | thumb | MATCH |  | Role: Slides the scroll bar knob out. / MATCH: recompiled byte-exact from src/match/arm9gu... |
| 02364f50 | `log_bar_in` | 8 | thumb | MATCH |  | Role: Slides the scroll bar knob in. / MATCH: recompiled byte-exact from src/match/arm9gui... |
| 02364f5c | `log_init_screen` | 688 | thumb | PARTIAL |  | Role: Main screen of the chat room: BGs, palettes, screens, empty log. / PARTIAL: src/matc... |
| 023652ec | `name_cache_free_entry` | 40 | thumb | MATCH |  | Role: Free entry of the name label cache (the first one if none). / MATCH: recompiled byte... |
| 02365314 | `name_cache_find` | 88 | thumb | MATCH |  | Role: Entry of a name in the cache (new label if not cached). / MATCH: recompiled byte-exa... |
| 0236536c | `name_cache_release_unused` | 70 | thumb | MATCH |  | Role: Frees the cache entries not drawn this frame. / MATCH: recompiled byte-exact from sr... |
| 023653b8 | `name_cache_get_label` | 28 | thumb | MATCH |  | Role: Label of a name, marked drawn. / MATCH: recompiled byte-exact from src/match/arm9gui... |
| 023653d8 | `name_cache_begin_frame` | 32 | thumb | MATCH |  | Role: Start of frame of the name label cache. / MATCH: recompiled byte-exact from src/matc... |
| 023653fc | `name_cache_init` | 60 | thumb | MATCH |  | Role: Creates the name label cache. / MATCH: recompiled byte-exact from src/match/arm9gui/... |
| 02365444 | `members_layout_shortened` | 204 | thumb | MATCH |  | Role: Member bar: equal places, names shortened to fit. / MATCH: recompiled byte-exact fro... |
| 02365520 | `members_layout_full` | 110 | thumb | MATCH |  | Role: Member bar: full names from an x. / MATCH: recompiled byte-exact from src/match/arm9... |
| 0236559c | `members_layout` | 76 | thumb | MATCH |  | Role: Lays out the member bar. / MATCH: recompiled byte-exact from src/match/arm9gui/user/... |
| 023655f0 | `members_at` | 60 | thumb | MATCH |  | Role: Member of the member bar at an x. / MATCH: recompiled byte-exact from src/match/arm9... |
| 02365634 | `members_draw` | 272 | thumb | MATCH |  | Role: Draws the member bar. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui... |
| 02365754 | `members_refresh` | 96 | thumb | MATCH |  | Role: Members of the room into the member bar. / MATCH: recompiled byte-exact from src/mat... |
| 023657bc | `members_init` | 62 | thumb | MATCH |  | Role: Creates the member bar. / MATCH: recompiled byte-exact from src/match/arm9gui/user/g... |
| 0236580c | `chat_play_melody` | 28 | thumb | MATCH |  | Role: Plays the melody of a message. / MATCH: recompiled byte-exact from src/match/arm9gui... |
| 0236582c | `pen_sound_update` | 98 | thumb | MATCH |  | Role: Pen sound at a speed. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui... |
| 02365898 | `pen_sound_stop` | 8 | thumb | MATCH |  | Role: Pen up: stops the pen sound. / MATCH: recompiled byte-exact from src/match/arm9gui/u... |
| 023658a8 | `pen_sound_start` | 46 | thumb | MATCH |  | Role: Pen down: starts the pen or eraser sound. / MATCH: recompiled byte-exact from src/ma... |
| 023658dc | `chat_sound_update` | 18 | thumb | MATCH |  | Role: Per-frame update of the sound and the melodies. / MATCH: recompiled byte-exact from ... |
| 023658f0 | `chat_sound_init` | 44 | thumb | MATCH |  | Role: Creates the melody voices and the pen sound. / MATCH: recompiled byte-exact from src... |
| 02365924 | `member_pltt` | 10 | thumb | MATCH |  | Role: Palette of a member color. / MATCH: recompiled byte-exact from src/match/arm9gui/use... |
| 02365934 | `member_load_pltt` | 54 | thumb | MATCH |  | Role: Loads the OBJ palettes of a member color. / MATCH: recompiled byte-exact from src/ma... |
| 02365974 | `chat_dim_outside_window` | 110 | thumb | MATCH |  | Role: Dims the sub screen outside the OBJ window (pop-ups). / MATCH: recompiled byte-exact... |
| 02365a04 | `room_open_member_message` | 42 | thumb | MATCH |  | Role: Member touched in the member bar: shows its message. / MATCH: recompiled byte-exact ... |
| 02365a34 | `room_update_popups` | 68 | thumb | MATCH |  | Role: Opens / closes the pop-ups of the chat room. / MATCH: recompiled byte-exact from src... |
| 02365a88 | `room_close_error` | 38 | thumb | MATCH |  | Role: Closes the error pop-up. / MATCH: recompiled byte-exact from src/match/arm9gui/user/... |
| 02365ab8 | `room_error_input` | 184 | thumb | MATCH |  | Role: Error pop-up: OK button. / MATCH: recompiled byte-exact from src/match/arm9gui/user/... |
| 02365b84 | `room_open_error` | 266 | thumb | MATCH |  | Role: Opens the error pop-up (text of the wireless error). / MATCH: recompiled byte-exact ... |
| 02365ca8 | `room_close_member` | 64 | thumb | MATCH |  | Role: Closes the member pop-up. / MATCH: recompiled byte-exact from src/match/arm9gui/user... |
| 02365cf4 | `room_member_input` | 144 | thumb | MATCH |  | Role: Member pop-up: OK button. / MATCH: recompiled byte-exact from src/match/arm9gui/user... |
| 02365d98 | `room_open_member` | 304 | thumb | MATCH |  | Role: Opens the member pop-up (two lines of its message). / MATCH: recompiled byte-exact f... |
| 02365ee8 | `room_transfer_chars` | 34 | thumb | MATCH |  | Role: Transfers the board and the keyboard characters. / MATCH: recompiled byte-exact from... |
| 02365f10 | `room_update` | 208 | thumb | MATCH |  | Role: Per-frame update of the chat room. / MATCH: recompiled byte-exact from src/match/arm... |
| 02365fe8 | `room_draw_buttons` | 838 | thumb | MATCH |  | Role: Draws the keyboard cursor, the dragged character and the buttons. / MATCH: recompile... |
| 02366348 | `room_button_cell` | 94 | thumb | MATCH |  | Role: Cell variant of a button (normal, pressed, pen out). / MATCH: recompiled byte-exact ... |
| 023663b0 | `room_draw_own_name` | 118 | thumb | MATCH |  | Role: Draws the own name box. / MATCH: recompiled byte-exact from src/match/arm9gui/user/g... |
| 02366438 | `room_input` | 804 | thumb | MATCH |  | Role: Input of the chat room: buttons, pad, L/R, SELECT, START. / MATCH: recompiled byte-e... |
| 02366800 | `room_scroll_down_jump` | 74 | thumb | MATCH |  | Role: Log down by one message, jumping. / MATCH: recompiled byte-exact from src/match/arm9... |
| 02366850 | `room_scroll_down` | 74 | thumb | MATCH |  | Role: Log down by one message. / MATCH: recompiled byte-exact from src/match/arm9gui/user/... |
| 023668a0 | `room_scroll_up_jump` | 76 | thumb | MATCH |  | Role: Log up by one message, jumping. / MATCH: recompiled byte-exact from src/match/arm9gu... |
| 023668f0 | `room_scroll_up` | 76 | thumb | MATCH |  | Role: Log up by one message. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gu... |
| 02366940 | `room_pen_big` | 24 | thumb | MATCH |  | Role: Big pen button. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_chat_... |
| 0236695c | `room_pen_small` | 20 | thumb | MATCH |  | Role: Small pen button. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_cha... |
| 02366974 | `room_tool_eraser` | 24 | thumb | MATCH |  | Role: Eraser button. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_chat_r... |
| 02366990 | `room_tool_pen` | 24 | thumb | MATCH |  | Role: Pen button. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_chat_room... |
| 023669ac | `room_clear` | 56 | thumb | MATCH |  | Role: Clear button. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_chat_ro... |
| 023669e4 | `room_copy` | 42 | thumb | MATCH |  | Role: Copy button (message at the top of the log). / MATCH: recompiled byte-exact from src... |
| 02366a10 | `room_send` | 104 | thumb | MATCH |  | Role: Send button. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_chat_roo... |
| 02366a78 | `room_init_board` | 140 | thumb | MATCH |  | Role: Entry of the chat room: board, keyboard, sub BG2 / BG3. / MATCH: recompiled byte-exa... |
| 02366b2c | `room_init` | 268 | thumb | MATCH |  | Role: Creation of the chat room: sub screen, labels, member bar. / MATCH: recompiled byte-... |
| 02366c8c | `room_own_name_width` | 34 | thumb | MATCH |  | Role: Width of the own name box. / MATCH: recompiled byte-exact from src/match/arm9gui/use... |
| 02366cb4 | `room_exit_requested` | 16 | thumb | MATCH |  | Role: TRUE when the user left the room. / MATCH: recompiled byte-exact from src/match/arm9... |
| 02366cc8 | `net_update_join` | 56 | thumb | MATCH |  | Role: Own join state. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_chat_... |
| 02366d04 | `net_in_room` | 32 | thumb | MATCH |  | Role: TRUE while connected to a room. / MATCH: recompiled byte-exact from src/match/arm9gu... |
| 02366d24 | `net_find_peer` | 58 | thumb | MATCH |  | Role: Member with a MAC address. / MATCH: recompiled byte-exact from src/match/arm9gui/use... |
| 02366d64 | `net_free_peer` | 36 | thumb | MATCH |  | Role: Free member entry. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_ch... |
| 02366d8c | `net_remove_lost_peers` | 114 | thumb | MATCH |  | Role: Removes the members no longer connected. / MATCH: recompiled byte-exact from src/mat... |
| 02366e08 | `net_send_info_to_new` | 52 | thumb | MATCH |  | Role: Sends our info to the new members. / MATCH: recompiled byte-exact from src/match/arm... |
| 02366e40 | `net_send_join` | 34 | thumb | MATCH |  | Role: Sends the join packet. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gu... |
| 02366e68 | `net_peer_info` | 190 | thumb | MATCH |  | Role: Member info received (new member: entry message, birthday greeting). / MATCH: recomp... |
| 02366f28 | `net_peer_left` | 76 | thumb | MATCH |  | Role: Member left: leave message. / MATCH: recompiled byte-exact from src/match/arm9gui/us... |
| 02366f74 | `net_same_mac` | 26 | thumb | MATCH |  | Role: TRUE for the same MAC address. / MATCH: recompiled byte-exact from src/match/arm9gui... |
| 02366f90 | `net_packet_header` | 26 | thumb | MATCH |  | Role: Header of a packet. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_c... |
| 02366fac | `net_recv_callback` | 44 | thumb | MATCH |  | Role: Data received. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_chat_n... |
| 02366fe4 | `net_send_info` | 140 | thumb | MATCH |  | Role: Sends our info (join or answer). / MATCH: recompiled byte-exact from src/match/arm9g... |
| 0236707c | `net_handle_packet` | 80 | thumb | MATCH |  | Role: Handles the packet received. / MATCH: recompiled byte-exact from src/match/arm9gui/u... |
| 023670d4 | `net_recv_message` | 94 | thumb | MATCH |  | Role: Message received: melody, then the drawing into the log. / MATCH: recompiled byte-ex... |
| 0236713c | `net_recv_info` | 30 | thumb | MATCH |  | Role: Info of a member already there. / MATCH: recompiled byte-exact from src/match/arm9gu... |
| 02367164 | `net_recv_join` | 30 | thumb | MATCH |  | Role: Join of a member. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_cha... |
| 0236718c | `net_own_entry_message` | 84 | thumb | MATCH |  | Role: Own entry message (and own birthday greeting). / MATCH: recompiled byte-exact from s... |
| 023671e4 | `net_peer_info_of` | 36 | thumb | MATCH |  | Role: Info of a member (not ours). / MATCH: recompiled byte-exact from src/match/arm9gui/u... |
| 02367208 | `net_get_peer` | 10 | thumb | MATCH |  | Role: Member entry i. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_chat_... |
| 02367218 | `net_link_icon` | 46 | thumb | MATCH |  | Role: Icon of a link level. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui... |
| 02367254 | `net_request_join` | 8 | thumb | MATCH |  | Role: Join request. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_chat_ne... |
| 02367260 | `net_can_send` | 78 | thumb | MATCH |  | Role: TRUE when a message can be sent. / MATCH: recompiled byte-exact from src/match/arm9g... |
| 023672b0 | `net_send_drawing` | 196 | thumb | MATCH |  | Role: Sends a drawing (melody chosen with L + pad). / MATCH: recompiled byte-exact from sr... |
| 02367394 | `net_error` | 38 | thumb | MATCH |  | Role: Error of the wireless state (1 room error, 2 fatal). / MATCH: recompiled byte-exact ... |
| 023673bc | `net_update` | 34 | thumb | MATCH |  | Role: Per-frame update of the chat network layer. / MATCH: recompiled byte-exact from src/... |
| 023673e0 | `net_reset` | 42 | thumb | MATCH |  | Role: Leaves (optionally) and forgets the members. / MATCH: recompiled byte-exact from src... |
| 0236741c | `net_init` | 48 | thumb | MATCH |  | Role: Creates the chat network layer. / MATCH: recompiled byte-exact from src/match/arm9gu... |
| 02367468 | `net_format_text` | 106 | thumb | MATCH |  | Role: System message text (name and room letter inserted). / MATCH: recompiled byte-exact ... |
| 023674e0 | `net_text_room_full` | 18 | thumb | MATCH |  | Role: Text of the room full error. / MATCH: recompiled byte-exact from src/match/arm9gui/u... |
| 023674f4 | `net_text_birthday` | 20 | thumb | MATCH |  | Role: Text of the birthday greeting. / MATCH: recompiled byte-exact from src/match/arm9gui... |
| 02367508 | `net_text_left` | 16 | thumb | MATCH |  | Role: Text of a member leaving. / MATCH: recompiled byte-exact from src/match/arm9gui/user... |
| 02367518 | `net_text_entered` | 16 | thumb | MATCH |  | Role: Text of a member entering. / MATCH: recompiled byte-exact from src/match/arm9gui/use... |
| 02367528 | `dl_dots_update` | 88 | thumb | MATCH |  | Role: Waiting animation of the searching message. / MATCH: recompiled byte-exact from src/... |
| 02367588 | `dl_signal_level` | 102 | thumb | MATCH |  | Role: Signal level of the selected game, or of the link once connected. / MATCH: recompile... |
| 02367604 | `dl_main` | 344 | thumb | MATCH |  | Role: Main loop of DS Download Play (until the user quits). / MATCH: recompiled byte-exact... |
| 02367768 | `dl_init` | 380 | thumb | MATCH |  | Role: Start of DS Download Play (interrupts, sub screen, labels, wireless). / MATCH: recom... |
| 02367968 | `dl_fill_user_info` | 56 | thumb | MATCH |  | Role: Our user info sent to the parent (name, favorite color). / MATCH: recompiled byte-ex... |
| 023679a8 | `dl_draw` | 116 | thumb | MATCH |  | Role: Draws the sub screen of DS Download Play (dots, game list, download icon). / MATCH: ... |
| 02367a30 | `dl_vblank` | 46 | thumb | MATCH |  | Role: V-blank interrupt of DS Download Play. / MATCH: recompiled byte-exact from src/match... |
| 02367a70 | `dl_wake` | 2 | thumb | MATCH |  | Role: Wake-up callback of DS Download Play (nothing). / MATCH: recompiled byte-exact from ... |
| 02367a74 | `dl_sleep` | 150 | thumb | MATCH |  | Role: Sleep callback of DS Download Play: back to the start of the application. / MATCH: r... |
| 02367b20 | `event_queue_peek` | 22 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02367b40 | `event_queue_dequeue` | 62 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02367b88 | `queue_event` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02367bd4 | `event_queue_reset` | 30 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02367bf8 | `gamelist_choose` | 136 | thumb | MATCH |  | Role: Touch / OK button on the game list: TRUE when a game is chosen. / MATCH: recompiled ... |
| 02367ca0 | `gamelist_selected_game` | 28 | thumb | MATCH |  | Role: Game of the selected row (-1 if none). / MATCH: recompiled byte-exact from src/match... |
| 02367cc0 | `gamelist_draw` | 328 | thumb | MATCH |  | Role: Draws the game list (cursor, scroll arrows, icons, frames, labels). / MATCH: recompi... |
| 02367e3c | `gamelist_update` | 58 | thumb | MATCH |  | Role: Per frame: game list update (idle, scrolling or removing). / MATCH: recompiled byte-... |
| 02367e7c | `gamelist_move_cursor` | 44 | thumb | MATCH |  | Role: Moves the scroll arrows and the cursor of the game list. / MATCH: recompiled byte-ex... |
| 02367ebc | `gamelist_unlink` | 86 | thumb | MATCH |  | Role: Removes a node from the game list. / MATCH: recompiled byte-exact from src/match/arm... |
| 02367f18 | `gamelist_append` | 54 | thumb | MATCH |  | Role: Appends a node to the game list. / MATCH: recompiled byte-exact from src/match/arm9g... |
| 02367f54 | `gamelist_clear_node` | 36 | thumb | MATCH |  | Role: Clears a node of the game list. / MATCH: recompiled byte-exact from src/match/arm9gu... |
| 02367f7c | `gamelist_remove_all` | 36 | thumb | MATCH |  | Role: Starts fading out the whole game list. / MATCH: recompiled byte-exact from src/match... |
| 02367fb0 | `gamelist_empty` | 86 | thumb | MATCH |  | Role: Empties the game list. / MATCH: recompiled byte-exact from src/match/arm9gui/user/gu... |
| 02368028 | `gamelist_init` | 118 | thumb | MATCH |  | Role: Creates the game list (labels and OBJ characters of the 4 views). / MATCH: recompile... |
| 023680c0 | `gamelist_reset_ui` | 46 | thumb | MATCH |  | Role: Arrows, cursor and touch rectangles back to their start. / MATCH: recompiled byte-ex... |
| 02368104 | `gamelist_vblank` | 70 | thumb | MATCH |  | Role: V-blank: transfers the icons of the views just filled. / MATCH: recompiled byte-exac... |
| 0236815c | `gamelist_remove_step` | 104 | thumb | MATCH |  | Role: Fade out of the removed games, then removes them from the list. / MATCH: recompiled ... |
| 023681d4 | `gamelist_scroll_step` | 128 | thumb | MATCH |  | Role: Scroll animation of the game list, then frees the hidden views. / MATCH: recompiled ... |
| 02368264 | `gamelist_idle` | 374 | thumb | MATCH |  | Role: Idle game list: new and lost games, pad and scroll arrows. / MATCH: recompiled byte-... |
| 02368404 | `gamelist_place_rows` | 188 | thumb | MATCH |  | Role: Target positions of the rows after a change (TRUE if a row moves). / MATCH: recompil... |
| 023684d8 | `gamelist_add_game` | 68 | thumb | MATCH |  | Role: Adds a received game to the list. / MATCH: recompiled byte-exact from src/match/arm9... |
| 02368524 | `gamelist_show_row` | 202 | thumb | MATCH |  | Role: Gives a free view to a row coming into sight. / MATCH: recompiled byte-exact from sr... |
| 0236861c | `gamelist_update_players` | 92 | thumb | MATCH |  | Role: Players / maximum label of each game shown. / MATCH: recompiled byte-exact from src/... |
| 02368688 | `gamelist_number_rows` | 20 | thumb | MATCH |  | Role: Row numbers of the game list. / MATCH: recompiled byte-exact from src/match/arm9gui/... |
| 023686a0 | `gamelist_keep_selection` | 32 | thumb | MATCH |  | Role: Keeps the selection in the rows shown. / MATCH: recompiled byte-exact from src/match... |
| 023686c8 | `gamelist_keep_top` | 32 | thumb | MATCH |  | Role: Keeps the top row so that the selection is shown. / MATCH: recompiled byte-exact fro... |
| 023686f0 | `gamelist_node_at` | 22 | thumb | MATCH |  | Role: Node of a row of the game list. / MATCH: recompiled byte-exact from src/match/arm9gu... |
| 0236870c | `gamelist_cursor_step` | 46 | thumb | MATCH |  | Role: Moves the game list cursor towards its row. / MATCH: recompiled byte-exact from src/... |
| 0236873c | `gamelist_cursor_reset` | 6 | thumb | MATCH |  | Role: Puts the game list cursor out of the list. / MATCH: recompiled byte-exact from src/m... |
| 02368744 | `gamelist_arrows_step` | 80 | thumb | MATCH |  | Role: Moves the scroll arrows towards their positions. / MATCH: recompiled byte-exact from... |
| 02368794 | `gamelist_arrows_reset` | 12 | thumb | MATCH |  | Role: Puts the scroll arrows out. / MATCH: recompiled byte-exact from src/match/arm9gui/us... |
| 023687a0 | `dl_change_state` | 638 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368a70 | `dl_state_power_confirm` | 90 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368ad8 | `dl_state_lid_closed` | 88 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368b38 | `dl_state_power_off` | 58 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368b80 | `dl_state_quit_confirm` | 150 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368c28 | `dl_state_error` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368c68 | `dl_state_boot` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368c98 | `dl_state_boot_wait` | 42 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368cd0 | `dl_state_fade_out` | 136 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368d84 | `dl_state_wait_boot` | 106 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368dfc | `dl_state_download_done` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368e08 | `dl_state_download` | 120 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368ea0 | `dl_state_request` | 136 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368f48 | `dl_state_connect` | 120 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02368fe0 | `dl_state_confirm` | 144 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 0236907c | `dl_state_game_list` | 144 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02369114 | `dl_state_search` | 92 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02369178 | `dl_state_wait_init` | 58 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 023691c0 | `dl_state_start_child` | 114 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02369260 | `dl_state_fade_in` | 96 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 023692dc | `dl_boot_brightness_step` | 120 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02369360 | `dl_cancel` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02369374 | `dl_end_child` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 023693bc | `dl_child_state_callback` | 164 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_dlplay.c with mwccarm 1.2/bas... |
| 02369488 | `wm_is_error` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236949c | `wm_set_state_unless_fatal` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 023694ac | `wm_set_state` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 023694bc | `wm_end_reset` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 023694c8 | `wm_reset_callback` | 96 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369538 | `wm_reset` | 66 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369580 | `wm_end_callback` | 64 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 023695c4 | `wm_end` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 023695ec | `wm_initialize_callback` | 70 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369638 | `wm_initialize` | 48 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369674 | `wm_room_member_count` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369698 | `wm_room_signal_level` | 44 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 023696cc | `wm_get_link_level` | 114 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369748 | `wm_get_mac_address` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369768 | `wm_get_status` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236978c | `wm_get_state` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369798 | `wm_wait_idle` | 152 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236983c | `wm_reset_to_idle` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236985c | `wm_release` | 38 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369890 | `wm_reset_to_stop` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 023698b8 | `wm_reset_to_end` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 023698e0 | `wm_handle_pending_reset` | 80 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369938 | `wm_restart` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369958 | `wm_shutdown` | 48 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369988 | `wm_request_reset` | 72 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 023699d8 | `wm_init` | 98 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369a58 | `wm_idle_callback` | 96 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369ac8 | `wm_end_scan` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369af0 | `wm_scan_callback` | 126 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369b84 | `wm_start_scan` | 42 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369bb8 | `wm_find_room_parent` | 84 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369c14 | `wm_accept_parent` | 86 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369c74 | `wm_connect_best_parent` | 126 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369d04 | `wm_join_found_host` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369d28 | `wm_found_alarm` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369d30 | `wm_parent_found` | 168 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369e04 | `wm_set_scan_param` | 40 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369e3c | `wm_stop_scan` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369e5c | `wm_scan_next` | 66 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369eac | `wm_scan_alarm` | 22 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libcard/card_common.c with mwccarm ... |
| 02369ec8 | `wm_start_search` | 138 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369f80 | `wm_get_room` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 02369f8c | `wm_select_room` | 110 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a000 | `wm_set_channel` | 30 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a024 | `wm_set_parent_filter` | 22 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a040 | `wm_free_scan` | 116 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a0e4 | `wm_alloc_scan` | 132 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a190 | `wm_rejoin_callback` | 86 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a1fc | `wm_reform_callback` | 158 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a2c4 | `wm_get_mac_rank` | 58 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a310 | `wm_end_mp_callback` | 74 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a364 | `wm_end_mp` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a38c | `wm_mp_callback` | 174 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a450 | `wm_start_mp` | 86 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a4c4 | `wm_game_info_callback` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a500 | `wm_set_game_info` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a548 | `wm_disconnect_callback` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a588 | `wm_disconnect` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a5b0 | `wm_connect_callback` | 192 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a690 | `wm_start_connect` | 38 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a6bc | `wm_leave_callback` | 134 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a768 | `wm_end_parent` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a788 | `wm_parent_callback` | 148 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a820 | `wm_start_parent` | 40 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a850 | `wm_parent_param_callback` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a870 | `wm_set_parent_param` | 38 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a8a0 | `wm_check_leaving` | 52 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a8dc | `wm_recv_mac_table` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a91c | `wm_child_port_recv` | 58 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a958 | `wm_child_disconnected` | 52 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a998 | `wm_connect_beacon_lost` | 2 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a99c | `wm_child_connected` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a9bc | `wm_connect_started` | 2 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a9c0 | `wm_recv_hello` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236a9e4 | `wm_parent_port_recv` | 52 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236aa18 | `wm_member_left` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236aa6c | `wm_member_joined` | 94 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236aae4 | `wm_beacon_sent` | 118 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236ab78 | `wm_parent_started` | 86 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236ac00 | `wm_cancel_alone_alarm` | 30 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236ac28 | `wm_alone_alarm` | 44 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236ac5c | `wm_port_callback` | 84 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236acb4 | `wm_clear_mac_table` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236acf8 | `wm_dump_mac_table` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236ad0c | `wm_reform_alarm` | 92 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236ad7c | `wm_is_former_member` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236adb4 | `wm_send_close` | 80 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236ae1c | `wm_table_sent` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236ae40 | `wm_send_mac_table` | 110 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236aed4 | `wm_send_hello` | 80 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236af38 | `wm_set_member_mac` | 356 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b0a8 | `wm_connect_parent` | 42 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b0d8 | `wm_open_room` | 40 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b104 | `wm_init_parent_param` | 140 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b1ac | `wm_set_room_info` | 82 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b214 | `wm_set_parent_channel` | 30 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b238 | `wm_get_mac_table` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b240 | `wm_get_aid` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b24c | `wm_random` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b268 | `wm_leave_room` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b2c0 | `wm_stop` | 86 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b328 | `wm_enter_room` | 184 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b414 | `wm_free_mp` | 86 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b484 | `wm_alloc_mp` | 136 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b544 | `wm_reset_mp` | 146 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b61c | `wm_parents_restart_timeouts` | 104 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b68c | `wm_parents_clear` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b6c0 | `wm_parents_cancel_timeouts` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b6cc | `wm_parents_get` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b6e0 | `wm_parents_count` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b6e4 | `wm_parent_timeout` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b708 | `wm_parents_add` | 554 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b93c | `wm_parents_free` | 44 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b96c | `wm_parents_init` | 110 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b9e0 | `xfer_queue_reset` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236b9e8 | `xfer_queue_empty` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236ba0c | `xfer_queue_get` | 84 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236ba60 | `xfer_queue_put` | 102 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236bac8 | `xfer_queue_free` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236bae8 | `xfer_queue_init` | 42 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236bb18 | `xfer_sent_callback` | 288 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236bc70 | `xfer_send_data_chunk` | 186 | thumb | PARTIAL |  | PARTIAL: src/match/arm9gui/user/gui_wm.c, 1 bytes differ; same behaviour (tools/match/emuc... |
| 0236bd4c | `xfer_send_done` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236bd9c | `xfer_grant_next` | 264 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236becc | `xfer_send_request` | 134 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236bf70 | `xfer_data_port_callback` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236bfa8 | `xfer_member_left` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c004 | `xfer_recv_data` | 242 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c124 | `xfer_ctrl_port_callback` | 142 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c1b4 | `xfer_recv_done` | 98 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c23c | `xfer_recv_grant` | 80 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c29c | `xfer_recv_request` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c2e0 | `xfer_reset` | 80 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c35c | `xfer_set_recv_callback` | 22 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c378 | `xfer_send` | 78 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c3dc | `xfer_can_send` | 44 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c40c | `xfer_free` | 86 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c480 | `xfer_alloc` | 146 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c558 | `mp_send_callback` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c594 | `mp_send_next` | 80 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c5f0 | `mp_send` | 128 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c678 | `mp_send_idle` | 38 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c6a8 | `mp_send_reset` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c6c0 | `mp_send_free` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c6d0 | `mp_send_init` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_wm.c with mwccarm 1.2/base -o... |
| 0236c6ec | `gui_pxi_init` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_rtc.c with mwccarm 1.2/base -... |
| 0236c6f4 | `dl_boot_downloaded` | 42 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_rtc.c with mwccarm 1.2/base -... |
| 0236c72c | `rtc_is_leap_year` | 22 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_rtc.c with mwccarm 1.2/base -... |
| 0236c744 | `rtc_days_in_month` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_rtc.c with mwccarm 1.2/base -... |
| 0236c778 | `rtc_to_seconds` | 102 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_rtc.c with mwccarm 1.2/base -... |
| 0236c7e8 | `rtc_offset_for` | 102 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_rtc.c with mwccarm 1.2/base -... |
| 0236c85c | `settings_clear_owner` | 82 | thumb | MATCH |  | Role: Clears the owner info (birthday 1/1) and its input flags. / MATCH: recompiled byte-e... |
| 0236c8c0 | `acsign_compare` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign.c with mwccarm 1.2/bas... |
| 0236c8f8 | `acsign_digest` | 210 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign.c with mwccarm 1.2/bas... |
| 0236c9d0 | `acsign_decrypt` | 284 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign.c with mwccarm 1.2/bas... |
| 0236caf4 | `ParseSignHash` | 258 | thumb | MATCH | sdk/libcrypto_ossl/sign.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/sign.c with mwccarm... |
| 0236cbf8 | `ASN1Skip` | 158 | thumb | MATCH | sdk/libcrypto_ossl/sign.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/sign.c with mwccarm... |
| 0236cc98 | `acsign_unpad` | 128 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign.c with mwccarm 1.2/bas... |
| 0236cd18 | `BN_mod_exp_mont` | 1252 | thumb | PARTIAL |  | PARTIAL: src/match/arm9gui/user/gui_acsign_bn.c, 2 bytes differ; same behaviour (tools/mat... |
| 0236d1fc | `BN_mod_exp_recp` | 578 | thumb | MATCH | sdk/libcrypto_ossl/bn_exp.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_exp.c with mwcca... |
| 0236d444 | `bn_div_words` | 300 | thumb | MATCH | sdk/libcrypto_ossl/bn_asm.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_asm.c with mwcca... |
| 0236d578 | `BN_reciprocal` | 78 | thumb | MATCH | sdk/libcrypto_ossl/bn_recp.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_recp.c with mwcc... |
| 0236d5c8 | `BN_div_recp` | 422 | thumb | MATCH | sdk/libcrypto_ossl/bn_recp.c (not byte-identical) | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_recp.c with mwcc... |
| 0236d770 | `BN_mod_mul_reciprocal` | 98 | thumb | MATCH | sdk/libcrypto_ossl/bn_recp.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_recp.c with mwcc... |
| 0236d7d4 | `BN_RECP_CTX_set` | 44 | thumb | MATCH | sdk/libcrypto_ossl/bn_recp.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_recp.c with mwcc... |
| 0236d800 | `BN_RECP_CTX_free` | 38 | thumb | MATCH | sdk/libcrypto_ossl/bn_recp.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_recp.c with mwcc... |
| 0236d828 | `BN_RECP_CTX_init` | 28 | thumb | MATCH | sdk/libcrypto_ossl/bn_recp.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_recp.c with mwcc... |
| 0236d844 | `BN_MONT_CTX_free` | 48 | thumb | MATCH | sdk/libcrypto_ossl/bn_mont.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_mont.c with mwcc... |
| 0236d874 | `BN_MONT_CTX_init` | 44 | thumb | MATCH | sdk/libcrypto_ossl/bn_mont.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_mont.c with mwcc... |
| 0236d8a0 | `BN_MONT_CTX_new` | 38 | thumb | MATCH | sdk/libcrypto_ossl/bn_mont.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_mont.c with mwcc... |
| 0236d8c8 | `BN_MONT_CTX_set_word` | 292 | thumb | MATCH | sdk/libcrypto_ossl/bn_mont.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_mont.c with mwcc... |
| 0236d9ec | `BN_gen_exp_string` | 370 | thumb | SDK-exact | sdk/libcrypto_ossl/bn_exp.c (not byte-identical) | SDK BN_gen_exp_string — libcrypto (NitroCrypto) — byte-identical (relocations masked), 380... |
| 0236db68 | `BN_gen_exp_bits` | 222 | thumb | MATCH | sdk/libcrypto_ossl/bn_exp.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_exp.c with mwcca... |
| 0236dc5c | `BN_mod_inverse_word` | 114 | thumb | MATCH | sdk/libcrypto_ossl/bn_mont.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_mont.c with mwcc... |
| 0236dcd0 | `bn_from_montgomery_words` | 218 | thumb | MATCH | sdk/libcrypto_ossl/bn_mont.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_mont.c with mwcc... |
| 0236ddac | `bn_sqr_normal` | 158 | thumb | MATCH | sdk/libcrypto_ossl/bn_sqr.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_sqr.c with mwcca... |
| 0236de4c | `BN_sqr` | 228 | thumb | MATCH | sdk/libcrypto_ossl/bn_sqr.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_sqr.c with mwcca... |
| 0236df30 | `BN_mod_exp` | 58 | thumb | MATCH | sdk/libcrypto_ossl/bn_exp.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_exp.c with mwcca... |
| 0236df6c | `BN_mod` | 32 | thumb | MATCH | src/match/arm9gui/sdk/libsnd/snd_interface.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_div.c with mwcca... |
| 0236df8c | `BN_div` | 930 | thumb | MATCH | sdk/libcrypto_ossl/bn_div.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_div.c with mwcca... |
| 0236e338 | `bn_mul_normal` | 156 | thumb | MATCH | sdk/libcrypto_ossl/bn_mul.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_mul.c with mwcca... |
| 0236e3d4 | `BN_mul` | 174 | thumb | MATCH | sdk/libcrypto_ossl/bn_mul.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_mul.c with mwcca... |
| 0236e484 | `BN_sub` | 208 | thumb | MATCH | sdk/libcrypto_ossl/bn_add.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_add.c with mwcca... |
| 0236e554 | `BN_usub` | 224 | thumb | MATCH | sdk/libcrypto_ossl/bn_add.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_add.c with mwcca... |
| 0236e634 | `BN_uadd` | 182 | thumb | MATCH | sdk/libcrypto_ossl/bn_add.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_add.c with mwcca... |
| 0236e6ec | `BN_add` | 148 | thumb | MATCH | sdk/libcrypto_ossl/bn_add.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_add.c with mwcca... |
| 0236e780 | `BN_sub_word` | 212 | thumb | MATCH | sdk/libcrypto_ossl/bn_word.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_word.c with mwcc... |
| 0236e854 | `BN_add_word` | 170 | thumb | MATCH | sdk/libcrypto_ossl/bn_word.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_word.c with mwcc... |
| 0236e900 | `BN_rshift` | 226 | thumb | MATCH | sdk/libcrypto_ossl/bn_shift.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_shift.c with mwc... |
| 0236e9e4 | `BN_lshift` | 242 | thumb | MATCH | sdk/libcrypto_ossl/bn_shift.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_shift.c with mwc... |
| 0236ead8 | `bn_sub_words` | 168 | thumb | MATCH | sdk/libcrypto_ossl/bn_asm.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_asm.c with mwcca... |
| 0236eb80 | `bn_add_words` | 210 | thumb | MATCH | sdk/libcrypto_ossl/bn_asm.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_asm.c with mwcca... |
| 0236ec54 | `bn_sqr_words` | 270 | thumb | MATCH | sdk/libcrypto_ossl/bn_asm.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_asm.c with mwcca... |
| 0236ed6c | `bn_mul_words` | 352 | thumb | MATCH | sdk/libcrypto_ossl/bn_asm.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_asm.c with mwcca... |
| 0236eed4 | `bn_mul_add_words` | 416 | thumb | MATCH | sdk/libcrypto_ossl/bn_asm.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_asm.c with mwcca... |
| 0236f07c | `BN_is_bit_set` | 76 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f0c8 | `BN_set_bit` | 118 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f140 | `BN_ucmp` | 86 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f198 | `BN_bn2bin` | 78 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f1e8 | `BN_bin2bn` | 182 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f2a0 | `BN_set_word` | 66 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f2e4 | `BN_clear` | 32 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f304 | `BN_copy` | 84 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign_bn.c with mwccarm 1.2/... |
| 0236f358 | `bn_expand2` | 84 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign_bn.c with mwccarm 1.2/... |
| 0236f3ac | `BN_CTX_free` | 46 | thumb | MATCH | sdk/libcrypto_ossl/bn_ctx.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_ctx.c with mwcca... |
| 0236f3e0 | `BN_CTX_init` | 26 | thumb | MATCH | sdk/libcrypto_ossl/bn_ctx.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_ctx.c with mwcca... |
| 0236f404 | `BN_CTX_new` | 40 | thumb | MATCH | sdk/libcrypto_ossl/bn_ctx.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_ctx.c with mwcca... |
| 0236f434 | `BN_new` | 42 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f460 | `acsign_bn_init` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign.c with mwccarm 1.2/bas... |
| 0236f46c | `bn_fix_top` | 50 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f4a0 | `bn_zexpand` | 60 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f4dc | `BN_free` | 58 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f51c | `BN_clear_free` | 24 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f534 | `BN_num_bits` | 38 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f55c | `BN_num_bits_word` | 76 | thumb | MATCH | sdk/libcrypto_ossl/bn_lib.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libcrypto_ossl/bn_lib.c with mwcca... |
| 0236f5b8 | `acsign_sha1_final` | 246 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign_sha1.c with mwccarm 1.... |
| 0236f6bc | `acsign_sha1_block` | 880 | thumb | PARTIAL |  | PARTIAL: src/match/arm9gui/user/gui_acsign_sha1.c, 781 bytes differ; same behaviour (tools... |
| 0236fa3c | `acsign_sha1_update` | 648 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign_sha1.c with mwccarm 1.... |
| 0236fcd4 | `acsign_sha1_init` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign_sha1.c with mwccarm 1.... |
| 0236fd10 | `acsign_memcpy` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign.c with mwccarm 1.2/bas... |
| 0236fd34 | `acsign_memset` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign.c with mwccarm 1.2/bas... |
| 0236fd54 | `acsign_free` | 136 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign_heap.c with mwccarm 1.... |
| 0236fde8 | `acsign_alloc` | 166 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign_heap.c with mwccarm 1.... |
| 0236fe9c | `acsign_heap_init` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign_heap.c with mwccarm 1.... |
| 0236fec0 | `acsign_check_digest` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign.c with mwccarm 1.2/bas... |
| 0236fef8 | `acsign_decrypt_info` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/user/gui_acsign.c with mwccarm 1.2/bas... |
| 0236ff0c | `WmClearFifoRecvFlag` | 20 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_system.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_system.c with mwccarm... |
| 0236ff24 | `WmReceiveFifo` | 398 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_system.c with mwccarm... |
| 023700d0 | `WMi_CheckStateEx` | 78 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_system.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm/wm_system.c with mwccarm 1.2/... |
| 02370124 | `WMi_CheckIdle` | 52 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_system.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_system.c with mwccarm... |
| 0237015c | `WMi_CheckInitialized` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm/wm_system.c with mwccarm 1.2/... |
| 02370170 | `WMi_GetSystemWork` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_system.c with mwccarm... |
| 0237017c | `WMi_SendCommand` | 166 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_system.c with mwccarm... |
| 02370234 | `WMi_SetCallbackTable` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_system.c with mwccarm... |
| 02370244 | `WM_Finish` | 60 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_system.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_system.c with mwccarm... |
| 02370288 | `WM_Init` | 276 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_system.c with mwccarm... |
| 023703cc | `WM_GetLinkLevel` | 106 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_sync.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_sync.c with mwccarm 1... |
| 0237043c | `WM_GetAllowedChannel` | 48 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_sync.c with mwccarm 1... |
| 02370470 | `WM_GetMPReceiveBufferSize` | 148 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_sync.c with mwccarm 1... |
| 0237050c | `WM_GetMPSendBufferSize` | 84 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_sync.c with mwccarm 1... |
| 02370564 | `WM_ReadStatus` | 62 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_sync.c with mwccarm 1... |
| 023705a8 | `WM_SetPortCallback` | 76 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_sync.c with mwccarm 1... |
| 023705f4 | `WM_SetIndCallback` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_sync.c with mwccarm 1... |
| 0237062c | `WM_Disconnect` | 152 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_standard.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_standard.c with mwcca... |
| 023706c8 | `WM_StartConnect` | 108 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_standard.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_standard.c with mwcca... |
| 02370734 | `WM_EndScan` | 44 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_standard.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_standard.c with mwcca... |
| 02370760 | `WM_StartScan` | 144 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_standard.c with mwcca... |
| 023707f0 | `WM_EndParent` | 44 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_standard.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_standard.c with mwcca... |
| 0237081c | `WM_StartParent` | 44 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_standard.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_standard.c with mwcca... |
| 02370848 | `WmCheckParentParameter` | 78 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_standard.c with mwcca... |
| 023708a4 | `WM_SetParentParameter` | 166 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_standard.c with mwcca... |
| 02370950 | `WM_End` | 44 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_standard.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_standard.c with mwcca... |
| 0237097c | `WM_Reset` | 40 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_standard.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_standard.c with mwcca... |
| 023709a4 | `WM_Initialize` | 60 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_standard.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_standard.c with mwcca... |
| 023709e0 | `WM_EndMP` | 84 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_mp.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_mp.c with mwccarm 1.2... |
| 02370a34 | `WM_SetMPDataToPort` | 38 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_mp.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_mp.c with mwccarm 1.2... |
| 02370a5c | `WM_SetMPDataToPortEx` | 226 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_mp.c with mwccarm 1.2... |
| 02370b4c | `WM_StartMPEx` | 204 | thumb | MATCH | src/match/arm9gui/sdk/libwm/wm_mp.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_mp.c with mwccarm 1.2... |
| 02370c18 | `WM_SetLifeTime` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_etc.c with mwccarm 1.... |
| 02370c50 | `WM_SetGameInfo` | 122 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libwm_old/wm_etc.c with mwccarm 1.... |
| 02370cd0 | `MBi_SetRecvBufferFromParent` | 68 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_block.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_block.c with mwccarm ... |
| 02370d24 | `MBi_MakeChildSendBuffer` | 146 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_block.c with mwccarm ... |
| 02370de0 | `MBi_SendRequestDataPiece` | 62 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_block.c with mwccarm ... |
| 02370e30 | `MBi_CommCallChildError` | 22 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmb/mb_child.c with mwccarm 1.2/b... |
| 02370e48 | `clearRecvRegion` | 70 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 02370eb0 | `get_next_blockno` | 110 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 02370f30 | `countRemainingblocks` | 20 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 02370f50 | `setRecvFlag` | 44 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 02370f88 | `checkRecvFlag` | 36 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 02370fb4 | `MBi_CommBeaconRecvCallback` | 70 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 02371004 | `MBi_CommChildSendData` | 266 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 0237114c | `MBi_CommChildRecvData` | 486 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 0237136c | `MBi_CommChildCallback` | 352 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 0237158c | `MBi_CommChangeChildStateCallbackOnly` | 24 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 023715ac | `MBi_CommChangeChildState` | 12 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 023715c4 | `MB_CommStartDownload` | 50 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 02371604 | `MB_CommGetChildState` | 18 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 02371620 | `MB_CommSetChildStateCallback` | 26 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 02371644 | `MBi_CommRequestFile` | 94 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 023716b0 | `MB_CommDownloadRequest` | 102 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_child.c with mwccarm ... |
| 02371738 | `IsAbleToLoad` | 154 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_fileinfo.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_fileinfo.c with mwcca... |
| 023717f0 | `MBi_IsAbleToRecv` | 98 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_fileinfo.c with mwcca... |
| 0237186c | `MBi_get_blocknum` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_fileinfo.c with mwcca... |
| 02371870 | `MBi_get_blockinfo` | 116 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_fileinfo.c with mwcca... |
| 023718ec | `MBi_MakeBlockInfoTable` | 152 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_child.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_fileinfo.c with mwcca... |
| 0237198c | `MBi_calc_cksum` | 40 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_common.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_common.c with mwccarm... |
| 023719b8 | `MBi_BlockHeaderEnd` | 42 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_common.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_common.c with mwccarm... |
| 023719e4 | `MB_DeleteRecvGameInfoWithoutBssdesc` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 02371a48 | `MB_DeleteRecvGameInfo` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 02371a88 | `MBi_UnlockScanTarget` | 48 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 02371abc | `MBi_LockScanTarget` | 62 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 02371b0c | `MBi_RecvVolatBeacon` | 290 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 02371c5c | `MBi_RecvFixedBeacon` | 140 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 02371d0c | `MBi_InvalidateGameInfoBssID` | 84 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 02371d70 | `MBi_CheckSeqNoVolat` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 02371da0 | `MBi_CheckSeqNoFixed` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 02371de4 | `MBi_CheckTGID` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 02371e28 | `MBi_AnalyzeBeacon` | 194 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 02371f1c | `MB_CountGameInfoLifetime` | 220 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 02372004 | `MBi_CheckCompleteGameInfoFlagments` | 134 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 023720a8 | `MBi_GetStoreElement` | 248 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 023721c0 | `MBi_SetSSIDToBssDesc` | 24 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 023721dc | `MBi_CheckMBParent` | 30 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 023721fc | `MB_RecvGameInfoBeacon` | 142 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 0237229c | `MB_SetGameInfoRecvLock` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 023722a8 | `MB_InitRecvGameInfoStatus` | 44 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 023722e0 | `MB_GetBeaconRecvStatus` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 023722e8 | `MB_GetBeaconRecvStatusCopy` | 42 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/mb_gameinfo.c with mwcca... |
| 02372324 | `check_WMAPI_errcode` | 38 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmb/mb_wm_base.c with mwccarm 1.2... |
| 02372354 | `MBw_GetAid` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 02372368 | `MBw_SetMaxScanTime` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 02372374 | `MBw_RestartScan` | 66 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 023723cc | `MBw_CommConnectToParent` | 156 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 0237249c | `MBw_SendMP` | 170 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmb/mb_wm_base.c with mwccarm 1.2... |
| 0237256c | `MBi_SetMPData` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 02372588 | `MBw_SetScanBss` | 22 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 023725a8 | `MBw_SetScanChannelSeek` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 023725bc | `MBw_GetParentBssDesc` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 023725d0 | `MB_End` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 023725f0 | `MB_IsEnd` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 02372618 | `MBi_CommEnd` | 86 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 02372688 | `MB_StartChild` | 118 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 02372734 | `MBi_StartCommon` | 98 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 023727b8 | `MB_Init` | 280 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 02372928 | `MbGetBeaconPeriodDispersion` | 52 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 02372960 | `MBi_ChildCallback` | 1014 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 02372ddc | `MBi_ChildPortCallback` | 44 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |
| 02372e10 | `MBi_IsSendEnabled` | 66 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libmb/mb_wm_base.c with mwccarm 1.2... |
| 02372e68 | `changeScanChannel` | 88 | thumb | MATCH | src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c | MATCH: recompiled byte-exact from src/match/arm9gui/sdk/libmb_old/tmp_lib_stub.c with mwcc... |

## Part 4 - ARM7 WiFi/GUI (arm7gui.bin @ 0x02300200)

| Address | Name | Size | Mode | Status | src | Comment (start) |
|---|---|---|---|---|---|---|
| 02300200 | `InitializeAllocateSystem` | 128 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/gui_main.c with mwccarm 1.2/base (... |
| 023002b0 | `thunk_OS_GetArenaHi` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_GetArenaHi @ 0x037FE55C ... |
| 023002bc | `thunk_OS_GetArenaLo` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_GetArenaLo @ 0x037FE550 ... |
| 023002d4 | `thunk_OS_Terminate` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_Terminate @ 0x037FF1D4 [... |
| 023002ec | `gui_Startup` | 188 | arm | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/user/gui_main.c with mwccarm 1.2/base (... |
| 023003c0 | `thunk_SVC_CpuSetFast` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function SVC_CpuSetFast @ 0x03804918... |
| 023003cc | `thunk_WM_sp_init` | 8 | arm | VENEER |  |  |
| 023003e4 | `WmspError` | 32 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_system.c | SDK WmspError — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32 B, Thumb... |
| 02300404 | `thunk_WMSP_GetBuffer4Callback2Wm9` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function WMSP_GetBuffer4Callback2Wm9... |
| 02300408 | `thunk_WMSP_GetBuffer4Callback2Wm9` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function WMSP_GetBuffer4Callback2Wm9... |
| 02300424 | `WMSP_GetLinkLevel` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 02300440 | `WMSP_GetAverageLinkLevel` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 0230046c | `WMSP_FillRssiIntoList` | 30 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 02300498 | `WMSP_AddRssiToList` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 023004b4 | `WMSP_GetRssi8` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 023004d0 | `WMSP_GetAllowedChannel` | 196 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_system.c | SDK WMSP_GetAllowedChannel — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked)... |
| 02300598 | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 0230059c | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 023005a4 | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 023005a8 | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 023005b0 | `WMSP_SetAllParams` | 274 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 023006ec | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 023006f0 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 023006f8 | `thunk_MI_DmaCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_DmaCopy16 @ 0x037FF244 [... |
| 023006fc | `thunk_MI_DmaCopy16` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_DmaCopy16 @ 0x037FF244 [... |
| 02300708 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 0230070c | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02300714 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02300718 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02300720 | `WMSP_CopyParentParam` | 120 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 0230079c | `WMSP_CheckMacAddress` | 96 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 02300800 | `WMSP_CopyMacAddressSwap` | 38 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 02300828 | `WmspPxiCallback` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 02300868 | `thunk_OS_SendMessage` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_SendMessage @ 0x037FE300... |
| 0230086c | `thunk_OS_SendMessage` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_SendMessage @ 0x037FE300... |
| 02300878 | `WMSP_WlRequest` | 70 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 023008c8 | `thunk_OS_ReceiveMessage` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_ReceiveMessage @ 0x037FE... |
| 023008cc | `thunk_OS_ReceiveMessage` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_ReceiveMessage @ 0x037FE... |
| 023008d8 | `thunk_SND_BeginSleep` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function SND_BeginSleep @ 0x037FF478... |
| 023008dc | `thunk_SND_BeginSleep` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function SND_BeginSleep @ 0x037FF478... |
| 023008e8 | `thunk_OS_Terminate` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_Terminate @ 0x037FF1D4 [... |
| 023008ec | `thunk_OS_Terminate` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_Terminate @ 0x037FF1D4 [... |
| 023008f8 | `WMSP_GetSystemWork` | 4 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 02300900 | `WM_sp_init` | 184 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_system.c with mwccarm... |
| 02300a04 | `thunk_OS_InitMessageQueue` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_InitMessageQueue @ 0x037... |
| 02300a08 | `thunk_OS_InitMessageQueue` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_InitMessageQueue @ 0x037... |
| 02300a14 | `thunk_OS_InitMutex` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_InitMutex @ 0x037FE478 [... |
| 02300a18 | `thunk_OS_InitMutex` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_InitMutex @ 0x037FE478 [... |
| 02300a24 | `thunk_OS_CreateThread` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_CreateThread @ 0x037FDFC... |
| 02300a28 | `thunk_OS_CreateThread` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_CreateThread @ 0x037FDFC... |
| 02300a34 | `thunk_OS_WakeupThreadDirect` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_WakeupThreadDirect @ 0x0... |
| 02300a38 | `thunk_OS_WakeupThreadDirect` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_WakeupThreadDirect @ 0x0... |
| 02300a44 | `thunk_PXI_InitFifo` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function PXI_InitFifo @ 0x03801E50 [... |
| 02300a48 | `thunk_PXI_InitFifo` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function PXI_InitFifo @ 0x03801E50 [... |
| 02300a54 | `thunk_PXI_SetFifoRecvCallback` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function PXI_SetFifoRecvCallback @ 0... |
| 02300a58 | `thunk_PXI_SetFifoRecvCallback` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function PXI_SetFifoRecvCallback @ 0... |
| 02300a64 | `WmspIndicateMlmeAuthenticate` | 30 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_indicate.c | SDK WmspIndicateMlmeAuthenticate — libwm_sp (NitroSDK-3_2) — byte-identical (relocations m... |
| 02300a84 | `WmspIndicateMlmeDeAuthenticate` | 238 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 02300b94 | `WmspIndicateMlmeAssociate` | 214 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 02300c84 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02300c88 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02300c90 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02300c94 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02300c9c | `thunk_MI_CpuCopy8` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_CpuCopy8 @ 0x037FF3E0 [v... |
| 02300ca0 | `thunk_MI_CpuCopy8` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_CpuCopy8 @ 0x037FF3E0 [v... |
| 02300ca8 | `WmspIndicateMlmeReAssociate` | 30 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_indicate.c | SDK WmspIndicateMlmeReAssociate — libwm_sp (NitroSDK-3_2) — byte-identical (relocations ma... |
| 02300cc8 | `WmspIndicateMlmeDisAssociate` | 30 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_indicate.c | SDK WmspIndicateMlmeDisAssociate — libwm_sp (NitroSDK-3_2) — byte-identical (relocations m... |
| 02300ce8 | `WmspIndicateMaFatalErr` | 110 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 02300d64 | `WmspIndicateMaData` | 158 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 02300e0c | `WmspIndicateMaMultiPollAck` | 446 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 02300fe0 | `thunk_OS_DisableInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 02300fe4 | `thunk_OS_DisableInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 02300fec | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 02300ff0 | `thunk_OS_RestoreInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 02300ff8 | `thunk_OS_CancelAlarm` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_CancelAlarm @ 0x037FEA5C... |
| 02300ffc | `thunk_OS_CancelAlarm` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_CancelAlarm @ 0x037FEA5C... |
| 02301008 | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 0230100c | `thunk_OS_RestoreInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 02301014 | `WmspMaMultiPollAckAlarmCallback` | 80 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 02301074 | `thunk_OS_AllocFromHeap` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_AllocFromHeap @ 0x037FE7... |
| 02301078 | `thunk_OS_AllocFromHeap` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_AllocFromHeap @ 0x037FE7... |
| 02301084 | `WmspIndicateMaMultiPoll` | 518 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 023012b0 | `thunk_OS_DisableInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 023012b4 | `thunk_OS_DisableInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 023012bc | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 023012c0 | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 023012c8 | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 023012cc | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 023012d4 | `thunk_OS_SetAlarm` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_SetAlarm @ 0x037FEB08 [v... |
| 023012d8 | `thunk_OS_SetAlarm` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_SetAlarm @ 0x037FEB08 [v... |
| 023012e4 | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 023012e8 | `thunk_OS_RestoreInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 02301300 | `WmspSetRssi` | 78 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 02301350 | `WmspIndicateMaMultiPollEnd` | 432 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 02301514 | `thunk_OS_DisableInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 02301518 | `thunk_OS_DisableInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 02301520 | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 02301524 | `thunk_OS_RestoreInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 0230152c | `WmspIndicateMlmeBeaconLost` | 30 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 0230154c | `WmspIndicateMlmeBeaconRecv` | 170 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 02301604 | `WmspIndicateMlmeBeaconSend` | 30 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 02301624 | `WmspIndicateFuncDummy` | 2 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 02301628 | `WmspFreeBufOfWL` | 42 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 0230165c | `thunk_OS_DisableInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 02301660 | `thunk_OS_DisableInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 02301668 | `thunk_OS_FreeToHeap` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_FreeToHeap @ 0x037FE6D0 ... |
| 0230166c | `thunk_OS_FreeToHeap` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_FreeToHeap @ 0x037FE6D0 ... |
| 02301678 | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 0230167c | `thunk_OS_RestoreInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 02301684 | `WmspIndicate` | 226 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 02301794 | `WMSP_IndicateThread` | 86 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_indicate.c with mwcca... |
| 023017f8 | `WMSP_RequestThread` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_request.c with mwccar... |
| 02301844 | `thunk___call_via_r1` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function __call_via_r1 @ 0x03805088 ... |
| 02301848 | `thunk___call_via_r1` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function __call_via_r1 @ 0x03805088 ... |
| 02301854 | `WMSPi_WL_NoArg` | 48 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSPi_WL_NoArg — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 48 B, ... |
| 02301884 | `WMSP_WL_DevTestSignal` | 68 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_DevTestSignal — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked),... |
| 023018d0 | `WMSP_WL_DevGetStationState` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_wl_control.c with mwc... |
| 023018e0 | `WMSP_WL_DevGetWirelessCounter` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_wl_control.c with mwc... |
| 023018f0 | `WMSP_WL_DevGetVersion` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_wl_control.c with mwc... |
| 02301900 | `WMSP_WL_DevSetInitializeWirelessCounter` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_wl_control.c with mwc... |
| 02301910 | `WMSP_WL_DevRestart` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_wl_control.c with mwc... |
| 02301920 | `WMSP_WL_DevClass1` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_wl_control.c with mwc... |
| 02301930 | `WMSP_WL_DevIdle` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_wl_control.c with mwc... |
| 02301940 | `WMSP_WL_DevShutdown` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_wl_control.c with mwc... |
| 02301950 | `WMSP_WL_ParamGetMode` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_wl_control.c with mwc... |
| 02301960 | `WMSP_WL_ParamGetEnableChannel` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_wl_control.c with mwc... |
| 02301970 | `WMSP_WL_ParamGetMacAddress` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_wl_control.c with mwc... |
| 02301980 | `WMSP_WL_ParamSetGameInfo` | 88 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_wl_control.c with mwc... |
| 023019dc | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 023019e0 | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 023019e8 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 023019ec | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 023019f4 | `WMSP_WL_ParamSetBeaconSendRecvInd` | 54 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_ParamSetBeaconSendRecvInd — libwm_sp (NitroSDK-3_2) — byte-identical (relocati... |
| 02301a30 | `WMSP_WL_ParamSetMaxConnectableChild` | 54 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_ParamSetMaxConnectableChild — libwm_sp (NitroSDK-3_2) — byte-identical (reloca... |
| 02301a6c | `WMSP_WL_ParamSetLifeTime` | 60 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_ParamSetLifeTime — libwm_sp (NitroSDK-3_2) — byte-identical (relocations maske... |
| 02301aac | `WMSP_WL_ParamSetAll` | 54 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_ParamSetAll — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 6... |
| 02301ae8 | `WMSP_WL_MaMp` | 88 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_MaMp — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 96 B, Th... |
| 02301b48 | `WMSP_WL_MaKeyData` | 60 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_MaKeyData — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 64 ... |
| 02301b88 | `WMSP_WL_MlmeMeasureChannel` | 82 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_MlmeMeasureChannel — libwm_sp (NitroSDK-3_2) — byte-identical (relocations mas... |
| 02301bdc | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301be0 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301be8 | `WMSP_WL_MlmeStart` | 128 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_MlmeStart — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 128... |
| 02301c68 | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 02301c6c | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 02301c74 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301c78 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301c80 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301c84 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301c8c | `WMSP_WL_MlmeAssociate` | 76 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_MlmeAssociate — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked),... |
| 02301cd8 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301cdc | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301ce4 | `WMSP_WL_MlmeDeAuthenticate` | 78 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_MlmeDeAuthenticate — libwm_sp (NitroSDK-3_2) — byte-identical (relocations mas... |
| 02301d34 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301d38 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301d40 | `WMSP_WL_MlmeAuthenticate` | 78 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_MlmeAuthenticate — libwm_sp (NitroSDK-3_2) — byte-identical (relocations maske... |
| 02301d90 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301d94 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301d9c | `WMSP_WL_MlmeJoin` | 78 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_MlmeJoin — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 78 B... |
| 02301dec | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301df0 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301df8 | `WMSP_WL_MlmeScan` | 126 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_MlmeScan — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 126 ... |
| 02301e78 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301e7c | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301e84 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301e88 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301e90 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301e94 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02301e9c | `WMSP_WL_MlmePowerManagement` | 62 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_MlmePowerManagement — libwm_sp (NitroSDK-3_2) — byte-identical (relocations ma... |
| 02301edc | `WMSP_WL_MlmeReset` | 52 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_wl_control.c | SDK WMSP_WL_MlmeReset — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 52 ... |
| 02301f10 | `WMSP_Initialize` | 114 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_Initialize.c with mwcc... |
| 02301f88 | `thunk_PM_SetLEDPattern` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function PM_SetLEDPattern @ 0x038047... |
| 02301f8c | `thunk_PM_SetLEDPattern` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function PM_SetLEDPattern @ 0x038047... |
| 02301f98 | `WmspError` | 34 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_system.c | SDK WmspError — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 34 B, Thumb... |
| 02301fbc | `WMSP_Reset` | 254 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_Reset.c with mwccarm 1... |
| 023020d4 | `WmspError` | 36 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_system.c | SDK WmspError — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 36 B, Thumb... |
| 023020f8 | `WMSP_End` | 102 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_End.c with mwccarm 1.2... |
| 02302168 | `WmspError` | 36 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_system.c | SDK WmspError — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 36 B, Thumb... |
| 0230218c | `WMSP_SetParentParam` | 124 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_SetParentParam.c with ... |
| 0230221c | `WmspError` | 40 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_system.c | SDK WmspError — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 40 B, Thumb... |
| 02302244 | `WMSP_StartParent` | 300 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_StartParent.c with mwc... |
| 02302388 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 0230238c | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02302394 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02302398 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 023023a0 | `WmspError` | 36 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_system.c | SDK WmspError — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 36 B, Thumb... |
| 023023c4 | `WMSP_EndParent` | 178 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_EndParent.c with mwcca... |
| 02302490 | `WmspError` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_StartScan.c with mwcca... |
| 023024b4 | `WMSP_StartScan` | 524 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_StartScan.c with mwcca... |
| 023026e4 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 023026e8 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 023026f0 | `thunk_MI_CpuFill8` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_CpuFill8 @ 0x037FF3C8 [v... |
| 023026f4 | `thunk_MI_CpuFill8` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_CpuFill8 @ 0x037FF3C8 [v... |
| 023026fc | `thunk_MI_DmaFill16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_DmaFill16 @ 0x037FF2A8 [... |
| 02302700 | `thunk_MI_DmaFill16` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_DmaFill16 @ 0x037FF2A8 [... |
| 0230270c | `WmspError` | 36 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_system.c | SDK WmspError — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 36 B, Thumb... |
| 02302730 | `WMSP_EndScan` | 94 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_EndScan.c with mwccarm... |
| 02302798 | `WmspError` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_StartConnect.c with mw... |
| 023027bc | `WMSP_StartConnect` | 764 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_StartConnect.c with mw... |
| 02302aec | `thunk_MI_CpuCopy8` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_CpuCopy8 @ 0x037FF3E0 [v... |
| 02302af0 | `thunk_MI_CpuCopy8` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_CpuCopy8 @ 0x037FF3E0 [v... |
| 02302af8 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02302afc | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02302b04 | `WmspError` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_Disconnect.c with mwcc... |
| 02302b28 | `WMSP_DisconnectCore` | 444 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_Disconnect.c with mwcc... |
| 02302d10 | `WMSP_Disconnect` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_Disconnect.c with mwcc... |
| 02302d48 | `WMSP_StartMP` | 294 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_StartMP.c with mwccarm... |
| 02302e78 | `thunk_OS_DisableInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 02302e7c | `thunk_OS_DisableInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 02302e84 | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 02302e88 | `thunk_OS_RestoreInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 02302e90 | `WMSP_SetMPData` | 132 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_SetMPData.c with mwcca... |
| 02302f20 | `WMSP_EndMP` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_EndMP.c with mwccarm 1... |
| 02302f60 | `WMSP_SetGameInfo` | 226 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_SetGameInfo.c with mwc... |
| 0230304c | `WmspError` | 36 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_system.c | SDK WmspError — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 36 B, Thumb... |
| 02303070 | `WMSP_SetBeaconTxRxInd` | 64 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_SetBeaconTxRxInd.c wit... |
| 023030b4 | `WmspError` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_SetLifeTime.c with mwc... |
| 023030d8 | `WMSP_SetLifeTime` | 76 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_SetLifeTime.c with mwc... |
| 02303128 | `WmspError` | 36 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_system.c | SDK WmspError — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 36 B, Thumb... |
| 0230314c | `WMSP_MeasureChannel` | 240 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_MeasureChannel.c with ... |
| 0230324c | `thunk_MI_CpuFill8` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_CpuFill8 @ 0x037FF3C8 [v... |
| 02303250 | `thunk_MI_CpuFill8` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_CpuFill8 @ 0x037FF3C8 [v... |
| 02303258 | `WmspError` | 36 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_system.c | SDK WmspError — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 36 B, Thumb... |
| 0230327c | `WMSP_InitWirelessCounter` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_InitWirelessCounter.c ... |
| 023032b8 | `WmspError` | 36 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/wmsp_system.c | SDK WmspError — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 36 B, Thumb... |
| 023032dc | `WMSP_GetWirelessCounter` | 76 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_GetWirelessCounter.c w... |
| 0230332c | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02303330 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02303338 | `WmspVAlarmHook` | 2 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_valarm.c with mwccarm... |
| 0230333c | `WmspFromVAlarmToWmspThread` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_valarm.c with mwccarm... |
| 0230335c | `WmspParentVAlarmMP` | 44 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_valarm.c with mwccarm... |
| 02303390 | `thunk_OS_SetVAlarm` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_SetVAlarm @ 0x037FEF9C [... |
| 02303394 | `thunk_OS_SetVAlarm` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_SetVAlarm @ 0x037FEF9C [... |
| 023033a0 | `WmspParentAdjustVSync` | 86 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_valarm.c with mwccarm... |
| 02303408 | `WmspChildVAlarmMP` | 44 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_valarm.c with mwccarm... |
| 0230343c | `WmspChildAdjustVSync2` | 58 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_valarm.c with mwccarm... |
| 02303484 | `WmspChildAdjustVSync1` | 106 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_valarm.c with mwccarm... |
| 023034fc | `WmspExpendVRemain` | 158 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_valarm.c with mwccarm... |
| 023035b8 | `WmspCalcVRemain` | 162 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_valarm.c with mwccarm... |
| 0230367c | `WmspSetVTSF` | 46 | thumb | MATCH | src/match/arm7gui/sdk/libwm_sp/wmsp_valarm.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_valarm.c with mwccarm... |
| 023036bc | `WMSP_VAlarmIntr` | 88 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_valarm.c with mwccarm... |
| 02303718 | `WMSP_SetVAlarm` | 82 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_valarm.c with mwccarm... |
| 02303774 | `WMSP_InitVAlarm` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_valarm.c with mwccarm... |
| 02303790 | `thunk_OS_CreateVAlarm` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_CreateVAlarm @ 0x037FEFF... |
| 02303794 | `thunk_OS_CreateVAlarm` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_CreateVAlarm @ 0x037FEFF... |
| 023037a0 | `WMSP_KickNextMP_Resume` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/valarm_SetMPData.c with mw... |
| 023037c8 | `WMSP_KickNextMP_Child` | 30 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/valarm_SetMPData.c with mw... |
| 023037ec | `WMSP_KickNextMP_Parent` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/valarm_SetMPData.c with mw... |
| 02303814 | `WMSP_VAlarmSetMPData` | 192 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/valarm_SetMPData.c with mw... |
| 023038e4 | `thunk_OS_DisableInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 023038e8 | `thunk_OS_DisableInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 023038f0 | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 023038f4 | `thunk_OS_RestoreInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 023038fc | `thunk_OS_DisableInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 02303900 | `thunk_OS_DisableInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 02303908 | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 0230390c | `thunk_OS_RestoreInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 02303914 | `WmspGetTmptt` | 104 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_port.c with mwccarm 1... |
| 0230398c | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 02303990 | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 02303998 | `WMSP_ParsePortPacket` | 382 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_port.c with mwccarm 1... |
| 02303b38 | `WMSP_FlushSendQueue` | 532 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_port.c with mwccarm 1... |
| 02303d74 | `thunk_OS_LockMutex` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_LockMutex @ 0x037FE424 [... |
| 02303d78 | `thunk_OS_LockMutex` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_LockMutex @ 0x037FE424 [... |
| 02303d84 | `thunk_OS_UnlockMutex` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_UnlockMutex @ 0x037FE3E0... |
| 02303d88 | `thunk_OS_UnlockMutex` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_UnlockMutex @ 0x037FE3E0... |
| 02303d94 | `WMSP_PutSendQueue` | 230 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_port.c with mwccarm 1... |
| 02303e9c | `WmspMakePortPacket` | 860 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_port.c with mwccarm 1... |
| 0230422c | `WMSP_ResumeMaMP` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_port.c with mwccarm 1... |
| 02304274 | `WMSP_SendMaMP` | 268 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_port.c with mwccarm 1... |
| 023043a0 | `WMSP_SendMaKeyData` | 98 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_port.c with mwccarm 1... |
| 02304410 | `WMSP_InitSendQueue` | 134 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/wmsp_port.c with mwccarm 1... |
| 023044c4 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 023044c8 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 023044d0 | `WMSP_SetEntry` | 102 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_SetEntry.c with mwccar... |
| 02304540 | `WMSP_AutoDeAuth` | 74 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_AutoDeAuth.c with mwcc... |
| 0230458c | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02304590 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02304598 | `WMSPi_CommonInit` | 106 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_Enable.c with mwccarm ... |
| 0230461c | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02304620 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02304628 | `thunk_OS_CreateAlarm` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_CreateAlarm @ 0x037FEC34... |
| 0230462c | `thunk_OS_CreateAlarm` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_CreateAlarm @ 0x037FEC34... |
| 02304638 | `WMSP_Enable` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_Enable.c with mwccarm ... |
| 02304680 | `WMSP_Disable` | 70 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_Disable.c with mwccarm... |
| 023046cc | `WmspStabilizeBeacon` | 20 | thumb | SDK-exact | src/match/arm7gui/sdk/libwm_sp/req_PowerOn.c | SDK WmspStabilizeBeacon — libwm_sp (NitroSDK-3_2) — byte-identical (relocations masked), 4... |
| 023046f4 | `WMSPi_CommonWlIdle` | 280 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_PowerOn.c with mwccarm... |
| 0230483c | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02304840 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02304848 | `WMSP_PowerOn` | 110 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_PowerOn.c with mwccarm... |
| 023048bc | `WMSP_PowerOff` | 112 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_PowerOff.c with mwccar... |
| 02304934 | `WMSP_SetMPFrequency` | 70 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwm_sp/req_SetMPFrequency.c with ... |
| 02304980 | `thunk_OS_DisableInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 02304984 | `thunk_OS_DisableInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 0230498c | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 02304990 | `thunk_OS_RestoreInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 023049a4 | `WL_InitDriver` | 316 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlSys.c with mwccarm 1.2/b... |
| 02304b18 | `thunk_MIi_CpuClearFast` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClearFast @ 0x037FF3... |
| 02304b1c | `thunk_MIi_CpuClearFast` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClearFast @ 0x037FF3... |
| 02304b24 | `thunk_OS_GetLockID` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_GetLockID @ 0x037FDBA8 [... |
| 02304b28 | `thunk_OS_GetLockID` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_GetLockID @ 0x037FDBA8 [... |
| 02304b3c | `WlessLibReboot` | 62 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlSys.c with mwccarm 1.2/b... |
| 02304b88 | `InitializeTask` | 82 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TaskMan.c with mwccarm 1.... |
| 02304be8 | `thunk_AddTask` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function AddTask @ 0x037FB3C4 [venee... |
| 02304bec | `thunk_AddTask` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function AddTask @ 0x037FB3C4 [venee... |
| 02304bf8 | `ReleaseAllHeapBuf` | 50 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/BufMan.c | SDK ReleaseAllHeapBuf — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 50 ... |
| 02304c3c | `thunk_ReleaseHeapBuf` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function ReleaseHeapBuf @ 0x037FB648... |
| 02304c40 | `thunk_ReleaseHeapBuf` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function ReleaseHeapBuf @ 0x037FB648... |
| 02304c4c | `ReleaseAllWlHeapBuf` | 80 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/BufMan.c with mwccarm 1.2... |
| 02304ca4 | `InitializeHeapBuf` | 176 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/BufMan.c with mwccarm 1.2... |
| 02304d60 | `thunk_AllocateHeapBuf` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function AllocateHeapBuf @ 0x037FB5D... |
| 02304d64 | `thunk_AllocateHeapBuf` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function AllocateHeapBuf @ 0x037FB5D... |
| 02304d70 | `InitHeapBufMan` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/BufMan.c with mwccarm 1.2/... |
| 02304d80 | `ReleaseWlTask` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02304dcc | `thunk_OS_ExitThread` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function FUN_037fdf8c @ 0x037FDF8C [... |
| 02304dd0 | `thunk_OS_ExitThread` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function FUN_037fdf8c @ 0x037FDF8C [... |
| 02304ddc | `TerminateWlTask` | 96 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02304e58 | `thunk_WStop` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function WStop @ 0x037FBDA0 [veneer] |
| 02304e5c | `thunk_WStop` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function WStop @ 0x037FBDA0 [veneer] |
| 02304e68 | `thunk_DeleteTask` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function DeleteTask @ 0x037FB450 [ve... |
| 02304e6c | `thunk_DeleteTask` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function DeleteTask @ 0x037FB450 [ve... |
| 02304e78 | `SendFatalErrMsgTask` | 92 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02304ee8 | `thunk_OS_DisableIrqMask` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableIrqMask @ 0x037FD... |
| 02304eec | `thunk_OS_DisableIrqMask` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableIrqMask @ 0x037FD... |
| 02304ef8 | `thunk_OS_EnableIrqMask` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_EnableIrqMask @ 0x037FDA... |
| 02304efc | `thunk_OS_EnableIrqMask` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_EnableIrqMask @ 0x037FDA... |
| 02304f08 | `thunk_SendMessageToWmDirect` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function SendMessageToWmDirect @ 0x0... |
| 02304f0c | `thunk_SendMessageToWmDirect` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function SendMessageToWmDirect @ 0x0... |
| 02304f18 | `SetFatalErr` | 42 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02304f50 | `WCheckTxBuf` | 182 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 0230501c | `RestoreTxFrame` | 44 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 02305050 | `WaitMacStop` | 30 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK WaitMacStop — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 40 B, Thu... |
| 02305078 | `WCheckTxBufIdBeforeFrame` | 70 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 023050d0 | `calc_NextCRC` | 80 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK calc_NextCRC — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 88 B, Th... |
| 02305128 | `RND_rand` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305148 | `RND_seed` | 10 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 0230515c | `RND_init` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305180 | `WL_ReadByte` | 34 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK WL_ReadByte — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 34 B, Thu... |
| 023051a4 | `WL_WriteByte` | 42 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 023051d4 | `DMA_WepWriteHeaderData` | 38 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK DMA_WepWriteHeaderData — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked)... |
| 023051fc | `DMA_WriteHeaderData` | 38 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK DMA_WriteHeaderData — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 3... |
| 02305224 | `DMA_Write` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305230 | `DMA_WriteCore` | 98 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 023052b4 | `DMA_Read` | 124 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305358 | `ClearTimeOut` | 12 | thumb | MATCH | src/match/arm7gui/sdk/libwl_sp/WlNic.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305370 | `SetupUsTimeOut` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 023053bc | `thunk__u32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 023053c0 | `thunk__u32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 023053c8 | `SetupTimeOut` | 52 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305408 | `WIntervalTimer` | 78 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 02305468 | `ClearPeriodicTimeOut` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305480 | `SetupPeriodicTimeOut` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 023054d0 | `thunk_OS_GetTick` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_GetTick @ 0x037FE868 [ve... |
| 023054d4 | `thunk_OS_GetTick` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_GetTick @ 0x037FE868 [ve... |
| 023054e0 | `thunk_OS_SetPeriodicAlarm` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_SetPeriodicAlarm @ 0x037... |
| 023054e4 | `thunk_OS_SetPeriodicAlarm` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_SetPeriodicAlarm @ 0x037... |
| 023054f0 | `WWaitus` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305500 | `WWait` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305510 | `TimeoutDummy` | 6 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305518 | `InitializeAlarm` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 0230555c | `thunk_OS_IsAlarmAvailable` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_IsAlarmAvailable @ 0x037... |
| 02305560 | `thunk_OS_IsAlarmAvailable` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_IsAlarmAvailable @ 0x037... |
| 0230556c | `InitRF` | 208 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 02305658 | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 0230565c | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 02305664 | `InitBaseBand` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 023056a4 | `InitMac` | 30 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK InitMac — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 40 B, Thumb. ... |
| 023056cc | `WConfigDevice` | 76 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305720 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02305724 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 0230572c | `CalcBbpCRC` | 64 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK CalcBbpCRC — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 64 B, Thum... |
| 0230576c | `RF_Write` | 14 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK RF_Write — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 28 B, Thumb.... |
| 02305788 | `BBP_Write` | 38 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK BBP_Write — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 52 B, Thumb... |
| 023057bc | `BBP_Read` | 26 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK BBP_Read — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 40 B, Thumb.... |
| 023057e4 | `WCalcManRate` | 42 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 0230581c | `WElement2RateSet` | 120 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK WElement2RateSet — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 128 ... |
| 0230589c | `CheckEnableChannel` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 023058b8 | `MatchMacAdrs` | 32 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK MatchMacAdrs — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32 B, Th... |
| 023058d8 | `WCheckSSID` | 120 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305958 | `WUpdateCounter` | 408 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 02305afc | `WInitCounter` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305b28 | `thunk_MIi_CpuClear32` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear32 @ 0x037FF350... |
| 02305b2c | `thunk_MIi_CpuClear32` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear32 @ 0x037FF350... |
| 02305b34 | `WSetMacAdrs3` | 44 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK WSetMacAdrs3 — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 44 B, Th... |
| 02305b60 | `WSetMacAdrs2` | 26 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK WSetMacAdrs2 — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 26 B, Th... |
| 02305b7c | `WSetMacAdrs1` | 14 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305b8c | `WClearAids` | 76 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305bec | `WSetAids` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305c24 | `WSetGameInfo` | 128 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305cac | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02305cb0 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02305cb8 | `WInitGameInfo` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 02305cf4 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02305cf8 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02305d00 | `WEnableTmpttPowerSave` | 22 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305d24 | `WDisableTmpttPowerSave` | 38 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305d60 | `WSetFrameLifeTime` | 72 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 02305dbc | `thunk__u32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 02305dc0 | `thunk__u32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 02305dc8 | `WWakeUp` | 88 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 02305e30 | `WShutdown` | 58 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305e84 | `WSetForcePowerState` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305e90 | `WSetPowerState` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305eb0 | `WSetPowerMgtMode` | 64 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 02305f00 | `WSetTxTimeStampOffset` | 72 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK WSetTxTimeStampOffset — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked),... |
| 02305f60 | `WSetRateSet` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02305f8c | `WSetChannel` | 378 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02306154 | `thunk___call_via_r5` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function __call_via_r5 @ 0x03805098 ... |
| 02306158 | `thunk___call_via_r5` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function __call_via_r5 @ 0x03805098 ... |
| 02306164 | `WSetDefaultParameters` | 208 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02306258 | `WSetDTIMPeriod` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02306288 | `WSetBeaconPeriod` | 48 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 023062cc | `WSetSsid` | 180 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02306390 | `WSetBssid` | 66 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 023063ec | `WSetBeaconSendRecvIndicate` | 40 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 0230641c | `WSetDiversity` | 140 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 023064b8 | `WSetMainAntenna` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 02306508 | `WSetCCA_ED` | 46 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK WSetCCA_ED — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 46 B, Thum... |
| 02306538 | `WSetAuthAlgo` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02306554 | `WSetPreambleType` | 148 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02306600 | `WSetSsidMask` | 28 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02306624 | `WSetActiveZoneTime` | 114 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 023066b4 | `WSetBeaconLostThreshold` | 34 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 023066e4 | `WSetBcSsidResponse` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02306710 | `WSetBeaconType` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02306738 | `WSetWepKey` | 22 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlNic.c | SDK WSetWepKey — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 76 B, Thum... |
| 02306784 | `WSetWepKeyId` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 023067a0 | `WSetWepMode` | 138 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 0230684c | `WSetRate` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02306874 | `WSetMode` | 70 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 023068d8 | `WSetEnableChannel` | 40 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02306910 | `WSetRetryLimit` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 02306934 | `WSetMacAdrs` | 64 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlNic.c with mwccarm 1.2/... |
| 02306984 | `InitializeParam` | 94 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlNic.c with mwccarm 1.2/b... |
| 023069fc | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02306a00 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02306a08 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02306a0c | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02306a14 | `DiagBaseBand` | 136 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/Diag.c with mwccarm 1.2/ba... |
| 02306ab0 | `DiagMacDmaMain` | 268 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/Diag.c with mwccarm 1.2/ba... |
| 02306be8 | `DiagMacDma` | 70 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/Diag.c with mwccarm 1.2/ba... |
| 02306c3c | `DiagMacMemory` | 98 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/Diag.c with mwccarm 1.2/ba... |
| 02306cb4 | `DiagMacRegister` | 156 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/Diag.c with mwccarm 1.2/ba... |
| 02306d64 | `ReleaseIntr` | 24 | thumb | MATCH | src/match/arm7gui/sdk/libwl_sp/WlIntr.c | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 02306d80 | `thunk_OS_SetIrqFunction` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_SetIrqFunction @ 0x037FD... |
| 02306d84 | `thunk_OS_SetIrqFunction` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_SetIrqFunction @ 0x037FD... |
| 02306d90 | `InitializeIntr` | 24 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlIntr.c | SDK InitializeIntr — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32 B, ... |
| 02306db0 | `CheckKeyTxEndMain` | 56 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WlIntr.c | SDK CheckKeyTxEndMain — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 68 ... |
| 02306df4 | `MultiPollRevicedClearSeq` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 02306e3c | `WlIntrRfWakeup` | 8 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlIntr.c with mwccarm 1.2/... |
| 02306e4c | `CAM_InitElement` | 116 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 02306ed4 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02306ed8 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02306ee0 | `InitCAM` | 78 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 02306f44 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02306f48 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02306f50 | `InitializeCAM` | 106 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 02306fd4 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02306fd8 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02306fe0 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02306fe4 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02306fec | `CAM_TimerTask` | 174 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 023070b8 | `thunk_WSetStaState` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function WSetStaState @ 0x037FBE78 [... |
| 023070bc | `thunk_WSetStaState` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function WSetStaState @ 0x037FBE78 [... |
| 023070c8 | `CAM_ClrTIMElementBitmap` | 114 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/CAM.c with mwccarm 1.2/ba... |
| 0230714c | `CAM_SetTIMElementBitmap` | 112 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 023071cc | `CAM_GetTbl` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 023071e4 | `CAM_GetFrameCount` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 023071f4 | `CAM_GetAID` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 02307204 | `CAM_GetTxRate` | 30 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/CAM.c | SDK CAM_GetTxRate — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 30 B, T... |
| 02307224 | `CAM_GetLastSeqCtrl` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 02307234 | `CAM_GetAuthSeed` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 02307244 | `CAM_GetMacAdrs` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 02307254 | `CAM_GetPowerMgtMode` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 02307270 | `CAM_IsActive` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 0230728c | `CAM_GetStaState` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 0230729c | `CAM_ReleaseAID` | 70 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 023072f0 | `CAM_AllocateAID` | 100 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 02307360 | `CAM_UpdateLifeTime` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 0230737c | `CAM_SetAuthSeed` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 0230738c | `CAM_SetLastSeqCtrl` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 0230739c | `CAM_SetSupRate` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 023073ac | `CAM_SetCapaInfo` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 023073bc | `CAM_SetAwake` | 20 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 023073d8 | `CAM_SetDoze` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 02307404 | `CAM_SetPowerMgtMode` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 0230744c | `CAM_SetRSSI` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 0230745c | `CAM_SetStaState` | 124 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 023074e8 | `CAM_DecFrameCount` | 62 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/CAM.c with mwccarm 1.2/ba... |
| 02307534 | `CAM_IncFrameCount` | 66 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 02307584 | `CAM_AddBcFrame` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/CAM.c with mwccarm 1.2/ba... |
| 023075cc | `thunk_MoveHeapBuf` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MoveHeapBuf @ 0x037FB6A0 [v... |
| 023075d0 | `thunk_MoveHeapBuf` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MoveHeapBuf @ 0x037FB6A0 [v... |
| 023075dc | `CAM_SearchAdd` | 196 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 023076b4 | `CAM_Search` | 100 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/CAM.c with mwccarm 1.2/bas... |
| 02307728 | `WaitLoop_RfAccess` | 38 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WaitLoop.c | SDK WaitLoop_RfAccess — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 48 ... |
| 02307758 | `WaitLoop_BbpAccess` | 38 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WaitLoop.c | SDK WaitLoop_BbpAccess — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 48... |
| 02307788 | `WaitLoop_ClrAid` | 40 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WaitLoop.c with mwccarm 1.... |
| 023077b8 | `WaitLoop_Waitus` | 58 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WaitLoop.c with mwccarm 1.... |
| 02307804 | `thunk__u32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 02307808 | `thunk__u32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 02307810 | `WaitLoop_Rxpe` | 24 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/WaitLoop.c | SDK WaitLoop_Rxpe — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 32 B, T... |
| 02307830 | `InitializeCmdIf` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/WlCmdIf.c with mwccarm 1.2... |
| 02307844 | `SendMessageToWmTask` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/WlCmdIf.c with mwccarm 1.... |
| 023078a0 | `InitializeMLME` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 023078c8 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 023078cc | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 023078d4 | `MLME_IssueBeaconRecvIndication` | 214 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/MLME.c with mwccarm 1.2/b... |
| 023079bc | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 023079c0 | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 023079c8 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 023079cc | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 023079d4 | `MLME_IssueBeaconSendIndication` | 62 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/MLME.c with mwccarm 1.2/b... |
| 02307a1c | `MLME_IssueBeaconLostIndication` | 78 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/MLME.c with mwccarm 1.2/b... |
| 02307a74 | `MLME_IssueDisAssIndication` | 78 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 02307acc | `MLME_IssueReAssIndication` | 148 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/MLME.c with mwccarm 1.2/b... |
| 02307b68 | `MLME_IssueAssIndication` | 152 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/MLME.c with mwccarm 1.2/b... |
| 02307c0c | `MLME_IssueDeAuthIndication` | 78 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 02307c64 | `MLME_IssueAuthIndication` | 78 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 02307cbc | `IssueMlmeConfirm` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/MLME.c with mwccarm 1.2/b... |
| 02307d00 | `MLME_BeaconLostTask` | 12 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 02307d18 | `MLME_MeasChanTimeOut` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 02307d38 | `MLME_MeasChannelTask` | 374 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 02307ed8 | `thunk_WStart` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function WStart @ 0x037FB9C8 [veneer... |
| 02307edc | `thunk_WStart` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function WStart @ 0x037FB9C8 [veneer... |
| 02307ee8 | `thunk__u32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 02307eec | `thunk__u32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 02307ef8 | `MLME_AssTimeOut` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 02307f20 | `MLME_AssTask` | 108 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 02307f98 | `MLME_AuthTimeOut` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 02307fc0 | `MLME_AuthTask` | 124 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 02308048 | `MLME_JoinTimeOut` | 24 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 0230806c | `MLME_JoinTask` | 84 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 023080cc | `MLME_ScanTimeOut` | 52 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 0230810c | `MLME_ScanTask` | 286 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 0230824c | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 02308250 | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 02308258 | `MLME_MeasChanReqCmd` | 142 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 023082f8 | `MLME_StartReqCmd` | 282 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 02308430 | `MLME_AssReqCmd` | 148 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 023084d8 | `MLME_DeAuthReqCmd` | 192 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 023085c0 | `MLME_AuthReqCmd` | 136 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 0230865c | `MLME_JoinReqCmd` | 330 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 023087c8 | `MLME_ScanReqCmd` | 216 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 023088b4 | `MLME_PwrMgtReqCmd` | 100 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MLME.c with mwccarm 1.2/ba... |
| 02308928 | `MLME_ResetReqCmd` | 40 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/MLME.c | SDK MLME_ResetReqCmd — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 40 B... |
| 02308950 | `PARAMGET_WepModeReqCmd` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/ParamCmd.c with mwccarm 1.... |
| 0230896c | `PARAMGET_ModeReqCmd` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/ParamCmd.c with mwccarm 1.... |
| 02308988 | `PARAMGET_EnableChannelReqCmd` | 26 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/ParamCmd.c with mwccarm 1.... |
| 023089b0 | `PARAMGET_MacAdrsReqCmd` | 30 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/ParamCmd.c with mwccarm 1.... |
| 023089d8 | `PARAMSET_GameInfoReqCmd` | 66 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/ParamCmd.c with mwccarm 1.... |
| 02308a24 | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 02308a28 | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 02308a30 | `PARAMSET_BcnSendRecvIndReqCmd` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/ParamCmd.c with mwccarm 1.... |
| 02308a5c | `PARAMSET_MaxConnReqCmd` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/ParamCmd.c with mwccarm 1.... |
| 02308aa4 | `PARAMSET_LifeTimeReqCmd` | 156 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/ParamCmd.c with mwccarm 1.... |
| 02308b50 | `PARAMSET_ModeReqCmd` | 52 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/ParamCmd.c with mwccarm 1.... |
| 02308b90 | `PARAMSET_AllReqCmd` | 182 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/ParamCmd.c with mwccarm 1.... |
| 02308c50 | `IntrCarrierSuppresionSignal` | 66 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/DevCmd.c with mwccarm 1.2/... |
| 02308cc4 | `CarrierSuppresionSignal` | 172 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/DevCmd.c with mwccarm 1.2/... |
| 02308dac | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02308db0 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02308db8 | `DEV_TestSignalReqCmd` | 376 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/DevCmd.c with mwccarm 1.2/... |
| 02308f68 | `DEV_GetStateReqCmd` | 18 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/DevCmd.c with mwccarm 1.2/... |
| 02308f84 | `DEV_GetWlInfoReqCmd` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/DevCmd.c with mwccarm 1.2/... |
| 02308fc8 | `thunk_MIi_CpuCopy32` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy32 @ 0x037FF364 ... |
| 02308fcc | `thunk_MIi_CpuCopy32` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy32 @ 0x037FF364 ... |
| 02308fd4 | `DEV_GetVerInfoReqCmd` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/DevCmd.c with mwccarm 1.2/... |
| 0230901c | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02309020 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 02309028 | `DEV_ClearWlInfoReqCmd` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/DevCmd.c with mwccarm 1.2/... |
| 02309054 | `DEV_RebootReqCmd` | 36 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/DevCmd.c with mwccarm 1.2/... |
| 02309080 | `DEV_Class1ReqCmd` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/DevCmd.c with mwccarm 1.2/... |
| 023090c0 | `DEV_IdleReqCmd` | 56 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/DevCmd.c with mwccarm 1.2/... |
| 02309104 | `DEV_ShutdownReqCmd` | 38 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/DevCmd.c with mwccarm 1.2/... |
| 02309134 | `IssueMaDataConfirm` | 30 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/MA.c | SDK IssueMaDataConfirm — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 36... |
| 02309158 | `MA_ClrDataReqCmd` | 56 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/MA.c | SDK MA_ClrDataReqCmd — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 56 B... |
| 02309190 | `MA_TestDataReqCmd` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/MA.c with mwccarm 1.2/bas... |
| 023091dc | `MA_MpReqCmd` | 852 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MA.c with mwccarm 1.2/base... |
| 02309594 | `thunk__u32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 02309598 | `thunk__u32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 023095a0 | `thunk_OS_DisableInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 023095a4 | `thunk_OS_DisableInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 023095ac | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 023095b0 | `thunk_OS_RestoreInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 023095b8 | `thunk_OS_DisableInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 023095bc | `thunk_OS_DisableInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 023095c4 | `thunk__u32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 023095c8 | `thunk__u32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 023095d0 | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 023095d4 | `thunk_OS_RestoreInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 023095dc | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 023095e0 | `thunk_OS_RestoreInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 023095e8 | `MA_KeyDataReqCmd` | 238 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MA.c with mwccarm 1.2/base... |
| 0230970c | `MA_DataReqCmd` | 346 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/MA.c with mwccarm 1.2/base... |
| 0230988c | `SetGameInfoElement` | 214 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 02309978 | `SetDSParamSet` | 44 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 023099ac | `SetSupRateSet` | 122 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 02309a34 | `SetSSIDElement` | 78 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 02309a8c | `InitManHeader` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 02309ad4 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02309ad8 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 02309ae0 | `MakePsPollFrame` | 48 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 02309b28 | `MakeDeAuthFrame` | 74 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 02309b80 | `MakeAuthFrame` | 106 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 02309bfc | `MakeProbeResFrame` | 140 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 02309c98 | `MakeProbeReqFrame` | 92 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 02309d00 | `MakeReAssResFrame` | 228 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 02309df8 | `MakeAssResFrame` | 236 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 02309ef8 | `MakeAssReqFrame` | 110 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 02309f78 | `MakeDisAssFrame` | 74 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 02309fd0 | `UpdateGameInfoElement` | 200 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 0230a0b4 | `MakeBeaconFrame` | 698 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 0230a398 | `StopBeaconFrame` | 16 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 0230a3b4 | `StartBeaconFrame` | 30 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 0230a3e8 | `TxPsPollFrame` | 76 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 0230a448 | `SetManCtrlFrame` | 86 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 0230a4b4 | `MessageDeleteTx` | 100 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 0230a520 | `DeleteAllTxFrames` | 142 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 0230a5c0 | `DeleteTxFrameByAdrs` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 0230a600 | `DeleteTxFrames` | 150 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 0230a6a4 | `ResetTxqPri` | 82 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 0230a710 | `ClearQueuedPri` | 60 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 0230a754 | `thunk___call_via_r2` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function __call_via_r2 @ 0x0380508C ... |
| 0230a758 | `thunk___call_via_r2` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function __call_via_r2 @ 0x0380508C ... |
| 0230a764 | `ClearTxData` | 100 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 0230a7dc | `ClearTxMp` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 0230a830 | `ClearTxKeyData` | 44 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 0230a86c | `TxEndKeyData` | 46 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 0230a8a4 | `TxqEndBroadCast` | 176 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 0230a970 | `TxqEndPsPoll` | 68 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 0230a9c0 | `TxqEndManCtrl` | 654 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 0230ac70 | `TxqEndData` | 262 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 0230ad94 | `CopyTxFrmToMacBuf` | 202 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2... |
| 0230ae80 | `TxqBroadCast` | 108 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 0230af0c | `TxqPri` | 370 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/TxCtrl.c with mwccarm 1.2/... |
| 0230b0ac | `DefragTimerTask` | 64 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230b0f8 | `MoreDefragment` | 416 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230b2b4 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230b2b8 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230b2c0 | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 0230b2c4 | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 0230b2cc | `NewDefragment` | 392 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230b470 | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 0230b474 | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 0230b47c | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230b480 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230b488 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230b48c | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230b494 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230b498 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230b4a0 | `thunk_MI_WaitDma` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_WaitDma @ 0x037FF224 [ve... |
| 0230b4a4 | `thunk_MI_WaitDma` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MI_WaitDma @ 0x037FF224 [ve... |
| 0230b4b0 | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 0230b4b4 | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 0230b4bc | `thunk__u32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 0230b4c0 | `thunk__u32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _u32_div_f @ 0x03804DB0 [ve... |
| 0230b4c8 | `DefragTask` | 214 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2... |
| 0230b5bc | `CheckChallengeText` | 96 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/RxCtrl.c | SDK CheckChallengeText — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 96... |
| 0230b61c | `SetChallengeText` | 78 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/RxCtrl.c | SDK SetChallengeText — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 84 B... |
| 0230b670 | `RxManCtrlTask` | 510 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230b8b4 | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 0230b8b8 | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 0230b8c0 | `ElementChecker` | 540 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230bb08 | `RxCfEndFrame` | 2 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230bb0c | `RxPsPollFrame` | 62 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2... |
| 0230bb54 | `RxDeAuthFrame` | 118 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2... |
| 0230bbd4 | `RxAuthFrame` | 854 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230bf5c | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230bf60 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230bf68 | `RxProbeResFrame` | 562 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230c1ac | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 0230c1b0 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 0230c1b8 | `thunk_MIi_CpuClear32` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear32 @ 0x037FF350... |
| 0230c1bc | `thunk_MIi_CpuClear32` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear32 @ 0x037FF350... |
| 0230c1c4 | `RxProbeReqFrame` | 114 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230c248 | `thunk_MIi_CpuClear32` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear32 @ 0x037FF350... |
| 0230c24c | `thunk_MIi_CpuClear32` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear32 @ 0x037FF350... |
| 0230c254 | `RxReAssResFrame` | 196 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2... |
| 0230c328 | `RxReAssReqFrame` | 236 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230c428 | `thunk_MIi_CpuClear32` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear32 @ 0x037FF350... |
| 0230c42c | `thunk_MIi_CpuClear32` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear32 @ 0x037FF350... |
| 0230c434 | `RxAssResFrame` | 190 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2... |
| 0230c504 | `RxAssReqFrame` | 268 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230c620 | `thunk_MIi_CpuClear32` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear32 @ 0x037FF350... |
| 0230c624 | `thunk_MIi_CpuClear32` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear32 @ 0x037FF350... |
| 0230c62c | `RxDisAssFrame` | 154 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2... |
| 0230c6d0 | `RxBeaconFrame` | 1172 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230cbd8 | `thunk_MIi_CpuClear32` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear32 @ 0x037FF350... |
| 0230cbdc | `thunk_MIi_CpuClear32` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear32 @ 0x037FF350... |
| 0230cbe4 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230cbe8 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230cbf0 | `thunk_MIi_CpuCopy16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230cbf4 | `thunk_MIi_CpuCopy16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuCopy16 @ 0x037FF334 ... |
| 0230cbfc | `thunk__ll_udiv` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _ll_udiv @ 0x0380494C [vene... |
| 0230cc00 | `thunk__ll_udiv` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _ll_udiv @ 0x0380494C [vene... |
| 0230cc08 | `thunk__ll_mul` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _ll_mul @ 0x03804B54 [venee... |
| 0230cc0c | `thunk__ll_mul` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _ll_mul @ 0x03804B54 [venee... |
| 0230cc14 | `thunk_OS_DisableInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 0230cc18 | `thunk_OS_DisableInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_DisableInterrupts @ 0x03... |
| 0230cc20 | `thunk_OS_RestoreInterrupts` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 0230cc24 | `thunk_OS_RestoreInterrupts` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function OS_RestoreInterrupts @ 0x03... |
| 0230cc2c | `RxMpAckFrame` | 132 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230ccd4 | `RxKeyDataFrame` | 140 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230ce0c | `RxMpFrame` | 276 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230cf54 | `RxDataFrameTask` | 532 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/RxCtrl.c with mwccarm 1.2/... |
| 0230d180 | `thunk__s32_div_f` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 0230d184 | `thunk__s32_div_f` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function _s32_div_f @ 0x03804BA4 [ve... |
| 0230d18c | `UpdateApListTask` | 50 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/ApList.c with mwccarm 1.2/... |
| 0230d1c8 | `InitApList` | 32 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/ApList.c with mwccarm 1.2/... |
| 0230d1f0 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 0230d1f4 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 0230d1fc | `UpdateApList` | 218 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/ApList.c with mwccarm 1.2/... |
| 0230d2e4 | `thunk_MIi_CpuClear16` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 0230d2e8 | `thunk_MIi_CpuClear16` | 4 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function MIi_CpuClear16 @ 0x037FF31C... |
| 0230d2f0 | `FLASH_MakeImage` | 154 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/Flash.c with mwccarm 1.2/... |
| 0230d3a0 | `thunk_SPI_Lock` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function SPI_Lock @ 0x03802F38 [vene... |
| 0230d3a4 | `thunk_SPI_Lock` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function SPI_Lock @ 0x03802F38 [vene... |
| 0230d3b0 | `thunk_NVRAM_ReadDataBytes` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function NVRAM_ReadDataBytes @ 0x038... |
| 0230d3b4 | `thunk_NVRAM_ReadDataBytes` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function NVRAM_ReadDataBytes @ 0x038... |
| 0230d3c0 | `thunk_SPI_Unlock` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function SPI_Unlock @ 0x03802EF0 [ve... |
| 0230d3c4 | `thunk_SPI_Unlock` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function SPI_Unlock @ 0x03802EF0 [ve... |
| 0230d3d0 | `FLASH_DirectRead` | 52 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/Flash.c with mwccarm 1.2/... |
| 0230d40c | `FLASH_Read` | 54 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/<part>/sdk/libwl_sp/Flash.c with mwccarm 1.2/b... |
| 0230d44c | `FLASH_Wait` | 46 | thumb | SDK-exact | src/match/arm7gui/sdk/libwl_sp/Flash.c | SDK FLASH_Wait — libwl_sp (NitroSDK-3_2) — byte-identical (relocations masked), 46 B, Thum... |
| 0230d47c | `thunk_NVRAM_ReadStatusRegister` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function NVRAM_ReadStatusRegister @ ... |
| 0230d480 | `thunk_NVRAM_ReadStatusRegister` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function NVRAM_ReadStatusRegister @ ... |
| 0230d48c | `thunk_NVRAM_SoftwareReset` | 2 | thumb | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function NVRAM_SoftwareReset @ 0x038... |
| 0230d490 | `thunk_NVRAM_SoftwareReset` | 8 | arm | VENEER |  | VENEER: linker veneer to the ARM7 boot (Part 2, WRAM) function NVRAM_SoftwareReset @ 0x038... |
| 0230d49c | `FLASH_VerifyCheckSum` | 102 | thumb | MATCH |  | MATCH: recompiled byte-exact from src/match/arm7gui/sdk/libwl_sp/Flash.c with mwccarm 1.2/... |
