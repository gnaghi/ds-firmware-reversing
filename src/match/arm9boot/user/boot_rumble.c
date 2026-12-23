/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_rumble.c

  Rumble Pak (Game Pak slot) of the ARM9 boot: motor on / off through the
  cartridge bus, under the cartridge lock. boot_rumble_pattern.c steps its patterns.

  Original functions: 0x02329434 .. 0x02329521 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt speed (as boot_system.c), NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_rumble.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

#define FW_RUMBLE_BIT_ID        1
#define FW_RUMBLE_PORT          (*(vu16 *)(HW_CTRDG_ROM + 4))

extern const s8 fwRumbleTable[19];      /* 0x023301E0 */

BOOL            rumble_is_inserted(void);
int             rumble_set(int on);
void            rumble_init(void);
void            rumble_write_port(int on);
int             rumble_unlock(u16 lockId);
s32             rumble_lock(void);

/*---------------------------------------------------------------------------*
  Name:         rumble_is_inserted

  Description:  TRUE when a Rumble Pak is inserted.

  Original:     0x02329434
 *---------------------------------------------------------------------------*/
BOOL rumble_is_inserted(void)
{
    return CTRDG_IsBitID(FW_RUMBLE_BIT_ID);
}

/*---------------------------------------------------------------------------*
  Name:         rumble_set

  Description:  sets the motor.

  Returns:      0, -1 (no lock ID), -2 (unlock error), -3 (no Rumble Pak)

  Original:     0x02329440
 *---------------------------------------------------------------------------*/
int rumble_set(int on)
{
    s32     lockId;

    if (!rumble_is_inserted())
    {
        return -3;
    }
    lockId = rumble_lock();
    if (lockId == -1)
    {
        return -1;
    }
    rumble_write_port(on);
    return (rumble_unlock((u16)lockId) == -2) ? -2 : 0;
}

/*---------------------------------------------------------------------------*
  Name:         rumble_init

  Description:  initializes the cartridge access.

  Original:     0x0232948C
 *---------------------------------------------------------------------------*/
void rumble_init(void)
{
    u32     i;

    for (i = 0; i < 19; i++)
    {
        (void)*(volatile s8 *)&fwRumbleTable[i];
    }
    CTRDG_Init();
    (void)CTRDGi_IsBitIDAtInit(FW_RUMBLE_BIT_ID);
}

/*---------------------------------------------------------------------------*
  Name:         rumble_write_port .. rumble_lock

  Description:  motor port, cartridge unlock / lock.

  Original:     0x023294B4, 0x023294D4, 0x023294F8
 *---------------------------------------------------------------------------*/
void rumble_write_port(int on)
{
    if (rumble_is_inserted() == TRUE)
    {
        FW_RUMBLE_PORT = (u16)(on & 1);
    }
}

int rumble_unlock(u16 lockId)
{
    s32     result = OS_UnlockCartridge(lockId);

    OS_ReleaseLockID(lockId);
    return (result == -2) ? -2 : 0;
}

s32 rumble_lock(void)
{
    s32     lockId = OS_GetLockID();

    if (lockId == OS_LOCK_ID_ERROR)
    {
        return -1;
    }
    (void)OS_LockCartridge((u16)lockId);
    return lockId;
}
