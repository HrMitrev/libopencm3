/** @defgroup adc_file Analog-to-Digital Converter (ADC)
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx ADC Driver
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

#include <libopencm3/msp432/e4/adc.h>

void adc_sequence_enable(uint32_t adc, uint8_t ss)
{
	ADC_ACTSS(adc) |= (1U << (ss & 0x3U));
}

void adc_sequence_disable(uint32_t adc, uint8_t ss)
{
	ADC_ACTSS(adc) &= ~(1U << (ss & 0x3U));
}

void adc_sequence_configure(uint32_t adc, uint8_t ss, uint8_t trigger,
			    uint8_t priority)
{
	uint32_t shift = (uint32_t)(ss & 0x3U) * 4U;

	ADC_EMUX(adc) = (ADC_EMUX(adc) & ~(0x0FU << shift)) |
		(((uint32_t)trigger & 0x0FU) << shift);
	ADC_SSPRI(adc) = (ADC_SSPRI(adc) & ~(0x03U << shift)) |
		(((uint32_t)priority & 0x03U) << shift);
}

void adc_sequence_step_configure(uint32_t adc, uint8_t ss, uint8_t step,
				 uint8_t channel, uint8_t flags)
{
	uint32_t shift = (uint32_t)(step & 0x7U) * 4U;

	ADC_SSMUX(adc, ss) = (ADC_SSMUX(adc, ss) & ~(0x0FU << shift)) |
		(((uint32_t)channel & 0x0FU) << shift);
	ADC_SSEMUX(adc, ss) = (ADC_SSEMUX(adc, ss) & ~(0x0FU << shift)) |
		((((uint32_t)channel >> 4U) & 0x01U) << shift);
	ADC_SSCTL(adc, ss) = (ADC_SSCTL(adc, ss) & ~(0x0FU << shift)) |
		(((uint32_t)flags & 0x0FU) << shift);
}

void adc_processor_trigger(uint32_t adc, uint8_t ss)
{
	ADC_PSSI(adc) |= (1U << (ss & 0x3U));
}

uint32_t adc_sequence_data_get(uint32_t adc, uint8_t ss, uint32_t *buf,
			       uint32_t max_count)
{
	uint32_t count = 0U;

	while (((ADC_SSFSTAT(adc, ss) & ADC_SSFSTAT_EMPTY) == 0U) &&
	       (count < max_count)) {
		buf[count++] = ADC_SSFIFO(adc, ss) & 0x0FFFU;
	}

	return count;
}

void adc_set_hardware_oversample(uint32_t adc, uint8_t factor)
{
	uint32_t val = 0U;

	while ((factor >>= 1U) != 0U) {
		val++;
	}
	if (val > 6U) {
		val = 6U;
	}
	ADC_SAC(adc) = val;
}

void adc_enable_interrupt(uint32_t adc, uint8_t ss)
{
	ADC_IM(adc) |= (1U << (ss & 0x3U));
}

void adc_disable_interrupt(uint32_t adc, uint8_t ss)
{
	ADC_IM(adc) &= ~(1U << (ss & 0x3U));
}

uint32_t adc_get_interrupt_status(uint32_t adc, uint8_t ss, bool masked)
{
	uint32_t reg = masked ? ADC_ISC(adc) : ADC_RIS(adc);

	return reg & (1U << (ss & 0x3U));
}

void adc_clear_interrupt(uint32_t adc, uint8_t ss)
{
	ADC_ISC(adc) = (1U << (ss & 0x3U));
}
