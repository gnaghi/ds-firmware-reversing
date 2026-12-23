# The DS firmware on the ARM7: how it works, and how it works with the BIOS

Firmware analysed: DS Lite, header timestamp 2006-03-08 11:19, console type 0x20 (dump
`FWA41808`). Sources of this description:

- the byte-exact phase-1 reconstruction (`src/match/arm7boot`, `src/match/arm7gui`, 100 % of
  both ARM7 parts, 2026-10-02);
- the Ghidra programs `arm7boot_rebased.bin` @0x037FA800 and `arm7gui.bin` @0x02300200;
- the DS boot ROM (BIOS) source, version TS1 2004-03-04 (`IrisSubp/IrisSubpMon` for the ARM7 BIOS,
  `IrisMainp/IrisMon` for the ARM9 BIOS), used as a reference only.

Everything stated here comes from code that recompiles to the firmware bytes, or from the BIOS source.
Inferences are marked *(inferred)*. Names are those of the reconstruction: SDK names for SDK code,
`boot_*` / `gui_*` for firmware-specific code, BIOS names in `code` where the BIOS source gives them.

Contents:

1. Overview: one ARM7 program in two parts
2. Before the firmware: what the ARM7 BIOS does
3. Memory map
4. Part 2 start-up (`crt0`, `NitroSpMain` initialisation)
5. The service loop and the ARM9 protocol
6. Loading the other parts (NVRAM worker thread)
7. Card boot, hand-over to the game, GBA mode
8. Security
9. Wireless
10. The other components: power, sound, RTC, touch screen, buttons, flash
11. Libraries and versions
12. Open points

---

## 1. Overview: one ARM7 program in two parts

The ARM7 side of the firmware is **one program linked in one go**, stored as two firmware parts:

| Part | Content | Stored as | Runs at | Loaded by |
|---|---|---|---|---|
| Part 2 "ARM7 boot" | resident code: OS, PXI, SPI devices (power, touch, flash), RTC, sound driver, time-critical WiFi code, firmware boot logic, hand-over code | Blowfish + LZ77 | private WRAM, **0x037FA800** (+ autoload sections) | the ARM7 BIOS |
| Part 4 "ARM7 GUI" | WiFi: Marionea WL driver and WM layer, plus a small start-up | Huffman | main memory, **0x02300200** | Part 2 loads it, the ARM9 decompresses it |

Proof that it is one link: the 38 linker veneers of Part 2 (76 Ghidra thunks, Thumb `bx pc` + ARM
`ldr`) all land exactly on function starts of Part 4 at 0x02300200 (WiFi functions such as
`WSetPowerState`, `TxqPri`, `RxMpFrame`, `MakeBeaconFrame`), and the 322 veneer halves of Part 4
target Part 2 functions (`OS_*`, `MI_*`, `SPI_*`, the WL interrupt handlers...). Part 4 also holds 170
Thumb function pointers into itself (with base 0x02300200) and 75 into Part 2.

The split follows speed and size: interrupt handlers, task scheduling and buffer management of the WiFi
driver, and all the system code, stay in the fast private WRAM; the large WiFi protocol code goes to
main memory and is loaded only when the menu needs wireless.

Ghidra note: the `arm7gui.bin` program was moved from 0x037F8000 to its run address 0x02300200 on
2026-10-02; older notes may quote ARM7 GUI addresses 0x014F7E00 higher.

## 2. Before the firmware: what the ARM7 BIOS does

Source: ARM7 BIOS `IrisSubpMon.c`, `IrisSubpMonSpi.c`, `IrisMonSharedArea.h`, `crt0Arm.s`.

1. **Main memory and work areas.** The BIOS clears main memory, computes the CRC of the BIOS ROM
   (`SharedWork.sysromCrc16`), and tells the ARM9 BIOS it is ready (handshake on `MAINPINTF`).
