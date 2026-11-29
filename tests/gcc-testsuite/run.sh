#!/bin/sh
# SPDX-FileCopyrightText: 2026 ea5jqp
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Run part of the GCC testsuite for xtensa-venus-elf in Cadence's simulator.
#
#   tests/gcc-testsuite/run.sh TREE OUTDIR RUNTEST-ARGS...
#   e.g. run.sh . /tmp/t1 execute.exp=2000*
#
# TREE: a checkout of this repository with a finished ./build.sh (its build
# tree is used: gcc/xgcc, libgcc.a, the testsuite sources). OUTDIR gets
# gcc.sum and gcc.log. Image: xtensa-gcc-test (Containerfile here; needs
# Cadence's tools for the core, XT_IMAGE).
set -eu
here=$(cd "$(dirname "$0")" && pwd)
tree=$(cd "$1" && pwd); out=$2; shift 2
mkdir -p "$out"
out=$(cd "$out" && pwd)
build=/work/work/xtensa-venus-elf/build/build-cc-gcc-final/gcc
newlib=/work/x-tools/xtensa-venus-elf/xtensa-venus-elf
# The build tree's site.exp names the target (xtensa-venus-elf). Without it
# DejaGnu would test for the host: every result would be wrong. It is made by
# "make site.exp" in the gcc build directory (reconfiguring removes it).
[ -f "$tree${build#/work}/site.exp" ] || {
    echo "No site.exp in the build tree: run 'make site.exp' in ${build#/work/}" >&2
    exit 1; }
podman run --rm --userns=keep-id --security-opt label=disable \
    -v "$tree:/work" -v "$here:/harness:ro" -v "$out:/out" -w /out \
    -e XGCC="$build/xgcc -B$build/ -isystem $newlib/include" \
    -e NEWLIB="$newlib" -e LD=/work/x-tools/xtensa-venus-elf/bin/xtensa-venus-elf-ld \
    -e SIM_RT=/out/sim-rt.o -e XT_CORE=/opt/hifi4/RI-2021.7-linux/venus_hifi4/xtensa-elf \
    -e DEJAGNU=/harness/site.exp \
    xtensa-gcc-test sh -c '
set -e
cp '"$build"'/site.exp site.exp
# temporary files and executables in OUTDIR (one per run)
echo "set tmpdir /out" >> site.exp
$XGCC -mlongcalls -O2 -c -o sim-rt.o /harness/sim-rt.c
runtest --tool gcc --srcdir /work/work/xtensa-venus-elf/src/gcc/gcc/testsuite \
    --target_board=xtensa-sim GCC_UNDER_TEST=/harness/xgcc-xtsim "$@" >/dev/null 2>&1 || true
tail -12 gcc.sum' sh "$@"
