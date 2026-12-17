/** @defgroup pmud_file PMUD peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Power Management Unit Digital
 * (PMUD / BATMON)</b>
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

/*
 * BATMON temperature sensor linear correction coefficients from TI LPF3 SDK:
 *   T_real   = 1.04348435  * T_batmon - 6.71741627
 *   T_batmon = 0.958327741 * T_real   + 6.43748636
 *
 * With Q9.2 input (2 fractional bits), p1 is scaled by 2^20 and p0 by 2^22,
 * producing a Q22 intermediate result rounded to integer degrees Celsius.
 */
#define PMUD_TEMP_TO_REAL_P1		1094172
#define PMUD_TEMP_TO_REAL_P0		(-28174886)
#define PMUD_TEMP_FROM_REAL_P1		1004879
#define PMUD_TEMP_FROM_REAL_P0		27000775
#define PMUD_TEMP_SCALE_HALF		(1 << 21)
#define PMUD_TEMP_SCALE_DIV		(1 << 22)
#define PMUD_TEMP_HW_MIN		(-256)
#define PMUD_TEMP_HW_MAX		255
#define PMUD_TEMP_INPUT_MIN		(-300)
#define PMUD_TEMP_INPUT_MAX		300
#define PMUD_DCDC_TH_MIN		1U
#define PMUD_DCDC_TH_MAX		100U

static uint32_t pmud_mv_to_code(uint16_t mv)
{
	uint32_t code = (((uint32_t)mv) << PMUD_BAT_INT_SHIFT) / 1000U;

	return code & PMUD_BAT_MASK;
}

static uint32_t pmud_temperature_c_to_code(int16_t temp_c)
{
	int32_t clamped = (int32_t)temp_c;
	int32_t batmon;

	if (clamped < PMUD_TEMP_INPUT_MIN) {
		clamped = PMUD_TEMP_INPUT_MIN;
	} else if (clamped > PMUD_TEMP_INPUT_MAX) {
		clamped = PMUD_TEMP_INPUT_MAX;
	}

	batmon = ((clamped * 4) * PMUD_TEMP_FROM_REAL_P1) +
		 PMUD_TEMP_FROM_REAL_P0;
	if (batmon > 0) {
		batmon = (batmon + PMUD_TEMP_SCALE_HALF) / PMUD_TEMP_SCALE_DIV;
	} else {
		batmon = (batmon - PMUD_TEMP_SCALE_HALF) / PMUD_TEMP_SCALE_DIV;
	}

	if (batmon > PMUD_TEMP_HW_MAX) {
		batmon = PMUD_TEMP_HW_MAX;
	} else if (batmon < PMUD_TEMP_HW_MIN) {
		batmon = PMUD_TEMP_HW_MIN;
	}

	return ((uint32_t)batmon << PMUD_TEMP_INT_SHIFT) & PMUD_TEMP_INT_MASK;
}

/** @brief Enable BATMON battery voltage and temperature measurements.
 *
 * Enables @ref PMUD_CTL_CALC_EN and @ref PMUD_CTL_MEAS_EN while explicitly
 * keeping @ref PMUD_CTL_HYST_EN disabled per TI CC23xx errata to preserve
 * temperature measurement accuracy.
 */
void pmud_enable(void)
{
	PMUD_CTL = PMUD_CTL_CALC_EN | PMUD_CTL_MEAS_EN;
}

/** @brief Disable BATMON battery voltage and temperature measurements. */
void pmud_disable(void)
{
	PMUD_CTL = 0U;
}

/** @brief Configure the BATMON measurement cycle period.
 *
 * @param[in] period One of `PMUD_MEASCFG_PER_*`.
 */
void pmud_set_meas_period(uint32_t period)
{
	PMUD_MEASCFG = period & PMUD_MEASCFG_PER_MASK;
}

/** @brief Check whether a new battery voltage measurement is available.
 *
 * @returns True if @ref PMUD_BATUPD_STA is set.
 */
bool pmud_battery_is_updated(void)
{
	return (PMUD_BATUPD & PMUD_BATUPD_STA) != 0U;
}

/** @brief Wait until a battery voltage measurement is ready.
 *
 * Polls @ref PMUD_BATUPD until @ref PMUD_BATUPD_STA is set.
 */
void pmud_wait_battery_ready(void)
{
	while ((PMUD_BATUPD & PMUD_BATUPD_STA) == 0U) {
		continue;
	}
}

/** @brief Clear the battery voltage measurement update flag. */
void pmud_clear_battery_updated(void)
{
	PMUD_BATUPD = PMUD_BATUPD_STA;
}

