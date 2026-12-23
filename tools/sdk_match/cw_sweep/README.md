# cw_sweep — identify and calibrate the firmware's CodeWarrior compiler

Context: the firmware and the NitroSDK 3.0 / 3.2-Rom libraries were built by the engine
"Metrowerks C/C++ for ARM 2.0.0.74" (see `docs/method/toolchain_identification.md`). The community
collection lives in `D:\projets\programmation\DS\sdk\mwccarm` (24 versions + `license.dat`).

## Result (2026-09-19)

| Compiler (`mwccarm -version`) | ARM7 (SDK 3.2, 40 files, `-opt space`) | ARM9 (SDK 3.0, ~110 files, `-opt speed`) |
|---|---|---|
| **1.2/base — Version 2.0 build 72** | **657 / 661** | **1808 / 1821** |
| 1.2/sp2, sp2p3 (build 79, 82) | 639 / 661 | 1780 / 1821 |
| 1.2/sp3, sp4 (build 84, 87) | 639 / 661 | 858 / 1821 |
| 2.0/* (3.0 build 114–139), dsi/* (4.0) | ≈ 174 / 661 | ≈ 512 / 1821 |

Reference: **`mwccarm/1.2/base`**. Flags (those of `commondefs.cctype.CW`, FINALROM build):

```
-proc arm7tdmi -lang c -gccinc -thumb -nopic -nopid -interworking
-O4 -opt space -inline on,noauto          # ARM7 = -opt space, ARM9 = -opt speed (mandatory)
-msgstyle std -w all -enc ascii -char signed -stdinc -enum int -stdkeywords off
-DSDK_TS -DSDK_4M -DSDK_ARM7 -DSDK_CODE_THUMB -DSDK_CW -DSDK_FINALROM
```

With `-opt speed` on ARM7, even the right compiler reproduces only 10 of the 15 functions of
`os_alarm.c`. `-ipa file` does not exist in 1.2.

## Files

- `sweep.py`: one source file against one target object, every version
  (`--only 1.2`, `--flags`, `--extra`, `--dump` keeps the objects in `out/<ver>/`).
- `broad_sweep.py`: every library of a `lib/…/Rom` directory against the `build/libraries`
  sources; prints only the files that are not fully identical, plus the totals.
- `targets/*.o`: target objects extracted from the `.a` archives (2.0.0.74) for `snd_global` and `os_alarm`.
- `stubs/`: minimal plain-C `stdio.h`/`stdarg.h`/`stddef.h`/… (the zip has no MSL headers);
  the scripts set `MWCIncludes` and `LM_LICENSE_FILE` automatically.
- `decompme/`: include-free source + preprocessed context, in case a decomp.me scratch is needed.

## Commands

```
cd tools/sdk_match/cw_sweep
python sweep.py --sdk D:/projets/programmation/DS/sdk/NitroSDK-3_2 --mwcc D:/projets/programmation/DS/sdk/mwccarm \
                --src build/libraries/os/common/src/os_alarm.c --target targets/os_alarm_rom74.o --only 1.2
python broad_sweep.py --sdk D:/projets/programmation/DS/sdk/NitroSDK-3_2 --mwcc D:/projets/programmation/DS/sdk/mwccarm --only 1.2
python broad_sweep.py --sdk D:/projets/programmation/DS/sdk/NitroSDK-3_0-060125/NitroSDK --mwcc D:/projets/programmation/DS/sdk/mwccarm \
                --only 1.2/ --proc arm946e --libdir lib/ARM9-TS/Rom --srcglob "build/libraries/*/ARM9/src/*.c,build/libraries/*/common/src/*.c"
```

## Remaining

- 12 ARM7 and 25 ARM9 SDK files do not compile (specific includes): `wmsp_*`, `wm_*`, `wbt_*`,
  `spi_sp`, `tp`, `os_reset`, `os_entropy`, `std_unicode`, `wvr_sp`, `utest_cui`.
  Residual differences with 1.2/base: `os_printf` (3), `std_string` (1), `os_arena` (ARM9).
- objdiff 3.8.1 is installed in `tools/objdiff/` (`objdiff-cli.exe diff -1 <target.o> -2 <compiled.o>`, GUI `objdiff.exe`).
- Next: the firmware's own code with `tools/match/check.py` (targets = firmware bytes, function
  bounds from `docs/progress.md`).
