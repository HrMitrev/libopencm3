/** @defgroup rtc_defines RTC Defines
 *
 * @brief <b>TI CC23xx Real-Time Clock (RTC) Registers and API</b>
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

#ifndef LIBOPENCM3_CC23XX_RTC_H
#define LIBOPENCM3_CC23XX_RTC_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- RTC registers ------------------------------------------------------- */

#define RTC_DESC			MMIO32(RTC_BASE + 0x000U)
#define RTC_CTL				MMIO32(RTC_BASE + 0x004U)
#define RTC_ARMSET			MMIO32(RTC_BASE + 0x008U)
#define RTC_ARMCLR			MMIO32(RTC_BASE + 0x00CU)
#define RTC_TIME8U			MMIO32(RTC_BASE + 0x018U)
#define RTC_TIME524M			MMIO32(RTC_BASE + 0x01CU)
#define RTC_CH0CC8U			MMIO32(RTC_BASE + 0x028U)
#define RTC_CH1CC8U			MMIO32(RTC_BASE + 0x038U)
#define RTC_CH1CFG			MMIO32(RTC_BASE + 0x03CU)
#define RTC_IMASK			MMIO32(RTC_BASE + 0x044U)
#define RTC_RIS				MMIO32(RTC_BASE + 0x048U)
#define RTC_MIS				MMIO32(RTC_BASE + 0x04CU)
#define RTC_ISET			MMIO32(RTC_BASE + 0x050U)
#define RTC_ICLR			MMIO32(RTC_BASE + 0x054U)
#define RTC_IMSET			MMIO32(RTC_BASE + 0x058U)
#define RTC_IMCLR			MMIO32(RTC_BASE + 0x05CU)
#define RTC_EMU				MMIO32(RTC_BASE + 0x060U)

/* --- RTC_CTL values ------------------------------------------------------ */

#define RTC_CTL_RST			BIT0

/* --- RTC_ARMSET / RTC_ARMCLR values -------------------------------------- */

#define RTC_ARM_CH0			BIT0
#define RTC_ARM_CH1			BIT1

/* --- RTC_CH1CFG values --------------------------------------------------- */

#define RTC_CH1CFG_EDGE_FALL		BIT0
#define RTC_CH1CFG_EDGE_RISE		0U

/* --- RTC interrupt bits (IMASK / RIS / MIS / ISET / ICLR / IMSET / IMCLR) */

#define RTC_INT_EV0			BIT0
#define RTC_INT_EV1			BIT1

/* --- RTC_EMU values ------------------------------------------------------ */

#define RTC_EMU_HALT			BIT0

BEGIN_DECLS

uint32_t rtc_get_time_8us(void);
uint64_t rtc_get_time_48bit_8us(void);
void rtc_set_compare_8us(uint32_t value);
void rtc_disarm_channel(uint32_t ch_mask);
void rtc_enable_interrupts(uint32_t mask);
void rtc_disable_interrupts(uint32_t mask);
void rtc_clear_interrupts(uint32_t mask);
void rtc_set_debug_halt(bool halt);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_RTC_H */
