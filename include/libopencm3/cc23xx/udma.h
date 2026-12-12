/** @defgroup udma_defines uDMA Defines
 *
 * @brief <b>TI CC23xx ARM PL230 Micro-DMA (uDMA) Controller
 * Registers and API</b>
 *
 * @ingroup CC23xx_defines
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

#ifndef LIBOPENCM3_CC23XX_UDMA_H
#define LIBOPENCM3_CC23XX_UDMA_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- uDMA registers ------------------------------------------------------ */

/** DMA Status Register */
#define DMA_STATUS			MMIO32(DMA_BASE + 0x000U)
/** DMA Configuration Register */
#define DMA_CFG				MMIO32(DMA_BASE + 0x004U)
/** Channel Control Data Base Pointer Register (256-byte aligned) */
#define DMA_CTRL			MMIO32(DMA_BASE + 0x008U)
/** Channel Alternate Control Data Base Pointer Register */
#define DMA_ALTCTRL			MMIO32(DMA_BASE + 0x00CU)
/** Channel Wait-on-Request Status Register */
#define DMA_WAITONREQ			MMIO32(DMA_BASE + 0x010U)
/** Channel Software Request Register */
#define DMA_SOFTREQ			MMIO32(DMA_BASE + 0x014U)
/** Channel Useburst Set Register */
#define DMA_SETBURST			MMIO32(DMA_BASE + 0x018U)
/** Channel Useburst Clear Register */
#define DMA_CLEARBURST			MMIO32(DMA_BASE + 0x01CU)
/** Channel Request Mask Set Register */
#define DMA_SETREQMASK			MMIO32(DMA_BASE + 0x020U)
/** Channel Request Mask Clear Register */
#define DMA_CLEARREQMASK		MMIO32(DMA_BASE + 0x024U)
/** Channel Enable Set Register */
#define DMA_SETCHANNELEN		MMIO32(DMA_BASE + 0x028U)
/** Channel Enable Clear Register */
#define DMA_CLEARCHANNELEN		MMIO32(DMA_BASE + 0x02CU)
/** Channel Primary-Alternate Set Register */
#define DMA_SETCHNLPRIALT		MMIO32(DMA_BASE + 0x030U)
/** Channel Primary-Alternate Clear Register */
#define DMA_CLEARCHNLPRIALT		MMIO32(DMA_BASE + 0x034U)
/** Channel Priority Set Register */
#define DMA_SETCHNLPRIORITY		MMIO32(DMA_BASE + 0x038U)
/** Channel Priority Clear Register */
#define DMA_CLEARCHNLPRIORITY		MMIO32(DMA_BASE + 0x03CU)
/** Bus Error Clear / Status Register */
#define DMA_ERROR			MMIO32(DMA_BASE + 0x04CU)
/** Channel Request Done Status / Clear Register */
#define DMA_REQDONE			MMIO32(DMA_BASE + 0x504U)
/** Channel Done Mask Register (blocks propagation to peripherals) */
#define DMA_DONEMASK			MMIO32(DMA_BASE + 0x520U)

/* --- DMA_STATUS fields --------------------------------------------------- */

#define DMA_STATUS_TEST_SHIFT		28U
#define DMA_STATUS_TEST_MASK		(0xFU << DMA_STATUS_TEST_SHIFT)
/** Total channels minus 1 */
#define DMA_STATUS_TOTALCHANNELS_SHIFT	16U
#define DMA_STATUS_TOTALCHANNELS_MASK	(0x1FU << \
					 DMA_STATUS_TOTALCHANNELS_SHIFT)
/** Controller state machine state */
#define DMA_STATUS_STATE_SHIFT		4U
#define DMA_STATUS_STATE_MASK		(0xFU << DMA_STATUS_STATE_SHIFT)
/** Master enable status */
#define DMA_STATUS_MASTERENABLE		BIT0

/* --- DMA_CFG fields ------------------------------------------------------ */

/** AHB-Lite HPROT[3:1] protection control */
#define DMA_CFG_PRTOCTRL_SHIFT		5U
#define DMA_CFG_PRTOCTRL_MASK		(0x7U << DMA_CFG_PRTOCTRL_SHIFT)
/** Master enable */
#define DMA_CFG_MASTERENABLE		BIT0

/* --- DMA_CTRL fields ----------------------------------------------------- */

