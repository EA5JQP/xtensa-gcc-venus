/*
 * L2-cc-regs.h -- definitions for the (NX) L2 cache controller
 */

/*
 * Copyright (c) 2016 Cadence Design Systems, Inc.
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

#ifndef XTENSA_L2CCREGS_H
#define XTENSA_L2CCREGS_H

#include <xtensa/xtensa-versions.h>
#include "xtensa/config/core.h"

#define L2CC_DUAL_CTRL_REG (XCHAL_HW_MIN_VERSION >= XTENSA_HWVERSION_NX1_1_0)

/* XTSubSystem control registers.  These should probably go in a different file tbd.
 *
 */
#define XTSUB_BASE              UINT32_C(0xfc000)
#define XTSUB_RUN_ON_RESET      UINT32_C(0x3020)
#define XTSUB_RUN_ALL_CORES     ((1 << XCHAL_L2CC_NUM_CORES) - UINT32_C(2))

/*
 *  L2 controller register offsets (memory-mapped).
 *  (In target code, base address is available as XCHAL_L2_PADDR
 *   in <xtensa/config/core.h>.)
 */
#define L2CC_REG_TOP_CTRL	0x000	/* top control */
#define L2CC_REG_COHERENCE_CTRL 0x004   /* Coherence control */
#define L2CC_REG_RAM_CTRL	0x010	/* RAM and cache control */
#define L2CC_REG_RAM_CTRL_INIT	0x020	/* RAM and cache control (with init) */
#define L2CC_REG_OP_SIZE	0x030	/* cache operation block size */
#if (L2CC_DUAL_CTRL_REG)
#define L2CC_REG_COH_CTL	0x004   /* L2 coherence control */
#define L2CC_REG_OP_CTRL1	0x034	/* cache operation control */
#define L2CC_REG_OP_CTRL2	0x038	/* cache operation control */
#define L2CC_REG_CANCEL		0x03C	/* writing (anything) cancels LG mode op */
#define L2CC_REG_OP_DOWNGRADE	L2CC_REG_OP_CTRL1
#define L2CC_REG_OP_PREFETCH	L2CC_REG_OP_CTRL2
#else
#define L2CC_REG_OP_CTRL	0x034	/* cache operation control */
#define L2CC_REG_CANCEL		0x038	/* writing (anything) cancels LG mode op */
#define L2CC_REG_OP_DOWNGRADE	L2CC_REG_OP_CTRL
#define L2CC_REG_OP_PREFETCH	L2CC_REG_OP_CTRL
#endif
#define L2CC_REG_DIRECT_CTRL	0x050	/* direct access control */
#define L2CC_REG_DIRECT_DATA	0x200	/* direct access data registers (200-23F) */
#define L2CC_REG_POWER_CTRL	0x060	/* power shut off control */
#define L2CC_REG_SLEEP_CTRL	0x070	/* memory sleep control */
#define L2CC_REG_CYCLE_COUNT	0x080	/* cycle counter */
#define L2CC_REG_READ_COUNT	0x090	/* read request counter */
#define L2CC_REG_WRITE_COUNT	0x0a0	/* write request counter */
#define L2CC_REG_HIT_COUNT	0x0b0	/* cache hit counter */
#define L2CC_REG_RAM_COUNT	0x0c0	/* RAM access counter */
#define L2CC_REG_BUSY_COUNT	0x0d0	/* L2CC busy counter */
#define L2CC_REG_RAM_ECC_COUNT	0x0e0	/* memory ECC error counter */
#define L2CC_REG_BUS_ECC_COUNT	0x0f0	/* master bus ECC error counter */
#define L2CC_REG_CTRL		0x100	/* L2CC control */
#define L2CC_REG_STATUS		0x110	/* L2CC status */
#define L2CC_REG_ECC_STATUS	0x114   /* L2CC ECC status */
#define L2CC_REG_STATUS_COUNT	0x120	/* status count */
#define L2CC_REG_ADDRESS	0x130	/* event address */
#define L2CC_REG_PERFCTR_BASE	0x140	/* perf counter base address */
#define L2CC_REG_PERFCTL_BASE	0x180	/* perf control base address */
#define L2CC_REG_PERFSTATUS	0x1C0	/* perf counter global status */

