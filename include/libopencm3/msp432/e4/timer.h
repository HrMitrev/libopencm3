/** @defgroup timer_defines General-Purpose Timer (GPTM) Defines
 *
 * @ingroup MSP432E4xx_defines
 *
 * @brief Defined Constants and Types for the MSP432E4xx GPTM
 *
 * @version 1.0.0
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

#ifndef LIBOPENCM3_MSP432_E4_TIMER_H
#define LIBOPENCM3_MSP432_E4_TIMER_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/msp432/e4/memorymap.h>
#include <stdbool.h>
#include <stdint.h>

/* --- Convenience Base Macros --------------------------------------------- */

#define TIMER0			TIM0_BASE
#define TIMER1			TIM1_BASE
#define TIMER2			TIM2_BASE
#define TIMER3			TIM3_BASE
#define TIMER4			TIM4_BASE
#define TIMER5			TIM5_BASE
#define TIMER6			TIM6_BASE
#define TIMER7			TIM7_BASE

/* --- GPTM Registers ------------------------------------------------------ */

#define TIMER_CFG(t)		MMIO32((t) + 0x000U)
#define TIMER_TAMR(t)		MMIO32((t) + 0x004U)
#define TIMER_TBMR(t)		MMIO32((t) + 0x008U)
#define TIMER_CTL(t)		MMIO32((t) + 0x00CU)
#define TIMER_SYNC(t)		MMIO32((t) + 0x010U)
#define TIMER_IMR(t)		MMIO32((t) + 0x018U)
#define TIMER_RIS(t)		MMIO32((t) + 0x01CU)
#define TIMER_MIS(t)		MMIO32((t) + 0x020U)
#define TIMER_ICR(t)		MMIO32((t) + 0x024U)
#define TIMER_TAILR(t)		MMIO32((t) + 0x028U)
#define TIMER_TBILR(t)		MMIO32((t) + 0x02CU)
#define TIMER_TAMATCHR(t)	MMIO32((t) + 0x030U)
#define TIMER_TBMATCHR(t)	MMIO32((t) + 0x034U)
#define TIMER_TAPR(t)		MMIO32((t) + 0x038U)
#define TIMER_TBPR(t)		MMIO32((t) + 0x03CU)
#define TIMER_TAPMR(t)		MMIO32((t) + 0x040U)
#define TIMER_TBPMR(t)		MMIO32((t) + 0x044U)
#define TIMER_TAR(t)		MMIO32((t) + 0x048U)
#define TIMER_TBR(t)		MMIO32((t) + 0x04CU)
#define TIMER_TAV(t)		MMIO32((t) + 0x050U)
#define TIMER_TBV(t)		MMIO32((t) + 0x054U)
#define TIMER_RTCPD(t)		MMIO32((t) + 0x058U)
#define TIMER_TAPS(t)		MMIO32((t) + 0x05CU)
#define TIMER_TBPS(t)		MMIO32((t) + 0x060U)
#define TIMER_DMAEV(t)		MMIO32((t) + 0x06CU)
#define TIMER_ADCEV(t)		MMIO32((t) + 0x070U)
#define TIMER_PP(t)		MMIO32((t) + 0xFC0U)
#define TIMER_CC(t)		MMIO32((t) + 0xFC8U)

/* --- TIMER_CFG Values ---------------------------------------------------- */

#define TIMER_CFG_32_BIT	0x00000000U
#define TIMER_CFG_32_BIT_RTC	0x00000001U
#define TIMER_CFG_16_BIT	0x00000004U

/* --- TIMER_TAMR / TIMER_TBMR Values -------------------------------------- */

#define TIMER_TMR_MR_MASK	0x00000003U
#define TIMER_TMR_MR_ONESHOT	0x00000001U
#define TIMER_TMR_MR_PERIODIC	0x00000002U
#define TIMER_TMR_MR_CAPTURE	0x00000003U
#define TIMER_TMR_CMR		(1U << 2U)
#define TIMER_TMR_AMS		(1U << 3U)
#define TIMER_TMR_CDIR		(1U << 4U)
#define TIMER_TMR_MIE		(1U << 5U)
#define TIMER_TMR_WOT		(1U << 6U)
#define TIMER_TMR_SNAPS		(1U << 7U)
#define TIMER_TMR_ILD		(1U << 8U)
#define TIMER_TMR_PWMIE		(1U << 9U)
#define TIMER_TMR_MRSU		(1U << 10U)
#define TIMER_TMR_PLO		(1U << 11U)

/* --- TIMER_CTL Values ---------------------------------------------------- */

#define TIMER_CTL_TAEN		(1U << 0U)
#define TIMER_CTL_TASTALL	(1U << 1U)
#define TIMER_CTL_TAEVENT_POS	(0x0U << 2U)
#define TIMER_CTL_TAEVENT_NEG	(0x1U << 2U)
#define TIMER_CTL_TAEVENT_BOTH	(0x3U << 2U)
#define TIMER_CTL_RTCEN		(1U << 4U)
#define TIMER_CTL_TAOTE		(1U << 5U)
#define TIMER_CTL_TAPWML	(1U << 6U)
#define TIMER_CTL_TBEN		(1U << 8U)
#define TIMER_CTL_TBSTALL	(1U << 9U)
#define TIMER_CTL_TBEVENT_POS	(0x0U << 10U)
#define TIMER_CTL_TBEVENT_NEG	(0x1U << 10U)
#define TIMER_CTL_TBEVENT_BOTH	(0x3U << 10U)
#define TIMER_CTL_TBOTE		(1U << 13U)
#define TIMER_CTL_TBPWML	(1U << 14U)

/* --- TIMER Interrupt Bits ------------------------------------------------ */

#define TIMER_INT_TATO		(1U << 0U)
#define TIMER_INT_CAM		(1U << 1U)
#define TIMER_INT_CAE		(1U << 2U)
#define TIMER_INT_RTC		(1U << 3U)
#define TIMER_INT_TAM		(1U << 4U)
#define TIMER_INT_DMAA		(1U << 5U)
#define TIMER_INT_TBTO		(1U << 8U)
#define TIMER_INT_CBM		(1U << 9U)
#define TIMER_INT_CBE		(1U << 10U)
#define TIMER_INT_TBM		(1U << 11U)
#define TIMER_INT_DMAB		(1U << 13U)

/* --- Sub-Timer Selectors ------------------------------------------------- */

enum timer_sub {
	TIMER_A    = 0x01U,
	TIMER_B    = 0x02U,
	TIMER_BOTH = 0x03U,
};

BEGIN_DECLS

void timer_enable(uint32_t timer, enum timer_sub sub);
void timer_disable(uint32_t timer, enum timer_sub sub);
void timer_config(uint32_t timer, uint32_t cfg, uint32_t mode_a,
		  uint32_t mode_b);
void timer_set_load(uint32_t timer, enum timer_sub sub, uint32_t value);
uint32_t timer_get_load(uint32_t timer, enum timer_sub sub);
void timer_set_match(uint32_t timer, enum timer_sub sub, uint32_t value);
void timer_set_prescale(uint32_t timer, enum timer_sub sub, uint32_t prescale);
uint32_t timer_get_value(uint32_t timer, enum timer_sub sub);
void timer_set_value(uint32_t timer, enum timer_sub sub, uint32_t value);

void timer_enable_interrupts(uint32_t timer, uint32_t ints);
void timer_disable_interrupts(uint32_t timer, uint32_t ints);
uint32_t timer_get_interrupt_status(uint32_t timer, bool masked);
void timer_clear_interrupt_flags(uint32_t timer, uint32_t ints);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_MSP432_E4_TIMER_H */
