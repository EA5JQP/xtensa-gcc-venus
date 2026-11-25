#!/bin/sh
# SPDX-FileCopyrightText: 2026 ea5jqp
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Build the toolchain into x-tools/xtensa-venus-elf (about 20 min).
# Needs podman (or CONTAINER=docker) and network access for the sources.
set -eu
cd "$(dirname "$0")"
CONTAINER=${CONTAINER:-podman}

# crosstool-NG overlay: a tarball whose files sit where each source tree
# expects them (GCC, binutils; newlib also needs the core configuration).
stage=$(mktemp -d)
trap 'rm -rf "$stage"' EXIT
mkdir -p "$stage/binutils/bfd" "$stage/binutils/include" "$stage/gcc/include"
cp overlay/binutils/xtensa-modules.c "$stage/binutils/bfd/"
cp overlay/binutils/xtensa-config.h "$stage/binutils/include/"
cp overlay/gcc/xtensa-config.h "$stage/gcc/include/"
for d in libc/sys/xtensa/include libc/machine/xtensa/include libc/include; do
    mkdir -p "$stage/newlib/newlib/$d/xtensa/config"
    cp cadence/xtensa/config/*.h "$stage/newlib/newlib/$d/xtensa/config/"
    # newlib must see the core as GCC does: GCC doesn't use this core's FPU
    # (soft float), so newlib must not rely on it either (e.g. its sqrtf).
    sed -i -E 's/^(#define[[:space:]]+XCHAL_HAVE_(FP|USER_SPFPU)[A-Z_]*[[:space:]]+)1/\10/' \
        "$stage/newlib/newlib/$d/xtensa/config/core-isa.h"
done
chmod -R u+w "$stage"
mkdir -p work/overlay src
tar czf work/overlay/xtensa_venus_hifi4.tar.gz -C "$stage" .

$CONTAINER build -t xtensa-gcc-build -f Containerfile .
$CONTAINER run --rm --userns=keep-id --security-opt label=disable \
    -v "$PWD:/work" -w /work xtensa-gcc-build \
    sh -c 'DEFCONFIG=defconfig ct-ng defconfig && ct-ng build.$(nproc)'
