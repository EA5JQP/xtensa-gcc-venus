
/* xtensa/xnne.h -- Definitions for Xtensa XNNE */

/*
 * Copyright (c) 2020 Cadence Design Systems, Inc.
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

#ifndef XNNE_H
#define XNNE_H

#include <xtensa/hal.h>
#include <xtensa/config/core.h>

#if !defined(_ASMLANGUAGE) && !defined(_NOCLANGUAGE) && !defined(__ASSEMBLER__)

/*
 * This function loads program code and data onto the VPU and starts it.
 * This function should only be called while the VPU is still in a reset state.
 *
 *      sblk            specifies which VPU is loaded
 *      code            points to code to be loaded on VPU instruction ram
 *                      (there are no alignment requirements)
 *      code_size       length of code in bytes
 *      data            points to data to be loaded on VPU data ram
 *                      (there are no alignment requirements)
 *      data_size       length of data in bytes
 *      xnne_base       the xnne slave address
 *      xnne_slave_size the size of the XNNE slave area
 *
 *      Returns:
 *      XTHAL_SUCCESS           VPU loaded and running
 *      XTHAL_INVALID           Arguments are invalid, VPU not changed
 *      XTHAL_UNSUPPORTED       XNNE not configured
 *
 */
extern int32_t
xthal_xnne_load_with_base (uint8_t sblk, const void* code, uint32_t code_size,
        const void* data, uint32_t data_size,
        uint32_t xnne_base, uint32_t xnne_slave_size);


/*
 * This function loads program code and data onto the VPU and starts it.
 * This function should only be called while the VPU is still in a reset state.
 *
 *      sblk            specifies which VPU is loaded
 *      code            points to code to be loaded on VPU instruction ram
 *                      (there are no alignment requirements)
 *      code_size       length of code in bytes
 *      data            points to data to be loaded on VPU data ram
 *                      (there are no alignment requirements)
 *      data_size       length of data in bytes
 *
 *      Returns:
 *      XTHAL_SUCCESS           VPU loaded and running
 *      XTHAL_INVALID           Arguments are invalid, VPU not changed
 *      XTHAL_UNSUPPORTED       XNNE not configured
 *
 */
extern int32_t
xthal_xnne_load (uint8_t sblk, const void* code, uint32_t code_size,
        const void* data, uint32_t data_size);


/*
 * This function 'resets' the VPU by asserting both VPU reset and runstall.
 *
 *      sblk            specifies which VPU is loaded
 *
 *      Returns:
 *      XTHAL_SUCCESS           VPU loaded and running
 *      XTHAL_INVALID           Arguments are invalid, VPU not changed
 *      XTHAL_UNSUPPORTED       XNNE not configured
 *
 */
extern int32_t
xthal_xnne_reset (uint8_t sblk);

/* parasoft-begin-suppress MISRA2012-DIR-4_4 "Not code". */
/*
 * This function enables the SBLK. Disabling the SBLK reduces
 * power consumption.  The SBLKs are disabled on reset (by the reset vector),
 * and then enabled by an enable or load call.
 *
 *  example:
 *  xthal_xnne_enable_sblk(0); -  enables sblk 0
 *
 *      sblk            specifies which sblk is enabled
 */
/* parasoft-end-suppress MISRA2012-DIR-4_4 "Not code". */
extern int32_t xthal_xnne_enable_sblk(uint8_t sblk);

/* parasoft-begin-suppress MISRA2012-DIR-4_4 "Not code". */
/*
 * This function disables the SBLK. Disabling the SBLK reduces
 * power consumption.  The SBLKs are disabled on reset (by the reset vector),
 * and can later be disabled.
 *
 *  example:
 *  xthal_xnne_disable_sblk(0); - disables sblk 0
 *
 *      sblk            specifies which sblk is disabled
 */
/* parasoft-end-suppress MISRA2012-DIR-4_4 "Not code". */
extern int32_t xthal_xnne_disable_sblk(uint8_t sblk);


