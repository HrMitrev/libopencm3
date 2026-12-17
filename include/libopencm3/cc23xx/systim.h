/** @defgroup systim_defines SYSTIM Defines
 *
 * @brief <b>TI CC23xx System Timer (SYSTIM) Registers and API</b>
 *
 * @ingroup CC23xx_defines
 *
 * LGPL License Terms @ref lgpl_license
 */

/*
 * This file is part of the libopencm3 project.
 *
 * This library is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library.  If not, see <http://www.gnu.org/licenses/>.
 */

/**@{*/

#ifndef LIBOPENCM3_CC23XX_SYSTIM_H
#define LIBOPENCM3_CC23XX_SYSTIM_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/* --- SYSTIM constants ---------------------------------------------------- */

/** Number of SYSTIM capture/compare channels (CH0..CH4):
 * - CH0: configurable 1 us (default) or 250 ns via SYSTIM_CH0CFG.RES
 * - CH1: fixed 1 us resolution (SYSTIM_TIME1U)
 * - CH2: fixed 250 ns resolution (SYSTIM_TIME250N)
 * - CH3: fixed 250 ns resolution (SYSTIM_TIME250N)
 * - CH4: fixed 250 ns resolution (SYSTIM_TIME250N)
 */
#define SYSTIM_CHANNEL_COUNT		5U

/** Maximum compare scheduling delta into the future (2^32 - 2^22 - 1 ticks).
 * Values less than 2^22 ticks in the past trigger a compare event immediately.
 */
#define SYSTIM_MAX_DELTA		0xFFBFFFFFU

/* --- SYSTIM registers ---------------------------------------------------- */

/** Module Description Register */
#define SYSTIM_DESC			MMIO32(SYSTIM_BASE + 0x000U)
/** Interrupt Mask Register */
#define SYSTIM_IMASK			MMIO32(SYSTIM_BASE + 0x044U)
/** Raw Interrupt Status Register */
#define SYSTIM_RIS			MMIO32(SYSTIM_BASE + 0x048U)
/** Masked Interrupt Status Register */
#define SYSTIM_MIS			MMIO32(SYSTIM_BASE + 0x04CU)
/** Interrupt Set Register */
#define SYSTIM_ISET			MMIO32(SYSTIM_BASE + 0x050U)
/** Interrupt Clear Register */
#define SYSTIM_ICLR			MMIO32(SYSTIM_BASE + 0x054U)
/** Interrupt Mask Set Register */
#define SYSTIM_IMSET			MMIO32(SYSTIM_BASE + 0x058U)
/** Interrupt Mask Clear Register */
#define SYSTIM_IMCLR			MMIO32(SYSTIM_BASE + 0x05CU)
/** Emulation (Debug Halt) Register */
#define SYSTIM_EMU			MMIO32(SYSTIM_BASE + 0x060U)

/** 32-bit Counter Slice [31:0] (250 ns resolution, ~17.9 min range) */
#define SYSTIM_TIME250N			MMIO32(SYSTIM_BASE + 0x100U)
/** 32-bit Counter Slice [33:2] (1 us resolution, ~1 h 11 min range) */
#define SYSTIM_TIME1U			MMIO32(SYSTIM_BASE + 0x104U)
/** Channel Output Value Register */
#define SYSTIM_OUT			MMIO32(SYSTIM_BASE + 0x108U)

/** Channel n Configuration Register (n = 0..4) */
#define SYSTIM_CHCFG(n)			MMIO32(SYSTIM_BASE + 0x10CU + \
					       ((uint32_t)(n) * 4U))
/** Channel 0 Configuration (configurable 1 us / 250 ns via RES) */
#define SYSTIM_CH0CFG			MMIO32(SYSTIM_BASE + 0x10CU)
/** Channel 1 Configuration (fixed 1 us resolution) */
#define SYSTIM_CH1CFG			MMIO32(SYSTIM_BASE + 0x110U)
/** Channel 2 Configuration (fixed 250 ns resolution) */
#define SYSTIM_CH2CFG			MMIO32(SYSTIM_BASE + 0x114U)
/** Channel 3 Configuration (fixed 250 ns resolution) */
#define SYSTIM_CH3CFG			MMIO32(SYSTIM_BASE + 0x118U)
/** Channel 4 Configuration (fixed 250 ns resolution) */
#define SYSTIM_CH4CFG			MMIO32(SYSTIM_BASE + 0x11CU)

