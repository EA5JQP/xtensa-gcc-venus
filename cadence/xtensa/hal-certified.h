/*
   xtensa/hal.h -- contains a definition of the Core HAL interface

   All definitions in this header file are independent of any specific
   Xtensa processor configuration.  Thus software (eg. OS, application,
   etc) can include this header file and be compiled into configuration-
   independent objects that can be distributed and eventually linked
   to the HAL library (libhal.a) to create a configuration-specific
   final executable.

   Certain definitions, however, are release/version-specific -- such as
   the XTHAL_RELEASE_xxx macros (or additions made in later versions).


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

#ifndef XTENSA_HAL_CERTIFIED_H
#define XTENSA_HAL_CERTIFIED_H

#if !defined(_ASMLANGUAGE) && !defined(_NOCLANGUAGE) && !defined(__ASSEMBLER__)
#include <stddef.h>
#endif
#include <xtensa/xtensa-types.h>


/****************************************************************************
	    Definitions Useful for Any Code, USER or PRIVILEGED
 ****************************************************************************/


/*----------------------------------------------------------------------
	   Constant Definitions  (shared with assembly)
  ----------------------------------------------------------------------*/

/*
 *  Software (Xtensa Tools) version information.  Not configuration-specific!
 *
 *  NOTE:  "release" is a misnomer here, these are really product "version"
 *	numbers.  A "release" is a collection of product versions
 *	made available at once (together) to customers.
 *	In the past, release and version names all matched in T####.# form,
 *	making the distinction irrelevant.  This is no longer the case.
 */
#define XTHAL_RELEASE_MAJOR	14000
#define XTHAL_RELEASE_MINOR	7
#define XTHAL_RELEASE_MICRO	0
#define XTHAL_RELEASE_VERSION	1407000
#define XTHAL_RELEASE_NAME	"14.07"
#define XTHAL_REL_14	1
#define XTHAL_REL_14_07	1

/*  HAL version numbers (these names are for backward compatibility):  */
#define XTHAL_MAJOR_REV		XTHAL_RELEASE_MAJOR
#define XTHAL_MINOR_REV		XTHAL_RELEASE_MINOR
/*
 *  A bit of software release/version history on values of XTHAL_{MAJOR,MINOR}_REV:
 *
 *	SW Version	MAJOR	MINOR	MICRO	VERSION	Comment
 *	=======		=====	=====	=====	=======	=======
 *	T1015.n		n/a	n/a	n/a	n/a	(HAL not yet available)
 *	T1020.n		0	>= 1	n/a	 >= 1	Early releases
 *	T1030.n		0	>= 1	n/a	 >= 1	Early releases
 *	T1040.n		1040	n	n/a	 1040nn	Full CHAL available from T1040.2
 *	T1050.n		1050	n	n/a	 1050nn	.
 *	6.0.n		6000	n	n/a	 6000nn	Xtensa Tools v6   (RA-200x.n)
 *	7.0.n		7000	n	n/a	 7000nn	Xtensa Tools v7   (RB-200x.n)
 *	7.1.n		7010	n	n/a	 7010nn	Xtensa Tools v7.1 (RB-200x.(n+2))
 *	8.0.n		8000	n	n/a	 8000nn	Xtensa Tools v8   (RC-20xx.n)
 *	9.0.n		9000	n	n/a	 9000nn	Xtensa Tools v9   (RD-201x.n)
 *	10.0.n		10000	n	n/a	10000nn	Xtensa Tools v10  (RE-201x.n)
 *	11.0.n		11000	n	n/a	11000nn	Xtensa Tools v11  (RF-201x.n)
 *	12.0.n		12000	n	n/a	12000nn	Xtensa Tools v12  (RG-201x.n)
 *	13.0.n		13000	n	n/a	13000nn	Xtensa Tools v13  (RH-201x.n)
 *	14.n[.s]	14000	n	s	14nnspp	Xtensa Tools v14  (RI-201x.n[.s])
 *
 *  (p = patch number, visible only where patched)
 *
 *  Note:  there is a distinction between the software version with
 *  which something is compiled (accessible using XTHAL_RELEASE_* macros)
 *  and the software version with which the HAL library was compiled
 *  (accessible using Xthal_release_* global variables).  This
 *  distinction is particularly relevant for vendors that distribute
 *  configuration-independent binaries (eg. an OS), where their customer
 *  might link it with a HAL of a different Xtensa software version.
 *  In this case, it may be appropriate for the OS to verify at run-time
 *  whether XTHAL_RELEASE_* and Xthal_release_* are compatible.
 *  [Guidelines as to which version is compatible with which are not
 *  currently provided explicitly, but might be inferred from reading
 *  OSKit documentation for all releases -- compatibility is also highly
 *  dependent on which HAL features are used.  Each version is usually
 *  backward compatible, with very few exceptions if any.]
 */

/*  Version comparison operators (among major/minor pairs):  */
#define XTHAL_REL_GE(maja,mina, majb,minb)	((maja) > (majb) || \
						 ((maja) == (majb) && (mina) >= (minb)))
#define XTHAL_REL_GT(maja,mina, majb,minb)	((maja) > (majb) || \
						 ((maja) == (majb) && (mina) > (minb)))
#define XTHAL_REL_LE(maja,mina, majb,minb)	((maja) < (majb) || \
						 ((maja) == (majb) && (mina) <= (minb)))
#define XTHAL_REL_LT(maja,mina, majb,minb)	((maja) < (majb) || \
						 ((maja) == (majb) && (mina) < (minb)))
#define XTHAL_REL_EQ(maja,mina, majb,minb)	((maja) == (majb) && (mina) == (minb))

/*  Fuzzy (3-way) logic operators:  */
#define XTHAL_MAYBE		-1	/* 0=NO, 1=YES, -1=MAYBE */
#define XTHAL_FUZZY_AND(a,b)	(((a)==0 || (b)==0) ? 0 : ((a)==1 && (b)==1) ? 1 : XTHAL_MAYBE)
#define XTHAL_FUZZY_OR(a,b)	(((a)==1 || (b)==1) ? 1 : ((a)==0 && (b)==0) ? 0 : XTHAL_MAYBE)
#define XTHAL_FUZZY_NOT(a)	(((a)==0 || (a)==1) ? (1-(a)) : XTHAL_MAYBE)


/*
 *  Architectural limit, independent of configuration:
 */
#define XTHAL_MAX_CPS		8	/* max number of coprocessors (0..7) */

/*  Misc:  */
#define XTHAL_LITTLEENDIAN		0
#define XTHAL_BIGENDIAN			1