//  L2CC_REG_TOP_CTRL:
#define L2CC_TOP_MEMORY_ECC_ENABLE		0x00100000
#define L2CC_TOP_MEMORY_ECC_ENABLE_SHIFT	20
#define L2CC_TOP_PLRU_EN			0x00400000	/* 0=random 1=PLRU cache line replac. */
#define L2CC_TOP_PLRU_EN_SHIFT			22
#define L2CC_TOP_MEMORY_ECC_TEST		0x00800000
#define L2CC_TOP_MEMORY_ECC_TEST_SHIFT		23
//  Bits 0..21 not yet implemented

// L2CC_REG_RAM_CTRL[_INIT]:
#define L2CC_RAM_SIZE_MASK	0x0000001F	/* L2 RAM size log2-1 (size = 2^(field+1)) */
#define L2CC_RAM_SIZE_NONE	0x00000000		/* L2RAM disabled (zero-sized) */
#define L2CC_RAM_SIZE_LOG2(n)	((n) & L2CC_RAM_SIZE_MASK)		/* n = 7..31 = log2(size) */
#define L2CC_RAM_SIZE_RES_MASK	0x000000E0	/* L2 RAM size fraction (0=full, else=(8+field)/16) */
#define L2CC_RAM_SIZE_RES(n)	(((n) << 5) & L2CC_RAM_SIZE_RES_MASK)	/* n = 9..16 (sixteenths) */
#define L2CC_CACHE_SIZE_MASK	0x00000700	/* cache size (0..4=none,1/8,1/4,1/2,full) */
#define L2CC_CACHE_SIZE_NONE	0x00000000
#define L2CC_CACHE_SIZE_8TH	0x00000100
#define L2CC_CACHE_SIZE_4TH	0x00000200
#define L2CC_CACHE_SIZE_HALF	0x00000300
#define L2CC_CACHE_SIZE_FULL	0x00000400
#define L2CC_TAGINIT		0x00000800	/* 1=one time init tags (RAM_CTRL_INIT only) */
#define L2CC_RAM_BASE_MASK	0xFFFF0000	/* base physical address of L2 RAM */
#define L2CC_RAM_BASE(paddr)	((paddr) & L2CC_RAM_BASE_MASK)

// L2CC_REG_OP_SIZE (must be written before OP_CTRL if more than one line acted upon; ignored for _INIT):
#define L2CC_OP_SIZE_MASK	0x00FFFFC0	/* number of OP lines minus one */
#define L2CC_OP_SIZE(size)	(((n)-1) & L2CC_OP_SIZE_MASK)

#if XCHAL_L2RAM_ONLY
#elif L2CC_DUAL_CTRL_REG
// L2CC_REG_OP_CTRL1:
#define L2CC_OP_INIT		0x00000000		/* cache init (invalidate all tags) */
#define L2CC_OP_INDEX_INVAL	0x00000001		/* indexed invalidate */
#define L2CC_OP_INDEX_WBACK_INV	0x00000002		/* indexed writeback+invalidate */
#define L2CC_OP_INDEX_WRITEBACK	0x00000003		/* indexed writeback */
#define L2CC_OP_L2RAM_INIT	0x00000004		/* Invalidate tags for L2RAM coherent L2RAM only*/
#define L2CC_OP_HIT_INVAL	0x00000009		/* invalidate, by physical addr */
#define L2CC_OP_HIT_WBACK_INV	0x0000000a		/* writeback+invalidate, by physical addr */
#define L2CC_OP_HIT_WRITEBACK	0x0000000b		/* writeback, by physical addr */

