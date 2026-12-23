#!/usr/bin/env python3
"""
render_screens.py - Reconstruct BG screens and sprite cells from DS firmware gui_data.bin

Reads tilemaps, 4bpp tile data, RGB555 palettes, and JNCD sprite/cell data
from the decompressed GUI data (Part 5) and renders everything as PNGs.

Supports theme color replacement (16 themes) for the full DS Lite color set.

Usage:
    python render_screens.py <gui_data.bin> [output_dir] [--theme N]
    python render_screens.py <gui_data.bin> [output_dir] --all-themes
"""

import sys
import os
import struct
import argparse
from PIL import Image, ImageDraw, ImageFont

# --------------------------------------------------------------------------
# gui_data.bin layout (DS Lite firmware)
# --------------------------------------------------------------------------

# BG tile data: 4bpp, 8x8 tiles, 32 bytes/tile
# Starts at 0x09CF0 - verified by matching against gfx_extract .4bpp output
# All 1727 tiles (55272 bytes) start here
TILE_BASE = 0x09CF0
MAX_TILE_INDEX = 331  # highest tile index used in any tilemap
BYTES_PER_TILE = 32

# Palette region: 177 consecutive 16-color palettes (32 bytes each)
# Spans from 0x174D8 to 0x18AF8 (right before first JNCD)
PAL_BASE = 0x174D8
PAL_TOTAL_COUNT = 177
COLORS_PER_PAL = 16
BYTES_PER_PAL = 32

# BG palette slots 0-15 are the first 16 palettes at PAL_BASE
BG_PAL_COUNT = 16

# SCREEN palettes: the firmware replaces INIT palettes with these for menu display
# (FUN_02000684 line 536 copies 512 bytes from 0x176D8 over the INIT set)
SCREEN_PAL_BASE = 0x176D8

# Theme palettes for slot 15: indices 32-47 relative to PAL_BASE (at 0x178D8)
# These replace BG palette slot 15 at runtime (frame/border colors)
THEME15_PAL_START = 32

# Theme palettes for slot 7: indices 86-101 relative to PAL_BASE (at 0x17F98)
# These replace BG palette slot 7 at runtime (gradient/accent colors)
THEME7_PAL_START = 86
THEME_COUNT = 16
THEME_NAMES = [
    "Pink",       # 0  - idx 86
    "Dark Gray",  # 1  - idx 87
    "Brown",      # 2  - idx 88
    "Red",        # 3  - idx 89
    "Light Pink",  # 4  - idx 90
    "Orange",     # 5  - idx 91
    "Yellow",     # 6  - idx 92
    "Lime",       # 7  - idx 93
    "Green",      # 8  - idx 94 (DS Lite default)
    "Dark Green",  # 9  - idx 95
    "Turquoise",  # 10 - idx 96
    "Light Blue",  # 11 - idx 97
    "Blue",       # 12 - idx 98
    "Dark Blue",  # 13 - idx 99
    "Purple",     # 14 - idx 100
    "Violet",     # 15 - idx 101
]

# SCREEN palette slots 0-7 contain theme-dependent color variants for BG palette slot 0.
# The firmware loads these into slot 0 at runtime for dialog/settings screens.
# SCREEN 0=browns, 1=pinks, 2=yellows, 3=greens, 4=teals, 5=blues, 6=purples, 7=reds
# Mapping: theme index -> SCREEN palette slot for slot 0 colors
THEME_TO_SCREEN0 = [
    7,  # 0  Pink       -> reds/pinks
    0,  # 1  Dark Gray  -> browns (neutral)
    0,  # 2  Brown      -> browns
    7,  # 3  Red        -> reds
    1,  # 4  Light Pink -> pinks
    2,  # 5  Orange     -> yellows/warm
    2,  # 6  Yellow     -> yellows
    3,  # 7  Lime       -> greens
    3,  # 8  Green      -> greens
    4,  # 9  Dark Green -> teals
    4,  # 10 Turquoise  -> teals
    5,  # 11 Light Blue -> blues
    5,  # 12 Blue       -> blues
    5,  # 13 Dark Blue  -> blues
    6,  # 14 Purple     -> purples
    6,  # 15 Violet     -> purples
]

# Tilemap definitions: (offset, data_rows, name, description, palette_set, scroll_x)
# All tilemaps are 32 tiles wide (standard NDS BG format, 256 pixels wide).
# data_rows = number of rows that contain actual tile data.
# palette_set: "screen" = SCREEN palettes (0x176D8), "init" = INIT palettes (0x174D8)
#   - Menu screen (FUN_02000684) loads SCREEN palettes -> tilemaps using slots 7,8,15
#   - Settings/dialog (FUN_020038c8) loads INIT palettes -> tilemaps using slots 0,1,9,11
# scroll_x: BG horizontal scroll offset in tiles (0 = no scroll).
#   The firmware uses BGHOFS to scroll these tilemaps so the seam (cols 12-15 zeros
#   for list_bg_pattern, or first/last row half-zero patterns) is positioned off-screen.
#   scroll_x=16 means the visible screen starts at tilemap column 16.
TILEMAPS = [
    # (offset,  rows, name,                  description,                              pal_set,  scroll_x)
    (0x123C0,   32, "checkerboard",         "32x32 tiling pattern (wraps for BG)",    "screen", 0),
    (0x12CA0,   18, "panel_dialog",         "Dialog/panel frame with rounded corners", "init",   0),
    (0x135A0,    5, "splash_logo",          "Boot splash / Nintendo logo area",        "init",   0),
    (0x13CE0,   15, "settings",             "Settings screen with toggle areas",       "init",   0),
    (0x143A0,   33, "menu_background",      "Main menu background (gradient bars)",    "screen", 16),
    (0x14CA0,   16, "calendar_grid",        "Calendar date grid overlay",              "init",   0),
    (0x154E0,    6, "widget_scrollbar",     "Scrollbar widget (narrow, cols 21-28)",   "init",   0),
    (0x15BA0,   61, "list_bg_pattern",      "Scrollable list background pattern",      "screen", 16),
    (0x16BA0,    4, "status_bar",           "Top status bar (battery, wifi, clock)",   "screen", 16),
    (0x16EA0,    3, "minimal_bar",          "Minimal top bar variant",                 "screen", 16),
    (0x17020,   14, "bottom_fill",          "Bottom screen fill / gradient",           "screen", 16),
]

