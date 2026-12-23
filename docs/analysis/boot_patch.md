# ARM7 boot: wireless code patch applied to the started program (`boot_patch`)

| | |
|---|---|
| Part | Part 2, ARM7 boot |
| Phase-1 source (byte-exact) | `src/match/arm7boot/user/boot_patch.c` |
| Location | first autoload section of the ARM7 boot: run address 0x037F8000, image 0x03805398 (Ghidra), size 0x424 bytes shared with the libwm_sp WRAM functions that follow |
| Entry point | `boot_WramHandOver` (run 0x037F8148), called by `NitroSpMain` when the ARM9 asks for the hand-over, just before `boot_Arm7Finalize` |
| Documented elsewhere | not in GBATEK (checked 2026-10-02: neither "DS Wifi Nintendo DS Download Play" nor the other wifi pages mention it) |

## 1. Summary

Every DS program links its own copy of Nintendo's ARM7 wireless driver (Marionea WL) into its ARM7
binary. Driver versions up to 2.66 contain a race in `WaitLoop_ClrAid`: the association ID can be
cleared while the MAC is still answering a multiplay command or sending an ACK. Version 2.71 fixed it.

Before starting a program, the firmware checks which NitroSDK the program was built with. If that SDK
predates the fix, it looks for the faulty loop in the program's ARM7 code and replaces 5 instructions
with the fixed test. The replacement is applied either directly in the loaded binary, or at program
start through a small stub that the firmware installs as the new ARM7 entry point.

## 2. The bug

`WClearAids` (Marionea `WlNic.c`) clears the AID: it waits with `WaitLoop_ClrAid`, then writes 0 to
`MREG_KSID` and `MREG_AID`.

```c
/* Marionea 2.47 .. 2.66, WaitLoop.c */
void WaitLoop_ClrAid(void)
{
    while ((*(vu16 *)MREG_SIGNAL_STATE & SIGNAL_STATE_CCA) ||
           (*(vu16 *)MREG_MAC_STATE == 6) || (*(vu16 *)MREG_MAC_STATE == 5)) {}
}

/* Marionea 2.71 */
void WaitLoop_ClrAid(void)
{
    while ((*(vu16 *)MREG_SIGNAL_STATE & SIGNAL_STATE_CCA) ||
           (*(vu16 *)MREG_MAC_STATE == 6) ||
           (*(vu16 *)MREG_MAC_STATE == 5) ||
           (*(vu16 *)MREG_MAC_STATE == 7) ||
           (*(vu16 *)MREG_MAC_STATE == 8)) {}
}
```

From 2.78 on, the loop is rewritten again (interrupts disabled, TRRDY tested, the KSID clear moved
inside the loop).

Registers (Marionea names, GBATEK names in brackets):

| Address | Register | Use here |
|---|---|---|
| 0x0480819C | `MREG_SIGNAL_STATE` (`W_RF_PINS`) | bit 0 = CCA (carrier sense) |
| 0x04808214 | `MREG_MAC_STATE` (`W_RF_STATUS`) | MAC transmit/receive state |

`MREG_MAC_STATE` values (Marionea `MAC.h` / GBATEK):

| Value | Marionea | GBATEK |
|---|---|---|
| 5 | `MAC_STATE_WAIT` | multiplay: command sent, waiting for replies (or reply preparation on a slave) |
| 6 | `MAC_STATE_RX` | receiving |
| 7 | `MAC_STATE_PRERSP` | switching from RX/reply to TX/ACK |
| 8 | `MAC_STATE_RESP` | multiplay: sending a reply, or a command ACK |

The old loop exits during states 7 and 8, so the AID can be cleared while the MAC is responding.

## 3. Which programs are patched

`boot_IsPatchNeeded` reads the NitroSDK version of the program:

- The ARM9 binary of every NitroSDK program contains the build signature `0xDEC00621, 0x2106C0DE`.
  The word just before it is the SDK version, `major << 24 | minor << 16 | relstep`.
- The search covers the loaded ARM9 image from its entry point to its end: start = ROM header +0x24
  (ARM9 entry), length = size (+0x2C) - (entry - load address (+0x28)).

The patch is needed when:

| Version range | Meaning |
|---|---|
| version < 0x02027533 | before NitroSDK 2.2, relstep 30003 (2.2 plus3 patch) |
| 0x03000000 <= version < 0x03004F4C | NitroSDK 3.0 before relstep 20300 (3.0 RC3) |

These are presumably the first SDK releases shipped with the fixed driver. If the signature is not
found, nothing is done.

## 4. Finding the faulty code