// L2CC_REG_OP_CTRL2
#define L2CC_OP_HIT_PREFETCH	0x00000000		/* prefetch - */
#define L2CC_OP_HIT_LOCK	0x00000008		/* prefetch and lock*/

#define L2CC_OP_INDEX_UNLOCK	0x00000004		/* indexed unlock */
#define L2CC_OP_HIT_UNLOCK	0x0000000c 		/* unlock by addr */

#define L2CC_OP_INDEX_UNLOCK_INV	0x00000005	/* indexed unlock+inv */
#define L2CC_OP_HIT_UNLOCK_INV		0x0000000d 	/* unlock+inv by addr */

#define L2CC_OP_INDEX_UNLOCK_WB		0x00000006	/* indexed unlock+wb */
#define L2CC_OP_HIT_UNLOCK_WB		0x0000000e 	/* unlock+wb by addr */

#define L2CC_OP_INDEX_UNLOCK_WBI	0x00000007	/* indexed unlock+wb+inv */
#define L2CC_OP_HIT_UNLOCK_WBI		0x0000000f 	/* unlock+wb+inv by addr */

#else
// L2CC_REG_OP_CTRL:
#define L2CC_OP_MASK		0x0000000b	/* cache OP: */
#define L2CC_OP_INIT		0x00000000		/* cache init (invalidate all tags) */
#define L2CC_OP_INDEX_INVAL	0x00000001		/* indexed invalidate */
#define L2CC_OP_INDEX_WBACK_INV	0x00000002		/* indexed writeback+invalidate */
#define L2CC_OP_INDEX_WRITEBACK	0x00000003		/* indexed writeback */
#define L2CC_OP_INDEX_UNLOCK	0x00000006		/* indexed unlock */
#define L2CC_OP_HIT_INVAL	0x00000009		/* invalidate, by physical addr */
#define L2CC_OP_HIT_WBACK_INV	0x0000000a		/* writeback+invalidate, by physical addr */
#define L2CC_OP_HIT_WRITEBACK	0x0000000b		/* writeback, by physical addr */
#define L2CC_OP_HIT_PREFETCH	0x0000000c 		/* prefetch by addr */
#define L2CC_OP_HIT_LOCK	0x0000000d 		/* prefetch and lock by addr */
#define L2CC_OP_HIT_UNLOCK	0x0000000e 		/* unlock lock by addr */
#endif

#define L2CC_OP_ADDR_MASK	0xFFFFFFC0	/* cache OP start (physical address or index) */
#define L2CC_OP_ADDR(paddr)	((paddr) & L2CC_OP_ADDR_MASK)

// L2CC_REG_DIRECT_CTRL:
#define L2CC_DIRECT_OP_MASK	0x0000000b	/* cache direct access operation */
#define L2CC_DIRECT_INDEX_DATA	0x00000000		/* cache line data direct access by index */
#define L2CC_DIRECT_INDEX_TAG	0x00000001		/* cache line tag  direct access by index */
#define L2CC_DIRECT_HIT_DATA	0x00000008		/* cache line data direct access by phys addr */
#define L2CC_DIRECT_HIT_TAG	0x00000009		/* cache line tag  direct access by phys addr */
#define L2CC_DIRECT_ADDR_MASK	0xFFFFFFC0	/* cache direct access start (physical address or index) */
#define L2CC_DIRECT_ADDR(paddr)	((paddr) & L2CC_DIRECT_ADDR_MASK)

