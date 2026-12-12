/** @defgroup spi_defines SPI Defines
 *
 * @brief <b>TI CC23xx Serial Peripheral Interface (SPI)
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

#ifndef LIBOPENCM3_CC23XX_SPI_H
#define LIBOPENCM3_CC23XX_SPI_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- Convenience macros -------------------------------------------------- */

/** @defgroup spi_reg_base SPI register base addresses
 * @{*/
#define SPI0				SPI0_BASE
/**@}*/

/** Default CC23xx SPI reference clock frequency (48 MHz CLKSVT) */
#define SPI_CLK_HZ			48000000U

/* --- SPI registers ------------------------------------------------------- */

/** Module Description Register */
#define SPI_DESC(spi_base)		MMIO32((spi_base) + 0x000U)
/** Interrupt Mask Register */
#define SPI_IMASK(spi_base)		MMIO32((spi_base) + 0x044U)
/** Raw Interrupt Status Register */
#define SPI_RIS(spi_base)		MMIO32((spi_base) + 0x048U)
/** Masked Interrupt Status Register */
#define SPI_MIS(spi_base)		MMIO32((spi_base) + 0x04CU)
/** Interrupt Set Register */
#define SPI_ISET(spi_base)		MMIO32((spi_base) + 0x050U)
/** Interrupt Clear Register */
#define SPI_ICLR(spi_base)		MMIO32((spi_base) + 0x054U)
/** Interrupt Mask Set Register */
#define SPI_IMSET(spi_base)		MMIO32((spi_base) + 0x058U)
/** Interrupt Mask Clear Register */
#define SPI_IMCLR(spi_base)		MMIO32((spi_base) + 0x05CU)
/** Emulation Control Register */
#define SPI_EMU(spi_base)		MMIO32((spi_base) + 0x060U)

/** Control Register 0 */
#define SPI_CTL0(spi_base)		MMIO32((spi_base) + 0x100U)
/** Control Register 1 */
#define SPI_CTL1(spi_base)		MMIO32((spi_base) + 0x104U)
/** Clock Configuration Register 0 (prescaler) */
#define SPI_CLKCFG0(spi_base)		MMIO32((spi_base) + 0x108U)
/** Clock Configuration Register 1 (SCR and DSAMPLE) */
#define SPI_CLKCFG1(spi_base)		MMIO32((spi_base) + 0x10CU)
/** Interrupt FIFO Level Select Register */
#define SPI_IFLS(spi_base)		MMIO32((spi_base) + 0x110U)
/** DMA Control Register */
#define SPI_DMACR(spi_base)		MMIO32((spi_base) + 0x114U)
/** Receive CRC Register */
#define SPI_RXCRC(spi_base)		MMIO32((spi_base) + 0x118U)
/** Transmit CRC Register */
#define SPI_TXCRC(spi_base)		MMIO32((spi_base) + 0x11CU)
/** Header Write Register (32-bit) */
#define SPI_TXFHDR32(spi_base)		MMIO32((spi_base) + 0x120U)
/** Header Write Register (24-bit) */
#define SPI_TXFHDR24(spi_base)		MMIO32((spi_base) + 0x124U)
/** Header Write Register (16-bit) */
#define SPI_TXFHDR16(spi_base)		MMIO32((spi_base) + 0x128U)
/** Header Write Register (8-bit) */
#define SPI_TXFHDR8(spi_base)		MMIO32((spi_base) + 0x12CU)
/** Atomic Header Control Register */
#define SPI_TXFHDRC(spi_base)		MMIO32((spi_base) + 0x130U)
/** Receive Data Register */
#define SPI_RXDATA(spi_base)		MMIO32((spi_base) + 0x140U)
/** Transmit Data Register */
#define SPI_TXDATA(spi_base)		MMIO32((spi_base) + 0x150U)
/** Status Register */
#define SPI_STA(spi_base)		MMIO32((spi_base) + 0x160U)

/* --- Interrupt flags (IMASK / RIS / MIS / ISET / ICLR / IMSET / IMCLR) --- */

/** @defgroup spi_int SPI interrupt flags
 * @{*/
