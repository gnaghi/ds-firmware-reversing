# DS-Lite TV-out patch (`ndstvout-patch.ips`) — analysis

Source: Lost-NDS-TV project (`fwpatch/ndstvout-patch.ips`, GPL-3.0), used with an
add-on PCB that brings the DS-Lite SoC's leftover video output to a TV.
This document describes **behaviour only**; no third-party code is copied into
`src/`.

## 1. What the IPS patches

| Item | Value |
|---|---|
| Required base | **FlashMe v8a "noauto" lite image** (`flashme_noauto.nds`, image at file offset `0x41234`, 0x3FE00 bytes, DS-Lite header 2006-02-05). Any other base gives an invalid LZ stream (checked: FlashMe v8 normal/stealth/stealth-noauto and the later `flashme/fwimage_lite.bin`). |
| Patched range | `0x2A2BF-0x3279E` (17 records) |
| Part hit | **Part 2, ARM7 boot code**, as relocated by FlashMe (not part 3: parts 3/4/5 are byte-identical after patching) |
| Location | original header saved by FlashMe at `0x3F680` → part 2 ROM `0x2A240`, RAM `0x037FA400`, **plain LZ10** (no Blowfish), 46 596 bytes decompressed |
| Why so many bytes | the whole LZ stream is recompressed from the patch point on; the decompressed change is **26 bytes** |

FlashMe prepends 0x400 bytes (its ARM7 hook code) to the Nintendo ARM7 boot, which
therefore starts at `0x037FA800` (same address as `arm7boot_rebased.bin`).

## 2. The three changes (decompressed boot2, v8a addresses)

All in `arm7_main` (Thumb; `0x037FAD78` in v8a/2006-02-05, `0x037FAD68` in
FWA41808/2006-03-08), in the hardware-init prologue right after the
`SVC_CpuSetFast` clear.

Original sequence (identical in fw6, v8a and FWA41808; only addresses move):

```
037FAD8A  ldr  r1,=0x0000FFFF      ; literal @037FAF6C
037FAD8C  ldr  r0,=0x04001080      ; literal @037FAF70  (DS-Lite ARM7 reg)
037FAD8E  strh r1,[r0]             ; [04001080] = FFFF
037FAD90  ldr  r0,=0x00001000
037FAD92  ldr  r2,=0x04000128      ; SIOCNT
037FAD94  strh r0,[r2]             ; SIOCNT = 1000h (32-bit normal mode)
037FAD96  movs r1,#0
037FAD98  ldr  r0,=0x04000120      ; SIODATA32 = 0, then [04000128] (32-bit) = 0
```

| # | Address | Before | After | Meaning |
|---|---|---|---|---|
| 1 | `037FAF6C` (literal pool) | `FF FF 00 00` | `00 40 00 00` | value loaded in r1 becomes `0x4000` |
| 2 | `037FAD8E` (4 bytes) | `01 80 78 48` (`strh r1,[r0]` + `ldr r0,=0x1000`) | `FF F7 A9 FC` (`bl 0x037FA6E4`) | call to helper instead of the `FFFF` write |
| 3 | `037FA6E4` (FlashMe padding, zero in base) | zeros | `01 22 02 82 01 84 70 47` | Thumb helper below |

Helper (Thumb, called with r0 = `0x04001080`, r1 = `0x4000`):

```
movs r2,#1
strh r2,[r0,#0x10]   ; [04001090] = 0001
strh r1,[r0,#0x20]   ; [040010A0] = 4000
bx   lr
```

The IPS also writes 12 bytes of ARM code at `037FA6EC-037FA6F7`
(`bx lr / strh r1,[r0,#0x20] / bx lr`). Nothing references them (checked for literals
and BLs): dead leftover, irrelevant.

Side effect of the original patch: the BL overwrites `ldr r0,=0x1000`, so
`SIOCNT` receives `0x1080` (low half of r0) instead of `0x1000`. Two instructions
later `SIOCNT` is cleared anyway. `tvout_port.py` restores `r0 = 0x1000` in the
helper by default (`--ips-compat` reproduces the original exactly).

