/*
 * fw_types.h  --  Base types of the reimplementation (standalone, no SDK).
 *
 * Replaces <nitro/types.h>: same short names (u8/u16/u32/... , BOOL) since
 * they are generic naming conventions, but original definitions built on
 * <stdint.h> (devkitARM/GCC, C99).
 */
#ifndef FW_TYPES_H
#define FW_TYPES_H

#include <stdint.h>
#include <stddef.h>     /* NULL, size_t */

typedef uint8_t   u8;
typedef uint16_t  u16;
typedef uint32_t  u32;
typedef uint64_t  u64;
typedef int8_t    s8;
typedef int16_t   s16;
typedef int32_t   s32;
typedef int64_t   s64;

typedef volatile u8   vu8;
typedef volatile u16  vu16;
typedef volatile u32  vu32;
typedef volatile s8   vs8;
typedef volatile s16  vs16;
typedef volatile s32  vs32;

typedef int BOOL;
#ifndef TRUE
#define TRUE   1
#endif
#ifndef FALSE
#define FALSE  0
#endif

#endif /* FW_TYPES_H */
