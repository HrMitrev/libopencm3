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

/**@{*/

#ifndef LIBOPENCM3_CC23XX_RTC_H
#define LIBOPENCM3_CC23XX_RTC_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/* --- RTC registers ------------------------------------------------------- */

/** Module Description Register */
#define RTC_DESC			MMIO32(RTC_BASE + 0x000U)
/** RTC Control Register */
#define RTC_CTL				MMIO32(RTC_BASE + 0x004U)
/** Channel Arming Set Register */
#define RTC_ARMSET			MMIO32(RTC_BASE + 0x008U)
/** Channel Arming Clear Register */
#define RTC_ARMCLR			MMIO32(RTC_BASE + 0x00CU)
/** RTC Lower Time Slice ([34:3], 8 us resolution) */
#define RTC_TIME8U			MMIO32(RTC_BASE + 0x018U)
/** RTC Upper Time Slice ([50:19], 524.288 ms resolution) */
#define RTC_TIME524M			MMIO32(RTC_BASE + 0x01CU)
/** Channel 0 Compare Value Register (8 us resolution) */
#define RTC_CH0CC8U			MMIO32(RTC_BASE + 0x028U)
/** Channel 1 Capture Value Register (21-bit 8 us slice) */
#define RTC_CH1CC8U			MMIO32(RTC_BASE + 0x038U)
/** Channel 1 Input Configuration Register */
#define RTC_CH1CFG			MMIO32(RTC_BASE + 0x03CU)
/** Interrupt Mask Register */
#define RTC_IMASK			MMIO32(RTC_BASE + 0x044U)
/** Raw Interrupt Status Register */
#define RTC_RIS				MMIO32(RTC_BASE + 0x048U)
/** Masked Interrupt Status Register */
#define RTC_MIS				MMIO32(RTC_BASE + 0x04CU)
/** Interrupt Set Register */
#define RTC_ISET			MMIO32(RTC_BASE + 0x050U)
/** Interrupt Clear Register */
#define RTC_ICLR			MMIO32(RTC_BASE + 0x054U)
/** Interrupt Mask Set Register */
#define RTC_IMSET			MMIO32(RTC_BASE + 0x058U)
/** Interrupt Mask Clear Register */
#define RTC_IMCLR			MMIO32(RTC_BASE + 0x05CU)
/** Emulation (Debug Halt) Register */
#define RTC_EMU				MMIO32(RTC_BASE + 0x060U)

/* --- RTC_CTL fields ------------------------------------------------------ */

/** Reset the RTC counter and resume counting from 0 */
#define RTC_CTL_RST			BIT0

/* --- RTC_ARMSET / RTC_ARMCLR fields -------------------------------------- */

/** @defgroup rtc_arm RTC channel arming flags
 * @{*/
/** Channel 0 compare arm flag (read-only in ARMSET; write CH0CC8U to arm) */
#define RTC_ARM_CH0			BIT0
/** Channel 1 capture arm flag */
#define RTC_ARM_CH1			BIT1
/** All RTC channel arm flags */
#define RTC_ARM_ALL			(RTC_ARM_CH0 | RTC_ARM_CH1)
/**@}*/

#define RTC_ARMSET_CH1			RTC_ARM_CH1
#define RTC_ARMSET_CH0			RTC_ARM_CH0
#define RTC_ARMCLR_CH1			RTC_ARM_CH1
#define RTC_ARMCLR_CH0			RTC_ARM_CH0

/* --- RTC_CH1CC8U / RTC_CH1CFG fields ------------------------------------- */

#define RTC_CH1CC8U_VAL_SHIFT		0U
#define RTC_CH1CC8U_VAL_MASK		0x001FFFFFU

#define RTC_CH1CFG_EDGE			BIT0
#define RTC_CH1CFG_EDGE_RISE		0x00000000U
#define RTC_CH1CFG_EDGE_FALL		BIT0

/* --- Interrupt flags (IMASK / RIS / MIS / ISET / ICLR / IMSET / IMCLR) --- */

/** @defgroup rtc_int RTC interrupt flags
 * @{*/
/** Channel 0 compare event */
#define RTC_INT_EV0			BIT0
/** Channel 1 capture event */
#define RTC_INT_EV1			BIT1
/** All RTC interrupt flags */
#define RTC_INT_ALL			(RTC_INT_EV0 | RTC_INT_EV1)
/**@}*/

/* --- RTC_EMU fields ------------------------------------------------------ */

/** Freeze RTC counter when CPU is halted by debugger */
#define RTC_EMU_HALT			BIT0
#define RTC_EMU_HALT_RUN		0x00000000U
#define RTC_EMU_HALT_STOP		BIT0

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

uint32_t rtc_get_time_8us(void);
uint32_t rtc_get_time_524ms(void);
uint64_t rtc_get_time_48bit_8us(void);
void rtc_reset(void);

void rtc_set_ch0_compare(uint32_t value_8us);
uint32_t rtc_get_ch0_compare(void);
void rtc_disarm_channel(uint32_t channels);
bool rtc_channel_is_armed(uint32_t channel);

void rtc_configure_ch1_capture(uint32_t edge);
void rtc_arm_ch1(void);
uint32_t rtc_get_ch1_capture(void);

void rtc_enable_interrupts(uint32_t mask);
void rtc_disable_interrupts(uint32_t mask);
void rtc_clear_interrupts(uint32_t mask);
void rtc_set_interrupts(uint32_t mask);
uint32_t rtc_get_raw_interrupt_status(void);
uint32_t rtc_get_masked_interrupt_status(void);

void rtc_set_debug_halt(bool halt);

END_DECLS

#endif

/**@}*/