# JNCD sprite/cell data sections
JNCD_SECTIONS = [
    (0x18AF8, 48,  0x1C, 0x13C, 0x400, 14464),   # JNCD 0: 48 cells, 452 tiles
    (0x1C778, 150, 0x1C, 0x3A0, 0x2044, 67840),   # JNCD 1: 150 cells, 2120 tiles
    (0x2F0BC, 1,   0x1C, 0x24,  0x54,   256),      # JNCD 2: 1 cell, 8 tiles
    (0x2F210, 11,  0x1C, 0x60,  0xF0,   11776),    # JNCD 3: 11 cells, 368 tiles
]

# NDS OAM sprite size table: (shape, size_bits) -> (width, height)
OAM_SIZES = {
    (0, 0): (8, 8),    (0, 1): (16, 16),  (0, 2): (32, 32),  (0, 3): (64, 64),
    (1, 0): (16, 8),   (1, 1): (32, 8),   (1, 2): (32, 16),  (1, 3): (64, 32),
    (2, 0): (8, 16),   (2, 1): (8, 32),   (2, 2): (16, 32),  (2, 3): (32, 64),
}


# --------------------------------------------------------------------------
# Color conversion
# --------------------------------------------------------------------------

def rgb555_to_rgb(val):
    """Convert a 15-bit NDS RGB555 value to (R, G, B) tuple.
    Uses proper 5-to-8 bit expansion: (v << 3) | (v >> 2) maps 31 -> 255.
    """
    r5 = val & 0x1F
    g5 = (val >> 5) & 0x1F
    b5 = (val >> 10) & 0x1F
    r = (r5 << 3) | (r5 >> 2)
    g = (g5 << 3) | (g5 >> 2)
    b = (b5 << 3) | (b5 >> 2)
    return (r, g, b)


def rgb555_to_rgba(val, transparent_zero=False, color_index=0):
    """Convert RGB555 to RGBA, with optional transparency for color 0."""
    r, g, b = rgb555_to_rgb(val)
    if transparent_zero and color_index == 0:
        return (r, g, b, 0)
    return (r, g, b, 255)


# --------------------------------------------------------------------------
# Palette handling
# --------------------------------------------------------------------------

def read_palette(data, offset):
    """Read a single 16-color palette from data at the given offset."""
    pal = []
    for c in range(COLORS_PER_PAL):
        val = struct.unpack_from('<H', data, offset + c * 2)[0]
        pal.append(rgb555_to_rgb(val))
    return pal


def read_all_bg_palettes(data, use_screen=True):
    """Read all 16 BG palette slots.

    use_screen=True (default): reads SCREEN palettes at 0x176D8, which is what
    the firmware loads for menu display (FUN_02000684 copies these over INIT).
    use_screen=False: reads INIT palettes at 0x174D8 (boot/splash only).
    """
    base = SCREEN_PAL_BASE if use_screen else PAL_BASE
    palettes = []
    for p in range(BG_PAL_COUNT):
        pal = read_palette(data, base + p * BYTES_PER_PAL)
        palettes.append(pal)
    return palettes


def read_theme7_palette(data, theme_index):
    """Read theme palette for slot 7 (gradient/accent). Index 0-15."""
    pal_idx = THEME7_PAL_START + theme_index
    return read_palette(data, PAL_BASE + pal_idx * BYTES_PER_PAL)


def read_theme15_palette(data, theme_index):
    """Read theme palette for slot 15 (frame/border). Index 0-15."""
    pal_idx = THEME15_PAL_START + theme_index
    return read_palette(data, PAL_BASE + pal_idx * BYTES_PER_PAL)


def apply_theme(palettes, data, theme_index):
    """
    Apply a theme to the BG palettes (common: slots 7 and 15).
    - Slot 7 gets gradient/accent colors from THEME7 array (0x17F98)
    - Slot 15 gets frame/border colors from THEME15 array (0x178D8)
    Returns a new list of palettes with the theme applied.
    """
    themed = [list(p) for p in palettes]  # deep copy
    themed[7] = read_theme7_palette(data, theme_index)
    themed[15] = read_theme15_palette(data, theme_index)
    return themed


def build_dialog_palettes(data, theme_index):
    """
    Build the palette set used for dialog/settings/calendar screens.

    Base: INIT palettes (0x174D8) - loaded by FUN_020038c8.
    Slot 0: overridden with SCREEN palette matching the theme's color family.
            (The firmware animation system dynamically loads this at runtime.)
    Slot 7: THEME7[theme] gradient/accent colors.
    Slot 15: THEME15[theme] frame/border colors.
    """
    pals = read_all_bg_palettes(data, use_screen=False)  # INIT base
    # Override slot 0 with the theme-matched SCREEN palette
    screen_slot = THEME_TO_SCREEN0[theme_index]
    pals[0] = read_palette(data, SCREEN_PAL_BASE + screen_slot * BYTES_PER_PAL)
    pals[7] = read_theme7_palette(data, theme_index)
    pals[15] = read_theme15_palette(data, theme_index)
    return pals


