/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM7 boot (Part 2), matching reconstruction
  File:     boot_reset.c

  Firmware-specific hand-over code, modelled on the SDK os_reset.c. It lives in two autoload sections
  that crt0 copies to the private WRAM (autoload table at image 0x03805A8C):
    - 0x0380F600, 0xF4 bytes + 4 bytes of BSS: Thumb part (image 0x038057BC)
    - 0x0380F6F8, 0x1DC bytes: ARM boot sequence (image 0x038058B0)
  These two areas sit above FW_WRAM_CLEAR_END, so boot_Arm7Finalize leaves them in place: they run
  after the firmware has handed the ARM7 over, load the program segments and jump to its ARM7 entry.

  Addresses below are run addresses; Ghidra shows the functions at their image addresses
  (run - 0x9E44 for the Thumb part, run - 0x9E48 for the ARM part).

  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space; the ARM routines are `asm` functions.
  Check:    python tools/match/locate.py --part arm7boot src/match/arm7boot/user/boot_reset.c
 *---------------------------------------------------------------------------*/

#include <nitro.h>

#define FW_BOOT_TYPE                (*(vu16 *)HW_WM_BOOT_BUF)
#define FW_BOOT_TYPE_ROM            1
#define FW_BOOT_TYPE_DOWNLOAD       2           /* multi-boot (download play) */
#define FW_HANDOVER_PXI_TAG         PXI_FIFO_TAG_USER_0
#define FW_HANDOVER_PXI_DATA        1
#define FW_LOAD_INFO                ((FWLoadInfo *)0x023FE840)  /* in the 0x023FE800 block cleared by NitroSpMain */
#define FW_LOAD_SEGMENT_MAX         3

typedef void (*FWHandOverCallback)(void);

/* program segment table written by the ARM9 for a download boot */
typedef struct FWLoadSegment
{
    u32     src;
    u32     dest;
    u32     size;
    u32     phase:1;                /* load phase (0 or 1) */
    u32     reserved:31;
}
FWLoadSegment;

typedef struct FWLoadInfo
{
    u8      reserved[12];
    FWLoadSegment seg[FW_LOAD_SEGMENT_MAX];
}
FWLoadInfo;

void    boot_CpuCopy32(register const void *srcp, register void *destp, register u32 size);
void    boot_SetHandOverCallback(FWHandOverCallback func);
void    boot_HandOverPxiCallback(PXIFifoTag tag, u32 data, BOOL err);
void    boot_ReloadDownloadSegments(void);
void    boot_LoadSegments(FWLoadInfo *info, u32 phase);
void    boot_LoadAllSegments(FWLoadInfo *info);
void    boot_ClearForProgram(void);
void    boot_ResetStacksAndClear(void);
void    boot_StartProgram(void);
void    boot_CallViaR1(void);
void    boot_ClearRange(register void *start, register void *end);

static FWHandOverCallback boot_handOverCallback;        /* 0x0380F6F4 (BSS of the Thumb section) */

/*---------------------------------------------------------------------------*
  Name:         boot_CpuCopy32

  Description:  32-bit copy, same code as MIi_CpuCopy32 (kept in WRAM with the boot code).

  Original:     0x0380F600 (image 0x038057BC)
 *---------------------------------------------------------------------------*/
#include <nitro/code32.h>
asm void boot_CpuCopy32(register const void *srcp, register void *destp, register u32 size)
{
        add     r12, r1, r2
@1:
        cmp     r1, r12
        ldmltia r0!, {r2}
        stmltia r1!, {r2}
        blt     @1
        bx      lr
}
#include <nitro/codereset.h>

/*---------------------------------------------------------------------------*
  Name:         boot_SetHandOverCallback

  Description:  Initialises PXI, records the function called when the ARM9 asks for the hand-over,
                marks a ROM boot unless the boot type already says download play, and installs the
                PXI callback.

  Original:     0x0380F618 (image 0x038057D4)
 *---------------------------------------------------------------------------*/