/** DMA Done TX event */
#define SPI_INT_DMATX			BIT8
/** DMA Done RX event */
#define SPI_INT_DMARX			BIT7
/** SPI Idle event */
#define SPI_INT_IDLE			BIT6
/** Transmit FIFO Empty event */
#define SPI_INT_TXEMPTY			BIT5
/** Transmit FIFO level event */
#define SPI_INT_TX			BIT4
/** Receive FIFO level event */
#define SPI_INT_RX			BIT3
/** Receive Time-Out event */
#define SPI_INT_RTOUT			BIT2
/** Parity error event */
#define SPI_INT_PER			BIT1
/** Receive FIFO overflow event */
#define SPI_INT_RXOVF			BIT0
/** All SPI interrupt flags */
#define SPI_INT_ALL			0x000001FFU
/**@}*/

/* --- SPI_EMU fields ------------------------------------------------------ */

/** Halt on debug */
#define SPI_EMU_HALT			BIT0

/* --- SPI_CTL0 fields ----------------------------------------------------- */

/** Idle state of POCI line (1 = high, 0 = low) */
#define SPI_CTL0_IDLEPOCI		BIT17
/** General purpose CRC enable */
#define SPI_CTL0_GPCRCEN		BIT16
/** CRC polynomial size (1 = 16-bit, 0 = 8-bit) */
#define SPI_CTL0_CRCPOLY_16BIT		BIT15
/** Auto-CRC enable */
#define SPI_CTL0_AUTOCRC		BIT14
/** CRC endianness (1 = LSB first, 0 = MSB first) */
#define SPI_CTL0_CRCEND_LSB		BIT13
/** Clear shift register counter on CS idle */
#define SPI_CTL0_CSCLR			BIT12
/** Reset TX and RX FIFOs */
#define SPI_CTL0_FIFORST		BIT11
/** Hardware CSN enable */
#define SPI_CTL0_HWCSN			BIT10
/** Clock phase: 1 = second edge, 0 = first edge */
#define SPI_CTL0_SPH			BIT9
#define SPI_CTL0_SPH_FIRST		0x00000000U
#define SPI_CTL0_SPH_SECOND		BIT9
/** Clock polarity: 1 = idle high, 0 = idle low */
#define SPI_CTL0_SPO			BIT8
#define SPI_CTL0_SPO_LO			0x00000000U
#define SPI_CTL0_SPO_HI			BIT8

/** Frame format */
#define SPI_CTL0_FRF_SHIFT		5U
#define SPI_CTL0_FRF_MASK		0x00000060U
#define SPI_CTL0_FRF_MOTOROLA_3WIRE	(0U << 5U)
#define SPI_CTL0_FRF_MOTOROLA_4WIRE	(1U << 5U)
#define SPI_CTL0_FRF_TI_SYNC		(2U << 5U)
#define SPI_CTL0_FRF_MICROWIRE		(3U << 5U)

/** Data size select (DSS = bits - 1, valid 4..16 bits => 3..15) */
#define SPI_CTL0_DSS_MASK		0x0000000FU

/** @defgroup spi_protocol SPI frame format / CPOL / CPHA presets
 * @{*/
/** Motorola 3-wire, CPOL=0, CPHA=0 */
#define SPI_FRF_MOTO_MODE_0		(SPI_CTL0_FRF_MOTOROLA_3WIRE | \
					 SPI_CTL0_SPO_LO | SPI_CTL0_SPH_FIRST)
/** Motorola 3-wire, CPOL=0, CPHA=1 */
#define SPI_FRF_MOTO_MODE_1		(SPI_CTL0_FRF_MOTOROLA_3WIRE | \
					 SPI_CTL0_SPO_LO | SPI_CTL0_SPH_SECOND)
/** Motorola 3-wire, CPOL=1, CPHA=0 */
#define SPI_FRF_MOTO_MODE_2		(SPI_CTL0_FRF_MOTOROLA_3WIRE | \
					 SPI_CTL0_SPO_HI | SPI_CTL0_SPH_FIRST)
/** Motorola 3-wire, CPOL=1, CPHA=1 */
#define SPI_FRF_MOTO_MODE_3		(SPI_CTL0_FRF_MOTOROLA_3WIRE | \
					 SPI_CTL0_SPO_HI | SPI_CTL0_SPH_SECOND)
/** Motorola 4-wire, CPOL=0, CPHA=0 */
#define SPI_FRF_MOTO_MODE_4		(SPI_CTL0_FRF_MOTOROLA_4WIRE | \
					 SPI_CTL0_SPO_LO | SPI_CTL0_SPH_FIRST)