#if !defined(_ASMLANGUAGE) && !defined(_NOCLANGUAGE) && !defined(__ASSEMBLER__)
#ifdef __cplusplus
extern "C" {
#endif

/*----------------------------------------------------------------------
			Optional/Custom Processor State
  ----------------------------------------------------------------------*/

/* save & restore the extra processor state */
extern void xthal_save_extra(void *base);
extern void xthal_restore_extra(void *base);

extern void xthal_save_cpregs(void *base, int32_t cpid);
extern void xthal_restore_cpregs(void *base, int32_t cpid);

/* space for processor state */
extern const uint32_t Xthal_cpregs_size[XTHAL_MAX_CPS];
extern const uint32_t Xthal_cpregs_align[XTHAL_MAX_CPS];

/* coprocessor names */
extern const char * const Xthal_cp_names[XTHAL_MAX_CPS];


/* initialize the extra processor */
extern void xthal_init_mem_extra(void *address);
/* initialize the TIE coprocessor */
extern void xthal_init_mem_cp(void *mem, int32_t cpid);

/*----------------------------------------------------------------------
                        Internal Memories
  ----------------------------------------------------------------------*/

extern const uint8_t Xthal_num_instrom;
extern const uint8_t Xthal_num_instram;
extern const uint8_t Xthal_num_datarom;
extern const uint8_t Xthal_num_dataram;
extern const uint8_t Xthal_num_xlmi;

/*  Each of the following arrays contains at least one entry,
 *  or as many entries as needed if more than one:  */
extern const uint32_t  Xthal_instrom_vaddr[];
extern const uint32_t  Xthal_instrom_paddr[];
extern const uint32_t  Xthal_instrom_size [];
extern const uint32_t  Xthal_instram_vaddr[];
extern const uint32_t  Xthal_instram_paddr[];
extern const uint32_t  Xthal_instram_size [];
extern const uint32_t  Xthal_datarom_vaddr[];
extern const uint32_t  Xthal_datarom_paddr[];
extern const uint32_t  Xthal_datarom_size [];
extern const uint32_t  Xthal_dataram_vaddr[];
extern const uint32_t  Xthal_dataram_paddr[];
extern const uint32_t  Xthal_dataram_size [];
extern const uint32_t  Xthal_xlmi_vaddr[];
extern const uint32_t  Xthal_xlmi_paddr[];
extern const uint32_t  Xthal_xlmi_size [];


/*----------------------------------------------------------------------
   				Cache
  ----------------------------------------------------------------------*/

/* cache region operations*/
extern void xthal_icache_region_invalidate( void *addr, uint32_t size );
extern void xthal_dcache_region_invalidate( void *addr, uint32_t size );
extern void xthal_dcache_region_writeback( void *addr, uint32_t size );
extern void xthal_dcache_region_writeback_inv( void *addr, uint32_t size );

/* L1 only cache region operations */
extern void xthal_dcache_L1_region_invalidate( void *addr, uint32_t size );
    // parasoft-begin-suppress MISRA2012-RULE-5_1 "consistent function naming"
extern void xthal_dcache_L1_region_writeback( void *addr, uint32_t size );
extern void xthal_dcache_L1_region_writeback_inv( void *addr, uint32_t size );
    // parasoft-end-suppress MISRA2012-RULE-5_1 "consistent function naming"
    
/* get/set number of icache ways enabled */
extern uint32_t xthal_icache_get_ways(void);
extern void         xthal_icache_set_ways(uint32_t ways);
/* get/set number of dcache ways enabled */
extern uint32_t xthal_dcache_get_ways(void);
extern void         xthal_dcache_set_ways(uint32_t ways);

/*
 *  Cache prefetch control.
 *  The parameter to xthal_set_cache_prefetch() contains both
 *  a PREFCTL register value and a mask of which bits to actually modify.
 *  This allows easily combining field macros (below) by ORing,
 *  leaving unspecified fields unmodified.
 *
 *  For backward compatibility with the older version of this routine
 *  (that took 15-bit value and mask in a 32-bit parameter, for pre-RF
 *  cores with only the lower 15 bits of PREFCTL defined), the 32-bit
 *  value and mask are staggered as follows in a 64-bit parameter:
 *	param[63:48] are PREFCTL[31:16]		if param[31] is set
 *	param[47:32] are mask[31:16]		if param[31] is set
 *	param[31]    is set if mask is used, 0 if not
 *	param[31:16] are mask[15:0]		if param[31] is set
 *	param[31:16] are PREFCTL[31:16]		if param[31] is clear
 *	param[15:0]  are PREFCTL[15:0]
 *
 *  Limitation:  PREFCTL register bit 31 cannot be set without masking,
 *  and bit 15 must always be set when using masking, so it is hoped that
 *  these two bits will remain reserved, read-as-zero in PREFCTL.
 */
#define XTHAL_PREFETCH_ENABLE		-1	/* enable inst+data prefetch */
#define XTHAL_PREFETCH_DISABLE		0xFFFF0000 /* disab inst+data prefetch*/
#define XTHAL_DCACHE_PREFETCH(n)	(0x800F0000+((n)&0xF))   /* data-side */
#define XTHAL_DCACHE_PREFETCH_OFF	XTHAL_DCACHE_PREFETCH(0) /* disable */
#define XTHAL_DCACHE_PREFETCH_LOW	XTHAL_DCACHE_PREFETCH(4) /* less aggr.*/
#define XTHAL_DCACHE_PREFETCH_MEDIUM	XTHAL_DCACHE_PREFETCH(5) /* mid aggr. */
#define XTHAL_DCACHE_PREFETCH_HIGH	XTHAL_DCACHE_PREFETCH(8) /* more aggr.*/
#define XTHAL_DCACHE_PREFETCH_L1_OFF	0x90000000	/* to prefetch buffers*/
#define XTHAL_DCACHE_PREFETCH_L1	0x90001000	/* direct to L1 dcache*/
#define XTHAL_ICACHE_PREFETCH(n)	(0x80F00000+(((n)&0xF)<<4)) /* i-side */
#define XTHAL_ICACHE_PREFETCH_OFF	XTHAL_ICACHE_PREFETCH(0) /* disable */
#define XTHAL_ICACHE_PREFETCH_LOW	XTHAL_ICACHE_PREFETCH(4) /* less aggr.*/
#define XTHAL_ICACHE_PREFETCH_MEDIUM	XTHAL_ICACHE_PREFETCH(5) /* mid aggr. */
#define XTHAL_ICACHE_PREFETCH_HIGH	XTHAL_ICACHE_PREFETCH(8) /* more aggr.*/
#define XTHAL_ICACHE_PREFETCH_L1_OFF	0xA0000000	/* (not implemented) */
#define XTHAL_ICACHE_PREFETCH_L1	0xA0002000	/* (not implemented) */
#define I_XTHAL_PREFETCH_BLOCKS(n)	((n)<0?0:(n)<5?(n):(n)<15?((n)>>1)+2:9)
#define XTHAL_PREFETCH_BLOCKS(n)	(0x0000000F80000000ULL + \
					    (((uint64_t)I_XTHAL_PREFETCH_BLOCKS(n))<<48))

extern int32_t  xthal_get_cache_prefetch( void );
extern int32_t  xthal_set_cache_prefetch_long( uint64_t arg );
/*  Only use the new extended function from now on:  */
#define xthal_set_cache_prefetch	xthal_set_cache_prefetch_long
#define xthal_set_cache_prefetch_nw	xthal_set_cache_prefetch_long_nw


/*----------------------------------------------------------------------
			Instruction/Data RAM/ROM Access
  ----------------------------------------------------------------------*/

extern void* xthal_memcpy(void *dst, const void *src, uint32_t len);
extern int32_t xthal_memcpy_s(void* dest, uint32_t destsz, const void* src, uint32_t count);
extern void* xthal_bcopy(const void *src, void *dst, uint32_t len);


/*----------------------------------------------------------------------
                           MP Synchronization
  ----------------------------------------------------------------------*/

extern int32_t xthal_compare_and_set(int32_t *addr, int32_t test_val, int32_t set_val);


/*----------------------------------------------------------------------
                                Register Windows
  ----------------------------------------------------------------------*/

/* number of registers in register window */
extern const uint32_t  Xthal_num_aregs;
extern const uint8_t   Xthal_num_aregs_log2;

/*----------------------------------------------------------------------
                                HAL
  ----------------------------------------------------------------------*/

/* Constant to be checked in build = (XTHAL_MAJOR_REV<<16)|XTHAL_MINOR_REV */
extern const uint32_t Xthal_rev_no;

/*----------------------------------------------------------------------
                         Memory Management Unit
  ----------------------------------------------------------------------*/

extern const uint8_t Xthal_have_spanning_way;
extern const uint8_t Xthal_have_identity_map;
extern const uint8_t Xthal_have_mimic_cacheattr;
extern const uint8_t Xthal_have_xlt_cacheattr;
extern const uint8_t Xthal_have_cacheattr;
extern const uint8_t Xthal_have_tlbs;

extern const uint8_t Xthal_mmu_asid_bits;               /* 0 .. 8 */
extern const uint8_t Xthal_mmu_asid_kernel;
extern const uint8_t Xthal_mmu_rings;           /* 1 .. 4 (perhaps 0 if no MMU and/or no protection?) */
extern const uint8_t Xthal_mmu_ring_bits;
extern const uint8_t Xthal_mmu_sr_bits;
extern const uint8_t Xthal_mmu_ca_bits;
extern const uint32_t  Xthal_mmu_max_pte_page_size;
extern const uint32_t  Xthal_mmu_min_pte_page_size;

extern const uint8_t Xthal_itlb_way_bits;
extern const uint8_t Xthal_itlb_ways;
extern const uint8_t Xthal_itlb_arf_ways;
extern const uint8_t Xthal_dtlb_way_bits;
extern const uint8_t Xthal_dtlb_ways;
extern const uint8_t Xthal_dtlb_arf_ways;

/*----------------------------------------------------------------------
                             Miscellaneous
  ----------------------------------------------------------------------*/