def build_menu_palettes(data, theme_index):
    """
    Build the palette set used for the main menu screen.

    Base: SCREEN palettes (0x176D8) - loaded by FUN_02000684.
    Slot 7: THEME7[theme] gradient/accent colors.
    Slot 15: THEME15[theme] frame/border colors.
    Menu tilemaps only reference slots 7, 8, and 15.
    """
    pals = read_all_bg_palettes(data, use_screen=True)  # SCREEN base
    pals[7] = read_theme7_palette(data, theme_index)
    pals[15] = read_theme15_palette(data, theme_index)
    return pals


# --------------------------------------------------------------------------
# Tile decoding
# --------------------------------------------------------------------------

def decode_tile_4bpp(data, tile_offset):
    """
    Decode one 8x8 4bpp tile into an 8x8 array of palette indices.
    Each byte holds two pixels: low nibble = left pixel, high nibble = right pixel.
    """
    pixels = []
    for row in range(8):
        row_pixels = []
        for col_pair in range(4):
            byte_off = tile_offset + row * 4 + col_pair
            if byte_off >= len(data):
                row_pixels.extend([0, 0])
                continue
            b = data[byte_off]
            row_pixels.append(b & 0x0F)
            row_pixels.append((b >> 4) & 0x0F)
        pixels.append(row_pixels)
    return pixels


# --------------------------------------------------------------------------
# Tilemap rendering
# --------------------------------------------------------------------------

def render_tilemap(data, palettes, tm_offset, tm_rows, name,
                   transparent_bg=False, bg_color=(0, 0, 0),
                   scroll_x=0):
    """
    Render a BG tilemap to a PIL Image.

    All tilemaps are 32 tiles wide (standard NDS BG map format).
    tm_rows specifies how many rows of data to render.

    scroll_x: horizontal scroll offset in tiles (0-31). When nonzero, the
    output image starts at tilemap column scroll_x and wraps around, simulating
    the NDS BGHOFS register. This removes the scroll seam artifacts where
    tilemap entries are zero because they fall in the wrap region.

    Each 16-bit tilemap entry:
      bits 0-9:   tile index
      bit 10:     horizontal flip
      bit 11:     vertical flip
      bits 12-15: palette slot index
    """
    width_tiles = 32
    height_tiles = tm_rows

    if height_tiles <= 0:
        return None

    img_w = width_tiles * 8  # 256
    img_h = height_tiles * 8

    if transparent_bg:
        img = Image.new('RGBA', (img_w, img_h), (0, 0, 0, 0))
    else:
        img = Image.new('RGBA', (img_w, img_h), bg_color + (255,))

    pixels = img.load()

    for ty in range(height_tiles):
        for tx in range(width_tiles):
            # Apply horizontal scroll: read from (tx + scroll_x) % 32
            src_col = (tx + scroll_x) % width_tiles
            entry_off = tm_offset + (ty * width_tiles + src_col) * 2
            if entry_off + 2 > len(data):
                continue

            entry = struct.unpack_from('<H', data, entry_off)[0]
            tile_idx = entry & 0x3FF
            hflip = bool(entry & 0x400)
            vflip = bool(entry & 0x800)
            pal_idx = (entry >> 12) & 0xF

            # Entry 0x0000 means "no tile" (transparent/backdrop) on the NDS.
            # Tile 0 is valid but only when referenced with non-zero palette/flip bits
            # (e.g., entry 0x7000 = tile 0 with palette 7).
            if entry == 0:
                continue
            if tile_idx > MAX_TILE_INDEX:
                continue

            tile_data_off = TILE_BASE + tile_idx * BYTES_PER_TILE
            tile_pixels = decode_tile_4bpp(data, tile_data_off)
            pal = palettes[pal_idx] if pal_idx < len(palettes) else palettes[0]

            for py in range(8):
                for px in range(8):
                    src_y = (7 - py) if vflip else py
                    src_x = (7 - px) if hflip else px
                    color_idx = tile_pixels[src_y][src_x]

                    # Color index 0 = transparent on NDS
                    if color_idx == 0:
                        continue

                    color = pal[color_idx] if color_idx < len(pal) else (0, 0, 0)
                    pixels[tx * 8 + px, ty * 8 + py] = color + (255,)

    return img


def render_tilemap_screen(data, palettes, tm_offset, tm_rows, name,
                          screen_w=256, screen_h=192, scroll_x=0):
    """
    Render a tilemap as it would appear on a 256x192 DS screen.

    Applies horizontal scroll offset (in tiles) to simulate BGHOFS, then
    crops to the visible 256x192 screen area.
    """
    full_img = render_tilemap(data, palettes, tm_offset, tm_rows, name,
                              transparent_bg=True, scroll_x=scroll_x)
    if full_img is None:
        return None

    # For tilemaps that fit within screen dimensions, return as-is
    actual_h = tm_rows * 8
    if actual_h <= screen_h:
        return full_img

    # For larger tilemaps, crop to screen size
    return full_img.crop((0, 0, min(screen_w, full_img.width),
                          min(screen_h, full_img.height)))


