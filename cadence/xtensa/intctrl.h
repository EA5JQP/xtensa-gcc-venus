
/* xtensa/intctrl.h -- Xtensa interrupt controller register definitions */

/*
 * Copyright (c) 2003-2015 Cadence Design Systems, Inc.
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

#ifndef XTENSA_INTCTRL_H
#define XTENSA_INTCTRL_H

#include <xtensa/xtensa-types.h>
#include <xtensa/config/core-isa.h>

#if (XCHAL_HAVE_XEA3 && XCHAL_HAVE_INTERRUPTS)

/* Interrupt controller register addresses (ERI) */

#define	IC_REGBASE			UINT32_C(0x00120000)

/* General config and control registers */

#define	ICREG_CFG			(IC_REGBASE + UINT32_C(0x00))
#define	ICREG_GLOBCTRL			(IC_REGBASE + UINT32_C(0x04))
#define	ICREG_CURPRI			(IC_REGBASE + UINT32_C(0x08))
#define	ICREG_NEXTEXP			(IC_REGBASE + UINT32_C(0x10))
#define	ICREG_HIGHESTPRI		(IC_REGBASE + UINT32_C(0x20))
#define	ICREG_HIGHESTNUM		(IC_REGBASE + UINT32_C(0x24))
#define	ICREG_SECONDPRI			(IC_REGBASE + UINT32_C(0x28))
#define	ICREG_SECONDNUM			(IC_REGBASE + UINT32_C(0x2C))

/* Per-interrupt control/status registers */

#define	IC_CTRLBASE			(IC_REGBASE + UINT32_C(0x2000))
#define	IC_CTRLREG(num)			(IC_CTRLBASE + (UINT32_C(4) * (num)))

/* Register bit definitions */

/* Mask value to "lock" NMI state */
#define	IC_CTRL_NMILOCK			UINT32_C(0x00000100)

#define	INTCTRL_ENABLE_SHIFT		UINT32_C(0)
#define	INTCTRL_ENABLE			UINT32_C(0x1)
#define	INTCTRL_PENDING_SHIFT		UINT32_C(1)
#define	INTCTRL_PENDING			UINT32_C(0x2)
#define	INTCTRL_ACTIVE_SHIFT		UINT32_C(2)
#define	INTCTRL_ACTIVE			UINT32_C(0x4)
#define	INTCTRL_FAIRNESS_SHIFT		UINT32_C(3)
#define	INTCTRL_FAIRNESS		UINT32_C(0x8)
#define	INTCTRL_SENS_SHIFT		UINT32_C(4)
#define	INTCTRL_SENS			UINT32_C(0x10)
#define	INTCTRL_ENPEND_SHIFT		UINT32_C(7)
#define	INTCTRL_ENPEND			UINT32_C(0x80)
#define	INTCTRL_TYPE_SHIFT		UINT32_C(13)
#define	INTCTRL_TYPE_MASK		UINT32_C(0x6000)
#define	INTCTRL_PRIO_SHIFT		UINT32_C(16)
#define	INTCTRL_PRIO_MASK		UINT32_C(0xFF0000)

#define	INTCTRL_ENABLE_WRITE		UINT32_C(0x00000100)
#define	INTCTRL_PEND_WRITE		UINT32_C(0x00000200)
#define	INTCTRL_ACTIVE_WRITE		UINT32_C(0x00000400)
#define	INTCTRL_FAIRNESS_WRITE		UINT32_C(0x00000800)
#define	INTCTRL_SENS_WRITE		UINT32_C(0x00001000)
#define	INTCTRL_PRIO_WRITE		UINT32_C(0x00008000)

#define	INTCTRL_WREN_MASK		UINT32_C(0x00009F00)

#endif /* XCHAL_HAVE_XEA3 && XCHAL_HAVE_INTERRUPTS */

#endif /* XTENSA_INTCTRL_H */

