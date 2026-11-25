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

Limits:

- No HiFi4 intrinsics in C. The assembler knows the HiFi4 and FLIX
  instructions, so such code can be written in assembly.
- Software floating point: the FPU works on the HiFi4 AE_DR registers, which GCC can't
  allocate. Use it through `hwfp` (below) or your own assembly; it is ~15x faster than
  soft float for multiply-add.

## hwfp

FPU helpers for GCC builds: `hwfp/include/hwfp.h` (scalar `hwfp_madd`, `hwfp_recip`,
`hwfp_div`, `hwfp_tanh`, `hwfp_sigmoid`, ...) and 2-way SIMD array functions
(`hwfp_vdot`, `hwfp_vaxpy`, `hwfp_vmul`, `hwfp_vadd`, `hwfp_vtanh`, `hwfp_vsigmoid`,
`hwfp_vglu`). CMake: `include(cmake/hwfp.cmake)`, link `hwfp`.

Measured at 300 MHz (cycles per element): dot product 1.7 (soft float 113), tanh 14
(soft float 2,365), max error 6e-5. Thread context only; the FPU is coprocessor 1, so
without an RTOS set CPENABLE bit 1 first. Arrays 8-byte aligned.
- Windowed ABI.

## Contents

| Path | What | License |
|---|---|---|
| `overlay/` | Core description for binutils and GCC, from the core's configuration overlay | `xtensa-modules.c`: MIT; `xtensa-config.h`: GPL-2.0-or-later |
| `cadence/xtensa/` | Cadence runtime headers (HAL, XOS, core config) | MIT (notice in each file) |
| `cadence/hal-src/` | Cadence HAL sources | MIT (notice in each file) |
| `compat/` | Replacements for the TIE intrinsic headers and two Cadence headers that can't be redistributed | GPL-3.0-or-later |
| `hwfp/` | FPU helpers | GPL-3.0-or-later; tanh/sigmoid from Opus, BSD-3-Clause (`LICENSES/BSD-3-Clause-Opus.txt`) |
| `build.sh`, `defconfig`, `Containerfile`, `cmake/` | Build files | GPL-3.0-or-later |

Changed from Cadence's originals: `cadence/xtensa/config/system.h` selects newlib
as the C library.

## License

Copyright (C) 2026 ea5jqp. GPL-3.0-or-later (`LICENSE`) except where noted above; license texts in
`LICENSES/`.
