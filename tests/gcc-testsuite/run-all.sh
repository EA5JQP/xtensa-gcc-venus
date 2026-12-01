#!/bin/sh
# SPDX-FileCopyrightText: 2026 ea5jqp
# SPDX-License-Identifier: GPL-3.0-or-later
#
# The GCC C testsuite parts that matter for this port, split into chunks
# (explicit lists of test files, round-robin) run in parallel with run.sh,
# merged into OUTDIR/gcc.sum.
#
#   tests/gcc-testsuite/run-all.sh TREE OUTDIR [JOBS]
set -eu
here=$(cd "$(dirname "$0")" && pwd)
tree=$(cd "$1" && pwd); out=$2; jobs=${3:-7}
mkdir -p "$out"; out=$(cd "$out" && pwd)
ts=$tree/work/xtensa-venus-elf/src/gcc/gcc/testsuite

# EXP DIR PARTS: PARTS chunks of the tests of EXP in DIR
split() {
    (cd "$ts/$2" && LC_ALL=C ls -- *.c 2>/dev/null) |
        awk -v e="$1" -v n="$3" '
            { l[NR % n] = l[NR % n] " " $0 }
            END { for (i = 0; i < n; i++) if (l[i] != "") print e "=" substr(l[i], 2) }'
}
{
    split execute.exp gcc.c-torture/execute 7
    echo ieee.exp
    echo builtins.exp
    split dg-torture.exp gcc.dg/torture 7
    split compile.exp gcc.c-torture/compile 3
    echo xtensa.exp
    split dg.exp gcc.dg 4
} > "$out/chunks"
# site.exp once, before the parallel runs (see run.sh)
"$here"/run.sh "$tree" --prepare
# one line per chunk: number, then the runtest argument
awk '{ print NR "\t" $0 }' "$out/chunks" |
    xargs -P "$jobs" -L 1 -d '\n' sh -c '
        n=${3%%	*}; arg=${3#*	}
        "$0"/run.sh "$1" "$2/chunk$n" "$arg" > /dev/null' "$here" "$tree" "$out"
python3 "$tree/work/xtensa-venus-elf/src/gcc/contrib/dg-extract-results.py" \
    "$out"/chunk*/gcc.sum > "$out/gcc.sum"
grep -A12 '=== gcc Summary ===' "$out/gcc.sum"
# Every program built: no call or loop that could break a zero-overhead loop
echo
n=$(find "$out" -name '*.elf' | wc -l)
find "$out" -name '*.elf' -print0 | xargs -0 -r -n 500 "$here"/../check-hwloops.py |
    awk -v n="$n" '/problem\(s\)$/ { f += $1; p += $3; next } { print }
         END { printf "check-hwloops: %d of %d programs checked, %d problems\n", f, n, p
               exit p > 0 || f != n }'
