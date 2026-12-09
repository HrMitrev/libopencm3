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

#ifndef LIBOPENCM3_CC23XX_SYSTIM_H
#define LIBOPENCM3_CC23XX_SYSTIM_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/** Number of SYSTIM capture/compare channels on CC23xx */
#define SYSTIM_CHANNEL_COUNT		5U

/** Maximum future compare delta (2^32 - 2^22 - 1 ticks) */
#define SYSTIM_MAX_DELTA		0xFFBFFFFFU

/* --- SYSTIM registers ---------------------------------------------------- */

#define SYSTIM_DESC			MMIO32(SYSTIM_BASE + 0x000U)
#define SYSTIM_IMASK			MMIO32(SYSTIM_BASE + 0x044U)
#define SYSTIM_RIS			MMIO32(SYSTIM_BASE + 0x048U)
#define SYSTIM_MIS			MMIO32(SYSTIM_BASE + 0x04CU)
#define SYSTIM_ISET			MMIO32(SYSTIM_BASE + 0x050U)
#define SYSTIM_ICLR			MMIO32(SYSTIM_BASE + 0x054U)
#define SYSTIM_IMSET			MMIO32(SYSTIM_BASE + 0x058U)
#define SYSTIM_IMCLR			MMIO32(SYSTIM_BASE + 0x05CU)
#define SYSTIM_EMU			MMIO32(SYSTIM_BASE + 0x060U)
#define SYSTIM_TIME250N			MMIO32(SYSTIM_BASE + 0x100U)
#define SYSTIM_TIME1U			MMIO32(SYSTIM_BASE + 0x104U)
#define SYSTIM_OUT			MMIO32(SYSTIM_BASE + 0x108U)
#define SYSTIM_CHCFG(ch)		MMIO32(SYSTIM_BASE + 0x10CU + \
					       ((ch) * 4U))
#define SYSTIM_CHCC(ch)			MMIO32(SYSTIM_BASE + 0x120U + \
					       ((ch) * 4U))
#define SYSTIM_TIMEBIT			MMIO32(SYSTIM_BASE + 0x134U)
#define SYSTIM_STATUS			MMIO32(SYSTIM_BASE + 0x140U)
#define SYSTIM_ARMSET			MMIO32(SYSTIM_BASE + 0x144U)
#define SYSTIM_ARMCLR			MMIO32(SYSTIM_BASE + 0x148U)
#define SYSTIM_CHCCSR(ch)		MMIO32(SYSTIM_BASE + 0x14CU + \
					       ((ch) * 4U))

/* --- SYSTIM interrupt bits (IMASK/RIS/MIS/ISET/ICLR/IMSET/IMCLR) --------- */

#define SYSTIM_INT_EV0			BIT0
#define SYSTIM_INT_EV1			BIT1
#define SYSTIM_INT_EV2			BIT2
#define SYSTIM_INT_EV3			BIT3
#define SYSTIM_INT_EV4			BIT4
#define SYSTIM_INT_OVFL			BIT5

/* --- SYSTIM_EMU values --------------------------------------------------- */

#define SYSTIM_EMU_HALT			BIT0

/* --- SYSTIM_CHCFG(ch) values --------------------------------------------- */

/** Channel 0 resolution select (0 = 1 us, 1 = 250 ns) */
#define SYSTIM_CHCFG_RES_NS		BIT4
#define SYSTIM_CHCFG_RES_US		0U
/** Continuous capture re-arm enable */
#define SYSTIM_CHCFG_REARM		BIT3
/** Input capture edge selection */
#define SYSTIM_CHCFG_INP_SHIFT		1U
#define SYSTIM_CHCFG_INP_MASK		0x03U
#define SYSTIM_CHCFG_INP_RISE		(0U << SYSTIM_CHCFG_INP_SHIFT)
#define SYSTIM_CHCFG_INP_FALL		(1U << SYSTIM_CHCFG_INP_SHIFT)
#define SYSTIM_CHCFG_INP_BOTH		(2U << SYSTIM_CHCFG_INP_SHIFT)
/** Channel mode (0 = idle/compare, 1 = capture) */
#define SYSTIM_CHCFG_MODE_CAPT		BIT0
#define SYSTIM_CHCFG_MODE_DIS		0U

/* --- SYSTIM_STATUS values ------------------------------------------------ */

#define SYSTIM_STATUS_SYNCUP		BIT4
#define SYSTIM_STATUS_VAL		BIT0

BEGIN_DECLS

uint32_t systim_get_time_1us(void);
uint32_t systim_get_time_250ns(void);
void systim_set_channel_config(uint32_t ch, uint32_t config);
uint32_t systim_get_channel_config(uint32_t ch);
void systim_set_compare(uint32_t ch, uint32_t value);
uint32_t systim_get_compare(uint32_t ch);
uint32_t systim_read_cc_clear_event(uint32_t ch);
void systim_arm_channel(uint32_t ch);
void systim_disarm_channel(uint32_t ch);
void systim_enable_interrupt(uint32_t ch);
void systim_disable_interrupt(uint32_t ch);
void systim_clear_interrupt(uint32_t ch);
void systim_set_debug_halt(bool halt);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_SYSTIM_H */