void boot_SetHandOverCallback(FWHandOverCallback func)
{
    PXI_Init();
    boot_handOverCallback = func;
    if (FW_BOOT_TYPE != FW_BOOT_TYPE_DOWNLOAD)
    {
        FW_BOOT_TYPE = FW_BOOT_TYPE_ROM;
    }
    PXI_SetFifoRecvCallback(FW_HANDOVER_PXI_TAG, boot_HandOverPxiCallback);
}

/*---------------------------------------------------------------------------*
  Name:         boot_HandOverPxiCallback

  Description:  PXI callback: calls the recorded hand-over function on request 1.

  Original:     0x0380F654 (image 0x03805810)
 *---------------------------------------------------------------------------*/
void boot_HandOverPxiCallback(PXIFifoTag tag, u32 data, BOOL err)
{
#pragma unused(err)
    if (tag == FW_HANDOVER_PXI_TAG && data == FW_HANDOVER_PXI_DATA)
    {
        if (boot_handOverCallback)
        {
            boot_handOverCallback();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         boot_ReloadDownloadSegments

  Description:  For a download boot, copies the program segments described by the ARM9.

  Original:     0x0380F678 (image 0x03805834)
 *---------------------------------------------------------------------------*/
void boot_ReloadDownloadSegments(void)
{
    if (FW_BOOT_TYPE == FW_BOOT_TYPE_DOWNLOAD)
    {
        boot_LoadAllSegments(FW_LOAD_INFO);
    }
}

/*---------------------------------------------------------------------------*
  Name:         boot_LoadSegments

  Description:  Copies the segments of the given phase whose source and destination differ.

  Original:     0x0380F698 (image 0x03805854)
 *---------------------------------------------------------------------------*/
void boot_LoadSegments(FWLoadInfo *info, u32 phase)
{
    s32     i;

    if (info)
    {
        for (i = 0; i < FW_LOAD_SEGMENT_MAX; i++)
        {
            FWLoadSegment *seg = &info->seg[i];

            if (seg->phase == phase && seg->src != seg->dest)
            {
                boot_CpuCopy32((void *)seg->src, (void *)seg->dest, seg->size);
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         boot_LoadAllSegments

  Original:     0x0380F6DC (image 0x03805898)
 *---------------------------------------------------------------------------*/
void boot_LoadAllSegments(FWLoadInfo *info)
{
    boot_LoadSegments(info, 0);
    boot_LoadSegments(info, 1);
}

/*---------------------------------------------------------------------------*
  ARM boot sequence (section at 0x0380F6F8)
 *---------------------------------------------------------------------------*/
#include <nitro/code32.h>

/*---------------------------------------------------------------------------*
  Name:         boot_ClearForProgram

  Description:  Clears the main memory used by the firmware and the shared WRAM, then for a ROM
                boot copies the ARM7 program from the address recorded at 0x027FF860 to its
                ROM-header load address, and clears 256 KB at 0x022C0000.

  Original:     0x0380F6F8 (image 0x038058B0)
 *---------------------------------------------------------------------------*/
asm void boot_ClearForProgram(void)
{
        mov     r11, lr
        ldr     r0, =0x02300000
        ldr     r1, =0x023FE800
        bl      boot_ClearRange
        ldr     r0, =HW_WRAM
        ldr     r1, =0x0380F600
        bl      boot_ClearRange
        ldr     r3, =HW_WM_BOOT_BUF
        ldrh    r1, [r3]
        cmp     r1, #2
        beq     @end
        ldr     r3, =0x027FF860
        ldr     r1, [r3]
        cmp     r1, #0
        beq     @end
        ldr     r3, =HW_ROM_HEADER_BUF
        ldr     r0, [r3, #0x38]
        ldr     r2, [r3, #0x3c]
        str     r1, [r3, #0x38]
        bl      boot_CpuCopy32
        ldr     r0, =0x022C0000
        add     r1, r0, #0x40000
        bl      boot_ClearRange
@end:
        bx      r11
}

/*---------------------------------------------------------------------------*
  Name:         boot_ResetStacksAndClear

  Description:  Resets the SVC, IRQ and system stacks, then clears the top of the private WRAM and
                parts of the shared main-memory area.

  Original:     0x0380F778 (image 0x03805930)
 *---------------------------------------------------------------------------*/
asm void boot_ResetStacksAndClear(void)
{
        mov     r12, lr
        mov     r0, #0xd3
        msr     cpsr_fsxc, r0
        ldr     sp, =0x0380FFC0
        mov     lr, #0
        msr     spsr_fsxc, lr
        mov     r0, #0xd2
        msr     cpsr_fsxc, r0
        ldr     r2, =0x0380FF80
        mov     sp, r2
        mov     lr, #0
        msr     spsr_fsxc, lr
        mov     r0, #0xdf
        msr     cpsr_fsxc, r0
        mov     r1, #0x200
        sub     r1, r2, r1
        mov     sp, r1
        ldr     r2, =HW_PRV_WRAM_END
        sub     r0, r2, #0x600
        mov     r1, r2
        bl      boot_ClearRange
        sub     r0, r2, #0xa00
        ldr     r1, =0x0380F6F8
        bl      boot_ClearRange
        ldr     r2, =0x027FF000
        mov     r0, r2
        add     r1, r2, #0x800
        bl      boot_ClearRange
        add     r0, r2, #0xd80
        add     r1, r0, #0x80
        bl      boot_ClearRange
        add     r0, r2, #0xf80
        add     r1, r0, #0x80
        bl      boot_ClearRange
        bx      r12
}

/*---------------------------------------------------------------------------*
  Name:         boot_StartProgram

  Description:  Three-step handshake with the ARM9 through MAINPINTF (2, 1, 0), with the memory
                clears and the segment loading in between, then jumps to the ARM7 entry of the ROM
                header with r0-r10 cleared (loaded from the zeroed top of the WRAM mirror).

  Original:     0x0380F818 (image 0x038059D0); NitroSpMain returns here (crt0).
 *---------------------------------------------------------------------------*/
asm void boot_StartProgram(void)
{
        ldr     r1, =REG_MAINPINTF_ADDR
        mov     r0, #0x200
        strh    r0, [r1]
@1:
        ldrh    r0, [r1]
        and     r0, r0, #0x000f
        cmp     r0, #2
        bne     @1
        bl      boot_ClearForProgram
        ldr     r1, =boot_ReloadDownloadSegments
        bl      boot_CallViaR1
        ldr     r1, =REG_MAINPINTF_ADDR
        mov     r0, #0x100
        strh    r0, [r1]
@2:
        ldrh    r0, [r1]
        and     r0, r0, #0x000f
        cmp     r0, #1
        bne     @2
        bl      boot_ResetStacksAndClear
        ldr     r1, =REG_MAINPINTF_ADDR
        mov     r0, #0
        strh    r0, [r1]
@3:
        ldrh    r0, [r1]
        cmp     r0, #1
        beq     @3
        ldr     r3, =HW_MAIN_MEM_EX_END
        ldr     r12, [r3, #-0x1cc]
        mov     lr, r12
        mov     r11, #HW_REG_BASE
        ldmdb   r11, {r0-r10}
        mov     r11, #0
        bx      r12
}

/*---------------------------------------------------------------------------*
  Name:         boot_CallViaR1

  Original:     0x0380F8A0 (image 0x03805A58)
 *---------------------------------------------------------------------------*/
asm void boot_CallViaR1(void)
{
        bx      r1
}

/*---------------------------------------------------------------------------*
  Name:         boot_ClearRange

  Description:  Clears [start, end[ 32 bytes at a time (r3-r10 = 0); uses r4-r10 without saving
                them, only called from the boot sequence above.

  Original:     0x0380F8A4 (image 0x03805A5C)
 *---------------------------------------------------------------------------*/
asm void boot_ClearRange(register void *start, register void *end)
{
        mov     r3, #0
        mov     r4, r3
        mov     r5, r3
        mov     r6, r3
        mov     r7, r3
        mov     r8, r3
        mov     r9, r3
        mov     r10, r3
@1:
        cmp     r0, r1
        stmltia r0!, {r3-r10}
        blt     @1
        bx      lr
}

#include <nitro/codereset.h>
