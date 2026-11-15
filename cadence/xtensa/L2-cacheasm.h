//
// L2-cacheasm.h - assembly language L2 cache management
//
// $Id: //depot/user/arnab/os_fusa_hw/Xtensa/OS/hal/cache_asm.S#6 $

// Copyright (c) 2018 Cadence Design Systems, Inc.
//
// Permission is hereby granted, free of charge, to any person obtaining
// a copy of this software and associated documentation files (the
// "Software"), to deal in the Software without restriction, including
// without limitation the rights to use, copy, modify, merge, publish,
// distribute, sublicense, and/or sell copies of the Software, and to
// permit persons to whom the Software is furnished to do so, subject to
// the following conditions:
//
// The above copyright notice and this permission notice shall be included
// in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
// EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
// MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
// IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
// CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
// TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
// SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

#ifndef L2_cacheasm_h
#define L2_cacheasm_h

#include <xtensa/config/core.h>
#include <xtensa/xtensa-versions.h>
#include <xtensa/L2-cc-regs.h>
#include <xtensa/hal.h>

//----------------------------------------------------------------------
//  L2 cache macros
//----------------------------------------------------------------------

#define L2CC_SM_BLOCK_SIZE (1 << (LOG_L2CC_SM_BLOCK_SIZE))
        .macro  L2_par_pre_all  tmp1, regaddr, size, savesize, smop
        #if XCHAL_HAVE_L2_CACHE && !XCHAL_DCACHE_IS_COHERENT
        movi  \regaddr, L2CC_SM_REGADDR // NOTE: assumes virtual=physical
        movi  \size, Xthal_L2cache_size
        l32i \size, \size, 0 //size is configureable need to read size from mem
        beqz \size, 6f // handle 0 cache size specially (otherwise loop 2^32)
        srli \size, \size, XCHAL_L2CACHE_LINEWIDTH + LOG_L2CC_SM_BLOCK_SIZE
        movi \tmp1, L2CC_SM_BLOCK_SIZE-1
        floop \size, innerloop
        s32i \tmp1, \regaddr, (\smop - L2CC_SM_BASE)
        addi.a \tmp1, \tmp1, XCHAL_L2CACHE_LINESIZE * L2CC_SM_BLOCK_SIZE
        floopend \size, innerloop
6:
        #endif /* XCHAL_HAVE_L2_CACHE */
        .endm

        .macro  L2_par_post_all tmp1, regaddr, size, savesize
        #if XCHAL_HAVE_L2_CACHE
        memw
        #endif /* XCHAL_HAVE_L2_CACHE */
        .endm

        //  L2 all-cache operation done in sequence after L1...

        .macro L2_seq_post_all  tmp1, tmp2, tmp3, regbase, smop
        #if XCHAL_HAVE_L2_CACHE && !XCHAL_DCACHE_IS_COHERENT
        memw
        movi  \regbase, L2CC_SM_REGADDR // NOTE: assumes virtual=physical
        movi  \tmp2, Xthal_L2cache_size
        l32i \tmp2, \tmp2, 0//size is configureable need to read size from mem
        beqz \tmp2, 5f // handle 0 cache size specially (otherwise loop 2^32)
        srli \tmp2, \tmp2, XCHAL_L2CACHE_LINEWIDTH + LOG_L2CC_SM_BLOCK_SIZE
        movi \tmp1, L2CC_SM_BLOCK_SIZE-1
        floop \tmp2, innerloop
        s32i \tmp1, \regbase, (\smop - L2CC_SM_BASE)
        addi.a \tmp1, \tmp1, XCHAL_L2CACHE_LINESIZE * L2CC_SM_BLOCK_SIZE
        floopend \tmp2, innerloop
        movi \regbase, XCHAL_L2_REGS_PADDR
        memw
4:      l32i \tmp1, \regbase, L2CC_REG_STATUS
        bbci.l \tmp1, L2CC_ST_WRITE_Q_EMPTY, 4b // loop until Write Q empty
5:
        #endif /* XCHAL_HAVE_L2_CACHE */
        .endm

        //  L2 region operation done in sequence after L1...

        //  Need to do a bit pre-L1 to capture pointer, size:
        .macro L2_seq_pre_region ptr, size, tptr, tsz
        #if XCHAL_HAVE_L2_CACHE && !XCHAL_DCACHE_IS_COHERENT
        beqz  \size, 3f // skip if size==0
        extui \tsz, \ptr, 0, XCHAL_L2CACHE_LINEWIDTH// part of address to truncate
        sub   \tptr, \ptr, \tsz // remove from address
        add   \tsz, \size, \tsz // add address truncation to size
        #endif /* XCHAL_HAVE_L2_CACHE */
        .endm

        .macro L2_seq_post_region tmp, regbase, tptr, tsz, smop
        #if XCHAL_HAVE_L2_CACHE && !XCHAL_DCACHE_IS_COHERENT
        movi  \regbase, L2CC_SM_REGADDR // NOTE: assumes virtual=physical
        addi \tsz, \tsz, -1 //
        srai \tsz, \tsz, XCHAL_L2CACHE_LINEWIDTH
        // tsz now holds the number of lines
        srai \tmp, \tsz, LOG_L2CC_SM_BLOCK_SIZE // # writes - 1 => tmp
        // Put the number of (lines-1) for the last write in \tsz
        extui \tsz, \tsz, 0, LOG_L2CC_SM_BLOCK_SIZE
        addi \tptr, \tptr, L2CC_SM_BLOCK_SIZE - 1

        loopgtz \tmp, 2f // Loop through writing L2CC_SM_BLOCK_SIZE lines each time ...
        s32i \tptr, \regbase, (\smop - L2CC_SM_BASE)
        addi.a \tptr, \tptr, L2CC_SM_BLOCK_SIZE * XCHAL_L2CACHE_LINESIZE