/** Channel n Capture/Compare Register (n = 0..4; writing arms compare mode) */
#define SYSTIM_CHCC(n)			MMIO32(SYSTIM_BASE + 0x120U + \
					       ((uint32_t)(n) * 4U))
/** Channel 0 Capture/Compare Value (1 us or 250 ns per CH0CFG.RES) */
#define SYSTIM_CH0CC			MMIO32(SYSTIM_BASE + 0x120U)
/** Channel 1 Capture/Compare Value (1 us) */
#define SYSTIM_CH1CC			MMIO32(SYSTIM_BASE + 0x124U)
/** Channel 2 Capture/Compare Value (250 ns) */
#define SYSTIM_CH2CC			MMIO32(SYSTIM_BASE + 0x128U)
/** Channel 3 Capture/Compare Value (250 ns) */
#define SYSTIM_CH3CC			MMIO32(SYSTIM_BASE + 0x12CU)
/** Channel 4 Capture/Compare Value (250 ns) */
#define SYSTIM_CH4CC			MMIO32(SYSTIM_BASE + 0x130U)

/** Time Bit Forwarding Register (for LGPT event fabric) */
#define SYSTIM_TIMEBIT			MMIO32(SYSTIM_BASE + 0x134U)
/** Timer Status Register (running and RTC sync status) */
#define SYSTIM_STATUS			MMIO32(SYSTIM_BASE + 0x140U)
/** Channel Arming Set Register */
#define SYSTIM_ARMSET			MMIO32(SYSTIM_BASE + 0x144U)
/** Channel Arming Clear Register */
#define SYSTIM_ARMCLR			MMIO32(SYSTIM_BASE + 0x148U)

/** Channel n Save/Restore Alias Register (n = 0..4; writes do not arm) */
#define SYSTIM_CHCCSR(n)		MMIO32(SYSTIM_BASE + 0x14CU + \
					       ((uint32_t)(n) * 4U))
#define SYSTIM_CH0CCSR			MMIO32(SYSTIM_BASE + 0x14CU)
#define SYSTIM_CH1CCSR			MMIO32(SYSTIM_BASE + 0x150U)
#define SYSTIM_CH2CCSR			MMIO32(SYSTIM_BASE + 0x154U)
#define SYSTIM_CH3CCSR			MMIO32(SYSTIM_BASE + 0x158U)
#define SYSTIM_CH4CCSR			MMIO32(SYSTIM_BASE + 0x15CU)

/* --- Interrupt flags (IMASK / RIS / MIS / ISET / ICLR / IMSET / IMCLR) --- */

/** @defgroup systim_int SYSTIM interrupt flags
 * @{*/
/** Channel 0 capture/compare event */
#define SYSTIM_INT_EV0			BIT0
/** Channel 1 capture/compare event */
#define SYSTIM_INT_EV1			BIT1
/** Channel 2 capture/compare event */
#define SYSTIM_INT_EV2			BIT2
/** Channel 3 capture/compare event */
#define SYSTIM_INT_EV3			BIT3
/** Channel 4 capture/compare event */
#define SYSTIM_INT_EV4			BIT4
/** 1 us counter overflow event */
#define SYSTIM_INT_OVFL			BIT5
/** Channel n event flag (n = 0..4) */
#define SYSTIM_INT_EV(n)		(1U << (n))
/** All SYSTIM interrupt flags */
#define SYSTIM_INT_ALL			0x0000003FU
/**@}*/

/* --- SYSTIM_EMU fields --------------------------------------------------- */

#define SYSTIM_EMU_HALT			BIT0
#define SYSTIM_EMU_HALT_RUN		0x00000000U
#define SYSTIM_EMU_HALT_STOP		BIT0

/* --- SYSTIM_OUT fields --------------------------------------------------- */

