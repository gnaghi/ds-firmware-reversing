/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     mem_funcs.c

  CodeWarrior MSL C library functions linked in the ARM9 boot (no copy of the MSL library in the
  available SDK trees: rebuilt in the MSL form). Thumb, mwccarm 1.2/base.
 *---------------------------------------------------------------------------*/

#include <nitro/types.h>

void    __fill_mem(void *dst, int val, unsigned long n);
void   *memset(void *dst, int val, unsigned long n);
int     memcmp(const void *src1, const void *src2, unsigned long n);

/*---------------------------------------------------------------------------*
  Name:         memcmp

  Original:     0x0232C8EC
 *---------------------------------------------------------------------------*/
int memcmp(const void *src1, const void *src2, unsigned long n)
{
    const unsigned char *p1;
    const unsigned char *p2;

    for (p1 = (const unsigned char *)src1, p2 = (const unsigned char *)src2; n; n--)
    {
        if (*p1++ != *p2++)
        {
            return (p1[-1] < p2[-1]) ? -1 : +1;
        }
    }
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         memset

  Original:     0x0232C92C
 *---------------------------------------------------------------------------*/
void   *memset(void *dst, int val, unsigned long n)
{
    __fill_mem(dst, val, n);
    return dst;
}

/*---------------------------------------------------------------------------*
  Name:         __fill_mem

  Original:     0x0232C93C
 *---------------------------------------------------------------------------*/
void __fill_mem(void *dst, int val, unsigned long n)
{
    unsigned long v = (unsigned char)val;
    unsigned long i;

    if (n >= 32)
    {
        i = (-(unsigned long)dst) & 3;
        if (i)
        {
            n -= i;
            do
            {
                *((unsigned char *)dst)++ = (unsigned char)v;
            }
            while (--i);
        }
        if (v)
        {
            v |= v << 24 | v << 16 | v << 8;
        }
        i = n >> 5;
        if (i)
        {
            do
            {
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
            }
            while (--i);
        }
        i = (n & 31) >> 2;
        if (i)
        {
            do
            {
                *((unsigned long *)dst)++ = v;
            }
            while (--i);
        }
        n &= 3;
    }
    if (n)
    {
        do
        {
            *((unsigned char *)dst)++ = (unsigned char)v;
        }
        while (--n);
    }
}