extern const uint32_t  Xthal_release_major;
extern const uint32_t  Xthal_release_minor;
extern const char * const  Xthal_release_name;
extern const char * const  Xthal_release_internal;
extern const uint8_t Xthal_memory_order;
extern const uint8_t Xthal_have_windowed;
extern const uint8_t Xthal_have_density;
extern const uint8_t Xthal_have_booleans;
extern const uint8_t Xthal_have_loops;
extern const uint8_t Xthal_have_nsa;
extern const uint8_t Xthal_have_minmax;
extern const uint8_t Xthal_have_sext;
extern const uint8_t Xthal_have_clamps;
extern const uint8_t Xthal_have_mac16;
extern const uint8_t Xthal_have_mul16;
extern const uint8_t Xthal_have_fp;
extern const uint8_t Xthal_have_speculation;
extern const uint8_t Xthal_have_threadptr;

extern const uint8_t Xthal_have_pif;
extern const uint16_t Xthal_num_writebuffer_entries;

extern const uint32_t  Xthal_build_unique_id;
/*  Version info for hardware targeted by software upgrades:  */
extern const uint32_t  Xthal_hw_configid0;
extern const uint32_t  Xthal_hw_configid1;
extern const uint32_t  Xthal_hw_release_major;
extern const uint32_t  Xthal_hw_release_minor;
extern const uint32_t  Xthal_hw_min_version_major;
extern const uint32_t  Xthal_hw_min_version_minor;
extern const uint32_t  Xthal_hw_max_version_major;
extern const uint32_t  Xthal_hw_max_version_minor;

extern const char * const  Xthal_hw_release_name;
extern const char * const  Xthal_hw_release_internal;

extern const uint8_t Xthal_have_prid;
extern const uint8_t Xthal_have_s32c1i;
extern const uint8_t Xthal_have_release_sync;
extern const uint8_t Xthal_have_exceptions;
extern const uint8_t Xthal_xea_version;
extern const uint8_t Xthal_have_interrupts;
extern const uint8_t Xthal_have_highlevel_interrupts;
extern const uint8_t Xthal_have_nmi;


#ifdef __cplusplus
}
#endif
#endif /*!_ASMLANGUAGE && !_NOCLANGUAGE && !__ASSEMBLER__ */





/****************************************************************************
    Definitions Useful for PRIVILEGED (Supervisory or Non-Virtualized) Code
 ****************************************************************************/


#ifndef XTENSA_HAL_NON_PRIVILEGED_ONLY

/*----------------------------------------------------------------------
	   Constant Definitions  (shared with assembly)
  ----------------------------------------------------------------------*/

/*
 *  Architectural limits, independent of configuration.
 *  Note that these are ISA-defined limits, not micro-architecture implementation
 *  limits enforced by the Xtensa Processor Generator (which may be stricter than
 *  these below).
 */
#define XTHAL_MAX_INTERRUPTS	32	/* max number of interrupts (0..31) */
#define XTHAL_MAX_INTLEVELS	16	/* max number of interrupt levels (0..15) */
					/* (as of T1040, implementation limit is 7: 0..6) */
#define XTHAL_MAX_TIMERS	4	/* max number of timers (CCOMPARE0..CCOMPARE3) */
					/* (as of T1040, implementation limit is 3: 0..2) */

/*  Interrupt types:  */
#define XTHAL_INTTYPE_UNCONFIGURED	0
#define XTHAL_INTTYPE_SOFTWARE		1
#define XTHAL_INTTYPE_EXTERN_EDGE	2
#define XTHAL_INTTYPE_EXTERN_LEVEL	3
#define XTHAL_INTTYPE_TIMER		4
#define XTHAL_INTTYPE_NMI		5
#define XTHAL_INTTYPE_WRITE_ERROR	6
#define XTHAL_INTTYPE_DBG_REQUEST	7
#define XTHAL_INTTYPE_BREAKIN		8
#define XTHAL_INTTYPE_TRAX		9
#define XTHAL_INTTYPE_PROFILING		10
#define XTHAL_INTTYPE_IDMA_DONE		11
#define XTHAL_INTTYPE_IDMA_ERR		12
#define XTHAL_INTTYPE_GS_ERR		13
#define XTHAL_INTTYPE_SG_ERR		14	/* backward compatibility name - deprecated */
#define XTHAL_INTTYPE_L2_ERR		15
#define XTHAL_INTTYPE_L2_STATUS		16
#define XTHAL_INTTYPE_COR_ECC_ERR	17
#define XTHAL_INTTYPE_ETIE		18
#define XTHAL_INTTYPE_WWDT              19
#define XTHAL_INTTYPE_FXLK              20
#define XTHAL_MAX_INTTYPES		21	/* number of interrupt types */

/*  Timer related:  */
#define XTHAL_TIMER_UNCONFIGURED	-1	/* Xthal_timer_interrupt[] value for non-existent timers */
#define XTHAL_TIMER_UNASSIGNED	XTHAL_TIMER_UNCONFIGURED	/* (for backwards compatibility only) */

/*  Local Memory ECC/Parity:  */
#define XTHAL_MEMEP_PARITY	1
#define XTHAL_MEMEP_ECC		2
/*  Flags parameter to xthal_memep_inject_error():  */
#define XTHAL_MEMEP_F_LOCAL		0	/* local memory (default) */
#define XTHAL_MEMEP_F_DCACHE_DATA	4	/* data cache data */
#define XTHAL_MEMEP_F_DCACHE_TAG	5	/* data cache tag */
#define XTHAL_MEMEP_F_ICACHE_DATA	6	/* instruction cache data */
#define XTHAL_MEMEP_F_ICACHE_TAG	7	/* instruction cache tag */
#define XTHAL_MEMEP_F_CORRECTABLE	16	/* inject correctable error
						   (default is non-corr.) */


/*  Access Mode bits (tentative):  */	/* bit abbr unit short_name       PPC equ - Description */
#define XTHAL_AMB_EXCEPTION	0	/* 001 E EX fls: EXception        none
					   exception on any access (aka "illegal") */
#define XTHAL_AMB_HITCACHE	1	/* 002 C CH fls: use Cache on Hit ~(I CI)
					   [or H HC]  way from tag match;
					   [or U UC] (ISA: same except Isolate case) */
#define XTHAL_AMB_ALLOCATE	2	/* 004 A AL fl?: ALlocate         none
					   [or F FI fill] refill cache on miss, way from LRU
					   (ISA: Read/Write Miss Refill) */
#define XTHAL_AMB_WRITETHRU	3	/* 008 W WT --s: WriteThrough     W WT
					   store immediately to memory (ISA: same) */
#define XTHAL_AMB_ISOLATE	4	/* 010 I IS fls: ISolate          none
					   use cache regardless of hit-vs-miss,
					   way from vaddr (ISA: use-cache-on-miss+hit) */
#define XTHAL_AMB_GUARD		5	/* 020 G GU ?l?: GUard            G *
					   non-speculative; spec/replay refs not permitted */
#define XTHAL_AMB_COHERENT	6	/* 040 M MC ?ls: Mem/MP Coherent  M
					   on read, other CPU/bus-master may need to supply data;
					   on write, maybe redirect to or flush other CPU dirty line; etc */
#if 0
#define XTHAL_AMB_BUFFERABLE	x	/* 000 B BU --s: BUfferable       ?
					   write response may return earlier than from final destination */
#define XTHAL_AMB_ORDERED	x	/* 000 O OR fls: ORdered          G *
					   mem accesses cannot be out of order */
#define XTHAL_AMB_FUSEWRITES	x	/* 000 F FW --s: FuseWrites       none
					   allow combining/merging/coalescing multiple writes
					   (to same datapath data unit) into one
					   (implied by writeback) */
#define XTHAL_AMB_TRUSTED	x	/* 000 T TR ?l?: TRusted          none
					   memory will not bus error (if it does,
					   handle as fatal imprecise interrupt) */
#define XTHAL_AMB_PREFETCH	x	/* 000 P PR fl?: PRefetch         none
					   on refill, read line+1 into prefetch buffers */
#define XTHAL_AMB_STREAM	x	/* 000 S ST ???: STreaming        none
					   access one of N stream buffers */
#endif /*0*/

