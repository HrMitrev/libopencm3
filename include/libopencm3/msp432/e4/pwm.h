/** @defgroup pwm_defines Pulse Width Modulator (PWM) Defines
 *
 * @ingroup MSP432E4xx_defines
 *
 * @brief Defined Constants and Types for the MSP432E4xx PWM Peripheral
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

#ifndef LIBOPENCM3_MSP432_E4_PWM_H
#define LIBOPENCM3_MSP432_E4_PWM_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/msp432/e4/memorymap.h>
#include <stdbool.h>
#include <stdint.h>

#define PWM0				PWM0_BASE

/* --- Global PWM Registers ------------------------------------------------ */

#define PWM_CTL(pwm)			MMIO32((pwm) + 0x000U)
#define PWM_SYNC(pwm)			MMIO32((pwm) + 0x004U)
#define PWM_ENABLE(pwm)			MMIO32((pwm) + 0x008U)
#define PWM_INVERT(pwm)			MMIO32((pwm) + 0x00CU)
#define PWM_FAULT(pwm)			MMIO32((pwm) + 0x010U)
#define PWM_INTEN(pwm)			MMIO32((pwm) + 0x014U)
#define PWM_RIS(pwm)			MMIO32((pwm) + 0x018U)
#define PWM_ISC(pwm)			MMIO32((pwm) + 0x01CU)
#define PWM_STATUS(pwm)			MMIO32((pwm) + 0x020U)
#define PWM_FAULTVAL(pwm)		MMIO32((pwm) + 0x024U)
#define PWM_ENUPD(pwm)			MMIO32((pwm) + 0x028U)
#define PWM_PP(pwm)			MMIO32((pwm) + 0xFC0U)
#define PWM_CC(pwm)			MMIO32((pwm) + 0xFC8U)

/* --- Per-Generator Registers (gen = 0..3) -------------------------------- */

#define PWM_GEN_CTL(pwm, g)		MMIO32((pwm) + 0x040U + ((g) * 0x40U))
#define PWM_GEN_INTEN(pwm, g)		MMIO32((pwm) + 0x044U + ((g) * 0x40U))
#define PWM_GEN_RIS(pwm, g)		MMIO32((pwm) + 0x048U + ((g) * 0x40U))
#define PWM_GEN_ISC(pwm, g)		MMIO32((pwm) + 0x04CU + ((g) * 0x40U))
#define PWM_GEN_LOAD(pwm, g)		MMIO32((pwm) + 0x050U + ((g) * 0x40U))
#define PWM_GEN_COUNT(pwm, g)		MMIO32((pwm) + 0x054U + ((g) * 0x40U))
#define PWM_GEN_CMPA(pwm, g)		MMIO32((pwm) + 0x058U + ((g) * 0x40U))
#define PWM_GEN_CMPB(pwm, g)		MMIO32((pwm) + 0x05CU + ((g) * 0x40U))
#define PWM_GEN_GENA(pwm, g)		MMIO32((pwm) + 0x060U + ((g) * 0x40U))
#define PWM_GEN_GENB(pwm, g)		MMIO32((pwm) + 0x064U + ((g) * 0x40U))
#define PWM_GEN_DBCTL(pwm, g)		MMIO32((pwm) + 0x068U + ((g) * 0x40U))
#define PWM_GEN_DBRISE(pwm, g)		MMIO32((pwm) + 0x06CU + ((g) * 0x40U))
#define PWM_GEN_DBFALL(pwm, g)		MMIO32((pwm) + 0x070U + ((g) * 0x40U))

/* --- PWM_GEN_CTL Values -------------------------------------------------- */

#define PWM_GEN_CTL_ENABLE		(1U << 0U)
#define PWM_GEN_CTL_MODE_UPDOWN		(1U << 1U)
#define PWM_GEN_CTL_DEBUG		(1U << 2U)

/* --- PWM_CC Values ------------------------------------------------------- */

#define PWM_CC_USEPWM			(1U << 8U)
#define PWM_CC_PWMDIV_MASK		0x00000007U

/* --- PWM Output Channel Bits (0..7) -------------------------------------- */

#define PWM_OUT_BIT(ch)			(1U << (ch))

BEGIN_DECLS

void pwm_set_clock_divider(uint32_t pwm, bool use_div, uint8_t div_code);
void pwm_gen_configure(uint32_t pwm, uint8_t gen, uint32_t ctl_flags);
void pwm_gen_set_period(uint32_t pwm, uint8_t gen, uint16_t period);
uint16_t pwm_gen_get_period(uint32_t pwm, uint8_t gen);
void pwm_gen_enable(uint32_t pwm, uint8_t gen);
void pwm_gen_disable(uint32_t pwm, uint8_t gen);
void pwm_set_pulse_width(uint32_t pwm, uint8_t out_ch, uint16_t width);
void pwm_output_enable(uint32_t pwm, uint32_t out_mask, bool enable);
void pwm_output_invert(uint32_t pwm, uint32_t out_mask, bool invert);
void pwm_deadband_enable(uint32_t pwm, uint8_t gen, uint16_t rise,
			 uint16_t fall);
void pwm_deadband_disable(uint32_t pwm, uint8_t gen);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_MSP432_E4_PWM_H */