def render_tilemap_pixel_scroll(data, palettes, tm_offset, tm_rows, name,
                                hofs=0, vofs=0, screen_w=256, screen_h=192,
                                transparent_bg=False, bg_color=(0, 0, 0)):
    """
    Render a tilemap with pixel-level BG scroll offsets, as the NDS hardware does.

    The NDS BG system wraps both horizontally (256px for 32-tile BG) and
    vertically (256px for standard 256x256 BG).  BGHOFS and BGVOFS are pixel
    offsets: the visible screen starts at (hofs, vofs) in the BG map space
    and wraps around at the BG boundaries.

    The tilemap data covers tm_rows rows; rows beyond that in the 256px-tall
    BG space are transparent (no tile data).

    Returns a 256x192 RGBA image (or screen_w x screen_h).
    """
    width_tiles = 32
    height_tiles = tm_rows
    map_w = 256   # NDS BG map width (32 tiles)
    map_h = 256   # NDS BG map height (32 tiles for standard 256x256)

    if height_tiles <= 0:
        return None

    if transparent_bg:
        img = Image.new('RGBA', (screen_w, screen_h), (0, 0, 0, 0))
    else:
        img = Image.new('RGBA', (screen_w, screen_h), bg_color + (255,))

    pixels = img.load()

    # Pre-decode all tiles referenced by the tilemap to avoid redundant work
    tile_cache = {}

    for sy in range(screen_h):
        src_y = (vofs + sy) % map_h
        tile_row = src_y // 8
        tile_py = src_y % 8

        if tile_row >= height_tiles:
            continue

        for sx in range(screen_w):
            src_x = (hofs + sx) % map_w
            tile_col = src_x // 8
            tile_px = src_x % 8

            entry_off = tm_offset + (tile_row * width_tiles + tile_col) * 2
            if entry_off + 2 > len(data):
                continue

            entry = struct.unpack_from('<H', data, entry_off)[0]
            if entry == 0:
                continue

            tile_idx = entry & 0x3FF
            hflip = bool(entry & 0x400)
            vflip = bool(entry & 0x800)
            pal_idx = (entry >> 12) & 0xF

            if tile_idx > MAX_TILE_INDEX:
                continue

            # Decode tile (cached)
            if tile_idx not in tile_cache:
                tile_data_off = TILE_BASE + tile_idx * BYTES_PER_TILE
                tile_cache[tile_idx] = decode_tile_4bpp(data, tile_data_off)

            tile_pixels = tile_cache[tile_idx]
            pal = palettes[pal_idx] if pal_idx < len(palettes) else palettes[0]

            actual_py = (7 - tile_py) if vflip else tile_py
            actual_px = (7 - tile_px) if hflip else tile_px
            color_idx = tile_pixels[actual_py][actual_px]

            if color_idx == 0:
                continue

            color = pal[color_idx] if color_idx < len(pal) else (0, 0, 0)
            pixels[sx, sy] = color + (255,)

    return img


# --------------------------------------------------------------------------
# JNCD Cell/Sprite rendering
# --------------------------------------------------------------------------

