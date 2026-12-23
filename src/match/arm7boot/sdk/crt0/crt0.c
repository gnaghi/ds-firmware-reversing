/* nioufw: NitroSDK 3.2 crt0.c (ARM7) adapted to the firmware's older crt0 (2026-09-23): under
   SDK_VERSION_MAJOR < 3 (private nitro/version.h) _start does not copy the ROM header / download parameters and
   do_autoload clears the static BSS itself; NitroSpMain returns to 0x0380F818 instead of HW_RESET_VECTOR. MATH_CountLeadingZeros is undefined after code32.h so that nitro.h
   builds for the ARM7 (no clz instruction). Verbatim otherwise. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - library - init
  File:     crt0.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: crt0.c,v $
  Revision 1.30  2006/01/18 02:11:20  kitase_hirotake
  do-indent

  Revision 1.29  2005/05/20 05:46:14  yosizaki
  move IPL's work memories to shared-area.

  Revision 1.28  2005/03/04 11:09:27  yasu
  __declspec(weak) を SDK_WEAK_SYMBOL に置き換え

  Revision 1.27  2005/02/28 05:26:03  yosizaki
  do-indent.

  Revision 1.26  2004/11/05 06:29:28  yasu
  Fix typo bug

  Revision 1.25  2004/11/05 06:20:53  yasu
  Do clearing bss after calling autoload callback

  Revision 1.24  2004/08/02 12:24:24  yasu
  Support autoload table for paramters at _start_AutoloadDoneCallback

  Revision 1.23  2004/08/02 10:40:41  yasu
  Add autoload-done callback.

  Revision 1.22  2004/07/08 09:37:26  yada
  only fix comment

  Revision 1.21  2004/07/01 10:13:58  yasu
  Avoid to call other api before autoload

  Revision 1.20  2004/07/01 09:42:36  yasu
  support autoload

  Revision 1.19  2004/06/08 10:45:01  yada
  do detect main memory size

  Revision 1.18  2004/06/03 07:24:44  yada
  sorry, mistake update. back to 1.16. ignore update 1.17.

  Revision 1.17  2004/06/03 06:59:41  yada
  fix indent processing

  Revision 1.16  2004/04/29 09:30:29  yada
  change initial sp in 4byte for stack check

  Revision 1.15  2004/03/30 06:09:29  yada
  ldconst や lda を ldr = を使用する記述にした。

  Revision 1.14  2004/03/23 08:39:43  yasu
  _start -> weak symbol

  Revision 1.13  2004/03/18 12:54:54  yada
  ARM7の場合、スタックの最後0x100クリアしないようにした

  Revision 1.12  2004/02/25 01:18:50  yada
  クリアアドレスを __bss_start__→__bss_end__ に修正

  Revision 1.11  2004/02/25 00:59:04  yada
  WRAM全体をクリアしていたのを、bss領域後からにした

  Revision 1.10  2004/02/24 08:38:20  yada
  WRAMクリアの修正

  Revision 1.9  2004/02/18 02:37:37  yada
  C++用設定追加

  Revision 1.8  2004/02/16 09:36:57  yada
  スタックサイズをLCFから決定できるようにした。
  専用WRAMをクリアするようにした。

  Revision 1.7  2004/02/13 04:42:15  yasu
  nitro_sp/code32.h -> nitro/code32.h

  Revision 1.6  2004/02/12 11:44:10  yada
  ARM9/ARM7 振り分け作業

  Revision 1.5  2004/02/05 07:09:02  yasu
  change SDK prefix iris -> nitro

  Revision 1.4  2003/12/26 00:12:06  ida
  OS_IRQHandler -> OS_IrqHandler

  Revision 1.3  2003/12/22 13:34:25  yasu
  mmap_reserved.h -> mmap_wram.h へ変更

  Revision 1.2  2003/12/16 10:47:41  yasu
  include ファイルのパス修正

  Revision 1.1  2003/12/16 07:20:03  yasu
  libraries/spcode からの移動

  Revision 1.2  2003/12/16 06:30:56  ida
  移行用マクロを削除

  Revision 1.1  2003/12/16 06:12:28  ida
  ARM9版を移植

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include        <nitro/code32.h>
#undef          MATH_CountLeadingZeros      /* nioufw: code32.h selects the ARM9 clz inline, not available on ARM7 */
#include        <nitro.h>