/** Motorola 4-wire, CPOL=0, CPHA=1 */
#define SPI_FRF_MOTO_MODE_5		(SPI_CTL0_FRF_MOTOROLA_4WIRE | \
					 SPI_CTL0_SPO_LO | SPI_CTL0_SPH_SECOND)
/** Motorola 4-wire, CPOL=1, CPHA=0 */
#define SPI_FRF_MOTO_MODE_6		(SPI_CTL0_FRF_MOTOROLA_4WIRE | \
					 SPI_CTL0_SPO_HI | SPI_CTL0_SPH_FIRST)
/** Motorola 4-wire, CPOL=1, CPHA=1 */
#define SPI_FRF_MOTO_MODE_7		(SPI_CTL0_FRF_MOTOROLA_4WIRE | \
					 SPI_CTL0_SPO_HI | SPI_CTL0_SPH_SECOND)
/** TI synchronous serial frame format */
#define SPI_FRF_TI			SPI_CTL0_FRF_TI_SYNC
/** National Microwire frame format */
#define SPI_FRF_MICROWIRE		SPI_CTL0_FRF_MICROWIRE
/**@}*/

/* --- SPI_CTL1 fields ----------------------------------------------------- */

/** Receive timeout (in SPI clock cycles, 0..63) */
#define SPI_CTL1_RTOUT_SHIFT		24U
#define SPI_CTL1_RTOUT_MASK		0x3F000000U
/** Repeat transmit count (0..255) */
#define SPI_CTL1_REPTX_SHIFT		16U
#define SPI_CTL1_REPTX_MASK		0x00FF0000U
/** Command/Data mode value */
#define SPI_CTL1_CDMODE_SHIFT		12U
#define SPI_CTL1_CDMODE_MASK		0x0000F000U
#define SPI_CTL1_CDMODE_DATA		0x00000000U
#define SPI_CTL1_CDMODE_COMMAND		0x0000F000U
/** Command/Data mode enable */
#define SPI_CTL1_CDEN			BIT11
/** Parity bit select (1 = bit 1, 0 = bit 0) */
#define SPI_CTL1_PBS			BIT7
/** Even parity select (1 = even, 0 = odd) */
#define SPI_CTL1_PES_EVEN		BIT6
/** Parity enable */
#define SPI_CTL1_PEN			BIT5
/** Bit order (1 = MSB first, 0 = LSB first) */
#define SPI_CTL1_MSB			BIT4
/** Peripheral output disable (tri-state POCI in peripheral mode) */
#define SPI_CTL1_POD			BIT3
/** Controller/Peripheral select (1 = controller, 0 = peripheral) */
#define SPI_CTL1_MS			BIT2
/** Internal loopback mode enable */
#define SPI_CTL1_LBM			BIT1
/** SPI module enable */
#define SPI_CTL1_EN			BIT0

/** @defgroup spi_mode SPI operating modes
 * @{*/
/** SPI controller mode */
#define SPI_MODE_CONTROLLER		SPI_CTL1_MS
/** SPI peripheral mode */
#define SPI_MODE_PERIPHERAL		0x00000000U
/** SPI peripheral mode with POCI output disabled */
#define SPI_MODE_PERIPHERAL_OD		SPI_CTL1_POD
/**@}*/

/* --- SPI_CLKCFG0 fields -------------------------------------------------- */

/** Clock prescaler (divide by PRESC + 1, 0..7 => /1../8) */
#define SPI_CLKCFG0_PRESC_MASK		0x00000007U

/* --- SPI_CLKCFG1 fields -------------------------------------------------- */

/** Delayed sampling (in input clock cycles, 0..15) */
#define SPI_CLKCFG1_DSAMPLE_SHIFT	16U
#define SPI_CLKCFG1_DSAMPLE_MASK	0x000F0000U
/** Serial clock rate divider (0..1023) */
#define SPI_CLKCFG1_SCR_MASK		0x000003FFU

/* --- SPI_IFLS fields ----------------------------------------------------- */

/** @defgroup spi_ifls SPI FIFO interrupt trigger levels
 * @{*/
#define SPI_IFLS_RXSEL_SHIFT		8U
#define SPI_IFLS_RXSEL_MASK		0x00000700U
#define SPI_IFLS_RX_OFF			(0U << 8U)
#define SPI_IFLS_RX_1_4			(1U << 8U)
#define SPI_IFLS_RX_1_2			(2U << 8U)
#define SPI_IFLS_RX_3_4			(3U << 8U)
#define SPI_IFLS_RX_FULL		(5U << 8U)
#define SPI_IFLS_RX_LEVEL_1		(7U << 8U)