def render_jncd_tileset(data, jncd_offset, tile_rel_offset, tile_size,
                        palettes, display_width=16):
    """
    Render all tiles from a JNCD section as a tile sheet.
    Uses palette slot 7 (theme) and palette slot 0 as the primary palettes.
    """
    abs_tile_off = jncd_offset + tile_rel_offset
    n_tiles = tile_size // BYTES_PER_TILE

    if n_tiles == 0:
        return None

    # Choose display width
    if n_tiles <= 16:
        display_width = max(n_tiles, 1)
    elif n_tiles <= 64:
        display_width = 8

    rows = (n_tiles + display_width - 1) // display_width
    img_w = display_width * 8
    img_h = rows * 8

    img = Image.new('RGBA', (img_w, img_h), (0, 0, 0, 0))
    pixels = img.load()

    for t in range(n_tiles):
        tx = (t % display_width) * 8
        ty = (t // display_width) * 8
        tile_off = abs_tile_off + t * BYTES_PER_TILE
        tile_pixels = decode_tile_4bpp(data, tile_off)

        for py in range(8):
            for px in range(8):
                color_idx = tile_pixels[py][px]
                if color_idx == 0:
                    continue
                # Use palette 7 for the primary color (theme palette)
                pal = palettes[7]
                color = pal[color_idx] if color_idx < len(pal) else (128, 128, 128)
                pixels[tx + px, ty + py] = color + (255,)

    return img


def render_jncd_cell(data, jncd_offset, cell_index, palettes):
    """
    Render a single cell/sprite from a JNCD section.

    Cell list format (6 bytes per cell):
      byte 0: cell width (pixels)
      byte 1: cell height (pixels)
      bytes 2-3: OAM start index (u16 LE)
      bytes 4-5: OAM entry count (u16 LE)

    OAM format (6 bytes per entry, NDS-style):
      attr0 (u16): bits 0-7 = Y position, bits 14-15 = shape
      attr1 (u16): bits 0-8 = X position, bit 12 = hflip, bit 13 = vflip,
                   bits 14-15 = size
      attr2 (u16): bits 0-9 = tile number, bits 12-15 = palette
    """
    # Parse JNCD header
    cell_count = struct.unpack_from('<H', data, jncd_offset + 6)[0]
    cell_list_rel = struct.unpack_from('<I', data, jncd_offset + 8)[0]
    oam_rel = struct.unpack_from('<I', data, jncd_offset + 12)[0]
    tile_rel = struct.unpack_from('<I', data, jncd_offset + 16)[0]

    if cell_index >= cell_count:
        return None

    cell_list_abs = jncd_offset + cell_list_rel
    oam_abs = jncd_offset + oam_rel
    tile_abs = jncd_offset + tile_rel

    # Read cell entry
    cell_off = cell_list_abs + cell_index * 6
    cell_w = data[cell_off]
    cell_h = data[cell_off + 1]
    oam_start = struct.unpack_from('<H', data, cell_off + 2)[0]
    oam_count = struct.unpack_from('<H', data, cell_off + 4)[0]

    if cell_w == 0 or cell_h == 0:
        return None

    img = Image.new('RGBA', (cell_w, cell_h), (0, 0, 0, 0))
    pixels = img.load()

    for o in range(oam_count):
        oam_off = oam_abs + (oam_start + o) * 6
        if oam_off + 6 > len(data):
            continue

        attr0 = struct.unpack_from('<H', data, oam_off)[0]
        attr1 = struct.unpack_from('<H', data, oam_off + 2)[0]
        attr2 = struct.unpack_from('<H', data, oam_off + 4)[0]

        # Check for disabled OBJ: when rot/scale flag (bit 8) = 0 and
        # OBJ disable (bit 9) = 1, the sprite is hidden
        rot_scale = (attr0 >> 8) & 1
        if not rot_scale and (attr0 >> 9) & 1:
            continue  # OBJ is disabled/hidden

        y = attr0 & 0xFF
        if y > 127:
            y -= 256
        shape = (attr0 >> 14) & 3

        x = attr1 & 0x1FF
        if x > 255:
            x -= 512
        hflip = bool(attr1 & 0x1000)
        vflip = bool(attr1 & 0x2000)
        size_bits = (attr1 >> 14) & 3

        tile_num = attr2 & 0x3FF
        pal_num = (attr2 >> 12) & 0xF

        spr_dims = OAM_SIZES.get((shape, size_bits), (8, 8))
        spr_w, spr_h = spr_dims
        pal = palettes[pal_num] if pal_num < len(palettes) else palettes[0]

        # Render this OAM sprite part
        tiles_per_row = spr_w // 8
        tiles_per_col = spr_h // 8

        for tile_row in range(tiles_per_col):
            for tile_col in range(tiles_per_row):
                # NDS 1D tile mapping: tiles are sequential
                t_idx = tile_num + tile_row * tiles_per_row + tile_col
                t_off = tile_abs + t_idx * BYTES_PER_TILE
                if t_off + BYTES_PER_TILE > len(data):
                    continue

                tile_pixels = decode_tile_4bpp(data, t_off)

                for py in range(8):
                    for px in range(8):
                        src_y = (7 - py) if vflip else py
                        src_x = (7 - px) if hflip else px
                        color_idx = tile_pixels[src_y][src_x]
                        if color_idx == 0:
                            continue

                        # Calculate destination with flip handling
                        if hflip:
                            dest_tile_col = tiles_per_row - 1 - tile_col
                        else:
                            dest_tile_col = tile_col
                        if vflip:
                            dest_tile_row = tiles_per_col - 1 - tile_row
                        else:
                            dest_tile_row = tile_row

                        dest_x = x + dest_tile_col * 8 + px
                        dest_y = y + dest_tile_row * 8 + py

                        if 0 <= dest_x < cell_w and 0 <= dest_y < cell_h:
                            color = pal[color_idx] if color_idx < len(pal) else (128, 128, 128)
                            pixels[dest_x, dest_y] = color + (255,)

    return img


def render_all_cells(data, jncd_offset, palettes):
    """Render all cells from a JNCD section and return as a list of images."""
    cell_count = struct.unpack_from('<H', data, jncd_offset + 6)[0]
    cells = []
    for i in range(cell_count):
        img = render_jncd_cell(data, jncd_offset, i, palettes)
        if img is not None:
            cells.append((i, img))
    return cells


# --------------------------------------------------------------------------
# Composite / overview image generation
# --------------------------------------------------------------------------

def create_palette_overview(palettes, scale=2):
    """Create a visual overview of all 16 BG palette slots."""
    cols = COLORS_PER_PAL
    rows = BG_PAL_COUNT
    cell_size = 8 * scale
    img = Image.new('RGB', (cols * cell_size, rows * cell_size), (32, 32, 32))
    draw = ImageDraw.Draw(img)

    for p in range(rows):
        for c in range(cols):
            x0 = c * cell_size
            y0 = p * cell_size
            color = palettes[p][c]
            draw.rectangle([x0, y0, x0 + cell_size - 1, y0 + cell_size - 1],
                           fill=color)

    return img


def create_theme_overview(data, scale=2):
    """Create a visual overview of all 16 theme palettes."""
    cell_size = 8 * scale
    cols = COLORS_PER_PAL
    rows = THEME_COUNT
    img = Image.new('RGB', (cols * cell_size, rows * cell_size + 20 * rows), (32, 32, 32))
    draw = ImageDraw.Draw(img)

    for t in range(rows):
        pal = read_theme7_palette(data, t)
        y_base = t * (cell_size + 20)

        # Draw theme name
        try:
            draw.text((4, y_base + 2), f"Theme {t}: {THEME_NAMES[t]}", fill=(255, 255, 255))
        except Exception:
            pass

        for c in range(cols):
            x0 = c * cell_size
            y0 = y_base + 16
            color = pal[c]
            draw.rectangle([x0, y0, x0 + cell_size - 1, y0 + cell_size - 1],
                           fill=color)

    return img


def create_composite(screen_images, title="DS Firmware BG Screens", cols=3):
    """
    Create a composite image showing all rendered screens in a grid.
    screen_images: list of (name, PIL.Image) tuples
    """
    if not screen_images:
        return None

    padding = 8
    label_h = 20

    # Calculate grid dimensions
    n = len(screen_images)
    rows = (n + cols - 1) // cols

    # Find max dimensions per column
    max_w = max(img.width for _, img in screen_images)
    max_h = max(img.height for _, img in screen_images)

    cell_w = max_w + padding * 2
    cell_h = max_h + padding * 2 + label_h

    total_w = cols * cell_w + padding
    total_h = rows * cell_h + padding + 30  # extra for title

    composite = Image.new('RGB', (total_w, total_h), (48, 48, 48))
    draw = ImageDraw.Draw(composite)

    # Title
    try:
        draw.text((padding, 4), title, fill=(255, 255, 255))
    except Exception:
        pass

    for i, (name, img) in enumerate(screen_images):
        col = i % cols
        row = i // cols

        x = col * cell_w + padding
        y = row * cell_h + padding + 30

        # Background for this cell
        draw.rectangle([x, y, x + cell_w - 1, y + cell_h - 1],
                       fill=(24, 24, 24), outline=(80, 80, 80))

        # Label
        try:
            draw.text((x + 4, y + 2), name, fill=(200, 200, 200))
        except Exception:
            pass

        # Paste image (convert RGBA to RGB on dark bg)
        paste_x = x + padding
        paste_y = y + label_h

        if img.mode == 'RGBA':
            bg = Image.new('RGB', img.size, (0, 0, 0))
            bg.paste(img, mask=img.split()[3])
            composite.paste(bg, (paste_x, paste_y))
        else:
            composite.paste(img, (paste_x, paste_y))

    return composite


def create_cell_sheet(cells, jncd_name, max_cols=8):
    """
    Create a sheet showing all rendered cells from a JNCD section.
    """
    if not cells:
        return None

    padding = 4
    label_h = 16

    # Calculate layout
    max_w = max(img.width for _, img in cells)
    max_h = max(img.height for _, img in cells)

    cell_w = max(max_w + padding * 2, 40)
    cell_h = max_h + padding * 2 + label_h

    n = len(cells)
    cols = min(n, max_cols)
    rows = (n + cols - 1) // cols

    total_w = cols * cell_w + padding
    total_h = rows * cell_h + padding + 24

    sheet = Image.new('RGB', (total_w, total_h), (32, 32, 32))
    draw = ImageDraw.Draw(sheet)

    try:
        draw.text((4, 2), jncd_name, fill=(200, 200, 200))
    except Exception:
        pass

    for i, (cell_idx, img) in enumerate(cells):
        col = i % cols
        row = i // cols

        x = col * cell_w + padding
        y = row * cell_h + padding + 24

        draw.rectangle([x, y, x + cell_w - 1, y + cell_h - 1],
                       fill=(16, 16, 16), outline=(64, 64, 64))

        try:
            draw.text((x + 2, y + 1), f"#{cell_idx}", fill=(160, 160, 160))
        except Exception:
            pass

        paste_x = x + padding
        paste_y = y + label_h

        if img.mode == 'RGBA':
            # Draw checkerboard background for transparency
            for cy in range(img.height):
                for cx in range(img.width):
                    check = ((cx // 4) + (cy // 4)) % 2
                    bg_c = (200, 200, 200) if check else (160, 160, 160)
                    sheet.putpixel((paste_x + cx, paste_y + cy), bg_c)
            sheet.paste(img, (paste_x, paste_y), img)
        else:
            sheet.paste(img, (paste_x, paste_y))

    return sheet


# --------------------------------------------------------------------------
# Main
# --------------------------------------------------------------------------

def main():
    parser = argparse.ArgumentParser(
        description="Render DS firmware GUI screens from gui_data.bin")
    parser.add_argument("gui_data", help="Path to decompressed gui_data.bin")
    parser.add_argument("output_dir", nargs="?", default="screens_final",
                        help="Output directory (default: screens_final)")
    parser.add_argument("--theme", type=int, default=8,
                        help="Theme index 0-15 (default: 8 = Green)")
    parser.add_argument("--all-themes", action="store_true",
                        help="Render all 16 themes")
    parser.add_argument("--no-cells", action="store_true",
                        help="Skip JNCD cell/sprite rendering")
    args = parser.parse_args()

    with open(args.gui_data, 'rb') as f:
        data = f.read()

    print(f"Loaded {len(data)} bytes from {args.gui_data}")
    os.makedirs(args.output_dir, exist_ok=True)

    # --- Read palette sets ---
    print(f"INIT palettes at 0x{PAL_BASE:05X}, SCREEN palettes at 0x{SCREEN_PAL_BASE:05X}")

    # --- Palette overviews ---
    pal_init = create_palette_overview(read_all_bg_palettes(data, use_screen=False))
    pal_init.save(os.path.join(args.output_dir, "palettes_init.png"))

    pal_screen = create_palette_overview(read_all_bg_palettes(data, use_screen=True))
    pal_screen.save(os.path.join(args.output_dir, "palettes_screen.png"))

    theme_img = create_theme_overview(data)
    theme_img.save(os.path.join(args.output_dir, "palettes_themes.png"))
    print(f"  Saved palette overviews")

    # --- Determine which themes to render ---
    if args.all_themes:
        themes_to_render = list(range(THEME_COUNT))
    else:
        themes_to_render = [args.theme]

    for theme_idx in themes_to_render:
        if theme_idx < 0 or theme_idx >= THEME_COUNT:
            print(f"  Warning: theme {theme_idx} out of range, skipping")
            continue

        theme_name = THEME_NAMES[theme_idx]
        print(f"\n=== Rendering with Theme {theme_idx}: {theme_name} ===")

        # Build palette sets for menu and dialog screens
        menu_pals = build_menu_palettes(data, theme_idx)
        dialog_pals = build_dialog_palettes(data, theme_idx)

        # Create theme subdirectory if rendering multiple themes
        if len(themes_to_render) > 1:
            theme_dir = os.path.join(args.output_dir,
                                     f"theme_{theme_idx:02d}_{theme_name.lower().replace(' ', '_')}")
        else:
            theme_dir = args.output_dir
        os.makedirs(theme_dir, exist_ok=True)

        # Save themed palette overviews
        for pname, pdata in [("menu", menu_pals), ("dialog", dialog_pals)]:
            pimg = create_palette_overview(pdata)
            pimg.save(os.path.join(theme_dir, f"palettes_{pname}.png"))

        # --- Render all tilemaps ---
        screen_images = []
        total = 0

        for tm_offset, tm_rows, name, desc, pal_set, scroll_x in TILEMAPS:
            # Select correct palette set for this tilemap
            palettes = menu_pals if pal_set == "screen" else dialog_pals

            # Render full tilemap (raw, no scroll -- for reference)
            full_img = render_tilemap(data, palettes, tm_offset, tm_rows, name)
            if full_img is None:
                print(f"  Skipped {name}: no data")
                continue

            full_path = os.path.join(theme_dir, f"{name}_raw.png")
            full_img.save(full_path)
            total += 1

            # Render scrolled tilemap (as the DS would display it)
            scrolled_img = render_tilemap(data, palettes, tm_offset, tm_rows, name,
                                          scroll_x=scroll_x)
            scroll_path = os.path.join(theme_dir, f"{name}.png")
            scrolled_img.save(scroll_path)
            print(f"  [{scrolled_img.width:3d}x{scrolled_img.height:3d}] {scroll_path}"
                  f"{f' (scroll_x={scroll_x})' if scroll_x else ''}")
            total += 1

            screen_images.append((name, scrolled_img))

            # For tilemaps taller than 192px, also save a 256x192 crop
            if scrolled_img.height > 192:
                crop = scrolled_img.crop((0, 0, 256, 192))
                crop_path = os.path.join(theme_dir, f"{name}_192.png")
                crop.save(crop_path)
                total += 1

            # For the checkerboard (32x32 = 256x256), also render screen-sized crop
            if name == "checkerboard" and scrolled_img.height >= 256:
                crop = scrolled_img.crop((0, 0, 256, 192))
                crop_path = os.path.join(theme_dir, f"{name}_screen.png")
                crop.save(crop_path)
                total += 1

        # --- Composite view ---
        if screen_images:
            composite = create_composite(
                screen_images,
                title=f"DS Firmware BG Screens - Theme {theme_idx}: {theme_name}",
                cols=3
            )
            if composite:
                comp_path = os.path.join(theme_dir, "composite_all.png")
                composite.save(comp_path)
                print(f"  Composite: {comp_path} ({composite.width}x{composite.height})")
                total += 1

        # --- Simulated screen composites ---
        # Reconstruct what a full DS screen looks like by layering BG elements.
        #
        # Scroll offsets from firmware decompilation (arm9gui_decomp.c):
        #   Menu BG1 (gradient bars): HOFS=17px, VOFS=25px (from 0x00190011
        #     written at menu_fade_01/02 steady state)
        #   Menu BG0 (status bar):    HOFS=0px,  VOFS=0px
        #   Bottom/list BGs:          same HOFS=17px, VOFS=25px pattern
        #   Settings BG2:             HOFS=0px (left panel), HOFS=136px (right)
        #
        # The tilemaps have a "seam" at columns 0-15 in row 0 (empty) because
        # the BG wraps and the small pixel scroll (17px) shifts that seam off
        # the visible area when combined with the vertical offset (25px pushes
        # past the partial first row into fully-filled rows).

        def make_screen_rgb(rgba_img):
            """Convert RGBA image to RGB on black background."""
            rgb = Image.new('RGB', rgba_img.size, (0, 0, 0))
            if rgba_img.mode == 'RGBA':
                rgb.paste(rgba_img, mask=rgba_img.split()[3])
            else:
                rgb.paste(rgba_img)
            return rgb

        # Main menu screen (top): menu_background + status_bar overlay
        # BG1: menu_background (HOFS=17, VOFS=25), BG0: status_bar (HOFS=0, top)
        # The menu_background has 33 rows (264px), wraps as 256px-tall BG.
        # With VOFS=25, visible area starts at row 3 (pixel 25) where all
        # 32 columns are filled, so HOFS=17 just shifts the gradient pattern.
        bg_menu = render_tilemap_pixel_scroll(
            data, menu_pals, 0x143A0, 33, "menu_bg",
            hofs=17, vofs=25)
        bg_status = render_tilemap_pixel_scroll(
            data, menu_pals, 0x16BA0, 4, "status",
            hofs=0, vofs=0, transparent_bg=True)
        if bg_menu and bg_status:
            screen = bg_menu.copy()
            screen.paste(bg_status, (0, 0), bg_status)
            make_screen_rgb(screen).save(os.path.join(theme_dir, "screen_main_menu.png"))
            print(f"  Screen: screen_main_menu.png (HOFS=17, VOFS=25)")
            total += 1

        # Bottom screen: checkerboard (base) + bottom_fill (overlay at bottom)
        # BG3: checkerboard (no scroll, wraps 256x256)
        # BG2: bottom_fill (14 rows = 112px, scrolled to appear at screen bottom)
        # The firmware positions the bottom_fill gradient at the bottom of the
        # 192px screen using BGVOFS. We use VOFS=176 to map the 112px content
        # (tilemap rows 0-13) to screen rows 80-191, leaving rows 0-79
        # transparent so the checkerboard shows through.
        # The horizontal scroll matches the menu BG (HOFS=17) to align the seam.
        bg_checker = render_tilemap_pixel_scroll(
            data, menu_pals, 0x123C0, 32, "checker",
            hofs=0, vofs=0)
        bg_bottom = render_tilemap_pixel_scroll(
            data, menu_pals, 0x17020, 14, "bottom",
            hofs=17, vofs=176, transparent_bg=True)
        if bg_checker and bg_bottom:
            screen = bg_checker.copy()
            screen.paste(bg_bottom, (0, 0), bg_bottom)
            make_screen_rgb(screen).save(os.path.join(theme_dir, "screen_bottom.png"))
            print(f"  Screen: screen_bottom.png (VOFS=176 for bottom alignment)")
            total += 1

        # Settings screen: checkerboard (base) + settings tilemap (overlay)
        # Uses dialog palettes. The settings tilemap has TWO panels side by side:
        #   Left panel:  cols 0-14  (120px, settings categories list)
        #   Right panel: cols 17-31 (120px, current setting details)
        #   Gap:         cols 15-16 (16px, transparent)
        # Total = 256px, filling the full screen width.
        # The firmware sets BG2HOFS=0 (screen2_settings_list_init), showing
        # both panels simultaneously as a two-pane settings UI.
        bg_checker_init = render_tilemap_pixel_scroll(
            data, dialog_pals, 0x123C0, 32, "checker_dialog",
            hofs=0, vofs=0)

        # Combined settings screen (both panels, HOFS=0 as firmware does)
        bg_settings = render_tilemap_pixel_scroll(
            data, dialog_pals, 0x13CE0, 15, "settings",
            hofs=0, vofs=0, transparent_bg=True)
        if bg_checker_init and bg_settings:
            screen = bg_checker_init.copy()
            screen.paste(bg_settings, (0, 0), bg_settings)
            make_screen_rgb(screen).save(os.path.join(theme_dir, "screen_settings.png"))
            print(f"  Screen: screen_settings.png (two-pane, HOFS=0)")
            total += 1

        # List screen: checkerboard (base) + list_bg_pattern (overlay)
        # Same scroll pattern as menu: HOFS=17, VOFS=25
        bg_list = render_tilemap_pixel_scroll(
            data, menu_pals, 0x15BA0, 61, "list_bg",
            hofs=17, vofs=25, transparent_bg=True)
        if bg_checker and bg_list:
            screen = bg_checker.copy()
            screen.paste(bg_list, (0, 0), bg_list)
            make_screen_rgb(screen).save(os.path.join(theme_dir, "screen_list.png"))
            print(f"  Screen: screen_list.png")
            total += 1

        print(f"  Total: {total} images for theme {theme_idx}")

    # --- JNCD Cell/Sprite rendering ---
    if not args.no_cells:
        print(f"\n=== Rendering JNCD Cells/Sprites ===")

        # Use the default theme for cells
        default_theme = args.theme if not args.all_themes else 8
        palettes = build_dialog_palettes(data, default_theme)

        cells_dir = os.path.join(args.output_dir, "cells")
        os.makedirs(cells_dir, exist_ok=True)

        for jncd_idx, (jncd_off, cell_count, cl_rel, oam_rel, tile_rel, tile_size) in enumerate(JNCD_SECTIONS):
            print(f"\n  JNCD {jncd_idx} at 0x{jncd_off:05X}: {cell_count} cells, "
                  f"{tile_size // 32} tiles")

            jncd_dir = os.path.join(cells_dir, f"jncd_{jncd_idx}")
            os.makedirs(jncd_dir, exist_ok=True)

            # Render tileset overview
            tileset = render_jncd_tileset(data, jncd_off, tile_rel, tile_size,
                                          palettes)
            if tileset:
                ts_path = os.path.join(jncd_dir, "tileset.png")
                tileset.save(ts_path)
                print(f"    Tileset: {ts_path} ({tileset.width}x{tileset.height})")

            # Also render tileset with multiple palettes
            for pal_idx in [0, 7, 8, 15]:
                if pal_idx < len(palettes):
                    ts = render_jncd_tileset_with_pal(data, jncd_off, tile_rel,
                                                      tile_size, palettes, pal_idx)
                    if ts:
                        ts_path = os.path.join(jncd_dir, f"tileset_pal{pal_idx:02d}.png")
                        ts.save(ts_path)

            # Render individual cells
            cells = render_all_cells(data, jncd_off, palettes)
            print(f"    Rendered {len(cells)} cells")

            for cell_idx, cell_img in cells:
                cell_path = os.path.join(jncd_dir, f"cell_{cell_idx:03d}.png")
                cell_img.save(cell_path)

            # Create cell sheet
            if cells:
                sheet = create_cell_sheet(cells, f"JNCD {jncd_idx}: {cell_count} cells")
                if sheet:
                    sheet_path = os.path.join(jncd_dir, "cell_sheet.png")
                    sheet.save(sheet_path)
                    print(f"    Sheet: {sheet_path} ({sheet.width}x{sheet.height})")

    print(f"\nDone! Output in {os.path.abspath(args.output_dir)}")


def render_jncd_tileset_with_pal(data, jncd_offset, tile_rel_offset, tile_size,
                                  palettes, pal_idx, display_width=16):
    """Render JNCD tileset using a specific palette slot."""
    abs_tile_off = jncd_offset + tile_rel_offset
    n_tiles = tile_size // BYTES_PER_TILE

    if n_tiles == 0:
        return None

    if n_tiles <= 16:
        display_width = max(n_tiles, 1)
    elif n_tiles <= 64:
        display_width = 8

    rows = (n_tiles + display_width - 1) // display_width
    img_w = display_width * 8
    img_h = rows * 8

    img = Image.new('RGBA', (img_w, img_h), (0, 0, 0, 0))
    pixels = img.load()

    pal = palettes[pal_idx] if pal_idx < len(palettes) else palettes[0]

    for t in range(n_tiles):
        tx = (t % display_width) * 8
        ty = (t // display_width) * 8
        tile_off = abs_tile_off + t * BYTES_PER_TILE
        tile_pixels = decode_tile_4bpp(data, tile_off)

        for py in range(8):
            for px in range(8):
                color_idx = tile_pixels[py][px]
                if color_idx == 0:
                    continue
                color = pal[color_idx] if color_idx < len(pal) else (128, 128, 128)
                pixels[tx + px, ty + py] = color + (255,)

    return img


if __name__ == '__main__':
    main()
