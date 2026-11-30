#!/bin/sh
# SPDX-FileCopyrightText: 2026 ea5jqp
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Vectorized float loops (V2SFmode on the HiFi4 FPU) in Cadence's simulator,
# with the build tree's compiler, linked like tests/gcc-testsuite (same
# image, xtensa-gcc-test). kern.c is built twice: vectorized (V=vec) and as
# the scalar reference (V=ref, -fno-tree-vectorize); main.c compares them for
# lengths 0..37 and every mix of aligned and unaligned arrays, and prints cycles per element.
# Also checks that the loops are vectorized at all (ae_l32x2 in the code), with
# streaming loads for unaligned arrays (ae_la32x2).
#
#   tests/vect/run.sh TREE        TREE: this repository after ./build.sh
set -eu
here=$(cd "$(dirname "$0")" && pwd)
tree=$(cd "$1" && pwd)
podman run --rm --userns=keep-id --security-opt label=disable \
    -v "$tree:/work" -v "$here:/t:ro" xtensa-gcc-test sh -c '
set -e
B=/work/work/xtensa-venus-elf/build/build-cc-gcc-final/gcc
NL=/work/x-tools/xtensa-venus-elf/xtensa-venus-elf
W=$(mktemp -d); cd "$W"; cp /t/*.c /t/*.h .
export XGCC="$B/xgcc -B$B/ -isystem $NL/include" NEWLIB=$NL SIM_RT=$W/sim-rt.o \
    LD=/work/x-tools/xtensa-venus-elf/bin/xtensa-venus-elf-ld \
    XT_CORE=/opt/hifi4/RI-2021.7-linux/venus_hifi4/xtensa-elf
$XGCC -mlongcalls -O2 -c -o sim-rt.o /work/tests/gcc-testsuite/sim-rt.c
fail=0
# name, flags of the vectorized build, flags of the reference, exact reductions
run() {
    $XGCC -mlongcalls $2 -DV=vec -c -o kv.o kern.c
    $XGCC -mlongcalls -O2 -fno-tree-vectorize $3 -DV=ref -c -o kr.o kern.c
    /work/tests/gcc-testsuite/xgcc-xtsim -O2 -DEXACT_RED=$4 main.c kv.o kr.o -lm -o m.exe
    echo "=== $1"; ./m.exe || fail=1
}
$XGCC -mlongcalls -O3 -DV=vec -S -o k.s kern.c
grep -q ae_l32x2 k.s || { echo "FAIL: no vectorized loop (ae_l32x2) at -O3"; fail=1; }
grep -q ae_la32x2 k.s || { echo "FAIL: no streaming unaligned loads (ae_la32x2) at -O3"; fail=1; }
run "-O3" "-O3" "" 0
run "-O3 -ffast-math" "-O3 -ffast-math" "-ffast-math" 0
run "-O3 -ffp-contract=off (bit-exact)" "-O3 -ffp-contract=off" "-ffp-contract=off" 1
exit $fail'