/* parasoft-begin-suppress MISRA2012-DIR-4_4 "Not code". */
/* This function binds the specified counter to the specified event ... it
 * does not enable or clear the counter.
 *
 *  example:
 *  xthal_xnne_init_counter(0, 0, XNNE_EVENT_Cycles);
 *
 *      sblk            specifies which VPU is used
 *      counter         counter number ... 0..3 (Not PERF_COUNTERX)
 *      event           xnne event (XNNE_EVENT_*) being counted
 *
 *  returns either XTHAL_SUCCESS or XTHAL_INVALID
*/
/* parasoft-end-suppress MISRA2012-DIR-4_4 "Not code". */
extern int32_t
xthal_xnne_init_counter(uint8_t sblk, uint8_t counter, uint8_t event);


/* parasoft-begin-suppress MISRA2012-DIR-4_4 "Not code". */
/* This function clears and enables the specified counter(s). If more than one
 * counter is specified, then the all specified counters are atomically
 * enabled.
 *
 *  example (clears and enables counters 0 and 1):
 *  xthal_xnne_start_counters(0, XNNE_PERF_COUNTER0 | XNNE_PERF_COUNTER1);
 *
 *      sblk            specifies which VPU is used
 *      counter         bit-wise or of subset of
 *                      XNNE_PERF_COUNTER0 ... XNNE_PERFCOUNTER_3
 *
 *  returns either XTHAL_SUCCESS or XTHAL_INVALID
*/
/* parasoft-end-suppress MISRA2012-DIR-4_4 "Not code". */
extern int32_t
xthal_xnne_start_counters(uint8_t sblk, uint8_t counters);


/* Takes a snapshot of all performance counters.  This must be done before
 * reading them.
 *
 *      sblk            specifies which VPU is used
 *
 *  returns either XTHAL_SUCCESS or XTHAL_INVALID
*/
extern int32_t
xthal_xnne_counter_snapshot(uint8_t sblk);


/* parasoft-begin-suppress MISRA2012-DIR-4_4 "Not code". */
/* Reads the specified counter and puts the result in the location pointed to
 * by value.
 *
 *  example: xthal_xnne_read_counter(0, 1, &value);
 *
 *      sblk            specifies which VPU is used
 *      counter         counter number ... 0..3 (Not PERF_COUNTERX)
 *      value           pointer to location where value is placed
 *
 *  returns either XTHAL_SUCCESS or XTHAL_INVALID
*/
/* parasoft-end-suppress MISRA2012-DIR-4_4 "Not code". */
extern int32_t
xthal_xnne_read_counter(uint8_t sblk, uint8_t counter, uint32_t* value);

#endif // _ASMLANGUAGE

#if XCHAL_HAVE_XNNE

// XNNE subsystem base address
#if !defined(_ASMLANGUAGE) && !defined(_NOCLANGUAGE) && !defined(__ASSEMBLER__)
#define XNNE_BASE                       ((uint32_t)(XCHAL_XNNE_PADDR))
#else
#define XNNE_BASE                       (XCHAL_XNNE_PADDR)
#endif

#define XNNE_SLAVE_SIZE                 UINT32_C(0x1000000) /* Max Slave Address Space */
#define XNNE_SBLK_SIZE                  (UINT32_C(0x400000))

// XNNE SBlk base addresses (if present)
#define XNNE_SBLK_BASE(n)               (XNNE_BASE + (XNNE_SBLK_SIZE * (n)))
#define XNNE_SBLK0_BASE                 XNNE_SBLK_BASE(UINT32_C(0))
#define XNNE_SBLK1_BASE                 XNNE_SBLK_BASE(UINT32_C(1))
#define XNNE_SBLK2_BASE                 XNNE_SBLK_BASE(UINT32_C(2))
#define XNNE_SBLK3_BASE                 XNNE_SBLK_BASE(UINT32_C(3))

#define XNNE_MP_SBLK_BASE(base, n)      ((base) + (XNNE_SBLK_SIZE * (n)))
#define XNNE_MP_SBLK_VPU_BASE(base, n)  (XNNE_MP_SBLK_BASE((base), (n)) + XNNE_SBLK_VPU_OFFSET)

#if XCHAL_XNNE_VERSION >= 2