/** @brief Read the raw battery voltage measurement code.
 *
 * @returns Unsigned 3.8 fixed-point voltage code (bits [10:8] integer V,
 *          bits [7:0] fractional 1/256 V).
 */
uint32_t pmud_get_battery_raw(void)
{
	return PMUD_BAT & PMUD_BAT_MASK;
}

/** @brief Read the last measured battery voltage in millivolts.
 *
 * Converts the 3.8 fixed-point @ref PMUD_BAT reading to millivolts, rounded to
 * the nearest integer millivolt.
 *
 * @returns Battery voltage in millivolts.
 */
uint16_t pmud_get_battery_mv(void)
{
	uint32_t raw = PMUD_BAT & PMUD_BAT_MASK;
	uint32_t mv = ((raw * 1000U) + (1U << (PMUD_BAT_INT_SHIFT - 1U))) >>
		      PMUD_BAT_INT_SHIFT;

	return (uint16_t)mv;
}

/** @brief Set the battery voltage upper limit threshold.
 *
 * @param[in] mv Upper voltage threshold in millivolts.
 */
void pmud_set_battery_upper_limit_mv(uint16_t mv)
{
	PMUD_BATTUL = pmud_mv_to_code(mv);
}

/** @brief Set the battery voltage lower limit threshold.
 *
 * @param[in] mv Lower voltage threshold in millivolts.
 */
void pmud_set_battery_lower_limit_mv(uint16_t mv)
{
	PMUD_BATTLL = pmud_mv_to_code(mv);
}

/** @brief Check whether a new temperature measurement is available.
 *
 * @returns True if @ref PMUD_TEMPUPD_STA is set.
 */
bool pmud_temperature_is_updated(void)
{
	return (PMUD_TEMPUPD & PMUD_TEMPUPD_STA) != 0U;
}

/** @brief Wait until a temperature measurement is ready.
 *
 * Polls @ref PMUD_TEMPUPD until @ref PMUD_TEMPUPD_STA is set.
 */
void pmud_wait_temperature_ready(void)
{
	while ((PMUD_TEMPUPD & PMUD_TEMPUPD_STA) == 0U) {
		continue;
	}
}

/** @brief Clear the temperature measurement update flag. */
void pmud_clear_temperature_updated(void)
{
	PMUD_TEMPUPD = PMUD_TEMPUPD_STA;
}

/** @brief Read the raw sign-extended BATMON temperature in 0.25 degC units.
 *
 * Extracts the 11-bit signed two's complement fixed-point value (Q9.2) from
 * @ref PMUD_TEMP without applying non-linearity compensation.
 *
 * @returns Raw temperature in quarter-degrees Celsius.
 */
int16_t pmud_get_temperature_raw_quarter_c(void)
{
	uint32_t code = (PMUD_TEMP & PMUD_TEMP_MASK) >> PMUD_TEMP_FRAC_SHIFT;

	if ((code & 0x0400U) != 0U) {
		code |= 0xFFFFF800U;
	}

	return (int16_t)(int32_t)code;
}

/** @brief Read the compensated die temperature in degrees Celsius.
 *
 * Reads @ref PMUD_TEMP and applies TI's linear calibration transfer function
 * to compensate for BATMON sensor non-linearity, rounding to the nearest
 * integer degree Celsius.
 *
 * @returns Temperature in degrees Celsius.
 */
int16_t pmud_get_temperature_c(void)
{
	int32_t raw_q2 = (int32_t)pmud_get_temperature_raw_quarter_c();
	int32_t real = (raw_q2 * PMUD_TEMP_TO_REAL_P1) + PMUD_TEMP_TO_REAL_P0;

	if (real > 0) {
		real = (real + PMUD_TEMP_SCALE_HALF) / PMUD_TEMP_SCALE_DIV;
	} else {
		real = (real - PMUD_TEMP_SCALE_HALF) / PMUD_TEMP_SCALE_DIV;
	}

	return (int16_t)real;
}

/** @brief Set the temperature upper limit threshold in degrees Celsius.
 *
 * Applies the inverse BATMON calibration transfer function before writing
 * @ref PMUD_TEMPUL.
 *
 * @param[in] temp_c Upper temperature threshold in degrees Celsius.
 */
void pmud_set_temperature_upper_limit_c(int16_t temp_c)
{
	PMUD_TEMPUL = pmud_temperature_c_to_code(temp_c);
}

/** @brief Set the temperature lower limit threshold in degrees Celsius.
 *
 * Applies the inverse BATMON calibration transfer function before writing
 * @ref PMUD_TEMPLL.
 *
 * @param[in] temp_c Lower temperature threshold in degrees Celsius.
 */