2: // pick up the left over lines here ...
        addi \tptr, \tptr, - (L2CC_SM_BLOCK_SIZE - 1)
        add \tmp, \tptr, \tsz
        s32i \tmp, \regbase, (\smop - L2CC_SM_BASE)
        movi \regbase, XCHAL_L2_REGS_PADDR
        memw
4:      l32i \tmp, \regbase, L2CC_REG_STATUS
        bbci.l \tmp, L2CC_ST_WRITE_Q_EMPTY, 4b // loop until Write Q empty
3:
        #endif /* XCHAL_HAVE_L2_CACHE */
        .endm

        //  L2 line operation done in sequence after L1...
        //  Note that there are corresponding 'C' macros defined in
        //  core-macros.h ... a change here probably requires a change
        //  there.
        .macro L2_seq_post_line ptr, tmp, regbase, tptr, smop
        #if XCHAL_HAVE_L2_CACHE && !XCHAL_DCACHE_IS_COHERENT
        memw
        movi  \regbase, L2CC_SM_REGADDR // NOTE: assumes virtual=physical
        movi \tmp, 0xffffffc0 // Mask off block size and reserved bits
        // note 0 in blocksize = 1 cache line
        and \tmp, \tmp, \ptr
        s32i \tmp, \regbase, (\smop - L2CC_SM_BASE)
        movi \regbase, XCHAL_L2_REGS_PADDR
        memw
4:      l32i \tmp, \regbase, L2CC_REG_STATUS
        bbci.l \tmp, L2CC_ST_WRITE_Q_EMPTY, 4b // loop until Write Q empty
        #endif /* XCHAL_HAVE_L2_CACHE */
        .endm


        //  L2 region operation done in parallel with L1...

        .macro L2_par_pre_region        ptr, size, savesize, \
                regbase, tptr, tsz, temp, smop
        #if XCHAL_HAVE_L2_CACHE && !XCHAL_DCACHE_IS_COHERENT
        beqz  \size, 3f // skip if size==0
        extui \tsz, \ptr, 0, XCHAL_L2CACHE_LINEWIDTH // part of address to truncate
        sub   \tptr, \ptr, \tsz // remove from address
        add   \tsz, \size, \tsz // add address truncation to size
        movi  \regbase, L2CC_SM_REGADDR // NOTE: assumes virtual=physical
        addi \tsz, \tsz, -1 //
        srai \tsz, \tsz, XCHAL_L2CACHE_LINEWIDTH
        // tsz now holds the number of lines - 1

        srai \temp, \tsz, LOG_L2CC_SM_BLOCK_SIZE // Put # writes - 1 in tmp ...
        // Put the number of (lines-1) for the last write in \tsz
        extui \tsz, \tsz, 0, LOG_L2CC_SM_BLOCK_SIZE
        // Loop through writing L2CC_SM_BLOCK_SIZE lines each time ...
        loopgtz \temp, 2f
        addi \temp, \tptr, L2CC_SM_BLOCK_SIZE - 1
        s32i \temp, \regbase, (\smop - L2CC_SM_BASE)
        addi \tptr, \tptr, L2CC_SM_BLOCK_SIZE * XCHAL_L2CACHE_LINESIZE

2: // pick up the left over lines here ...
        add \temp, \tptr, \tsz
        s32i \temp, \regbase, (\smop - L2CC_SM_BASE)
        #endif /* XCHAL_HAVE_L2_CACHE */
        .endm

        //  L2 line operation done in parallel with L1...
        //  Note that there are corresponding 'C' macros defined in
        //  core-macros.h ... a change here probably requires a change
        //  there.
        .macro L2_par_pre_line  ptr, savesize, regbase, tptr, smop
        #if XCHAL_HAVE_L2_CACHE && !XCHAL_DCACHE_IS_COHERENT
        movi  \regbase, L2CC_SM_REGADDR // NOTE: assumes virtual=physical
        movi \tptr, 0xffffffc0 // mask and set blk size = 1
        and \tptr, \tptr, \ptr
        s32i \tptr, \regbase, (\smop - L2CC_SM_BASE)
        #endif
        .endm

        //  Complete either L2 operation done in parallel with L1...

        .macro L2_par_post      regbase, tmp, savesize
        #if XCHAL_HAVE_L2_CACHE && !XCHAL_DCACHE_IS_COHERENT
                memw
3:
        #endif /* XCHAL_HAVE_L2_CACHE */
        .endm
        .text

#endif
