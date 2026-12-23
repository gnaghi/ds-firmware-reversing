# ARM9 GUI Firmware Analysis

> **Outdated (2026-10-04):** old base address (0x02000000; the real base is 0x02358B20) and old
> function and screen names. Use `kameware/docs/spec/06_gui_screens.md`, `07_pictochat.md`, `08_download_play.md`
> and `docs/progress.md` instead.

Binary: `arm9gui.bin` loaded at `0x02000000` (110464 bytes, 644 functions)

> **Note (2026-10-02):** the Ghidra program was rebased to the real run address **0x02358B20**
> (Part 3 is decompressed there by the ARM9 boot). Addresses below use the old base 0x02000000:
> add 0x358B20 to get the current Ghidra address.

## Architecture

### Entry point: `gui_main` (0x02000000)

```
gui_main:
  sysinfo = get_sysinfo()          // 0x01fccc14 - bit 8 = DS Lite
  vblank_wait()                     // 0x01fcb360
  state = {current=0, next=0, flag=0}
  gui_hw_init()                     // 0x0200035c
  state.next = is_dslite ? 0xE : 1 // DS Lite starts at boot splash, DS at main menu
  gui_post_init()                   // 0x0200079c

  loop:
    vblank_wait()
    read_input()                    // 0x01fcc124
    ... per-frame BIOS calls ...
    if (is_dslite) dslite_per_frame_handler()  // 0x02007dc8
    gui_pre_dispatch()              // 0x02003894
    gui_state_dispatch(&state)      // 0x02000080
    post_frame()                    // 0x01fcabd4
```

### State Machine: `gui_state_dispatch` (0x02000080)

4-phase lifecycle per screen:
- **Phase 0→1**: `common_init()` + `screenN_init()` → set phase=1
- **Phase 1** (running): `common_update()` + `screenN_update()` → if returns non-zero, phase=2
- **Phase 2** (exit check): `common_exit()` + `screenN_get_next()` → returns next screen ID, phase=3
- **Phase 3** (teardown): `common_teardown()` + `screenN_teardown()` → if done, phase=0

Common functions (all NOPs except init):
- `gui_state_common_init` (0x020038c8): clears palette, reloads theme pal→slot 15, resets blend, inits sprites
- `gui_state_common_update` (0x020038c4): NOP
- `gui_state_common_exit` (0x020038c0): NOP
- `gui_state_common_teardown` (0x020038bc): NOP

## Screen Map

| State | Name | Init | Update | GetNext | Teardown | Evidence |
|-------|------|------|--------|---------|----------|----------|
| 1 | Main Menu | 02000684 | 02000624 | 0200052c | 020004c4 | Palette/theme setup confirmed |
| 2 | Settings List | 02001ac0 | 02001a88 | 02001a30 | 020019e4 | L/R flag, list display |
| 4 | Language | 02002168 | 020020cc | 0200201c | 02001fc0 | 3-bit value, 6 items loop |
| 5 | Theme Select | 020029d4 | 02002768 | 0200272c | 0200267c | Reads theme & 0xF confirmed |
| 6 | Touch Calib? | 02003138 | 02003128 | 02002f68 | 02002ed0 | 3 sprites, apply_touch_calibration nearby, 112-line get_next |
| 7 | Nickname | 02004170 | 02003ef0 | 02003f90 | 02003e48 | Reads FW+0x06 nickname, keyboard_build_tilemap 25x11 |
| 8 | Message | 02004a00 | 020047b8 | 02004858 | 02004714 | Reads FW+0x1C message, same keyboard system |
| 9 | Alarm | 02004eb8 | 02004e60 | 02004d5c | 02004d2c | Reads FW+0x52 alarm_hour/min/enable |
| 10 | Alarm Display | 02005714 | 020056c4 | 02005678 | 02005658 | Also refs alarm data, 4 stages, arrows |
| 11 | Clock/Time | 02005d64 | 02005d10 | 02005cc4 | 02005ca4 | 129-line init, reads time data |
| 12 | Birthday | 02006810 | 020067c0 | 02006758 | 02006738 | Month 1-12, day validation |
| 13 | GBA Screen | 02007164 | 020070d0 | 02007078 | 02007034 | Bit 6 flag, 4 items |
| 14 | Boot Splash | 02007670 | 0200762c | 020075dc | 020075cc | Initial screen on DS Lite |
| 15 | Power Off | 020077b4 | 020077b0 | 02007770 | 0200776c | Sends power cmd 0x42/0x43 |

Note: State 3 is unused (skipped in switch).

## Hardware Init: `gui_hw_init` (0x0200035c)

Key operations:
- Reads theme index from FW user settings at **0x027FFC82** (byte & 0xF)
- Configures SUB_BG0CNT (0x04001008): mode, priority 3
- Clears palette shadow buffers at 0x023BC320 (512B) and 0x023BBB20 (512B)
- **Loads theme palette → slot 15** (offset 0x1E0 = 15*32) from table at 0x023BC720
- DS Lite: brightness 2, calls FUN_02013d3c (backlight init)
- Original DS: brightness 6

