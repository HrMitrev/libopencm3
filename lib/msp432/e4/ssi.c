/** @defgroup ssi_file Quad Synchronous Serial Interface (QSSI)
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx QSSI Driver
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

#include <libopencm3/msp432/e4/ssi.h>

void ssi_enable(uint32_t ssi)
{
	SSI_CR1(ssi) |= SSI_CR1_SSE;
}

void ssi_disable(uint32_t ssi)
{
	SSI_CR1(ssi) &= ~SSI_CR1_SSE;
}

void ssi_set_clock_source(uint32_t ssi, uint32_t clock_src)
{
	SSI_CC(ssi) = clock_src & SSI_CC_CS_MASK;
}

void ssi_config(uint32_t ssi, uint32_t ssi_clk_hz, enum ssi_protocol proto,
		enum ssi_mode mode, uint32_t bitrate_hz, uint8_t data_bits)
{
	uint32_t max_div;
	uint32_t prediv = 0U;
	uint32_t scr;

	if ((bitrate_hz == 0U) || (data_bits < 4U) || (data_bits > 16U)) {
		return;
	}

	SSI_CR1(ssi) = (uint32_t)mode;

	max_div = ssi_clk_hz / bitrate_hz;
	if (max_div < 2U) {
		max_div = 2U;
	}

	do {
		prediv += 2U;
		scr = (max_div / prediv) - 1U;
	} while ((scr > 255U) && (prediv < 254U));

	if (scr > 255U) {
		scr = 255U;
	}

	SSI_CPSR(ssi) = prediv;
	SSI_CR0(ssi) = (scr << SSI_CR0_SCR_SHIFT) | (uint32_t)proto |
		((uint32_t)(data_bits - 1U) & SSI_CR0_DSS_MASK);
}

void ssi_data_put(uint32_t ssi, uint32_t data)
{
	while ((SSI_SR(ssi) & SSI_SR_TNF) == 0U) {
	}
	SSI_DR(ssi) = data;
}

bool ssi_data_put_nonblocking(uint32_t ssi, uint32_t data)
{
	if ((SSI_SR(ssi) & SSI_SR_TNF) == 0U) {
		return false;
	}
	SSI_DR(ssi) = data;
	return true;
}

uint32_t ssi_data_get(uint32_t ssi)
{
	while ((SSI_SR(ssi) & SSI_SR_RNE) == 0U) {
	}
	return SSI_DR(ssi);
}

bool ssi_data_get_nonblocking(uint32_t ssi, uint32_t *data)
{
	if ((SSI_SR(ssi) & SSI_SR_RNE) == 0U) {
		return false;
	}
	*data = SSI_DR(ssi);
	return true;
}

bool ssi_is_busy(uint32_t ssi)
{
	return (SSI_SR(ssi) & SSI_SR_BSY) != 0U;
}

void ssi_enable_dma(uint32_t ssi, uint32_t dma_flags)
{
	SSI_DMACTL(ssi) |= dma_flags;
}

void ssi_disable_dma(uint32_t ssi, uint32_t dma_flags)
{
	SSI_DMACTL(ssi) &= ~dma_flags;
}

void ssi_enable_interrupts(uint32_t ssi, uint32_t ints)
{
	SSI_IM(ssi) |= ints;
}

void ssi_disable_interrupts(uint32_t ssi, uint32_t ints)
{
	SSI_IM(ssi) &= ~ints;
}

uint32_t ssi_get_interrupt_status(uint32_t ssi, bool masked)
{
	return masked ? SSI_MIS(ssi) : SSI_RIS(ssi);
}

void ssi_clear_interrupt_flags(uint32_t ssi, uint32_t ints)
{
	SSI_ICR(ssi) = ints;
}
