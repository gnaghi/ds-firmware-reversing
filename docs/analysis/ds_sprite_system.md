# Nintendo DS Sprite/OAM System & JNCD Format Reference

Technical reference for DS sprite rendering as used by the firmware GUI.
All data sourced from GBATEK (problemkaputt.de) and firmware reverse engineering.

---

## Table of Contents

1. [OAM (Object Attribute Memory)](#1-oam-object-attribute-memory)
2. [OAM Attribute Formats](#2-oam-attribute-formats)
3. [OBJ Size Table](#3-obj-size-table)
4. [Rotation/Scaling Parameters](#4-rotationscaling-parameters)
5. [Tile Data Formats](#5-tile-data-formats)
6. [Tile Mapping (1D vs 2D)](#6-tile-mapping-1d-vs-2d)
7. [VRAM Layout for OBJs](#7-vram-layout-for-objs)
8. [Palette System](#8-palette-system)
9. [DISPCNT Register (OBJ-Related Bits)](#9-dispcnt-register-obj-related-bits)
10. [OBJ Rendering Order & Priority](#10-obj-rendering-order--priority)
11. [Nitro Cell Resource Formats (NCER/NANR/NCGR/NCLR)](#11-nitro-cell-resource-formats-ncernanrncgrnclr)
12. [JNCD Format (Firmware Cell Data)](#12-jncd-format-firmware-cell-data)
13. [Practical Notes for Firmware GUI Rendering](#13-practical-notes-for-firmware-gui-rendering)

---

## 1. OAM (Object Attribute Memory)

### Memory Location

| Engine   | OAM Address    | Size  |
|----------|----------------|-------|
| Engine A | `0x07000000`   | 1 KB  |
| Engine B | `0x07000400`   | 1 KB  |

### Structure

OAM contains 128 entries (OBJ0 through OBJ127). Each entry occupies 8 bytes:

```
Offset  Size   Content
0x00    2      OBJ Attribute 0 (attr0)
0x02    2      OBJ Attribute 1 (attr1)
0x04    2      OBJ Attribute 2 (attr2)
0x06    2      Rotation/Scaling parameter data (or unused padding)
```

OBJ0 starts at `0x07000000`, OBJ1 at `0x07000008`, etc. (8-byte stride).

The 2-byte gaps at offset 0x06 in each entry are used to store rotation/scaling
parameters (PA, PB, PC, PD) interleaved across entries. Up to 32 rotation groups
can be defined using these gaps.

---

## 2. OAM Attribute Formats

### Attribute 0 (16 bits) -- `attr0`

| Bits   | Field                    | Values / Meaning                                        |
|--------|--------------------------|---------------------------------------------------------|
| 0-7    | Y-Coordinate             | 0-255 (wraps; values > screen height wrap to top)       |
| 8      | Rotation/Scaling Flag    | 0 = Off, 1 = On                                        |
| 9      | (if bit8=1) Double-Size  | 0 = Normal, 1 = Double-size (affine sprite area x2)    |
| 9      | (if bit8=0) OBJ Disable  | 0 = Normal (displayed), 1 = Not displayed (hidden)      |
| 10-11  | OBJ Mode                 | 0 = Normal, 1 = Semi-Transparent, 2 = OBJ Window, 3 = Bitmap OBJ (DS only; prohibited on GBA) |
| 12     | OBJ Mosaic               | 0 = Off, 1 = On                                        |
| 13     | Colors/Palettes          | 0 = 16 colors / 16 palettes (4bpp), 1 = 256 colors / 1 palette (8bpp) |
| 14-15  | OBJ Shape                | 0 = Square, 1 = Horizontal, 2 = Vertical, 3 = Prohibited |

**Key notes:**
- Bit 9 has dual meaning depending on bit 8 (rotation flag).
- When bit 8=0 and bit 9=1, the OBJ is hidden (not rendered at all).
- When bit 8=1 and bit 9=1, the OBJ uses a double-size affine area, which prevents clipping during rotation but doubles the bounding box.
- OBJ Mode 3 (Bitmap) is a DS addition. In this mode, attr0 bit 13 must be 0, and attr2 bits 12-15 become an alpha value instead of a palette number.

### Attribute 1 (16 bits) -- `attr1`

| Bits       | Condition          | Field                          | Values / Meaning                     |
|------------|--------------------|--------------------------------|--------------------------------------|
| 0-8        | Always             | X-Coordinate                   | 0-511 (9-bit; values > 255 are negative via sign extension) |
| 9-13       | Rot/Scale ON       | Rotation/Scaling Group         | 0-31 (selects one of 32 parameter groups) |
| 9-11       | Rot/Scale OFF      | Not used                       | --                                   |
| 12         | Rot/Scale OFF      | Horizontal Flip                | 0 = Normal, 1 = Mirrored            |
| 13         | Rot/Scale OFF      | Vertical Flip                  | 0 = Normal, 1 = Flipped             |
| 14-15      | Always             | OBJ Size                       | 0-3 (combined with Shape for dimensions) |

**Coordinate sign extension:**
- X: 9-bit value. If bit 8 is set (values 256-511), treat as signed: `x = x - 512`
- Y: 8-bit value. If > 127, treat as signed: `y = y - 256`

### Attribute 2 (16 bits) -- `attr2`

| Bits   | Field                      | Values / Meaning                                    |
|--------|----------------------------|-----------------------------------------------------|
| 0-9    | Character Name (Tile Number)| 0-1023 (index into OBJ tile VRAM)                  |
| 10-11  | Priority relative to BG    | 0-3 (0 = Highest priority, drawn on top)            |
| 12-15  | Palette Number             | 0-15 (selects one of 16 palettes in 4bpp/16-color mode; not used in 8bpp/256-color mode) |

**DS Bitmap OBJ mode (attr0 bits 10-11 = 3):**
- Bits 0-9: Tile number still used for address calculation
- Bits 12-15: Alpha-OAM value (replaces palette number)

---

## 3. OBJ Size Table

The sprite dimensions are determined by combining OBJ Shape (attr0 bits 14-15) with
OBJ Size (attr1 bits 14-15):

| Size bits (attr1[14:15]) | Shape 0: Square | Shape 1: Horizontal | Shape 2: Vertical |
|--------------------------|-----------------|---------------------|-------------------|
| 0                        | 8 x 8           | 16 x 8              | 8 x 16            |
| 1                        | 16 x 16         | 32 x 8              | 8 x 32            |
| 2                        | 32 x 32         | 32 x 16             | 16 x 32           |
| 3                        | 64 x 64         | 64 x 32             | 32 x 64           |

Shape 3 is prohibited and should not be used.

All sprites are composed of 8x8 pixel tiles regardless of their overall dimensions.
A 32x16 sprite, for example, uses 4x2 = 8 tiles.

---

## 4. Rotation/Scaling Parameters

### Storage in OAM

The rotation/scaling parameters are stored in the 2-byte gaps (offset 0x06) of
consecutive OAM entries. Each rotation group requires 4 parameters (PA, PB, PC, PD),
spread across 4 consecutive OAM entries:

```
Group 0:
  PA = OAM[0].byte[6..7]  = address 0x07000006
  PB = OAM[1].byte[6..7]  = address 0x0700000E
  PC = OAM[2].byte[6..7]  = address 0x07000016
  PD = OAM[3].byte[6..7]  = address 0x0700001E

Group 1:
  PA = OAM[4].byte[6..7]  = address 0x07000026
  PB = OAM[5].byte[6..7]  = address 0x0700002E
  PC = OAM[6].byte[6..7]  = address 0x07000036
  PD = OAM[7].byte[6..7]  = address 0x0700003E

Group N:
  PA = address 0x07000006 + N * 0x20
  PB = address 0x0700000E + N * 0x20
  PC = address 0x07000016 + N * 0x20
  PD = address 0x0700001E + N * 0x20
```

Maximum: 32 groups (128 OAM entries / 4 entries per group).

### Parameter Format

Each parameter is a 16-bit signed fixed-point number (8.8 format):
- Bit 15: sign
- Bits 8-14: integer part
- Bits 0-7: fractional part

The transformation matrix maps screen coordinates to texture coordinates:

```
| PA  PB |     Typical identity:  | 0x0100  0x0000 |  = | 1.0  0.0 |
| PC  PD |                        | 0x0000  0x0100 |    | 0.0  1.0 |
```

For pure rotation by angle `theta`:
```
PA =  cos(theta) * 0x100
PB =  sin(theta) * 0x100
PC = -sin(theta) * 0x100
PD =  cos(theta) * 0x100
```

For scaling by factor `sx, sy`:
```
PA = (1/sx) * 0x100
PD = (1/sy) * 0x100
PB = PC = 0
```

Note: The matrix maps FROM screen TO texture, so scaling up requires values < 1.0.

---

## 5. Tile Data Formats

### 4bpp (16-color) Tiles

- **Tile size:** 32 bytes (8 rows x 4 bytes/row)
- **Pixel packing:** 2 pixels per byte
  - **Lower nibble (bits 0-3):** LEFT pixel
  - **Upper nibble (bits 4-7):** RIGHT pixel
- **Row layout:** First 4 bytes = topmost row (row 0), next 4 bytes = row 1, etc.

```
Byte layout within one 8x8 tile (32 bytes total):

Offset  Pixels (left, right pairs)
0x00    Row 0: [pix0,pix1] [pix2,pix3] [pix4,pix5] [pix6,pix7]
0x04    Row 1: [pix0,pix1] [pix2,pix3] [pix4,pix5] [pix6,pix7]
0x08    Row 2: ...
0x0C    Row 3: ...
0x10    Row 4: ...
0x14    Row 5: ...
0x18    Row 6: ...
0x1C    Row 7: ...

For each byte at offset B within a row:
  Left pixel  (at x = B*2)   = byte & 0x0F
  Right pixel (at x = B*2+1) = (byte >> 4) & 0x0F
```

Each 4-bit pixel value indexes into the selected 16-color palette (attr2 bits 12-15).
Pixel value 0 = transparent.

### 8bpp (256-color) Tiles

- **Tile size:** 64 bytes (8 rows x 8 bytes/row)
- **Pixel packing:** 1 pixel per byte
- **Row layout:** First 8 bytes = topmost row, then sequential rows

```
Offset  Pixels
0x00    Row 0: pix0, pix1, pix2, pix3, pix4, pix5, pix6, pix7
0x08    Row 1: pix0, pix1, pix2, pix3, pix4, pix5, pix6, pix7
...
0x38    Row 7: ...
```

Each byte directly indexes the 256-color palette.
Pixel value 0 = transparent.

**Note for 8bpp in 2D mapping mode:** The tile number in attr2 must have its lowest
bit clear (bit 0 = 0), because the address calculation effectively treats tiles as
pairs.

---

## 6. Tile Mapping (1D vs 2D)

The mapping mode determines how tile numbers in attr2 map to consecutive tiles
within a multi-tile sprite.

### DISPCNT Control Bits

| DISPCNT Bit | Field                        |
|-------------|------------------------------|
| Bit 4       | Tile OBJ Mapping: 0=2D, 1=1D |
| Bits 20-21  | Tile OBJ 1D-Boundary (only when bit 4=1) |

### Mapping Table (DISPCNT bits 4, 20-21)

| Bit 4 | Bits 20-21 | Dimension | Boundary | Max VRAM  | Notes                    |
|-------|------------|-----------|----------|-----------|--------------------------|
| 0     | x          | 2D        | 32 bytes | 32 KB     | Same as GBA 2D mapping   |
| 1     | 0          | 1D        | 32 bytes | 32 KB     | Same as GBA 1D mapping   |
| 1     | 1          | 1D        | 64 bytes | 64 KB     |                          |
| 1     | 2          | 1D        | 128 bytes| 128 KB    |                          |
| 1     | 3          | 1D        | 256 bytes| 256 KB    | Engine B limited to 128K |

### Address Formula

```
TileVramAddress = TileNumber * BoundaryValue
```

Where BoundaryValue is 32, 64, 128, or 256 depending on DISPCNT bits.

### 2D Mapping (DISPCNT bit 4 = 0)

Tiles are arranged in a 2D matrix. The matrix is conceptually:
- **4bpp:** 32 tiles wide x 32 tiles tall (covering 256x256 pixels)
- **8bpp:** 16 tiles wide x 32 tiles tall (covering 128x256 pixels)

For a multi-tile sprite starting at tile number T:

```
4bpp example - 16x16 sprite (2x2 tiles) starting at tile 0x04:
  Row 0: tiles 0x04, 0x05
  Row 1: tiles 0x24, 0x25    (offset by 0x20 = 32 tiles per row)

8bpp example - 16x16 sprite (2x2 tiles) starting at tile 0x04:
  Row 0: tiles 0x04, 0x06    (step by 2 in 8bpp)
  Row 1: tiles 0x24, 0x26
```

The next row of tiles is found by adding the matrix width (0x20 for 4bpp, 0x20 for
8bpp but with a step of 2 between horizontal tiles in 8bpp).

### 1D Mapping (DISPCNT bit 4 = 1)

Tiles are stored sequentially in memory. For a multi-tile sprite starting at tile T:

```
4bpp example - 16x16 sprite (2x2 tiles) starting at tile 0x04:
  Row 0: tiles 0x04, 0x05
  Row 1: tiles 0x06, 0x07    (sequential)

8bpp example - 16x16 sprite (2x2 tiles) starting at tile 0x04:
  Row 0: tiles 0x04, 0x06
  Row 1: tiles 0x08, 0x0A    (step by 2 for each tile)
```

**1D tile indexing for a sprite of width `W` tiles and height `H` tiles:**

```
For tile at grid position (col, row) within the sprite:
  4bpp: tile_number = base_tile + row * W + col
  8bpp: tile_number = base_tile + (row * W + col) * 2
```

---

## 7. VRAM Layout for OBJs

### DS VRAM Addresses

| Region                  | Address        | Max Size |
|-------------------------|----------------|----------|
| Engine A OBJ tiles      | `0x06400000`   | 256 KB   |
| Engine B OBJ tiles      | `0x06600000`   | 128 KB   |
| Engine A BG VRAM        | `0x06000000`   | 512 KB   |
| Engine B BG VRAM        | `0x06200000`   | 128 KB   |
| LCDC-allocated VRAM     | `0x06800000`   | 656 KB   |

### OBJ Character Base (Engine A only)

DISPCNT bits 24-26 set the OBJ character base in 64 KB steps. This is added to
the tile address calculation:

```
Final tile address = CharacterBase * 0x10000 + TileNumber * BoundaryValue
```

Engine B always uses a character base of 0.

### VRAM Bank Allocation

VRAM banks (A through I) must be mapped to the appropriate engine and purpose
via VRAMCNT registers. Common configurations for OBJs:

- VRAM banks A-D (128 KB each) can be mapped to Engine A OBJ
- VRAM bank E (64 KB) can be mapped to Engine A OBJ
- VRAM banks F, G (16 KB each) can be mapped to Engine A OBJ
- VRAM bank I (16 KB) can be mapped to Engine B OBJ

---

## 8. Palette System

### Standard OBJ Palette RAM

| Address             | Size    | Content                     |
|---------------------|---------|-----------------------------|
| `0x05000200`        | 512 B   | OBJ Palette (256 colors)    |
| (`0x05000000`)      | 512 B   | BG Palette (for reference)  |

### Color Format: RGB555

Each color is a 16-bit (2-byte) little-endian value:

```
Bit 15:    Not used (always 0 for standard palettes; alpha flag for bitmap OBJs)
Bits 10-14: Blue  (0-31)
Bits 5-9:   Green (0-31)
Bits 0-4:   Red   (0-31)
```

To convert 5-bit to 8-bit: `value_8bit = (value_5bit << 3) | (value_5bit >> 2)`
This maps 0->0 and 31->255 correctly.

### 16-Color Mode (4bpp)

The 512-byte OBJ palette region is divided into 16 sub-palettes of 16 colors each:

```
Palette 0:  0x05000200 - 0x0500021F  (32 bytes, 16 colors)
Palette 1:  0x05000220 - 0x0500023F
...
Palette 15: 0x050003E0 - 0x050003FF
```

Each 4-bit pixel value in a tile indexes into the selected palette (attr2 bits 12-15).
Color index 0 in ANY palette is transparent (not drawn).

### 256-Color Mode (8bpp)

All 256 colors are used as a single palette. The palette number in attr2 is ignored.
Color index 0 is transparent.

### Extended OBJ Palettes (DS-specific)

When DISPCNT bit 31 = 1, extended palettes are enabled:

- **Capacity:** 16 palettes x 256 colors = 4096 colors total
- **Storage:** VRAM bank F, G, or I (only first 8 KB of the allocated bank is used)
- **Size:** 8 KB (`0x1000` x 16-bit entries)
- **Selection:** In 256-color mode with extended palettes, attr2 bits 12-15 select which of the 16 x 256-color palettes to use

**Important:** Extended palette VRAM is not CPU-readable while mapped to the engine.
The CPU can only access it when the VRAM bank is temporarily de-allocated from the
palette slot.

---

## 9. DISPCNT Register (OBJ-Related Bits)

### Register Address

| Engine   | Address      |
|----------|--------------|
| Engine A | `0x04000000` |
| Engine B | `0x04001000` |

### Complete Bit Map

| Bits   | Engine | Field                          | Values                                          |
|--------|--------|--------------------------------|--------------------------------------------------|
| 0-2    | A+B    | BG Mode                        | 0-6 (7=Reserved)                                |
| 3      | A only | BG0 2D/3D Selection            | 0=2D, 1=3D                                      |
| 4      | A+B    | Tile OBJ Mapping               | 0=2D (32KB max), 1=1D (32KB-256KB)              |
| 5      | A+B    | Bitmap OBJ 2D-Dimension        | 0=128x512 dots, 1=256x256 dots                  |
| 6      | A+B    | Bitmap OBJ Mapping             | 0=2D (128KB max), 1=1D (128KB-256KB)            |
| 7      | A+B    | Forced Blank                   | 0=Normal, 1=Blank (white) + fast VRAM access    |
| 8      | A+B    | BG0 Display Enable             | 0=Off, 1=On                                     |
| 9      | A+B    | BG1 Display Enable             | 0=Off, 1=On                                     |
| 10     | A+B    | BG2 Display Enable             | 0=Off, 1=On                                     |
| 11     | A+B    | BG3 Display Enable             | 0=Off, 1=On                                     |
| 12     | A+B    | OBJ Display Enable             | 0=Off, 1=On                                     |
| 13     | A+B    | Window 0 Display Enable        | 0=Off, 1=On                                     |
| 14     | A+B    | Window 1 Display Enable        | 0=Off, 1=On                                     |
| 15     | A+B    | OBJ Window Display Enable      | 0=Off, 1=On                                     |
| 16-17  | A+B    | Display Mode                   | 0=Off (white), 1=Normal BG+OBJ, 2=VRAM display (A only), 3=Main memory display (A only) |
| 18-19  | A only | VRAM Block                     | 0-3 selects VRAM A-D for display mode 2          |
| 20-21  | A+B    | Tile OBJ 1D-Boundary           | 0=32B, 1=64B, 2=128B, 3=256B (only in 1D mode)  |
| 22     | A only | Bitmap OBJ 1D-Boundary         | 0=128B, 1=256B (only in 1D bitmap mode)          |
| 23     | A+B    | OBJ Processing during H-Blank  | 0=Off, 1=On (allows OAM access during H-Blank; reduces max sprites per line) |
| 24-26  | A only | Character Base                 | 0-7, in 64KB steps (OBJ tile base offset)        |
| 27-29  | A only | Screen Base                    | 0-7, in 64KB steps (BG map base offset)          |
| 30     | A+B    | BG Extended Palettes           | 0=Disabled, 1=Enabled                            |
| 31     | A+B    | OBJ Extended Palettes          | 0=Disabled, 1=Enabled                            |

### Display Mode Summary

For firmware GUI rendering, Display Mode 1 (bits 16-17 = 1) is the normal operating
mode where BG layers and OBJ sprites are composited.

---

## 10. OBJ Rendering Order & Priority

### Priority System (DS)

The DS combines two values into a 9-bit priority for correct sprite ordering:

```
Priority = (BG_Priority << 7) | OAM_Entry_Number

Where:
  BG_Priority  = attr2 bits 10-11 (0-3, 0=highest)
  OAM_Entry_Number = 0-127 (OBJ0 has highest priority among same BG_Priority)
```

Lower 9-bit priority values are drawn on top (higher visual priority).

This means:
1. First, sprites are sorted by BG Priority (attr2 bits 10-11). Priority 0 is on top.
2. Among sprites with the same BG Priority, lower OAM index wins (OBJ0 on top of OBJ1).
3. OBJs with a given priority are drawn in front of BG layers with the same or
   higher numeric priority value.

### OBJ vs BG Layer Ordering

For each pixel on screen, the hardware considers:
- All 4 BG layers (BG0-BG3) with their priorities
- All visible OBJs with their priorities
- The pixel with the lowest priority number is drawn

### Semi-Transparent OBJs (Mode 1)

When attr0 bits 10-11 = 1, the OBJ is semi-transparent:
- Automatically uses alpha blending as the "first target"
- Controlled by BLDCNT and BLDALPHA registers
- Does not require BLDCNT to specifically enable it as first target

### OBJ Window (Mode 2)

When attr0 bits 10-11 = 2:
- The OBJ itself is not displayed
- Its non-transparent pixels define a window region
- Window effects (which layers are visible inside) are controlled by WININ/WINOUT registers
- Used for masking effects

### OBJ Vertical Wrap (DS vs GBA)

On GBA: A large OBJ near the bottom of the screen wraps to the top.
On DS (NDS mode): The OBJ appears at BOTH the top and bottom of the screen simultaneously.
This can be controlled using H-Blank IRQ to show only one instance.

---

## 11. Nitro Cell Resource Formats (NCER/NANR/NCGR/NCLR)

These are Nintendo's standard binary formats for 2D sprite/cell data, used in
DS games and the firmware. They share a common header structure.

### Common Nitro Header (all formats)

```
Offset  Size  Content
0x00    4     Chunk ID (reversed ASCII, e.g., "RECN" for NCER, "RGCN" for NCGR)
0x04    2     Byte Order Mark (0xFEFF = little-endian)
0x06    2     Version (0x0100 or 0x0101)
0x08    4     Total file size
0x0C    2     Header size / offset to first chunk (typically 0x0010)
0x0E    2     Number of following chunks
```

All multi-byte values are little-endian.

### NCER -- Nitro Cell Resource (file magic: "RECN")

Defines "metatile cells" -- composite sprites made of multiple OBJ elements.

#### KBEC Chunk (Cell Bank)

```
Offset  Size  Content
0x00    4     Chunk ID: "KBEC"
0x04    4     Chunk size (padded to 4-byte boundary)
0x08    2     Number of metatiles (cells)
0x0A    2     Entry size flag: 0 = 8 bytes per entry, 1 = 16 bytes (extended)
0x0C    4     Offset to metatile table (relative to chunk data start, typically 0x18)
0x10    4     Boundary size in 64-pixel units
0x14    12    Reserved (zeros)
0x20+         Metatile table entries
```

#### Metatile Entry (8 or 16 bytes)

```
Offset  Size  Content
0x00    2     Number of OBJ elements in this cell
0x02    2     Unknown/flags
0x04    4     Offset to OBJ attribute data (relative to OBJ attribute table start)

Extended entry (16 bytes) adds:
0x08    8     Additional data (coordinates/dimensions, purpose varies)
```

#### OBJ Attribute Table

Immediately follows the metatile table. Each entry is 6 bytes in standard
NDS OAM format:

```
Offset  Size  Content
0x00    2     attr0 (Y position is SIGNED relative to cell origin)
0x02    2     attr1 (X position is SIGNED relative to cell origin)
0x04    2     attr2 (tile number, priority, palette)
```

**Important:** Coordinates in NCER OBJ entries are signed offsets relative to
the cell's anchor point (typically center or top-left), not absolute screen positions.

#### Optional Chunks

- **LBAL**: ASCII label strings for each cell (debug names)
- **TXEU**: Extension marker (chunk size typically 0x0C)

### NANR -- Nitro Animation Resource (file magic: "RNAN")

Defines animation sequences that reference cells from NCER.

#### KNBA Chunk (Animation Bank)

```
Offset  Size  Content
0x00    4     Chunk ID: "KNBA"
0x04    4     Chunk size
0x08    2     Number of animation blocks (16 bytes each)
0x0A    2     Number of frame blocks (8 bytes each)
0x0C    4     Offset to animation blocks (typically 0x18)
0x10    4     Offset to frame blocks
0x14    4     Offset to frame data
0x18    8     Reserved (zeros)
0x20+         Animation blocks
```

#### Animation Block (16 bytes)

```
Offset  Size  Content
0x00    4     Frame count in this animation
0x04    2     Unknown (typically 0)
0x06    2     Unknown (typically 1)
0x08    4     Unknown (1 or 2)
0x0C    4     Offset from frame block origin to first frame of this animation
```

#### Frame Block (8 bytes)

```
Offset  Size  Content
0x00    4     Offset from frame data origin to frame data
0x04    2     Frame duration (likely in 1/60th second units, i.e., vblank ticks)
0x06    2     Padding (0x0000 or 0xBEEF marker)
```

#### Frame Data

2-byte entries containing cell/index references (exact interpretation varies).

### NCGR -- Nitro Character Graphics (file magic: "RGCN")

Contains tile bitmap data (the actual pixel graphics).

#### RAHC Chunk (Character Data)

```
Offset  Size  Content
0x00    4     Chunk ID: "RAHC"
0x04    4     Chunk size
0x08    2     Tile data size in kilobytes (0xFFFF if irregular size)
0x0A    2     Unknown (0x20 when size field is 0xFFFF)
0x0C    4     Color depth: 3 = 4bpp, 4 = 8bpp
0x10    2     Unknown (0 or 0x10)
0x12    2     Unknown (0 or 0x20)
0x14    4     Reserved zero
0x18    4     Tile data size in bytes (exact)
0x1C    4     Offset to tile data (typically 0x18, relative to this field)
0x20+         Raw tile bitmap data
```

The tile data uses the standard 4bpp or 8bpp format described in Section 5.

#### SOPC Chunk (Optional)

Present when tile data size is N x 1024 bytes:

```
Offset  Size  Content
0x00    4     Chunk ID: "SOPC"
0x04    4     Chunk size (always 0x10)
0x08    4     Reserved zero
0x0C    2     Same as RAHC[0x0A]
0x0E    2     Same as RAHC[0x08] (size in KB)
```

### NCLR -- Nitro Color Palette (file magic: "RLCN")

Contains color lookup tables in RGB555 format.

#### TTLP Chunk (Palette Data)

```
Offset  Size  Content
0x00    4     Chunk ID: "TTLP"
0x04    4     Chunk size
0x08    4     Color depth hint: 3 = 4bpp usage, 4 = 8bpp usage
0x0C    4     Reserved zero
0x10    4     Palette data size in bytes (e.g., 0x200 for 256 colors)
0x14    4     Offset to palette data (always 0x10, relative to this field)
0x18+         Palette entries (16-bit RGB555, little-endian)
```

Palette data is an array of 16-bit RGB555 colors. For 4bpp, typically contains
16 palettes x 16 colors = 512 bytes. For 8bpp, 256 colors = 512 bytes.

#### PMCP Chunk (Optional)

```
Offset  Size  Content
0x00    4     Chunk ID: "PMCP"
0x04    4     Chunk size (typically 0x12)
0x08    2     Number of palettes
0x0A    2     Padding (0xBEEF marker)
0x0C    4     Offset to palette IDs (always 0x08)
0x10+         Palette ID numbers (16-bit, starting from 0)
```

### NSCR -- Nitro Screen Resource (file magic: "RCSN")

Background tilemap data.

#### NRCS Chunk (Screen Data)

```
Offset  Size  Content
0x00    4     Chunk ID: "NRCS"
0x04    4     Chunk size
0x08    4     Screen width in pixels
0x0C    2     Screen height in pixels
0x0E    2     Reserved zero
0x10    4     Screen data size: (width/8) * (height/8) * 2
0x14+         Tilemap entries (16-bit each)
```

Each 16-bit tilemap entry:

```
Bits 0-9:   Tile number (0-1023)
Bit 10:     Horizontal flip
Bit 11:     Vertical flip
Bits 12-15: Palette number (0-15)
```

---

## 12. JNCD Format (Firmware Cell Data)

The DS firmware uses a custom format labeled "JNCD" for its GUI sprite/cell data.
This is NOT the standard Nitro NCER format, but serves a similar purpose. It is
embedded within the decompressed GUI data blob (firmware Part 5).

### JNCD Header

```
Offset  Size  Content
0x00    4     Magic: "JNCD" (4 ASCII bytes)
0x04    2     Unknown / flags
0x06    2     Cell count (number of metatile cells)
0x08    4     Cell list offset (relative to JNCD start)
0x0C    4     OAM data offset (relative to JNCD start)
0x10    4     Tile data offset (relative to JNCD start)
0x14    ?     (possibly more header fields up to cell list)
```

Header size appears to be 0x1C (28 bytes) based on observed data.

### Cell List Entry (6 bytes per cell)

```
Offset  Size  Content
0x00    1     Cell width in pixels
0x01    1     Cell height in pixels
0x02    2     OAM start index (u16 LE) -- index into OAM entry array
0x04    2     OAM entry count (u16 LE) -- number of OBJ parts in this cell
```

This defines the bounding box and which OAM entries compose the cell.

### OAM Entries (6 bytes per entry)

Standard NDS OAM format (attr0, attr1, attr2), same as described in Section 2:

```
Offset  Size  Content
0x00    2     attr0: Y-coord (signed, relative to cell origin), shape, mode, color depth
0x02    2     attr1: X-coord (signed, relative to cell origin), flip flags, size
0x04    2     attr2: tile number (relative to JNCD tile data), palette number
```

**Key differences from hardware OAM:**
- Coordinates are signed offsets relative to the cell's top-left corner
- Tile numbers index into the JNCD section's own tile data (not global VRAM)
- No rotation/scaling parameters (the 6th byte pair is attr2, not rot/scale)

### Tile Data

Raw 4bpp tile data immediately follows (or at the offset specified in the header).
Each tile is 32 bytes in standard 4bpp format (see Section 5).

Tile numbering: tile 0 starts at the tile data offset, tile N is at
`tile_data_offset + N * 32`.

### Known JNCD Sections in DS Lite Firmware GUI Data

| JNCD # | Offset   | Cells | Cell List | OAM Offset | Tile Offset | Tile Data Size |
|--------|----------|-------|-----------|------------|-------------|----------------|
| 0      | 0x18AF8  | 48    | 0x1C      | 0x13C      | 0x400       | 14,464 bytes (452 tiles) |
| 1      | 0x1C778  | 150   | 0x1C      | 0x3A0      | 0x2044      | 67,840 bytes (2,120 tiles) |
| 2      | 0x2F0BC  | 1     | 0x1C      | 0x24       | 0x54        | 256 bytes (8 tiles) |
| 3      | 0x2F210  | 11    | 0x1C      | 0x60       | 0xF0        | 11,776 bytes (368 tiles) |

### JNCD Rendering Algorithm

To render cell `C` from a JNCD section:

```python
# 1. Parse JNCD header
cell_count = read_u16(jncd_offset + 6)
cell_list_off = jncd_offset + read_u32(jncd_offset + 8)
oam_off = jncd_offset + read_u32(jncd_offset + 12)
tile_off = jncd_offset + read_u32(jncd_offset + 16)

# 2. Read cell entry
entry = cell_list_off + C * 6
cell_w = read_u8(entry + 0)
cell_h = read_u8(entry + 1)
oam_start = read_u16(entry + 2)
oam_count = read_u16(entry + 4)

# 3. Create RGBA canvas of cell_w x cell_h

# 4. For each OAM entry in range [oam_start, oam_start + oam_count):
for i in range(oam_count):
    addr = oam_off + (oam_start + i) * 6
    attr0 = read_u16(addr + 0)
    attr1 = read_u16(addr + 2)
    attr2 = read_u16(addr + 4)

    # Decode attr0
    y = sign_extend_8(attr0 & 0xFF)
    shape = (attr0 >> 14) & 3

    # Decode attr1
    x = sign_extend_9(attr1 & 0x1FF)
    hflip = bool(attr1 & 0x1000)
    vflip = bool(attr1 & 0x2000)
    size_bits = (attr1 >> 14) & 3

    # Decode attr2
    tile_num = attr2 & 0x3FF
    pal_num = (attr2 >> 12) & 0xF

    # Look up sprite dimensions
    spr_w, spr_h = OAM_SIZE_TABLE[(shape, size_bits)]
    tiles_x = spr_w // 8
    tiles_y = spr_h // 8

    # 5. Render tiles (1D mapping, sequential)
    for ty in range(tiles_y):
        for tx in range(tiles_x):
            t = tile_num + ty * tiles_x + tx
            tile_data_addr = tile_off + t * 32

            # Decode 4bpp tile and blit to canvas at (x, y) with flip
            for row in range(8):
                for col in range(8):
                    pixel_idx = decode_4bpp_pixel(tile_data_addr, row, col)
                    if pixel_idx == 0:
                        continue  # transparent

                    # Apply flip
                    src_x = (7 - col) if hflip else col
                    src_y = (7 - row) if vflip else row

                    # Flip tile position within sprite
                    dst_tx = (tiles_x - 1 - tx) if hflip else tx
                    dst_ty = (tiles_y - 1 - ty) if vflip else ty

                    dest_x = x + dst_tx * 8 + col
                    dest_y = y + dst_ty * 8 + row

                    color = palette[pal_num][pixel_idx]
                    canvas[dest_x, dest_y] = color
```

---

## 13. Practical Notes for Firmware GUI Rendering

### Firmware GUI Uses 4bpp Exclusively

All firmware GUI sprites use 4bpp (16-color) tiles with 16 palette slots.
No 8bpp or bitmap OBJ modes are used.

### 1D Tile Mapping

The firmware uses 1D tile mapping for all sprites. Within JNCD cells, tile
numbers are sequential (1D), so for a 2-wide x 2-tall sprite starting at
tile T, the tiles are T, T+1, T+2, T+3 (left-to-right, top-to-bottom).

### Palette Assignment

Each OAM entry within a JNCD cell specifies its own palette number (attr2
bits 12-15). Different parts of the same cell can use different palettes.

The firmware's 177 palettes at `PAL_BASE` (0x174D8 in gui_data.bin) include:
- Slots 0-15: BG palettes (also used by sprites via palette number selection)
- Theme-dependent palettes that are swapped at runtime

### Coordinate System

In JNCD cells, OAM coordinates are relative to the cell's top-left corner
(0,0). The cell width/height in the cell list entry defines the bounding box.
OAM X/Y values are signed to allow elements to be offset negatively if needed.

### Flip Handling

When H-flip or V-flip is set:
1. Pixels within each 8x8 tile are mirrored
2. The tile positions within the multi-tile sprite are also mirrored
3. Both levels of mirroring must be applied for correct rendering

### Transparency

Pixel value 0 in any 4bpp tile is always transparent, regardless of what
color is stored at palette index 0. This is a hardware behavior.

### Bitmap OBJ Alpha (DS-specific, not used by firmware)

For completeness: When OBJ Mode = 3 (Bitmap), tile data contains direct
15-bit color + 1-bit alpha (bit 15). The attr2 palette bits become a 4-bit
alpha-OAM value used for blending. This mode is not used in firmware GUI
rendering.

---

## Appendix A: Quick Reference Tables

### OBJ Attribute Bit Extraction (Python)

```python
# attr0
y_coord     = attr0 & 0xFF              # 0-255, signed: if > 127, y -= 256
rot_scale   = (attr0 >> 8) & 1          # 0=off, 1=on
double_size = (attr0 >> 9) & 1          # only when rot_scale=1
obj_disable = (attr0 >> 9) & 1          # only when rot_scale=0
obj_mode    = (attr0 >> 10) & 3         # 0=normal, 1=semi-transparent, 2=obj-window, 3=bitmap
mosaic      = (attr0 >> 12) & 1
color_depth = (attr0 >> 13) & 1         # 0=4bpp/16col, 1=8bpp/256col
shape       = (attr0 >> 14) & 3         # 0=square, 1=horizontal, 2=vertical

# attr1
x_coord     = attr1 & 0x1FF            # 0-511, signed: if > 255, x -= 512
rot_group   = (attr1 >> 9) & 0x1F      # only when rot_scale=1 (0-31)
h_flip      = (attr1 >> 12) & 1        # only when rot_scale=0
v_flip      = (attr1 >> 13) & 1        # only when rot_scale=0
size_bits   = (attr1 >> 14) & 3

# attr2
tile_num    = attr2 & 0x3FF            # 0-1023
priority    = (attr2 >> 10) & 3        # 0-3 (0=highest)
palette_num = (attr2 >> 12) & 0xF      # 0-15 (4bpp only)
```

### 4bpp Tile Decoding (Python)

```python
def decode_tile_4bpp(data, offset):
    """Decode one 8x8 tile from 32 bytes of 4bpp data.
    Returns 8x8 array of palette indices (0-15)."""
    tile = [[0]*8 for _ in range(8)]
    for row in range(8):
        for col_pair in range(4):
            byte = data[offset + row * 4 + col_pair]
            tile[row][col_pair * 2]     = byte & 0x0F        # left pixel
            tile[row][col_pair * 2 + 1] = (byte >> 4) & 0x0F # right pixel
    return tile
```

### RGB555 Decoding (Python)

```python
def rgb555_to_rgb(val):
    """Convert 16-bit RGB555 to (R, G, B) tuple with proper 5-to-8 expansion."""
    r5 = val & 0x1F
    g5 = (val >> 5) & 0x1F
    b5 = (val >> 10) & 0x1F
    return ((r5 << 3) | (r5 >> 2),
            (g5 << 3) | (g5 >> 2),
            (b5 << 3) | (b5 >> 2))
```

### OBJ Size Lookup Table (Python)

```python
OAM_SIZES = {
    # (shape, size) -> (width, height)
    (0, 0): (8, 8),    (0, 1): (16, 16),  (0, 2): (32, 32),  (0, 3): (64, 64),   # Square
    (1, 0): (16, 8),   (1, 1): (32, 8),   (1, 2): (32, 16),  (1, 3): (64, 32),   # Horizontal
    (2, 0): (8, 16),   (2, 1): (8, 32),   (2, 2): (16, 32),  (2, 3): (32, 64),   # Vertical
}
```
