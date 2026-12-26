/** @defgroup pwm_file Pulse Width Modulator (PWM)
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx PWM Driver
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

#include <libopencm3/msp432/e4/pwm.h>

void pwm_set_clock_divider(uint32_t pwm, bool use_div, uint8_t div_code)
{
	if (use_div) {
		PWM_CC(pwm) = PWM_CC_USEPWM | (div_code & PWM_CC_PWMDIV_MASK);
	} else {
		PWM_CC(pwm) = 0U;
	}
}

void pwm_gen_configure(uint32_t pwm, uint8_t gen, uint32_t ctl_flags)
{
	PWM_GEN_CTL(pwm, gen) = ctl_flags & ~PWM_GEN_CTL_ENABLE;

	/* Default standard edge/center-aligned generator actions */
	if ((ctl_flags & PWM_GEN_CTL_MODE_UPDOWN) != 0U) {
		/* Up-down: high on CMPA up, low on CMPA down */
		PWM_GEN_GENA(pwm, gen) = (0x3U << 4U) | (0x2U << 6U);
		PWM_GEN_GENB(pwm, gen) = (0x3U << 8U) | (0x2U << 10U);
	} else {
		/* Count-down: high on LOAD, low on CMPA/CMPB down */
		PWM_GEN_GENA(pwm, gen) = (0x3U << 2U) | (0x2U << 6U);
		PWM_GEN_GENB(pwm, gen) = (0x3U << 2U) | (0x2U << 10U);
	}
}

void pwm_gen_set_period(uint32_t pwm, uint8_t gen, uint16_t period)
{
	if ((PWM_GEN_CTL(pwm, gen) & PWM_GEN_CTL_MODE_UPDOWN) != 0U) {
		PWM_GEN_LOAD(pwm, gen) = (uint32_t)(period >> 1U);
	} else {
		PWM_GEN_LOAD(pwm, gen) = (period > 0U) ? (uint32_t)(period - 1U) : 0U;
	}
}

uint16_t pwm_gen_get_period(uint32_t pwm, uint8_t gen)
{
	uint32_t load = PWM_GEN_LOAD(pwm, gen);

	if ((PWM_GEN_CTL(pwm, gen) & PWM_GEN_CTL_MODE_UPDOWN) != 0U) {
		return (uint16_t)(load << 1U);
	}
	return (uint16_t)(load + 1U);
}

void pwm_gen_enable(uint32_t pwm, uint8_t gen)
{
	PWM_GEN_CTL(pwm, gen) |= PWM_GEN_CTL_ENABLE;
}

void pwm_gen_disable(uint32_t pwm, uint8_t gen)
{
	PWM_GEN_CTL(pwm, gen) &= ~PWM_GEN_CTL_ENABLE;
}

void pwm_set_pulse_width(uint32_t pwm, uint8_t out_ch, uint16_t width)
{
	uint8_t gen = out_ch >> 1U;
	uint32_t load = PWM_GEN_LOAD(pwm, gen);
	uint32_t cmp;

	if ((PWM_GEN_CTL(pwm, gen) & PWM_GEN_CTL_MODE_UPDOWN) != 0U) {
		cmp = (width >> 1U);
	} else {
		cmp = (width < load) ? (load - width) : 0U;
	}

	if ((out_ch & 1U) == 0U) {
		PWM_GEN_CMPA(pwm, gen) = cmp;
	} else {
		PWM_GEN_CMPB(pwm, gen) = cmp;
	}
}

void pwm_output_enable(uint32_t pwm, uint32_t out_mask, bool enable)
{
	if (enable) {
		PWM_ENABLE(pwm) |= out_mask;
	} else {
		PWM_ENABLE(pwm) &= ~out_mask;
	}
}

void pwm_output_invert(uint32_t pwm, uint32_t out_mask, bool invert)
{
	if (invert) {
		PWM_INVERT(pwm) |= out_mask;
	} else {
		PWM_INVERT(pwm) &= ~out_mask;
	}
}

void pwm_deadband_enable(uint32_t pwm, uint8_t gen, uint16_t rise,
			 uint16_t fall)
{
	PWM_GEN_DBRISE(pwm, gen) = rise & 0x0FFFU;
	PWM_GEN_DBFALL(pwm, gen) = fall & 0x0FFFU;
	PWM_GEN_DBCTL(pwm, gen) |= 1U;
}

void pwm_deadband_disable(uint32_t pwm, uint8_t gen)
{
	PWM_GEN_DBCTL(pwm, gen) &= ~1U;
}