## 3. Hardware behaviour

| Register (ARM7, DS-Lite) | Stock firmware | TV-out firmware |
|---|---|---|
| `0x04001080` | written `0xFFFF` | **not written** |
| `0x04001090` | not written | `0x0001` |
| `0x040010A0` | not written | `0x4000` |

- GBATEK only knows `4001080h`: *"DS-Lite Firmware writes FFFFh to this address
  (prior to accessing SIOCNT) … probably SIO or debugging related … reading returns
  0000h"*. `4001090h` and `40010A0h` are undocumented. Names used in nioufw:
  `REG_DSL_TVCTL0`, `REG_DSL_TVEN`, `REG_DSL_TVMODE` (`src/arm7/include/fw_hw.h`).
- The block exists only on the DS-Lite SoC (not on the original DS, not on the DSi,
  and unrelated to devkit capture hardware, per the upstream project).

### 3.1 Signal path (from the Lost-NDS-TV schematics, PCB V1I2, 2021-02-20)

```
DS-Lite SoC --(top-screen socket "P3", 45 pins)--> TVDATA0..9 + TVCLK
            --> MAX5184 (10-bit, 40 Msps current DAC, clocked by TVCLK)
            --> MAX4414 op-amp (gain, 75 ohm back-termination)
            --> yellow RCA = CVBS (composite)
    same socket: SPLO/SPRO/SG -> white/red RCA (speaker lines), LEDA2/LEDC2,
    P10/P11/P12 -> 3 push buttons to GND; DACEN switch (DAC on/off + LED)
```

- The SoC does **not** produce an analog signal. It emits a **digitally encoded
  NTSC composite** waveform: 10-bit samples at **16.76 MHz** (= 33.513982 MHz / 2,
  i.e. exactly 3 samples per LCD dot at 5.585664 MHz). Luma, sync, burst and the
  modulated chroma are all already in the sample stream. The board is just a DAC
  and a buffer.
- The samples come out on pins of the **top-screen connector**: the board plugs into
  the upper-screen socket in place of the top LCD flex. The top LCD is lost with
  this board revision. Upstream use case: consoles with a dead top screen, or a GBA
  Macro with TV-out.
- Timing is the native LCD timing: 355 dots × 263 lines, **15.7343 kHz /
  59.8261 Hz**. That is NTSC line timing, progressive ("240p") with 192 active
  lines.

### 3.1b Screen selection (top / bottom / both) — hardware, not firmware

- Upstream: *"You can output one screen at a time, and switch between the top or
  bottom with a single press of a switch on the circuit board."*
- Community mods reuse the same lines on a stock top-screen socket (GB Macro /
  "DSL Switch Mod", github.com/lukewakeford/ndsl-switch-mod; facelesstech blog
  2021-06-20). With the ndstvout firmware:
  - **P10 → GND**: screen swap on the *LCD* (the bottom LCD of a GB Macro shows
    the top or the bottom picture);
  - **P10 + P11 + P12**: adds **picture-in-picture** and changes the
    **opacity** (alpha blend) of the overlaid picture;
  - it works in every game, **including GBA mode**, so no game or firmware code is
    involved at run time;
  - with the TV-out active, the real top LCD turns yellow (its data lines carry the
    TV samples);
  - the "macro mod" puts a 330 Ω resistor across LEDA2/LEDC2 (dummy load on the
    top backlight line when no top LCD is fitted).
- Conclusion: the DS-Lite SoC contains a **hardware display compositor**
  (swap / PiP / blend) in front of both the LCD and the TV encoder. It is driven
  by the P10–P12 input pins and unlocked by the same boot-time register state as
  the TV-out (not writing `0xFFFF` to `TVCTL0`).
- The firmware patch contains **no** code for this. The complete diff is the
  26 bytes of §2, and parts 3/4/5 are byte-identical. Nothing reads a key or
  pin, and nothing touches POWCNT1 or any display register.