#define XTHAL_AM_EXCEPTION	(1<<XTHAL_AMB_EXCEPTION)
#define XTHAL_AM_HITCACHE	(1<<XTHAL_AMB_HITCACHE)
#define XTHAL_AM_ALLOCATE	(1<<XTHAL_AMB_ALLOCATE)
#define XTHAL_AM_WRITETHRU	(1<<XTHAL_AMB_WRITETHRU)
#define XTHAL_AM_ISOLATE	(1<<XTHAL_AMB_ISOLATE)
#define XTHAL_AM_GUARD		(1<<XTHAL_AMB_GUARD)
#define XTHAL_AM_COHERENT	(1<<XTHAL_AMB_COHERENT)
#if 0
#define XTHAL_AM_BUFFERABLE	(1<<XTHAL_AMB_BUFFERABLE)
#define XTHAL_AM_ORDERED	(1<<XTHAL_AMB_ORDERED)
#define XTHAL_AM_FUSEWRITES	(1<<XTHAL_AMB_FUSEWRITES)
#define XTHAL_AM_TRUSTED	(1<<XTHAL_AMB_TRUSTED)
#define XTHAL_AM_PREFETCH	(1<<XTHAL_AMB_PREFETCH)
#define XTHAL_AM_STREAM		(1<<XTHAL_AMB_STREAM)
#endif /*0*/

/*
 *  Allowed Access Modes (bit combinations).
 *
 *  Columns are:
 *  "FOGIWACE"
 *	Access mode bits (see XTHAL_AMB_xxx above).
 *	<letter> = bit is set
 *	'-'      = bit is clear
 *	'.'      = bit is irrelevant / don't care, as follows:
 *			E=1 makes all others irrelevant
 *			W,F relevant only for stores
 *  "2345"
 *	Indicates which Xtensa releases support the corresponding
 *	access mode.  Releases for each character column are:
 *		2 = prior to T1020.2:   T1015 (V1.5), T1020.0, T1020.1
 *		3 = T1020.2 and later:  T1020.2+, T1030
 *		4 = T1040
 *		5 = T1050 (maybe), LX1, LX2, LX2.1
 *		7 = LX2.2
 *		8 = LX3, LX4
 *		9 = LX5
 *	And the character column contents are:
 *		<number> = supported by release(s)
 *		"." = unsupported by release(s)
 *		"?" = support unknown
 */
						/* foMGIWACE 2345789 */
/*  For instruction fetch:  */
#define XTHAL_FAM_EXCEPTION		0x001	/* ........E 2345789 exception */
/*efine XTHAL_FAM_ISOLATE*/	      /*0x012*/	/* .---I.-C- ....... isolate */
#define XTHAL_FAM_BYPASS		0x000	/* .----.--- 2345789 bypass */
/*efine XTHAL_FAM_NACACHED*/	      /*0x002*/	/* .----.-C- ....... cached no-allocate (frozen) */
#define XTHAL_FAM_CACHED		0x006	/* .----.AC- 2345789 cached */
/*  For data load:  */
#define XTHAL_LAM_EXCEPTION		0x001	/* ........E 2345789 exception */
#define XTHAL_LAM_ISOLATE		0x012	/* .---I.-C- 2345789 isolate */
#define XTHAL_LAM_BYPASS		0x000	/* .O---.--- 2...... bypass speculative */
#define XTHAL_LAM_BYPASSG		0x020	/* .O-G-.--- .345789 bypass guarded */
#define XTHAL_LAM_CACHED_NOALLOC	0x002	/* .O---.-C- 2345789 cached no-allocate speculative */
#define XTHAL_LAM_NACACHED		XTHAL_LAM_CACHED_NOALLOC
#define XTHAL_LAM_NACACHEDG		0x022	/* .O-G-.-C- .?..... cached no-allocate guarded */
#define XTHAL_LAM_CACHED		0x006	/* .----.AC- 2345789 cached speculative */
#define XTHAL_LAM_COHCACHED		0x046	/* .-M--.AC- ....*89 cached speculative MP-coherent */
/*  For data store:  */
#define XTHAL_SAM_EXCEPTION		0x001	/* ........E 2345789 exception */
#define XTHAL_SAM_ISOLATE		0x032	/* .--GI--C- 2345789 isolate */
#define XTHAL_SAM_BYPASS		0x028	/* -O-G-W--- 2345789 bypass */
#define XTHAL_SAM_WRITETHRU		0x02A	/* -O-G-W-C- 2345789 writethrough */
/*efine XTHAL_SAM_WRITETHRU_ALLOC*/   /*0x02E*/	/* -O-G-WAC- ....... writethrough allocate */
#define XTHAL_SAM_WRITEBACK		0x026	/* F--G--AC- ...5789 writeback */
#define XTHAL_SAM_WRITEBACK_NOALLOC	0x022	/* ?--G---C- .....89 writeback no-allocate */
#define XTHAL_SAM_COHWRITEBACK		0x066	/* F-MG--AC- ....*89 writeback MP-coherent */
/*  For PIF attributes:  */			/* -PIwrWCBUUUU ...9 */
#define XTHAL_PAM_BYPASS		0x000	/* xxx00000xxxx ...9 bypass non-bufferable */
#define XTHAL_PAM_BYPASS_BUF		0x010	/* xxx0000bxxxx ...9 bypass */
#define XTHAL_PAM_CACHED_NOALLOC	0x030	/* xxx0001bxxxx ...9 cached no-allocate */
#define XTHAL_PAM_WRITETHRU		0x0B0	/* xxx0101bxxxx ...9 writethrough (WT) */
#define XTHAL_PAM_WRITEBACK_NOALLOC	0x0F0	/* xxx0111bxxxx ...9 writeback no-alloc (WBNA) */
#define XTHAL_PAM_WRITEBACK		0x1F0	/* xxx1111bxxxx ...9 writeback (WB) */

/*----------------------------------------------------------------------
                         Memory Management Unit
  ----------------------------------------------------------------------*/

/* Return error codes for hal functions */

/* function successful, operation completed as expected */
#define XTHAL_SUCCESS                                    0 
/* XTHAL_CAFLAGS_NO_PARTIAL was specified, and no full region is 
 * covered by the address range. */
#define XTHAL_NO_REGIONS_COVERED                        -1
/* The XTHAL_CAFLAGS_EXACT flag was given, but no exact mapping is possible. */
#define XTHAL_INEXACT                                   -2 
/* The supplied address doesn't correspond to the start of a region. */
#define XTHAL_INVALID_ADDRESS                           -3
/* This functionality is not available on this architecture. */
#define XTHAL_UNSUPPORTED                               -4 
/* Translation failed because vaddr and paddr were not aligned. */
#define XTHAL_ADDRESS_MISALIGNED                        -5
/* There is mapping for the supplied address. */
#define XTHAL_NO_MAPPING                                -6 
/* The requested access rights are not supported */
#define XTHAL_BAD_ACCESS_RIGHTS                         -7
/* The requested memory type is not supported */
#define XTHAL_BAD_MEMORY_TYPE                           -8 
/* The entries supplied are not properly aligned to the MPU's background map. */
#define XTHAL_MAP_NOT_ALIGNED                           -9 
/* There are not enough MPU entries available to do the requested mapping. */
#define XTHAL_OUT_OF_ENTRIES                           -10 
/* The entries supplied are not properly ordered for the MPU. */
#define XTHAL_OUT_OF_ORDER_MAP                         -11 
/* an invalid argument such as a null pointer was supplied to the function */
#define XTHAL_INVALID                                  -12
/* specified region is of zero size, therefore no mapping is done. */
#define XTHAL_ZERO_SIZED_REGION                        -13
/* specified range wraps around '0' */
#define XTHAL_INVALID_ADDRESS_RANGE                    -14
/* Failed to update MPU because entries are locked */
#define XTHAL_MPU_LOCKED                               -15

/*------------------------------------------------------------------------
	MPU (Memory Protection Unit)
-------------------------------------------------------------------------*/

/*
 *  General notes on MPU (Memory Protection Unit):
 *  
 *  The MPU supports setting the access rights (read, write, execute) as 
 *  well as the memory type (cacheablity, ...)
 *  for regions of memory. The granularity can be as small as 32 bytes.
 *  (XCHAL_MPU_ALIGN specifies the granularity for any specific MPU config)
 *
 *  The MPU doesn't support mapping between virtual and physical addresses.
 *
 *  The MPU contains a fixed number of map changeable foreground map entries,
 *  and a background map which is fixed at configuration time.
 *
 *  Each entry has a start address (up to 27 bits), valid flag,
 *  access rights (4 bits), and memory type (9 bits);
 *
 */


/* 
    MPU access rights constants:
    Only the combinations listed below are supported by the MPU.
*/ 

