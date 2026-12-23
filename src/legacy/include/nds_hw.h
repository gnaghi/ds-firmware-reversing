/*
 * nds_hw.h - Nintendo DS Hardware Register Definitions
 * For nioufw firmware reimplementation
 *
 * Register addresses from GBATEK, verified against Ghidra decompilation
 */

#ifndef NDS_HW_H
#define NDS_HW_H

#include <stdint.h>

typedef volatile uint8_t   vu8;
typedef volatile uint16_t  vu16;
typedef volatile uint32_t  vu32;
typedef uint8_t   u8;
typedef uint16_t  u16;
typedef uint32_t  u32;
typedef int8_t    s8;
typedef int16_t   s16;
typedef int32_t   s32;

/* ---- Main Engine (Engine A) ---- */

#define REG_DISPCNT       (*(vu32*)0x04000000)
#define REG_DISPSTAT      (*(vu16*)0x04000004)
#define REG_VCOUNT        (*(vu16*)0x04000006)

#define REG_BG0CNT        (*(vu16*)0x04000008)
#define REG_BG1CNT        (*(vu16*)0x0400000A)
#define REG_BG2CNT        (*(vu16*)0x0400000C)
#define REG_BG3CNT        (*(vu16*)0x0400000E)

#define REG_BG0HOFS       (*(vu16*)0x04000010)
#define REG_BG0VOFS       (*(vu16*)0x04000012)
#define REG_BG1HOFS       (*(vu16*)0x04000014)
#define REG_BG1VOFS       (*(vu16*)0x04000016)
#define REG_BG2HOFS       (*(vu16*)0x04000018)
#define REG_BG2VOFS       (*(vu16*)0x0400001A)
#define REG_BG3HOFS       (*(vu16*)0x0400001C)
#define REG_BG3VOFS       (*(vu16*)0x0400001E)

#define REG_WIN0H         (*(vu16*)0x04000040)
#define REG_WIN1H         (*(vu16*)0x04000042)
#define REG_WIN0V         (*(vu16*)0x04000044)
#define REG_WIN1V         (*(vu16*)0x04000046)
#define REG_WININ         (*(vu16*)0x04000048)
#define REG_WINOUT        (*(vu16*)0x0400004A)

#define REG_BLDCNT        (*(vu16*)0x04000050)
#define REG_BLDALPHA      (*(vu16*)0x04000052)
#define REG_BLDY          (*(vu16*)0x04000054)

#define REG_DMA0SAD       (*(vu32*)0x040000B0)
#define REG_DMA3SAD       (*(vu32*)0x040000D4)

#define REG_TM0CNT_L      (*(vu16*)0x04000100)
#define REG_TM1CNT_L      (*(vu16*)0x04000104)

#define REG_KEYINPUT      (*(vu16*)0x04000130)
#define REG_KEYCNT        (*(vu16*)0x04000132)

#define REG_IPCSYNC       (*(vu16*)0x04000180)
#define REG_IPCFIFOCNT    (*(vu16*)0x04000184)

#define REG_IME           (*(vu32*)0x04000208)
#define REG_IE            (*(vu32*)0x04000210)
#define REG_IF            (*(vu32*)0x04000214)

#define REG_VRAMCNT_A     (*(vu8*)0x04000240)
#define REG_VRAMCNT_B     (*(vu8*)0x04000241)

#define REG_POWCNT1       (*(vu16*)0x04000304)

/* ---- Sub Engine (Engine B) ---- */

#define REG_SUB_DISPCNT   (*(vu32*)0x04001000)

#define REG_SUB_BG0CNT    (*(vu16*)0x04001008)
#define REG_SUB_BG1CNT    (*(vu16*)0x0400100A)
#define REG_SUB_BG2CNT    (*(vu16*)0x0400100C)
#define REG_SUB_BG3CNT    (*(vu16*)0x0400100E)

#define REG_SUB_BG0HOFS   (*(vu16*)0x04001010)
#define REG_SUB_BG0VOFS   (*(vu16*)0x04001012)
#define REG_SUB_BG1HOFS   (*(vu16*)0x04001014)
#define REG_SUB_BG1VOFS   (*(vu16*)0x04001016)
#define REG_SUB_BG2HOFS   (*(vu16*)0x04001018)
#define REG_SUB_BG2VOFS   (*(vu16*)0x0400101A)

#define REG_SUB_BLDCNT    (*(vu16*)0x04001050)
#define REG_SUB_BLDALPHA  (*(vu16*)0x04001052)
#define REG_SUB_BLDY      (*(vu16*)0x04001054)

/* ---- Memory Regions ---- */

#define BG_PAL_MAIN       ((vu16*)0x05000000)
#define OBJ_PAL_MAIN      ((vu16*)0x05000200)
#define BG_PAL_SUB        ((vu16*)0x05000400)
#define OBJ_PAL_SUB       ((vu16*)0x05000600)

#define VRAM_A            ((vu16*)0x06000000)
#define VRAM_B            ((vu16*)0x06200000)
#define VRAM_C            ((vu16*)0x06400000)
#define VRAM_D            ((vu16*)0x06600000)

#define OAM_MAIN          ((vu16*)0x07000000)
#define OAM_SUB           ((vu16*)0x07000400)

/* ---- BGCNT bit definitions ---- */

#define BGCNT_PRIORITY(n)     ((n) & 3)
#define BGCNT_CHARBASE(n)     (((n) & 3) << 2)
#define BGCNT_MOSAIC          (1 << 6)
#define BGCNT_256COLOR        (1 << 7)
#define BGCNT_SCREENBASE(n)   (((n) & 31) << 8)
#define BGCNT_WRAP            (1 << 13)
#define BGCNT_SIZE(n)         (((n) & 3) << 14)

/* ---- DISPCNT bit definitions ---- */

#define DISPCNT_MODE(n)       ((n) & 7)
#define DISPCNT_BG0_ON        (1 << 8)
#define DISPCNT_BG1_ON        (1 << 9)
#define DISPCNT_BG2_ON        (1 << 10)
#define DISPCNT_BG3_ON        (1 << 11)
#define DISPCNT_OBJ_ON        (1 << 12)
#define DISPCNT_WIN0_ON       (1 << 13)
#define DISPCNT_WIN1_ON       (1 << 14)
#define DISPCNT_OBJWIN_ON     (1 << 15)

/* ---- BLDCNT bit definitions ---- */

#define BLDCNT_BG0_SRC        (1 << 0)
#define BLDCNT_BG1_SRC        (1 << 1)
#define BLDCNT_OBJ_SRC        (1 << 4)
#define BLDCNT_ALPHA          (1 << 6)
#define BLDCNT_BRIGHTEN       (2 << 6)
#define BLDCNT_DARKEN         (3 << 6)

/* ---- Key bits ---- */

#define KEY_A         (1 << 0)
#define KEY_B         (1 << 1)
#define KEY_SELECT    (1 << 2)
#define KEY_START     (1 << 3)
#define KEY_RIGHT     (1 << 4)
#define KEY_LEFT      (1 << 5)
#define KEY_UP        (1 << 6)
#define KEY_DOWN      (1 << 7)
#define KEY_R         (1 << 8)
#define KEY_L         (1 << 9)

/* ---- DS Lite detection ---- */
/* bit 8 of *get_sysinfo() == 1 means DS Lite */

#define SYSINFO_IS_DSLITE(ptr)  ((*((u32*)(ptr)) >> 8) & 1)

#endif /* NDS_HW_H */
