/** @defgroup udma_defines Micro Direct Memory Access (uDMA) Defines
 *
 * @ingroup MSP432E4xx_defines
 *
 * @brief Defined Constants and Types for the MSP432E4xx uDMA Controller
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

#ifndef LIBOPENCM3_MSP432_E4_UDMA_H
#define LIBOPENCM3_MSP432_E4_UDMA_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/msp432/e4/memorymap.h>
#include <stdbool.h>
#include <stdint.h>

/* --- uDMA Registers ------------------------------------------------------ */

#define UDMA_STAT		MMIO32(DMA_BASE + 0x000U)
#define UDMA_CFG		MMIO32(DMA_BASE + 0x004U)
#define UDMA_CTLBASE		MMIO32(DMA_BASE + 0x008U)
#define UDMA_ALTBASE		MMIO32(DMA_BASE + 0x00CU)
#define UDMA_WAITSTAT		MMIO32(DMA_BASE + 0x010U)
#define UDMA_SWREQ		MMIO32(DMA_BASE + 0x014U)
#define UDMA_USEBURSTSET	MMIO32(DMA_BASE + 0x018U)
#define UDMA_USEBURSTCLR	MMIO32(DMA_BASE + 0x01CU)
#define UDMA_REQMASKSET		MMIO32(DMA_BASE + 0x020U)
#define UDMA_REQMASKCLR		MMIO32(DMA_BASE + 0x024U)
#define UDMA_ENASET		MMIO32(DMA_BASE + 0x028U)
#define UDMA_ENACLR		MMIO32(DMA_BASE + 0x02CU)
#define UDMA_ALTSET		MMIO32(DMA_BASE + 0x030U)
#define UDMA_ALTCLR		MMIO32(DMA_BASE + 0x034U)
#define UDMA_PRIOSET		MMIO32(DMA_BASE + 0x038U)
#define UDMA_PRIOCLR		MMIO32(DMA_BASE + 0x03CU)
#define UDMA_ERRCLR		MMIO32(DMA_BASE + 0x04CU)
#define UDMA_CHASGN		MMIO32(DMA_BASE + 0x500U)
#define UDMA_CHIS		MMIO32(DMA_BASE + 0x504U)
#define UDMA_CHMAP(n)		MMIO32(DMA_BASE + 0x510U + ((n) * 4U))
#define UDMA_CHMAP0		UDMA_CHMAP(0)
#define UDMA_CHMAP1		UDMA_CHMAP(1)
#define UDMA_CHMAP2		UDMA_CHMAP(2)
#define UDMA_CHMAP3		UDMA_CHMAP(3)

/* --- UDMA_CFG Values ----------------------------------------------------- */

#define UDMA_CFG_MASTEN		(1U << 0U)

/* --- Channel Control Structure ------------------------------------------- */

struct udma_control_entry {
	volatile void *src_end_addr;
	volatile void *dst_end_addr;
	volatile uint32_t control;
	volatile uint32_t spare;
};

/* --- Primary / Alternate Structure Select Flags -------------------------- */

#define UDMA_PRI_SELECT		0x00000000U
#define UDMA_ALT_SELECT		0x00000020U

/* --- Channel Attribute Flags --------------------------------------------- */

#define UDMA_ATTR_USEBURST	(1U << 0U)
#define UDMA_ATTR_ALTSELECT	(1U << 1U)
#define UDMA_ATTR_HIGH_PRIORITY	(1U << 2U)
#define UDMA_ATTR_REQMASK	(1U << 3U)
#define UDMA_ATTR_ALL		0x0000000FU

/* --- Channel Transfer Modes ---------------------------------------------- */

#define UDMA_MODE_STOP			0x00000000U
#define UDMA_MODE_BASIC			0x00000001U
#define UDMA_MODE_AUTO			0x00000002U
#define UDMA_MODE_PINGPONG		0x00000003U
#define UDMA_MODE_MEM_SCATTER_GATHER	0x00000004U
#define UDMA_MODE_PER_SCATTER_GATHER	0x00000006U
#define UDMA_MODE_ALT_SELECT		0x00000001U
#define UDMA_CHCTL_XFERMODE_MASK	0x00000007U
#define UDMA_CHCTL_XFERSIZE_SHIFT	4U
#define UDMA_CHCTL_XFERSIZE_MASK	(0x3FFU << UDMA_CHCTL_XFERSIZE_SHIFT)

/* --- Channel Control Word Fields ----------------------------------------- */