#define XTHAL_AR_NONE    UINT32_C(0) /* no access */
#define XTHAL_AR_X       UINT32_C(2) /* Kernel execute, User no access */
#define XTHAL_AR_x       UINT32_C(3) /* Kernel no access, User execute */
#define XTHAL_AR_R       UINT32_C(4) /* Kernel read, User no access*/
#define XTHAL_AR_RX      UINT32_C(5) /* Kernel read/execute, User no access */
#define XTHAL_AR_RW      UINT32_C(6) /* Kernel read/write, User no access */
#define XTHAL_AR_RWX     UINT32_C(7) /* Kernel read/write/execute, User no access */
#define XTHAL_AR_Ww      UINT32_C(8) /* Kernel write, User write */
#define XTHAL_AR_RWrwx   UINT32_C(9) /* Kernel read/write , User read/write/execute */
#define XTHAL_AR_RWr    UINT32_C(10) /* Kernel read/write, User read */
#define XTHAL_AR_RWXrx  UINT32_C(11) /* Kernel read/write/execute, User read/execute */
#define XTHAL_AR_Rr     UINT32_C(12) /* Kernel read, User read */
#define XTHAL_AR_RXrx   UINT32_C(13) /* Kernel read/execute, User read/execute */
#define XTHAL_AR_RWrw   UINT32_C(14) /* Kernel read/write, User read/write */
#define XTHAL_AR_RWXrwx UINT32_C(15) /* Kernel read/write/execute,
                                    User read/write/execute */

#define XTHAL_AR_WIDTH  4  /* # bits used to encode access rights */

                                    
#define XTHAL_R		UINT8_C(1)
#define XTHAL_W		UINT8_C(2)
#define XTHAL_X		UINT8_C(4)
#define XTHAL_r		UINT8_C(8)
#define XTHAL_w		UINT8_C(16)
#define XTHAL_x		UINT8_C(32)

/* If the bit XTHAL_MPU_USE_EXISTING_ACCESS_RIGHTS is set in the accessRights
 * argument to xthal_mpu_set_region_attribute(), or to the cattr argument of
 * xthal_set_region_attribute() then the existing access rights for the first
 * byte of the region will be used as the access rights of the new region.
 */
#define XTHAL_MPU_USE_EXISTING_ACCESS_RIGHTS     0x00002000

/* If the bit XTHAL_MPU_USE_EXISTING_MEMORY_TYPE is set in the memoryType
 * argument to xthal_mpu_set_region_attribute(), or to the cattr argument of
 * xthal_set_region_attribute() then the existing memory type for the first
 * byte of the region will be used as the memory type of the new region.
 */
#define XTHAL_MPU_USE_EXISTING_MEMORY_TYPE       0x00004000

/* The following groups of constants are bit-wise or'd together to specify
 * the memory type as input to the macros and functions that accept an
 * unencoded memory type specifier:
 * XTHAL_ENCODE_MEMORY_TYPE, xthal_encode_memory_type,
 * xthal_mpu_set_region_attribute(), and xthal_set_region_attribute().
 *
 * example:
 * XTHAL_MEM_DEVICE | XTHAL_MEM_INTERRUPTIBLE | XTHAL_MEM_SYSTEM_SHARABLE
 *
 * or
 * XTHAL_MEM_WRITEBACK |  XTHAL_MEM_INNER_SHAREABLE
 *
 * If it is desired to specify different attributes for the system and
 * local cache, then macro XTHAL_MEM_PROC_CACHE is used:
 *
 * XTHAL_MEM_PROC_CACHE(XTHAL_MEM_WRITEBACK, XTHAL_MEM_WRITETHRU)
 *
 * indicates the shared cache is writeback, but the processor's local cache
 * is writethrough.
 *
 */

/* The following group of constants are used to specify cache attributes of
 * an MPU entry.  If the processors local cache and the system's shared cache
 * have the same attributes (or if there aren't distinct local and shared
 * caches) then the constant can be used directly.  If different attributes
 * for the shared and local caches, then use these constants as the parameters
 * to the XTHAL_MEM_PROC_CACHE() macro.
 */
#define XTHAL_MEM_DEVICE                         UINT32_C(0x00008000)
#define XTHAL_MEM_NON_CACHEABLE                  UINT32_C(0x00090000)
#define XTHAL_MEM_WRITETHRU_NOALLOC              UINT32_C(0x00080000)
#define XTHAL_MEM_WRITETHRU                      UINT32_C(0x00040000)
#define XTHAL_MEM_WRITETHRU_WRITEALLOC           UINT32_C(0x00060000)
#define XTHAL_MEM_WRITEBACK_NOALLOC              UINT32_C(0x00050000)
#define XTHAL_MEM_WRITEBACK                      UINT32_C(0x00070000)

/* Indicates a read is interruptible. Only applicable to devices */
#define XTHAL_MEM_INTERRUPTIBLE                  UINT32_C(0x08000000)

/* Indicates if writes to this memory are bufferable ... only applicable
 * to devices, and non-cacheable memory.
 */
#define XTHAL_MEM_BUFFERABLE                     UINT32_C(0x01000000)

/* The following group of constants indicates the scope of the sharing of
 * the memory region. XTHAL_MEM_INNER_SHAREABLE and XTHAL_MEM_OUTER_SHARABLE are
 * only applicable to cacheable regions. XTHAL_MEM_SYSTEM_SHAREABLE is only
 * applicable to devices and non-cacheable regions.
 */
#define XTHAL_MEM_NON_SHAREABLE                  UINT32_C(0x00000000)
#define XTHAL_MEM_INNER_SHAREABLE                UINT32_C(0x02000000)
#define XTHAL_MEM_OUTER_SHAREABLE                UINT32_C(0x04000000)
#define XTHAL_MEM_SYSTEM_SHAREABLE               UINT32_C(0x06000000)



