# Nintendo DS Firmware Format Reference

> **Superseded (2026-10-04):** the verified, authoritative description is `kameware/docs/spec/02_flash_image.md`.
> This document has known errors (Huffman format of parts 3/4/5, CRC coverage and initial values,
> decrypt/decompress order of parts 1/2, user-settings offsets from 0x52, access-point layout);
> spec 02 §2.11 lists every correction.

## 1. Overview

The Nintendo DS firmware is stored in a 256 KB (262,144 bytes) SPI flash chip on the motherboard. The chip model varies by hardware revision:

| Hardware      | Flash Chip    | Size   |
|---------------|---------------|--------|
| DS (NTR)      | ST M45PE20    | 256 KB |
| DS Lite (USG) | ST M35PE20    | 256 KB |
| iQue DS       | (variant)     | 256 KB |

The firmware contains five logical parts plus a header, WiFi calibration data, WiFi access point storage, and dual user settings areas.

### Five Parts

| Part | Content                  | Compression       | Encryption |
|------|--------------------------|--------------------|------------|
| 1    | ARM9 boot code           | Blowfish + LZ77   | Yes        |
| 2    | ARM7 boot code           | Blowfish + LZ77   | Yes        |
| 3    | ARM9 GUI code            | Huffman            | No         |
| 4    | ARM7 WiFi/GUI code       | Huffman            | No         |
| 5    | GUI data/graphics        | Huffman            | No         |

Parts 1 and 2 are first encrypted with Blowfish, then compressed with LZ77/LZSS. Parts 3, 4, and 5 are compressed with a two-tree Huffman scheme.

---

## 2. Memory Layout

```
Offset Range       Size      Description
--------------------------------------------------------------
00000h - 00029h    002Ah     Firmware Header
0002Ah - 001FFh    01D6h     WiFi Calibration Data
00200h - 3F9FFh    3F800h    Firmware Code/Data (Parts 1-5)
3FA00h - 3FBFFh    0200h     WiFi Access Point Slot 0 (+ extended)
3FC00h - 3FDFFh    0200h     WiFi Access Point Slot 1 (+ extended)
3FE00h - 3FEFFh    0100h     User Settings Area 0
3FF00h - 3FFFFh    0100h     User Settings Area 1
```

**Note:** The WiFi access point area at `3FA00h-3FDFFh` is sometimes described as three 100h-byte slots (`3FA00h`, `3FB00h`, `3FC00h`) in the basic configuration, but the extended format uses two 200h-byte slots. The exact layout depends on the firmware version. In the basic (non-extended) format:

```
3FA00h - 3FAFFh    0100h     WiFi Access Point Slot 0
3FB00h - 3FBFFh    0100h     WiFi Access Point Slot 1
3FC00h - 3FCFFh    0100h     WiFi Access Point Slot 2
3FD00h - 3FDFFh    0100h     (Unused / padding)
```

The five firmware parts are stored consecutively within the `00200h-3F9FFh` region. Their exact positions and sizes are determined by the header fields.

---

## 3. Firmware Header (00000h - 001FFh)

### 3.1 Main Header Fields (00000h - 00029h)

| Offset | Size    | Description                                                    |
|--------|---------|----------------------------------------------------------------|
| 000h   | 2 bytes | Part 3 ROM address / 8                                        |
| 002h   | 2 bytes | Part 4 ROM address / 8                                        |
| 004h   | 2 bytes | CRC16 of Part 3 + Part 4 (combined data)                      |
| 006h   | 2 bytes | CRC16 of Part 1 + Part 2 (combined data)                      |
| 008h   | 4 bytes | Firmware identifier (typically `"MAC"` + version byte)         |
| 00Ch   | 2 bytes | Part 1 ARM9 boot ROM address / 2^(2 + shift1)                 |
| 00Eh   | 2 bytes | Part 1 ARM9 boot RAM address factor (see calculation below)   |
| 010h   | 2 bytes | Part 2 ARM7 boot ROM address / 2^(2 + shift3)                 |
| 012h   | 2 bytes | Part 2 ARM7 boot RAM address factor (see calculation below)   |
| 014h   | 2 bytes | Shift amounts (bits 0-11) + chip size indicator               |
| 016h   | 2 bytes | Part 5 data/gfx ROM address / 8                               |
| 018h   | 5 bytes | Timestamp (BCD-encoded: minute, hour, day, month, year)        |
| 01Dh   | 1 byte  | Console type                                                   |
| 01Eh   | 2 bytes | Unknown / reserved                                             |
| 020h   | 2 bytes | User settings offset / 8                                       |
| 022h   | 2 bytes | Unknown                                                        |
| 024h   | 2 bytes | Unknown (CRC or flags)                                         |
| 026h   | 2 bytes | CRC16 of Part 5                                                |
| 028h   | 2 bytes | Unknown / reserved                                             |

### 3.2 Console Type Values (offset 01Dh)

| Value | Console                |
|-------|------------------------|
| FFh   | Nintendo DS (NTR)      |
| 20h   | Nintendo DS Lite (USG) |
| 57h   | Nintendo DSi (TWL)     |
| 43h   | iQue DS                |
| 63h   | iQue DS Lite           |

### 3.3 Timestamp Format (offset 018h)

The 5-byte timestamp is BCD-encoded (each nibble represents one decimal digit):

| Byte | Content          | Example (BCD) |
|------|------------------|----------------|
| 018h | Minute (00-59)   | 30h = minute 30|
| 019h | Hour (00-23)     | 14h = hour 14  |
| 01Ah | Day (01-31)      | 25h = day 25   |
| 01Bh | Month (01-12)    | 09h = September|
| 01Ch | Year (00-99)     | 05h = 2005     |

### 3.4 Shift Amounts (offset 014h)

The 16-bit value at offset `014h` encodes four 3-bit shift values used in address calculations:

```
Bits  0- 2: shift1 (Part 1 ROM address shift)
Bits  3- 5: shift2 (Part 1 RAM address shift)
Bits  6- 8: shift3 (Part 2 ROM address shift)
Bits  9-11: shift4 (Part 2 RAM address shift)
Bits 12-15: Chip size indicator / flags
```

