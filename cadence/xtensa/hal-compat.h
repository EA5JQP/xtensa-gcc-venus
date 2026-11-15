/*
   xtensa/hal-compat.h -- contains definition of legacy (non-certified)
   HAL interface.

   All definitions in this header file are independent of any specific
   Xtensa processor configuration.  Thus software (eg. OS, application,
   etc) can include this header file and be compiled into configuration-
   independent objects that can be distributed and eventually linked
   to the HAL library (libhal.a) to create a configuration-specific
   final executable.

   Copyright (c) 1999-2018 Cadence Design Systems, Inc.

   Permission is hereby granted, free of charge, to any person obtaining
   a copy of this software and associated documentation files (the
   "Software"), to deal in the Software without restriction, including
   without limitation the rights to use, copy, modify, merge, publish,
   distribute, sublicense, and/or sell copies of the Software, and to
   permit persons to whom the Software is furnished to do so, subject to
   the following conditions:

   The above copyright notice and this permission notice shall be included
   in all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
   EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
   MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
   IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
   CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
   TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
   SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
*/

#ifndef XTENSA_HAL_COMPAT_H
#define XTENSA_HAL_COMPAT_H

#ifndef HAL_H_
#error "Do not include this file directly.  Include <xtensa/hal.h>."
#endif

/*  API only available for backward compatibility, not available
    for safety-enabled configs. */

#if !XCHAL_HAVE_FUNC_SAFETY

/* parasoft-begin-suppress ALL "This file not MISRA checked." */

/* Asynchronous cacheop return codes */
#define XTHAL_ASYNC_BUSY 1
#define XTHAL_ASYNC_RANGE 2


#if !defined(_ASMLANGUAGE) && !defined(__ASSEMBLER__)