#define XNNE_SBLK_VPU_OFFSET            UINT32_C(0x00200000)
#define XNNE_SBLK_VPU_BASE(n)           (XNNE_SBLK_BASE(n) + XNNE_SBLK_VPU_OFFSET)

#define XNNE_SBLK_UBUF_OFFSET           UINT32_C(0x00000000)
#define XNNE_SBLK_UBUF_BASE(n)          (XNNE_SBLK_BASE(n) + XNNE_SBLK_UBUF_OFFSET)

#define XNNE_MP_SLAVE_SIZE              UINT32_C(0x800000)
#define XNNE_MP_SBLK_UBUF_BASE(base, n) (XNNE_MP_SBLK_BASE((base), (n)) + XNNE_SBLK_UBUF_OFFSET)

#else
// Module offsets within each SBlk
#define XNNE_SBLK_IBUF_OFFSET           UINT32_C(0x00000000)
#define XNNE_SBLK_CBUF_OFFSET           UINT32_C(0x00100000)
#define XNNE_SBLK_OBUF_OFFSET           UINT32_C(0x00200000)
#define XNNE_SBLK_VPU_OFFSET            UINT32_C(0x00300000)

// Module base addresses for each SBlk (if present)
#define XNNE_SBLK_IBUF_BASE(n)          (XNNE_SBLK_BASE(n) + XNNE_SBLK_IBUF_OFFSET)
#define XNNE_SBLK_CBUF_BASE(n)          (XNNE_SBLK_BASE(n) + XNNE_SBLK_CBUF_OFFSET)
#define XNNE_SBLK_OBUF_BASE(n)          (XNNE_SBLK_BASE(n) + XNNE_SBLK_OBUF_OFFSET)
#define XNNE_SBLK_VPU_BASE(n)           (XNNE_SBLK_BASE(n) + XNNE_SBLK_VPU_OFFSET)
#endif

// VPU offsets within each SBlk
#define XNNE_VPU_IRAM_OFFSET            UINT32_C(0x00000000)
#define XNNE_VPU_DRAM_OFFSET            UINT32_C(0x00040000)

// VPU memory size limits
#define XNNE_IRAM_MAX                   UINT32_C(0x20000) /* Max VPU I-RAM Size */
#define XNNE_DRAM_MAX                   UINT32_C(0x20000) /* Max VPU D-RAM Size */

// VPU base addresses for each SBlk (if present)
#define XNNE_SBLK_IRAM_BASE(n)          (XNNE_SBLK_VPU_BASE(n) + XNNE_VPU_IRAM_OFFSET)
#define XNNE_SBLK_DRAM_BASE(n)          (XNNE_SBLK_VPU_BASE(n) + XNNE_VPU_DRAM_OFFSET)

#define XNNE_MP_SBLK_IRAM_BASE(base, n)          (XNNE_MP_SBLK_VPU_BASE((base), (n)) + XNNE_VPU_IRAM_OFFSET)
#define XNNE_MP_SBLK_DRAM_BASE(base, n)          (XNNE_MP_SBLK_VPU_BASE((base), (n)) + XNNE_VPU_DRAM_OFFSET)

#define XNNE_TIEQ_SBLK_SIZE             UINT32_C(0x10000)
#define XNNE_TIEQ_SBLK(sblk)            ((sblk) * XNNE_TIEQ_SBLK_SIZE)
// VPU Control register
#define XNNE_TIEQ_VPU_CTRL_OFFSET       UINT32_C(0x4014)
#define XNNE_TIEQ_VPU_CTRL(sblk)        (XNNE_TIEQ_SBLK(sblk) + XNNE_TIEQ_VPU_CTRL_OFFSET)

// VPU Control Bits
#define XNNE_VPU_CTRL_RESET             UINT32_C(1)
#define XNNE_VPU_CTRL_RUNSTALL          UINT32_C(2)

// XNNE per-SBLK
#define XNNE_SBLK_STALL                 UINT32_C(0)
#define XNNE_SBLK_STALLED               UINT32_C(4)
#define XNNE_SBLK_DISABLE               UINT32_C(8)