/** Control table base address mask (must be 256-byte aligned for 8 ch) */
#define DMA_CTRL_BASEPTR_MASK		0xFFFFFF00U

/* --- DMA_ERROR fields ---------------------------------------------------- */

/** Bus error pending / write 1 to clear */
#define DMA_ERROR_STATUS		BIT0

/* --- Channel definitions ------------------------------------------------- */

/** Number of hardware uDMA channels on CC23xx */
#define UDMA_NUM_CHANNELS		8U
/** Required alignment in bytes of the 8-channel primary+alt control table */
#define UDMA_CTRL_TABLE_ALIGN		256U

/** @defgroup udma_channels uDMA channel bitmasks
 * @{*/
/** Channel 0 (SPI0_TX or UART0_RX via EVTSVT) */
#define UDMA_CH0			BIT0
/** Channel 1 (SPI0_RX or UART0_TX via EVTSVT) */
#define UDMA_CH1			BIT1
/** Channel 2 (UART0_TX via EVTSVT) */
#define UDMA_CH2			BIT2
/** Channel 3 (ADC0 or UART0_RX via EVTSVT) */
#define UDMA_CH3			BIT3
/** Channel 4 (AES_A via EVTSVT) */
#define UDMA_CH4			BIT4
/** Channel 5 (AES_B or ADC0 via EVTSVT) */
#define UDMA_CH5			BIT5
/** Channel 6 (Software / Event Channel 0 via EVTSVT) */
#define UDMA_CH6			BIT6
/** Channel 7 (Software / Event Channel 1 via EVTSVT) */
#define UDMA_CH7			BIT7
/** All 8 uDMA channels */
#define UDMA_CH_ALL			0x000000FFU
/**@}*/

/** Index offsets into the control table for primary vs alternate structures */
#define UDMA_PRI_SELECT			0U
#define UDMA_ALT_SELECT			UDMA_NUM_CHANNELS

/* --- Channel attribute flags --------------------------------------------- */

/** @defgroup udma_attr uDMA channel attribute flags
 * @{*/
#define UDMA_ATTR_USEBURST		BIT0
#define UDMA_ATTR_ALTSELECT		BIT1
#define UDMA_ATTR_HIGH_PRIORITY		BIT2
#define UDMA_ATTR_REQMASK		BIT3
#define UDMA_ATTR_ALL			0x0000000FU
/**@}*/

/* --- Channel control word fields ----------------------------------------- */

/** @defgroup udma_ctrl_word uDMA channel control word definitions
 * @{*/
#define UDMA_DST_INC_SHIFT		30U
#define UDMA_DST_INC_MASK		(0x3U << UDMA_DST_INC_SHIFT)
#define UDMA_DST_INC_8			(0x0U << UDMA_DST_INC_SHIFT)
#define UDMA_DST_INC_16			(0x1U << UDMA_DST_INC_SHIFT)
#define UDMA_DST_INC_32			(0x2U << UDMA_DST_INC_SHIFT)
#define UDMA_DST_INC_NONE		(0x3U << UDMA_DST_INC_SHIFT)

#define UDMA_SRC_INC_SHIFT		26U
#define UDMA_SRC_INC_MASK		(0x3U << UDMA_SRC_INC_SHIFT)
#define UDMA_SRC_INC_8			(0x0U << UDMA_SRC_INC_SHIFT)
#define UDMA_SRC_INC_16			(0x1U << UDMA_SRC_INC_SHIFT)
#define UDMA_SRC_INC_32			(0x2U << UDMA_SRC_INC_SHIFT)
#define UDMA_SRC_INC_NONE		(0x3U << UDMA_SRC_INC_SHIFT)

/** Data item size (sets both src_size[25:24] and dst_size[29:28]) */
#define UDMA_SIZE_SHIFT			24U
#define UDMA_SIZE_MASK			0x33000000U
#define UDMA_SIZE_8			0x00000000U
#define UDMA_SIZE_16			0x11000000U
#define UDMA_SIZE_32			0x22000000U

