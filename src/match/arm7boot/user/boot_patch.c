/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM7 boot (Part 2), matching reconstruction
  File:     boot_patch.c

  Firmware-specific ARM7 code patch applied to the loaded program at hand-over. This unit is the
  first autoload section (run address 0x037F8000, 0x424 bytes, image 0x03805398); the libwm_sp WRAM
  functions follow it in the same section.

  boot_WramHandOver (called by NitroSpMain just before boot_Arm7Finalize):
    1. finds the NitroSDK build signature {0xDEC00621, 0x2106C0DE} in the ARM9 binary of the program
       and reads the SDK version word that precedes it;
    2. for SDK versions below 2.02.7533, or 3.00.0000 .. 3.00.4F4B, looks for one of two ARM7 code
       sequences (a loop on the WiFi registers 0x04808214 / 0x0480819C) in the ARM7 binary loaded at
       0x022C0000;
    3. if found, builds in main memory (0x027FF800) a 5-word replacement and a small ARM stub, and
       redirects the ARM7 entry of the ROM header to the stub: at start-up the stub copies the 5 words
       over the faulty sequence (SVC CpuFastSet) and jumps to the original entry.
  For a program that is already in place (byte 0x027FF87A == 1) the 5 words are copied directly.
  The patched code is WaitLoop_ClrAid of the Marionea WL driver linked in the program (stand-alone,
  pattern A, or inlined in WClearAids, pattern B): the 2.71 driver also waits while the MAC state is 7
  or 8 (sending an ACK or a multiplay reply) before clearing the AID. See docs/analysis/boot_patch.md.

  Addresses below are run addresses (image = run - 0xD398... see each Original line).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space; the stub is an `asm` function.
  Check:    python tools/match/locate.py --part arm7boot src/match/arm7boot/user/boot_patch.c
 *---------------------------------------------------------------------------*/

#include <nitro.h>

#define FW_PATCH_AREA               ((u32 *)0x027FF800)        /* 5 words + target + entry + stub */
#define FW_PATCH_STUB               0x027FF81C
#define FW_PATCH_WORDS              5
#define FW_PATCH_STUB_WORDS         10
#define FW_ARM7_LOAD_BUF            0x022C0000                 /* ARM7 binary of the program before relocation */
#define FW_ROM_HEADER(off)          (*(u32 *)(HW_ROM_HEADER_BUF + (off)))
#define FW_ROMH_ARM9_ENTRY          0x24
#define FW_ROMH_ARM9_RAM            0x28
#define FW_ROMH_ARM9_SIZE           0x2C
#define FW_ROMH_ARM7_ENTRY          0x34
#define FW_ROMH_ARM7_RAM            0x38
#define FW_ROMH_ARM7_SIZE           0x3C
#define FW_ARM7_LOAD_DEST           (*(u32 *)0x027FF860)
#define FW_PROGRAM_IN_PLACE         (*(u8 *)0x027FF87A)
#define FW_BOOT_TYPE                (*(vu16 *)HW_WM_BOOT_BUF)
#define FW_BOOT_TYPE_DOWNLOAD       2

void    boot_PatchEntryStub(void);
void    boot_BuildPatchStub(void *target, const u32 *patch);
void   *boot_FindCodePattern(const u32 *pattern, s32 count, s32 offset);
BOOL    boot_IsPatchNeeded(void);
void    boot_WramHandOver(void);

/* run 0x037F81E0 .. 0x037F8280 */
const u32 boot_sdkSignature[2] = { 0xDEC00621, 0x2106C0DE };
const u32 boot_patchB[FW_PATCH_WORDS] = { 0xE3500005, 0x3A000002, 0xE1D100B0, 0xE3500008, 0x9AFFFFF6 };
const u32 boot_patchA[FW_PATCH_WORDS] = { 0xE3500005, 0x312FFF1E, 0xE1D100B0, 0xE3500008, 0x9AFFFFF6 };
const u32 boot_patternB[14] = {
    0xE1D100B0, 0xE3500006, 0x0AFFFFF9, 0xE1D100B0, 0xE3500005, 0x0AFFFFF6, 0xE3A01000,
    0xE59F0068, 0xE1C010B0, 0xE59F0064, 0xE1C010B0, 0xE59F004C, 0xE5900000, 0xE2800C03
};
const u32 boot_patternA[14] = {
    0xE59F1028, 0xE59F2028, 0xE1D200B0, 0xE2100001, 0x1AFFFFFC, 0xE1D100B0, 0xE3500006,
    0x0AFFFFF9, 0xE1D100B0, 0xE3500005, 0x0AFFFFF6, 0xE12FFF1E, 0x04808214, 0x0480819C
};

/*---------------------------------------------------------------------------*
  Name:         boot_PatchEntryStub

  Description:  Template copied to FW_PATCH_STUB, never run in place. At FW_PATCH_STUB: copies the 5
                words at FW_PATCH_AREA to the target recorded at +0x14 (SVC CpuFastSet), then jumps
                to the original ARM7 entry recorded at +0x18 with r0-r2 cleared.

  Original:     0x037F8000 (image 0x03805398)
 *---------------------------------------------------------------------------*/