/* Performance Counters */
#define XNNE_NUM_PERF_COUNTERS          UINT32_C(4)
#define XNNE_PERF_COUNTER0              (XNNE_PERF_COUNTERN(UINT32_C(0)))
#define XNNE_PERF_COUNTER1              (XNNE_PERF_COUNTERN(UINT32_C(1)))
#define XNNE_PERF_COUNTER2              (XNNE_PERF_COUNTERN(UINT32_C(2)))
#define XNNE_PERF_COUNTER3              (XNNE_PERF_COUNTERN(UINT32_C(3)))
#define XNNE_PERF_COUNTERN(N)           (UINT32_C(0x1) << (N))

#define XNNE_PERF_COUNTER_ENABLE        UINT32_C(0x40)
#define XNNE_PERF_COUNTER_CLEAR         UINT32_C(0x44)
#define XNNE_PERF_COUNTER_SNAPSHOT      UINT32_C(0x48)
#define XNNE_PERF_EVENT_SELN(N)         (UINT32_C(0x4C) + (UINT32_C(4)*(N)))
#define XNNE_PERF_EVENT_SEL0            XNNE_PERF_EVENT_SELN(UINT32_C(0))
#define XNNE_PERF_EVENT_SEL1            XNNE_PERF_EVENT_SELN(UINT32_C(1)))
#define XNNE_PERF_EVENT_SEL2            XNNE_PERF_EVENT_SELN(UINT32_C(2)))
#define XNNE_PERF_EVENT_SEL3            XNNE_PERF_EVENT_SELN(UINT32_C(3)))
#define XNNE_PERF_COUNTER_ADDR(N)       (UINT32_C(0x5C) + (UINT32_C(4)*(N)))

