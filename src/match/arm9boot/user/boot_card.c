/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_card.c

  Direct card access of the ARM9 boot: ROM reads (command 0xB7) by 512-byte
  blocks, card removal check by polling the chip ID (command 0xB8).

  Original functions: 0x02327B60 .. 0x02327D77 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt speed (as boot_system.c), NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_card.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

#define FW_CARD_CMD_READ        0xB7000000
#define FW_CARD_CMD_ID          0xB8000000
#define FW_CARD_ROMCNT_READY    0x00800000
#define FW_CARD_ROMCNT_BUSY     0x80000000

#define FW_ROM_HEADER_ROMCTRL   (*(u32 *)(HW_ROM_HEADER_BUF + 0x60))
#define FW_SYS_CHIP_ID          (*(u32 *)HW_RED_RESERVED)

/* card removal check */
typedef struct FWCard
{
    int     state;                      /* +0x00: 0 idle, 1 chip ID read running */
    u32     romctrl;                    /* +0x04 */
    u16     lockId;                     /* +0x08 */
    u16     pulledOut;                  /* +0x0A */
}
FWCard;

void            card_send_command(const u32 *cmd);
void            card_read_block(u32 romAddr, void *buf, u32 size);
void            card_read_rom(u32 romAddr, void *buf, s32 size);
void            card_start_read_id(void);
BOOL            card_is_loaded(void);
BOOL            card_is_reading_id(void);
void            card_finish_read_id(void);
u16             card_check_pulled_out(void);
void            card_init_check(void);

static FWCard   sCard;                  /* 0x02355F20 */

/*---------------------------------------------------------------------------*
  Name:         card_send_command

  Description:  writes an 8-byte card command (cmd[1] first, big endian).

  Original:     0x02327B60
 *---------------------------------------------------------------------------*/
void card_send_command(const u32 *cmd)
{
    int     i;
    vu8    *reg;

    *(vu8 *)(REG_MCCNT0_ADDR + 1) = 0x80;     /* card master enable */
    for (i = 0, reg = (vu8 *)REG_MCCMD0_ADDR; i < 2; i++)
    {
        u32     word = cmd[1 - i];

        reg[0] = (u8)(word >> 24);
        reg[1] = (u8)(word >> 16);
        reg[2] = (u8)(word >> 8);
        reg[3] = (u8)word;
        reg += 4;
    }
}

/*---------------------------------------------------------------------------*
  Name:         card_read_block

  Description:  reads a block of the card ROM.

  Original:     0x02327B98
 *---------------------------------------------------------------------------*/
void card_read_block(u32 romAddr, void *buf, u32 size)
{
    u32     cmd[2];
    u32    *dst = (u32 *)buf;
    u32    *end;
    u32     control;

    cmd[0] = romAddr << 24;
    cmd[1] = (romAddr >> 8) | FW_CARD_CMD_READ;
    card_send_command(cmd);
    reg_MI_MCCNT1 = FW_ROM_HEADER_ROMCTRL | 0xA1000000;
    end = (u32 *)((u8 *)buf + size);
    do
    {
        control = reg_MI_MCCNT1;
        if (control & FW_CARD_ROMCNT_READY)
        {
            u32     word = reg_MI_MCD1;

            if (dst < end)
            {
                *dst = word;
            }
            dst++;
        }
    }
    while (control & FW_CARD_ROMCNT_BUSY);
}

/*---------------------------------------------------------------------------*
  Name:         card_read_rom

  Description:  reads the card ROM by blocks of 512 bytes.

  Original:     0x02327C04
 *---------------------------------------------------------------------------*/
void card_read_rom(u32 romAddr, void *buf, s32 size)
{
    s32     remaining = size;

    while (remaining > 0)
    {
        if (remaining >= 0x200)
        {
            size = 0x200;
        }
        else
        {
            size = remaining;
        }
        card_read_block(romAddr, buf, (u32)size);
        romAddr += size;
        (u8 *)buf += size;
        remaining -= size;
    }
}

/*---------------------------------------------------------------------------*
  Name:         card_start_read_id

  Description:  starts reading the card chip ID.

  Original:     0x02327C40
 *---------------------------------------------------------------------------*/
void card_start_read_id(void)
{
    u32     cmd[2];

    cmd[0] = 0;
    cmd[1] = FW_CARD_CMD_ID;
    card_send_command(cmd);
    reg_MI_MCCNT1 = sCard.romctrl | 0xA7000000;
}

/*---------------------------------------------------------------------------*
  Name:         card_is_loaded / card_is_reading_id

  Original:     0x02327C74, 0x02327C90
 *---------------------------------------------------------------------------*/
BOOL card_is_loaded(void)
{
    if (FW_BOOT_STATUS & FW_STATUS_CARD_LOADED)
    {
        return TRUE;
    }
    return FALSE;
}

BOOL card_is_reading_id(void)
{
    if (sCard.state == 1)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         card_finish_read_id

  Description:  completes a running chip ID read.

  Original:     0x02327CA4
 *---------------------------------------------------------------------------*/
void card_finish_read_id(void)
{
    while (card_is_reading_id())
    {
        (void)card_check_pulled_out();
    }
}

/*---------------------------------------------------------------------------*
  Name:         card_check_pulled_out

  Description:  card removal check, one step.

  Returns:      TRUE once the card was pulled out

  Original:     0x02327CC4
 *---------------------------------------------------------------------------*/
u16 card_check_pulled_out(void)
{
    if (!card_is_loaded())
    {
        return FALSE;
    }
    switch (sCard.state)
    {
    case 0:
        if (OS_TryLockCard(sCard.lockId) == OS_LOCK_SUCCESS)
        {
            card_start_read_id();
            sCard.state = 1;
        }
        break;
    case 1:
        if (reg_MI_MCCNT1 & FW_CARD_ROMCNT_READY)
        {
            if (reg_MI_MCD1 != FW_SYS_CHIP_ID && ((FW_BOOT_STATUS & FW_STATUS_CARD) ? TRUE : FALSE))
            {
                sCard.pulledOut = TRUE;
            }
            (void)OS_UnlockCard(sCard.lockId);
            sCard.state = 0;
        }
        break;
    }
    return sCard.pulledOut;
}

/*---------------------------------------------------------------------------*
  Name:         card_init_check

  Description:  initializes the card removal check.

  Original:     0x02327D60
 *---------------------------------------------------------------------------*/
void card_init_check(void)
{
    sCard.lockId = (u16)OS_GetLockID();
    sCard.romctrl = FW_ROM_HEADER_ROMCTRL;
}
