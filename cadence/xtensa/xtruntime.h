/*
 * xtruntime.h  --  general C definitions for single-threaded run-time
 */

/*
 * Copyright (c) 2002-2018 Cadence Design Systems, Inc.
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

#ifndef XTRUNTIME_H
#define XTRUNTIME_H

#include <xtensa/config/core.h>
#include <xtensa/xtruntime-core-state.h>
#include <xtensa/core-macros.h>
#include <xtensa/xtensa-types.h>

#if XCHAL_HAVE_XEA3
#include <xtensa/intctrl.h>
#endif


#ifndef XTSTR
#define I_XTSTR(x)	# x
#define XTSTR(x)	I_XTSTR(x)
#endif

#if !defined(_ASMLANGUAGE) && !defined(__ASSEMBLER__)

#ifdef __cplusplus
extern "C" {
#endif

/*  Typedefs for interrupt/exception handler function / function pointer. */
typedef void (xtos_handler_func)(void *arg);
typedef xtos_handler_func * xtos_handler;

/*
 *  XTOS_SET_INTLEVEL() sets the current interrupt level.
 *  The 'intlevel' parameter must be a constant.
 *  This macro returns a 32-bit value that must be passed to
 *  XTOS_RESTORE_INTLEVEL() to restore the previous interrupt level.
 *  XTOS_RESTORE_JUST_INTLEVEL() also does this, but in XEA2 configs
 *  it restores only PS.INTLEVEL rather than the entire PS register
 *  and thus is slower.
 */
#if !XCHAL_HAVE_INTERRUPTS

# define XTOS_SET_INTLEVEL(intlevel)		0
# define XTOS_SET_MIN_INTLEVEL(intlevel)	0
# define XTOS_RESTORE_INTLEVEL(restoreval)
# define XTOS_RESTORE_JUST_INTLEVEL(restoreval)

#elif XCHAL_HAVE_XEA2

/*  These macros are sometimes used to delineate critical sections of code.  */
/*  The intrinsics used here are treated as memory barriers by the compiler. */

# define XTOS_SET_INTLEVEL(intlevel)		(uint32_t)(XT_RSIL(intlevel))

# define XTOS_RESTORE_INTLEVEL(rval)		{ \
						  XT_WSR_PS(rval); \
						  XT_RSYNC(); \
						}

# define XTOS_RESTORE_JUST_INTLEVEL(rval)	xtos_set_intlevel(rval)

# define XTOS_SET_MIN_INTLEVEL(intlevel)	{ \
						  uint32_t tmp = XT_RSR_PS(); \
						  if (((intlevel) & 0xF) >= (tmp & 0xF)) { \
						    XT_RSIL(intlevel); \
						  } \
						  tmp; \
						}

#elif XCHAL_HAVE_XEA3
/* XEA3 versions */

XT_INLINE uint32_t
XTOS_DISABLE_INTERRUPTS(void)
{
    return xthal_disable_interrupts();
}

XT_INLINE void
XTOS_RESTORE_INTERRUPTS(uint32_t flag)
{
    xthal_restore_interrupts(flag);
}

/*
 *  Sets the current interrupt priority level to 'level'. Interrupts at this
 *  level and lower levels will be masked by the interrupt controller. Note that
 *  this level is set at the interrupt controller unlike in XEA2 where it was set
 *  in the PS register. The function returns the previous priority level.
 *
 *  The 'level' parameter must range between 0 and 255.
 */
XT_INLINE uint32_t
XTOS_SET_INTLEVEL(uint32_t level)               /* parasoft-suppress MISRA2012-RULE-5_5_c99-2 "Required for compatibility" */
{
    return xthal_intlevel_set(level);
}

/*
 *  Sets the current interrupt priority level to 'level', only if 'level'
 *  is higher than the existing priority level. This function can raise
 *  the priority level or leave it unchanged but will never lower it.
 *
 *  The 'level' parameter must range between 0 and 255.
 */
