#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 ea5jqp
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check the zero-overhead loops of Xtensa ELF files.

There is one set of LBEG/LEND/LCOUNT registers. Between a LOOP, LOOPNEZ or
LOOPGTZ and its loop end, nothing may run a zero-overhead loop of its own:
no call (it may loop; the outer loop would then stop after one iteration)
and no other loop instruction. This finds such loops in compiled code
(compiler bugs) and in hand-written assembly.

A hardware loop loops back only when execution falls through, sequentially,
into its end address. So a call or an inner loop is a problem only if some
path after it falls through into the outer loop's end; paths that return,
call a function that never returns (abort, exit, ...), jump out of the
outer loop or branch to its end leave it, and are fine (GCC puts such error
and exit paths inside the loop's address range). Never-returning functions
are the usual C library ones, those marked noreturn in the debug
information, and any given with --noreturn.

    tests/check-hwloops.py [--noreturn NAME]... FILE.elf...
                                    exit status 1 if any loop breaks it

Only code inside function symbols is checked: literal data in .text decodes
as random instructions. OBJDUMP/READELF override the tools (default: this
repository's x-tools, else xtensa-venus-elf-* in PATH).
"""
import os
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
XT = os.path.join(HERE, "..", "x-tools", "xtensa-venus-elf", "bin", "xtensa-venus-elf-")


def tool(env, name):
    if os.environ.get(env):
        return os.environ[env]
    if os.path.exists(XT + name):
        return XT + name
    return shutil.which("xtensa-venus-elf-" + name) or sys.exit("no %s found" % name)


def run(*cmd, check=True):
    """A tool's output (symbol names may not be UTF-8)."""
    return subprocess.run(cmd, capture_output=True, text=True, errors="replace",
                          check=check).stdout


OBJDUMP = tool("OBJDUMP", "objdump")
READELF = tool("READELF", "readelf")

NORETURN = {"abort", "exit", "_exit", "_Exit", "quick_exit", "__assert_func",
            "__assert_fail", "longjmp", "siglongjmp", "_longjmp", "__stack_chk_fail",
            "__builtin_trap", "__cxa_throw", "__cxa_rethrow", "_Unwind_Resume"}

LOOP = re.compile(r"\b(loop|loopnez|loopgtz)\s+a\d+,\s*([0-9a-f]+)\b")
CALL = re.compile(r"\b(call0|call4|call8|call12|callx0|callx4|callx8|callx12)\b"
                  r"(?:\s+[0-9a-f]+\s+<([^>+]+)[^>]*>)?")
INSN = re.compile(r"^\s*([0-9a-f]+):\s+(.*)$")


def functions(elf):
    """(start, end, name) of the function symbols with a size."""
    out = run(READELF, "-sW", elf)
    funcs = []
    for line in out.splitlines():
        f = line.split()
        if len(f) >= 8 and f[3] == "FUNC" and f[2].isdigit() and int(f[2]) > 0:
            start = int(f[1], 16)
            funcs.append((start, start + int(f[2]), f[7]))
    return sorted(funcs)


def noreturn_from_debug_info(elf):
    """Names of the subprograms with DW_AT_noreturn (needs -g)."""
    out = run(READELF, "--debug-dump=info", elf, check=False)
    names, name, noret = set(), None, False
    for line in out.splitlines():
        if "Abbrev Number" in line:
            if noret and name:
                names.add(name)
            name = None
            noret = False if "DW_TAG_subprogram" in line else None
        elif noret is not None:
            if "DW_AT_name" in line:
                name = line.rsplit(":", 1)[-1].strip()
            elif "DW_AT_noreturn" in line:
                noret = True
    if noret and name:
        names.add(name)
    return names


def instructions(elf):
    """(address, text) of every disassembled instruction or FLIX bundle."""
    out = run(OBJDUMP, "-d", "--no-show-raw-insn", elf)
    for line in out.splitlines():
        m = INSN.match(line)
        if m:
            yield int(m.group(1), 16), m.group(2).split("#")[0]


JUMP = re.compile(r"^\s*j\s+([0-9a-f]+)\b")
RET = re.compile(r"^\s*(retw|retw\.n|ret|ret\.n|rfe|rfi)\b")
BRANCH = re.compile(r"^\s*(b[a-z0-9.]*)\s.*?\b([0-9a-f]+)\s+<")
JX = re.compile(r"^\s*jx\b")


def falls_into_end(insns, index, i, start, end, noreturn):
    """Whether some path from instruction I (its position in INSNS) falls
    through into END, the outer loop's end, while still inside [START, END).
    Inner loops loop back from their end to their start."""
    todo, seen, inner = [i], set(), {}
    while todo:
        k = todo.pop()
        if k in seen or k >= len(insns):
            continue
        seen.add(k)
        a, t = insns[k]
        if not start <= a < end:
            continue                       # left the outer loop
        nxt = k + 1
        succ = []
        call = CALL.search(t)
        j, br, lp = JUMP.match(t), BRANCH.match(t), LOOP.search(t)
        if RET.match(t) or (call and call.group(2) in noreturn):
            continue
        if JX.match(t):
            return True                    # unknown target: assume the worst
        if j:
            succ.append(index.get(int(j.group(1), 16)))
        else:
            if br:
                succ.append(index.get(int(br.group(2), 16)))
            if lp:
                lend = int(lp.group(2), 16)
                if lend in index:
                    inner[lend] = nxt      # its end loops back to its body
            if nxt < len(insns):
                if insns[nxt][0] == end:
                    return True            # falls through into the outer end
                succ.append(nxt)
                if insns[nxt][0] in inner:
                    succ.append(inner[insns[nxt][0]])
        todo += [x for x in succ if x is not None]
    return False


def check(elf, noreturn):
    noreturn = noreturn | noreturn_from_debug_info(elf)
    funcs = functions(elf)
    insns = list(instructions(elf))
    index = {a: k for k, (a, _) in enumerate(insns)}
    problems = []
    fi = 0
    for idx, (addr, text) in enumerate(insns):
        while fi < len(funcs) and funcs[fi][1] <= addr:
            fi += 1
        if fi >= len(funcs) or not funcs[fi][0] <= addr < funcs[fi][1]:
            continue
        m = LOOP.search(text)
        if not m:
            continue
        start, end, name = funcs[fi]
        lend = int(m.group(2), 16)
        if not addr < lend <= end:
            continue  # not a real loop (data decoded as code)
        for k in range(idx + 1, len(insns)):
            a, t = insns[k]
            if a >= lend:
                break
            what = CALL.search(t)
            if what and what.group(2) in noreturn:
                continue  # never comes back into the loop
            what = what or LOOP.search(t)
            if not what:
                continue
            after = k + 1 if CALL.search(t) else k
            if not falls_into_end(insns, index, after, addr + 1, lend, noreturn):
                continue  # every path leaves the outer loop
            if what:
                problems.append("%s: %s+0x%x: %s at 0x%x inside the loop at 0x%x..0x%x"
                                % (elf, name, addr - start, what.group(1), a, addr, lend))
    return problems


def main():
    args, noreturn = sys.argv[1:], set(NORETURN)
    while args[:1] == ["--noreturn"] and len(args) > 1:
        noreturn.add(args[1])
        args = args[2:]
    if not args:
        sys.exit(__doc__)
    problems = []
    for elf in args:
        problems += check(elf, noreturn)
    for p in problems:
        print(p)
    print("%d file(s), %d problem(s)" % (len(args), len(problems)))
    sys.exit(1 if problems else 0)


if __name__ == "__main__":
    main()