2. **Card header** (`LoadCardHeader`), then **firmware header** (`LoadFlashHeader`): the first 0x20
   bytes of the SPI flash go to `SharedWork.flashHeader` (0x027FF830). The BIOS calls this structure
   `FlashHeader`; see `docs/legacy/firmware_format.md` §3.6b for the official field names.
3. **Card secure area** (`LoadSecure4Card`): the first 16 KB of the card ARM9 binary (secure area,
   card ROM 0x4000-0x7FFF) are read in SECURE mode, through the card Blowfish table, while the firmware
   is being loaded (the two transfers overlap, see step 4). Its CRC goes to `SharedWork.cardSecureCrc16`.
   The encrypted object is then decrypted (`DecryptObjectFile`), and the card is put in GAME mode.
4. **Firmware parts 1 and 2** (`LoadFlashDemo`; the firmware is called "flash demo" or "IPL2" in the
   BIOS):
   - the flash Blowfish table is built from the header key `blowfishKey` (0x008, "MAC" + version) and
     the BIOS key table (`BlowfishInitTable.s`);
   - Part 1 (ARM9 boot) is read from `arm9RomOffset * (4 << arm9RomAlign)`, decrypted 8 bytes at a
     time inside the byte reader of `UnCompLZ77Short` (LZ77, 16-bit writes) and decompressed to
     `0x02800000 - arm9RamInvOffset * (4 << arm9RamAlign)` = **0x02320000**;
   - Part 2 (ARM7 boot) is read the same way and decompressed to
     `0x03810000 - arm7RamInvOffset * (4 << arm7RamAlign)` = **0x037FA800** (to main memory instead
     when `arm7PlaceMmem` is set; it is clear here);
   - a CRC16 is computed with `GetInvCRC16` (initial value 0xFFFF) over decompressed Part 1 and
     continued with `GetCRC16` over decompressed Part 2, then compared with `crc16` (0x006). A
     mismatch sets `SharedWork.flashCrcError`, and the BIOS then **clears the card secure area it
     had loaded in main memory**.
5. **Clean-up.** The BIOS writes `REG_BIOS_PROTECT` (the end of its secure code becomes unreadable),
   clears its secure work area (`SecureWork`, 0x037F8000, which held the Blowfish tables and keys),
   stops its timers, clears IME/IE/IF, completes a last `MAINPINTF` handshake with the ARM9 BIOS and
   returns to its `crt0`, which starts the firmware ARM7 entry (0x037FA800, recorded in
   `SharedWork.flashArm7RamAddr`) *(the final jump is in the BIOS crt0, not read in detail)*; the ARM9
   BIOS starts Part 1 at 0x02320000.

What the BIOS leaves to the firmware:

- `SharedWork` at **0x027FF800** (`HW_RED_RESERVED`): card IDs, card header and secure-area CRCs,
  `cardSequenceNo` (+0x10), debugger flag, RTC error, load addresses of parts 1 and 2 (+0x20/+0x24),
  header and CRC error flags (+0x28..+0x2E), the flash header copy (+0x30..+0x4F), BIOS CRC (+0x50).
  The firmware adds its own words after it (§5).
- The card ROM header at `HW_ROM_HEADER_BUF` (0x027FFE00), the card secure area in main memory, the
  card in GAME mode, ready for the remaining reads.
- Three BIOS procedures reachable through **SWI 0x1D** (`GetFuncp4IPL2`): they are returned XOR-masked
  (r0 = `CalledFormIPL2` ^ `CardIntr`, r1 = `CardIntr` ^ "I2\0\0", r3 = `SetPause2Agb` ^
  `CalledFormIPL2`) so that their addresses do not appear in plain text:
  - `CardIntr`: the BIOS card interrupt handler;
  - `CalledFormIPL2` ("called from IPL2"): the state machine that loads the rest of the card
    (ARM9 body, ARM7 body, debugger monitor) in GAME mode, and finally sets the check flag;
  - `SetPause2Agb`: switches the console to GBA mode.

