/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     wstring.c

  CodeWarrior MSL C wide-string functions linked in the ARM9 boot (wchar_t = 16 bit; no copy of the
  MSL library in the available SDK trees: rebuilt in the MSL form). Thumb, mwccarm 1.2/base.
 *---------------------------------------------------------------------------*/

#include <nitro/types.h>

typedef unsigned short wchar_t;
typedef unsigned long size_t;

wchar_t *wcscpy(wchar_t *dst, const wchar_t *src);
wchar_t *wcsncpy(wchar_t *dst, const wchar_t *src, size_t n);
int     wcsncmp(const wchar_t *str1, const wchar_t *str2, size_t n);
wchar_t *wcschr(const wchar_t *str, wchar_t chr);

/*---------------------------------------------------------------------------*
  Name:         wcscpy

  Original:     0x0232CA74
 *---------------------------------------------------------------------------*/
wchar_t *wcscpy(wchar_t *dst, const wchar_t *src)
{
    const wchar_t *p = src;
    wchar_t *q = dst;

    while ((*q++ = *p++) != 0)
    {
    }
    return dst;
}

/*---------------------------------------------------------------------------*
  Name:         wcsncpy

  Original:     0x0232CA3C
 *---------------------------------------------------------------------------*/
wchar_t *wcsncpy(wchar_t *dst, const wchar_t *src, size_t n)
{
    const wchar_t *p = src;
    wchar_t *q = dst;

    while (n)
    {
        if ((*q++ = *p++) == 0)
        {
            while (--n)
            {
                *q++ = 0;
            }
            break;
        }
        n--;
    }
    return dst;
}

/*---------------------------------------------------------------------------*
  Name:         wcsncmp

  Original:     0x0232C9E4
 *---------------------------------------------------------------------------*/
int wcsncmp(const wchar_t *str1, const wchar_t *str2, size_t n)
{
    const wchar_t *p1 = str1;
    const wchar_t *p2 = str2;
    wchar_t c1, c2;

    while (n)
    {
        if ((c1 = *p1++) != (c2 = *p2++))
        {
            return c1 - c2;
        }
        else if (!c1)
        {
            break;
        }
        n--;
    }
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         wcschr

  Original:     0x0232C9C0
 *---------------------------------------------------------------------------*/
wchar_t *wcschr(const wchar_t *str, wchar_t chr)
{
    const wchar_t *p = str;
    wchar_t c;

    while ((c = *p++) != 0)
    {
        if (c == chr)
        {
            return (wchar_t *)(p - 1);
        }
    }
    return chr ? NULL : (wchar_t *)(p - 1);
}
