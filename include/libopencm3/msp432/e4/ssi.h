/** @defgroup ssi_defines Quad Synchronous Serial Interface (QSSI) Defines
 *
 * @ingroup MSP432E4xx_defines
 *
 * @brief Defined Constants and Types for the MSP432E4xx QSSI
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

#ifndef LIBOPENCM3_MSP432_E4_SSI_H
#define LIBOPENCM3_MSP432_E4_SSI_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/msp432/e4/memorymap.h>
#include <stdbool.h>
#include <stdint.h>

/* --- Convenience Base Macros --------------------------------------------- */

#define SSI0			SSI0_BASE
#define SSI1			SSI1_BASE
#define SSI2			SSI2_BASE
#define SSI3			SSI3_BASE

/* --- SSI Registers ------------------------------------------------------- */

#define SSI_CR0(ssi)		MMIO32((ssi) + 0x000U)
#define SSI_CR1(ssi)		MMIO32((ssi) + 0x004U)
#define SSI_DR(ssi)		MMIO32((ssi) + 0x008U)
#define SSI_SR(ssi)		MMIO32((ssi) + 0x00CU)
#define SSI_CPSR(ssi)		MMIO32((ssi) + 0x010U)
#define SSI_IM(ssi)		MMIO32((ssi) + 0x014U)
#define SSI_RIS(ssi)		MMIO32((ssi) + 0x018U)
#define SSI_MIS(ssi)		MMIO32((ssi) + 0x01CU)
#define SSI_ICR(ssi)		MMIO32((ssi) + 0x020U)
#define SSI_DMACTL(ssi)		MMIO32((ssi) + 0x024U)
#define SSI_PP(ssi)		MMIO32((ssi) + 0xFC0U)
#define SSI_CC(ssi)		MMIO32((ssi) + 0xFC8U)

/* --- SSI_CR0 Values ------------------------------------------------------ */

#define SSI_CR0_SCR_SHIFT	8U
#define SSI_CR0_SCR_MASK	(0xFFU << SSI_CR0_SCR_SHIFT)
#define SSI_CR0_SPH		(1U << 7U)
#define SSI_CR0_SPO		(1U << 6U)
#define SSI_CR0_FRF_MASK	(0x3U << 4U)
#define SSI_CR0_FRF_MOTO	(0x0U << 4U)
#define SSI_CR0_FRF_TI		(0x1U << 4U)
#define SSI_CR0_DSS_MASK	0x0000000FU

/* --- SSI_CR1 Values ------------------------------------------------------ */

#define SSI_CR1_EOM		(1U << 11U)
#define SSI_CR1_FSSHLDFRM	(1U << 10U)
#define SSI_CR1_HSCLKEN		(1U << 9U)
#define SSI_CR1_DIR		(1U << 8U)
#define SSI_CR1_MODE_MASK	(0x3U << 6U)
#define SSI_CR1_MODE_LEGACY	(0x0U << 6U)
#define SSI_CR1_MODE_BI		(0x1U << 6U)
#define SSI_CR1_MODE_QUAD	(0x2U << 6U)
#define SSI_CR1_MODE_ADVANCED	(0x3U << 6U)
#define SSI_CR1_MS		(1U << 2U)
#define SSI_CR1_SSE		(1U << 1U)
#define SSI_CR1_LBM		(1U << 0U)

/* --- SSI_SR Values ------------------------------------------------------- */

#define SSI_SR_BSY		(1U << 4U)
#define SSI_SR_RFF		(1U << 3U)
#define SSI_SR_RNE		(1U << 2U)
#define SSI_SR_TNF		(1U << 1U)
#define SSI_SR_TFE		(1U << 0U)

/* --- SSI Interrupt Bits (SSI_IM / SSI_RIS / SSI_MIS / SSI_ICR) ----------- */

#define SSI_INT_EOT		(1U << 6U)
#define SSI_INT_DMATX		(1U << 5U)
#define SSI_INT_DMARX		(1U << 4U)
#define SSI_INT_TXFF		(1U << 3U)
#define SSI_INT_RXFF		(1U << 2U)
#define SSI_INT_RXTO		(1U << 1U)
#define SSI_INT_RXOR		(1U << 0U)

/* --- SSI_DMACTL Values --------------------------------------------------- */

#define SSI_DMACTL_TXDMAE	(1U << 1U)
#define SSI_DMACTL_RXDMAE	(1U << 0U)

/* --- SSI_CC Values ------------------------------------------------------- */

#define SSI_CC_CS_MASK		0x0000000FU
#define SSI_CC_CS_SYSCLK	0x00000000U
#define SSI_CC_CS_ALTCLK	0x00000005U

/* --- Enums --------------------------------------------------------------- */

enum ssi_protocol {
	SSI_PROTO_MOTO_MODE_0 = 0x00U,
	SSI_PROTO_MOTO_MODE_1 = SSI_CR0_SPH,
	SSI_PROTO_MOTO_MODE_2 = SSI_CR0_SPO,
	SSI_PROTO_MOTO_MODE_3 = SSI_CR0_SPO | SSI_CR0_SPH,
	SSI_PROTO_TI          = SSI_CR0_FRF_TI,
};

enum ssi_mode {
	SSI_MODE_MASTER = 0U,
	SSI_MODE_SLAVE  = SSI_CR1_MS,
};

BEGIN_DECLS

void ssi_enable(uint32_t ssi);
void ssi_disable(uint32_t ssi);
void ssi_set_clock_source(uint32_t ssi, uint32_t clock_src);
void ssi_config(uint32_t ssi, uint32_t ssi_clk_hz, enum ssi_protocol proto,
		enum ssi_mode mode, uint32_t bitrate_hz, uint8_t data_bits);

void ssi_data_put(uint32_t ssi, uint32_t data);
bool ssi_data_put_nonblocking(uint32_t ssi, uint32_t data);
uint32_t ssi_data_get(uint32_t ssi);
bool ssi_data_get_nonblocking(uint32_t ssi, uint32_t *data);
bool ssi_is_busy(uint32_t ssi);

void ssi_enable_dma(uint32_t ssi, uint32_t dma_flags);
void ssi_disable_dma(uint32_t ssi, uint32_t dma_flags);

void ssi_enable_interrupts(uint32_t ssi, uint32_t ints);
void ssi_disable_interrupts(uint32_t ssi, uint32_t ints);
uint32_t ssi_get_interrupt_status(uint32_t ssi, bool masked);
void ssi_clear_interrupt_flags(uint32_t ssi, uint32_t ints);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_MSP432_E4_SSI_H */