#define SYSTIM_OUT_OUT0			BIT0
#define SYSTIM_OUT_OUT1			BIT1
#define SYSTIM_OUT_OUT2			BIT2
#define SYSTIM_OUT_OUT3			BIT3
#define SYSTIM_OUT_OUT4			BIT4
#define SYSTIM_OUT_CH(n)		(1U << (n))

/* --- SYSTIM_CHnCFG fields ------------------------------------------------ */

/** Channel 0 resolution select (valid on CH0 only) */
#define SYSTIM_CHCFG_RES		BIT4
#define SYSTIM_CHCFG_RES_1US		0x00000000U
#define SYSTIM_CHCFG_RES_250NS		BIT4

/** Continuous capture re-arm enable (capture mode only) */
#define SYSTIM_CHCFG_REARM		BIT3
#define SYSTIM_CHCFG_REARM_DIS		0x00000000U
#define SYSTIM_CHCFG_REARM_EN		BIT3

/** Capture input edge mode */
#define SYSTIM_CHCFG_INP_SHIFT		1U
#define SYSTIM_CHCFG_INP_MASK		0x00000006U
#define SYSTIM_CHCFG_INP_RISE		0x00000000U
#define SYSTIM_CHCFG_INP_FALL		0x00000002U
#define SYSTIM_CHCFG_INP_BOTH		0x00000004U

/** Channel mode (DIS for idle/compare, CAPT for capture) */
#define SYSTIM_CHCFG_MODE		BIT0
#define SYSTIM_CHCFG_MODE_DIS		0x00000000U
#define SYSTIM_CHCFG_MODE_CAPT		BIT0

/* --- SYSTIM_TIMEBIT fields ----------------------------------------------- */

#define SYSTIM_TIMEBIT_VAL_SHIFT	0U
#define SYSTIM_TIMEBIT_VAL_MASK		0x0000FFFFU
/** Forward counter bit b (b = 2..17) to the event fabric */
#define SYSTIM_TIMEBIT_BIT(b)		(1U << ((b) - 2U))

/* --- SYSTIM_STATUS fields ------------------------------------------------ */

/** Resynchronization with RTC in progress (write 1 to request resync) */
#define SYSTIM_STATUS_SYNCUP		BIT4
/** SYSTIM initialized and running */
#define SYSTIM_STATUS_VAL		BIT0
#define SYSTIM_STATUS_VAL_STOP		0x00000000U
#define SYSTIM_STATUS_VAL_RUN		BIT0

/* --- SYSTIM_ARMSET / SYSTIM_ARMCLR fields -------------------------------- */

/** @defgroup systim_arm SYSTIM channel arming flags
 * @{*/
#define SYSTIM_ARM_CH0			BIT0
#define SYSTIM_ARM_CH1			BIT1
#define SYSTIM_ARM_CH2			BIT2
#define SYSTIM_ARM_CH3			BIT3
#define SYSTIM_ARM_CH4			BIT4
#define SYSTIM_ARM_CH(n)		(1U << (n))
#define SYSTIM_ARM_ALL			0x0000001FU
/**@}*/

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

uint32_t systim_get_time_1us(void);
uint32_t systim_get_time_250ns(void);

bool systim_is_synced(void);
void systim_wait_sync(void);
void systim_request_sync(void);

void systim_set_channel_config(uint8_t ch, uint32_t cfg);
uint32_t systim_get_channel_config(uint8_t ch);
void systim_set_compare(uint8_t ch, uint32_t value);
uint32_t systim_get_capture_compare(uint8_t ch);
uint32_t systim_read_cc_clear_event(uint8_t ch);
void systim_set_compare_shadow(uint8_t ch, uint32_t value);

void systim_arm_channel(uint8_t ch);
void systim_disarm_channel(uint8_t ch);
bool systim_channel_is_armed(uint8_t ch);
uint32_t systim_get_output_status(void);

void systim_enable_interrupts(uint32_t mask);
void systim_disable_interrupts(uint32_t mask);
void systim_clear_interrupts(uint32_t mask);
void systim_set_interrupts(uint32_t mask);
uint32_t systim_get_raw_interrupt_status(void);
uint32_t systim_get_masked_interrupt_status(void);

void systim_set_timebit(uint32_t bit_mask);
void systim_set_debug_halt(bool halt);

END_DECLS

#endif

/**@}*/