extern void NitroSpMain(void);
extern void OS_IrqHandler(void);
extern void *const _start_ModuleParams[];
static void do_autoload(void);
static void detect_main_memory_size(void);
void    _start(void);
void    _start_AutoloadDoneCallback(void *argv[]);

extern void __call_static_initializers(void);
extern void _fp_init(void);

// from LCF
extern void SDK_IRQ_STACKSIZE(void);
extern void SDK_STATIC_BSS_START(void); // static bss start address
extern void SDK_STATIC_BSS_END(void);  // static bss start address
extern void SDK_AUTOLOAD_START(void);  // autoload data will start from here
extern void SDK_AUTOLOAD_LIST(void);   // start pointer to autoload information
extern void SDK_AUTOLOAD_LIST_END(void);        // end pointer to autoload information

// volatile parameters in IPL's work memory
#define IPL_PARAM_CARD_ROM_HEADER      0x023FE940
#define IPL_PARAM_DOWNLOAD_PARAMETER   0x023FE904

//---- IRQ+SVC stack size in boot (this area is not cleared)
#define INITi_Initial_Stack   0x100

/*---------------------------------------------------------------------------*
  Name:         _start

  Description:  Start up

  Arguments:    None

  Returns:      None.
 *---------------------------------------------------------------------------*/