XT_INLINE uint32_t
XTOS_SET_MIN_INTLEVEL(uint32_t level)           /* parasoft-suppress MISRA2012-RULE-5_5_c99-2 "Required for compatibility" */
{
    return xthal_intlevel_set_min(level);
}

/* Present for backward compatibility. */
XT_INLINE void
XTOS_RESTORE_INTLEVEL(uint32_t level)           /* parasoft-suppress MISRA2012-RULE-5_5_c99-2 "Required for compatibility" */
{
    (void) XTOS_SET_INTLEVEL(level);
}

/* Present for backward compatibility. */
XT_INLINE void
XTOS_RESTORE_JUST_INTLEVEL(uint32_t level)      /* parasoft-suppress MISRA2012-RULE-5_5_c99-2 "Required for compatibility" */
{
    (void) XTOS_SET_INTLEVEL(level);
}

#endif

/*
 *  The following macros build upon the above.  They are generally used
 *  instead of invoking the SET_INTLEVEL and SET_MIN_INTLEVEL macros directly.
 *  They all return a value that can be used with XTOS_RESTORE_INTLEVEL()
 *  or xtos_restore_intlevel() or xtos_restore_just_intlevel() to restore
 *  the effective interrupt level to what it was before the macro was invoked.
 *  In XEA2, the DISABLE macros are much faster than the MASK macros
 *  (in all configs, DISABLE sets the effective interrupt level, whereas MASK
 *  makes ensures the effective interrupt level is at least the level given
 *  without lowering it; in XEA2 with INTENABLE virtualization, these macros
 *  affect PS.INTLEVEL only, not the virtual priority, so DISABLE has partial
 *  MASK semantics).
 */

#if (XCHAL_HAVE_XEA1 || XCHAL_HAVE_XEA2)

/*  Enable all interrupts (those activated with xtos_interrupt_enable()):  */
#define XTOS_ENABLE_INTERRUPTS		XTOS_SET_INTLEVEL(0)
/*  Disable low priority level interrupts (they can interact with the OS):  */
#define XTOS_DISABLE_LOWPRI_INTERRUPTS	XTOS_SET_INTLEVEL(XCHAL_NUM_LOWPRI_LEVELS)
#define XTOS_MASK_LOWPRI_INTERRUPTS	XTOS_SET_MIN_INTLEVEL(XCHAL_NUM_LOWPRI_LEVELS)
/*  Disable interrupts that can interact with the OS:  */
#define XTOS_DISABLE_EXCM_INTERRUPTS	XTOS_SET_INTLEVEL(XCHAL_EXCM_LEVEL)
#define XTOS_MASK_EXCM_INTERRUPTS	XTOS_SET_MIN_INTLEVEL(XCHAL_EXCM_LEVEL)
/*  Disable ALL interrupts (not for common use, particularly if one's processor
 *  configuration has high-level interrupts and one cares about their latency):  */
#define XTOS_DISABLE_ALL_INTERRUPTS	XTOS_SET_INTLEVEL(15)

#elif XCHAL_HAVE_XEA3

/*
 *  These macros affect all interrupts by manipulating the PS.DI flag.
 */

/* Enable all (active) interrupts. */
#define XTOS_ENABLE_INTERRUPTS                  XTOS_RESTORE_INTERRUPTS(0)

/* Disable ALL interrupts. To be used with care. */
#define XTOS_DISABLE_ALL_INTERRUPTS             XTOS_DISABLE_INTERRUPTS()

#endif

/*  Current XTOS API. Use these instead of the older deprecated functions.  */

/*  Interrupt manipulation */

int32_t
xtos_set_interrupt_handler( uint32_t        intnum,
                            xtos_handler    handler,
                            void *          param,
                            xtos_handler *  pprev );

int32_t
xtos_set_exception_handler( uint32_t        excnum,
                            xtos_handler    handler,
                            xtos_handler *  pprev );

int32_t
xtos_interrupt_enable( uint32_t intnum );
int32_t
xtos_interrupt_disable( uint32_t intnum );
int32_t
xtos_interrupt_enabled( uint32_t intnum );