#define UDMA_DST_INC_8		(0x0U << 30U)
#define UDMA_DST_INC_16		(0x1U << 30U)
#define UDMA_DST_INC_32		(0x2U << 30U)
#define UDMA_DST_INC_NONE	(0x3U << 30U)
#define UDMA_DST_INC_MASK	(0x3U << 30U)

#define UDMA_SRC_INC_8		(0x0U << 26U)
#define UDMA_SRC_INC_16		(0x1U << 26U)
#define UDMA_SRC_INC_32		(0x2U << 26U)
#define UDMA_SRC_INC_NONE	(0x3U << 26U)
#define UDMA_SRC_INC_MASK	(0x3U << 26U)

#define UDMA_SIZE_8		0x00000000U
#define UDMA_SIZE_16		0x11000000U
#define UDMA_SIZE_32		0x22000000U

#define UDMA_ARB_1		(0x0U << 14U)
#define UDMA_ARB_2		(0x1U << 14U)
#define UDMA_ARB_4		(0x2U << 14U)
#define UDMA_ARB_8		(0x3U << 14U)
#define UDMA_ARB_16		(0x4U << 14U)
#define UDMA_ARB_32		(0x5U << 14U)
#define UDMA_ARB_64		(0x6U << 14U)
#define UDMA_ARB_128		(0x7U << 14U)
#define UDMA_ARB_256		(0x8U << 14U)
#define UDMA_ARB_512		(0x9U << 14U)
#define UDMA_ARB_1024		(0xAU << 14U)

#define UDMA_NEXT_USEBURST	(1U << 3U)

/* --- Channel Assignment Helper (encoding in [19:16], channel in [4:0]) --- */

#define UDMA_CH_MAP(ch, enc)	(((uint32_t)(enc) << 16U) | ((uint32_t)(ch) & 0x1FU))

/* Common MSP432E4 Channel Assignments */
#define UDMA_CH5_GPIOB		UDMA_CH_MAP(5U, 3U)
#define UDMA_CH8_UART0RX	UDMA_CH_MAP(8U, 0U)
#define UDMA_CH9_UART0TX	UDMA_CH_MAP(9U, 0U)
#define UDMA_CH10_SSI0RX	UDMA_CH_MAP(10U, 0U)
#define UDMA_CH11_SSI0TX	UDMA_CH_MAP(11U, 0U)
#define UDMA_CH12_SSI2RX	UDMA_CH_MAP(12U, 2U)
#define UDMA_CH13_SSI2TX	UDMA_CH_MAP(13U, 2U)
#define UDMA_CH14_SSI3RX	UDMA_CH_MAP(14U, 2U)
#define UDMA_CH15_SSI3TX	UDMA_CH_MAP(15U, 2U)
#define UDMA_CH20_UART7RX	UDMA_CH_MAP(20U, 2U)
#define UDMA_CH21_UART7TX	UDMA_CH_MAP(21U, 2U)
#define UDMA_CH24_SSI1RX	UDMA_CH_MAP(24U, 0U)
#define UDMA_CH25_SSI1TX	UDMA_CH_MAP(25U, 0U)
#define UDMA_CH30_SW		UDMA_CH_MAP(30U, 0U)

BEGIN_DECLS

void udma_enable(void);
void udma_disable(void);
void udma_set_control_base(void *control_table);
void *udma_get_control_base(void);
void udma_channel_assign(uint32_t mapping);

void udma_channel_enable(uint32_t channel);
void udma_channel_disable(uint32_t channel);
bool udma_channel_is_enabled(uint32_t channel);
void udma_channel_request(uint32_t channel);

void udma_channel_attr_enable(uint32_t channel, uint32_t attr);
void udma_channel_attr_disable(uint32_t channel, uint32_t attr);
uint32_t udma_channel_attr_get(uint32_t channel);

void udma_channel_control_set(uint32_t channel_struct_idx, uint32_t control);
void udma_channel_transfer_set(uint32_t channel_struct_idx, uint32_t mode,
			       void *src_addr, void *dst_addr,
			       uint32_t transfer_size);
uint32_t udma_channel_mode_get(uint32_t channel_struct_idx);
uint32_t udma_channel_size_get(uint32_t channel_struct_idx);

uint32_t udma_get_error_status(void);
void udma_clear_error_status(void);
uint32_t udma_get_int_status(void);
void udma_clear_int_status(uint32_t channel_mask);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_MSP432_E4_UDMA_H */