Extract with:
```c
uint16_t shifts = header[0x14] | (header[0x15] << 8);
int shift1 = (shifts >>  0) & 0x07;
int shift2 = (shifts >>  3) & 0x07;
int shift3 = (shifts >>  6) & 0x07;
int shift4 = (shifts >>  9) & 0x07;
```

### 3.5 ROM/RAM Address Calculations

**Parts 3, 4, and 5** (simple 8-byte granularity):
```
Part3_ROM_addr = header_u16[000h] * 8
Part4_ROM_addr = header_u16[002h] * 8
Part5_ROM_addr = header_u16[016h] * 8
```

**Part 1 (ARM9 boot code):**
```
Part1_ROM_addr = header_u16[00Ch] * 2^(2 + shift1)
Part1_RAM_addr = 0x02800000 - header_u16[00Eh] * 2^(2 + shift2)
```

**Part 2 (ARM7 boot code):**
```
Part2_ROM_addr = header_u16[010h] * 2^(2 + shift3)
Part2_RAM_addr = 0x03810000 - header_u16[012h] * 2^(2 + shift4)
```

### 3.6 Firmware Identifier (offset 008h)

The 4-byte identifier at `008h` usually reads as the ASCII string `"MAC"` followed by a version byte. The first three bytes `4D 41 43` (`"MAC"`) are constant across most firmware versions. The fourth byte indicates the firmware version/revision.

This identifier is also used as the seed for the Blowfish encryption key applied to Parts 1 and 2.

### 3.6b Official names and boot-ROM loading (DS boot ROM source, 2026-10-02)

The DS boot ROM (BIOS) source, version TS1 2004-03-04 (`IrisSubp/IrisSubpMon`, reference only), defines
the part of the header it reads as `FlashHeader` (copied to `SharedWork.flashHeader`, 0x027FF830):

| Offset | Official name (BIOS)      | Use in the retail firmware                          |
|--------|---------------------------|-----------------------------------------------------|
| 000h   | `macAddr_l` (u32)         | Part 3 / Part 4 ROM offsets / 8 (repurposed)        |
| 004h   | `macAddr_h` (u16)         | CRC16 of Parts 3 + 4 (repurposed)                   |
| 006h   | `crc16`                   | CRC16 of Parts 1 + 2, checked by the BIOS           |
| 008h   | `blowfishKey` (u32)       | Blowfish key ("MAC" + version)                      |
| 00Ch   | `arm9RomOffset`           | Part 1 ROM offset, unit `4 << arm9RomAlign`         |
| 00Eh   | `arm9RamInvOffset`        | Part 1 RAM = 0x02800000 - value * (`4 << arm9RamAlign`) |
| 010h   | `arm7RomOffset`           | Part 2 ROM offset, unit `4 << arm7RomAlign`         |
| 012h   | `arm7RamInvOffset`        | Part 2 RAM = END - value * (`4 << arm7RamAlign`)    |
| 014h   | bit fields: `arm9RomAlign`:3, `arm9RamAlign`:3, `arm7RomAlign`:3, `arm7RamAlign`:3, `arm7PlaceMmem`:1 | END = 0x02800000 when `arm7PlaceMmem`, else 0x03810000 |
| 016h   | `rsv2Byte`                | Part 5 ROM offset / 8 (repurposed)                  |
| 018h   | `unScrambleKey[2]` (8 bytes) | timestamp / console type (repurposed)            |

BIOS loading (`LoadFlashDemo`, `IrisSubpMonSpi.c`): Blowfish table built from `blowfishKey`
(`MakeBlowfishFlashTable`, initial table `BlowfishInitTable.s` = the BIOS key table); each part is
decompressed with `UnCompLZ77Short` (16-bit writes) whose byte reader decrypts the flash 8 bytes at a
time; the CRC is `GetInvCRC16` (initial value 0xFFFF) over the decompressed Part 1, continued with
`GetCRC16` over the decompressed Part 2, and compared with `crc16` (mismatch: `SharedWork.flashCrcError`).
`SharedWork` (0x027FF800) also gives the BIOS fields the firmware reads: `cardSequenceNo` (+0x10, card
loading state of `CalledFormIPL2`), `flashArm9RamAddr`/`flashArm7RamAddr` (+0x20/+0x24), header errors
and `flashCrcError` (+0x28..+0x2C). The firmware ARM7 boot gets three BIOS procedures through SWI 0x1D
(`GetFuncp4IPL2`, XOR-masked with the key bytes `I2`,0,0): `CardIntr`, `CalledFormIPL2` (card loading
state machine; -2 once the REG_PAUSE check flag is set) and `SetPause2Agb` (GBA mode entry), see
`src/match/arm7boot/user/boot_load.c` (`boot_GetBiosProcs`, `boot_EnterAgbMode`).

### 3.7 User Settings Offset (offset 020h)

```
user_settings_addr = header_u16[020h] * 8
```

Typically this resolves to `0x3FE00`, pointing to the first of the two user settings areas.

---

## 4. Parts Description

### 4.1 Part 1 - ARM9 Boot Code

- **Encryption:** Blowfish (64-bit block cipher)
- **Compression:** LZ77/LZSS
- **Destination RAM:** `0x02800000 - (factor * 2^(2+shift2))`
- **Purpose:** Initial ARM9 bootstrap. After decryption and decompression, this code is responsible for initializing the ARM9 processor, setting up memory, and loading the remaining firmware parts (Part 3, Part 5).

### 4.2 Part 2 - ARM7 Boot Code

- **Encryption:** Blowfish (64-bit block cipher)
- **Compression:** LZ77/LZSS
- **Destination RAM:** `0x03810000 - (factor * 2^(2+shift4))`
- **Purpose:** Initial ARM7 bootstrap. After decryption and decompression, this code handles ARM7 initialization, WiFi hardware setup, SPI device management, and loading Part 4.

### 4.3 Part 3 - ARM9 GUI Code

- **Compression:** Huffman (two-tree)
- **Destination:** ARM9 memory
- **Purpose:** Contains the firmware menu/GUI executable code for the ARM9 side. This includes the main menu, settings screens, PictoChat, alarm, and DS Download Play interfaces.

### 4.4 Part 4 - ARM7 WiFi/GUI Code

- **Compression:** Huffman (two-tree)
- **Destination:** ARM7 memory
- **Purpose:** Contains the ARM7-side support code for the GUI, including WiFi driver code, sound drivers, touchscreen handling, and real-time clock access.

