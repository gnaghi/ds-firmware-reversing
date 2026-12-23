# Prompt: continue nioufw on the ARM9 side (rebase first)

Copy the block below as the first message of a new session. It is self-contained; the rest of this
file is the reference it points to.

```text
Projet nioufw (firmware DS Lite, D:\projets\programmation\DS\firmware\nioufw). Phase 1 = reconstruction
"matching" octet par octet (CodeWarrior mwccarm, NitroSDK), Ghidra (MCP, projet reversingFW) est la
référence, tools/match/check.py est le juge. Les deux parts ARM7 sont à 100 % (docs/legacy/arm7_firmware.md).
On passe à l'ARM9. Lis d'abord : CLAUDE.md, docs/method/session_handoff.md, docs/prompts/arm9_continuation_prompt.md
(ce fichier : procédure de rebase + plan ARM9), docs/method/partial_matches.md, docs/legacy/arm7_firmware.md (§5-§7 :
protocole ARM7/ARM9 vu du côté ARM7), docs/method/toolchain_identification.md.
1) Rebase d'abord le programme Ghidra arm9boot.bin de 0x02321450 vers 0x02320000 (base réelle, prouvée
   par le header firmware et le test des pointeurs), en suivant exactement §2 de
   docs/prompts/arm9_continuation_prompt.md, vérifie que les comptes OK/DIFF de check.py sont identiques avant et
   après, puis mets à jour CLAUDE.md, les docs et la mémoire.
2) Ensuite continue le boot ARM9 (§3) puis le GUI ARM9 (§4), avec la méthode et les leçons du §5.
Règles : tous les artefacts en anglais, le chat en français ; style NitroSDK ; continue sans demander de
validation tant que les fonctions matchent ; tiens à jour progress.md (gen_status.py), partial_matches.md,
session_handoff.md et les commentaires Ghidra (lots tools/progress/plates_en/).
```

---

## 1. Where things stand (2026-10-02)

| Part | Ghidra program | Byte-exact | Notes |
|---|---|---|---|
| Part 1, ARM9 boot | `arm9boot.bin` @0x02320000 (rebased 2026-10-02, was 0x02321450) | 38.8 % | 194 MATCH, 191 SDK-exact, 358 `FUN_`, 26 USER, 9 SDK-name; no `src/match/arm9boot/user/` yet |
| Part 2, ARM7 boot | `arm7boot_rebased.bin` @0x037FA800 | 100 % | |
| Part 3, ARM9 GUI | `arm9gui.bin` @0x02000000 | 16.7 % | 551 USER (named, documented in `docs/legacy/arm9gui_analysis.md`), 98 SDK |
| Part 4, ARM7 GUI | `arm7gui.bin` @0x02300200 (rebased 2026-10-02) | 100 % | |

## 2. Step 0: rebase the ARM9 boot to 0x02320000 (DONE 2026-10-02)

Done; result and damage repaired: `docs/method/session_handoff.md` §1 (2026-10-02 rebase note). Kept as the
procedure for any later rebase. Lesson: Ghidra keeps references when it moves a block, so every
reference computed from an absolute value (pointers, literal-pool targets, `ldr rX,=f; bx rX`) ends up
shifted; re-target them (refs whose `target + delta` equals a literal read within the previous 6
instructions), then look for functions that only those stale references created.

### 2.1 Why

- Firmware header (formula of the BIOS `LoadFlashDemo`): Part 1 RAM =
  `0x02800000 - arm9RamInvOffset * (4 << arm9RamAlign)` = **0x02320000**
  (`docs/legacy/firmware_format.md` §3.6b). Nintendo's own FlashMe analysis (BIOS source docs) also gives
  0x02320000 for the retail ARM9 code.
- Offset 0 of `arm9boot.bin` is the crt0 entry (`mov ip,#0x04000000; str ip,[ip,#0x208]` = IME off),
  named `boot_entry` in Ghidra at 0x02321450.
- Pointer test: absolute words of the image that land on known function starts: 103 with base
  0x02320000, 19 with 0x02321450.
