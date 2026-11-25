# SPDX-FileCopyrightText: 2026 ea5jqp
# SPDX-License-Identifier: GPL-3.0-or-later
# libxthal for the GNU toolchain: Cadence's Xtensa HAL (xthal_* functions:
# cache maintenance, cache attributes, window spill, interrupt constants),
# rebuilt from its MIT-licensed sources in ${XTENSA_GCC_SUPPORT}/cadence/hal-src.
# With xt-clang the toolchain's prebuilt libhal.a is used instead.
#
# Cadence builds one object per function: each "split" source holds many
# functions under #if defined(__SPLIT__<name>). A two-line wrapper per name
# (#define + #include) reproduces that, so -gc-sections can drop what is unused
# and every function keeps its own section.

set(_hal_src ${XTENSA_GCC_SUPPORT}/cadence/hal-src)
set(_hal_gen ${CMAKE_BINARY_DIR}/xthal)

# Split sources (the "certified" set of Cadence's Makefile.src; the MPU ones
# are left out: this core has no MPU).
set(_hal_split state_asm.S state.c miscellaneous.S cache_asm.S const.c
    hugerange_cache.S cache_attr.S)
# Plain sources
set(_hal_plain windowspill_asm.S mp_asm.S misc.c attribute.c clock.S memcopy.S)

set(_hal_files)
foreach(src ${_hal_split})
    file(STRINGS ${_hal_src}/${src} _lines REGEX "__SPLIT__[A-Za-z0-9_]+")
    string(REGEX MATCHALL "__SPLIT__[A-Za-z0-9_]+" _tags "${_lines}")
    list(REMOVE_DUPLICATES _tags)
    get_filename_component(_base ${src} NAME_WE)
    get_filename_component(_ext ${src} EXT)
    foreach(tag ${_tags})
        string(REPLACE "__SPLIT__" "" _name ${tag})
        set(_wrapper ${_hal_gen}/${_base}--${_name}${_ext})
        set(_text "#define __SPLIT__${_name}\n#include \"${_hal_src}/${src}\"\n")
        if(EXISTS ${_wrapper})
            file(READ ${_wrapper} _old)
        else()
            set(_old "")
        endif()
        if(NOT _old STREQUAL _text)
            file(WRITE ${_wrapper} "${_text}")
        endif()
        list(APPEND _hal_files ${_wrapper})
    endforeach()
endforeach()
foreach(src ${_hal_plain})
    list(APPEND _hal_files ${_hal_src}/${src})
endforeach()

add_library(xthal STATIC ${_hal_files})
target_include_directories(xthal PRIVATE ${_hal_src})
target_compile_options(xthal PRIVATE -O2)
