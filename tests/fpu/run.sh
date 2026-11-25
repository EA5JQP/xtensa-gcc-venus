#!/bin/sh
# SPDX-FileCopyrightText: 2026 ea5jqp
# SPDX-License-Identifier: GPL-3.0-or-later
#
# FPU tests in Cadence's instruction set simulator: code built with this
# toolchain's GCC against code built with xt-clang. Needs a container image
# with Cadence's tools for venus_hifi4 (xt-clang, xt-run on PATH).
set -eu
top=$(cd "$(dirname "$0")/../.." && pwd)
XT_IMAGE=${XT_IMAGE:-localhost/hifi4-dsp-env:test}
CONTAINER=${CONTAINER:-podman}
tools=${XTENSA_GCC_ROOT:-$top/x-tools/xtensa-venus-elf}/bin/xtensa-venus-elf-

dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
cp "$top"/tests/fpu/*.c "$top"/tests/fpu/*.h "$top"/hwfp/include/hwfp.h \
    "$top"/hwfp/src/hwfp_vec.S "$dir"/
cd "$dir"

levels="O0 O2 Os"
for o in $levels; do
    for s in callee caller arith loops; do
        "${tools}gcc" -$o -mlongcalls -ffp-contract=off -c -o "${s}_gcc$o.o" "$s.c"
    done
done
"${tools}gcc" -O2 -mlongcalls -c -o hwfp_test_gcc.o hwfp_test.c
"${tools}gcc" -c -o hwfp_vec_gcc.o hwfp_vec.S
# libgcc's float helpers, linked ahead of Cadence's runtime
mkdir lg
(cd lg && "${tools}ar" x "$("${tools}gcc" -print-libgcc-file-name)" \
    _negsf2.o _addsubsf3.o _mulsf3.o _divsf3.o _cmpsf2.o _fixsfsi.o \
    _fixunssfsi.o _floatsisf.o _fixsfdi.o _fixunssfdi.o _floatdisf.o \
    _truncdfsf2.o _extendsfdf2.o _sqrtf.o)

if [ "$CONTAINER" = podman ]; then
    user="--userns=keep-id"
else
    user="-u $(id -u):$(id -g)"
fi
# xt-clang -O2 fails on caller.c ("ran out of registers"), hence -O1
# shellcheck disable=SC2086
"$CONTAINER" run --rm $user --security-opt label=disable \
    -v "$dir:$dir" -w "$dir" "$XT_IMAGE" sh -ec '
for s in callee caller arith; do
    xt-clang -O1 -ffp-contract=off -c -o ${s}_xt.o $s.c
done
run() { n=$1; shift; xt-clang -o $n.elf "$@" -lm; xt-run $n.elf > $n.out 2>&1; }
run abi_ref callee_xt.o caller_xt.o
run arith_cadence arith_xt.o
run arith_ref arith_xt.o lg/*.o
for o in '"$levels"'; do
    run abi_gcc_callee$o callee_gcc$o.o caller_xt.o
    run abi_gcc_caller$o callee_xt.o caller_gcc$o.o
    run abi_gcc$o callee_gcc$o.o caller_gcc$o.o
    run arith_gcc$o arith_gcc$o.o lg/*.o
    run loops$o loops_gcc$o.o lg/*.o
done
run hwfp hwfp_test_gcc.o hwfp_vec_gcc.o lg/*.o'

fail=0
check() {	# name, command
    if eval "$2"; then echo "PASS $1"; else echo "FAIL $1"; fail=1; fi
}
# the L. lines call the helpers directly, with this toolchain's convention:
# compare the rest with a build that uses Cadence's helpers
grep -v '^L\.' arith_cadence.out > cadence.nonL || true
for o in $levels; do
    for n in abi_gcc_callee abi_gcc_caller abi_gcc; do
        check "$n -$o" "cmp -s abi_ref.out $n$o.out"
    done
    check "arith -$o" "cmp -s arith_ref.out arith_gcc$o.out"
    grep -v '^L\.' "arith_gcc$o.out" > "gcc$o.nonL" || true
    check "arith -$o (Cadence runtime)" "cmp -s cadence.nonL gcc$o.nonL"
done
for o in O2 Os; do
    check "loops -$o" "cmp -s loopsO0.out loops$o.out"
done
check "div/sqrt correctly rounded" "grep -q '^inexact div/sqrt: 0$' arith_gccO2.out"
for op in add sub mul div neg f2i f2u i2f u2f f2ll f2ull ll2f ull2f f2d d2f sqrt; do
    check "libgcc $op" "[ \"\$(awk '\$1 == \"$op\" { print \$2 }' arith_gccO2.out)\" = \
        \"\$(awk '\$1 == \"L.$op\" { print \$2 }' arith_gccO2.out)\" ]"
done
check hwfp "grep -q '^hwfp: 0 bad$' hwfp.out"
if [ $fail -ne 0 ]; then
    for f in *.out; do echo "== $f"; cat "$f"; done
fi
exit $fail