#if !defined(_ASMLANGUAGE) && !defined(_NOCLANGUAGE) && !defined(__ASSEMBLER__)
#ifdef __cplusplus
extern "C" {
#endif


/*----------------------------------------------------------------------
   				Register Windows
  ----------------------------------------------------------------------*/

/*  This spill any live register windows (other than the caller's):
 *  (NOTE:  current implementation require privileged code, but
 *   a user-callable implementation is possible.)  */
extern void      xthal_window_spill( void );


/*----------------------------------------------------------------------
			Optional/Custom Processor State
  ----------------------------------------------------------------------*/

/* validate & invalidate the TIE register file */
extern void xthal_validate_cp(int32_t cpid);
extern void xthal_invalidate_cp(int32_t cpid);

/*----------------------------------------------------------------------
   				Interrupts
  ----------------------------------------------------------------------*/

/* the number of interrupt levels */
extern const uint16_t Xthal_num_intlevels;
/* the number of interrupts */
extern const uint16_t Xthal_num_interrupts;
/* the highest level of interrupts masked by PS.EXCM */
extern const uint16_t Xthal_excm_level;

/* mask for level of interrupts */
extern const uint32_t Xthal_intlevel_mask[XTHAL_MAX_INTLEVELS];
/* mask for level 0 to N interrupts */
extern const uint32_t Xthal_intlevel_andbelow_mask[XTHAL_MAX_INTLEVELS];

/* level of each interrupt */
/* parasoft-begin-suppress MISRA2012-RULE-8_11 "Array size can't be explicitly defined here due to include dependency"*/
extern const uint16_t Xthal_intlevel[/*XCHAL_NUM_INTERRUPTS*/];

/* type per interrupt */
/* parasoft-begin-suppress MISRA2012-RULE-8_11 "Array size can't be explicitly defined here due to include dependency"*/
extern const uint8_t Xthal_inttype[/*XCHAL_NUM_INTERRUPTS*/];

/* masks of each type of interrupt */
extern const uint32_t Xthal_inttype_mask[XTHAL_MAX_INTTYPES];

/* interrupt numbers assigned to each timer interrupt */
extern const int32_t Xthal_timer_interrupt[XTHAL_MAX_TIMERS];


/*----------------------------------------------------------------------
                             Cache
 -----------------------------------------------------------------------*/

/* cache attribute register control (used by other HAL routines) */
extern uint32_t xthal_get_cacheattr( void );
extern uint32_t xthal_get_icacheattr( void );
extern uint32_t xthal_get_dcacheattr( void );
extern void     xthal_set_cacheattr( uint32_t attr);
extern void     xthal_set_icacheattr( uint32_t attr);
extern void     xthal_set_dcacheattr( uint32_t attr);

/* set cache attribute (access modes) for a range of memory */
extern int32_t  xthal_set_region_attribute( void *vaddr, uint32_t size, uint32_t cattr, uint32_t flags );

/* whole cache operations (privileged) */
extern void xthal_icache_all_invalidate( void );
extern void xthal_dcache_all_invalidate( void );
extern void xthal_dcache_all_writeback( void );
extern void xthal_dcache_all_writeback_inv( void );
extern void xthal_icache_all_unlock( void );
extern void xthal_dcache_all_unlock( void );

/* whole L1 cache only operations (privileged) */
extern void xthal_dcache_L1_all_writeback(void);
extern void xthal_dcache_L1_all_writeback_inv(void);
extern void xthal_dcache_L1_all_invalidate(void);

/* address-range cache operations (privileged) */
/* prefetch and lock specified memory range into cache */
extern void xthal_icache_region_lock( void *addr, uint32_t size );
extern void xthal_dcache_region_lock( void *addr, uint32_t size );
/* unlock from cache */
extern void xthal_icache_region_unlock( void *addr, uint32_t size );
extern void xthal_dcache_region_unlock( void *addr, uint32_t size );

/*  huge-range cache operations (privileged) 
    faster than the equivalent 'region' operation if region size
    is > than about twice the cache size */
extern void xthal_icache_hugerange_invalidate( void *addr, uint32_t size );
extern void xthal_icache_hugerange_unlock( void *addr, uint32_t size );
extern void xthal_dcache_hugerange_invalidate( void *addr, uint32_t size );
extern void xthal_dcache_hugerange_unlock( void *addr, uint32_t size );
    // parasoft-begin-suppress MISRA2012-RULE-5_1 "existing function name"
extern void xthal_dcache_hugerange_writeback( void *addr, uint32_t size );
extern void xthal_dcache_hugerange_writeback_inv( void *addr, uint32_t size );
    // parasoft-end-suppress MISRA2012-RULE-5_1 "existing function name"

/*  Bits of flags parameter to xthal_set_region_attribute():  */
#define XTHAL_CAFLAG_EXPAND             UINT32_C(0x000100)  /* only expand allowed access to range, don't reduce it */
#define XTHAL_CAFLAG_EXACT              UINT32_C(0x000200)  /* return error if can't apply change to exact range specified */
#define XTHAL_CAFLAG_NO_PARTIAL         UINT32_C(0x000400)  /* don't apply change to regions partially covered by range */
#define XTHAL_CAFLAG_NO_AUTO_WB         UINT32_C(0x000800)  /* don't writeback data after leaving writeback attribute */
#define XTHAL_CAFLAG_NO_AUTO_INV        UINT32_C(0x001000)  /* don't invalidate after disabling cache (entering bypass) */
#define XTHAL_CAFLAG_MPU_LOCK           UINT32_C(0x002000)  /* lock this entry in the MPU */
/*----------------------------------------------------------------------
                                Core Counter
  ----------------------------------------------------------------------*/

/* counter info */
extern const uint8_t Xthal_have_ccount; /* set if CCOUNT register present */
extern const uint8_t Xthal_num_ccompare;        /* number of CCOMPAREn registers */

/* set and get CCOMPAREn registers (if not present, get returns 0) */
extern void     xthal_set_ccompare(int32_t n, uint32_t val);
extern uint32_t xthal_get_ccompare(int32_t n);

/*------------------------------------------------------------------------
	MPU (Memory Protection Unit)
 ------------------------------------------------------------------------*/

/*
 * This macro is needed when the cache attributes are different for the shared
 * and processor's local caches. For example:
 *
 * XTHAL_MEM_PROC_CACHE(XTHAL_MEM_WRITEBACK, XTHAL_MEM_NON_CACHEABLE)
 * creates a memory type that is writeback cacheable in the system cache, and not
 * cacheable in the processor's local cache.
 */
#define XTHAL_MEM_PROC_CACHE(system, processor) \
    (((system) & UINT32_C(0x000f0000)) | (((processor) & UINT32_C(0x000f0000)) << UINT32_C(4)) | \
    (((system) & XTHAL_MEM_DEVICE) | ((processor) & XTHAL_MEM_DEVICE)))

/*
 * This macro converts a bit-wise combination of the XTHAL_MEM_... constants
 * to the corresponding MPU memory type (9-bits).
 *
 * Unsupported combinations are mapped to the best available substitute.
 *
 * The same functionality plus error checking is available from
 * xthal_encode_memory_type().
 */
#define XTHAL_ENCODE_MEMORY_TYPE(x) \
    ( (((uint32_t)(x) & UINT32_C(0xffffe000)) != UINT32_C(0)) ? \
      ((I_XTHAL_MEM_IS_DEVICE((x)) != UINT32_C(0)) ? I_XTHAL_ENCODE_DEVICE((x)) : \
      ((I_XTHAL_IS_SYSTEM_NONCACHEABLE((x)) != UINT32_C(0)) ? \
      I_XTHAL_ENCODE_SYSTEM_NONCACHEABLE((x)) : \
      II_XTHAL_ENCODE_SYSTEM_CACHEABLE((x)))) : (uint32_t)(x))

/*
 * This structure is used to represent each MPU entry (both foreground and
 * background). The internal representation of the structure is subject to
 * change, so it should only be accessed by the XTHAL_MPU_ENTRY_... macros
 * below.
 */
typedef struct xthal_MPU_entry /* parasoft-suppress MISRA2012-RULE-5_6_a "should be allowed." */
{
	uint32_t as;	/* virtual start address, and valid bit */
	uint32_t at;	/* access rights, and memory type (and space for entry index) */
} xthal_MPU_entry; 

extern const xthal_MPU_entry Xthal_mpu_bgmap[]; /* parasoft-suppress MISRA2012-RULE-8_11 "size is configuration dependent so it cannot be explicit here." */


/* parasoft-begin-suppress MISRA2012-DIR-4_4 "Not code". */
/*
 * XTHAL_MPU_ENTRY creates an MPU entry from its component values.  It is
 * intended for initializing an MPU map.  Example:
 *     const struct xthal_MPU_entry mpumap[] =
            { XTHAL_MPU_ENTRY( 0x00000000, 1, XTHAL_AR_RWXrwx, XTHAL_MEM_WRITEBACK),
              XTHAL_MPU_ENTRY( 0xE0000000, 1, XTHAL_AR_RWXrwx, 
              XTHAL_MEM_NON_CACHEABLE | XTHAL_MEM_BUFFERABLE),
              XTHAL_MPU_ENTRY( 0xF0000000, 1, XTHAL_AR_RWX, 
              XTHAL_MEM_NON_CACHEABLE | XTHAL_MEM_BUFFERABLE) };
       xthal_write_map(mpumap, sizeof(mpumap) / sizeof(struct xthal_MPU_entry));
 *
 */
/* parasoft-end-suppress MISRA2012-DIR-4_4 "Not code". */

#if !defined(_ASMLANGUAGE) && !defined(_NOCLANGUAGE) && !defined(__ASSEMBLER__)
#define I_XCHAL_MPU_ALIGN ((uint32_t) XCHAL_MPU_ALIGN)
#else
#define I_XCHAL_MPU_ALIGN XCHAL_MPU_ALIGN
#endif

#define I_XTHAL_MPU_VADDR_MASK_ ~(I_XCHAL_MPU_ALIGN - UINT32_C(1))

#define XTHAL_MPU_ENTRY_AS(vaddr, valid, lock) \
    (((vaddr) & I_XTHAL_MPU_VADDR_MASK_) | \
    ((valid) & UINT32_C(0x1)) | \
    (((lock) & UINT32_C(0x1)) << UINT32_C(1)))
    
#define XTHAL_MPU_ENTRY_AR(access, memtype) \
    (((XTHAL_ENCODE_MEMORY_TYPE(memtype)) << UINT32_C(12)) | \
    (((access) & UINT32_C(0xf)) << UINT32_C(8)))
    
#define XTHAL_MPU_ENTRY(vaddr, valid, access, memtype) \
    { XTHAL_MPU_ENTRY_AS((vaddr), (valid), (UINT32_C(0x0))),\
      XTHAL_MPU_ENTRY_AR((access), (memtype))}

#define XTHAL_MPU_ENTRY_LOCK(vaddr, valid, access, memtype, lock) \
    { XTHAL_MPU_ENTRY_AS((vaddr), (valid), (lock)),\
      XTHAL_MPU_ENTRY_AR((access), (memtype))}
/*
 * These macros get (or set) the specified field of the MPU entry.
 */
#define XTHAL_MPU_ENTRY_GET_VSTARTADDR(x) ((x).as & I_XTHAL_MPU_VADDR_MASK_)

#define XTHAL_MPU_ENTRY_SET_VSTARTADDR(x, vaddr) (x).as = \
    (((x).as) & UINT32_C(0x1)) | ((vaddr) & I_XTHAL_MPU_VADDR_MASK_)

#define XTHAL_MPU_ENTRY_GET_VALID(x) (((x).as & UINT32_C(0x1)))

#define XTHAL_MPU_ENTRY_SET_VALID(x, valid) (x).as = \
    (((x).as & UINT32_C(0xfffffffe)) | ((valid) & UINT32_C(0x1)))

#define XTHAL_MPU_ENTRY_GET_LOCK(x) (((x).as & UINT32_C(0x2)) >> UINT32_C(1))

#define XTHAL_MPU_ENTRY_SET_LOCK(x) (x).as = \
    (((x).as) | (UINT32_C(0x2)))
    
#define XTHAL_MPU_ENTRY_GET_ACCESS(x) ((((x).at) >> 8) & UINT32_C(0xf))

#define XTHAL_MPU_ENTRY_SET_ACCESS(x, accessRights) ((x).at = \
        ((x).at & UINT32_C(0xfffff0ff)) | (((accessRights) & UINT32_C(0xf)) << 8))

