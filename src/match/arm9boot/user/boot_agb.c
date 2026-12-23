/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_agb.c

  Game Boy Advance cartridge detection: reads the Nintendo logo of the
  cartridge header (with the dummy reads some cartridges expect between the
  blocks) and compares it with the logo of the ARM9 BIOS.

  Original functions: 0x02328520 .. 0x02328657 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt speed (as boot_system.c), NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_agb.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

#define FW_AGB_LOCK_ID          109
#define FW_AGB_LOGO_SIZE        156
#define FW_AGB_LOGO_BLOCK       20

extern const u16 fwAgbDummyRead[4][4][6];   /* 0x02330694: cartridge addresses / 2 */

u32             agb_logo_hash(register const u8 *p, register int n);
void            agb_copy_logo_block(u8 *logo, int block);
void            agb_read_logo(u8 *logo);
BOOL            agb_logo_is_valid(const u16 *logo);
BOOL            agb_is_inserted(void);

static u8       sAgbLogo[FW_AGB_LOGO_SIZE + 4] ATTRIBUTE_ALIGN(32);    /* 0x02356040 */

/*---------------------------------------------------------------------------*
  Name:         agb_logo_hash

  Description:  2-bit hash of n bytes (rotate / xor), hand-written Thumb.

  Original:     0x02328520
 *---------------------------------------------------------------------------*/
asm u32 agb_logo_hash(register const u8 *p, register int n)
{
        push    {r4, r5}
        mov     r4, #3
        mov     r3, #0
@0:     ldrb    r2, [r0, #0]
        ror     r3, r4                  // h = h >> 3 | h << 29
        mov     r5, #4
@1:     eor     r3, r2                  // h ^= c, c <<= 8, four times
        lsl     r2, r2, #8
        sub     r5, #1
        bgt     @1
        add     r0, #1
        sub     r1, #1
        bgt     @0
        mov     r0, r3
        lsl     r0, r0, #27             // bits 3-4
        lsr     r0, r0, #30
        pop     {r4, r5}
        bx      lr
}

/*---------------------------------------------------------------------------*
  Name:         agb_copy_logo_block

  Description:  copies 20-byte block of the cartridge logo.

  Original:     0x02328544
 *---------------------------------------------------------------------------*/
void agb_copy_logo_block(u8 *logo, int block)
{
    SVC_CpuCopy((void *)(HW_CTRDG_ROM + 4 + block * FW_AGB_LOGO_BLOCK), logo + block * FW_AGB_LOGO_BLOCK,
                FW_AGB_LOGO_BLOCK, 16);
}

/*---------------------------------------------------------------------------*
  Name:         agb_read_logo

  Description:  reads the cartridge logo.

  Original:     0x02328560
 *---------------------------------------------------------------------------*/
void agb_read_logo(u8 *logo)
{
    u8     *key = (u8 *)(HW_CTRDG_ROM + 0x9E);
    const u16 *dummy;
    int     i;

    SVC_CpuCopy((*(vu8 *)(HW_CTRDG_ROM + 0xB4) & 0x80) ? (void *)0x09FE1FE0 : (void *)0x09FFFFE0, logo, 20, 16);
    dummy = fwAgbDummyRead[*key & 3][agb_logo_hash(key - 1, 27)];
    for (i = 0; i < 11; i++)
    {
        agb_copy_logo_block(logo, i);
        if (i >= 3 && i < 9)
        {
            (void)*(vu16 *)(HW_CTRDG_ROM + *dummy++ * 2);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         agb_logo_is_valid

  Description:  compares a cartridge logo with the BIOS logo.

  Original:     0x023285E4
 *---------------------------------------------------------------------------*/
BOOL agb_logo_is_valid(const u16 *logo)
{
    const u16 *rom = (const u16 *)CTRDG_SYSROM9_NINLOGO_ADR;
    int     i;

    for (i = 0; i < FW_AGB_LOGO_SIZE / 2; i++)
    {
        u16     mask = 0xFFFF;

        if (i == 76)
        {
            mask ^= 0x84;
        }
        else if (i == 77)
        {
            mask ^= 3;
        }
        if ((logo[i] & mask) != rom[i])
        {
            return FALSE;
        }
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         agb_is_inserted

  Description:  TRUE when a GBA cartridge with a valid logo is inserted.

  Original:     0x02328634
 *---------------------------------------------------------------------------*/
BOOL agb_is_inserted(void)
{
    BOOL    result;

    (void)OS_LockCartridge(FW_AGB_LOCK_ID);
    agb_read_logo(sAgbLogo);
    result = agb_logo_is_valid((u16 *)sAgbLogo);
    (void)OS_UnLockCartridge(FW_AGB_LOCK_ID);
    return result;
}