- `check.py` masks relocations, so the current matches stay valid; only the stored addresses move
  (by -0x1450).

Run the pointer test again before moving anything:

```python
import struct
b = open('D:/projets/programmation/DS/firmware/dump/dumped/arm9boot.bin', 'rb').read()
G = 0x02321450                      # current Ghidra base of the TSV
fn = {int(l.split('\t')[0], 16) - G for l in open('tools/progress/ghidra_funcs_arm9boot.tsv', encoding='utf-8')}
for base in (0x02320000, 0x02321450):
    hit = sum(1 for o in range(0, len(b) - 3, 4)
              if base <= (w := struct.unpack_from('<I', b, o)[0]) < base + len(b) and (w & ~1) - base in fn)
    print(hex(base), hit)
```

### 2.2 Procedure (same as the ARM7 GUI rebase, 2026-10-02)

1. Baseline: run `check.py` on every unit of `src/match/arm9boot` and keep the OK/DIFF lines
   (loop over `find src/match/arm9boot -name '*.c'`).
2. Ghidra (`program` argument mandatory; give each inline script a NEW class name: the MCP script
   bundle caches failed classes, and a compile error shows up as "class could not be found"):
   ```java
   Memory mem = currentProgram.getMemory();
   MemoryBlock b = mem.getBlock(toAddr(0x02321450L));
   mem.moveBlock(b, toAddr(0x02320000L), monitor);
   ```
   List the blocks first (`getBlocks()`); there should be one image block. Then save.
3. Look for damage, as for the ARM7 GUI: thunks/veneers whose targets were mis-resolved, functions
   created from bogus computed jumps, functions split at literal pools (merge with
   `CreateFunctionCmd.fixupFunctionBody`), ARM functions decoded inside Thumb code (clear, set TMode,
   disassemble, recreate). `arm9boot` has 6 thunks (0x02323e18.. in old addresses).
4. Data and tools:
   ```
   python tools/progress/rebase_part.py --part arm9boot --old 0x02321450 --new 0x02320000 \
       --image D:/projets/programmation/DS/firmware/dump/dumped/arm9boot.bin          # --dry-run first
   ```
   (about 500 addresses: MANIFEST, lots `*arm9boot*`, `matches.txt`, `Original:` lines). Then edit the
   base constants by hand: `tools/match/check.py` (PARTS), `tools/progress/gen_status.py` (PARTS,
   BINS), `tools/sdk_match/sdkmatch.py`, `tools/sdk_match/object_pass.py`,
   `tools/ghidra_scripts/gen_hw_regmap.py`, `tools/ghidra_scripts/annotate_dats.py`.
5. Re-export `tools/progress/ghidra_funcs_arm9boot.tsv` (ExportFuncs, UTF-8), run
   `gen_status.py`, re-run the baseline loop: the OK/DIFF lines must be identical (addresses shifted).
6. Update `CLAUDE.md` (the warning "arm9boot.bin est chargé dans Ghidra à 0x02321450"),
   `docs/method/session_handoff.md`, `docs/method/toolchain_identification.md`, `docs/method/ghidra_guide.md`, the
   memory file `ds-bootrom-source.md`. Free text with old addresses: add a note "subtract 0x1450".
7. Also check the ARM9 GUI base (0x02000000): it has only 8 absolute pointers (3 on function starts),
   so confirm it from the ARM9 boot side (where the ARM9 boot decompresses Part 3 and jumps to it).

## 3. ARM9 boot (Part 1)

What the ARM7 side tells about it (`docs/legacy/arm7_firmware.md` §5-§7): the ARM9 boot

- decompresses the staged parts (Huffman) from 0x022C0000: Part 5 (GUI data) first, then Parts 3 and 4
  after it requests them (PXI tag 2, code 6); Part 4 goes to 0x02300200 (address at 0x027FF86C);
  it probably checks the CRCs published at 0x027FF874 (Part 5) and 0x027FF876 (Parts 3+4);
