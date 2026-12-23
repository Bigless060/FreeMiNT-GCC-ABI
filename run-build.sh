#!/bin/sh
set -eu
: "${CC:?Set CC to a GCC 13 or GCC 15.2.0 m68k-atari-mint compiler}"
OUT=${OUT:-build}
FLAGS=${FLAGS:--m68000 -msoft-float -O2}
mkdir -p "$OUT"
"$CC" --version > "$OUT/compiler.txt"
"$CC" $FLAGS tests/abi-basic.c -o "$OUT/abi-basic.prg"
"$CC" $FLAGS -c tests/abi-caller.c -o "$OUT/abi-caller.o"
"$CC" $FLAGS -c tests/abi-callee.c -o "$OUT/abi-callee.o"
"$CC" $FLAGS "$OUT/abi-caller.o" "$OUT/abi-callee.o" -o "$OUT/abi-units.prg"
for opt in O0 O1 O2 O3 Os; do
  "$CC" $FLAGS -"$opt" -DENTRY=test"$opt" -c tests/matrix.c -o "$OUT/matrix-$opt.o"
done
"$CC" $FLAGS tests/driver.c "$OUT"/matrix-*.o -o "$OUT/matrix.prg"
"$CC" $FLAGS tests/trace.c -o "$OUT/trace.prg"
printf 'Built in %s. Run the PRGs on a compatible target and record output and exit status.\n' "$OUT"
