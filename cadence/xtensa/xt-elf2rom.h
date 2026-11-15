/*
 * Copyright (c) 2020 Cadence Design Systems. ALL RIGHTS RESERVED.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#ifndef XT_ELF2ROM_H
#define XT_ELF2ROM_H

#include <stdint.h>


/*-----------------------------------------------------------------------------

    The packed ROM image layout is as follows:

    --------------------------------------------
    | File Header (16 bytes)                   |
    --------------------------------------------
    | Segment Table (array of 20-byte entries) |
    --------------------------------------------
    | Segment Data                             |
    --------------------------------------------

    The file header layout is:

    --------------------------------------------
    | Signature (4 bytes) 'X' 'B' 'I' 'N'      |
    --------------------------------------------
    | Image Flags (uint32_t)                   |
    --------------------------------------------
    | File size in bytes (including header)    |
    --------------------------------------------
    | Entry Point Address (uint32_t)           |
    --------------------------------------------

    The segment table entry layout is:

    ---------------------------------------------------------
    | Segment offset from start of file in bytes (uint32_t) |
    ---------------------------------------------------------
    | Destination address in memory (uint32_t)              |
    ---------------------------------------------------------
    | Size of segment in file, in bytes (uint32_t)          |
    ---------------------------------------------------------
    | Size of segment in memory, in bytes (uint32_t)        |
    ---------------------------------------------------------
    | Segment flags (uint32_t)                              |
    ---------------------------------------------------------

    The last entry in the segment table will have XT_ROM_SEG_FLAG_LAST set in
    the flags field, to indicate the end of the table. Segment data follows
    immediately. The other flag bits are copied from the ELF segment information.

    BSS segments will have file size zero and memory size nonzero, indicating
    that nothing needs to be copied from the file into memory.

    There is no endian handling at present, the assumption is that both host
    and target systems are little endian.

-----------------------------------------------------------------------------*/


#ifdef __cplusplus
extern "C" {
#endif

/* 4-byte signature to indicate valid Xtensa packed file. */
uint8_t xt_rom_file_sig[4] = {0x58, 0x42, 0x49, 0x4e};

/* ELF segment entry in segment table. */
typedef struct xt_elf_seg_entry {
    uint32_t file_offset;   /* Offset from start of file in bytes  */
    uint32_t dst_address;   /* Destination address in memory       */
    uint32_t file_size;     /* Size of segment in file, in bytes   */
    uint32_t mem_size;      /* Size of segment in memory, in bytes */
    uint32_t seg_flags;     /* Segment flags                       */
} xt_elf_seg_entry;

/* Xtensa ROM file header. */
typedef struct xt_rom_img_hdr {
    uint8_t  signature[4];  /* 4-byte signature    */
    uint32_t img_flags;     /* Image flags         */
    uint32_t img_size;      /* File size in bytes  */
    uint32_t entry_addr;    /* Entry point address */
} xt_rom_img_hdr;


/* Header flags. */
#define XT_ROM_HDR_FLAG_BE      0x80000001U  /* Set if big-endian */

/* Segment flags. */
#define XT_ROM_SEG_FLAG_LAST    0x80000000U  /* Set if last segment */


#ifdef __cplusplus
}
#endif

#endif /* XT_ELF2ROM_H */