- reads the user settings (flash offset at 0x027FF868) into 0x027FFC80;
- drives the ARM7 state machine: its state at 0x027FF880, the ARM7 one at 0x027FF884, status bits at
  0x027FF890 under lock 0xAE (0x20000000 go, 0x2 card load, 0x4 no card load); PXI tag 2 requests
  3 hand-over, 4 GBA mode, 6 load Parts 3+4, 7 skip card / start wireless; hand-over handshake on
  `MAINPINTF` (values 2, 1, 0) and PXI USER_0 data 1;
- for download play, writes the segment table `FWLoadInfo` at 0x023FE840 and sets the boot type
  (`HW_WM_BOOT_BUF`: 1 ROM, 2 download), and verifies the downloaded program (RSA, to be found);
- links NitroSystem (old, < 2005-01-17) and NitroSDK 2.0-era libraries (switches in
  `docs/method/partial_matches.md`).

Open items before the user code: 20 DIFF (`snd_command.c` 7, `rtc/external.c` 2, ...), `SurroundProc`
(NNS), the CodeWarrior runtime functions named only, two sound functions newer than 2.0RC3.

User code: create `src/match/arm9boot/user/*.c` (one unit per subsystem, NitroSDK style), from the
behaviour; `src/legacy/arm9/source/arm9boot_decomp.c` is a raw decompilation for reference only.

The ARM9 BIOS source (`IrisMainp/IrisMon`) is in the SVN repository
`D:/Ancien Principal/temp/ntr_bootrom` (read-only: `svn cat file:///D:/Ancien%20Principal/temp/ntr_bootrom/trunk/<path>`,
cp932 text; do not export or copy it, the user refused it). It gives the ARM9 side of the BIOS/IPL2
interface (handshakes, what is left in memory for Part 1).

## 4. ARM9 GUI (Part 3)

Fully reverse-engineered and named (`docs/legacy/arm9gui_analysis.md`), 16.7 % byte-exact. Same method:
SDK units first (`sdk_pass.py`, `arsweep.py`), then user code per screen/subsystem. Check whether the
ARM9 boot and the ARM9 GUI are one link (veneers between them, like the ARM7 parts); if so, add the pair
to `CROSS` in `gen_status.py`.

## 5. Method and lessons from the ARM7 parts

- Search the SDK sources first (`sdk/`, `NITRO SDK v2.0RC3` components, older NitroSDK, NitroSystem);
  `tools/match/arsweep.py`, `sdk_pass.py`, `locate.py`, `fuzzy_id.py`; never decompile an SDK
  function.
- The firmware libraries are older than every available source: back-port with unit switches
  (`NIOUFW_*_OLD`) and private headers under `src/match/<part>/sdk/include`; check old **header
  macros** first (e.g. the 2.0 tick conversions without `(OSTick)`/`(u64)` casts fixed several
  functions at once).
- Unplaced library functions (called through tables or veneers): match them by instruction similarity
  against the `FUN_` of the region (difflib on normalised disassembly), then diff against the oldest
  source.
- `tools/match/trybody.py` to try source variants of one function; `ndiff.py` for normalised diffs.
- Register allocation that no compiler reproduces (the original compiler kept caller-saved registers
  live across calls to known leaf functions): write the function in CodeWarrior inline assembler
  (`asm void f(...) { ... }`, pre-UAL Thumb mnemonics `mov/add/mul/lsl`, `ldr r3, =Sym + 0x540`,
  labels `@name`), keep the C under `#else`, explain why in a comment.
- `check.py` directives: `nioufw-include`, `nioufw-include-local`, `nioufw-cc` (e.g. `2004/b56` for the
  sound library), `nioufw-proc`, `nioufw-arm` (ARM units).
- Static functions with the same name in several units collide in `check.py` (one address per name):
  verify each copy at its own address (`locate.py --diff NAME@ADDR`).
- Ghidra: bogus functions appear at literal pools and at veneer targets; merge split functions with
  `fixupFunctionBody`; plates `[match]`/`[partial]`/`[veneer]`; save, export, `gen_status.py`.
- Link phase (later): functions of a unit appear in reverse source order in the firmware; dead code of
  the SDK sources is stripped by the linker.
