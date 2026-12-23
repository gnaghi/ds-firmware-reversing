# Analyzing Nintendo DS Firmware with Ghidra

A comprehensive guide for loading, configuring, and reverse-engineering Nintendo DS firmware binaries in Ghidra.

---

## Table of Contents

1. [Prerequisites](#1-prerequisites)
2. [Setting Up a Ghidra Project](#2-setting-up-a-ghidra-project)
3. [Importing ARM9 Boot Code](#3-importing-arm9-boot-code-arm9bootbin)
4. [Importing ARM7 Boot Code](#4-importing-arm7-boot-code-arm7bootbin)
5. [Importing ARM9 GUI Code](#5-importing-arm9-gui-code-arm9guibin)
6. [Importing ARM7 GUI Code](#6-importing-arm7-gui-code-arm7guibin)
7. [Key Memory Maps to Define](#7-key-memory-maps-to-define)
8. [Defining Hardware Register Labels](#8-defining-hardware-register-labels)
9. [Analysis Strategy](#9-analysis-strategy)
10. [Useful Ghidra Features](#10-useful-ghidra-features)
11. [Creating NDS Data Types in Ghidra](#11-creating-nds-data-types-in-ghidra)
12. [Tips for Reverse Engineering the Firmware GUI](#12-tips-for-reverse-engineering-the-firmware-gui)
13. [Exporting Results](#13-exporting-results)

---

## 1. Prerequisites

### Software

- **Ghidra** version 10.0 or later (10.3+ recommended for improved ARM decompiler support)
  - Download from https://ghidra-sre.org/
  - Requires Java 17+ (Ghidra 10.3+) or Java 11+ (Ghidra 10.0-10.2)
- **fw_extract** tool (from this repository) to split the firmware into its component parts

### Firmware Binary

- A raw Nintendo DS firmware dump, exactly **256 KB** (262144 bytes) in size
  - Dumped from a real DS via a homebrew tool, or obtained from a development kit
  - The file is typically named `firmware.bin` or `biosnds9.rom` / `biosnds7.rom` depending on the source

### Extracted Firmware Parts

Run `fw_extract` on the firmware binary to produce the following files:

| File             | Description                                      |
|------------------|--------------------------------------------------|
| `arm9boot.bin`   | ARM9 boot code (Part 1) -- hardware init, loads GUI |
| `arm7boot.bin`   | ARM7 boot code (Part 2) -- hardware init, loads GUI |
| `arm9gui.bin`    | ARM9 GUI executable (Part 3) -- main menu UI     |
| `arm7gui.bin`    | ARM7 GUI executable (Part 4) -- sound, WiFi, SPI |
| `gui_data.bin`   | Graphics and text data (Part 5) -- tiles, palettes, strings |

These parts are compressed in the firmware with a custom LZ77-like compression. The `fw_extract` tool handles decompression automatically.

### Ghidra Script (automation)

A Ghidra script is provided in `tools/ghidra_scripts/ImportDSFirmware.py`. It automatically sets up:
- The complete memory map (ITCM, DTCM, Main RAM, VRAM, I/O, etc.)
- Every hardware I/O register (DISPCNT, IPCSYNC, SPICNT, etc.)
- The correct entry point
- The known RAM structures (UserSettings, CartridgeHeader, etc.)

### Exact addresses for FWA41808.BIN (DS Lite)

| File | Base Address | Mode | Processor | Size |
|---------|-------------|------|------------|--------|
| `part1_arm9boot.bin` | **0x02320000** | ARM | ARM:LE:32:v5t | 68 420 bytes |
| `part2_arm7boot.bin` | **0x037FA800** | ARM | ARM:LE:32:v4t | 45 744 bytes |
| `part3_arm9gui.bin`  | **0x02358B20** (run address; was 0x02000000 before 2026-10-02) | Thumb | ARM:LE:32:v5t | 110 464 bytes |
| `part4_arm7wifi.bin` | **0x03800000** | ARM | ARM:LE:32:v4t | 55 628 bytes |

> **Note:** NTRGhidra (github.com/pedro-javierf/NTRGhidra) only works with .nds ROMs,
> not with raw firmware binaries. Use the `ImportDSFirmware.py` script instead.

### Reference Documentation

Keep these references handy while reversing:

- **GBATEK** by Martin Korth -- the definitive NDS hardware reference
  - https://problemkaputt.de/gbatek.htm
- **ARM Architecture Reference Manual** (ARMv4T for ARM7, ARMv5TE for ARM9)
- The firmware header format documentation (GBATEK, "DS Firmware Header")

---

## 2. Setting Up a Ghidra Project

### Creating the Project

1. Launch Ghidra
2. **File > New Project**
3. Select **Non-Shared Project**
4. Choose a project directory and name it `DS_Firmware`
5. Click **Finish**

### Recommended Project Organization

Import each firmware part as a separate program within the same project. This allows you to cross-reference between them while keeping the memory maps clean.

```
DS_Firmware/
  arm9boot        (ARM9 boot code)
  arm7boot        (ARM7 boot code)
  arm9gui         (ARM9 GUI executable)
  arm7gui         (ARM7 GUI executable)
  gui_data        (graphics/text data -- optional, for reference)
```

You may also want to import the full firmware binary as a flat file for reference, but the extracted parts are much easier to work with.

---

## 3. Importing ARM9 Boot Code (arm9boot.bin)

The ARM9 boot code (Part 1) is the first code executed by the ARM946E-S processor after the firmware's built-in ROM bootstrap hands off control.

### Import Steps

1. In the Ghidra project window, go to **File > Import File**
2. Select `arm9boot.bin`
3. In the Import dialog:
   - **Format**: Raw Binary
   - **Language**: `ARM:LE:32:v5t` (ARM v5TE, Little Endian, 32-bit)
     - The ARM946E-S in the DS implements the ARMv5TE instruction set
     - It supports both ARM (32-bit) and Thumb (16-bit) instruction modes
   - Click **Options...**

### Import Options

- **Base Address**: This must be calculated from the firmware header.

  The ARM9 boot code load address is derived from the firmware header fields:

  ```
  Header offset 0x00C: arm9boot_rom_address (offset in firmware)
  Header offset 0x00E: arm9boot_shift_amounts (used to compute RAM address)
  ```

  The formula (from GBATEK):
  ```
  arm9_ram_address = 0x02800000 - header[00Eh] * 2^(2 + shift2)
  ```

  Where `shift2` is extracted from the shift amounts byte. The typical load address falls in the range:
  ```
  0x027E0000 - 0x027FFFFF
  ```

  **Practical approach**: Run `fw_extract` with verbose output to see the computed load addresses, or check the firmware header manually:
  ```
  Offset 0x00C (2 bytes): ARM9 boot code ROM offset (divide by 8 to get actual offset)
  Offset 0x00E (2 bytes): Shift/size field
  Offset 0x010 (4 bytes): ARM9 boot code RAM destination address (direct on some firmware versions)
  ```

  If the header directly provides a RAM address at offset 0x010, use that value.

- **Block Name**: `arm9boot`

### Post-Import Configuration

1. Open the imported binary in the CodeBrowser
2. Go to **Edit > Tool Options > ARM** (or Analyzer options):
   - Ensure **Thumb mode analysis** is enabled (the boot code may switch between ARM and Thumb)
3. The entry point is at offset 0 of the binary (i.e., at the base address you set)
4. Right-click the first instruction and select **Create Function** or press `F`
5. Name this function `arm9_boot_entry`
6. Run auto-analysis: **Analysis > Auto Analyze** with default options enabled

### What to Expect

The ARM9 boot code typically:
1. Sets up CP15 coprocessor registers (memory protection unit, TCM regions)
2. Initializes ITCM and DTCM
3. Sets up stack pointers for each CPU mode (SVC, IRQ, System)
4. Clears BSS / initializes RAM regions
5. Sets up the IRQ handler
6. Reads firmware user settings
7. Decompresses and loads Part 3 (arm9gui) and Part 5 (gui_data) into main RAM
8. Jumps to the ARM9 GUI entry point

---

## 4. Importing ARM7 Boot Code (arm7boot.bin)

The ARM7 boot code (Part 2) runs on the ARM7TDMI processor, which handles I/O, sound, WiFi, and the SPI bus.

### Import Steps

1. **File > Import File** and select `arm7boot.bin`
2. In the Import dialog:
   - **Format**: Raw Binary
   - **Language**: `ARM:LE:32:v4t` (ARM v4T, Little Endian, 32-bit)
     - The ARM7TDMI implements the ARMv4T instruction set
     - Supports ARM and Thumb modes but **not** ARMv5 extensions (no CLZ, no BLX register, no enhanced DSP multiply)
   - Click **Options...**

### Import Options

- **Base Address**: Calculated similarly from the firmware header:

  ```
  Header offset 0x014: arm7boot_rom_address
  Header offset 0x016: arm7boot_shift_amounts
  ```

  Formula:
  ```
  arm7_ram_address = 0x03810000 - header[012h] * 2^(2 + shift4)
  ```

  Typical load address range:
  ```
  0x03800000 - 0x0380FFFF (ARM7 private WRAM, 64 KB)
  ```

  The ARM7 boot code is usually loaded into ARM7 WRAM starting at `0x03800000` or nearby.

- **Block Name**: `arm7boot`

### Post-Import Configuration

1. Open in CodeBrowser
2. Entry point is at offset 0 (the base address)
3. Create a function at the entry point and name it `arm7_boot_entry`
4. Run auto-analysis

### What to Expect

The ARM7 boot code typically:
1. Initializes ARM7-specific hardware (sound, SPI, RTC, touchscreen controller)
2. Sets up stack pointers
3. Configures the SPI bus for touchscreen and firmware flash access
4. Sets up IPC (inter-processor communication) with the ARM9
5. Decompresses and loads Part 4 (arm7gui) into ARM7 WRAM or shared RAM
6. Jumps to the ARM7 GUI entry point

---

## 5. Importing ARM9 GUI Code (arm9gui.bin)

The ARM9 GUI code (Part 3) is the main firmware menu application that runs on the ARM9.

### Import Steps

1. **File > Import File** and select `arm9gui.bin`
2. Import dialog:
   - **Format**: Raw Binary
   - **Language**: `ARM:LE:32:v5t`
   - Click **Options...**

### Import Options

- **Base Address**: The load address is determined by the boot code. The ARM9 boot code decompresses Part 3 into main RAM.

  Typical load addresses:
  ```
  0x02000000 - Main RAM base (common)
  0x02004000 - After the header/exception vectors area
  ```

  **How to find the exact address**: Analyze the ARM9 boot code first. Look for:
  - A decompression routine that reads from firmware flash
  - The destination address passed to that routine (usually in a register like r0 or r1)
  - Alternatively, look for a `BX` or `BL` instruction at the end of the boot code that jumps to the GUI entry

  You can also search for known patterns: the GUI code typically starts with a branch instruction (`B` or `BL`) or a standard C runtime prologue (`PUSH {r4-r11, lr}`).

- **Block Name**: `arm9gui`

### Post-Import Notes

- The ARM9 GUI is the largest code section and contains the bulk of the menu logic
- If the base address is wrong, function calls and data references will not resolve correctly
- A telltale sign of a wrong base address: the decompiler shows nonsensical pointer values, or there are many "bad instruction" errors
- You may need to iterate: import, analyze, check if cross-references make sense, re-import with a corrected address

---

## 6. Importing ARM7 GUI Code (arm7gui.bin)

The ARM7 GUI code (Part 4) handles sound playback, WiFi communication, SPI peripherals, and real-time clock access during menu operation.

### Import Steps

1. **File > Import File** and select `arm7gui.bin`
2. Import dialog:
   - **Format**: Raw Binary
   - **Language**: `ARM:LE:32:v4t`
   - Click **Options...**

### Import Options

- **Base Address**: Determined by the ARM7 boot code's loading routine.

  Typical load addresses:
  ```
  0x03800000 - ARM7 WRAM (if boot code relocates itself)
  0x02380000 - Sometimes loaded to main RAM
  0x037F8000 - Upper ARM7 WRAM area
  ```

  As with the ARM9 GUI, find the exact address by analyzing the ARM7 boot code.

- **Block Name**: `arm7gui`

### Post-Import Notes

- The ARM7 GUI code is smaller than the ARM9 GUI
- It primarily responds to IPC messages from the ARM9
- Key functions to look for: sound driver, SPI read/write, RTC access, touchscreen ADC reading

---

## 7. Key Memory Maps to Define

After importing a binary, you should add memory blocks for the hardware regions that the code accesses. This allows Ghidra to resolve memory references and makes the decompiled output much more readable.

### Adding Memory Blocks

In the CodeBrowser: **Window > Memory Map** (or click the memory map icon in the toolbar), then click the **Add** button (green plus icon).

### ARM9 Memory Map

Add these blocks when analyzing ARM9 code (`arm9boot` or `arm9gui`):

| Block Name      | Start Address | End Address  | Size    | Type       | Permissions |
|-----------------|---------------|--------------|---------|------------|-------------|
| `ITCM`          | `0x01FF8000`  | `0x01FFFFFF` | 32 KB   | ByteMapped or Uninitialized | RWX |
| `MainRAM`       | `0x02000000`  | `0x023FFFFF` | 4 MB    | Uninitialized | RWX |
| `SharedWRAM`    | `0x03000000`  | `0x03007FFF` | 32 KB   | Uninitialized | RW |
| `ARM9_IO`       | `0x04000000`  | `0x04001FFF` | 8 KB    | Uninitialized | RW (Volatile) |
| `PaletteRAM`    | `0x05000000`  | `0x050007FF` | 2 KB    | Uninitialized | RW |
| `VRAM`          | `0x06000000`  | `0x068FFFFF` | ~9 MB   | Uninitialized | RW |
| `OAM`           | `0x07000000`  | `0x070007FF` | 2 KB    | Uninitialized | RW |
| `DTCM`          | `0x027C0000`  | `0x027C3FFF` | 16 KB   | Uninitialized | RW |

Notes:
- **ITCM** (Instruction Tightly Coupled Memory): 32 KB of fast SRAM mapped by CP15. The base address is configurable; `0x01FF8000` is a common mapping, but the boot code may map it at `0x00000000` (overlaying the BIOS vectors). Check the CP15 setup in the boot code to determine the actual mapping.
- **DTCM** (Data Tightly Coupled Memory): 16 KB of fast SRAM. The base address is also configurable via CP15. `0x027C0000` is a typical mapping. The stack is usually placed here.
- **MainRAM**: The retail DS has 4 MB. Debug units have 8 MB (extending to `0x02FFFFFF`). Use 4 MB unless you know the firmware targets a debug unit.
- **VRAM**: The full VRAM region is large and split into banks (A-I). You can create one large block or individual blocks per bank.

### ARM7 Memory Map

Add these blocks when analyzing ARM7 code (`arm7boot` or `arm7gui`):

| Block Name      | Start Address | End Address  | Size    | Type       | Permissions |
|-----------------|---------------|--------------|---------|------------|-------------|
| `MainRAM`       | `0x02000000`  | `0x023FFFFF` | 4 MB    | Uninitialized | RWX |
| `SharedWRAM`    | `0x03000000`  | `0x03007FFF` | 32 KB   | Uninitialized | RW |
| `ARM7_WRAM`     | `0x03800000`  | `0x0380FFFF` | 64 KB   | Uninitialized | RWX |
| `ARM7_IO`       | `0x04000000`  | `0x04000FFF` | 4 KB    | Uninitialized | RW (Volatile) |
| `ARM7_WiFi_IO`  | `0x04800000`  | `0x04807FFF` | 32 KB   | Uninitialized | RW |
| `ARM7_WiFi_RAM` | `0x04804000`  | `0x04805FFF` | 8 KB    | Uninitialized | RW |

Notes:
- The ARM7 and ARM9 share main RAM and shared WRAM, but have separate I/O register spaces at the same address (`0x04000000`). Some registers overlap, many are processor-specific.
- ARM7 has exclusive access to the WiFi hardware region at `0x04800000`.
- ARM7 WRAM at `0x03800000` is private to the ARM7 -- the ARM9 cannot access it.

### Shared Communication Areas

The ARM7 and ARM9 communicate through:
- **IPC registers** at `0x04000180`-`0x0400018B` (IPCSYNC, IPCFIFOCNT, IPCFIFOSEND/RECV)
- **Shared WRAM** at `0x03000000` (configurable via WRAMCNT)
- **Main RAM** at `0x02000000` -- both processors can read/write here; the firmware typically designates specific addresses for IPC mailbox data

---

## 8. Defining Hardware Register Labels

Labeling I/O registers transforms unreadable hex addresses into meaningful names. This is one of the most impactful things you can do for readability.

### How to Add Labels

1. Navigate to the I/O register address in the Listing view
2. Press `L` (or right-click > **Label > Add Label**)
3. Type the register name

Alternatively, create a Ghidra script to batch-import labels (see Section 13).

### ARM9 I/O Registers (0x04000000)

#### Display

| Address      | Name              | Description                        |
|--------------|-------------------|------------------------------------|
| `0x04000000` | `DISPCNT`         | Display control (engine A)         |
| `0x04000002` | `DISPCNT_HI`      | Display control upper halfword     |
| `0x04000004` | `DISPSTAT`        | Display status / VBlank IRQ control|
| `0x04000006` | `VCOUNT`          | Current scanline (read-only)       |
| `0x04000008` | `BG0CNT`          | BG0 control                        |
| `0x0400000A` | `BG1CNT`          | BG1 control                        |
| `0x0400000C` | `BG2CNT`          | BG2 control                        |
| `0x0400000E` | `BG3CNT`          | BG3 control                        |
| `0x04000010` | `BG0HOFS`         | BG0 horizontal scroll              |
| `0x04000012` | `BG0VOFS`         | BG0 vertical scroll                |
| `0x04000014` | `BG1HOFS`         | BG1 horizontal scroll              |
| `0x04000016` | `BG1VOFS`         | BG1 vertical scroll                |
| `0x04000018` | `BG2HOFS`         | BG2 horizontal scroll              |
| `0x0400001A` | `BG2VOFS`         | BG2 vertical scroll                |
| `0x0400001C` | `BG3HOFS`         | BG3 horizontal scroll              |
| `0x0400001E` | `BG3VOFS`         | BG3 vertical scroll                |
| `0x04000020` | `BG2PA`           | BG2 affine parameter A             |
| `0x04000022` | `BG2PB`           | BG2 affine parameter B             |
| `0x04000024` | `BG2PC`           | BG2 affine parameter C             |
| `0x04000026` | `BG2PD`           | BG2 affine parameter D             |
| `0x04000028` | `BG2X`            | BG2 reference point X (32-bit)     |
| `0x0400002C` | `BG2Y`            | BG2 reference point Y (32-bit)     |
| `0x04000030` | `BG3PA`           | BG3 affine parameter A             |
| `0x04000032` | `BG3PB`           | BG3 affine parameter B             |
| `0x04000034` | `BG3PC`           | BG3 affine parameter C             |
| `0x04000036` | `BG3PD`           | BG3 affine parameter D             |
| `0x04000038` | `BG3X`            | BG3 reference point X (32-bit)     |
| `0x0400003C` | `BG3Y`            | BG3 reference point Y (32-bit)     |
| `0x04000040` | `WIN0H`           | Window 0 horizontal bounds         |
| `0x04000042` | `WIN1H`           | Window 1 horizontal bounds         |
| `0x04000044` | `WIN0V`           | Window 0 vertical bounds           |
| `0x04000046` | `WIN1V`           | Window 1 vertical bounds           |
| `0x04000048` | `WININ`           | Inside window 0/1 control          |
| `0x0400004A` | `WINOUT`          | Outside / OBJ window control       |
| `0x0400004C` | `MOSAIC`          | Mosaic size                        |
| `0x04000050` | `BLDCNT`          | Blend control                      |
| `0x04000052` | `BLDALPHA`        | Blend alpha coefficients           |
| `0x04000054` | `BLDY`            | Blend brightness                   |
| `0x04000060` | `DISP3DCNT`       | 3D display control                 |
| `0x04000064` | `DISPCAPCNT`      | Display capture control            |
| `0x0400006C` | `MASTER_BRIGHT`   | Master brightness (engine A)       |

#### DMA

| Address      | Name              | Description                        |
|--------------|-------------------|------------------------------------|
| `0x040000B0` | `DMA0SAD`         | DMA0 source address                |
| `0x040000B4` | `DMA0DAD`         | DMA0 destination address           |
| `0x040000B8` | `DMA0CNT`         | DMA0 control (32-bit)              |
| `0x040000BC` | `DMA1SAD`         | DMA1 source address                |
| `0x040000C0` | `DMA1DAD`         | DMA1 destination address           |
| `0x040000C4` | `DMA1CNT`         | DMA1 control                       |
| `0x040000C8` | `DMA2SAD`         | DMA2 source address                |
| `0x040000CC` | `DMA2DAD`         | DMA2 destination address           |
| `0x040000D0` | `DMA2CNT`         | DMA2 control                       |
| `0x040000D4` | `DMA3SAD`         | DMA3 source address                |
| `0x040000D8` | `DMA3DAD`         | DMA3 destination address           |
| `0x040000DC` | `DMA3CNT`         | DMA3 control                       |

#### Timers

| Address      | Name              | Description                        |
|--------------|-------------------|------------------------------------|
| `0x04000100` | `TM0CNT_L`        | Timer 0 counter value              |
| `0x04000102` | `TM0CNT_H`        | Timer 0 control                    |
| `0x04000104` | `TM1CNT_L`        | Timer 1 counter value              |
| `0x04000106` | `TM1CNT_H`        | Timer 1 control                    |
| `0x04000108` | `TM2CNT_L`        | Timer 2 counter value              |
| `0x0400010A` | `TM2CNT_H`        | Timer 2 control                    |
| `0x0400010C` | `TM3CNT_L`        | Timer 3 counter value              |
| `0x0400010E` | `TM3CNT_H`        | Timer 3 control                    |

#### Input

| Address      | Name              | Description                        |
|--------------|-------------------|------------------------------------|
| `0x04000130` | `KEYINPUT`        | Key status (active low, read-only) |
| `0x04000132` | `KEYCNT`          | Key IRQ control                    |

#### IPC (Inter-Processor Communication)

| Address      | Name              | Description                        |
|--------------|-------------------|------------------------------------|
| `0x04000180` | `IPCSYNC`         | IPC synchronization register       |
| `0x04000184` | `IPCFIFOCNT`      | IPC FIFO control                   |
| `0x04000188` | `IPCFIFOSEND`     | IPC FIFO send (write-only)         |
| `0x04100000` | `IPCFIFORECV`     | IPC FIFO receive (read-only)       |

#### Interrupts

| Address      | Name              | Description                        |
|--------------|-------------------|------------------------------------|
| `0x04000208` | `IME`             | Interrupt Master Enable            |
| `0x04000210` | `IE`              | Interrupt Enable                   |
| `0x04000214` | `IF`              | Interrupt Flags (write 1 to ack)   |

#### Memory / System Control

| Address      | Name              | Description                        |
|--------------|-------------------|------------------------------------|
| `0x04000240` | `VRAMCNT_A`       | VRAM bank A control                |
| `0x04000241` | `VRAMCNT_B`       | VRAM bank B control                |
| `0x04000242` | `VRAMCNT_C`       | VRAM bank C control                |
| `0x04000243` | `VRAMCNT_D`       | VRAM bank D control                |
| `0x04000244` | `VRAMCNT_E`       | VRAM bank E control                |
| `0x04000245` | `VRAMCNT_F`       | VRAM bank F control                |
| `0x04000246` | `VRAMCNT_G`       | VRAM bank G control                |
| `0x04000248` | `VRAMCNT_H`       | VRAM bank H control                |
| `0x04000249` | `VRAMCNT_I`       | VRAM bank I control                |
| `0x04000247` | `WRAMCNT`         | Shared WRAM mapping control        |
| `0x04000300` | `POSTFLG`         | Post boot flag                     |
| `0x04000304` | `POWCNT1`         | Power control                      |

#### Sub Display (Engine B)

| Address      | Name              | Description                        |
|--------------|-------------------|------------------------------------|
| `0x04001000` | `DISPCNT_SUB`     | Display control (engine B)         |
| `0x04001008` | `BG0CNT_SUB`      | Sub BG0 control                    |
| `0x0400100A` | `BG1CNT_SUB`      | Sub BG1 control                    |
| `0x0400100C` | `BG2CNT_SUB`      | Sub BG2 control                    |
| `0x0400100E` | `BG3CNT_SUB`      | Sub BG3 control                    |
| `0x0400106C` | `MASTER_BRIGHT_SUB` | Master brightness (engine B)     |

### ARM7-Specific I/O Registers

These registers are only accessible from the ARM7 processor:

#### SPI (Firmware Flash, Touchscreen, Power Management)

| Address      | Name              | Description                        |
|--------------|-------------------|------------------------------------|
| `0x040001A0` | `AUXSPICNT`       | Auxiliary SPI control (cart)       |
| `0x040001A2` | `AUXSPIDATA`      | Auxiliary SPI data (cart)          |
| `0x040001A4` | `ROMCTRL`         | Cartridge bus ROM control          |
| `0x040001A8` | `CARDCMD`         | Cartridge command (8 bytes)        |
| `0x040001C0` | `SPICNT`          | SPI bus control                    |
| `0x040001C2` | `SPIDATA`         | SPI bus data                       |

#### Sound (ARM7 only)

| Address      | Name              | Description                        |
|--------------|-------------------|------------------------------------|
| `0x04000400` | `SOUND0CNT`       | Sound channel 0 control            |
| `0x04000404` | `SOUND0SAD`       | Sound channel 0 source address     |
| `0x04000408` | `SOUND0TMR`       | Sound channel 0 timer              |
| `0x0400040A` | `SOUND0PNT`       | Sound channel 0 loop point         |
| `0x0400040C` | `SOUND0LEN`       | Sound channel 0 length             |
| `0x04000500` | `SOUNDCNT`        | Master sound control               |
| `0x04000504` | `SOUNDBIAS`       | Sound bias                         |
| `0x04000508` | `SNDCAP0CNT`      | Sound capture 0 control            |
| `0x04000509` | `SNDCAP1CNT`      | Sound capture 1 control            |

#### Power / System

| Address      | Name              | Description                        |
|--------------|-------------------|------------------------------------|
| `0x04000300` | `POSTFLG_ARM7`    | Post boot flag (ARM7)              |
| `0x04000301` | `HALTCNT`         | Halt / sleep control               |
| `0x04000304` | `POWCNT2`         | Sound/WiFi power control           |
| `0x04000308` | `BIOSPROT`        | BIOS read-protection address       |

---

## 9. Analysis Strategy

### Boot Code Analysis

The boot code is the best starting point because it has a known entry point and a relatively linear flow.

#### Step 1: Start at the Entry Point

The first instruction at offset 0 of `arm9boot.bin` (or `arm7boot.bin`) is the entry point. Create a function here.

#### Step 2: Identify CP15 Setup (ARM9 Only)

Look for `MCR` and `MRC` instructions early in the ARM9 boot code. These configure the coprocessor:

```asm
; Typical CP15 initialization sequence
MRC p15, 0, r0, c1, c0, 0    ; Read control register
BIC r0, r0, #0x000F           ; Disable MPU, caches, ITCM, DTCM
MCR p15, 0, r0, c1, c0, 0    ; Write control register

; Set DTCM base and size
MOV r0, #0x027C0000
ORR r0, r0, #0x0A             ; 16 KB size
MCR p15, 0, r0, c9, c1, 0    ; Set DTCM region

; Set ITCM size (base is always 0x00000000 for region register)
MOV r0, #0x20                 ; 32 KB size
MCR p15, 0, r0, c9, c1, 1    ; Set ITCM region
```

When you find these, note the DTCM and ITCM base addresses -- you will need them for your memory map.

**Ghidra tip**: Ghidra may not automatically decode `MCR`/`MRC` instructions with full coprocessor details. Add comments manually describing what each CP15 operation does.

#### Step 3: Find Stack Initialization

Look for writes to `SP` (R13) in different processor modes:

```asm
; Switch to IRQ mode and set stack
MSR CPSR_c, #0xD2            ; IRQ mode, IRQs disabled
LDR SP, =0x027C3F80          ; IRQ stack (in DTCM)

; Switch to SVC mode and set stack
MSR CPSR_c, #0xD3            ; SVC mode, IRQs disabled
LDR SP, =0x027C3FC0          ; SVC stack

; Switch to System mode and set stack
MSR CPSR_c, #0xDF            ; System mode, IRQs disabled
LDR SP, =0x027C3F00          ; System stack
```

#### Step 4: Find the IRQ Handler Setup

The ARM9 typically sets up the IRQ handler by writing to the IRQ vector:

```asm
LDR r0, =irq_handler_address
LDR r1, =0x027FFFFC           ; or DTCM + 0x3FFC
STR r0, [r1]                   ; Set IRQ handler pointer
```

On the NDS, the BIOS IRQ handler reads the user IRQ handler address from `0x027FFFFC` (or DTCM base + 0x3FFC) and branches to it. Label this location as `IRQ_HANDLER_PTR`.

#### Step 5: Find Decompression and Loading

The boot code loads and decompresses the GUI parts. Look for:
- Reads from the SPI flash (ARM7 reads via SPICNT/SPIDATA, then shares data with ARM9)
- A decompression loop -- the firmware uses a custom LZ77 variant. Look for:
  - A loop reading flag bytes
  - Bit-shifting to check individual flag bits
  - Copy-from-earlier-output logic (back-references with length/distance pairs)
  - Byte-by-byte literal copies
- The destination address passed to the decompression function tells you where the GUI code is loaded

#### Step 6: Trace to the GUI Entry

After loading, the boot code jumps to the GUI. Look for:
- `BX rN` or `BL address` near the end of the boot flow
- The target address is the GUI's entry point

### GUI Code Analysis

The GUI code is more complex and requires a different approach.

#### Step 1: Find the Main Loop

Almost all embedded GUI applications have a main loop that:
1. Waits for VBlank (to synchronize with the display refresh)
2. Reads input
3. Updates state
4. Updates graphics
5. Repeats

Look for:
```asm
; VBlank wait via SWI (software interrupt)
SWI #0x05              ; swiWaitForVBlank (ARM encoding)
; or
SWI #0x50000           ; swiWaitForVBlank (Thumb encoding variant)

; Or a manual VBlank wait loop:
wait_vblank:
  LDR r0, =0x04000004   ; DISPSTAT
  LDR r0, [r0]
  TST r0, #1             ; Check VBlank flag
  BEQ wait_vblank
```

Once you find the VBlank wait, look at the surrounding loop structure to identify the main loop.

#### Step 2: Identify the Menu State Machine

The firmware GUI uses a state machine to manage different screens:
- Main menu (DS icon grid: PictoChat, DS Download Play, settings, etc.)
- System settings sub-menus
- Calibration screen
- Alarm settings
- etc.

Look for:
- A variable being compared against multiple values (switch/case or if-else chain)
- Function pointer tables (arrays of addresses indexed by state)
- State transition patterns: read current state, process input, set new state

In the Ghidra decompiler, this often appears as:
```c
switch(menu_state) {
  case 0: handle_main_menu(); break;
  case 1: handle_settings(); break;
  case 2: handle_calibration(); break;
  // ...
}
```

#### Step 3: Find Input Handling

**Button input**:
```asm
LDR r0, =0x04000130     ; KEYINPUT
LDRH r0, [r0]           ; Read 16-bit key state
MVN r0, r0              ; Invert (KEYINPUT is active-low)
AND r0, r0, #0x3FF      ; Mask to valid bits
```

The key bits are:
| Bit | Button  |
|-----|---------|
| 0   | A       |
| 1   | B       |
| 2   | Select  |
| 3   | Start   |
| 4   | Right   |
| 5   | Left    |
| 6   | Up      |
| 7   | Down    |
| 8   | R       |
| 9   | L       |

**Touchscreen input**: The touchscreen is read by the ARM7 via SPI and the coordinates are passed to the ARM9 through IPC or shared memory. Look for reads from a shared RAM location that contains X/Y coordinates.

#### Step 4: Identify Graphics Functions

Look for writes to:
- `DISPCNT` (`0x04000000`) -- configures the display mode
- `VRAMCNT_x` (`0x04000240`+) -- maps VRAM banks
- `BGxCNT` registers -- configures background layers
- DMA transfers to VRAM (`0x06000000` area) -- tile/map/palette loading

Common patterns:
```asm
; DMA copy (fast memcpy to VRAM)
LDR r0, =source_data
LDR r1, =0x06000000      ; VRAM destination
LDR r2, =0x84000000 | (size/2)  ; DMA control: enable, 16-bit, immediate
STR r0, [DMA3SAD]
STR r1, [DMA3DAD]
STR r2, [DMA3CNT]
```

#### Step 5: Find Text Rendering

The firmware renders text for menus, the nickname editor, and system information. Look for:
- Functions that take a string pointer and X/Y coordinates
- References to UTF-16 character data (16-bit values in the range 0x0020-0xFFFF)
- Tile manipulation code (the firmware likely uses a tile-based text renderer)
- References to font data (in `gui_data.bin` / Part 5)

---

## 10. Useful Ghidra Features

### Keyboard Shortcuts for Efficient Analysis

| Key   | Action                                      |
|-------|---------------------------------------------|
| `D`   | Define data at cursor (cycles: byte, word, dword, etc.) |
| `T`   | Set data type at cursor                     |
| `L`   | Add/edit label                              |
| `;`   | Add end-of-line comment                     |
| `F`   | Create function at cursor                   |
| `G`   | Go to address                               |
| `X`   | Show cross-references (xrefs) to current item |
| `Ctrl+Shift+F` | Search for text in all fields      |
| `Ctrl+Shift+E` | Search memory for byte pattern     |
| `P`   | Create pointer at cursor                    |
| `[`   | Create array                                |

### Using the Decompiler

Ghidra's ARM decompiler produces readable C-like output. To get the best results:

1. **Define function signatures**: Right-click a function name > **Edit Function Signature**. Add parameter types and return type. This dramatically improves decompiler output for callees and callers alike.

2. **Retype variables**: In the Decompiler window, right-click a variable > **Retype Variable**. Change `undefined4` to `u32`, pointers to proper struct pointers, etc.

3. **Rename variables**: In the Decompiler window, right-click a variable > **Rename Variable**. Use meaningful names.

4. **Set calling convention**: NDS code typically uses the standard ARM calling convention (AAPCS):
   - `r0`-`r3`: arguments and return value
   - `r4`-`r11`: callee-saved
   - `r12`: scratch (IP)
   - `r13`: stack pointer (SP)
   - `r14`: link register (LR)
   - `r15`: program counter (PC)

### ARM / Thumb Mode Switching

The NDS firmware may switch between ARM and Thumb modes. Ghidra normally handles this automatically via `BX` instruction analysis, but sometimes you need to manually set the mode:

1. Right-click an instruction
2. Select **Processor Options** or **Set Register Values**
3. Set the `TMode` register:
   - `0` = ARM mode (32-bit instructions)
   - `1` = Thumb mode (16-bit instructions)

If you see garbled disassembly, try switching the mode.

### Using Bookmarks

Mark important locations with bookmarks for easy navigation:

1. Place cursor at the target address
2. **Ctrl+D** (or right-click > **Bookmark > Add Bookmark**)
3. Add a description

Suggested bookmarks:
- `ENTRY` -- boot code entry points
- `MAIN_LOOP` -- GUI main loop
- `IRQ_HANDLER` -- interrupt handler
- `DECOMPRESS` -- decompression function
- `TEXT_RENDER` -- text drawing function
- `TOUCH_READ` -- touchscreen input
- `MENU_STATE` -- state machine switch
- `SPI_TRANSFER` -- SPI bus communication

### Cross-Referencing Between ARM7 and ARM9

Since ARM7 and ARM9 are separate programs, Ghidra does not automatically link them. However, they communicate through shared memory and IPC. To trace cross-processor communication:

1. In the ARM9 code, find writes to `IPCFIFOSEND` (`0x04000188`) or `IPCSYNC` (`0x04000180`)
2. Note the command values being sent
3. In the ARM7 code, find the IPC interrupt handler or FIFO read routine
4. Match the command values to understand the protocol

You can keep both programs open in separate CodeBrowser windows and switch between them.

### Searching for Patterns

- **Search > Memory**: Search for byte patterns, e.g., `04 00 00 04` to find references to I/O register base
- **Search > For Strings**: Find embedded strings (set minimum length to 2 for UTF-16)
- **Search > For Instruction Patterns**: Find specific instruction sequences, e.g., all `SWI` calls
- **Search > For Scalars**: Find specific constant values used in code

---

## 11. Creating NDS Data Types in Ghidra

Defining custom data types makes the decompiler output significantly more readable.

### Opening the Data Type Manager

**Window > Data Type Manager** (or it may already be docked on the left side of the CodeBrowser).

Right-click on your program's data type archive and select **New > Structure** to create each type.

### Firmware Header Structure

Create a structure named `FirmwareHeader` (size: 0x200 bytes for the full header, but key fields are in the first 0x20 bytes):

```c
struct FirmwareHeader {         // Offset  Size  Description
    uint16_t arm9_gui_offset;   // 0x000   2     Part 3 ROM offset (shift applied)
    uint16_t arm9_gui_size;     // 0x002   2     Part 3 size (shift applied)
    uint16_t arm7_gui_offset;   // 0x004   2     Part 4 ROM offset
    uint16_t arm7_gui_size;     // 0x006   2     Part 4 size
    uint16_t gui_data_offset;   // 0x008   2     Part 5 ROM offset
    uint16_t gui_data_size;     // 0x00A   2     Part 5 size
    uint16_t arm9_boot_offset;  // 0x00C   2     Part 1 ROM offset
    uint16_t arm9_boot_size;    // 0x00E   2     Part 1 size / shift
    uint16_t arm7_boot_offset;  // 0x010   2     Part 2 ROM offset
    uint16_t arm7_boot_size;    // 0x012   2     Part 2 size / shift
    // ... additional fields follow
};
```

Note: The exact header layout varies by firmware version. Consult GBATEK for the full specification. Some fields use shifted values that must be decoded.

### User Settings Structure

The firmware stores user settings at a known offset (typically `0x3FE00` or `0x7FE00` depending on firmware size). Create this structure:

```c
struct UserSettings {           // Offset  Size  Description
    uint16_t version;           // 0x000   2     Settings version (typically 5)
    uint8_t  favorite_color;    // 0x002   1     Favorite color (0-15)
    uint8_t  birthday_month;    // 0x003   1     Birthday month (1-12)
    uint8_t  birthday_day;      // 0x004   1     Birthday day (1-31)
    uint8_t  padding1;          // 0x005   1     Unused
    uint16_t nickname[10];      // 0x006   20    Nickname (UTF-16LE, max 10 chars)
    uint16_t nickname_length;   // 0x01A   2     Nickname length
    uint16_t message[26];       // 0x01C   52    Personal message (UTF-16LE)
    uint16_t message_length;    // 0x050   2     Message length
    uint8_t  alarm_hour;        // 0x052   1     Alarm hour
    uint8_t  alarm_minute;      // 0x053   1     Alarm minute
    // 0x054-0x05F: Touchscreen calibration data
    uint16_t adc_x1;            // 0x058   2     Calibration point 1 ADC X
    uint16_t adc_y1;            // 0x05A   2     Calibration point 1 ADC Y
    uint8_t  scr_x1;            // 0x05C   1     Calibration point 1 screen X
    uint8_t  scr_y1;            // 0x05D   1     Calibration point 1 screen Y
    uint16_t adc_x2;            // 0x05E   2     Calibration point 2 ADC X
    uint16_t adc_y2;            // 0x060   2     Calibration point 2 ADC Y
    uint8_t  scr_x2;            // 0x062   1     Calibration point 2 screen X
    uint8_t  scr_y2;            // 0x063   1     Calibration point 2 screen Y
    uint16_t language;          // 0x064   2     Language (0=JP,1=EN,2=FR,3=DE,4=IT,5=ES)
    uint8_t  gba_screen;        // 0x066   1     GBA mode screen selection
    uint8_t  backlight_level;   // 0x067   1     Backlight level
    uint32_t rtc_offset;        // 0x068   4     RTC offset
    uint32_t padding2;          // 0x06C   4     Unused
    uint16_t update_counter;    // 0x070   2     Update counter (for wear leveling)
    uint16_t crc16;             // 0x072   2     CRC-16 of bytes 0x000-0x071
};
```

### OAM Entry (Sprite Attribute)

```c
struct OAMEntry {               // Size: 8 bytes
    uint16_t attr0;             // Y position, shape, mode, mosaic, color mode, etc.
    uint16_t attr1;             // X position, size, flip flags (or rotation param)
    uint16_t attr2;             // Tile index, priority, palette number
    uint16_t attr3;             // Rotation/scaling parameter (if rotation enabled)
};
```

For convenience, also define bitfield meanings in comments:
```
attr0 bits:
  [0:7]   Y coordinate
  [8]     Rotation/Scaling flag
  [9]     OBJ Disable (if rot=0) / Double-size (if rot=1)
  [10:11] OBJ Mode (0=Normal, 1=Semi-transparent, 2=OBJ Window, 3=Bitmap)
  [12]    Mosaic enable
  [13]    Color mode (0=16/16 palette, 1=256/1 palette)
  [14:15] Shape (0=Square, 1=Horizontal, 2=Vertical)

attr1 bits:
  [0:8]   X coordinate
  [9:13]  Rotation parameter (if rot=1) / [12]=H-flip, [13]=V-flip (if rot=0)
  [14:15] Size (combined with Shape to determine pixel dimensions)

attr2 bits:
  [0:9]   Tile index
  [10:11] Priority (0=highest, 3=lowest)
  [12:15] Palette number (in 16-color mode)
```

### BG Control Register

```c
struct BGControl {              // Size: 2 bytes (16-bit register)
    uint16_t value;
    // Bit fields:
    //   [0:1]   Priority (0=highest, 3=lowest)
    //   [2:5]   Character base block (tile data offset)
    //   [6]     Mosaic enable
    //   [7]     Color mode (0=16/16, 1=256/1)
    //   [8:12]  Screen base block (tile map offset)
    //   [13]    Ext palette slot / display area overflow
    //   [14:15] Screen size
};
```

### IPC Message Structure

The firmware may use a custom IPC protocol. Define a structure once you have reverse-engineered the format:

```c
struct IPCMessage {
    uint32_t command;           // Command ID
    uint32_t param1;            // Parameter 1
    uint32_t param2;            // Parameter 2
    uint32_t result;            // Result / status
};
```

The actual layout depends on what you discover during analysis. Common IPC commands in the firmware include:
- Touchscreen coordinate request/response
- RTC read/write
- Sound playback commands
- WiFi operations
- Power management commands

### Applying Structures

To apply a structure to data in the Listing:
1. Navigate to the address where the structure resides
2. Right-click > **Data > Choose Data Type**
3. Select your structure
4. Or press `T` and type the structure name

To apply a structure in the Decompiler:
1. Right-click a variable or pointer
2. Select **Retype Variable**
3. Enter `struct FirmwareHeader *` (or whatever type)

---

## 12. Tips for Reverse Engineering the Firmware GUI

### What the Firmware GUI Does

The DS firmware GUI provides these functions:
- **Main menu**: Grid of icons (PictoChat, DS Download Play, brightness, and a game card slot)
- **System settings**: Accessed via the settings icon
  - Language selection
  - Date and time setup
  - Nickname and personal message editor
  - Touchscreen calibration
  - Alarm clock settings
  - System information display (firmware version, MAC address)
  - GBA screen selection (top/bottom)
- **Health and Safety screen**: Shown on first boot or after removing the battery
- **Auto-boot**: If a game card is inserted, the firmware can auto-boot it

### Finding Text Handling

The firmware uses **UTF-16LE** encoding for all user-visible text.

**Search strategy**:
1. In Ghidra, go to **Search > For Strings**
2. Set **Minimum Length** to 2
3. Check **Unicode (UTF-16)**
4. Search the `gui_data` binary for known strings

Known text patterns to search for:
- Menu item names (language-dependent)
- Days of the week, month names
- Error messages
- Version strings

If you do not find readable strings, the text may be stored as tile indices rather than character codes. In that case, look for the font/character mapping table in `gui_data.bin`.

### Finding the Touchscreen Calibration Routine

The calibration screen is one of the most identifiable functions:

1. It displays crosshair targets on the screen at known positions
2. It reads touchscreen ADC values via IPC with the ARM7
3. It computes calibration parameters (affine transform from ADC to screen coordinates)
4. It writes the results to the UserSettings structure

To find it:
- Search for writes to the calibration fields in UserSettings (offsets 0x058-0x063)
- Look for code that draws at specific screen coordinates (the calibration targets are usually at fixed positions like (20,20) and (232,172) on the 256x192 screen)
- Look for division operations (the calibration math involves dividing ADC ranges by screen ranges)

### Understanding the IPC Protocol

The ARM9 and ARM7 communicate extensively. Common patterns:

**ARM9 side (requesting data)**:
```c
// Send command to ARM7
REG_IPCFIFOSEND = COMMAND_READ_TOUCH;

// Wait for response
while (REG_IPCFIFOCNT & FIFO_EMPTY) {}
uint32_t response = REG_IPCFIFORECV;
```

**ARM7 side (servicing requests)**:
```c
// In IPC interrupt handler or polling loop
uint32_t cmd = REG_IPCFIFORECV;
switch (cmd) {
    case COMMAND_READ_TOUCH:
        read_touchscreen(&x, &y);
        REG_IPCFIFOSEND = (y << 16) | x;
        break;
    // ...
}
```

Identifying the command constants is key to understanding the protocol.

### Sound Handling

Sound is entirely managed by the ARM7. The firmware GUI plays:
- Button click sounds
- Menu transition sounds
- The alarm sound
- The keyboard click sound (in the nickname editor)

Look in the ARM7 GUI code for:
- Writes to sound channel registers (`0x04000400`+)
- Sound data addresses (PCM samples or PSG settings)
- IPC handlers that trigger sound playback

### WiFi Configuration

WiFi setup (WFC settings) is handled by Part 4 (ARM7 GUI) with UI coordination from Part 3 (ARM9 GUI). The WiFi hardware registers are at `0x04800000`. Key areas:
- Access point scanning
- WEP/WPA key entry
- Connection testing
- WFC user profile storage in firmware flash

WiFi reverse engineering is considerably more complex than the rest of the firmware and is best approached after the main GUI is well understood.

### Graphics Architecture

The firmware GUI uses the 2D hardware engines. Typical setup:

- **Engine A** (main display, usually top screen): Tiled backgrounds for menus, sprites for cursors and icons
- **Engine B** (sub display, usually bottom screen): Tiled backgrounds, sprites for touch interface elements

The display configuration can be checked by reading the `DISPCNT` value written during initialization:
```
Mode 0: 4 tiled BGs (most common for menus)
Mode 1: 2 tiled BGs + 1 affine BG
Mode 3: Extended rotation BGs
Mode 5: Bitmap mode (used for some screens)
```

VRAM bank mapping is configured via `VRAMCNT_A` through `VRAMCNT_I`. The firmware typically maps:
- VRAM-A/B to BG-VRAM for engine A tile/map data
- VRAM-C to BG-VRAM for engine B
- VRAM-D or E to OBJ-VRAM for sprites

### Identifying Common Functions

Here is a list of function signatures to watch for:

| Pattern | Likely Function |
|---------|----------------|
| Reads `KEYINPUT`, inverts, masks | `read_keys()` |
| Writes to `DISPCNT` and `BGxCNT` | `init_display()` or `setup_bg()` |
| DMA copy to `0x05000000` area | `load_palette()` |
| DMA copy to `0x06000000` area | `load_tiles()` or `load_tilemap()` |
| Loops with `VCOUNT` check | `wait_vblank()` |
| `SWI 0x05` | `swiWaitForVBlank()` |
| `SWI 0x0B` or `SWI 0x0C` | `swiCpuSet()` or `swiCpuFastSet()` (memcpy/memset) |
| `SWI 0x11` | `swiDecompressLZ77()` (BIOS LZ decompression) |
| Writes to `0x040001C0`/`0x040001C2` | `spi_transfer()` |
| Complex loop with back-references | Custom LZ77 decompression |
| Writes to `IPCFIFOSEND` | IPC command send |
| Reads `IPCFIFORECV` | IPC command receive |
| Reads from SPI with device select 1 | `firmware_flash_read()` |
| Reads from SPI with device select 0 | `power_management_read()` |
| Reads from SPI with device select 2 | `touchscreen_read()` |
| Writes struct at settings offset | `save_user_settings()` |
| CRC-16 computation loop | `calc_crc16()` |

---

## 13. Exporting Results

### Exporting Function Labels and Comments

#### Via Ghidra Script (Python / Jython)

Create a script to export all function names and addresses:

```python
# export_functions.py -- Run in Ghidra's Script Manager
# Exports all defined functions to a text file

import os

output_path = os.path.expanduser("~/ds_firmware_functions.txt")
fm = currentProgram.getFunctionManager()

with open(output_path, "w") as f:
    f.write("Address\tName\tSize\n")
    func = fm.getFunctionIterator(True)  # forward iterator
    for fn in func:
        addr = fn.getEntryPoint()
        name = fn.getName()
        size = fn.getBody().getNumAddresses()
        f.write("0x{}\t{}\t{}\n".format(addr, name, size))

print("Exported to " + output_path)
```

#### Export Comments

```python
# export_comments.py -- Run in Ghidra's Script Manager
# Exports all comments (EOL, Pre, Post, Plate)

import os
from ghidra.program.model.listing import CodeUnit

output_path = os.path.expanduser("~/ds_firmware_comments.txt")
listing = currentProgram.getListing()
mem = currentProgram.getMemory()

with open(output_path, "w") as f:
    f.write("Address\tType\tComment\n")
    for block in mem.getBlocks():
        addr = block.getStart()
        end = block.getEnd()
        while addr is not None and addr.compareTo(end) <= 0:
            cu = listing.getCodeUnitAt(addr)
            if cu is not None:
                for comment_type in [CodeUnit.EOL_COMMENT, CodeUnit.PRE_COMMENT,
                                      CodeUnit.POST_COMMENT, CodeUnit.PLATE_COMMENT]:
                    comment = cu.getComment(comment_type)
                    if comment:
                        type_name = ["EOL", "PRE", "POST", "PLATE"][comment_type]
                        f.write("0x{}\t{}\t{}\n".format(addr, type_name, comment.replace("\n", " ")))
                addr = cu.getMaxAddress().next()
            else:
                addr = addr.next()

print("Exported to " + output_path)
```

### Generating C Header Files from Ghidra Types

#### Method 1: Ghidra Export (Built-in)

1. In the Data Type Manager, right-click on your program's data type category
2. Select **Export C Header**
3. Choose output file location
4. This exports all structures, enums, and typedefs as a `.h` file

#### Method 2: Script-Based Export

```python
# export_types.py -- Export data types as C header
import os

output_path = os.path.expanduser("~/ds_firmware_types.h")
dtm = currentProgram.getDataTypeManager()

with open(output_path, "w") as f:
    f.write("#ifndef DS_FIRMWARE_TYPES_H\n")
    f.write("#define DS_FIRMWARE_TYPES_H\n\n")
    f.write("#include <stdint.h>\n\n")

    for dt in dtm.getAllDataTypes():
        if hasattr(dt, 'getNumComponents'):  # it's a structure
            f.write("typedef struct {\n")
            for i in range(dt.getNumComponents()):
                comp = dt.getComponent(i)
                f.write("    {} {};  // offset 0x{:X}, size {}\n".format(
                    comp.getDataType().getName(),
                    comp.getFieldName() or "field_0x{:X}".format(comp.getOffset()),
                    comp.getOffset(),
                    comp.getLength()
                ))
            f.write("}} {};\n\n".format(dt.getName()))

    f.write("#endif\n")

print("Exported to " + output_path)
```

### Batch Label Import Script

If you have prepared a list of hardware register labels, you can import them all at once:

```python
# import_labels.py -- Import labels from a text file
# File format: one "address label" pair per line, e.g.:
#   0x04000000 DISPCNT
#   0x04000004 DISPSTAT

import os

label_file = os.path.expanduser("~/ds_io_labels.txt")
st = currentProgram.getSymbolTable()
af = currentProgram.getAddressFactory()
space = af.getDefaultAddressSpace()

with open(label_file, "r") as f:
    for line in f:
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        parts = line.split()
        if len(parts) >= 2:
            addr_str = parts[0]
            label = parts[1]
            addr = space.getAddress(int(addr_str, 16))
            st.createLabel(addr, label, ghidra.program.model.symbol.SourceType.USER_DEFINED)
            print("Labeled 0x{} as {}".format(addr, label))

print("Done importing labels.")
```

Create a `ds_io_labels.txt` file with all the register addresses from Section 8 and run this script to label them all in one go.

### Saving and Sharing Your Analysis

- **Ghidra project files** (`.gpr` / `.rep` directories) contain all your analysis -- functions, labels, comments, types, bookmarks
- Use **File > Export Program** to export in various formats:
  - **Ghidra XML** -- full round-trip format, can be re-imported
  - **Intel HEX** / **Binary** -- raw output with modifications
- For team collaboration, consider using a **Ghidra Server** (shared project) to allow multiple analysts to work on the same firmware simultaneously
- You can also export individual analysis elements (labels, comments, types) using the scripts above, and share the text files with collaborators who can import them into their own Ghidra projects

---

## Appendix A: Quick Reference -- Memory Map Summary

```
00000000-00003FFF  ARM9 BIOS (32 KB, read-protected after boot)
01FF8000-01FFFFFF  ITCM (32 KB, ARM9 only, configurable base)
02000000-023FFFFF  Main RAM (4 MB, shared ARM7/ARM9)
027C0000-027C3FFF  DTCM (16 KB, ARM9 only, configurable base)
03000000-03007FFF  Shared WRAM (32 KB, mapping configurable)
03800000-0380FFFF  ARM7 WRAM (64 KB, ARM7 only)
04000000-04001FFF  I/O Registers (ARM9: 8 KB; ARM7: 4 KB at same base)
04800000-04807FFF  ARM7 WiFi I/O and RAM
05000000-050007FF  Palette RAM (2 KB)
06000000-068FFFFF  VRAM (656 KB total, banked)
07000000-070007FF  OAM (2 KB)
```

## Appendix B: Firmware Flash Layout

```
Offset    Size      Description
000000h   200h      Firmware header
000200h   varies    ARM9 boot code (Part 1, compressed)
varies    varies    ARM7 boot code (Part 2, compressed)
varies    varies    ARM9 GUI code (Part 3, compressed)
varies    varies    ARM7 GUI code (Part 4, compressed)
varies    varies    GUI data (Part 5, compressed)
03FE00h   100h      User settings (copy 1)
03FF00h   100h      User settings (copy 2)
```

Two copies of user settings are maintained for redundancy. The copy with the higher `update_counter` is the active one.

## Appendix C: SWI (Software Interrupt) Reference

Common SWI calls used in the firmware:

| SWI Number (ARM) | SWI Number (Thumb) | Name                    | Description                                |
|-------------------|---------------------|-------------------------|--------------------------------------------|
| `0x00`           | `0x00`              | SoftReset               | Reset to firmware                          |
| `0x01`           | `0x01`              | RegisterRamReset        | Clear RAM regions                          |
| `0x03`           | `0x03`              | WaitByLoop              | Delay loop                                 |
| `0x04`           | `0x04`              | IntrWait                | Wait for specific interrupt                |
| `0x05`           | `0x05`              | VBlankIntrWait          | Wait for VBlank interrupt                  |
| `0x06`           | `0x06`              | Halt                    | Halt CPU until interrupt                   |
| `0x09`           | `0x09`              | Div                     | Signed division                            |
| `0x0B`           | `0x0B`              | CpuSet                  | Memory copy/fill (word/halfword)           |
| `0x0C`           | `0x0C`              | CpuFastSet              | Fast memory copy/fill (8-word blocks)      |
| `0x0E`           | `0x0E`              | GetBiosChecksum         | Return BIOS checksum                       |
| `0x11`           | `0x11`              | LZ77UnCompReadByCallbackWrite | LZ77 decompression                  |
| `0x13`           | `0x13`              | HuffUnCompReadByCallback | Huffman decompression                     |
| `0x14`           | `0x14`              | RLUnCompReadByCallbackWrite | Run-length decompression               |

Note: ARM SWI numbers use bits [23:16] of the SWI instruction word, while Thumb SWI numbers use bits [7:0]. The actual number is the same value, but the instruction encoding differs.
