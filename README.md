# xtensa-gcc-venus

GNU toolchain for the Xtensa HiFi4 DSP core `venus_hifi4` of the ListenAI CSK6
(GCC 14.2, binutils 2.43.1, newlib 4.5; target `xtensa-venus-elf`), plus the
runtime pieces needed to build bare-metal and XOS code without Cadence's tools.

## Build

```sh
./build.sh          # podman; CONTAINER=docker to use docker
```

The toolchain ends up in `x-tools/xtensa-venus-elf/`.

## Use

- Compile with `-mlongcalls -isystem compat -isystem cadence` (`compat` first).
- Link with `-nostdlib`, your linker script, `libxthal`, `-lc -lgcc`, and the
  newlib system calls (`_sbrk`, `_write`, `_exit`, ...).
- `libxthal` (Cadence HAL): `include(cmake/xthal.cmake)` with
  `XTENSA_GCC_SUPPORT` set to this directory.

Floating point:

- `float` is compiled to the core's FPU (HiFi4 Vector FPU, used as a scalar FPU on
  the AE_DR registers `aed0`..`aed15`). GCC defines `__XTENSA_HIFI_VFPU__`.
  `double` is software.
- Calling convention: Cadence's (xt-clang). `float` and `_Complex float` are passed
  in `aed0`..`aed15` and returned in `aed0` (and `aed1`). The named arguments of a
  variadic function are passed in AR registers. Structs go in AR registers. Code
  built with GCC and with xt-clang can call each other. Objects from earlier
  soft-float builds of this toolchain that pass or return floats must be rebuilt.
- The FPU is coprocessor 1. Without an RTOS, set CPENABLE bit 1 before running any
  float code. XOS enables it lazily per thread (thread stacks need
  `XCHAL_TOTAL_SA_SIZE` extra). Interrupt handlers must not use floats: XOS doesn't
  save the FPU around interrupts. These rules are the same as with xt-clang.
- `sqrtf` is inlined (correctly rounded). At `-Os` GCC still calls it unless
  `-fno-math-errno` is given: inlining with the errno check is size-gated in GCC.
- GCC contracts `a * b + c` into `madd.s` (`-ffp-contract=fast`, GCC's default for
  GNU C); xt-clang doesn't. Use `-ffp-contract=off` for identical results.

Limits:

- No HiFi4 intrinsics in C, and no vectorization for the HiFi4 SIMD. The assembler
  knows the HiFi4 and FLIX instructions, so such code can be written in assembly
  (or use `hwfp`, below).
- Windowed ABI.

## hwfp

FPU helpers: `hwfp/include/hwfp.h` (scalar `hwfp_madd`, `hwfp_recip`, `hwfp_div`,
`hwfp_tanh`, `hwfp_sigmoid`, ...) and 2-way SIMD array functions (`hwfp_vdot`,
`hwfp_vaxpy`, `hwfp_vmul`, `hwfp_vadd`, `hwfp_vtanh`, `hwfp_vsigmoid`, `hwfp_vglu`).
GCC builds get the array functions in SIMD assembly, which GCC can't generate itself.
The scalar helpers are plain C (inline assembly with older soft-float builds).
CMake: `include(cmake/hwfp.cmake)`, link `hwfp`.

Measured at 300 MHz with the soft-float GCC (cycles per element): dot product 1.7
(soft float 113), tanh 14 (soft float 2,365), max error 6e-5. Thread context only (see
the FPU rules above). Arrays 8-byte aligned.

## Tests

`tests/fpu/run.sh` checks the FPU support in Cadence's instruction set simulator. It
needs a container image with Cadence's tools for the core (xt-clang, xt-run;
`XT_IMAGE`, default `localhost/hifi4-dsp-env:test`). It runs:

- `abi`: calls in both directions between GCC and xt-clang code. Covers floats,
  complex floats, structs, variadic functions, stack overflow of arguments and
  callbacks. The output must match an all-xt-clang build.
- `loops`: loop shapes with trip counts -1 to 1000; `-Os` and `-O2` must match `-O0`.
  At `-Os` most of these are zero-overhead loops entered with `loopnez`.
- `arith`: float operations, conversions and the libgcc helpers over 4,000 operands
  (specials included). Results must be bit-identical to xt-clang's build, and
  division and square root correctly rounded.

## Contents

| Path | What | License |
|---|---|---|
| `overlay/` | Core description for binutils and GCC, from the core's configuration overlay | `xtensa-modules.c`: MIT; `xtensa-config.h`: GPL-2.0-or-later |
| `cadence/xtensa/` | Cadence runtime headers (HAL, XOS, core config) | MIT (notice in each file) |
| `cadence/hal-src/` | Cadence HAL sources | MIT (notice in each file) |
| `compat/` | Replacements for the TIE intrinsic headers and two Cadence headers that can't be redistributed | GPL-3.0-or-later |
| `patches/gcc/` | GCC changes: HiFi4 FPU support | GPL-3.0-or-later |
| `tests/` | FPU tests | GPL-3.0-or-later |
| `hwfp/` | FPU helpers | GPL-3.0-or-later; tanh/sigmoid from Opus, BSD-3-Clause (`LICENSES/BSD-3-Clause-Opus.txt`) |
| `build.sh`, `defconfig`, `Containerfile`, `cmake/` | Build files | GPL-3.0-or-later |

Changed from Cadence's originals: `cadence/xtensa/config/system.h` selects newlib
as the C library.

## License

Copyright (C) 2026 ea5jqp. GPL-3.0-or-later (`LICENSE`) except where noted above; license texts in
`LICENSES/`.