/** Arbitration size (number of transfers before re-arbitration) */
#define UDMA_ARB_SHIFT			14U
#define UDMA_ARB_MASK			(0xFU << UDMA_ARB_SHIFT)
#define UDMA_ARB_1			(0x0U << UDMA_ARB_SHIFT)
#define UDMA_ARB_2			(0x1U << UDMA_ARB_SHIFT)
#define UDMA_ARB_4			(0x2U << UDMA_ARB_SHIFT)
#define UDMA_ARB_8			(0x3U << UDMA_ARB_SHIFT)
#define UDMA_ARB_16			(0x4U << UDMA_ARB_SHIFT)
#define UDMA_ARB_32			(0x5U << UDMA_ARB_SHIFT)
#define UDMA_ARB_64			(0x6U << UDMA_ARB_SHIFT)
#define UDMA_ARB_128			(0x7U << UDMA_ARB_SHIFT)
#define UDMA_ARB_256			(0x8U << UDMA_ARB_SHIFT)
#define UDMA_ARB_512			(0x9U << UDMA_ARB_SHIFT)
#define UDMA_ARB_1024			(0xAU << UDMA_ARB_SHIFT)

/** Transfer item count minus 1 (1..1024 items) */
#define UDMA_XFER_SIZE_MAX		1024U
#define UDMA_XFER_SIZE_SHIFT		4U
#define UDMA_XFER_SIZE_MASK		(0x3FFU << UDMA_XFER_SIZE_SHIFT)

/** Set useburst on next scatter-gather cycle */
#define UDMA_NEXT_USEBURST		BIT3

/** Transfer cycle mode */
#define UDMA_MODE_MASK			0x00000007U
#define UDMA_MODE_STOP			0x00000000U
#define UDMA_MODE_BASIC			0x00000001U
#define UDMA_MODE_AUTO			0x00000002U
#define UDMA_MODE_PINGPONG		0x00000003U
#define UDMA_MODE_MEM_SCATTER_GATHER	0x00000004U
#define UDMA_MODE_PER_SCATTER_GATHER	0x00000006U
/** ORed into scatter-gather modes for alternate control structures */
#define UDMA_MODE_ALT_SELECT		0x00000001U
/**@}*/

/* --- Channel control table entry ----------------------------------------- */

/** PL230 channel control table entry (16 bytes per channel structure).
 *
 * Allocate an array of 16 entries (8 primary + 8 alternate) aligned to
 * @ref UDMA_CTRL_TABLE_ALIGN (256 bytes) in SRAM.
 */
struct udma_control_entry {
	/** Ending source address of the transfer */
	uint32_t src_end_addr;
	/** Ending destination address of the transfer */
	uint32_t dst_end_addr;
	/** Channel control word (@ref udma_ctrl_word) */
	uint32_t control;
	/** Unused spare word */
	uint32_t spare;
};

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void udma_enable(void);
void udma_disable(void);
uint32_t udma_get_status(void);
uint32_t udma_get_error_status(void);
void udma_clear_error_status(void);

void udma_set_control_base(struct udma_control_entry *table);
struct udma_control_entry *udma_get_control_base(void);
struct udma_control_entry *udma_get_alt_control_base(void);

void udma_enable_channel(uint32_t channel_mask);
void udma_disable_channel(uint32_t channel_mask);
bool udma_is_channel_enabled(uint32_t channel_mask);
void udma_request_channel(uint32_t channel_mask);
uint32_t udma_get_wait_on_req(void);

void udma_enable_channel_attr(uint32_t channel_mask, uint32_t attr);
void udma_disable_channel_attr(uint32_t channel_mask, uint32_t attr);
uint32_t udma_get_channel_attr(uint32_t channel_mask);

void udma_set_channel_priority(uint32_t channel_mask);
void udma_clear_channel_priority(uint32_t channel_mask);
bool udma_get_channel_priority(uint32_t channel_mask);

void udma_set_channel_control(struct udma_control_entry *entry,
			      uint32_t control);
void udma_set_channel_transfer(struct udma_control_entry *entry,
			       uint32_t mode, const void *src_addr,
			       void *dst_addr, uint32_t transfer_size);
uint32_t udma_get_channel_size(const struct udma_control_entry *entry);
uint32_t udma_get_channel_mode(const struct udma_control_entry *entry);

uint32_t udma_get_int_status(void);
void udma_clear_int_status(uint32_t channel_mask);
void udma_enable_done_mask(uint32_t channel_mask);
void udma_disable_done_mask(uint32_t channel_mask);
uint32_t udma_get_done_mask(void);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_UDMA_H */