### 4.5 Part 5 - GUI Data/Graphics

- **Compression:** Huffman (two-tree)
- **Destination:** ARM9 memory (VRAM/main RAM)
- **Purpose:** Contains all graphical assets for the firmware GUI: background tiles, tilemaps, sprite tiles, font data, palette data, and UI string tables.

### 4.6 Part Size Determination

Each compressed part begins with a header that indicates its decompressed size. The compressed size can be determined by:

- Parts 3 and 4: The region from Part 3 ROM address to Part 4 ROM address is Part 3. Part 4 extends from its ROM address to Part 1 ROM address (or Part 5, depending on layout).
- The actual compressed data ends where the next part begins, but the decompressor will stop when it has produced the expected number of output bytes.

The order of parts in ROM is typically: Part 3, Part 4, Part 1, Part 2, Part 5 (but verify from header addresses).

---

## 5. Compression Formats

### 5.1 LZ77/LZSS (Parts 1 and 2)

Parts 1 and 2 use a standard LZSS variant (the same as the BIOS `SWI 11h` decompression). The data must first be decrypted with Blowfish before decompression.

#### Header

```
Byte 0:     Compression type = 10h (LZ77)
Bytes 1-3:  Decompressed size (24-bit little-endian)
```

Full 32-bit header word (little-endian):
```
uint32_t header = read_u32(src);
uint8_t  type   = header & 0xFF;          // must be 0x10
uint32_t size   = (header >> 8) & 0xFFFFFF;
```

#### Compressed Data Stream

After the 4-byte header, data is organized in groups led by a flag byte:

```
[flag_byte] [block0] [block1] [block2] [block3] [block4] [block5] [block6] [block7]
```

The flag byte contains 8 flag bits, one per block. **Bit 7 corresponds to block 0** (the first block processed), and bit 0 corresponds to block 7 (processed last).

For each bit, starting from bit 7 down to bit 0:

- **Flag bit = 0: Literal byte**
  - Read 1 byte from the input and copy it to the output.

- **Flag bit = 1: Back-reference**
  - Read 2 bytes: `[byte0] [byte1]`
  - `length = ((byte0 >> 4) & 0x0F) + 3` (range: 3-18)
  - `offset = ((byte0 & 0x0F) << 8) | byte1` + 1 (range: 1-4096)
  - Copy `length` bytes from `(output_position - offset)` to the current output position.

#### Pseudocode

```c
void lz77_decompress(const uint8_t *src, uint8_t *dst) {
    uint32_t header = read_u32_le(src);
    // assert((header & 0xFF) == 0x10);
    uint32_t decomp_size = header >> 8;
    src += 4;

    uint32_t out_pos = 0;
    while (out_pos < decomp_size) {
        uint8_t flags = *src++;
        for (int i = 7; i >= 0 && out_pos < decomp_size; i--) {
            if (flags & (1 << i)) {
                // Back-reference
                uint8_t b0 = *src++;
                uint8_t b1 = *src++;
                int length = ((b0 >> 4) & 0x0F) + 3;
                int offset = (((b0 & 0x0F) << 8) | b1) + 1;
                for (int j = 0; j < length && out_pos < decomp_size; j++) {
                    dst[out_pos] = dst[out_pos - offset];
                    out_pos++;
                }
            } else {
                // Literal
                dst[out_pos++] = *src++;
            }
        }
    }
}
```

### 5.2 Huffman Compression (Parts 3, 4, and 5)

Parts 3, 4, and 5 use a two-tree Huffman encoding scheme. This is not the standard BIOS Huffman (SWI 13h); it is a custom format using two separate Huffman trees: one for literal/length values and one for back-reference offsets.

#### Overall Structure

The compressed stream consists of:
1. Huffman tree 1 definition (for literals and lengths)
2. Huffman tree 2 definition (for offsets)
3. Compressed bitstream (big-endian bit ordering)

#### Tree Encoding

Each Huffman tree is stored as a serialized binary tree. The tree definition begins with a byte indicating the number of nodes, followed by the tree data. Nodes are stored in a breadth-first (level-order) traversal.

Each node entry consists of:
- 1 byte: flags/offset
  - Bit 7: left child is a leaf
  - Bit 6: right child is a leaf
  - Bits 0-5: relative offset to children (in node entries)

Leaf values are stored inline within the tree data.

#### Bitstream Decoding

The bitstream is read in **big-endian** order: the most significant bit of each byte is consumed first.

For each output token:
1. Decode a value from Huffman tree 1.
2. If the value is in the range `0x00 - 0xFF`, it is a **literal byte**. Output it directly.
3. If the value is greater than `0xFF` (specifically `0x100` and above), it represents a **back-reference**:
   - `length = value - 253` (so value `0x100` = 3, `0x101` = 4, etc., matching the minimum copy length of 3)
   - Decode an offset value from Huffman tree 2.
   - Copy `length` bytes from `(output_position - offset - 1)` to the current output position.

#### Pseudocode

```c
void huffman_decompress(bitstream *bs, uint8_t *dst, uint32_t decomp_size) {
    huffman_tree tree1, tree2;
    build_tree(&tree1, bs);  // literal/length tree
    build_tree(&tree2, bs);  // offset tree

    uint32_t out_pos = 0;
    while (out_pos < decomp_size) {
        int value = decode_symbol(&tree1, bs);
        if (value < 0x100) {
            // Literal byte
            dst[out_pos++] = (uint8_t)value;
        } else {
            // Back-reference
            int length = value - 253;
            int offset = decode_symbol(&tree2, bs);
            for (int i = 0; i < length && out_pos < decomp_size; i++) {
                dst[out_pos] = dst[out_pos - offset - 1];
                out_pos++;
            }
        }
    }
}

int decode_symbol(huffman_tree *tree, bitstream *bs) {
    node *current = tree->root;
    while (!is_leaf(current)) {
        int bit = read_bit_be(bs);  // big-endian: MSB first
        if (bit == 0)
            current = current->left;
        else
            current = current->right;
    }
    return current->value;
}
```

---

## 6. Blowfish Encryption (Parts 1 and 2)

Parts 1 and 2 are encrypted using a Blowfish variant before being LZ77 compressed. The decryption must be performed before decompression.

