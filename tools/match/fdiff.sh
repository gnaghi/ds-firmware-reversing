#!/bin/sh
# Show the check.py --asm diff of the named functions only.
# Usage: sh tools/match/fdiff.sh <part> <unit.c> FUNC [FUNC...]
part=$1; unit=$2; shift 2
out=$(python tools/match/check.py --part "$part" "$unit" --asm 2>&1)
for f in "$@"; do
  printf '%s\n' "$out" | awk -v f="$f" '/^(OK|DIFF) /{p=($2==f)} p'
done