## 3. Memory map

| Range | Content |
|---|---|
| 0x022C0000..0x022FFFFF | 256 KB staging buffer: compressed Part 5, then compressed Parts 3+4 (read from flash by the ARM7, decompressed by the ARM9); also the load buffer of the card ARM7 binary before relocation |
| 0x02300000 | end of the ARM9 RAM range cleared around the card image (`FW_ARM9_RAM_END`) |
| **0x02300200..0x0230DB4B** | **Part 4 code and data** (ARM7 GUI, WiFi) |
| 0x0230DB4C..0x0230FF6F | Part 4 .bss (0x2424 bytes): WL CAM table (0x1C0), WL stack (0x600), WL work memory, WM static request words (0x0230FF3C..), cleared by `gui_Startup` |
| **0x02320000..0x02358B1F** | Part 1 (ARM9 boot): image 0x02320000..0x02330B43, then its .bss (which also covers the autoload source area from 0x023307E0) |
| **0x02358B20..** | Part 3 (ARM9 GUI) at its run address; Parts 1 and 3 are one ARM9 link (the 0x02000000 base used by older notes and by the Ghidra program before 2026-10-02 is wrong) |
| 0x023FE800..0x023FEFFF | cleared by `NitroSpMain`; 0x023FE840: segment table written by the ARM9 for a download-play boot (`FWLoadInfo`) |
| 0x027FF800..0x027FF8FF | shared area: BIOS `SharedWork` (+0x00..+0x52) and firmware words (+0x60..+0x90, §5) |
| 0x027FFC80 | user settings (copied from flash by the firmware) |
| 0x027FFE00 | card ROM header (`HW_ROM_HEADER_BUF`) |
| 0x037F8000..0x037F8423 | autoload 1: the wireless patch for old games (`boot_patch.c`) and the WRAM-resident WM functions (`WMSP_GetBuffer4Callback2Wm9`, `WMSP_Wait4Wm9`, `WMSP_ReturnResult2Wm9`); the same addresses held the BIOS `SecureWork` before |
| **0x037FA800..0x03805A2F** | **Part 2 image** (code, data, autoload images) |
| ..0x03807A93 | Part 2 .bss (`arm7_data_end` = 0x03807A94) |
| 0x03807A94..0x0380F5FF | heap arena `OS_ARENA_WRAM_SUBPRIV` (used by the WiFi heap, §9) |
| 0x0380F600..0x0380F6F7 | autoload 2 (Thumb): hand-over helpers (`boot_SetHandOverCallback`...) |
| 0x0380F6F8..0x0380F8D3 | autoload 3 (ARM): final boot sequence to the game (`boot_StartProgram`...) |
| ..0x0380FFFF | stacks; 0x0380FFF4: WL work pointer (`wlMan`) |

Autoload sections are copied by the Part 2 `crt0` from the image (table at image 0x03805A8C). The two
hand-over sections sit above the area cleared before the hand-over, so they survive it.

## 4. Part 2 start-up

`crt0` (entry 0x037FA800, ARM) sets the stacks, copies the autoload sections, clears .bss and calls
`NitroSpMain` (0x037FAD68). `NitroSpMain` initialises, in this order (`src/match/arm7boot/user/boot_main.c`):

1. clears 0x800 bytes at 0x023FE800;
2. writes 0xFFFF to 0x04001080 (DS Lite video-out control, see `docs/analysis/tvout_patch_analysis.md`);
3. resets the serial port (`SIOCNT` = 32-bit normal mode, `SIODATA32` = 0);
4. power: `PMi_SetControl(1)` (sound amplifier), sound circuit on (`SND_POWCNT`), sound bias
   (`SVC_SetSoundBias(0x10)`);
5. RTC: `rtc_init_status_regs` selects the alarm interrupt mode, writes a zero setting to both RTC
   alarms, then disables every RTC interrupt;