### 6.1 Algorithm Overview

Blowfish is a 64-bit block cipher using a variable-length key. The DS firmware uses a key derived from the firmware identifier at header offset `008h`.

### 6.2 Key Structure

The Blowfish key schedule produces:
- **P-array:** 18 x 32-bit subkeys (P[0] through P[17])
- **S-boxes:** 4 x 256 x 32-bit substitution boxes

Total key data size: `18*4 + 4*256*4 = 72 + 4096 = 4168 bytes (0x1048 bytes)`

### 6.3 Key Derivation

The key is derived from the 4-byte firmware identifier (offset `008h`) through multiple application rounds:

1. Start with the standard Blowfish initial P-array and S-box constants.
2. XOR the firmware identifier bytes cyclically into the P-array.
3. Perform the standard Blowfish key expansion: encrypt a 64-bit zero block with the current key state, then use the output to replace P[0]/P[1], re-encrypt to get P[2]/P[3], and so on through all P-array entries and S-box entries.

### 6.4 Decryption

Blowfish decryption processes data in 8-byte (64-bit) blocks:

```c
void blowfish_decrypt_block(uint32_t *L, uint32_t *R, uint32_t P[18], uint32_t S[4][256]) {
    for (int i = 17; i > 1; i--) {
        *L ^= P[i];
        *R ^= F(*L, S);
        // swap L and R
        uint32_t tmp = *L;
        *L = *R;
        *R = tmp;
    }
    // Undo last swap
    uint32_t tmp = *L;
    *L = *R;
    *R = tmp;
    *R ^= P[1];
    *L ^= P[0];
}

uint32_t F(uint32_t x, uint32_t S[4][256]) {
    uint8_t a = (x >> 24) & 0xFF;
    uint8_t b = (x >> 16) & 0xFF;
    uint8_t c = (x >>  8) & 0xFF;
    uint8_t d = (x >>  0) & 0xFF;
    return ((S[0][a] + S[1][b]) ^ S[2][c]) + S[3][d];
}
```

### 6.5 Multi-Level Application

The firmware uses multiple levels of Blowfish encryption. The encrypted parts may be wrapped in more than one layer:

1. **Level 1:** The key schedule is initialized using the firmware ID.
2. **Level 2:** The resulting decrypted data is used to further derive keys for a second decryption pass.
3. **Level 3:** In some firmware versions, a third pass may apply.

The exact number of levels and the key derivation for each level depends on the firmware version. The initial key always comes from the 4-byte firmware identifier at `008h`.

### 6.6 Data Layout of Encrypted Parts

The encrypted data for each part (1 and 2) is organized as:

```
[Encrypted blob]  ->  Blowfish decrypt  ->  [LZ77 compressed data]  ->  LZ77 decompress  ->  [ARM code]
```

The size of the encrypted blob is determined by the difference between the part's ROM address and the next part's ROM address (or the end of the firmware code region).

---

## 7. WiFi Calibration Data (02Ah - 1FFh)

The WiFi calibration data is stored immediately after the main header fields, within the header page.

### 7.1 Field Table

| Offset | Size    | Description                                      |
|--------|---------|--------------------------------------------------|
| 02Ah   | 2 bytes | CRC16 of calibration data (02Ch to end)          |
| 02Ch   | 2 bytes | Config data length (in bytes, from 02Eh onward)  |
| 02Eh   | 1 byte  | Unknown / version                                |
| 02Fh   | 1 byte  | Unknown / flags                                  |
| 036h   | 6 bytes | MAC address (big-endian: first byte = OUI MSB)   |
| 03Ch   | 2 bytes | Enabled channels bitmask (bits 1-13 for ch 1-13) |
| 03Eh   | 2 bytes | Unknown / flags                                  |
| 040h   | 1 byte  | RF chip type                                     |
| 041h   | 1 byte  | RF bits per entry                                |
| 042h   | 1 byte  | RF number of entries                             |
| 043h   | 1 byte  | Unknown                                          |
| 044h   | varies  | RF initialization data                           |
| 064h   | varies  | BB (baseband) register initialization data       |
| 0CEh   | varies  | Per-channel calibration data                     |

### 7.2 MAC Address

The 6-byte MAC address at offset `036h` is the hardware WiFi MAC address. Nintendo-manufactured units use the OUI prefix `00:09:BF` (or `00:1B:7A` for later units, `00:1F:32` for DS Lite).

### 7.3 Channel Bitmask

The 16-bit value at `03Ch` indicates which WiFi channels are enabled. Bit N corresponds to channel N (bit 0 is unused):

```
Bit  1: Channel 1  (2412 MHz)
Bit  2: Channel 2  (2417 MHz)
...
Bit 13: Channel 13 (2472 MHz)
```

For example, `0x3FFE` enables channels 1-13 (all channels, used in Japan/Europe). US units typically have `0x07FE` (channels 1-10) or `0x1FFE` (channels 1-12).

### 7.4 RF Chip Type

| Value | RF Chip     | Description                            |
|-------|-------------|----------------------------------------|
| 2     | Type 2      | Used in original DS (NTR) early models |
| 3     | Type 3      | Used in original DS (NTR) later models |
| 5     | Type 5      | Used in DS Lite (USG)                  |

### 7.5 Baseband Registers

The baseband initialization data consists of register index/value pairs used to initialize the WiFi baseband processor. The data format is a sequence of `(register, value)` pairs.

### 7.6 Per-Channel Calibration

Channel calibration data provides per-channel RF tuning values. Each entry contains:
- BB register values specific to that channel
- RF register values for frequency tuning
- TX power calibration

### 7.7 CRC Calculation

The CRC16 at offset `02Ah` covers the data from `02Ch` to the end of the calibration region. The CRC uses initial value `0x0000` with the standard CRC-CCITT polynomial (see Section 12).

---

## 8. WiFi Access Points (3FA00h - 3FDFFh)

The firmware stores up to 3 WiFi access point configurations. Each slot is 256 bytes (100h).

### 8.1 Slot Addresses

| Slot | Offset  |
|------|---------|
| 0    | 3FA00h  |
| 1    | 3FB00h  |
| 2    | 3FC00h  |

### 8.2 Access Point Entry Format (100h bytes)