#define SPI_IFLS_TXSEL_SHIFT		0U
#define SPI_IFLS_TXSEL_MASK		0x00000007U
#define SPI_IFLS_TX_OFF			0U
#define SPI_IFLS_TX_3_4			1U
#define SPI_IFLS_TX_1_2			2U
#define SPI_IFLS_TX_1_4			3U
#define SPI_IFLS_TX_EMPTY		5U
#define SPI_IFLS_TX_LEVEL_1		7U
/**@}*/

/* --- SPI_DMACR fields ---------------------------------------------------- */

/** @defgroup spi_dma SPI DMA control flags
 * @{*/
/** Enable DMA for transmit */
#define SPI_DMA_TX			BIT8
/** Enable DMA for receive */
#define SPI_DMA_RX			BIT0
/**@}*/

/* --- SPI_TXCRC fields ---------------------------------------------------- */

#define SPI_TXCRC_AUTOCRCINS		BIT31
#define SPI_TXCRC_DATA_MASK		0x0000FFFFU
#define SPI_RXCRC_DATA_MASK		0x0000FFFFU

/* --- SPI_TXFHDRC fields -------------------------------------------------- */

#define SPI_TXFHDRC_CSGATE		BIT3
#define SPI_TXFHDRC_HDRCMT		BIT2
#define SPI_TXFHDRC_HDRIGN		BIT1
#define SPI_TXFHDRC_HDREN		BIT0

/* --- SPI_STA fields ------------------------------------------------------ */

/** @defgroup spi_status SPI status flags
 * @{*/
/** TX FIFO fill level (bits [13:8]) */
#define SPI_STA_TXFIFOLVL_SHIFT		8U
#define SPI_STA_TXFIFOLVL_MASK		0x00003F00U
/** Transmit done */
#define SPI_STA_TXDONE			BIT6
/** Chip select deassert error (peripheral mode) */
#define SPI_STA_CSD			BIT5
/** SPI busy (shifting or TX FIFO non-empty) */
#define SPI_STA_BUSY			BIT4
/** Receive FIFO not full */
#define SPI_STA_RNF			BIT3
/** Receive FIFO empty */
#define SPI_STA_RFE			BIT2
/** Transmit FIFO not full */
#define SPI_STA_TNF			BIT1
/** Transmit FIFO empty */
#define SPI_STA_TFE			BIT0
/**@}*/

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void spi_enable(uint32_t spi);
void spi_disable(uint32_t spi);
void spi_config_clk(uint32_t spi, uint32_t spi_clk_hz, uint32_t protocol,
		    uint32_t mode, uint32_t bit_rate_hz, uint8_t data_width);
void spi_config(uint32_t spi, uint32_t protocol, uint32_t mode,
		uint32_t bit_rate_hz, uint8_t data_width);
void spi_set_prescaler(uint32_t spi, uint8_t presc);
void spi_set_dsample(uint32_t spi, uint8_t dsample);
void spi_set_bit_order(uint32_t spi, bool msb_first);
void spi_set_fifo_levels(uint32_t spi, uint32_t rx_level, uint32_t tx_level);
void spi_reset_fifos(uint32_t spi);
void spi_enable_loopback(uint32_t spi);
void spi_disable_loopback(uint32_t spi);

bool spi_put_data_nonblocking(uint32_t spi, uint16_t data);
bool spi_get_data_nonblocking(uint32_t spi, uint16_t *data);
void spi_send_blocking(uint32_t spi, uint16_t data);
uint16_t spi_recv_blocking(uint32_t spi);
uint16_t spi_xfer(uint32_t spi, uint16_t data);

bool spi_is_busy(uint32_t spi);
uint32_t spi_get_status(uint32_t spi);

void spi_enable_interrupts(uint32_t spi, uint32_t mask);
void spi_disable_interrupts(uint32_t spi, uint32_t mask);
void spi_clear_interrupts(uint32_t spi, uint32_t mask);
uint32_t spi_get_interrupt_status(uint32_t spi, bool masked);

void spi_enable_dma(uint32_t spi, uint32_t dma_flags);
void spi_disable_dma(uint32_t spi, uint32_t dma_flags);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_SPI_H */