// L2CC_REG_POWER_CTRL (is "power" a misnomer?):
#define L2CC_POFF_CORE_MASK	0x0000000F	/* put interface to core n=0..3 to sleep */
#define L2CC_POFF_SLAVE		0x00000010	/* put slave port to sleep */
#define L2CC_POFF_SLAVE_SHIFT		4
#define L2CC_POFF_MASTER	0x00000020	/* put master port to sleep */
#define L2CC_POFF_MASTER_SHIFT		5
#define L2CC_PON_CORE_MASK	0x00000F00	/* wake up interface to core n=0..3 */
#define L2CC_PON_SLAVE		0x00001000	/* wake up slave port */
#define L2CC_PON_SLAVE_SHIFT		12
#define L2CC_PON_MASTER		0x00002000	/* wake up master port */
#define L2CC_PON_MASTER_SHIFT		13

// L2CC_REG_SLEEP_CTRL:
#define L2CC_SLEEP_MODE(n,mode)	(((mode)&0xF) << ((n)*4))	/* put SRAM block 'n'=0..7 in sleep mode 'mode'=0..15 */

// L2CC_REG_RAM_ECC_COUNT:
#define L2CC_RAM_ECC_TAG_MASK	0x0000FFFF	/* count of Cache Tag RAM ECC errors */
#define L2CC_RAM_ECC_CACHE_MASK	0xFFFF0000	/* count of Cache Data RAM ECC errors */

// L2CC_REG_BUS_ECC_COUNT:
#define L2CC_BUS_ECC_MASK	0x0000FFFF	/* count of bus ECC errors */

// L2CC_REG_CTRL:
#define L2CC_CTRL_PERF_EV_DIS	0x00001000	/* perf counter saturate event disable */
#define L2CC_CTRL_PERF_ENABLE	0x00008000	/* perf counter enable */
#define L2CC_CTRL_PERF_ID_MASK	0x000F0000	/* ID of master to use for perf counting */
#define L2CC_CTRL_PERF_ID(n)	(((n)<<16) & L2CC_CTRL_PERF_ID_MASK)
#define L2CC_CTRL_PERF_ALL	L2CC_CTRL_PERF_ID(0)		/* all */
#define L2CC_CTRL_PERF_CORED(n)	L2CC_CTRL_PERF_ID(1+((n)&3))	/* core n=0..3 data port */
#define L2CC_CTRL_PERF_COREI(n)	L2CC_CTRL_PERF_ID(5+((n)&3))	/* core n=0..3 instruction port */
#define L2CC_CTRL_PERF_SNOOP	L2CC_CTRL_PERF_ID(9)		/* master snoop */
#define L2CC_CTRL_PERF_SLAVE	L2CC_CTRL_PERF_ID(10)		/* slave interface */
#define L2CC_CTRL_PERF_REG	L2CC_CTRL_PERF_ID(11)		/* register cache OP */
#define L2CC_CTRL_PERF_TYPE	0x00300000	/* types of accesses to count */
#define L2CC_CTRL_PERF_BOTH	0x00000000		/* all accesses (cacheable and non-cacheable) */
#define L2CC_CTRL_PERF_CACHED	0x00100000		/* cacheable accesses */
#define L2CC_CTRL_PERF_UNCACHED	0x00200000		/* non-cacheable accesses */