#include <nitro/code32.h>
asm void boot_PatchEntryStub(void)
{
        sub     r0, pc, #0x24
        ldr     r1, [pc, #-0x14]
        mov     r2, #FW_PATCH_WORDS
        swi     0xc0000
        ldr     r12, [pc, #-0x1c]
        mov     lr, r12
        mov     r0, #0
        mov     r1, r0
        mov     r2, r0
        bx      r12
}
#include <nitro/codereset.h>

/*---------------------------------------------------------------------------*
  Name:         boot_BuildPatchStub

  Original:     0x037F8028 (image 0x038053C0)
 *---------------------------------------------------------------------------*/
void boot_BuildPatchStub(void *target, const u32 *patch)
{
    u32    *dest = FW_PATCH_AREA;
    const u32 *stub = (const u32 *)boot_PatchEntryStub;
    s32     i;

    for (i = 0; i < FW_PATCH_WORDS; i++)
    {
        *dest++ = *patch++;
    }
    *dest++ = (u32)target;
    *dest++ = FW_ROM_HEADER(FW_ROMH_ARM7_ENTRY);
    for (i = 0; i < FW_PATCH_STUB_WORDS; i++)
    {
        *dest++ = *stub++;
    }
}

/*---------------------------------------------------------------------------*
  Name:         boot_FindCodePattern

  Description:  Searches a sequence of `count` words, in the ARM9 binary (from its entry point) for
                the SDK signature, in the ARM7 binary at FW_ARM7_LOAD_BUF otherwise.

  Returns:      address of the match + offset, or NULL.

  Original:     0x037F806C (image 0x03805404)
 *---------------------------------------------------------------------------*/
void   *boot_FindCodePattern(const u32 *pattern, s32 count, s32 offset)
{
    u32    *code;
    u32     wordsLeft;

    if (pattern == boot_sdkSignature)
    {
        code = (u32 *)FW_ROM_HEADER(FW_ROMH_ARM9_ENTRY);
        wordsLeft = (FW_ROM_HEADER(FW_ROMH_ARM9_SIZE) - ((u32)code - FW_ROM_HEADER(FW_ROMH_ARM9_RAM))) >> 2;
    }
    else
    {
        code = (u32 *)FW_ARM7_LOAD_BUF;
        wordsLeft = FW_ROM_HEADER(FW_ROMH_ARM7_SIZE) >> 2;
    }

    while (wordsLeft--)
    {
        if (*code++ == *pattern)
        {
            const u32 *patternWord = pattern + 1;
            const u32 *codeWord = code;
            s32     i = count - 1;

            if ((s32)wordsLeft < i)
            {
                break;
            }
            while (i--)
            {
                if (*patternWord++ != *codeWord++)
                {
                    break;
                }
            }
            if (i < 0)
            {
                return (u8 *)(code - 1) + offset;
            }
        }
    }
    return NULL;
}

/*---------------------------------------------------------------------------*
  Name:         boot_IsPatchNeeded

  Description:  TRUE when the program was built with a NitroSDK version that has the faulty
                ARM7 code (below 2.02.7533, or 3.00.0000 .. 3.00.4F4B).

  Original:     0x037F80FC (image 0x03805494)
 *---------------------------------------------------------------------------*/
BOOL boot_IsPatchNeeded(void)
{
    u32    *sdkVersion = boot_FindCodePattern(boot_sdkSignature, 2, -4);
    u32     versionNumber;

    if (sdkVersion == NULL)
    {
        return FALSE;
    }
    versionNumber = *sdkVersion;
    if (versionNumber >= 0x03000000)
    {
        if (versionNumber >= 0x03004F4C)
        {
            return FALSE;
        }
    }
    else if (versionNumber >= 0x02027533)
    {
        return FALSE;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         boot_WramHandOver

  Original:     0x037F8148 (image 0x038054E0)
 *---------------------------------------------------------------------------*/
void boot_WramHandOver(void)
{
    const u32 *patch;
    u8     *hit;

    if (boot_IsPatchNeeded())
    {
        patch = boot_patchA;
        hit = boot_FindCodePattern(boot_patternA, 14, 24);
        if (hit == NULL)
        {
            patch = boot_patchB;
            hit = boot_FindCodePattern(boot_patternB, 14, 4);
        }
        if (hit)
        {
            if (FW_PROGRAM_IN_PLACE == 1)
            {
                SVC_CpuCopyFast(patch, hit, FW_PATCH_WORDS * 4);
            }
            else
            {
                u32     base = (FW_BOOT_TYPE == FW_BOOT_TYPE_DOWNLOAD) ? FW_ROM_HEADER(FW_ROMH_ARM7_RAM)
                                                                       : FW_ARM7_LOAD_DEST;

                boot_BuildPatchStub(hit - FW_ARM7_LOAD_BUF + base, patch);
                FW_ROM_HEADER(FW_ROMH_ARM7_ENTRY) = FW_PATCH_STUB;
            }
        }
    }
}