| Offset | Size     | Description                                       |
|--------|----------|---------------------------------------------------|
| 000h   | 32 bytes | SSID (null-terminated ASCII, max 31 chars + null)  |
| 020h   | 32 bytes | SSID for WEP key generation (may differ from SSID) |
| 040h   | 16 bytes | WEP Key 0                                          |
| 050h   | 16 bytes | WEP Key 1                                          |
| 060h   | 16 bytes | WEP Key 2                                          |
| 070h   | 16 bytes | WEP Key 3                                          |
| 080h   | 4 bytes  | IP address (binary, e.g., C0A80164h = 192.168.1.100) |
| 084h   | 4 bytes  | Gateway address                                    |
| 088h   | 4 bytes  | Primary DNS server                                 |
| 08Ch   | 4 bytes  | Secondary DNS server                               |
| 090h   | 1 byte   | Subnet mask (prefix length, e.g., 24 = 255.255.255.0) |
| 091h   | 1 byte   | Unknown / padding                                  |
| 0E0h   | 1 byte   | WEP mode (0=None, 1=5-byte/40-bit, 2=13-byte/104-bit, 3=16-byte/128-bit) |
| 0E1h   | 1 byte   | Status / configured flag                           |
| 0E2h   | 1 byte   | Unknown                                            |
| 0E6h   | 1 byte   | Unknown                                            |
| 0E7h   | 1 byte   | Default WEP key index (0-3)                        |
| 0EAh   | 1 byte   | Unknown                                            |
| 0ECh   | 1 byte   | IP address mode (0=DHCP/Auto, 1=Static)            |
| 0EDh   | 3 bytes  | Padding                                            |
| 0F0h   | 4 bytes  | Subnet mask (full 4-byte form, alternative)        |
| 0F4h   | 10 bytes | Unknown / reserved                                 |
| 0FEh   | 2 bytes  | CRC16 of bytes 000h-0FDh                           |

### 8.3 IP Address Encoding

IP addresses are stored as 4 bytes in standard network order (big-endian). For example:

```
C0 A8 01 64 = 192.168.1.100
00 00 00 00 = not configured (use DHCP)
```

### 8.4 WEP Keys

WEP keys are stored as raw bytes in the 16-byte fields. The number of valid bytes depends on the WEP mode:
- Mode 1 (40-bit): 5 bytes used
- Mode 2 (104-bit): 13 bytes used
- Mode 3 (128-bit): 16 bytes used

Remaining bytes in the field are zero-padded.

---

## 9. User Settings (3FE00h - 3FFFFh)

### 9.1 Dual-Area Update Logic

The firmware maintains two copies of the user settings to protect against corruption from interrupted writes. Each copy is 256 bytes (100h):

| Area   | Offset  |
|--------|---------|
| Area 0 | 3FE00h  |
| Area 1 | 3FF00h  |

Each area contains an **update counter** at offset `070h`. The area with the higher update counter (treating the counter as wrapping: if the difference is large, the lower one may actually be newer) contains the current settings. When settings are saved, the older area is overwritten and its counter is set to `(current_counter + 1)`.

**Selection logic:**

```c
uint16_t counter0 = read_u16(area0 + 0x70);
uint16_t counter1 = read_u16(area1 + 0x70);

// Check CRC validity of both areas
bool valid0 = verify_crc16(area0, 0x70, read_u16(area0 + 0x72));
bool valid1 = verify_crc16(area1, 0x70, read_u16(area1 + 0x72));

if (valid0 && valid1) {
    // Both valid: pick the one with higher counter (modular comparison)
    // If counter1 == (counter0 + 1) mod 65536, area 1 is newer
    use_area = ((counter1 - counter0) & 0xFFFF) < 0x8000 ? 1 : 0;
} else if (valid0) {
    use_area = 0;
} else {
    use_area = 1;  // use area 1 even if invalid (fallback)
}
```

### 9.2 User Settings Field Table

All offsets are relative to the start of one settings area.

| Offset | Size      | Description                                                   |
|--------|-----------|---------------------------------------------------------------|
| 000h   | 2 bytes   | Version (typically 0005h)                                     |
| 002h   | 1 byte    | Favorite color (0-15)                                         |
| 003h   | 1 byte    | Birthday month (1-12)                                         |
| 004h   | 1 byte    | Birthday day (1-31)                                           |
| 005h   | 1 byte    | Unknown / padding                                             |
| 006h   | 20 bytes  | Nickname (UTF-16LE, up to 10 characters)                      |
| 01Ah   | 2 bytes   | Nickname length (in characters, 0-10)                         |
| 01Ch   | 52 bytes  | Message / personal greeting (UTF-16LE, up to 26 characters)   |
| 050h   | 2 bytes   | Message length (in characters, 0-26)                          |
| 052h   | 1 byte    | Alarm hour (0-23)                                             |
| 053h   | 1 byte    | Alarm minute (0-59)                                           |
| 056h   | 2 bytes   | Touchscreen calibration: ADC X1 (raw ADC value for point 1)   |
| 058h   | 2 bytes   | Touchscreen calibration: ADC Y1                               |
| 05Ah   | 1 byte    | Touchscreen calibration: Screen X1 (pixel coordinate)         |
| 05Bh   | 1 byte    | Touchscreen calibration: Screen Y1 (pixel coordinate)         |
| 05Ch   | 2 bytes   | Touchscreen calibration: ADC X2 (raw ADC value for point 2)   |
| 05Eh   | 2 bytes   | Touchscreen calibration: ADC Y2                               |
| 060h   | 1 byte    | Touchscreen calibration: Screen X2                             |
| 061h   | 1 byte    | Touchscreen calibration: Screen Y2                             |
| 062h   | 2 bytes   | Language and flags (see below)                                 |
| 064h   | 4 bytes   | RTC offset (signed, added to RTC value to get real time)       |
| 068h   | 4 bytes   | Unknown / reserved                                             |
| 06Ch   | 4 bytes   | Unknown / reserved                                             |
| 070h   | 2 bytes   | Update counter                                                 |
| 072h   | 2 bytes   | CRC16 of bytes 000h-06Fh                                       |

### 9.3 Favorite Color Values

