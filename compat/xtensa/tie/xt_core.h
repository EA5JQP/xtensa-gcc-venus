/*
 * GCC replacement for the Xtensa compiler's TIE intrinsic headers
 * (<xtensa/tie/xt_*.h>), which map XT_* intrinsics to xt-clang builtins.
 * Only the intrinsics this project uses, as inline assembly.
 *
 * SPDX-FileCopyrightText: 2026 ea5jqp
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#ifndef XT_GCC_COMPAT_CORE_H
#define XT_GCC_COMPAT_CORE_H

#if !defined(__ASSEMBLER__)	/* C only; also included from .S files */
#include <stdint.h>

#define XT__RSR(sr) ({ uint32_t v_; __asm__ volatile("rsr." #sr " %0" : "=a"(v_)); v_; })
#define XT__WSR(sr, v) __asm__ volatile("wsr." #sr " %0" :: "a"((uint32_t)(v)) : "memory")
#define XT__XSR(sr, v) ({ uint32_t v_ = (uint32_t)(v); __asm__ volatile("xsr." #sr " %0" : "+a"(v_) :: "memory"); v_; })

#define XT_RSR_PS()          XT__RSR(ps)
#define XT_WSR_PS(v)         XT__WSR(ps, v)
#define XT_RSR_INTENABLE()   XT__RSR(intenable)
#define XT_WSR_INTENABLE(v)  XT__WSR(intenable, v)
#define XT_RSR_EXCSAVE1()    XT__RSR(excsave1)
#define XT_WSR_EXCSAVE1(v)   XT__WSR(excsave1, v)
#define XT_XSR_EXCSAVE1(v)   XT__XSR(excsave1, v)
#define XT_RSR_MISC1()       XT__RSR(misc1)
#define XT_WSR_MISC1(v)      XT__WSR(misc1, v)
#define XT_XSR_MISC1(v)      XT__XSR(misc1, v)
#define XT_RSR_CCOUNT()      XT__RSR(ccount)
#define XT_RSR_CCOMPARE0()        XT__RSR(ccompare0)
#define XT_RSR_CCOMPARE1()        XT__RSR(ccompare1)
#define XT_RSR_CCOMPARE2()        XT__RSR(ccompare2)
#define XT_RSR_CCOMPARE3()        XT__RSR(ccompare3)
#define XT_RSR_CPENABLE()         XT__RSR(cpenable)
#define XT_RSR_INTERRUPT()        XT__RSR(interrupt)
#define XT_RSR_PRID()             XT__RSR(prid)
#define XT_RSR_LCOUNT()           XT__RSR(lcount)
#define XT_WSR_CCOMPARE0(v)       XT__WSR(ccompare0, v)
#define XT_WSR_CCOMPARE1(v)       XT__WSR(ccompare1, v)
#define XT_WSR_CCOMPARE2(v)       XT__WSR(ccompare2, v)
#define XT_WSR_CCOMPARE3(v)       XT__WSR(ccompare3, v)
#define XT_WSR_CCOUNT(v)          XT__WSR(ccount, v)
#define XT_WSR_CPENABLE(v)        XT__WSR(cpenable, v)
#define XT_WSR_INTSET(v)          XT__WSR(intset, v)
#define XT_WSR_INTCLEAR(v)        XT__WSR(intclear, v)
#define XT_WSR_LCOUNT(v)          XT__WSR(lcount, v)

/* PS, external registers */
#define XT_RSIL(level) ({ uint32_t ps_; __asm__ volatile("rsil %0, %1" : "=a"(ps_) : "i"(level) : "memory"); ps_; })
#define XT_XPS(a, b)   __asm__ volatile("xps %0, %1" :: "a"(a), "a"(b) : "memory")	/* XEA3 only */
#define XT_RER(reg)    ({ uint32_t v_; __asm__ volatile("rer %0, %1" : "=a"(v_) : "a"(reg)); v_; })
#define XT_WER(v, reg) __asm__ volatile("wer %0, %1" :: "a"(v), "a"(reg) : "memory")

/* Data cache: single lines and prefetches (address, immediate offset) */
#define XT_DHWB(a, o)  __asm__ volatile("dhwb %0, %1" :: "a"(a), "i"(o) : "memory")
#define XT_DHWBI(a, o) __asm__ volatile("dhwbi %0, %1" :: "a"(a), "i"(o) : "memory")
#define XT_DHI(a, o)   __asm__ volatile("dhi %0, %1" :: "a"(a), "i"(o) : "memory")
#define XT_DII(a, o)   __asm__ volatile("dii %0, %1" :: "a"(a), "i"(o) : "memory")
#define XT_DPFR(a, o)  __asm__ volatile("dpfr %0, %1" :: "a"(a), "i"(o))
#define XT_DPFW(a, o)  __asm__ volatile("dpfw %0, %1" :: "a"(a), "i"(o))
/* Block operations (address, size); only on cores with block prefetch, and
 * only assembled if a function using them is actually called. */
#define XT_DHI_B(a, s)   __asm__ volatile("dhi.b %0, %1" :: "a"(a), "a"(s) : "memory")
#define XT_DHWB_B(a, s)  __asm__ volatile("dhwb.b %0, %1" :: "a"(a), "a"(s) : "memory")
#define XT_DHWBI_B(a, s) __asm__ volatile("dhwbi.b %0, %1" :: "a"(a), "a"(s) : "memory")
#define XT_DPFR_B(a, s)  __asm__ volatile("dpfr.b %0, %1" :: "a"(a), "a"(s))
#define XT_DPFR_BF(a, s) __asm__ volatile("dpfr.bf %0, %1" :: "a"(a), "a"(s))
#define XT_DPFW_B(a, s)  __asm__ volatile("dpfw.b %0, %1" :: "a"(a), "a"(s))
#define XT_DPFW_BF(a, s) __asm__ volatile("dpfw.bf %0, %1" :: "a"(a), "a"(s))
#define XT_DPFM_B(a, s)  __asm__ volatile("dpfm.b %0, %1" :: "a"(a), "a"(s))
#define XT_DPFM_BF(a, s) __asm__ volatile("dpfm.bf %0, %1" :: "a"(a), "a"(s))
#define XT_PFEND_A()   __asm__ volatile("pfend.a" ::: "memory")
#define XT_PFEND_O()   __asm__ volatile("pfend.o" ::: "memory")
#define XT_PFNXT_F()   __asm__ volatile("pfnxt.f" ::: "memory")
#define XT_PFWAIT_A()  __asm__ volatile("pfwait.a" ::: "memory")
#define XT_PFWAIT_R()  __asm__ volatile("pfwait.r" ::: "memory")

/* Functions, not macros: some code also declares them (`extern void XT_ISYNC(void);`). */
static inline void XT_ISYNC(void) { __asm__ volatile("isync" ::: "memory"); }
static inline void XT_RSYNC(void) { __asm__ volatile("rsync" ::: "memory"); }
static inline void XT_ESYNC(void) { __asm__ volatile("esync" ::: "memory"); }
static inline void XT_DSYNC(void) { __asm__ volatile("dsync" ::: "memory"); }
static inline void XT_MEMW(void)  { __asm__ volatile("memw" ::: "memory"); }
#define XT_BREAK(i, j) __asm__ volatile("break %0, %1" :: "i"(i), "i"(j))

static inline uint32_t XT_NSAU(uint32_t x)
{
	uint32_t r;
	__asm__("nsau %0, %1" : "=a"(r) : "a"(x));
	return r;
}

#endif /* !__ASSEMBLER__ */
#endif
