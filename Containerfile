# SPDX-FileCopyrightText: 2026 ea5jqp
# SPDX-License-Identifier: GPL-3.0-or-later
# Build environment for crosstool-NG (used by build.sh).
FROM docker.io/library/ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update -y && apt-get install -y --no-install-recommends \
      autoconf automake bison bzip2 ca-certificates cmake file flex g++ gawk gcc \
      git gperf help2man libncurses-dev libtool-bin make meson ninja-build patch \
      python3 python3-dev rsync texinfo unzip wget xz-utils \
    && rm -rf /var/lib/apt/lists/*

ARG CTNG_VERSION=crosstool-ng-1.27.0
RUN git clone --depth 1 --branch ${CTNG_VERSION} https://github.com/crosstool-ng/crosstool-ng /opt/ctng-src \
    && cd /opt/ctng-src && ./bootstrap && ./configure --prefix=/opt/ctng && make -j"$(nproc)" && make install \
    && rm -rf /opt/ctng-src
ENV PATH=/opt/ctng/bin:$PATH