- So the selection is done in hardware. The board's buttons S1/S2/S3 pull the
  connector lines **P10/P11/P12** to GND. These are SoC port pins brought out on
  the top-screen socket. By analogy with the DS mainboard naming, P00..P07 are the
  keypad lines A/B/Select/Start/Right/Left/Up/Down. The TV-out block apparently
  samples these pins itself. The actions (swap / PiP / opacity) are known only from
  the community mods above; the firmware says nothing about them.
- Possibly relevant: EXTKEYIN (`0x04000136`) bits 2, 4, 5 are "unknown / set" in
  GBATEK. Worth reading them while pressing S1..S3 to see whether the P1x lines
  are visible to software.
- Hypothesis to test: `TVMODE` bit 14 (`0x4000`) may be what hands source
  selection to these pins. Other values could select top/bottom/both from software,
  which would allow a firmware menu with no buttons.
- For nioufw this means no extra code: `NIOUFW_TVOUT=1` enables the block the same
  way the patch does, and the board's buttons keep working.
- Still unknown: the exact mapping of P10/P11/P12 to actions (the first press
  presumably cycles modes; the blend levels are unknown), the PiP geometry, and
  whether the compositor can be driven by registers instead of pins.

### 3.2 What the registers do (inference)

- Stock firmware: `TVCTL0 = 0xFFFF` very early in `arm7_main`. The upstream project
  states that *"the retail firmware disables this feature early in the boot process"*,
  and that a custom firmware is needed to re-enable it. If `TVCTL0` were an ordinary
  control register, homebrew could simply rewrite it after boot. Requiring a
  firmware patch strongly suggests that **writing `0xFFFF` locks the block until the
  next reset** (write-once lock). Test on hardware: after a stock boot, write
  `TVEN=1` / `TVMODE=0x4000` from homebrew and check that nothing is output.
- Patched firmware: `TVCTL0` is never written, `TVEN = 1` (enable) and
  `TVMODE = 0x4000` (configuration, bit 14; the other bits are unknown).
  Candidate meanings for other bits: PAL/NTSC standard, output selection (Y only,
  C only, test pattern), pin multiplexing. Only hardware experiments can tell.
- It is a single write at boot, with no per-frame code. The patch touches neither
  the ARM9 nor any display register. Games' ARM7 binaries do not touch the block,
  so the output survives the game boot.

## 4. Porting to other firmware images

Tool: `tools/tvout_port/tvout_port.py`.

```
python tvout_port.py image <flashme_lite.bin> <out.bin> [--cave ADDR] [--ips-compat]
python tvout_port.py raw   <arm7boot.bin> <out.bin> --base 0x037FA800 --cave ADDR
```

- Finds the 6-instruction pattern by opcode shape and literal values (`0x04001080`,
  `0x04000128`, `0xFFFF`), not by fixed address. The pattern is present unchanged
  in fw6 (2006-02-05), v8a and FWA41808 (2006-03-08).
- `image` mode: reads the saved header at `0x3F680`, decompresses boot2 (LZ10),
  patches, recompresses (optimal-parse LZ10, displacement ≥ 2 like the original
  streams) and checks it fits before part 1. Validated:
  - v8a noauto + `--ips-compat` → decompressed boot2 identical to the IPS result
    except the 12 dead bytes;
  - FlashMe v8 normal / stealth / stealth-noauto: patched, fit (≈376 bytes spare).
