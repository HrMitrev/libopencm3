/** @defgroup adc_defines Analog-to-Digital Converter (ADC) Defines
 *
 * @ingroup MSP432E4xx_defines
 *
 * @brief Defined Constants and Types for the MSP432E4xx ADC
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

#ifndef LIBOPENCM3_MSP432_E4_ADC_H
#define LIBOPENCM3_MSP432_E4_ADC_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/msp432/e4/memorymap.h>
#include <stdbool.h>
#include <stdint.h>

/* --- Convenience Base Macros --------------------------------------------- */

#define ADC0			ADC0_BASE
#define ADC1			ADC1_BASE

/* --- ADC Registers ------------------------------------------------------- */

#define ADC_ACTSS(adc)		MMIO32((adc) + 0x000U)
#define ADC_RIS(adc)		MMIO32((adc) + 0x004U)
#define ADC_IM(adc)		MMIO32((adc) + 0x008U)
#define ADC_ISC(adc)		MMIO32((adc) + 0x00CU)
#define ADC_OSTAT(adc)		MMIO32((adc) + 0x010U)
#define ADC_EMUX(adc)		MMIO32((adc) + 0x014U)
#define ADC_USTAT(adc)		MMIO32((adc) + 0x018U)
#define ADC_TSSEL(adc)		MMIO32((adc) + 0x01CU)
#define ADC_SSPRI(adc)		MMIO32((adc) + 0x020U)
#define ADC_SPC(adc)		MMIO32((adc) + 0x024U)
#define ADC_PSSI(adc)		MMIO32((adc) + 0x028U)
#define ADC_SAC(adc)		MMIO32((adc) + 0x030U)
#define ADC_DCISC(adc)		MMIO32((adc) + 0x034U)
#define ADC_CTL(adc)		MMIO32((adc) + 0x038U)

/* Sample Sequencer n (n = 0..3) */
#define ADC_SSMUX(adc, ss)	MMIO32((adc) + 0x040U + ((ss) * 0x20U))
#define ADC_SSCTL(adc, ss)	MMIO32((adc) + 0x044U + ((ss) * 0x20U))
#define ADC_SSFIFO(adc, ss)	MMIO32((adc) + 0x048U + ((ss) * 0x20U))
#define ADC_SSFSTAT(adc, ss)	MMIO32((adc) + 0x04CU + ((ss) * 0x20U))
#define ADC_SSOP(adc, ss)	MMIO32((adc) + 0x050U + ((ss) * 0x20U))
#define ADC_SSDC(adc, ss)	MMIO32((adc) + 0x054U + ((ss) * 0x20U))
#define ADC_SSEMUX(adc, ss)	MMIO32((adc) + 0x058U + ((ss) * 0x20U))
#define ADC_SSTSH(adc, ss)	MMIO32((adc) + 0x05CU + ((ss) * 0x20U))

#define ADC_PP(adc)		MMIO32((adc) + 0xFC0U)
#define ADC_PC(adc)		MMIO32((adc) + 0xFC4U)
#define ADC_CC(adc)		MMIO32((adc) + 0xFC8U)

/* --- ADC_SSFSTAT Values -------------------------------------------------- */

#define ADC_SSFSTAT_FULL	(1U << 12U)
#define ADC_SSFSTAT_EMPTY	(1U << 8U)

/* --- Sample Sequencer Step Control Flags --------------------------------- */

#define ADC_STEP_D		(1U << 0U) /* Differential input */
#define ADC_STEP_END		(1U << 1U) /* End of sequence */
#define ADC_STEP_IE		(1U << 2U) /* Interrupt enable */
#define ADC_STEP_TS		(1U << 3U) /* Temperature sensor */

/* --- Trigger Sources (ADC_EMUX nibble) ----------------------------------- */

#define ADC_TRIGGER_PROCESSOR	0x0U
#define ADC_TRIGGER_COMP0	0x1U
#define ADC_TRIGGER_COMP1	0x2U
#define ADC_TRIGGER_COMP2	0x3U
#define ADC_TRIGGER_EXTERNAL	0x4U
#define ADC_TRIGGER_TIMER	0x5U
#define ADC_TRIGGER_PWM0	0x6U
#define ADC_TRIGGER_PWM1	0x7U
#define ADC_TRIGGER_PWM2	0x8U
#define ADC_TRIGGER_PWM3	0x9U
#define ADC_TRIGGER_ALWAYS	0xFU

BEGIN_DECLS

void adc_sequence_enable(uint32_t adc, uint8_t ss);
void adc_sequence_disable(uint32_t adc, uint8_t ss);
void adc_sequence_configure(uint32_t adc, uint8_t ss, uint8_t trigger,
			    uint8_t priority);
void adc_sequence_step_configure(uint32_t adc, uint8_t ss, uint8_t step,
				 uint8_t channel, uint8_t flags);
void adc_processor_trigger(uint32_t adc, uint8_t ss);
uint32_t adc_sequence_data_get(uint32_t adc, uint8_t ss, uint32_t *buf,
			       uint32_t max_count);
void adc_set_hardware_oversample(uint32_t adc, uint8_t factor);

void adc_enable_interrupt(uint32_t adc, uint8_t ss);
void adc_disable_interrupt(uint32_t adc, uint8_t ss);
uint32_t adc_get_interrupt_status(uint32_t adc, uint8_t ss, bool masked);
void adc_clear_interrupt(uint32_t adc, uint8_t ss);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_MSP432_E4_ADC_H */
