/** @defgroup pmud_file PMUD peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx PMUD Temperature and Battery Monitor</b>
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

#include <libopencm3/cc23xx/pmud.h>

/* Fixed-point linear correction coefficients for CC23xx BATMON temperature:
 *   T_real(T)   = 1.04348435 * T - 6.71741627   (p1 * 2^20, p0 * 2^22)
 *   T_batmon(T) = 0.95832774 * T + 6.43748636   (p1 * 2^20, p0 * 2^22)
 */
#define PMUD_TO_REAL_P1			1094172
#define PMUD_TO_REAL_P0			(-28174886)
#define PMUD_FROM_REAL_P1		1004879
#define PMUD_FROM_REAL_P0		27000775
#define PMUD_SCALE_HALF			(1 << 21)
#define PMUD_SCALE_DIV			(1 << 22)
#define PMUD_BATMON_TEMP_MAX		255
#define PMUD_BATMON_TEMP_MIN		(-256)

static uint32_t pmud_temp_degrees_to_code(int16_t temp_c)
{
	int32_t scaled = (4 * (int32_t)temp_c * PMUD_FROM_REAL_P1) +
			 PMUD_FROM_REAL_P0;
	int32_t batmon_temp;

	if (scaled > 0) {
		batmon_temp = (scaled + PMUD_SCALE_HALF) / PMUD_SCALE_DIV;
	} else {
		batmon_temp = (scaled - PMUD_SCALE_HALF) / PMUD_SCALE_DIV;
	}

	if (batmon_temp > PMUD_BATMON_TEMP_MAX) {
		batmon_temp = PMUD_BATMON_TEMP_MAX;
	} else if (batmon_temp < PMUD_BATMON_TEMP_MIN) {
		batmon_temp = PMUD_BATMON_TEMP_MIN;
	}

	return ((uint32_t)batmon_temp & PMUD_TEMP_INT_MASK) <<
	       PMUD_TEMP_INT_SHIFT;
}

/** @brief Enable PMUD battery and temperature measurements.
 *
 * Clears all event masks and enables measurement and calculation blocks with
 * hardware hysteresis disabled (avoiding the BATMON hysteresis accuracy bug).
 */
void pmud_enable(void)
{
	PMUD_EVENTMASK = 0U;
	PMUD_CTL = PMUD_CTL_CALC_EN | PMUD_CTL_MEAS_EN;
}

/** @brief Wait until the first PMUD temperature measurement is ready. */
void pmud_wait_temp_ready(void)
{
	while ((PMUD_TEMPUPD & PMUD_TEMPUPD_STA) == 0U) {
	}
}

/** @brief Wait until the first PMUD battery voltage measurement is ready. */
void pmud_wait_bat_ready(void)
{
	while ((PMUD_BATUPD & PMUD_BATUPD_STA) == 0U) {
	}
}

/** @brief Read the compensated on-die temperature in degrees Celsius.
 *
 * Reads the 9.2 two's-complement BATMON temperature register and applies the
 * CC23xx non-linearity correction.
 *
 * @returns Temperature in degrees Celsius.
 */
int16_t pmud_get_temperature_c(void)
{
	uint32_t reg32 = (PMUD_TEMP >> PMUD_TEMP_FULL_SHIFT) &
			 PMUD_TEMP_FULL_MASK;
	int32_t raw_q2;
	int32_t scaled;

	if ((reg32 & PMUD_TEMP_SIGN_BIT) != 0U) {
		reg32 |= ~PMUD_TEMP_FULL_MASK;
	}
	raw_q2 = (int32_t)reg32;

	scaled = (raw_q2 * PMUD_TO_REAL_P1) + PMUD_TO_REAL_P0;
	if (scaled > 0) {
		scaled = (scaled + PMUD_SCALE_HALF) / PMUD_SCALE_DIV;
	} else {
		scaled = (scaled - PMUD_SCALE_HALF) / PMUD_SCALE_DIV;
	}

	return (int16_t)scaled;
}

/** @brief Read the VDDS supply voltage in millivolts.
 *
 * Converts the 3.8 fixed-point volts reading in PMUD_BAT to rounded millivolts.
 *
 * @returns Supply voltage in millivolts.
 */
uint16_t pmud_get_battery_mv(void)
{
	uint32_t reg32 = PMUD_BAT & PMUD_BAT_FULL_MASK;

	reg32 *= 1000U;
	reg32 = (reg32 + (1U << (PMUD_BAT_INT_SHIFT - 1U))) >>
		PMUD_BAT_INT_SHIFT;

	return (uint16_t)reg32;
}

/** @brief Program the PMUD upper temperature comparator threshold.
 *
 * @param[in] temp_c Upper threshold in real degrees Celsius.
 */
void pmud_set_temp_upper_limit(int16_t temp_c)
{
	PMUD_TEMPUL = pmud_temp_degrees_to_code(temp_c);
}

/** @brief Program the PMUD lower temperature comparator threshold.
 *
 * @param[in] temp_c Lower threshold in real degrees Celsius.
 */
void pmud_set_temp_lower_limit(int16_t temp_c)
{
	PMUD_TEMPLL = pmud_temp_degrees_to_code(temp_c);
}

/** @brief Enable one or more PMUD event interrupt mask bits.
 *
 * @param[in] mask Bitmask of @ref PMUD_EVENT_TEMP_OVER_UL etc.
 */
void pmud_enable_events(uint32_t mask)
{
	PMUD_EVENTMASK |= mask;
}

/** @brief Disable one or more PMUD event interrupt mask bits.
 *
 * @param[in] mask Bitmask of @ref PMUD_EVENT_TEMP_OVER_UL etc.
 */
void pmud_disable_events(uint32_t mask)
{
	PMUD_EVENTMASK &= ~mask;
}

/** @brief Read the active PMUD event flags.
 *
 * @returns Bitmask of active events from PMUD_EVENT.
 */
uint32_t pmud_get_events(void)
{
	return PMUD_EVENT;
}

/** @brief Clear one or more latched PMUD event flags (write-1-to-clear).
 *
 * @param[in] mask Bitmask of event flags to clear.
 */
void pmud_clear_events(uint32_t mask)
{
	PMUD_EVENT = mask;
}

/**@}*/