#define XTHAL_MPU_ENTRY_GET_MEMORY_TYPE(x) ((((x).at) >> 12) & UINT32_C(0x1ff))

#define XTHAL_MPU_ENTRY_SET_MEMORY_TYPE(x, memtype) ((x).at = \
        ((x).at & UINT32_C(0xffe00fff)) | (((XTHAL_ENCODE_MEMORY_TYPE(memtype))\
         & UINT32_C(0x1ff)) << UINT32_C(12)))

/* 
 * These functions accept encoded access rights, and return 1 if the 
 * supplied memory type has the property specified by the function name,
 * otherwise they return 0.
 */
extern int32_t xthal_is_kernel_readable(uint32_t accessRights); 
extern int32_t xthal_is_kernel_writeable(uint32_t accessRights); 
extern int32_t xthal_is_kernel_executable(uint32_t accessRights); 
extern int32_t xthal_is_user_readable(uint32_t accessRights); 
extern int32_t xthal_is_user_writeable (uint32_t accessRights); 
extern int32_t xthal_is_user_executable(uint32_t accessRights); 

/* This function takes a memory region, and returns the read/write/execute
   permissions for the region.  If the specified region overlaps multiple 
   MPU entries then the access rights that are common to the entire region
   is returned in 'ar'. */
extern int32_t xthal_region_access_rights(void* vaddr, uint32_t size, uint8_t* ar);


/*
 * This function converts a bit-wise combination of the XTHAL_MEM_.. constants
 * to the corresponding MPU memory type (9-bits).
 *
 * If none of the XTHAL_MEM_.. bits are present in the argument, then
 * bits 4-12 (9-bits) are returned ... this supports using an already encoded
 * memoryType (perhaps obtained from an xthal_MPU_entry structure) as input
 * to xthal_set_region_attribute().
 *
 * This function first checks that the supplied constants are a valid and
 * supported combination.  If not, it returns XTHAL_BAD_MEMORY_TYPE.
 */
extern int32_t xthal_encode_memory_type(uint32_t x);

/*
 * This function accepts a 9-bit memory type value (such as returned by
 * XTHAL_MEM_ENTRY_GET_MEMORY_TYPE() or xthal_encode_memory_type(). They
 * return 1 if the memoryType has the property specified in the function
 * name and 0 otherwise.
 */
extern int32_t xthal_is_cacheable(uint32_t memoryType);
extern int32_t xthal_is_writeback(uint32_t memoryType);
extern int32_t xthal_is_device(uint32_t  memoryType);

/*
 * Copies the current MPU entry list into 'entries' which
 * must point to available memory of at least
 * sizeof(struct xthal_MPU_entry) * XCHAL_MPU_ENTRIES.
 *
 * This function returns XTHAL_SUCCESS.
 * XTHAL_INVALID, or
 * XTHAL_UNSUPPORTED.
 */
extern int32_t xthal_read_map(struct xthal_MPU_entry* entries);

/*
 * Writes the map pointed to by 'entries' to the MPU. Before updating
 * the map, it commits any uncommitted
 * cache writes, and invalidates the cache if necessary.
 *
 * This function does not check for the correctness of the map.  Generally
 * xthal_check_map() should be called first to check the map.
 *
 * If n == 0 then the existing map is cleared, and no new map is written
 * (useful for returning to reset state)
 *
 * If (n > 0 && n < XCHAL_MPU_ENTRIES) then a new map is written with
 * (XCHAL_MPU_ENTRIES-n) padding entries added to ensure a properly ordered
 * map.  The resulting foreground map will be equivalent to the map vector
 * fg, but the position of the padding entries should not be relied upon.
 *
 * If n == XCHAL_MPU_ENTRIES then the complete map as specified by fg is
 * written.
 * 
 * The CACHEADRDIS register will be set to enable caching any 512MB region 
 * that is overlapped by an MPU region with a cacheable memory type.
 * Caching will be disabled if none of the 512 MB region is cacheable.
 *
 * xthal_write_map() disables the MPU foreground map during the MPU
 * update and relies on the background map.
 *
 * As a result any interrupt that does not meet the following conditions
 * must be disabled before calling xthal_write_map():
 *    1) All code and data needed for the interrupt must be
 *       mapped by the background map with sufficient access rights.
 *    2) The interrupt code must not access the MPU.
 *
 */
extern void xthal_write_map(const struct xthal_MPU_entry* entries, uint32_t n);

/*
 * Same as xthal_write_map() except that, no updates are made to the 
 * CACHEADRDIS register, and the cache is not flushed or invalidated. 
*/
extern void xthal_write_map_raw(const struct xthal_MPU_entry* entries, uint32_t n);


/*
 * Checks if entry vector 'entries' of length 'n' is a valid MPU access map.
 * Returns:
 *    XTHAL_SUCCESS if valid,
 *    XTHAL_OUT_OF_ENTRIES
 *    XTHAL_MAP_NOT_ALIGNED,
 *    XTHAL_BAD_ACCESS_RIGHTS,
 *    XTHAL_OUT_OF_ORDER_MAP, or
 *    XTHAL_UNSUPPORTED if config doesn't have an MPU.
 */
extern int32_t xthal_check_map(const struct xthal_MPU_entry* entries, uint32_t n);

/*
 * Returns the MPU entry that maps 'vaddr'. If 'infgmap' is non-NULL then
 * *infgmap is set to 1 if 'vaddr' is mapped by the foreground map, and
 * *infgmap is set to 0 if 'vaddr' is mapped by the background map.
 */
extern struct xthal_MPU_entry xthal_get_entry_for_address(void* vaddr, 
	int32_t* infgmap);

/* 
 * Scans the supplied MPU map and returns a value suitable for writing to
 * the CACHEADRDIS register:
 * Bits 0-7    -> 1 if there are no cacheable areas in the corresponding 512MB
 * region and 0 otherwise.
 * Bits 8-31   -> undefined.
 * This function can accept a partial memory map in the same manner
 * xthal_write_map() does, */
extern uint32_t 
xthal_calc_cacheadrdis(const struct xthal_MPU_entry* e, uint32_t n);

/* for internal HAL use only */
extern uint32_t
xthal_calc_cacheadrdis_internal(const struct xthal_MPU_entry* e, uint32_t n);

extern int32_t xthal_mpu_set_region_attribute(void* vaddr, size_t size,
        uint32_t accessRights, uint32_t memoryType, uint32_t flags);
        
extern uint32_t xthal_convert_to_writethru_memtype(uint32_t mt);

/* The following are internal implementation macros.  These should not
 * be directly used except by the hal code and headers.
*/

/*
 * Layout of the MPU specifier for: XTHAL_ENCODE_MEMORY_TYPE(),
 * xthal_encode_memory_type(), xthal_set_region_attribute(),
 * and xthal_mpu_set_region_attribute(). THIS IS SUBJECT TO CHANGE:
 *
 * Bits 0-3  - reserved for pass through of accessRights
 * Bits 4-12 - reserved for pass through of memoryType bits
 * Bit  13   - indicates to use existing access rights of region
 * Bit  14   - indicates to use existing memory type of region
 * Bit  15   - indicates device
 * Bit  16-19- system cache properties
 * Bit  20-23- local cache properties
 * Bit  24   - indicates bufferable
 * Bit  25-26- encodes shareability (1=inner, 2=outer, 3=system)
 * Bit  27   - indicates interruptible
 * Bits 28-31- reserved for future use
 */
