/** @defgroup rtc_file RTC peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Real-Time Clock (RTC)</b>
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

#include <libopencm3/cc23xx/rtc.h>

/** @brief Read the 32-bit RTC time slice in units of 8 us (@ref RTC_TIME8U).
 *
 * Represents bits [34:3] of the hardware RTC counter; overflows every
 * ~9 hours 32 minutes.
 *
 * @returns Current 32-bit RTC count in 8 us ticks.
 */
uint32_t rtc_get_time_8us(void)
{
	return RTC_TIME8U;
}

/** @brief Read the 32-bit upper RTC time slice (@ref RTC_TIME524M).
 *
 * Represents bits [50:19] of the hardware RTC counter (524.288 ms per LSB).
 *
 * @returns Current 32-bit upper RTC count in 524.288 ms ticks.
 */
uint32_t rtc_get_time_524ms(void)
{
	return RTC_TIME524M;
}

/** @brief Read a coherent 48-bit RTC timestamp in units of 8 us.
 *
 * Combines @ref RTC_TIME524M (bits [50:19]) and @ref RTC_TIME8U (bits [34:3]),
 * verifying their 16-bit overlap (bits [34:19]) to avoid rollover tearing.
 * Overflows after ~71.4 years.
 *
 * @returns Current 48-bit RTC count in 8 us ticks.
 */
uint64_t rtc_get_time_48bit_8us(void)
{
	uint32_t time524ms;
	uint32_t time8us;

	do {
		time524ms = RTC_TIME524M;
		time8us = RTC_TIME8U;
	} while ((time8us >> 16U) != (time524ms & 0xFFFFU));

	return ((uint64_t)(time524ms & 0xFFFF0000U) << 16U) | (uint64_t)time8us;
}

/** @brief Reset the RTC counter to 0 and resume counting. */
void rtc_reset(void)
{
	RTC_CTL = RTC_CTL_RST;
}

/** @brief Set Channel 0 compare value in 8 us units (auto-arms Channel 0).
 *
 * Writing @ref RTC_CH0CC8U automatically arms Channel 0 and clears any pending
 * @ref RTC_INT_EV0 status bit in hardware.
 *
 * @param[in] value_8us Target value compared against @ref RTC_TIME8U.
 */
void rtc_set_ch0_compare(uint32_t value_8us)
{
	RTC_CH0CC8U = value_8us;
}

/** @brief Read the current Channel 0 compare register (@ref RTC_CH0CC8U). */
uint32_t rtc_get_ch0_compare(void)
{
	return RTC_CH0CC8U;
}

/** @brief Disarm one or more RTC channels without triggering an event.
 *
 * @param[in] channels Bitwise OR of @ref rtc_arm flags
 *                     (@ref RTC_ARM_CH0, @ref RTC_ARM_CH1).
 */
void rtc_disarm_channel(uint32_t channels)
{
	RTC_ARMCLR = channels & RTC_ARM_ALL;
}

/** @brief Check whether the specified RTC channel is currently armed.
 *
 * @param[in] channel @ref RTC_ARM_CH0 or @ref RTC_ARM_CH1.
 * @returns True if the channel is armed in @ref RTC_ARMSET.
 */
bool rtc_channel_is_armed(uint32_t channel)
{
	return (RTC_ARMSET & (channel & RTC_ARM_ALL)) != 0U;
}

/** @brief Configure Channel 1 capture input edge polarity.
 *
 * @param[in] edge @ref RTC_CH1CFG_EDGE_RISE or @ref RTC_CH1CFG_EDGE_FALL.
 */
void rtc_configure_ch1_capture(uint32_t edge)
{
	RTC_CH1CFG = edge & RTC_CH1CFG_EDGE;
}

/** @brief Arm Channel 1 for capture operation. */
void rtc_arm_ch1(void)
{
	RTC_ARMSET = RTC_ARM_CH1;
}

/** @brief Read the 21-bit Channel 1 captured 8 us timestamp.
 *
 * Reading @ref RTC_CH1CC8U automatically clears @ref RTC_INT_EV1 in hardware.
 *
 * @returns Captured 21-bit @ref RTC_TIME8U value.
 */
uint32_t rtc_get_ch1_capture(void)
{
	return RTC_CH1CC8U & RTC_CH1CC8U_VAL_MASK;
}

/** @brief Enable selected RTC interrupt sources.
 *
 * @param[in] mask Bitwise OR of @ref rtc_int flags.
 */
void rtc_enable_interrupts(uint32_t mask)
{
	RTC_IMSET = mask & RTC_INT_ALL;
}

/** @brief Disable selected RTC interrupt sources.
 *
 * @param[in] mask Bitwise OR of @ref rtc_int flags.
 */
void rtc_disable_interrupts(uint32_t mask)
{
	RTC_IMCLR = mask & RTC_INT_ALL;
}

/** @brief Clear selected RTC interrupt flags.
 *
 * @param[in] mask Bitwise OR of @ref rtc_int flags.
 */
void rtc_clear_interrupts(uint32_t mask)
{
	RTC_ICLR = mask & RTC_INT_ALL;
}

/** @brief Software-trigger selected RTC interrupt flags.
 *
 * @param[in] mask Bitwise OR of @ref rtc_int flags.
 */
void rtc_set_interrupts(uint32_t mask)
{
	RTC_ISET = mask & RTC_INT_ALL;
}

/** @brief Read raw RTC interrupt status (@ref RTC_RIS). */
uint32_t rtc_get_raw_interrupt_status(void)
{
	return RTC_RIS;
}

/** @brief Read masked RTC interrupt status (@ref RTC_MIS). */
uint32_t rtc_get_masked_interrupt_status(void)
{
	return RTC_MIS;
}

/** @brief Configure whether the RTC freezes while the CPU is debug-halted.
 *
 * @param[in] halt True to freeze RTC during debugger halt, false to free-run.
 */
void rtc_set_debug_halt(bool halt)
{
	RTC_EMU = halt ? RTC_EMU_HALT_STOP : RTC_EMU_HALT_RUN;
}

/**@}*/