SDK_WEAK_SYMBOL asm void _start( void )
{
        //---- set IME = 0
        //     ( use that LSB of HW_REG_BASE equal to 0 )
        mov             r12, #HW_REG_BASE
        str             r12, [r12, #REG_IME_OFFSET]

        //---- clear memory
        // private-WRAM (except program area)
        ldr             r1, =SDK_STATIC_BSS_END // r1= max(__bss_end__, #HW_PRV_WRAM)
        mov             r0, #HW_PRV_WRAM
        cmp             r0, r1
        movpl           r1, r0
        ldr             r2, =HW_PRV_WRAM_END - INITi_Initial_Stack
                                                // r2= WRAM_END - r1 - svc+irq stack in boot
        mov             r0, #0                  // r0= clear value
@1:
        cmp             r1, r2
        stmltia         r1!, {r0}
        blt             @1

        //---- initialize stack pointer
        // SVC mode
        mov             r0, #HW_PSR_SVC_MODE
        msr             cpsr_c, r0
        ldr             sp, =HW_PRV_WRAM_SVC_STACK_END

        // IRQ mode
        mov             r0, #HW_PSR_IRQ_MODE
        msr             cpsr_c, r0
        ldr             r0, =HW_PRV_WRAM_IRQ_STACK_END
        mov             sp, r0

        // System mode
        ldr             r1, =SDK_IRQ_STACKSIZE
        sub             r1, r0, r1
        mov             r0, #HW_PSR_SYS_MODE
        msr             cpsr_csfx, r0
        sub             sp, r1, #4 // 4byte for stack check code

        // move parameters from IPL's work memory to shared area
        bl              do_autoload
        
        //---- fill static static bss with 0
        bl              detect_main_memory_size

        //---- set interrupt vector
        ldr             r1, =HW_INTR_VECTOR_BUF
        ldr             r0, =OS_IrqHandler
        str             r0, [r1, #0]

#ifndef SDK_NOINIT
        //---- for C++
        bl              _fp_init
        bl              NitroSpStartUp
        bl              __call_static_initializers
#endif

        //---- start (to 16bit code)
        ldr             r1, =NitroSpMain
        ldr             lr, =0x0380F818     // nioufw: firmware return address (resident code above the WRAM arena)

        bx              r1
}

/*---------------------------------------------------------------------------*
  Name:         do_autoload

  Description:  put autoload data block according to autoload information,
                and clear static bss by filling with 0.

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void   *const _start_ModuleParams[] = {
    (void *)SDK_AUTOLOAD_LIST,
    (void *)SDK_AUTOLOAD_LIST_END,
    (void *)SDK_AUTOLOAD_START,
    (void *)SDK_STATIC_BSS_START,
    (void *)SDK_STATIC_BSS_END,
};

static asm void do_autoload( void )
{
#define ptable          r0
#define infop           r1
#define infop_end       r2
#define src             r3
#define dest            r4
#define dest_size       r5
#define dest_end        r6
#define tmp             r7
    
        ldr     ptable, =_start_ModuleParams
        ldr     infop,      [ptable, #0]   // r1 = start pointer to autoload_info
        ldr     infop_end,  [ptable, #4]   // r2 = end pointer to autoload_info
        ldr     src,        [ptable, #8]   // r3 = autoload block
        
        //---- put each blocks according to autoload information
@2:
        cmp     infop, infop_end                // reach to end?
        beq     @skipout

        ldr     dest,      [infop], #4          // dest
        ldr     dest_size, [infop], #4          // size
        add     dest_end, dest, dest_size       // dest_end
@1:
        cmp     dest, dest_end
        ldrmi   tmp, [src],  #4                 // [dest++] <- [src++]
        strmi   tmp, [dest], #4
        bmi     @1

        //---- fill bss with 0
        ldr     dest_size, [infop], #4          // size
        add     dest_end, dest, dest_size       // bss end
        mov     tmp, #0
@4:
        cmp     dest, dest_end
        strcc   tmp, [dest], #4
        bcc     @4
        beq     @2

@skipout:
        ldr     dest,       [ptable, #12]       // static BSS start
        ldr     dest_end,   [ptable, #16]       // static BSS end
        mov     tmp, #0
@5:
        cmp     dest, dest_end
        strcc   tmp, [dest], #4
        bcc     @5
        // r0 = autoload_params
        b       _start_AutoloadDoneCallback   // Jump into the callback
}

/*---------------------------------------------------------------------------*
  Name:         _start_AutoloadDoneCallback

  Description:  hook for end of autoload (This is dummy target for DEBUGGER)
  
  Arguments:    argv: pointer for autoload parameters
                     argv[0] = SDK_AUTOLOAD_LIST
                     argv[1] = SDK_AUTOLOAD_LIST_END
                     argv[2] = SDK_AUTOLOAD_START
                     argv[3] = SDK_STATIC_BSS_START
                     argv[4] = SDK_STATIC_BSS_END

  Returns:      None.
 *---------------------------------------------------------------------------*/
SDK_WEAK_SYMBOL asm void _start_AutoloadDoneCallback( void* argv[] )
{
        bx      lr
}

/*---------------------------------------------------------------------------*
  Name:         detect_main_memory_size

  Description:  detect main memory size.
                result is written into (u32*)HW_MMEMCHECKER_SUB.
                value is [OS_CONSOLE_SIZE_4MB|OS_CONSOLE_SIZE_8MB]

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
#define OSi_IMAGE_DIFFERENCE 0x400000

static asm void detect_main_memory_size( void )
{
        mov     r0, #OS_CONSOLE_SIZE_4MB
        mov     r1, #0

        ldr     r2, =HW_MMEMCHECKER_SUB
        sub     r3, r2, #OSi_IMAGE_DIFFERENCE
@1:
        strh    r1, [r2]
        ldrh    r12, [r3]
        cmp     r1, r12

        movne   r0, #OS_CONSOLE_SIZE_8MB
        bne     @2

        add     r1, r1, #1
        cmp     r1, #2 // check 2 loop
        bne     @1
@2:
        strh    r0, [r2]
        bx      lr
}

/*---------------------------------------------------------------------------*
  Name:         NitroSpStartUp

  Description:  hook for user start up

  Arguments:    None

  Returns:      None.
 *---------------------------------------------------------------------------*/
SDK_WEAK_SYMBOL void NitroSpStartUp(void)
{
}