#ifdef __cplusplus
extern "C" {
#endif

/****************************************************************************
	    Definitions Useful for Any Code, USER or PRIVILEGED
 ****************************************************************************/

 /*----------------------------------------------------------------------
                        Optional/Custom Processor State
  ----------------------------------------------------------------------*/

/* space for processor state */
extern const uint32_t Xthal_extra_size;
extern const uint32_t Xthal_extra_align;
extern const uint32_t Xthal_all_extra_size;
extern const uint32_t Xthal_all_extra_align;

/* the number of TIE coprocessors contiguous from zero (for Tor2) */
extern const uint32_t Xthal_num_coprocessors;

/* actual number of coprocessors */
extern const uint8_t Xthal_cp_num;
/* index of highest numbered coprocessor, plus one */
extern const uint8_t Xthal_cp_max;
/* bitmask of which coprocessors are present */
extern const uint32_t  Xthal_cp_mask;

/* versions specific to each coprocessor id */
extern void xthal_save_cp0(void *base);
extern void xthal_save_cp1(void *base);
extern void xthal_save_cp2(void *base);
extern void xthal_save_cp3(void *base);
extern void xthal_save_cp4(void *base);
extern void xthal_save_cp5(void *base);
extern void xthal_save_cp6(void *base);
extern void xthal_save_cp7(void *base);
extern void xthal_restore_cp0(void *base);
extern void xthal_restore_cp1(void *base);
extern void xthal_restore_cp2(void *base);
extern void xthal_restore_cp3(void *base);
extern void xthal_restore_cp4(void *base);
extern void xthal_restore_cp5(void *base);
extern void xthal_restore_cp6(void *base);
extern void xthal_restore_cp7(void *base);
/* pointers to each of the functions above */
extern void* Xthal_cpregs_save_fn[XTHAL_MAX_CPS];
extern void* Xthal_cpregs_restore_fn[XTHAL_MAX_CPS];
/* similarly for non-windowed ABI (may be same or different) */
extern void* Xthal_cpregs_save_nw_fn[XTHAL_MAX_CPS];
extern void* Xthal_cpregs_restore_nw_fn[XTHAL_MAX_CPS];






/*----------------------------------------------------------------------
                                Cache
  ----------------------------------------------------------------------*/

/* number of cache sets in log2(lines per way) */
extern const uint8_t Xthal_icache_setwidth;
extern const uint8_t Xthal_dcache_setwidth;
/* cache set associativity (number of ways) */
extern const uint32_t  Xthal_icache_ways;
extern const uint32_t  Xthal_dcache_ways;

/* size of the cache lines in log2(bytes) */
extern const uint8_t Xthal_icache_linewidth;
extern const uint8_t Xthal_dcache_linewidth;

/* size of the cache lines in bytes (2^linewidth) */
extern const uint16_t Xthal_icache_linesize;
extern const uint16_t Xthal_dcache_linesize;

/* size of the caches in bytes (ways * 2^(linewidth + setwidth)) */
extern const uint32_t  Xthal_icache_size;
extern const uint32_t  Xthal_dcache_size;

/* cache features */
extern const uint8_t Xthal_icache_line_lockable;
extern const uint8_t Xthal_dcache_line_lockable;
extern const uint8_t Xthal_dcache_is_writeback;

/* Asynchronous cacheop return codes */
#define XTHAL_ASYNC_BUSY 1
#define XTHAL_ASYNC_RANGE 2

/* asynchronous L2-only */
extern void xthal_async_L2_prefetch(void*, uint32_t);
extern void xthal_async_L2_prefetch_end();
extern int32_t xthal_async_L2_region_lock(void*, uint32_t size);
extern int32_t xthal_async_L2_region_unlock(void*, uint32_t size);
extern int32_t xthal_async_L2_all_unlock();
extern void xthal_async_L2_wait();
extern void xthal_async_L2_prefetch_wait();
extern int32_t xthal_L2_repartition(uint32_t ram_frac, uint32_t cache_frac);

/* asynchronous dcache operations (L1 + L2) */
extern int32_t xthal_async_dcache_region_writeback(void*, uint32_t size);
extern int32_t xthal_async_dcache_region_writeback_inv(void*, uint32_t size);
extern int32_t xthal_async_dcache_region_invalidate(void*, uint32_t size);
extern int32_t xthal_async_dcache_all_writeback();
extern int32_t xthal_async_dcache_all_writeback_inv();
extern int32_t xthal_async_dcache_all_invalidate();
extern void xthal_async_dcache_wait();
extern void xthal_async_dcache_abort();
extern int32_t xthal_async_dcache_busy();

/* L2 specific synchronous functions */
extern void xthal_L2_line_lock(void*);
extern void xthal_L2_line_unlock(void*);
extern void xthal_L2_region_lock(void*, uint32_t);
extern void xthal_L2_region_unlock(void*, uint32_t);
extern void xthal_L2_all_unlock();

extern uint32_t Xthal_L2cache_size;
extern uint32_t Xthal_L2ram_size;


extern int xthal_L2ram_ecc_enable();
extern int xthal_L2ram_init();
extern int32_t xthal_L2ram_base(uint32_t*);




/*----------------------------------------------------------------------
                                Debug
  ----------------------------------------------------------------------*/

/*  Number of instruction and data break registers:  */
extern const int32_t Xthal_num_ibreak;
extern const int32_t Xthal_num_dbreak;

/*  1 if debug option configured, 0 if not:  */
extern const int32_t Xthal_debug_configured;
extern const uint8_t Xthal_byte0_format_lengths[];
extern const uint8_t Xthal_op0_format_lengths[];

/*----------------------------------------------------------------------
                                Disassembler
  ----------------------------------------------------------------------*/

/*  Max expected size of the return buffer for a disassembled instruction (hint only):  */
#define XTHAL_DISASM_BUFSIZE    80

/*  Disassembly option bits for selecting what to return:  */
#define XTHAL_DISASM_OPT_ADDR   0x0001  /* display address */
#define XTHAL_DISASM_OPT_OPHEX  0x0002  /* display opcode bytes in hex */
#define XTHAL_DISASM_OPT_OPCODE 0x0004  /* display opcode name (mnemonic) */
#define XTHAL_DISASM_OPT_PARMS  0x0008  /* display parameters */
#define XTHAL_DISASM_OPT_ALL    0x0FFF  /* display everything */

/* routine to get a string for the disassembled instruction */
extern int32_t xthal_disassemble( uint8_t *instr_buf, void *tgt_addr,
                                  char *buffer, uint32_t buflen, uint32_t options );

/* routine to get the size of the next instruction. Returns 0 for
   illegal instruction */
extern int32_t xthal_disassemble_size( uint8_t *instr_buf );




 
/****************************************************************************
    Definitions Useful for PRIVILEGED (Supervisory or Non-Virtualized) Code
 ****************************************************************************/

/*----------------------------------------------------------------------
                             Cache
 -----------------------------------------------------------------------*/


/* coherency (low-level -- not normally called directly) */
extern void xthal_cache_coherence_on( void );
extern void xthal_cache_coherence_off( void );
/* coherency (high-level) */
extern void xthal_cache_coherence_optin( void );
extern void xthal_cache_coherence_optout( void );

extern int32_t xthal_run_cores(uint32_t);


/*----------------------------------------------------------------------
                         Local Memory ECC/Parity
  ----------------------------------------------------------------------*/

/*  Inject memory errors; flags is bit combination of XTHAL_MEMEP_F_xxx:  */
extern void xthal_memep_inject_error(void *addr, int32_t size, uint32_t flags);



/*----------------------------------------------------------------------
                         Memory Management Unit
  ----------------------------------------------------------------------*/
/*
   For backward compatibility we retain the following inconsistenly named
   constants. Do not use them as they may be removed in a future release.
 */
#define XCHAL_SUCCESS XTHAL_SUCCESS
#define XCHAL_ADDRESS_MISALIGNED XTHAL_ADDRESS_MISALIGNED
#define XCHAL_INEXACT XTHAL_INEXACT
#define XCHAL_INVALID_ADDRESS XTHAL_INVALID_ADDRESS
#define XCHAL_UNSUPPORTED_ON_THIS_ARCH XTHAL_UNSUPPORTED
#define XCHAL_NO_PAGES_MAPPED XTHAL_NO_REGIONS_COVERED


/*  Convert between virtual and physical addresses (through static maps only)
 *  WARNING: these two functions may go away in a future release;
 *  don't depend on them!
*/
extern int32_t  xthal_static_v2p( uint32_t vaddr, uint32_t *paddrp );
extern int32_t  xthal_static_p2v( uint32_t paddr, uint32_t *vaddrp, uint32_t cached );

extern int32_t xthal_set_region_translation(const void* vaddr, const void* paddr,
                  uint32_t size, uint32_t cattr, uint32_t flags);
extern int32_t xthal_v2p(void *vaddr, void **paddr, uint32_t *way, uint32_t *cattr);
extern int32_t xthal_invalidate_region(void *vaddr);

extern int32_t xthal_set_region_translation_raw(const void *vaddr, const void *paddr, uint32_t cattr);

/*------------------------------------------------------------------------
        MPU (Memory Protection Unit)
-------------------------------------------------------------------------*/

/*
 * This function is intended as an MPU specific version of
 * xthal_set_region_attributes(). xthal_set_region_attributes() calls
 * this function for MPU configurations.
 *
 * This function sets the attributes for the region [vaddr, vaddr+size)
 * in the MPU.
 *
 * Depending on the state of the MPU this function will require from
 * 0 to 3 unused MPU entries.
 *
 * This function typically will move, add, and subtract entries from
 * the MPU map during execution, so that the resulting map may
 * be quite different than when the function was called.
 *
 * This function does make the following guarantees:
 *    1) The MPU access map remains in a valid state at all times
 *       during its execution.
 *    2) At all points during (and after) completion the memoryType
 *       and accessRights remain the same for all addresses
 *       that are not in the range [vaddr, vaddr+size).
 *    3) If XTHAL_SUCCESS is returned, then the range
 *       [vaddr, vaddr+size) will have the accessRights and memoryType
 *       specified.
 *    4) The CACHEADRDIS register will be set to enable caching any 512MB region 
 *       that is overlapped by an MPU region with a cacheable memory type.
 *       Caching will be disabled if none of the 512 MB region is cacheable.
 *
 * The accessRights parameter should be either a 4-bit value corresponding
 * to an MPU access mode (as defined by the XTHAL_AR_.. constants), or
 * XTHAL_MPU_USE_EXISTING_ACCESS_RIGHTS.
 *
 * The memoryType parameter should be either a bit-wise or-ing of XTHAL_MEM_..
 * constants that represent a valid MPU memoryType, a 9-bit MPU memoryType
 * value, or XTHAL_MPU_USE_EXISTING_MEMORY_TYPE.
 *
 * In addition to the error codes that xthal_set_region_attribute()
 * returns, this function can also return: XTHAL_BAD_ACCESS_RIGHTS
 * (if the access rights bits map to an unsupported combination), or
 * XTHAL_OUT_OF_MAP_ENTRIES (if there are not enough unused MPU entries)
 *
 * If this function is called with an invalid MPU map, then this function
 * will return one of the codes that is returned by xthal_check_map().
 *
 * The flag, XTHAL_CAFLAG_EXPAND, is not supported
 *
 */


/* The functions and constants below here have been deprecated.*/
#define XTHAL_MEM_NON_CACHED                     XTHAL_MEM_NON_CACHEABLE
#define XTHAL_MEM_NON_SHARED                     XTHAL_MEM_NON_SHAREABLE
#define XTHAL_MEM_INNER_SHARED                   XTHAL_MEM_INNER_SHAREABLE
#define XTHAL_MEM_OUTER_SHARED                   XTHAL_MEM_OUTER_SHAREABLE
#define XTHAL_MEM_SYSTEM_SHARED                  XTHAL_MEM_SYSTEM_SHAREABLE
#define XTHAL_MEM_SW_SHAREABLE 0

#define xthal_is_cached(memoryType) (xthal_is_cacheable((memoryType)))
extern int32_t xthal_read_background_map(struct xthal_MPU_entry* bg_map);

/* end deprecated functions and constants */



/*----------------------------------------------------------------------
                                Interrupts
  ----------------------------------------------------------------------*/

#define xthal_get_intread       xthal_get_interrupt     /* backward compatibility */



/*----------------------------------------------------------------------
                                Debug
  ----------------------------------------------------------------------*/

/*  Set (plant) and remove software breakpoint, both synchronizing cache:  */
extern uint32_t xthal_set_soft_break(void *addr);
extern void     xthal_remove_soft_break(void *addr, uint32_t inst);



/*----------------------------------------------------------------------
                Virtual interrupt prioritization (DEPRECATED)
  ----------------------------------------------------------------------*/

/*  Convert between interrupt levels (as per PS.INTLEVEL) and virtual interrupt priorities:  */
extern uint32_t xthal_vpri_to_intlevel(uint32_t vpri);
extern uint32_t xthal_intlevel_to_vpri(uint32_t level);

/*  Enables/disables given set (mask) of interrupts; returns previous enabled-mask of all ints:  */
/*  These functions are deprecated. Use xthal_interrupt_enable and xthal_interrupt_disable instead.  */
extern uint32_t xthal_int_enable(uint32_t mask);
extern uint32_t xthal_int_disable(uint32_t mask);

/*  Set/get virtual priority of an interrupt:  */
extern int32_t  xthal_set_int_vpri(int32_t intnum, int32_t vpri);
extern int32_t  xthal_get_int_vpri(int32_t intnum);

/*  Set/get interrupt lockout level for exclusive access to virtual priority data structures:  */
extern void     xthal_set_vpri_locklevel(uint32_t level);
extern uint32_t xthal_get_vpri_locklevel(void);

/*  Set/get current virtual interrupt priority:  */
extern uint32_t xthal_set_vpri(uint32_t vpri);
extern uint32_t xthal_get_vpri(void);
extern uint32_t xthal_set_vpri_intlevel(uint32_t level);
extern uint32_t xthal_set_vpri_lock(void);


/*----------------------------------------------------------------------
        Generic Interrupt Trampolining Support (DEPRECATED)
  ----------------------------------------------------------------------*/

typedef void (XtHalVoidFunc)(void);

/*  Bitmask of interrupts currently trampolining down:  */
extern uint32_t Xthal_tram_pending;
/*
 *  Bitmask of which interrupts currently trampolining down synchronously are
 *  actually enabled; this bitmask is necessary because INTENABLE cannot hold
 *  that state (sync-trampolining interrupts must be kept disabled while
 *  trampolining);  in the current implementation, any bit set here is not set
 *  in INTENABLE, and vice-versa; once a sync-trampoline is handled (at level
 *  one), its enable bit must be moved from here to INTENABLE:
 */
extern uint32_t Xthal_tram_enabled;

/*  Bitmask of interrupts configured for sync trampolining:  */
extern uint32_t Xthal_tram_sync;

/*  Trampoline support functions:  */
extern uint32_t  xthal_tram_pending_to_service( void );
extern void      xthal_tram_done( uint32_t serviced_mask );
extern int32_t   xthal_tram_set_sync( int32_t intnum, int32_t sync );
extern XtHalVoidFunc* xthal_set_tram_trigger_func( XtHalVoidFunc *trigger_fn );


#ifdef __cplusplus
}
#endif

#endif /* !Assembly */

#endif /* !XCHAL_HAVE_FUNC_SAFETY */

#endif /* XTENSA_HAL_COMPAT_H */
