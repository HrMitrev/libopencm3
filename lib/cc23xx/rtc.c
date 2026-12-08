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

/** @brief Read the 32-bit RTC time slice with 8 us resolution.
 *
 * @returns Current RTC time in 8 us ticks (bits [34:3]).
 */
uint32_t rtc_get_time_8us(void)
{
	return RTC_TIME8U;
}

/** @brief Read a tear-free 48-bit RTC timestamp with 8 us resolution.
 *
 * Combines RTC_TIME524M (bits [50:19]) and RTC_TIME8U (bits [34:3]),
 * verifying the 16-bit overlap to handle counter rollover during readout.
 *
 * @returns 48-bit RTC time in 8 us ticks.
 */
uint64_t rtc_get_time_48bit_8us(void)
{
	uint32_t time524ms = RTC_TIME524M;
	uint32_t time8us = RTC_TIME8U;

	if ((time8us >> 16U) != (time524ms & 0xFFFFU)) {
		time524ms = RTC_TIME524M;
	}

	return ((uint64_t)(time524ms & 0xFFFF0000U) << 16U) | (uint64_t)time8us;
}

/** @brief Set the RTC Channel 0 compare value (8 us resolution) and arm it.
 *
 * @param[in] value Compare target against RTC_TIME8U.
 */
void rtc_set_compare_8us(uint32_t value)
{
	RTC_CH0CC8U = value;
}

/** @brief Disarm one or more RTC channels.
 *
 * @param[in] ch_mask Bitmask of RTC_ARM_CH0 / RTC_ARM_CH1.
 */
void rtc_disarm_channel(uint32_t ch_mask)
{
	RTC_ARMCLR = ch_mask;
}

/** @brief Enable RTC interrupt(s).
 *
 * @param[in] mask Bitmask of RTC_INT_EV0 / RTC_INT_EV1.
 */
void rtc_enable_interrupts(uint32_t mask)
{
	RTC_IMSET = mask;
}

/** @brief Disable RTC interrupt(s).
 *
 * @param[in] mask Bitmask of RTC_INT_EV0 / RTC_INT_EV1.
 */
void rtc_disable_interrupts(uint32_t mask)
{
	RTC_IMCLR = mask;
}

/** @brief Clear pending RTC interrupt flag(s).
 *
 * @param[in] mask Bitmask of RTC_INT_EV0 / RTC_INT_EV1.
 */
void rtc_clear_interrupts(uint32_t mask)
{
	RTC_ICLR = mask;
}

/** @brief Configure whether RTC halts when the CPU is halted by debug.
 *
 * @param[in] halt True to freeze RTC on debug halt, false to free-run.
 */
void rtc_set_debug_halt(bool halt)
{
	RTC_EMU = halt ? RTC_EMU_HALT : 0U;
}

/**@}*/
