/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_logo.c

  Nintendo logo of the card header (ROM header +0xC0, 156 bytes): Huffman
  + difference filter + bit unpacking, through the BIOS, decoded into OBJ
  characters for the start-up screen. The historical name of this unit was
  "nick": the data is the card logo, not the owner's nickname. The two
  first functions are hand-written Thumb.

  Original functions: 0x0232865C .. 0x0232870F (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt speed (as boot_system.c), NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_logo.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

extern const u8 fwLogoHeader[36];       /* 0x023301BC: compressed data header */
extern const MIReadStreamCallbacks fwLogoStream;    /* 0x023301A8 */
extern MIUnpackBitsParam fwLogoUnpack;  /* 0x02330754 */

void            logo_decode(const void *src, void *dst, void *work);
void            svc_diff16_unfilter(void *src, void *dst);
u32             logo_stream_init(const u8 *devicep);
u8              logo_stream_read_byte(const u8 *devicep);
s32             logo_stream_close(const u8 *devicep);
s32             logo_stream_read_word(const u8 *devicep, void *ramp, const void *param);
void            logo_decode_chars(const void *src, void *dst, int bits, void *work);

/*---------------------------------------------------------------------------*
  Name:         logo_decode

  Description:  decodes the card logo: header + 156 bytes of data,
                Huffman from a stream, 16-bit difference filter, unpacking.

  Original:     0x0232865C
 *---------------------------------------------------------------------------*/
asm void logo_decode(const void *src, void *dst, void *work)
{
        push    {r0, r1, r2, r4, lr}
        ldr     r0, =fwLogoHeader
        mov     r1, r2
        mov     r4, r1
        mov     r2, #36
        blx     MIi_CpuCopy16
        ldr     r0, [sp, #0]
        mov     r2, #36
        add     r1, r4, r2
        mov     r2, #156
        blx     MIi_CpuCopy16
        mov     r0, r4
        ldr     r1, [sp, #4]
        mov     r2, #1
        lsl     r2, r2, #8
        add     r2, r2, r1
        ldr     r3, =fwLogoStream
        bl      SVC_UncompressHuffmanFromDevice
        ldr     r0, [sp, #4]
        ldr     r2, =0x0000d082
        str     r2, [r0, #0]
        mov     r1, r4
        bl      svc_diff16_unfilter
        mov     r0, r4
        ldr     r1, [sp, #4]
        ldr     r2, =fwLogoUnpack
        bl      SVC_UnpackBits
        pop     {r0, r1, r2, r4, pc}
}

/*---------------------------------------------------------------------------*
  Name:         svc_diff16_unfilter

  Description:  BIOS 16-bit difference filter (SWI 0x18).

  Original:     0x023286B0
 *---------------------------------------------------------------------------*/
asm void svc_diff16_unfilter(void *src, void *dst)
{
        swi     24
        bx      lr
}

/*---------------------------------------------------------------------------*
  Name:         logo_stream_init .. logo_stream_read_word

  Description:  stream callbacks of SVC_UncompressHuffmanFromDevice.

  Original:     0x023286B4, 0x023286B8, 0x023286BC, 0x023286C0
 *---------------------------------------------------------------------------*/
u32 logo_stream_init(const u8 *devicep)
{
    return *(u32 *)devicep;
}

u8 logo_stream_read_byte(const u8 *devicep)
{
    return *devicep;
}

s32 logo_stream_close(const u8 *devicep)
{
#pragma unused(devicep)
    return 0;
}

s32 logo_stream_read_word(const u8 *devicep, void *ramp, const void *param)
{
#pragma unused(ramp)
    if (param)
    {
        return (s32)logo_stream_init(devicep);
    }
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         logo_decode_chars

  Description:  decodes the card logo to bits-per-dot characters.

  Original:     0x023286DC
 *---------------------------------------------------------------------------*/
void logo_decode_chars(const void *src, void *dst, int bits, void *work)
{
    u8      buf[256];

    fwLogoUnpack.destOffset = (u32)(bits - 1);
    logo_decode(src, work, buf);
    MI_CpuCopyFast(work, dst, 0x340);
}