`boot_FindCodePattern(pattern, count, offset)` searches `count` words in the program's ARM7 binary,
still at its load buffer 0x022C0000 (length = ROM header +0x3C), and returns the address of the first
match plus `offset`, or NULL. Two forms of the loop are recognised.

### Pattern A: stand-alone `WaitLoop_ClrAid` (`boot_patternA`, 14 words, patch point +24)

```
+00  e59f1028  ldr   r1, [pc, #0x28]     ; r1 = MREG_MAC_STATE
+04  e59f2028  ldr   r2, [pc, #0x28]     ; r2 = MREG_SIGNAL_STATE
+08  e1d200b0  ldrh  r0, [r2]
+0C  e2100001  ands  r0, r0, #1          ; CCA
+10  1afffffc  bne   +08
+14  e1d100b0  ldrh  r0, [r1]
+18  e3500006  cmp   r0, #6              ; <- patch point (+24)
+1C  0afffff9  beq   +08
+20  e1d100b0  ldrh  r0, [r1]
+24  e3500005  cmp   r0, #5
+28  0afffff6  beq   +08
+2C  e12fff1e  bx    lr
+30  04808214  .word MREG_MAC_STATE
+34  0480819c  .word MREG_SIGNAL_STATE
```

### Pattern B: loop inlined in `WClearAids` (`boot_patternB`, 14 words, patch point +4)

```
+00  e1d100b0  ldrh  r0, [r1]            ; MAC state
+04  e3500006  cmp   r0, #6              ; <- patch point (+4)
+08  0afffff9  beq   loop
+0C  e1d100b0  ldrh  r0, [r1]
+10  e3500005  cmp   r0, #5
+14  0afffff6  beq   loop
+18  e3a01000  mov   r1, #0
+1C  e59f0068  ldr   r0, [pc, #0x68]     ; MREG_KSID
+20  e1c010b0  strh  r1, [r0]
+24  e59f0064  ldr   r0, [pc, #0x64]     ; MREG_AID
+28  e1c010b0  strh  r1, [r0]
+2C  e59f004c  ldr   r0, [pc, #0x4c]
+30  e5900000  ldr   r0, [r0]
+34  e2800c03  add   r0, r0, #0x300
```

Pattern A is tried first, then pattern B.

## 5. The replacement (5 ARM instructions over the two compares)

| Pattern A (`boot_patchA`) | Pattern B (`boot_patchB`) |
|---|---|
| `e3500005  cmp r0, #5` | `e3500005  cmp r0, #5` |
| `312fff1e  bxcc lr` (state < 5: return) | `3a000002  bcc +2` (state < 5: go on with the KSID/AID clears) |
| `e1d100b0  ldrh r0, [r1]` | `e1d100b0  ldrh r0, [r1]` |
| `e3500008  cmp r0, #8` | `e3500008  cmp r0, #8` |
| `9afffff6  bls loop` (5..8: wait) | `9afffff6  bls loop` (5..8: wait) |

Result: the loop now waits while the state is 5, 6, 7 or 8, like the 2.71 driver. The first test reads
the register once and the second reads it again, as the original two compares did.

## 6. Applying the patch

`boot_WramHandOver` chooses between two methods.

### 6.1 In place (byte 0x027FF87A == 1)

The 5 words are copied over the match in the load buffer with `SVC_CpuSetFast(patch, hit, 5)` (BIOS
CpuFastSet, 5 words). This flag is set by the loader; its exact meaning is not identified yet.

### 6.2 Deferred to the program start (otherwise)

1. The match address is translated from the load buffer to the final ARM7 address:
   `final = hit - 0x022C0000 + base`, with `base` = ROM header +0x38 (ARM7 load address) for a
   download-play boot (0x027FFC40 == 2), `*(u32 *)0x027FF860` otherwise.
2. `boot_BuildPatchStub(final, patch)` fills main memory:

   | Address | Content |
   |---|---|
   | 0x027FF800 | the 5 replacement words |
   | 0x027FF814 | final address of the faulty code |
   | 0x027FF818 | original ARM7 entry (ROM header +0x34) |
   | 0x027FF81C | 10-word ARM stub copied from `boot_PatchEntryStub` |

3. The ROM header ARM7 entry (0x027FFE34) is replaced with 0x027FF81C.

At program start, the stub runs from 0x027FF81C:

```
027FF81C  e24f0024  sub   r0, pc, #0x24      ; r0 = 0x027FF800 (replacement words)
027FF820  e51f1014  ldr   r1, [pc, #-0x14]   ; r1 = [0x027FF814] (faulty code)
027FF824  e3a02005  mov   r2, #5
027FF828  ef0c0000  swi   0x0C0000           ; CpuFastSet(r0, r1, 5 words)
027FF82C  e51fc01c  ldr   r12, [pc, #-0x1c]  ; r12 = [0x027FF818] (original entry)
027FF830  e1a0e00c  mov   lr, r12
027FF834  e3a00000  mov   r0, #0
027FF838  e1a01000  mov   r1, r0
027FF83C  e1a02000  mov   r2, r0
027FF840  e12fff1c  bx    r12
```

The stub is the 40-byte ARM function `boot_PatchEntryStub` at run 0x037F8000; it is never executed in
place, only used as a template.

## 7. Functions

| Run address | Image (Ghidra) | Name | Mode | Role |
|---|---|---|---|---|
| 0x037F8000 | 0x03805398 | `boot_PatchEntryStub` | ARM, 40 B | stub template (section 6.2) |
| 0x037F8028 | 0x038053C0 | `boot_BuildPatchStub` | Thumb | writes the 5 words, final address, original entry and stub at 0x027FF800 |
| 0x037F806C | 0x03805404 | `boot_FindCodePattern` | Thumb | word-sequence search in the ARM9 (signature) or ARM7 (patterns) binary |
| 0x037F80FC | 0x03805494 | `boot_IsPatchNeeded` | Thumb | SDK version test (section 3) |
| 0x037F8148 | 0x038054E0 | `boot_WramHandOver` | Thumb | drives the whole patch |

Data (image address = run address + 0xD398; labelled in Ghidra):

| Run address | Image | Label | Size |
|---|---|---|---|
| 0x037F81E0 | 0x03805578 | `boot_sdkSignature` | 2 words |
| 0x037F81E8 | 0x03805580 | `boot_patchB` | 5 words |
| 0x037F81FC | 0x03805594 | `boot_patchA` | 5 words |
| 0x037F8210 | 0x038055A8 | `boot_patternB` | 14 words |
| 0x037F8248 | 0x038055E0 | `boot_patternA` | 14 words |

## 8. Pseudo-code

```c
void boot_WramHandOver(void)
{
    if (!boot_IsPatchNeeded())                       /* SDK version of the program */
        return;

    patch = boot_patchA;
    hit   = boot_FindCodePattern(boot_patternA, 14, 24);
    if (hit == NULL) {
        patch = boot_patchB;
        hit   = boot_FindCodePattern(boot_patternB, 14, 4);
    }
    if (hit == NULL)
        return;

    if (*(u8 *)0x027FF87A == 1) {                    /* patch the loaded binary */
        SVC_CpuCopyFast(patch, hit, 5 * 4);
    } else {                                         /* patch at program start */
        base = (*(u16 *)0x027FFC40 == 2) ? romHeader->arm7RamAddr : *(u32 *)0x027FF860;
        boot_BuildPatchStub(hit - 0x022C0000 + base, patch);
        romHeader->arm7Entry = 0x027FF81C;
    }
}
```

## 9. Notes for the clean-room reimplementation (phase 2)

- The observable behaviour to reproduce: same version thresholds, same two patterns and replacements,
  same memory layout at 0x027FF800, same redirection of the ARM7 entry. A program started by the new
  firmware must end up with the same ARM7 code as with the original one.
- Patterns and replacement words are data from the binary (machine code of the patched programs), not
  firmware code; describe them as data in the spec.
- Open points: meaning of the byte at 0x027FF87A and of the word at 0x027FF860 (both written by the
  loader part of the firmware, ARM9 side).

## 10. Observed in melonDS (2026-10-16, remote-controlled bench)

Both methods were seen with the stock firmware, for card boots:

| Game (NitroSDK) | Pattern | Method chosen by the stock firmware | Evidence |
|---|---|---|---|
| Super Mario 64 DS (Europe), 2.0 (0x020029A7) | B | in place (6.1) | ROM header ARM7 entry left at 0x02380000; 0x027FF800.. still holds the card IDs |
| Animal Crossing: Wild World (Europe), 3.0 (0x030028A0) | A | stub (6.2) | the 5 replacement words found at 0x027FF800 after the start |

So the byte 0x027FF87A differs between these two card boots; its meaning is still open. In both
cases the program's ARM7 code ends up the same as with nioufw, which always patches in place (the
redirected ARM7 binary is still in the staging buffer at that point): 25 frames after the start, the
fixed loop is at the final address (Animal Crossing: 0x0239E964, and a copy made by the game at
0x023EF148; Super Mario 64 DS: 0x02396AD8). The remaining differences of the stub method (ARM7 entry
of the header copy, 0x027FF800..0x027FF843) are not seen by the program code that was checked.