- **Cave rule.** The helper needs 8-12 zero bytes. In FlashMe v8 the 0x400 prefix
  contains the embedded hook code followed by zero padding, and the default cave goes
  there (it reproduces the author's `0x037FA6E4`). The later FlashMe build
  (`flashme/fwimage_lite.bin`) keeps only a 0x28-byte installer in the prefix and
  branches to `0x037FA5A0` *inside* the zero area. That area is filled at run time,
  so the tool refuses the automatic cave there.
- Raw / non-FlashMe firmware: in-place rewriting would need 12 halfwords for 10
  available, so a cave is required. Stock firmware also stores part 2
  Blowfish-encrypted, and `fw_extract` only decrypts. Re-encryption would be needed
  (`fw_pack`, not written yet).

Addresses in FWA41808 (`arm7boot_rebased.bin` @`0x037FA800`): site `0x037FAD7A`,
literal `0xFFFF` @`0x037FAF64`, `0x04001080` @`0x037FAF68`, BL slot `0x037FAD7E`.

## 5. Clean-room firmware (nioufw) — implemented

- `src/arm7/include/fw_hw.h`: `REG_DSL_TVCTL0/TVEN/TVMODE` plus the values
  `DSL_TVCTL0_OFF` (0xFFFF), `DSL_TVEN_ON` (1), `DSL_TVMODE_DEFAULT` (0x4000).
- `src/arm7/boot/boot.c`: `boot_InitDsLiteVideoOut()` is called in `arm7_main`
  right after the `SVC_CpuSetFast` clear, at the position of the original write
  (Original: `arm7_main @ 0x037FAD68`, pool `DAT_037FAF64/68`). It replaces the old
  `*g_mainReg0 = g_mainReg0Val`.
  - `NIOUFW_TVOUT=0` (default): stock behaviour, `TVCTL0 = 0xFFFF`.
  - `NIOUFW_TVOUT=1`: `TVEN = 1`, `TVMODE = 0x4000`, `TVCTL0` untouched.
- `src/Makefile.arm7`: `make -f Makefile.arm7 TVOUT=1` (default `TVOUT=0`).
  Both variants were compiled and their disassembly checked (`strh 0xFFFF → 0x04001080`
  vs `strh 1 → 0x04001090`, `strh 0x4000 → 0x040010A0`).
- The clean-room version keeps `SIOCNT = 0x1000` (it does not copy the 0x1080 side
  effect of the IPS).
- `tools/ghidra_scripts/gen_hw_regmap.py` names the block, so `docs/analysis/hw_registers.md`
  and `src/dat_map_hw.txt` now list `DAT_037FAF68 → REG_DSL_TVCTL0`.

## 6. Is an RGB output possible?

**Not from this TV-out block.** It emits a single composite sample stream. Chroma
is already QAM-modulated onto the 3.58 MHz subcarrier and summed with luma before
it leaves the SoC. Getting RGB back would mean building a full NTSC decoder (comb
filter plus demodulator), which gives *worse* quality than feeding CVBS to the TV.
An undocumented `TVMODE` bit could conceivably select another output (e.g.
separate Y/C for S-Video on a 10-bit bus split into two). That is unknown and
worth an experiment, but a single 10-bit bus cannot carry three RGB channels at
this rate.

**Yes, from the LCD bus instead, which the TV-out block is not needed for.** Each
DS-Lite screen is driven by a digital parallel RGB bus (18-bit, 6 bits per
channel) with a dot clock and sync/control lines. The timing is already
TV-compatible: 5.585664 MHz dot clock, 15.734 kHz lines, 59.83 Hz frames, 263
lines. So:

- A triple video DAC (e.g. ADV7125, or R-2R ladders) clocked by the LCD dot clock,
  with composite sync rebuilt from the LCD's H/V control signals, gives **240p
  RGBs**. That works directly with a SCART RGB TV, a PVM/BVM, or an OSSC/RetroTINK
  (needs 6 bits per channel; picture 256×192 in a 263-line frame, i.e.
  letterboxed).
- It needs **no firmware change** and can be done per screen: top, bottom, or both
  with two DACs. It keeps the LCD working if the tap is passive (interposer or
  soldering on the flex). The TV-out mod has to replace the top LCD.
- Difficulties: the DS-Lite LCD control signals are panel-specific (TFT gate/source
  driver signals rather than standard HSYNC/VSYNC), so sync has to be derived from
  them. Buffering is needed so the LCD bus is not loaded (voltage levels to be measured). And the connector
  pinout must be measured (it is not in GBATEK). This is how commercial DS capture
  boards work (they tap the LCD buses, then use an FPGA for USB/HDMI).
- A cheaper intermediate path: the SoC's composite output gives *colour* already.
  RGB mainly buys sharpness (no dot crawl or chroma bleed) and both screens.