int32_t
xtos_interrupt_trigger( uint32_t intnum );

int32_t
xtos_interrupt_clear( uint32_t intnum );

/*  Interrupt level manipulation */

XT_INLINE uint32_t
xtos_set_intlevel( uint32_t intlevel )              /* parasoft-suppress MISRA2012-DIR-4_5-4 "Required for compatibility" */
{
    return xthal_intlevel_set(intlevel);
}

XT_INLINE uint32_t
xtos_set_min_intlevel( uint32_t intlevel )          /* parasoft-suppress MISRA2012-DIR-4_5-4 "Required for compatibility" */
{
    return xthal_intlevel_set_min(intlevel);
}

XT_INLINE void
xtos_restore_intlevel( uint32_t restoreval )        /* parasoft-suppress MISRA2012-DIR-4_5-4 "Required for compatibility" */
{
    (void) xthal_intlevel_set(restoreval);
}

XT_INLINE void
xtos_restore_just_intlevel( uint32_t restoreval )   /* parasoft-suppress MISRA2012-DIR-4_5-4 "Required for compatibility" */
{
    xtos_restore_intlevel(restoreval);
}

/* Memory ECC/parity functions */

void
xtos_memep_initrams( void );
void
xtos_memep_enable( uint32_t flags );


/*  For use with the tiny LSP (see LSP reference manual).  */
#if XCHAL_NUM_INTLEVELS >= 1
void		xtos_dispatch_level1_interrupts( void );
#endif
#if XCHAL_NUM_INTLEVELS >= 2
void		xtos_dispatch_level2_interrupts( void );
#endif
#if XCHAL_NUM_INTLEVELS >= 3
void		xtos_dispatch_level3_interrupts( void );
#endif
#if XCHAL_NUM_INTLEVELS >= 4
void		xtos_dispatch_level4_interrupts( void );
#endif
#if XCHAL_NUM_INTLEVELS >= 5
void		xtos_dispatch_level5_interrupts( void );
#endif
#if XCHAL_NUM_INTLEVELS >= 6
void		xtos_dispatch_level6_interrupts( void );
#endif

#if XCHAL_HAVE_XEA3

/* parasoft-begin-suppress MISRA2012-RULE-20_7 "Cannot apply MISRA rules to assembly macro" */

/*
 *  Declare stack for double exception handlers (which must be call0 ABI only).
 *  Use assembler, so can align properly, and point to its end:
 */
#define XTOS_DOUBLE_HANDLER_STACK(handler,stacksize)	XTOS_DOUBLE_HANDLER_STACK_SEC(handler,stacksize,".Double.bss")
#define XTOS_DOUBLE_HANDLER_STACK_SEC(handler,stacksize,section) \
	__asm__("	.pushsection " section ", \"a\"\n" \
		"	.align	16\n" \
		"	.extern	_DoubleExceptionHandlerFull	// reference to pull in full handler ...\n" \
		"	.extern	" #handler "	// user-provided call0-ABI C handler\n" \
		/*"	.global	pull_double\n"*/ \
		"	.set	pull_double, _DoubleExceptionHandlerFull\n" \
		"	.global	_DoubleExceptionCall0Handler\n" \
		"	.set	_DoubleExceptionCall0Handler, " #handler "\n" \
		"	.global	_DoubleExceptionStackBase\n" \
		"_DoubleExceptionStack:\n" \
		"	.space	" #stacksize "\n" \
		"	.align	16\n" \
		"_DoubleExceptionStackBase:\n" \
		"	.popsection\n" \
		)

/* parasoft-end-suppress MISRA2012-RULE-20_7 "Cannot apply MISRA rules to assembly macro" */

#endif

#ifdef __cplusplus
}
#endif

#endif /* !_ASMLANGUAGE && !__ASSEMBLER__ */

#if !XCHAL_HAVE_FUNC_SAFETY
#include <xtensa/xtruntime-compat.h>	/* parasoft-suppress MISRA2012-RULE-20_1 "Needed for backward compatibility" */
#endif

#endif /* XTRUNTIME_H */