// L2CC_REG_STATUS (same bits 0..12 for L2CC_REG_STATUS_COUNT):
#define L2CC_ST_CASTOUT_ERR	0x00000004	/* L2->L3 castout response error */
#define L2CC_ST_CASTOUT_ERR_SHIFT	2
#define L2CC_ST_SW_PROT_ERR	0x00000008	/* sw protocol error, mismatched domain/cache attr */
#define L2CC_ST_SW_PROT_ERR_SHIFT	3
#define L2CC_ST_ECC_TAG_ERR	0x00000010	/* cache tag ECC error */
#define L2CC_ST_ECC_TAG_ERR_SHIFT	4
#define L2CC_ST_ECC_CACHE_ERR	0x00000020	/* cache data ECC error */
#define L2CC_ST_ECC_CACHE_ERR_SHIFT	5
#define L2CC_ST_ECC_CACHE_UNCOR_ERR	0x00000040      /* uncorrectable cache data ECC error */
#define L2CC_ST_ECC_CACHE_UNCOR_ERR_SHIFT	6
#define L2CC_ST_OP_DONE		0x00000080	/* cache OP has completed (see L2CC_REG_OP_CTRL) */
#define L2CC_ST_OP_DONE_SHIFT		7
#define L2CC_ST_INIT_DONE	0x00000400	/* startup cache TAG init completed */
#define L2CC_ST_INIT_DONE_SHIFT		10
#define L2CC_ST_WRITE_Q_EMPTY		11
#define L2CC_ST_L2RAM_INIT_DONE	0x00001000	/* L2RAM init done */
#define L2CC_ST_L2RAM_INIT_DONE_SHIFT	12
#define L2CC_ST_DWNGRD_DONE	0x00004000	/* downgrade cache OP has completed */
#define L2CC_ST_DWNGRD_DONE_SHIFT	14
#define L2CC_ST_PREFTCH_DONE	0x00008000	/* prefetch cache OP has completed */
#define L2CC_ST_PREFTCH_DONE_SHIFT	15
#define L2CC_ST_MASTER_MASK	0x00070000	/* master for event ID */
#define L2CC_ST_MASTER_SHIFT		16
#define L2CC_ST_MASTER_CORE_R	0x00000000		/* core data read */
#define L2CC_ST_MASTER_CORE_I	0x00010000		/* core instruction fetch read */
#define L2CC_ST_MASTER_CORE_W	0x00020000		/* core data write */
#define L2CC_ST_MASTER_SNOOP	0x00030000		/* master snoop port */
#define L2CC_ST_MASTER_REG	0x00050000		/* register access */
#define L2CC_ST_MASTER_SLAVE_R	0x00060000		/* slave interface read */
#define L2CC_ST_MASTER_SLAVE_W	0x00070000		/* slave interface write */
#define L2CC_ST_CORE_MASK	0x00180000	/* core 0..3 for event ID */
#define L2CC_ST_CORE_SHIFT		19
#define L2CC_ST_CORE(n)		(((n)<<L2CC_ST_CORE_SHIFT) & L2CC_ST_CORE_MASK)
#define L2CC_ST_EVENT_MASK	0x0F000000	/* event 0..12 (status bit index) recorded in MASTER+CORE fields and ADDRESS reg */
#define L2CC_ST_EVENT_SHIFT		24

#if !XCHAL_DCACHE_IS_COHERENT && !XCHAL_L2RAM_ONLY
#define L2CC_SM_BASE			0x400 /* need a register base closer to the small mode registers ... 0x410 is too big for s32i*/
#define L2CC_SM_REGADDR 		(XCHAL_L2_REGS_PADDR + L2CC_SM_BASE)

#define L2CC_SM_INV_IDX			0x410 /* invalidate by cache index */
#define L2CC_SM_WB_IDX			0x420 /* writeback by cache index */
#define L2CC_SM_WB_INV_IDX		0x430 /* writeback_inv by cache index */
#define L2CC_SM_PREFETCH_ADDR		0x440 /* prefetch by address */
#define L2CC_SM_LOCK_ADDR		0x444 /* prefetch and lock by address */
#define L2CC_SM_INV_ADDR 		0x450 /* invalidate by address */
#define L2CC_SM_WB_ADDR			0x460 /* writeback by address */
#define L2CC_SM_WB_INV_ADDR		0x470 /* writeback_inv by address */
#define L2CC_SM_UNLOCK_IDX		0x480 /* unlock by index */
#define L2CC_SM_UNLOCK_ADDR		0x4c0 /* unlock by address */
// LOG2 of the number of the (max) cachelines in the block used by the small
// mode L2 cache operations. This is a tradeoff between the performance of
// the cache op vs interrupt latency.
#define LOG_L2CC_SM_BLOCK_SIZE		4 /* valid values are int 0-4 */
#endif
#endif /*XTENSA_L2CCREGS_H*/

