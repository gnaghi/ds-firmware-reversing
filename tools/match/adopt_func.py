"""Embed another source version of one function into a unit, under a switch:
   #ifndef MACRO <current body> #else /* nioufw: <note> */ <other body> #endif
Usage: python tools/match/adopt_func.py <unit.c> <other.c> FUNC MACRO "note" """
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import swap_func

unit, other, func, macro, note = sys.argv[1:6]
u = open(unit, encoding='latin-1').read()
o = open(other, encoding='latin-1').read()
i, j = swap_func.extract(u, func)
k, l = swap_func.extract(o, func)
u = u[:i] + f'#ifndef {macro}\n' + u[i:j] + f'\n#else   /* nioufw: {note} */\n' + o[k:l] + '\n#endif' + u[j:]
open(unit, 'w', encoding='latin-1', newline='\n').write(u)
print('adopted', func)
