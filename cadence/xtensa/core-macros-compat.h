/*
 * xtensa/core-macros-compat.h --
 * The macros defined in this file are not available on functional safety
 * certified configurations.
 *
 * C specific definitions that depend on CORE configuration
 */

/*
 * Copyright (c) 2012-2018 Cadence Design Systems, Inc.
 *
 * Permission is hereby granted, free of charge, to any person obtaining
 * a copy of this software and associated documentation files (the
 * "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to
 * permit persons to whom the Software is furnished to do so, subject to
 * the following conditions:
 *
 * The above copyright notice and this permission notice shall be included
 * in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
 * IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
 * CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
 * TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
 * SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */

#ifndef CORE_MACROS_COMPAT_H
#define CORE_MACROS_COMPAT_H

#ifndef CORE_MACROS_H
#error "Do not include this file directly. Include <xtensa/core-macros.h>."
#endif

/* parasoft-begin-suppress MISRA2012-RULE-20_7-2 "Many macros in this file cannot have parenthesized parameters" */


#if XCHAL_HAVE_L2
/***************************   L2 CACHE   ***************************/

/*  These are used by assembler code too.  */

/*  L2 cache/L2RAM software default split.  Half each.  */
#if XCHAL_L2RAM_ONLY
#define XTHAL_L2CACHE_DEFAULT_SIZE      0
#define XTHAL_L2RAM_DEFAULT_SIZE        XCHAL_L2_SIZE

#else
#define XTHAL_L2CACHE_DEFAULT_SIZE	0
#define XTHAL_L2RAM_DEFAULT_SIZE	XCHAL_L2_SIZE
#define XTHAL_L2_DEFAULT_CTRL_INIT	(L2CC_RAM_BASE(XCHAL_L2RAM_RESET_PADDR) | \
					 L2CC_TAGINIT | \
					 L2CC_CACHE_SIZE_NONE | \
					 L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2) | L2CC_RAM_SIZE_RES(16))
#endif

#define I_XTHAL_WEAK_SET(var,val)	__asm__ (".weak " #var "; .globl " #var "; .set " #var ", " #val)
#define XTHAL_WEAK_SET(var,val)		I_XTHAL_WEAK_SET(var,val)

#define I_XTHAL_DECLARE_SET(var,val)	__asm__ (".globl " #var "; .set " #var ", " #val)
#define XTHAL_DECLARE_SET(var,val)	I_XTHAL_DECLARE_SET(var,val)
#endif

/*  Only define things for C code.  */
#if !defined(_ASMLANGUAGE) && !defined(_NOCLANGUAGE) && !defined(__ASSEMBLER__)


#if !XCHAL_HAVE_FUNC_SAFETY

XT_INLINE void
xthal_dcache_sync (void)
{
#if XCHAL_DCACHE_SIZE > 0
  /* synchronize */
  __asm__ __volatile__("" /*"dsync"?*/:::"memory");
#endif
}

XT_INLINE void
xthal_set_intset(uint32_t v)
{
#if XCHAL_HAVE_INTERRUPTS && XCHAL_HAVE_XEA2
   XT_WSR_INTSET(v);
#else
   UNUSED(v);
#endif
}

XT_INLINE void
xthal_set_intclear(uint32_t v)  
{
#if XCHAL_HAVE_INTERRUPTS && XCHAL_HAVE_XEA2
   XT_WSR_INTCLEAR(v);
#else
   UNUSED(v);
#endif
}

/* Same as xthal_mpu_set_entry except that this function must not be used to change the MPU entry
 * for the currently executing instruction ... use xthal_mpu_set_entry instead. */
XT_INLINE void
xthal_mpu_set_entry_ (xthal_MPU_entry entry)    /* parasoft-suppress MISRA2012-DIR-4_5-4 "Required for compatibility" */
{
#if XCHAL_HAVE_MPU
  /* update mpu entry directly ... do not use on mpu entry controlling pc */
  __asm__ __volatile__("wptlb %0, %1\n\t" : : "a" (entry.at), "a"(entry.as));
#endif
}

/*
 * Returns the core id of a core within a cluster (connected to the same L2).
 */