#define I_XTHAL_SYSTEM_CACHE_BITS      UINT32_C(0x000f0000)
#define I_XTHAL_LOCAL_CACHE_BITS       UINT32_C(0x00f00000)
#define I_XTHAL_MEM_SYSTEM_RWC_MASK    UINT32_C(0x00070000)
#define I_XTHAL_MEM_LOCAL_RWC_MASK     UINT32_C(0x00700000)
#define I_XTHAL_SHIFT_RWC              16

#define I_XTHAL_MEM_ANY_SHAREABLE(x) ((((uint32_t)(x) & XTHAL_MEM_SYSTEM_SHAREABLE) \
        != UINT32_C(0)) ? UINT32_C(1) : UINT32_C(0))

#define I_XTHAL_MEM_INNER_SHAREABLE(x) ((((uint32_t)(x) & XTHAL_MEM_SYSTEM_SHAREABLE) \
        == XTHAL_MEM_INNER_SHAREABLE) ? UINT32_C(1) : UINT32_C(0))

#define I_XTHAL_MEM_IS_BUFFERABLE(x) ((((uint32_t)(x) & XTHAL_MEM_BUFFERABLE) != UINT32_C(0)) ? \
        UINT32_C(1) : UINT32_C(0))

#define I_XTHAL_MEM_IS_DEVICE(x) ((((uint32_t)(x) & XTHAL_MEM_DEVICE) != UINT32_C(0)) \
        ? UINT32_C(1) : UINT32_C(0))

#define I_XTHAL_NON_CACHEABLE_DOMAIN(x) \
    ((I_XTHAL_MEM_IS_DEVICE(x) != UINT32_C(0)) || \
    (I_XTHAL_MEM_ANY_SHAREABLE(x) != UINT32_C(0)) ? UINT32_C(0x3) : UINT32_C(0))

#define I_XTHAL_CACHEABLE_DOMAIN(x)  ((I_XTHAL_MEM_ANY_SHAREABLE(x) != UINT32_C(0)) ? \
        UINT32_C(0x3) : UINT32_C(0x1))

#define I_XTHAL_MEM_CACHE_MASK(x) ((uint32_t)(x) & I_XTHAL_SYSTEM_CACHE_BITS)

#define I_XTHAL_IS_SYSTEM_NONCACHEABLE(x) \
        (((I_XTHAL_MEM_CACHE_MASK(x) & XTHAL_MEM_NON_CACHEABLE) == \
                XTHAL_MEM_NON_CACHEABLE) ? UINT32_C(1) : UINT32_C(0))

#define I_XTHAL_ENCODE_DEVICE(x) \
         ((((((uint32_t)(x) & XTHAL_MEM_INTERRUPTIBLE) != UINT32_C(0)) \
         ? UINT32_C(1) : UINT32_C(0)) << 3) | \
         ((I_XTHAL_NON_CACHEABLE_DOMAIN(x) << 1) | I_XTHAL_MEM_IS_BUFFERABLE(x)))

#define I_XTHAL_ENCODE_SYSTEM_NONCACHEABLE(x) \
	((((uint32_t)(x) & I_XTHAL_LOCAL_CACHE_BITS) != UINT32_C(0)) && ((((uint32_t)(x) & I_XTHAL_LOCAL_CACHE_BITS) >> 4) != XTHAL_MEM_NON_CACHEABLE)) ? \
        (UINT32_C(0x89) | (((x) & I_XTHAL_LOCAL_CACHE_BITS) >> I_XTHAL_SHIFT_RWC)) :\
        (((UINT32_C(0x18) | (I_XTHAL_NON_CACHEABLE_DOMAIN(x) << 1)) \
                | I_XTHAL_MEM_IS_BUFFERABLE(x)))

#define II_XTHAL_ENCODE_SYSTEM_CACHEABLE(x) \
        (((((((uint32_t)(x) & I_XTHAL_LOCAL_CACHE_BITS) >> 4) & XTHAL_MEM_NON_CACHEABLE) == \
                XTHAL_MEM_NON_CACHEABLE) ? \
         (I_XTHAL_CACHEABLE_DOMAIN(x) << 4) : \
         I_XTHAL_ENCODE_SYSTEM_CACHEABLE_LOCAL_CACHEABLE(x)) | \
         ((I_XTHAL_MEM_INNER_SHAREABLE(x) << 3) | \
                  ((I_XTHAL_MEM_CACHE_MASK(x) & I_XTHAL_MEM_SYSTEM_RWC_MASK) \
                  >> I_XTHAL_SHIFT_RWC)))

#define I_XTHAL_ENCODE_SYSTEM_CACHEABLE_LOCAL_CACHEABLE(x) \
        ((I_XTHAL_CACHEABLE_DOMAIN(x) << 7) | ((((((uint32_t)(x) & I_XTHAL_LOCAL_CACHE_BITS) != UINT32_C(0)) ? \
                ((uint32_t)(x) & I_XTHAL_LOCAL_CACHE_BITS) : \
                ((I_XTHAL_MEM_CACHE_MASK(x) << 4)) \
        & (I_XTHAL_MEM_LOCAL_RWC_MASK)) >> I_XTHAL_SHIFT_RWC )))

/* End of internal macros */


                  

/*------------------------------------------------------------------------
        APB
-------------------------------------------------------------------------*/

#define XTHAL_APB_SZ_16K                        UINT8_C(14)
#define XTHAL_APB_SZ_32K                        UINT8_C(15)
#define XTHAL_APB_SZ_64K                        UINT8_C(16)
#define XTHAL_APB_SZ_128K                       UINT8_C(17)
#define XTHAL_APB_SZ_256K                       UINT8_C(18)
#define XTHAL_APB_SZ_512K                       UINT8_C(19)
#define XTHAL_APB_SZ_1M                         UINT8_C(20)
#define XTHAL_APB_SZ_2M                         UINT8_C(21)
#define XTHAL_APB_SZ_4M                         UINT8_C(22)
#define XTHAL_APB_SZ_8M                         UINT8_C(23)
#define XTHAL_APB_SZ_16M                        UINT8_C(24)

extern int32_t xthal_program_apb(const void* base_addr, uint8_t log2_size);
extern int32_t xthal_get_apb_address(uint32_t* apb_addr);

/*------------------------------------------------------------------------
	VECBASE
--------------------------------------------------------------------------*/
extern int32_t xthal_lock_vecbase(void);

/*-----------------------------------------------------------------------
				CSR Parity
------------------------------------------------------------------------*/
/* Enable (or disable) CSR parity (if configured) */ 
extern int32_t xthal_enable_csr_parity(uint8_t enable);

/*-------------------------------------------------------------------------
	FLEX-LOCK
--------------------------------------------------------------------------*/

extern int32_t xthal_fxlk_inject_error(uint32_t core, uint32_t bit_pos);
extern int32_t xthal_fxlk_clear_error(void);
extern int32_t xthal_fxlk_set_countdown(uint32_t val);
extern int32_t xthal_fxlk_set_cmp_enable(uint32_t enable);

/*------------------------------------------------------------------------
	WWDT (Windowed Watchdog Timer 
---------------------------------------------------------------------------*/
/* This function sets the initial counter values and initializes the timer. It
   can only be called once, and is irreversible */
extern int32_t xthal_wwdt_initialize(uint32_t initial, uint32_t bound, uint32_t reset_countdown);
/* 'kicks' the watchdog timer to keep the system alive. The kick must happen during
    the allowable window or else the system is reset. */
extern int32_t xthal_wwdt_kick(void);
/* Injects an error for testing purposes. It may only be called before xthal_wwdt_initialize. */
extern int32_t xthal_wwdt_inject_error(void);
/* Clears an injected error.*/
extern int32_t xthal_wwdt_clear_error(void);

/*-------------------------------------------------------------------------
	OPMODE Register
---------------------------------------------------------------------------*/

int32_t xthal_set_opmode(uint32_t new_opmode, uint32_t* prev_opmode);

int32_t xthal_get_opmode(uint32_t* opmode);


#ifdef __cplusplus
}
#endif
#endif /*!_ASMLANGUAGE && !_NOCLANGUAGE && !__ASSEMBLER__ */

#endif /* !XTENSA_HAL_NON_PRIVILEGED_ONLY */

#endif /*XTENSA_HAL_CERTIFIED_H*/