## BIOS Functions (0x01FCxxxx)

120 unique external functions. Most important:

| Address | Calls | Name | Signature |
|---------|-------|------|-----------|
| 01fcabc0 | 122 | play_sfx | (u8 sfx_id) |
| 01fcb318 | 85 | get_resource | () → handle |
| 01fcc900 | 62 | load_bg | (u8 bg_id, u8 engine) |
| 01fcafdc | 53 | ? | |
| 01fccc14 | 47 | get_sysinfo | () → ptr, bit8=DSLite |
| 01fcb7f8 | 42 | check_anim_done | (obj, param) → bool |
| 01fcc890 | 39 | check_transition | (id) → bool |
| 01fcb5e8 | 36 | ? | |
| 01fcac1c | 33 | ? | |
| 01fc9ea8 | 27 | set_fade_level | (u8 level) |
| 01fcc540 | 26 | load_cell_screen | (u8 cell_id, u8 engine) |
| 01fcc094 | 24 | create_sprite | (sys, oam_ptr, res_ptr, cell_id) |
| 01fcc108 | 20 | get_sprite_system | () → handle |
| 01fcc4f8 | 20 | check_touch | () → bool |
| 01fcb360 | 3 | vblank_wait | () |
| 01fd511c | 8 | dma_copy16 | (src, dest_off, size) |
| 01fd516c | 6 | dma_copy32 | (src, dest_off, size) |
| 01fd52ec | - | memset_struct | (val, dest, size) |

## Internal Utility Functions

| Address | Calls | Name | Description |
|---------|-------|------|-------------|
| 0201098c | 63 | set_substate | Sets shared state var (0-11) at 0x0239076C |
| 02010c6c | 52 | get_substate | Reads same var |
| 020092e0 | - | keyboard_build_tilemap | Builds 25x11 tile grid for keyboard input |
| 0200915c | - | keyboard_set_cursor_pos | Sets keyboard cursor position |
| 020172c8 | - | heap_alloc | Custom heap allocator |
| 02017234 | - | heap_free | Free with block coalescing |
| 020171f0 | - | mem_copy | memcpy wrapper |
| 02016838 | 25 | vector_ensure_capacity | Dynamic array resize |
| 0200f068 | 13 | queue_event | 4-slot circular event queue |
| 0200f5e4 | - | palette_anim_update | Updates 4 animated palette slots per frame |
| 020075a0 | 20 | check_input_or_touch | Combined button+touch check |
| 02007568 | 20 | handle_touch_input | Touch input with state transitions |
| 020004ac | - | clear_sprite_slots | Clears 8-entry sprite array |

## Firmware User Settings Access Map (base 0x027FFC80)

From GBATEK. Every field and which screens access it:

| Offset | Size | Field | Accessing Screens / Functions |
|--------|------|-------|-------------------------------|
| +0x00 | 2 | version | settings_list, language, theme, several helpers |
| +0x02 | 1 | favorite_color (0-15) | hw_init, common_init, main_menu, theme_select (10 refs) |
| +0x03 | 1 | birthday_month (1-12) | screen12_birthday (4 refs) |
| +0x04 | 1 | birthday_day (1-31) | screen12_birthday |
| +0x06 | 20 | nickname (UTF-16) | screen7_nickname |
| +0x1A | 2 | nickname_length | screen7_nickname |
| +0x1C | 52 | message (UTF-16) | screen8_message |
| +0x50 | 2 | message_length | screen8_message |
| +0x52 | 1 | alarm_hour | screen9_alarm, screen10_alarm_display |
| +0x53 | 1 | alarm_minute | screen9_alarm |
| +0x56 | 1 | alarm_enable (bit 7) | screen9_alarm |
| +0x58 | 4 | touch_cal_adc1 | apply_touch_calibration (2 refs) |
| +0x5C | 2 | touch_cal_scr1 | apply_touch_calibration |
| +0x5E | 4 | touch_cal_adc2 | apply_touch_calibration |
| +0x62 | 2 | touch_cal_scr2 | apply_touch_calibration |
| +0x64 | 2 | lang_flags | settings_list, language, nickname, clock, birthday, gba_screen (16 refs) |
|  | | bit 0-2: language (0-5) | |
|  | | bit 3: GBA screen (0=upper) | |
|  | | bit 4-5: backlight (0-3, DS Lite) | |
|  | | bit 6: autostart | |
| +0x66 | 1 | year | FUN_02013d3c (DS Lite init) |
| +0x68 | 4 | rtc_offset | clock, birthday, DS Lite init |
| +0x70 | 2 | update_counter | |
| +0x72 | 2 | crc16 (over 0x00-0x6F) | |