XT_INLINE uint32_t
xthal_get_coreid(void)
{
#if XCHAL_HAVE_PRID
#ifdef XCHAL_L2CC_NUM_CORES
    return ((uint32_t) XT_RSR_PRID()) & (((uint32_t)XCHAL_L2CC_NUM_CORES)
            - UINT32_C(1));
#else
  return (uint32_t) XT_RSR_PRID();
#endif
#else
  return 0;
#endif
}

/*
 * Returns the value of the SYSID input.
 */
XT_INLINE uint32_t
xthal_get_sysid(void)
{
#if XCHAL_HAVE_PRID && defined(XCHAL_L2CC_NUM_CORES_LOG2)
    return ((uint32_t) XT_RSR_PRID()) >> ((uint32_t) (XCHAL_L2CC_NUM_CORES_LOG2));
#else
  return 0;
#endif
}

#if XCHAL_HAVE_L2_CACHE

/* Note that these macros implement the same functionality as functions defined
 * in cache_asm.S.  A change there probably requires a corresponding change
 * here (and vice-versa).
 */
#if XCHAL_DCACHE_IS_COHERENT

XT_INLINE void
xthal_dcache_line_invalidate(void* addr)
  {
    __asm__ __volatile__("dci %0, 0\n\t":: "a"(addr): "memory");
  }

XT_INLINE void
xthal_dcache_line_writeback(void* addr)
  {
    __asm__ __volatile__("dcwb %0, 0 \n\tmemw" :: "a"(addr) : "memory");
  }

XT_INLINE void
xthal_dcache_line_writeback_inv(void* addr)
  {
    __asm__ __volatile__("dcwbi %0, 0 \n\tmemw" :: "a"(addr) : "memory");
  }

#else

XT_INLINE void
xthal_dcache_line_invalidate(void* addr)
  {
    uint32_t line_addr = ((uint32_t) addr) & (-(uint32_t) XCHAL_L2CACHE_LINESIZE);
    *((uint32_t*) (XCHAL_L2_REGS_PADDR + L2CC_SM_INV_ADDR)) = line_addr;
#if (XCHAL_DCACHE_SIZE > 0)
    __asm__ __volatile__(
        "dhi %0, 0\n\t\
         memw"
        :: "a"(line_addr): "memory");
#endif
  }

XT_INLINE void
xthal_dcache_line_writeback(void* addr)
  {
    uint32_t status_addr = XCHAL_L2_REGS_PADDR + L2CC_REG_STATUS;
    uint32_t line_addr = ((uint32_t) addr) & (-(uint32_t) XCHAL_L2CACHE_LINESIZE);
    uint32_t dummy;
#if (XCHAL_DCACHE_SIZE > 0)
    __asm__ __volatile__("dhwb %0, 0 \n\tmemw" :: "a"(line_addr) : "memory");
#endif
    *((uint32_t*) (XCHAL_L2_REGS_PADDR + L2CC_SM_WB_ADDR)) = line_addr;
    __asm__ __volatile__("   memw\n\t\
                          1: l32i %0, %1, 0x0\n\t\
                             bbci.l %0, 11, 1b"
        : "+a"(dummy): "a"(status_addr) : "memory");

  }

XT_INLINE void
xthal_dcache_line_writeback_inv(void* addr)
  {
    uint32_t status_addr = XCHAL_L2_REGS_PADDR + L2CC_REG_STATUS;
    uint32_t line_addr = ((uint32_t) addr) & (-(uint32_t) XCHAL_L2CACHE_LINESIZE);
    uint32_t dummy;
#if (XCHAL_DCACHE_SIZE > 0)
    __asm__ __volatile__("dhwbi %0, 0 \n\tmemw" :: "a"(line_addr) : "memory");
#endif
    *((uint32_t*) (XCHAL_L2_REGS_PADDR + L2CC_SM_WB_INV_ADDR)) = line_addr;
    __asm__ __volatile__("   memw\n\t\
                          1: l32i %0, %1, 0x0\n\t\
                             bbci.l %0, 11, 1b"
        : "+a"(dummy): "a"(status_addr) : "memory");
  }


#endif

/*
 * similar to xthal_async_L2_prefetch() only in inline function form.
 * No error checking, and addr and size must be aligned to cache line size.
 */
