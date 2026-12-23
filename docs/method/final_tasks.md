# Final tasks (to do at the end of phase 1)

Tasks deliberately postponed by the user; keep this list up to date.

1. **Self-contained phase-1 tree** (decided 2026-09-24): recompile with the original compiler while only
   `src/match/` is needed: copy the SDK headers used into `src/match/<part>/sdk/include`, remove the
   external SDK include path from `tools/match/check.py`, resolve the `#if SDK_VERSION_MAJOR` and
   `NIOUFW_WL_*` switches to the firmware branch. No SDK library is linked.
2. **Firmware evolution study** (decided 2026-10-02): import other DS firmware versions into Ghidra and
   compare them with ours (DS Lite v5, World, 2006/03/08 11:19, type 0x20). Source of the dumps:
   https://docs.randommeaninglesscharacters.com/dsfirmwares.html . Suggested first set:
   - DS Lite v5 2006/02/05 21:33 (closest version: targeted fixes),
   - DS Phat v5 2005/12/07 14:45 (same generation on the Phat: isolates the DS Lite specific code:
     TV-out, backlight, `boot_patch`),
   - DS Phat v1 2004/10/05 11:07 (oldest retail: oldest SDK/compiler).
   Then Phat v2-v4, DS Lite X2B, iQue and Korea if useful. Method: download, split with `fw_extract`,
   import the code parts at their load addresses, byte-search the functions already named/recompiled.
3. **Veneers to main memory**: identify the code at 0x0230xxxx reached by the 76 ARM7 boot veneers
   (kept counted until then).
