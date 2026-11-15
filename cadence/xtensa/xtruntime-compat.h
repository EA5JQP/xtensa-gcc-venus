/*
 * xtruntime-compat.h  --  general C definitions for single-threaded run-time
 * (non-safety-certified and backward compatibility support)
 *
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

#ifndef XTRUNTIME_COMPAT_H
#define XTRUNTIME_COMPAT_H

#ifndef XTRUNTIME_H
#error "Do not include this file directly. Include <xtensa/xtruntime.h>."
#endif

/* parasoft-begin-suppress ALL "This file not MISRA checked." */

#if !defined(_ASMLANGUAGE) && !defined(__ASSEMBLER__)

#ifdef __cplusplus
extern "C" {
#endif

/*  Older API only available for backward compatibility, not available
    for safety-enabled configs. */
#if !XCHAL_HAVE_FUNC_SAFETY

#if defined(__cplusplus)
typedef void (_xtos_handler_func)(...);
#else
typedef void (_xtos_handler_func)();
#endif
typedef _xtos_handler_func *_xtos_handler;

XT_INLINE void
_xtos_interrupt_enable(unsigned int intnum)
{
    xtos_interrupt_enable(intnum);
}

XT_INLINE void
_xtos_interrupt_disable(unsigned int intnum)
{
    xtos_interrupt_disable(intnum);
}

XT_INLINE void
_xtos_interrupt_trigger(unsigned int intnum)
{
    xtos_interrupt_trigger(intnum);
}

XT_INLINE void
_xtos_interrupt_clear(unsigned int intnum)
{
    xtos_interrupt_clear(intnum);
}

XT_INLINE _xtos_handler
_xtos_set_interrupt_handler( int intnum, _xtos_handler handler )
{
    _xtos_handler old;

    xtos_set_interrupt_handler(intnum, (xtos_handler)handler, NULL, (xtos_handler *)&old);
    return old;
}

XT_INLINE _xtos_handler
_xtos_set_interrupt_handler_arg( int intnum, _xtos_handler handler, void *arg )
{
    _xtos_handler old;

    xtos_set_interrupt_handler(intnum, (xtos_handler)handler, arg, (xtos_handler *)&old);
    return old;
}

XT_INLINE _xtos_handler
_xtos_set_exception_handler( int excnum, _xtos_handler handler )
{
    _xtos_handler old;

    xtos_set_exception_handler( excnum, (xtos_handler)handler, (xtos_handler *)&old);
    return old;
}

XT_INLINE void
_xtos_memep_initrams( void )
{
    xtos_memep_initrams();
}

XT_INLINE void
_xtos_memep_enable( int flags )
{
    xtos_memep_enable(flags);
}

XT_INLINE unsigned
_xtos_set_intlevel( int intlevel )
{
    return xtos_set_intlevel((unsigned int) intlevel);
}

XT_INLINE unsigned
_xtos_set_min_intlevel( int intlevel )
{
    return xtos_set_min_intlevel((unsigned int) intlevel);
}

XT_INLINE void
_xtos_restore_intlevel( unsigned restoreval )
{
    xtos_restore_intlevel(restoreval);
}

XT_INLINE void
_xtos_restore_just_intlevel( unsigned restoreval )
{
    xtos_restore_just_intlevel(restoreval);
}

/* PSO functions */

#define _xtos_core_save         xtos_core_save
#define _xtos_core_restore      xtos_core_restore
#define _xtos_core_shutoff      xtos_core_shutoff

int32_t
xtos_core_shutoff( uint32_t flags );
int32_t
xtos_core_save( uint32_t        flags,
                XtosCoreState * savearea,
                void *          code );
void
xtos_core_restore( uint32_t        retvalue,
                   XtosCoreState * savearea );

/* SIMC barrier functions */

/* This barrier construct is only usable in the single image multicore (SIMC)
   model supported by XTOS. It requires the PRID register to be configured.
   It also requires that the cores in the multicore cluster have consecutive
   core IDs starting at 0 with no gaps in between. For example, a cluster with
   6 cores must have core IDs 0-5.

   The barrier objects must be placed in shared memory. They can be placed in
   cached memory only if hardware cache coherence is available. Otherwise they
   must be placed in uncached memory.

   A barrier is initialized by calling xtos_barrier_init with the count of the
   number of cores that will participate. Calling xtos_barrier_wait will make
   the caller wait until all participating cores have arrived at the barrier.
   The last core to decrement the barrier value will be core 0, and when this
   happens all the cores are released past the barrier. The xtos_barrier_sync
   function allows the barrier to be used for mutual exclusion. When a call to
   this function returns, the calling core 'owns' the barrier, and can execute
   code without interference. All the other cores are either waiting at the
   barrier or have not arrived there yet.

   A barrier object must be defined like this:

      xtos_barrier  bar0;

   The variable must be declared in global or static scope since it has to be
   placed in a specific section. It cannot be allocated on the stack.

   xtos_barrier_init must be called before any sync/wait calls are made on the
   barrier. Normally core0 would init any barriers before the other cores are
   released from reset.

*/

typedef volatile uint32_t xtos_barrier_;
typedef xtos_barrier_ *   xtos_barrier_p;

#define xtos_barrier    xtos_barrier_ __attribute__ ((section(".xtos.lock")))

XT_INLINE void
xtos_barrier_init(xtos_barrier_p pbar, uint32_t num_cores)
{
    *pbar = num_cores;
#pragma flush
}

XT_INLINE int32_t
xtos_barrier_sync(xtos_barrier_p pbar)
{
#if XCHAL_HAVE_PRID
    uint32_t id = xthal_get_coreid();
    
    if (*pbar < id) {
        return -1;
    }
    
    while (*pbar > (id + 1U));
#pragma flush
    return 0;
#else
    return -1;
#endif
}

XT_INLINE int32_t
xtos_barrier_wait(xtos_barrier_p pbar)
{
#if XCHAL_HAVE_PRID
    uint32_t id = xthal_get_coreid();

    if (*pbar <= id) {
        return -1;
    }

    while (*pbar > (id + 1U));

    *pbar = id;
#pragma flush
    while (*pbar != 0U);
#pragma flush
    return 0;
#else
    return -1;
#endif
}

/* SIMC mutex functions */

/* This mutex construct is meant to be usable in the single image multicore
   (SIMC) model supported by XTOS. It requires the Exclusive Store and PRID
   options to be present.

   The mutex objects must be placed in shared memory. They can be placed in
   cached memory only if hardware cache coherence is available. Otherwise they
   must be placed in uncached memory.

   A mutex object must be defined like this:

      xtos_mutex  mutex0;

   The variable must be declared in global or static scope since it has to be
   placed in a specific section. It cannot be allocated on the stack.

   xtos_mutex_init must be called to initialize the mutex before it is used.
   Normally core0 would init any mutexes before the other cores are released
   from reset.

 */

typedef struct xtos_mutex_ {
    uint32_t owner;
    uint32_t count;
} xtos_mutex_;

typedef xtos_mutex_ *   xtos_mutex_p;

#define xtos_mutex      xtos_mutex_ __attribute__ ((section(".xtos.lock")))

/*
 * Initialize the mutex.
 */
void
xtos_mutex_init(xtos_mutex_p pmtx);

/*
 * Lock the mutex, busy wait until lock acquired. Can be called repeatedly
 * to lock an already owned mutex. Note the locking is not protected against
 * interrupts. This is a potentially blocking function and should not be
 * called from an interrupt handler anyway.
 */
int32_t
xtos_mutex_lock(xtos_mutex_p pmtx);

/*
 * Unlock the mutex. Can be called repeatedly to unlock the same mutex.
 * The lock is only released when the lock count goes to zero.
 */
int32_t
xtos_mutex_unlock(xtos_mutex_p pmtx);


#endif /* XCHAL_HAVE_FUNC_SAFETY */

#ifdef __cplusplus
}
#endif

#endif /* !_ASMLANGUAGE && !__ASSEMBLER__ */

/* parasoft-end-suppress ALL "This file not MISRA checked." */

#endif /* XTRUNTIME_COMPAT_H */