XT_INLINE void __xthal_async_L2_prefetch(void* addr, uint32_t size)
  {
    uint32_t reg_addr = XCHAL_L2_REGS_PADDR;
#if L2CC_DUAL_CTRL_REG
    __asm__ __volatile__(
	"memw\n\tl32i a4,%2,0x110\n\tbbci a4, 7, 1f\n\taddi %1,%1,-64\n\t\
	addi %0,%0,12\n\ts32i %1,%2, 0x30\n\ts32i %0,%2,0x38\n\t1:"
	: "+a"(addr), "+a"(size): "a"(reg_addr) : "a4", "memory");
#else
    __asm__ __volatile__(
	"memw\n\tl32i a4,%2,0x110\n\tbbci a4, 7, 1f\n\taddi %1,%1,-64\n\t\
	addi %0,%0,12\n\ts32i %1,%2, 0x30\n\ts32i %0,%2,0x34\n\t1:"
	: "+a"(addr), "+a"(size): "a"(reg_addr) : "a4", "memory");
#endif
  }


/* parasoft-begin-suppress MISRA2012-DIR-4_4-4 "Not code" */
/*
 *  Specify L2 cache & RAM configuration.
 *
 *  rampaddr		Physical address of L2RAM.  Defaults to XCHAL_L2RAM_RESET_PADDR.
 *
 *  ramfraction		Fraction of L2 memory (XCHAL_L2_SIZE) used by L2RAM, in sixteenths.
 *			Valid values are 0..16.  Defaults to 8 (half of L2 memory used for L2RAM).
 *			MUST BE A SIMPLE CONSTANT, IN DECIMAL (not an expression).
 *
 *  cachefraction	Fraction of L2 memory (XCHAL_L2_SIZE) used by L2 cache, in sixteenths.
 *			Valid values are 0, 2, 4, 8, 16.  Defaults to 8 (half of L2 memory used for L2 cache).
 *			MUST BE A SIMPLE CONSTANT, IN DECIMAL (not an expression).
 *
 *  If ramfraction + cachefraction > 16, results are undefined.
 *
 *  For example, to configure 3/4 L2RAM and 1/4 L2 cache, you might use:
 *	XTHAL_L2_SETUP(XCHAL_L2RAM_RESET_PADDR, 12, 4);
 *
 */
/* parasoft-end-suppress MISRA2012-DIR-4_4-4 "Not code" */
#define XTHAL_L2_SETUP(rampaddr, ramfraction, cachefraction)	\
	uint32_t Xthal_L2cache_size = XCHAL_L2_SIZE/16 * ((cachefraction < 2) ? 0 :\
			((cachefraction < 4) ? 2 : ((cachefraction < 8) ? 4 : \
			(cachefraction < 16) ? 8 : 16)));  \
	uint32_t Xthal_L2ram_size = XCHAL_L2_SIZE/16 * ((ramfraction < 2) ? 0 : \
			ramfraction); \
	XTHAL_DECLARE_SET(_Xthal_L2_ctrl_init, L2CC_RAM_BASE(rampaddr) | \
		L2CC_TAGINIT | XCHAL_SELECT(cachefraction, \
			L2CC_CACHE_SIZE_NONE, L2CC_CACHE_SIZE_NONE, L2CC_CACHE_SIZE_8TH , L2CC_CACHE_SIZE_8TH, \
			L2CC_CACHE_SIZE_4TH,  L2CC_CACHE_SIZE_4TH,  L2CC_CACHE_SIZE_4TH,  L2CC_CACHE_SIZE_4TH, \
			L2CC_CACHE_SIZE_HALF, L2CC_CACHE_SIZE_HALF, L2CC_CACHE_SIZE_HALF, L2CC_CACHE_SIZE_HALF, \
			L2CC_CACHE_SIZE_HALF, L2CC_CACHE_SIZE_HALF, L2CC_CACHE_SIZE_HALF, L2CC_CACHE_SIZE_HALF, \
			L2CC_CACHE_SIZE_FULL) | \
		XCHAL_SELECT(ramfraction, \
			L2CC_RAM_SIZE_NONE, \
                        L2CC_RAM_SIZE_NONE, \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2-3) | L2CC_RAM_SIZE_RES(16)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2-2) | L2CC_RAM_SIZE_RES(3*4)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2-2) | L2CC_RAM_SIZE_RES(4*4)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2-1) | L2CC_RAM_SIZE_RES(5*2)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2-1) | L2CC_RAM_SIZE_RES(6*2)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2-1) | L2CC_RAM_SIZE_RES(7*2)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2-1) | L2CC_RAM_SIZE_RES(8*2)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2) | L2CC_RAM_SIZE_RES(9)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2) | L2CC_RAM_SIZE_RES(10)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2) | L2CC_RAM_SIZE_RES(11)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2) | L2CC_RAM_SIZE_RES(12)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2) | L2CC_RAM_SIZE_RES(13)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2) | L2CC_RAM_SIZE_RES(14)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2) | L2CC_RAM_SIZE_RES(15)), \
			(L2CC_RAM_SIZE_LOG2(XCHAL_L2_SIZE_LOG2) | L2CC_RAM_SIZE_RES(16))));