void pmud_set_temperature_lower_limit_c(int16_t temp_c)
{
	PMUD_TEMPLL = pmud_temperature_c_to_code(temp_c);
}

/** @brief Enable selected BATMON events to contribute to AON_PMU_COMB.
 *
 * @param[in] mask Bitwise OR of @ref pmud_events flags.
 */
void pmud_enable_events(uint32_t mask)
{
	PMUD_EVENTMASK |= mask & PMUD_EVENT_ALL;
}

/** @brief Disable selected BATMON events from contributing to AON_PMU_COMB.
 *
 * @param[in] mask Bitwise OR of @ref pmud_events flags.
 */
void pmud_disable_events(uint32_t mask)
{
	PMUD_EVENTMASK &= ~(mask & PMUD_EVENT_ALL);
}

/** @brief Read BATMON event status flags.
 *
 * @param[in] masked True to mask status with @ref PMUD_EVENTMASK, false to
 *                   return raw @ref PMUD_EVENT flags.
 * @returns Bitwise OR of active @ref pmud_events flags.
 */
uint32_t pmud_get_event_status(bool masked)
{
	uint32_t events = PMUD_EVENT & PMUD_EVENT_ALL;

	if (masked) {
		events &= PMUD_EVENTMASK;
	}

	return events;
}

/** @brief Clear latched BATMON event status flags.
 *
 * @param[in] mask Bitwise OR of @ref pmud_events flags to clear.
 */
void pmud_clear_events(uint32_t mask)
{
	PMUD_EVENT = mask & PMUD_EVENT_ALL;
}

/** @brief Enable the DCDC load meter. */
void pmud_enable_dcdc_load_meter(void)
{
	PMUD_DCDCCFG |= PMUD_DCDCCFG_LMEN;
}

/** @brief Disable the DCDC load meter. */
void pmud_disable_dcdc_load_meter(void)
{
	PMUD_DCDCCFG &= ~PMUD_DCDCCFG_LMEN;
}

/** @brief Configure hardware adaptive DCDC IPEAK adjustment thresholds.
 *
 * Thresholds are clamped to the valid hardware percentage range [1, 100].
 *
 * @param[in] enable True to enable adaptive IPEAK adjustment, false to disable.
 * @param[in] low_th Low load meter threshold percentage (1..100).
 * @param[in] high_th High load meter threshold percentage (1..100).
 */
void pmud_configure_dcdc_adaptive_ipeak(bool enable, uint8_t low_th,
					uint8_t high_th)
{
	uint32_t cfg = PMUD_DCDCCFG;
	uint32_t lo = low_th;
	uint32_t hi = high_th;

	if (lo < PMUD_DCDC_TH_MIN) {
		lo = PMUD_DCDC_TH_MIN;
	} else if (lo > PMUD_DCDC_TH_MAX) {
		lo = PMUD_DCDC_TH_MAX;
	}

	if (hi < PMUD_DCDC_TH_MIN) {
		hi = PMUD_DCDC_TH_MIN;
	} else if (hi > PMUD_DCDC_TH_MAX) {
		hi = PMUD_DCDC_TH_MAX;
	}

	cfg &= ~(PMUD_DCDCCFG_LM_HIGHTH_MASK | PMUD_DCDCCFG_LM_LOWTH_MASK |
		 PMUD_DCDCCFG_ADP_IPEAK_EN);
	cfg |= (hi << PMUD_DCDCCFG_LM_HIGHTH_SHIFT) |
	       (lo << PMUD_DCDCCFG_LM_LOWTH_SHIFT);
	if (enable) {
		cfg |= PMUD_DCDCCFG_ADP_IPEAK_EN;
	}

	PMUD_DCDCCFG = cfg;
}

/** @brief Read the DCDC load meter output percentage (1..100).
 *
 * @returns Current DCDC load percentage.
 */
uint8_t pmud_get_dcdc_load(void)
{
	return (uint8_t)((PMUD_DCDCSTAT & PMUD_DCDCSTAT_LOAD_MASK) >>
			 PMUD_DCDCSTAT_LOAD_SHIFT);
}

/** @brief Read the currently active DCDC IPEAK setting.
 *
 * @returns 3-bit DCDC IPEAK value from @ref PMUD_DCDCSTAT.
 */
uint8_t pmud_get_dcdc_ipeak(void)
{
	return (uint8_t)((PMUD_DCDCSTAT & PMUD_DCDCSTAT_IPEAK_MASK) >>
			 PMUD_DCDCSTAT_IPEAK_SHIFT);
}

/**@}*/