6. `OS_Init`;
7. registers the hand-over callback (`boot_SetHandOverCallback`, PXI tag USER_0, see §7);
8. **WiFi calibration** (`wifi_load_calibration`, `boot_wlcal.c`): verifies the CRC16 of the wireless
   calibration block of the flash (CRC at 0x2A, size at 0x2C), then, with the WiFi power domain on only
   for the sequence, programs the RF chip (`RF_CMD`/`RF_DAT`, init values at 0x40..0x43) and the
   baseband (`BBP_WDAT`, table from 0x64, `InitBaseBand`); these accessors are an older driver
   generation than the WL driver (count-down wait loops);
9. heap arena `OS_ARENA_WRAM_SUBPRIV` = [`arm7_data_end`, 0x0380F600[;
10. X/Y buttons (`PAD_InitXYButton`), SPI devices (`SPI_Init(2)`: power manager, touch screen, flash),
    sound (`SND_Init(3)`), RTC (`RTC_Init(8)`);
11. a lock ID for the flash, the PXI system callback (tag 2, §5), the **NVRAM worker thread**
    (priority 14, 1 KB stack, §6);
12. `boot_GetBiosProcs`: SWI 0x1D and unmasking of the three BIOS procedures (§2);
13. interrupts: card interrupt → BIOS `CardIntr`; VBlank → `Pm_UpdateLedBlink` (LED blink pattern of
    the power manager); VBlank enabled, `GX_VBlankIntr`, IRQs on;
14. reads the firmware header (0x2C bytes, through the NVRAM thread) and publishes the user settings
    offset; starts loading Part 5 (§6);
15. enters the service loop in state 3.

## 5. The service loop and the ARM9 protocol

`NitroSpMain` then runs a loop paced by VBlank (`OS_WaitIrq`). Its state is the word **0x027FF884**;
the ARM9 publishes its own state at **0x027FF880**. The ARM9 requests a state through the PXI FIFO,
tag 2, data = request code (`boot_PxiSystemCallback`); the loop takes the request when it is idle
(states 2 and 7).

| State | Name | Action |
|---|---|---|
| 2 | IDLE | take the requested state, if any |
| 3 | WAIT_GO | wait for the ARM9 "go" bit (0x20000000) in the status word; if the ARM9 asks for a card load (bit 0x2, not 0x4): clear the unused main memory around the card ARM9 image (`boot_ClearUnusedRam`), release the card bus, go to 4; else go to 2 |
| 4 | LOAD_CARD | call BIOS `CalledFormIPL2` every frame until it returns -2 (card ARM9/ARM7 bodies loaded, check flag set); then take the card bus back, raise status 0x200, go to 2 |
| 5 | LOAD_PARTS | load Parts 3 and 4 into the staging buffer (§6), go to 7 |
| 6 | HANDOVER | when the ARM9 is in state 7: hand over to the game (§7) |
| 7 | LOADED | parts loaded, idle |
| 8 | SKIP_CARD | write 6 to `SharedWork.cardSequenceNo` and call `CalledFormIPL2` once (only the check flag is set, no card load), start the WiFi part (`gui_Startup`, §9), go to 2 |
| 9 | AGB_MODE | when the ARM9 is in state 9: enter GBA mode (§7) |

| PXI request (tag 2) | State |
|---|---|
| 3 | 6 HANDOVER |
| 4 | 9 AGB_MODE |
| 6 | 5 LOAD_PARTS |
| 7 | 8 SKIP_CARD |

Shared words written by the ARM7 (all in the 0x027FF800 area):

| Address | Content |
|---|---|
| 0x027FF810 | BIOS `cardSequenceNo` (written in state 8) |
| 0x027FF868 | flash offset of the user settings (header 0x20 × 8) |
| 0x027FF86C | 0x02300200: where the ARM9 must put the decompressed Part 4 |
| 0x027FF870 | address of compressed Part 4 in the staging buffer |
| 0x027FF874 | CRC16 of Part 5 (header 0x26), checked on the ARM9 side *(inferred)* |
| 0x027FF876 | CRC16 of Parts 3+4 (header 0x04), checked on the ARM9 side *(inferred)* |
| 0x027FF87C | end of compressed Parts 3+4 |
| 0x027FF880 / 0x027FF884 | ARM9 state / ARM7 state |
| 0x027FF888 | lock word (lock ID 0xAE) protecting the status word |
| 0x027FF890 | status bits: 0x1000 Parts 3+4 loaded, 0x2000 Part 5 loaded, 0x200 card loaded, 0x40000000 WiFi part started; from the ARM9: 0x20000000 go, 0x2 load the card, 0x4 do not |

## 6. Loading the other parts

All flash reads go through one **worker thread** (`Nvram_CommandThread`): the caller fills a command
block (mode, offset, destination, size, maximum length) and wakes the thread (`OS_WakeupThreadDirect`);
the thread takes the SPI lock, reads with `NVRAM_ReadDataBytes`, releases the lock and sleeps. In
"part" mode it first reads the 3-byte length field at the start of the stored part and **stops in an
endless loop if the part is longer than the allowed buffer**.

| Function (reconstruction name) | Reads | To | Length limit |
|---|---|---|---|
| `boot_ReadFirmwareHeader` | header, 0x2C bytes at flash 0 | `fwHeader` (0x038053C4) | 0x2C |
| `boot_LoadGuiPart` | **Part 5** (GUI data), flash offset header 0x16 × 8 | 0x022C0000 | 256 KB |
| `boot_LoadArm9Parts` | **Part 3** (header 0x00 × 8) then **Part 4** (header 0x02 × 8) right after it | 0x022C0000.. | 256 KB, then up to 0x02300000 |

(The two last names predate the identification of the parts; "GuiData" and "GuiCode" would be more
accurate.) The parts stay compressed (Huffman); the ARM9 boot decompresses them: Part 3 to the ARM9 GUI
area, Part 4 to 0x02300200 (address published at 0x027FF86C), Part 5 to its data areas.

## 7. Card boot, hand-over to the game, GBA mode

**Card loading** (states 3-4): the BIOS has already loaded the card secure area; the firmware lets the
BIOS state machine `CalledFormIPL2` load the ARM9 body (GAME mode, after the secure area), the ARM7 body
(WRAM or main memory, sizes clamped to the BIOS load limits) and, on a debugger, the monitor. The
firmware only gives it the card bus (lock 0xAC) and calls it once per frame. Before that,
`boot_ClearUnusedRam` clears main memory from `arm9_clear_lo` (0x02010000) to the card ARM9 load
address, and from the end of the card ARM9 image to 0x02300000.

**Hand-over** (state 6, requested by PXI tag 2 code 3, or by the ARM9 through PXI tag USER_0 data 1
handled by the autoload code):

1. IRQs off, IRQ mask cleared;
2. `boot_WramHandOver` (autoload 1): the **wireless patch for old games** (`docs/analysis/boot_patch.md`): if the
   card program was built with a NitroSDK older than 2.2 plus3 / 3.0 RC3 (version word before the
   build signature `0xDEC00621 0x2106C0DE` in its ARM9 binary), the faulty `WaitLoop_ClrAid` loop of its
   own WiFi driver is located in its ARM7 binary and fixed (5 instructions), either in place or through
   a start-up stub;
3. `boot_Arm7Finalize`: clears the Part 2 data area of the WRAM, stops the 4 DMA channels, clears the
   DMA, timer, sound and sound-capture registers, `DISPSTAT`, `SPICNT`, flushes the PXI send FIFO,
   masks all IRQs;
4. `MAINPINTF` = 0x2100 (IRQ to the ARM9, value 1), and `NitroSpMain` returns to `crt0`, which runs
   the autoload-3 code (`boot_StartProgram`): three-step `MAINPINTF` handshake with the ARM9 (2, 1, 0),
   clear of the firmware memory (main memory used by the firmware, shared WRAM, 256 KB at 0x022C0000),
   for a card boot copy of the ARM7 program from its load buffer to its ROM-header address, for a
   download-play boot copy of the segments described by the ARM9 (`FWLoadInfo` at 0x023FE840, two
   phases), stack reset, and jump to the ARM7 entry of the ROM header with r0-r10 cleared.

**GBA mode** (state 9, PXI code 4): when the ARM9 also reaches state 9, the ARM7 copies
`boot_EnterAgbMode` to the shared WRAM, resets the sound bias, waits, and runs it there: it publishes
state 10, waits for VCOUNT line 200 and calls the BIOS `SetPause2Agb`, which puts the console in GBA
mode (the code runs from shared WRAM because the private WRAM and main memory are not usable across
the switch *(inferred)*).

## 8. Security

On the BIOS side:

- Parts 1 and 2 are **Blowfish-encrypted** with a key derived from the header and the BIOS key table,
  and LZ77-compressed; the key table and the working tables live only in the BIOS secure work area,
  cleared before the firmware runs.
- A **CRC16 of the decompressed boot parts** is checked; on mismatch the BIOS wipes the card secure
  area from main memory, so a modified firmware does not get the decrypted secure area. (FlashMe-type
  firmwares therefore cannot rely on it.)
- The card is authenticated by the BIOS (SECURE mode with the card Blowfish table, scramble keys,
  `cardSecureCrc16`), then left in GAME mode; the end of the BIOS secure code is protected with
  `REG_BIOS_PROTECT`.
- The BIOS procedures given to the firmware are returned **XOR-masked** (SWI 0x1D), and only the
  loading state machine is exposed, not the card commands.

On the firmware side (ARM7):

- parts read from flash are length-checked (the reader hangs on an oversized part), and the CRCs of
  Parts 3+4 and 5 are handed to the ARM9; the WiFi calibration block is CRC-checked before use;
- main memory around the card image, the firmware buffers, the WRAM data area and the hardware
  registers (DMA, timers, sound, SPI, PXI) are **cleared before the game starts**; the hand-over code
  itself runs from areas that are cleared last;
- card bus and boot status are protected by hardware locks (IDs 0xAC and 0xAE);
- old games get their WiFi driver patched (`boot_patch.c`), a robustness fix rather than security;
- the download-play signature check is on the ARM9 side *(not covered here)*.

## 9. Wireless

**Driver stack** (Nintendo/Mitsumi), split between the two parts:

| Layer | Version found | Where |
|---|---|---|
| WL (Marionea driver: MAC, baseband, RF, 802.11 frames, multiplay) | older than every available source, close to Marionea 2.47 (`include/wl/nioufw_wl.h` lists the differences) | interrupts (`WlIntr*`), task manager, buffer manager, start/stop, Rx/Tx init: Part 2 (WRAM); everything else: Part 4 |
| WM (wireless manager, ARM7 side of the WM API) | ipl_branch build of about September 2004, near NITRO SDK 2.0RC3 (`include/wmsp_private.h`) | Part 4, except 3 PXI helpers in autoload 1 |

**Start** (`gui_Startup`, Part 4 entry 0x023002EC, called by Part 2 in state 8 *(and when the menu
starts the wireless part)*): clears the Part 4 .bss, creates the heap on `OS_ARENA_WRAM_SUBPRIV`
(`InitializeAllocateSystem`), fills `WlInit` (work memory, a 0x600-byte stack at priority 10, DMA
transfers of at most 0x40, the OS heap, a CAM table of 0x1C0 bytes) and `WmInit` (DMA channel 3,
indicate thread priority 9, request thread priority 11), calls `WM_sp_init`, and raises status
0x40000000.

**WL driver** (Marionea): `WlCmdIf` receives commands as messages; `MLME` handles scan, join,
authentication, (re)association, de-authentication, beacon send/receive; `MA` handles data,
multiplay (MP) parent/child frames and key data; `CAM` keeps the station table (state CLASS1..3, AID,
power-save mode, lifetimes); `TxCtrl`/`RxCtrl` drive the TX queues and parse received frames;
`WlIntr` handles the MAC interrupts (TBTT, pre-TBTT, MP end, RX end, TX end...). Simple diagnostics
are built in (`SDK_SIMPLE_DIAG_WL`: MAC registers, MAC memory, DMA, baseband).

**WM layer** (ARM7 side): receives the ARM9 WM API calls through PXI, runs them in a request thread
(`WMSP_RequestThread`, 40-entry table at 0x0230D510), sends the results and indications back to the
ARM9 through shared buffers (`WMArm7Buf`, `WMStatus` in main memory) and an indicate thread; parent
and child multiplay with V-Alarm timing (V-count lines 200/210/211/240/260), port send queues, key
sharing, GameInfo in beacons (used by DS Download Play and PictoChat), scan, connection, RSSI and
link level, wireless counters, measure channel, MP frequency.

**Calibration and identity** come from the flash header area (MAC address, RF/BBP init values, enabled
channels), read by the boot calibration (§4) and by the WL driver (`FLASH_*`, which always reads the
copy in RAM in this version).

## 10. The other components

| Component | Library (ARM7) | Role in the firmware |
|---|---|---|
| Power manager (PMIC, SPI) | `libpm_sp` | LED patterns (blink driven from VBlank), backlights, sound amplifier, sleep, power off; commands from the ARM9 through PXI |
| Touch screen (SPI) | `libtp_sp` | sampling on V-Alarm, position/touch detection, results to the ARM9 |
| Firmware flash (SPI) | `libnvram_sp` | reads, page write/erase (user settings saved from the menu), status, power-down |
| SPI bus | `libspi_sp` | device arbitration (lock), common thread, PXI dispatch |
| RTC (GPIO, serial) | `librtc_sp` | date/time, alarm interrupt (alarm clock of the menu); the boot clears both alarms |
| Sound | `libsnd_sp` (between NITRO SDK 2.0RC3 and 2.2) | sequence player, channels, capture, alarms: the menu sounds and music, driven by the ARM9 NNS sound |
| X/Y buttons | `libpad_sp` | X and Y are read by the ARM7 and passed to the ARM9 |
| Cartridge (GBA slot) | `libctrdg_sp` | pull-out detection |
| OS, PXI, MI | `libos_sp`, `libpxi_sp`, `libmi_sp` | threads (old pre-3.0 thread system), alarms, V-alarms, interrupts, locks, FIFO, DMA |

## 11. Libraries and versions

Compiler: CodeWarrior for DS, mwccarm 1.2/base (`-O4 -opt space`, Thumb), except the sound library
(mwccarm 2.0 build 56). NitroSDK sources 3.x compiled with a private `version.h` (2.0 RC2) and old
forms back-ported, NITRO SDK 2.0 tick macros, Marionea WL close to 2.47, WM of September 2004. Every
function of both parts is reproduced byte for byte (`docs/method/partial_matches.md`); a few functions need
inline assembler because the original compiler kept caller-saved registers live across calls to known
leaf functions.

## 12. Open points

- The exact ARM9 side of the protocol (who checks which CRC, when Part 4 is started in normal menu use)
  will be confirmed with the ARM9 boot reconstruction.
- The WM request table content (0x0230D510, in the dump) is still to be read against the handlers;
  the WM API IDs above 33 differ from the 2.0RC3 enum.
- Link phase: in the firmware the functions of a unit appear in reverse source order, and the WL/WM
  units feed both load segments; a single link with WRAM and main-memory sections is needed to rebuild
  the two parts identically.