## Memory Map (RAM work area)

| Address | Content |
|---------|---------|
| 0x027FFC82 | FW user settings: favorite color byte |
| 0x023BC320 | Palette shadow buffer (main, 512B) |
| 0x023BBB20 | Palette shadow buffer (sub, 512B) |
| 0x023BC720 | Theme palette table (16 themes × 32B) |
| 0x0239076C | Current sub-state variable (0-11) |
| 0x02373F4C | Common init flag |
| 0x02375E8C | Keyboard system state struct |

## Subsystems Identified

### Animation/Tween System (0x0200A000)
- `anim_get_value`, `anim_step`, `anim_advance_frame`, `anim_reset`, `anim_is_at_target`
- Frame-based counter animations with two target bounds
- `touch_in_bounds(x, y)`: active area = x:24-251, y:18-97

### Tile Drawing (0x0200A000+)
- `draw_scaled_tile`: draws tiles with 1x/2x/4x scaling
- `draw_single_tile`: basic single tile draw
- `draw_tile_rect`: fills a rectangular tile region

### Event Queue (0x0200F000)
- Circular 4-slot queue: `queue_event`, `event_queue_peek`, `event_queue_dequeue`, `event_queue_reset`
- IRQ-protected (disable/enable interrupts around access)

### Palette/Color System (0x0200F500+)
- `palette_anim_update`: updates 4 animated palette slots per frame
- `palette_blend_step`: alpha crossfade over 10 frames (NDS BLDALPHA format)
- `color_lerp_step`: linear color interpolation over 16 frames
- Linked list of animation descriptors

### Menu Rendering (0x0200F1A0)
- `menu_render_bg_layers`: complex BG layer compositing for main menu

### Menu Navigation (0x02001800+)
- `check_menu_item_confirm/back/touch`: button/touch input per menu item
- `handle_menu_navigation`: dispatches to next screen from item table (+0x14/+0x18/+0x1C/+0x20)

### Keyboard System (0x02009000)
- `keyboard_build_tilemap`: 25×11 tile grid
- `keyboard_set_cursor_pos`: cursor positioning
- `keyboard_init_layout`: language-dependent layout
- `keyboard_get_state`: state accessor

### DS Lite Specific (0x02007D00, 0x02013D00)
- `dslite_per_frame_handler`: per-frame brightness/backlight management
- `dslite_set_backlight(level)`: sets target brightness
- `dslite_brightness_update`: transition management
- `dslite_settings_factory_reset`: clears FW settings, sets defaults (birthday=Jan 1)

### Firmware SPI / Settings (0x02017000+)
- `fw_settings_write`: validates and saves settings to firmware SPI flash
- `fw_load_resource`: loads data resources from firmware
- `spi_register_callback`: registers I/O completion callbacks
- `apply_touch_calibration`: reads FW+0x58 cal data and configures touch system

### IPC Communication (0x02019000)
- `ipc_send_message`: ARM9→ARM7 messaging via vtable
- `compute_console_hash`: derives value from MAC address

### Memory Management (0x02016000-0x02018000)
- `heap_alloc/heap_free`: block allocator with coalescing
- `mem_copy`: memcpy wrapper
- `vector_init/ensure_capacity/copy/destroy/clear`: dynamic array

### Data Decompression (0x02014000-0x02015800)
- `parse_tlv_data`: TLV (Type-Length-Value) parser for firmware resources
- `decompress_data`: 201-line decompression (LZ77/Huffman)

## Code Layout

```
0x02000000-0x0200A000  Screen code (14 screens × 4 callbacks + helpers)
0x0200A000-0x0200B000  Animation/tween + tile drawing
0x0200E000-0x0200F000  (sparse - 2 funcs)
0x0200F000-0x02011000  Event queue + palette animation + menu rendering
0x02011000-0x02013000  Sub-state management + resource loading (48 funcs)
0x02013000-0x02014000  DS Lite specific + wifi beacon
0x02014000-0x02016000  Data parsing + decompression
0x02016000-0x02018000  Memory mgmt (heap, vector, SPI, FW settings)
0x02018000-0x0201A000  IPC communication + misc utilities
```

## Progress

- **644/644 functions named (100%)** via Ghidra MCP + bulk static analysis
- **191/191 BIOS runtime functions named (100%)**
- **1249 DAT_ annotated** with HW register / FW setting / RAM address comments
- Variables renamed in key functions (gui_main, gui_hw_init, theme_select, birthday, etc.)
- Post-processing script: `src/legacy/postprocess.py` (re-runnable after Ghidra updates)
- Full decompilation: `src/legacy/arm9/source/arm9gui_decomp.c` (43K lines, 583KB)
- All 14 screen lifecycles identified
- Entry point and main loop fully analyzed
- Hardware init decoded (registers, palettes, theme)
- Top BIOS functions mapped
- Memory management identified
- Keyboard system identified
