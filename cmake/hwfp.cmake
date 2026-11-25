# SPDX-FileCopyrightText: 2026 ea5jqp
# SPDX-License-Identifier: GPL-3.0-or-later
# libhwfp: floating point on the HiFi4 FPU (hwfp/include/hwfp.h). GCC builds
# get the SIMD assembly, other compilers the portable C version.
# Use: include(${XTENSA_GCC_SUPPORT}/cmake/hwfp.cmake), then link `hwfp`.

set(_hwfp ${XTENSA_GCC_SUPPORT}/hwfp)
if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
    add_library(hwfp STATIC ${_hwfp}/src/hwfp_vec.S)
else()
    add_library(hwfp STATIC ${_hwfp}/src/hwfp_vec.c)
endif()
target_include_directories(hwfp PUBLIC ${_hwfp}/include)