| Value | Color        |
|-------|--------------|
| 0     | Gray         |
| 1     | Brown        |
| 2     | Red          |
| 3     | Pink         |
| 4     | Orange       |
| 5     | Yellow       |
| 6     | Lime Green   |
| 7     | Green        |
| 8     | Dark Green   |
| 9     | Sea Green    |
| 10    | Turquoise    |
| 11    | Blue         |
| 12    | Dark Blue    |
| 13    | Dark Purple  |
| 14    | Violet       |
| 15    | Magenta      |

### 9.4 Language and Flags (offset 062h)

The 16-bit value at offset `062h` encodes the language and various configuration flags:

```
Bits  0- 2: Language
Bit      3: GBA mode screen selection (0=upper, 1=lower)
Bit      4: Backlight level (DS Lite only, additional bits may exist)
Bit      5: Unknown
Bit      6: Autostart last-used title (0=off, 1=on, DS Lite+)
Bits  7-15: Unknown / reserved
```

**Language values:**

| Value | Language  |
|-------|-----------|
| 0     | Japanese  |
| 1     | English   |
| 2     | French    |
| 3     | German    |
| 4     | Italian   |
| 5     | Spanish   |
| 6     | Chinese   |
| 7     | Korean    |

### 9.5 Nickname and Message Encoding

Both the nickname and personal message are encoded in **UTF-16 Little-Endian**. Each character occupies 2 bytes.

- **Nickname:** Up to 10 characters (20 bytes) at offset `006h`, length at `01Ah`.
- **Message:** Up to 26 characters (52 bytes) at offset `01Ch`, length at `050h`.

If the string is shorter than the maximum, the remaining bytes in the field may contain garbage data; always use the length field to determine the actual string length.

### 9.6 Touchscreen Calibration

Two calibration points map raw ADC touchscreen coordinates to pixel coordinates:

```
screen_x = (adc_x - adc_x1) * (scr_x2 - scr_x1) / (adc_x2 - adc_x1) + scr_x1
screen_y = (adc_y - adc_y1) * (scr_y2 - scr_y1) / (adc_y2 - adc_y1) + scr_y1
```

Typical calibration values:
- Point 1: pixel (32, 32) corresponding to some ADC value
- Point 2: pixel (224, 160) corresponding to some ADC value

The bottom screen is 256x192 pixels. The touchscreen ADC typically returns 12-bit values (0-4095) but the actual range is narrower.

### 9.7 RTC Offset

The 32-bit signed value at offset `064h` is added to the raw RTC (Real-Time Clock) value to obtain the correct time. This allows the user to adjust the time without modifying the RTC hardware directly. The unit is seconds.

---

## 10. Boot Process

### 10.1 Power-On Sequence

1. **ARM7 and ARM9 BIOS execution begins.** Both processors start executing from their respective BIOS ROMs.

2. **ARM7 reads the firmware header** via SPI. The BIOS reads offsets `000h-029h` from the firmware flash.

3. **Part 2 (ARM7 boot code)** is read from the firmware:
   - ROM address calculated from `header[010h]` and shift3.
   - Data is decrypted using Blowfish (key derived from firmware ID at `008h`).
   - Decrypted data is decompressed using LZ77.
   - Decompressed code is placed at the calculated RAM address (`0x03810000 - factor * 2^(2+shift4)`).

4. **Part 1 (ARM9 boot code)** is read from the firmware:
   - ROM address calculated from `header[00Ch]` and shift1.
   - Same decrypt-then-decompress process as Part 2.
   - Decompressed code is placed at the calculated RAM address (`0x02800000 - factor * 2^(2+shift2)`).

5. **ARM7 and ARM9 jump to their respective boot code entry points.**

6. **Boot code loads remaining parts:**
   - Part 3 (ARM9 GUI code) is Huffman-decompressed and loaded.
   - Part 4 (ARM7 WiFi code) is Huffman-decompressed and loaded.
   - Part 5 (GUI data/graphics) is Huffman-decompressed and loaded.

7. **User settings are loaded** from the active settings area to main RAM at address `0x027FFC80` (in the shared WRAM region accessible by both processors). The firmware selects between Area 0 and Area 1 based on the update counter and CRC validity.

8. **If a valid DS cartridge is inserted and autostart is enabled**, the firmware may skip the menu and boot the cartridge directly. Otherwise, the firmware GUI is displayed.

### 10.2 Firmware Menu

The firmware menu (built from Parts 3, 4, and 5) provides:
- Game card boot
- PictoChat
- DS Download Play (wireless multiplayer boot)
- Settings (nickname, birthday, language, alarm, date/time, touchscreen calibration)
- GBA cartridge boot (original DS only)

---

## 11. SPI Interface

The firmware flash is accessed through the DS SPI (Serial Peripheral Interface) bus. The same bus is shared with the power management chip and touchscreen controller.

### 11.1 Registers

#### SPICNT - SPI Control (040001C0h, 16-bit, R/W)

| Bits   | Description                                          |
|--------|------------------------------------------------------|
| 0-1    | Baudrate (0=4MHz, 1=2MHz, 2=1MHz, 3=512KHz)         |
| 2-6    | Unused (0)                                           |
| 7      | Busy flag (read-only, 1=transfer in progress)        |
| 8-9    | Device select (0=Powerman, 1=Firmware, 2=Touchscreen)|
| 10     | Transfer size (0=8-bit, 1=16-bit)                    |
| 11     | Chipselect hold (0=deselect after transfer, 1=hold)  |
| 12-13  | Unused (0)                                           |
| 14     | IRQ enable (0=disable, 1=enable)                     |
| 15     | SPI bus enable (0=disable, 1=enable)                 |

#### SPIDATA - SPI Data (040001C2h, 16-bit, R/W)

| Bits   | Description                                          |
|--------|------------------------------------------------------|
| 0-7    | Data (read: received byte, write: byte to send)      |
| 8-15   | Unused (always 0)                                    |

### 11.2 SPI Communication Protocol

SPI is full-duplex: for every byte sent, one byte is received. To read from the firmware, a command byte is sent first, followed by dummy bytes (typically 00h) while receiving the response.

### 11.3 Firmware Flash Commands

