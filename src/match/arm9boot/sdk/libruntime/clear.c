/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     clear.c

  __clear of the CodeWarrior runtime library: mwccarm emits a call to it to zero a local aggregate
  initialised with `= {0}` (checked: `u16 str[256] = {0};` compiles to `bl __clear` with the size in
  r1). No source of this runtime is available: rebuilt from the firmware (0x0232D164, 24 bytes).

  Note: not byte-identical to the original (code generation only: the runtime keeps `ptr` in r0 and
  walks a copy in r3; no C form, optimization level or mwccarm version tried reproduces that copy);
  same behaviour, checked by emulation with tools/match/emucheck.py (tools/match/emucheck_suite.txt).
 *---------------------------------------------------------------------------*/

typedef unsigned long size_t;

void    __clear(void *ptr, size_t size);

void __clear(void *ptr, size_t size)
{
    char   *byte = (char *)ptr;

    if (ptr != 0 && size != 0)
    {
        do
        {
            *byte++ = 0;
        }
        while (--size != 0);
    }
}
