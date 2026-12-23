#ifndef _STDARG_H
#define _STDARG_H
/* Stub of the CodeWarrior MSL <stdarg.h> for ARM: arguments live in 4-byte stack slots, so va_start
   rounds the address of the last named parameter down to 4 and steps over one slot, and va_arg steps
   by the size rounded up to 4. */
typedef char* va_list;
#define va_start(ap,p) ((ap)=(char*)(((unsigned long)&(p) & ~3UL) + 4))
#define va_arg(ap,t) (*(t*)(((ap)+=((sizeof(t)+3U)&~3U))-((sizeof(t)+3U)&~3U)))
#define va_end(ap) ((void)0)
#endif