| Command | Bytes | Description                                           |
|---------|-------|-------------------------------------------------------|
| 03h     | 1+3+N | Read data: command + 3-byte address + N data bytes    |
| 05h     | 1+1   | Read status register                                  |
| 04h     | 1     | Write disable                                         |
| 06h     | 1     | Write enable                                          |
| 0Ah     | 1+3+N | Page write: command + 3-byte address + N data bytes (N<=256) |
| DBh     | 1+3   | Page erase: command + 3-byte address (erases 256 bytes)|
| D8h     | 1+3   | Sector erase: command + 3-byte address (erases 64KB)  |
| B9h     | 1     | Deep power-down                                       |
| ABh     | 1     | Release from deep power-down                          |

### 11.4 Read Example

To read N bytes from firmware address ADDR:

```c
void firmware_read(uint32_t addr, uint8_t *buf, int len) {
    // Select firmware device, hold chipselect
    REG_SPICNT = 0x8900;  // Enable, device=1 (firmware), 4MHz, hold CS

    // Send read command
    spi_transfer(0x03);

    // Send 24-bit address (MSB first)
    spi_transfer((addr >> 16) & 0xFF);
    spi_transfer((addr >>  8) & 0xFF);

    // For last address byte, keep holding if we have data to read
    spi_transfer(addr & 0xFF);

    // Read data bytes
    for (int i = 0; i < len; i++) {
        if (i == len - 1)
            REG_SPICNT = 0x8100;  // Last byte: release CS after transfer
        buf[i] = spi_transfer(0x00);  // Send dummy, receive data
    }
}

uint8_t spi_transfer(uint8_t data) {
    REG_SPIDATA = data;
    while (REG_SPICNT & 0x80) {}  // Wait for busy flag to clear
    return REG_SPIDATA & 0xFF;
}
```

### 11.5 Write Example

Writing to firmware flash requires a write-enable command first, and can only write within a single 256-byte page. Writing can only clear bits (1->0); to set bits (0->1), the page must be erased first.

```c
void firmware_write_page(uint32_t addr, const uint8_t *data, int len) {
    // Write Enable
    REG_SPICNT = 0x8100;  // Enable, device=1, no hold
    spi_transfer(0x06);

    // Page Write command
    REG_SPICNT = 0x8900;  // Enable, device=1, hold CS
    spi_transfer(0x0A);
    spi_transfer((addr >> 16) & 0xFF);
    spi_transfer((addr >>  8) & 0xFF);
    spi_transfer(addr & 0xFF);

    for (int i = 0; i < len; i++) {
        if (i == len - 1)
            REG_SPICNT = 0x8100;  // Release CS on last byte
        spi_transfer(data[i]);
    }

    // Poll status register until write completes
    do {
        REG_SPICNT = 0x8900;
        spi_transfer(0x05);
        REG_SPICNT = 0x8100;
        uint8_t status = spi_transfer(0x00);
        if (!(status & 0x01)) break;  // WIP bit cleared
    } while (1);
}
```

---

## 12. CRC16

All CRC16 values in the firmware use the same algorithm: CRC-CCITT with polynomial `0x8005`, initial value `0x0000`, and standard bit ordering.

### 12.1 CRC16 Locations

| Location               | Offset  | Covers                                         |
|------------------------|---------|------------------------------------------------|
| Firmware header        | 004h    | Part 3 + Part 4 combined compressed data       |
| Firmware header        | 006h    | Part 1 + Part 2 combined compressed data       |
| Firmware header        | 026h    | Part 5 compressed data                         |
| WiFi calibration       | 02Ah    | Calibration data (02Ch to end of cal region)   |
| User settings (each)   | 072h    | Settings bytes 000h-06Fh                       |
| WiFi AP (each slot)    | 0FEh    | AP data bytes 000h-0FDh                        |

### 12.2 Algorithm

```c
uint16_t crc16(const uint8_t *data, uint32_t length) {
    uint16_t crc = 0x0000;
    static const uint16_t table[16] = {
        0x0000, 0xCC01, 0xD801, 0x1400,
        0xF001, 0x3C00, 0x2800, 0xE401,
        0xA001, 0x6C00, 0x7800, 0xB401,
        0x5000, 0x9C01, 0x8801, 0x4400
    };

    for (uint32_t i = 0; i < length; i++) {
        crc = (crc >> 4) ^ table[crc & 0x0F] ^ table[data[i] & 0x0F];
        crc = (crc >> 4) ^ table[crc & 0x0F] ^ table[(data[i] >> 4) & 0x0F];
    }
    return crc;
}
```

This is a nibble-at-a-time implementation using a 16-entry lookup table. The polynomial `0x8005` (reflected) produces the table values shown above. The initial value is `0x0000`.

### 12.3 Verification Example

To verify the user settings CRC:
```c
uint16_t computed = crc16(settings_area, 0x70);
uint16_t stored   = read_u16(settings_area + 0x72);
bool valid = (computed == stored);
```

---

## 13. Graphics Data Format (Part 5 - gui_data)

Part 5 contains all graphical assets used by the firmware GUI. After Huffman decompression, the data contains the following resources.

### 13.1 Tile Format

The DS uses tile-based 2D graphics. Tiles are always 8x8 pixels.

**4bpp (4 bits per pixel):**
- 32 bytes per tile
- Each byte contains 2 pixels: lower nibble = left pixel, upper nibble = right pixel
- Up to 16 colors per palette (index 0 = transparent for sprites)

```
Byte layout for one 8x8 tile (4bpp):
Row 0: [px0,px1] [px2,px3] [px4,px5] [px6,px7]  = 4 bytes
Row 1: [px0,px1] [px2,px3] [px4,px5] [px6,px7]  = 4 bytes
...
Row 7: [px0,px1] [px2,px3] [px4,px5] [px6,px7]  = 4 bytes
Total: 8 rows * 4 bytes = 32 bytes
```

**8bpp (8 bits per pixel):**
- 64 bytes per tile
- Each byte is one pixel index
- Up to 256 colors per palette (index 0 = transparent for sprites)

```
Byte layout for one 8x8 tile (8bpp):
Row 0: px0 px1 px2 px3 px4 px5 px6 px7  = 8 bytes
...
Row 7: px0 px1 px2 px3 px4 px5 px6 px7  = 8 bytes
Total: 8 rows * 8 bytes = 64 bytes
```

### 13.2 Palette Format (RGB555)

Colors are stored as 16-bit values in RGB555 format (little-endian):