#define XNNE_EVENT_Cycles                                         UINT8_C(0) /* Xnne Cycles */
#define XNNE_EVENT_IbufBankConflict                               UINT8_C(1) /* Conflict detected for any bank for IBUF Read Write transactions */
#define XNNE_EVENT_CbufBankConflict                               UINT8_C(2) /* Conflict detected for any bank for CBUF Read Write transactions */
#define XNNE_EVENT_ObufBankConflict                               UINT8_C(3) /* Conflict detected for any bank for OBUF Read Write transactions */
#define XNNE_EVENT_DmaOut_WriteTransCount                         UINT8_C(4) /* Number of Write transactions generated*/
#define XNNE_EVENT_DmaOut_WriteTransDelay                         UINT8_C(5) /* delay in transfer due to AWREADY or WREADY de-assertion*/
#define XNNE_EVENT_DmaOut_WrDataBeatCount                         UINT8_C(6) /* Number of write data beats generated*/
#define XNNE_EVENT_DmaOut_WrDataBubble                            UINT8_C(7) /* loss of write data transfer efficiency due to DmaOut/XNNE internal processing delays */
#define XNNE_EVENT_DmaOut_allAwidBusyDelay                        UINT8_C(8) /* delay in AWVALID generation due to all AWID being busy */
#define XNNE_EVENT_DmaOut_WrFenceDelay                            UINT8_C(9) /* number of cycles waited for getting response for all pending AWIDs */
#define XNNE_EVENT_DmaOut_GoMsgCompleted                         UINT8_C(10) /* Number of DmaOut Go messages completed*/
#define XNNE_EVENT_DmaOut_GoMsgCycleCount                        UINT8_C(11) /* Go message Latency, Number of cycles required for a Go message processing*/
#define XNNE_EVENT_DmaOut_GoMsgWaitCount                         UINT8_C(12) /* Number of cycles DmaOut waited for dependent events before it starts transfer*/
#define XNNE_EVENT_DmaOut_GoMsgTransferCycleCount                UINT8_C(13) /* Number of cycles for Go message transfer after last dependent event occurs.*/
#define XNNE_EVENT_DmaOut_RQFullDelay                            UINT8_C(14) /* Delay in data transfer due to RQ Fifo being full */
#define XNNE_EVENT_DmaOut_IbufReadyDelay                         UINT8_C(15) /* BW loss due to Ready de-asserted from Fe for IBUF Recirculation path*/
#define XNNE_EVENT_DmaIn_ReadTransCount                          UINT8_C(16) /* Number of Read transactions generated*/
#define XNNE_EVENT_Fe_IbufWrDelay_TfRead                         UINT8_C(17) /* Fe could not write to IBUF because of Tf read */
#define XNNE_EVENT_Fe_CbufWrDelay_TfRead                         UINT8_C(18) /* Fe could not write to CBUF because of Tf read */
#define XNNE_EVENT_Fe_IbufHWM                                    UINT8_C(19) /* High Watermark Request sent to Tf for IBUF*/
#define XNNE_EVENT_Fe_CBufHWM                                    UINT8_C(20) /* High Watermark Request sent to Tf for CBUF*/
#define XNNE_EVENT_Fe_TOHZeroFillCycleCount                      UINT8_C(21) /* Number of cycles spent by TOH zero-filling*/
#define XNNE_EVENT_DmaIn_ARReadyDelay                            UINT8_C(22) /* delay in transfer due to ARREADY de-assertion*/
#define XNNE_EVENT_DmaIn_RReadyDelay                             UINT8_C(23) /* delay in transfer due to RREADY de-assertion */
#define XNNE_EVENT_DmaIn_AridDelay                               UINT8_C(24) /* ARID not available Duration of waiting for ARID*/
#define XNNE_EVENT_Fe_Pouh0ReadyDelay                            UINT8_C(25) /* Processing delay due to Pouh0 not ready*/
#define XNNE_EVENT_Fe_Pouh1ReadyDelay                            UINT8_C(26) /* Processing delay due to Pouh1 not ready*/
#define XNNE_EVENT_Fe_Pouh2ReadyDelay                            UINT8_C(27) /* Processing delay due to Pouh2 not ready*/
#define XNNE_EVENT_Fe_Pouh3ReadyDelay                            UINT8_C(28) /* Processing delay due to Pouh3 not ready*/
#define XNNE_EVENT_Fe_TOHReadyDelay                              UINT8_C(29) /* Processing delay due to TOH not ready*/
#define XNNE_EVENT_Fe_NSIIbufWr_IbufDelay                        UINT8_C(30) /* Write to both NSI and local IBUF, stalled because of local IBUF*/
#define XNNE_EVENT_Fe_NSIIbufWr_NSIDelay                         UINT8_C(31) /* Write to both NSI and local IBUF, stalled because of NSI*/
#define XNNE_EVENT_Fe_NSCCbufWr_CbufDelay                        UINT8_C(32) /* Write to both NSC and local CBUF, stalled because of local CBUF*/
#define XNNE_EVENT_Fe_NSCCbufWr_NSCDelay                         UINT8_C(33) /* Write to both NSC and local CBUF, stalled because of NSC*/
#define XNNE_EVENT_Fe_SampleReadTransCount                       UINT8_C(34) /* Count of sample AXI requests (some AXI Read request used as sample database to determine average read data latency)*/
#define XNNE_EVENT_Fe_SampleReadDataStartLatency                 UINT8_C(35) /* Latency of AXI Req-to-first-data*/
#define XNNE_EVENT_Fe_SampleReadDataEndLatency                   UINT8_C(36) /* Latency of AXI Req-to-last-data*/
#define XNNE_EVENT_DmaIn_CGoMsgCompleted                         UINT8_C(37) /* Number of DmaIn Coefficient Go messages completed*/
#define XNNE_EVENT_DmaIn_IOGoMsgCompleted                        UINT8_C(38) /* Number of DmaIn Activation & OBUF Go messages completed */
#define XNNE_EVENT_DmaIn_CGoMsgCycleCount                        UINT8_C(39) /* Number of cycles required to process Coefficient Go message*/
#define XNNE_EVENT_DmaIn_IOGoMsgCycleCount                       UINT8_C(40) /* Number of cycles required to process Activation & OBUF Go message*/
#define XNNE_EVENT_DmaIn_CGoMsgWaitCount                         UINT8_C(41) /* Number of cycles DmaIn waited for dependent events before it starts Coefficient transfer*/
#define XNNE_EVENT_DmaIn_IGoMsgWaitCount                         UINT8_C(42) /* Number of cycles DmaIn waited for dependent events before it starts Activation & OBUF transfer*/
#define XNNE_EVENT_DmaIn_CGoMsgTransferCycleCount                UINT8_C(43) /* Number of cycles for Coefficient Go message transfer after last dependent event occurs.*/
#define XNNE_EVENT_DmaIn_IOGoMsgTransferCycleCount               UINT8_C(44) /* Number of cycles for Activation & OBUF Go message transfer after last dependent event occurs.*/
#define XNNE_EVENT_Tf_GoMsgCycleCount                            UINT8_C(64) /* Count of number of cycles taken to process TF_Go messages.*/
#define XNNE_EVENT_Tf_GoMsgWaitCount                             UINT8_C(65) /* Count of number of cycles taken waiting for input events before starting TF_Go messages.*/
#define XNNE_EVENT_Tf_GoMsgCompleted                             UINT8_C(66) /* Count of number of TF_Go messages completed.*/
#define XNNE_EVENT_Tf_IbufHWMDelay                               UINT8_C(67) /* Count of number of Tf IBUF reads that were stalled by HWM from Fe.*/
#define XNNE_EVENT_Tf_CbufHWMDelay                               UINT8_C(68) /* Count of number of Tf CBUF reads that were stalled by HWM from Fe.*/
#define XNNE_EVENT_Tf_CPBCount                                   UINT8_C(69) /* Tf Count of number of CPBs.*/
#define XNNE_EVENT_Vpu_LayerMsgCycleCount                        UINT8_C(96) /* Layer config message push cycles, Number of cycles required to push layer config message to XRC_7C0.*/
#define XNNE_EVENT_Vpu_GoMsgCycleCount                           UINT8_C(97) /* Go message push cycle, Number of cycles required to push go message to XRC_7C0.*/
#define XNNE_EVENT_Vpu_GoMsgWaitCount                            UINT8_C(98) /* Number of cycles Vpu waited for dependent events before it starts calculation.*/
#define XNNE_EVENT_Vpu_GoMsgCalcCycleCount                       UINT8_C(99) /* Number of cycles for Vpu calculation after last dependent event occurs.*/
#define XNNE_EVENT_Vpu_PipeRAWStallCount                        UINT8_C(100) /* Number of Vpu pipeline bubbles caused by RAW.*/
#define XNNE_EVENT_Vpu_PipeWAWStallCount                        UINT8_C(101) /* Number of Vpu pipeline bubbles caused by WAW.*/
#define XNNE_EVENT_Vpu_PipeLoadStallCount                       UINT8_C(102) /* Number of Vpu pipeline bubbles caused by OBUF load.*/
#define XNNE_EVENT_DmaOut_WriteDataSparsity                     UINT8_C(240) /* number of zeros in Data read from OBUF for DmaOut compressed data write*/
#define XNNE_EVENT_DmaIn_ReadDataBeatCount                      UINT8_C(241) /* Number of AXI read data transaction length*/
#define XNNE_EVENT_Fe_PTileCount                                UINT8_C(242) /* Total number of PTILEs created by Fe decompression logic*/
#define XNNE_EVENT_Fe_NzDataCount                               UINT8_C(243) /* Total of all non-zero data bytes produced by Fe decompression logic*/
#define XNNE_EVENT_Qblk_NackCount                               UINT8_C(244) /* Count of number of cycles MBLK wasted waiting for QBLK to accept accumulator values.*/
#define XNNE_EVENT_Mblk_MulCount                                UINT8_C(245) /* Count of number of multiplications performed by 4 MBLKs.*/
#define XNNE_EVENT_Tf_NzDataCount                               UINT8_C(246) /* Tf Count of non-zero data bytes produced by decompression.*/
#define XNNE_EVENT_Tf_SbubbleCount                              UINT8_C(247) /* Count of cycles wasted by MBLK waiting for activations.*/
#define XNNE_EVENT_Tf_MbubbleCount                              UINT8_C(248) /* Count of cycles wasted by MBLK waiting for weights.*/
#define XNNE_EVENT_MAX                                          UINT8_C(248) /* Highest numbered event for error checking purposes */

#endif // XCHAL_HAVE_XNNE

#endif // XNNE_H