#else
#define XTHAL_L2_SETUP(rampaddr, ramfraction, cachefraction)
#endif


#define XTHAL_GET_CCOUNT() xthal_get_ccount()
#define XTHAL_SET_CCOUNT(v) xthal_set_ccount((v))
#define XTHAL_GET_CCOMPARE(n) xthal_get_ccompare#n ()
#define XTHAL_SET_CCOMPARE(n, v) xthal_set_ccompare#n ((v))
#define XTHAL_CLEAR_REGCACHED_CODE() xthal_clear_regcached_code()
#define XTHAL_COMPARE_AND_SET(addr, testval, setval) xthal_compare_and_set((addr), (testval), (setval))
#if XCHAL_HAVE_XEA2
#if XCHAL_HAVE_INTERRUPTS

#define XTHAL_GET_INTENABLE()  xthal_get_intenable()
#define XTHAL_SET_INTENABLE(v) xthal_set_intenable((v))
#define XTHAL_SET_INTCLEAR(v)  xthal_set_intclear((v))
#define XTHAL_SET_INTSET(v)    xthal_set_intset((v))
#define XTHAL_GET_INTERRUPT()  xthal_get_interrupt()


#else

#define XTHAL_GET_INTENABLE()
#define XTHAL_SET_INTENABLE(v)
#define XTHAL_SET_INTCLEAR(v)
#define XTHAL_SET_INTSET(v)
#define XTHAL_GET_INTERRUPT()

#endif /* XCHAL_HAVE_INTERRUPTS */
#endif /* XCHAL_HAVE_XEA2 */


/***************************   MISC   ***************************/

/* parasoft-begin-suppress MISRA2012-DIR-4_3-2 "Mixed C/assembly required here" */

/*
 * Note:  the GCC builtin __builtin_frame_address(0) (with an argument of zero)
 * is very similar but returns the frame pointer if there is one, otherwise
 * the stack pointer, rather than always returning the stack pointer as below.
 */
XT_INLINE uint32_t
xthal_get_sp(void)
{
  uint32_t sp;

  /*
   *  The "memory" ordering guards are to help ensure the current sp is read,
   *  not before or after any alloca or other sp movement.
   */
#if defined(__XCC__) && !defined(__clang__)
  /*
   *  The following avoids the unnecessary MOV instruction.
   */
  __asm__ __volatile__("":::"memory");
  {
    register uint32_t stackptr __asm__ ("a1");
    sp = stackptr;
  }
  __asm__ __volatile__("":::"memory");
#else
  /*  As of this writing, clang didn't support the above register syntax.  */
  __asm__("mov %0, sp" : "=a"(sp) :: "memory");
#endif

  return sp;
}

/* parasoft-end-suppress MISRA2012-DIR-4_3-2 "Mixed C/assembly required here" */
/* parasoft-end-suppress MISRA2012-RULE-20_7-2 "Many macros in this file cannot have parenthesized parameters" */

#endif /* not asm */
#endif /* XCHAL_HAVE_FUNC_SAFETY */
#endif /* CORE_MACROS_COMPAT_H */