```
Bit  0- 4: Red   (0-31)
Bit  5- 9: Green (0-31)
Bit 10-14: Blue  (0-31)
Bit    15: Unused (0 for BG, may be alpha for OBJ extended palettes)
```

To convert to 8-bit RGB:
```c
uint16_t color = read_u16_le(palette_data + index * 2);
uint8_t r = ((color >>  0) & 0x1F) * 255 / 31;
uint8_t g = ((color >>  5) & 0x1F) * 255 / 31;
uint8_t b = ((color >> 10) & 0x1F) * 255 / 31;
```

Palette index 0 is treated as transparent for sprites/OBJ layers. For background layers, index 0 is the backdrop color (usually rendered, not transparent).

### 13.3 Tilemap Format

Tilemaps define which tile appears at each position on screen. Each tilemap entry is 16 bits:

```
Bit  0- 9: Tile number (0-1023)
Bit    10: Horizontal flip (0=normal, 1=mirror)
Bit    11: Vertical flip (0=normal, 1=flip)
Bit 12-15: Palette number (for 4bpp tiles, selects one of 16 palettes)
```

A standard DS screen is 256x192 pixels = 32x24 tiles. A full tilemap for one screen is 32x32 entries = 2048 bytes (the bottom 8 rows are offscreen for a 192-pixel display but still present in memory).

### 13.4 Contents of Part 5

The decompressed Part 5 data contains, in order (exact offsets vary by firmware version):

- **Background tiles:** Tile graphics for the top and bottom screen backgrounds (menu backgrounds, settings screens).
- **Background tilemaps:** Tilemap data defining the arrangement of background tiles on each screen.
- **Sprite/OBJ tiles:** Tile graphics for icons, cursors, buttons, and animated elements.
- **Font data:** Character bitmaps for the firmware's built-in font. The font covers ASCII and a subset of Unicode characters. Each glyph is stored as a 1bpp or 2bpp bitmap at a fixed cell size.
- **Palette data:** Multiple 16-color palettes for 4bpp tiles, and 256-color palettes for 8bpp tiles.
- **String tables:** UI text strings in UTF-16LE for each supported language (Japanese, English, French, German, Italian, Spanish, Chinese). The firmware GUI uses these for menu labels, prompts, and error messages.

### 13.5 Font Format

The firmware font is a variable-width bitmap font. Each glyph entry contains:
- Width of the glyph in pixels
- Bitmap data (1bpp or 2bpp, row-major)

The font covers at minimum the Basic Latin range (U+0020 to U+007F) and, depending on region, Japanese kana/kanji or Chinese characters.

### 13.6 Sprite Attributes (OAM)

While Part 5 does not contain OAM (Object Attribute Memory) entries directly (those are generated at runtime by the GUI code), the sprite tiles it provides are designed to be used with standard DS OAM entries:

```
OAM Attribute 0 (16-bit):
  Bit  0- 7: Y coordinate
  Bit  8- 9: Object mode (0=normal, 1=semi-transparent, 2=window, 3=bitmap)
  Bit 10-11: GFX mode (0=normal, 1=blend, 2=window)
  Bit    12: Mosaic enable
  Bit    13: Color mode (0=4bpp/16 colors, 1=8bpp/256 colors)
  Bit 14-15: Shape (0=square, 1=horizontal, 2=vertical)

OAM Attribute 1 (16-bit):
  Bit  0- 8: X coordinate
  Bit 12-13: Size (combined with shape)
  Bit    12: Horizontal flip (if not using affine)
  Bit    13: Vertical flip (if not using affine)
  Bit 14-15: Size high bits

OAM Attribute 2 (16-bit):
  Bit  0- 9: Tile number (index into OBJ VRAM)
  Bit 10-11: Priority (0=highest, 3=lowest)
  Bit 12-15: Palette number (4bpp mode only)
```

---

## Appendix A: Common Firmware Versions

| ID Byte (008h+3) | Version | Notes                          |
|-------------------|---------|--------------------------------|
| 01h               | v1      | Early NTR units                |
| 02h               | v2      | NTR, common                    |
| 03h               | v3      | NTR, later production          |
| 05h               | v5      | DS Lite (USG), common          |
| 06h               | v6      | DS Lite (USG), later           |

## Appendix B: Memory Map of Loaded Firmware

After boot, firmware data resides at these RAM addresses:

| Address          | Content                                     |
|------------------|---------------------------------------------|
| 027FFC80h        | User settings (loaded by boot code)         |
| 027FFA80h        | WiFi calibration data (loaded by boot code) |
| 027FF000h-       | Various firmware status/flag areas          |
| Part1 RAM addr   | ARM9 boot code (from header calculation)    |
| Part2 RAM addr   | ARM7 boot code (from header calculation)    |

The exact load addresses for Parts 3, 4, and 5 are determined by the boot code at runtime and may vary.

## Appendix C: Byte Order

The Nintendo DS is a little-endian system. All multi-byte values in the firmware are stored in **little-endian** byte order unless explicitly noted otherwise (the SPI address bytes in flash commands are sent MSB-first as per the SPI flash protocol, and the WiFi MAC address is stored in network/big-endian order).

## Appendix D: Key Constants

```c
// RAM base addresses for boot code destination
#define ARM9_RAM_BASE  0x02800000
#define ARM7_RAM_BASE  0x03810000

// User settings load address
#define USER_SETTINGS_RAM  0x027FFC80

// WiFi calibration load address
#define WIFI_CAL_RAM       0x027FFA80

// Firmware flash size
#define FIRMWARE_SIZE      0x40000   // 256 KB

// User settings area offsets in flash
#define USER_SETTINGS_0    0x3FE00
#define USER_SETTINGS_1    0x3FF00
#define USER_SETTINGS_SIZE 0x100

// WiFi AP offsets in flash
#define WIFI_AP_0          0x3FA00
#define WIFI_AP_1          0x3FB00
#define WIFI_AP_2          0x3FC00
#define WIFI_AP_SIZE       0x100

// CRC16 initial value
#define CRC16_INIT         0x0000

// LZ77 compression type marker
#define LZ77_TYPE          0x10

// SPI registers
#define REG_SPICNT         (*(volatile uint16_t*)0x040001C0)
#define REG_SPIDATA        (*(volatile uint16_t*)0x040001C2)
```
