/** @defgroup spi_file SPI peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Serial Peripheral Interface (SPI)</b>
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

#include <libopencm3/cc23xx/spi.h>

/* Delayed sampling thresholds matching CC23xx timing characterization */
#define SPI_DSAMPLE_MED_HZ		4000000U
#define SPI_DSAMPLE_HIGH_HZ		8000000U

/** @brief Enable the SPI peripheral (CTL1.EN).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 */
void spi_enable(uint32_t spi)
{
	SPI_CTL1(spi) |= SPI_CTL1_EN;
}

/** @brief Disable the SPI peripheral (CTL1.EN).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 */
void spi_disable(uint32_t spi)
{
	SPI_CTL1(spi) &= ~SPI_CTL1_EN;
}

/** @brief Configure SPI protocol, mode, bit rate, and frame width.
 *
 * Configures CTL0 (frame format, polarity, phase, data width), CTL1
 * (controller/peripheral mode, MSB-first, leaves SPI disabled), and CLKCFG1
 * (SCR divider and DSAMPLE). Assumes CLKCFG0.PRESC = 0 (/1).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] spi_clk_hz Input clock frequency in Hz.
 * @param[in] protocol Frame format preset (@ref spi_protocol).
 * @param[in] mode Operating mode (@ref spi_mode).
 * @param[in] bit_rate_hz Desired SPI bit rate in Hz (non-zero).
 * @param[in] data_width Frame width in bits (4..16; clamped to [4, 16]).
 */
void spi_config_clk(uint32_t spi, uint32_t spi_clk_hz, uint32_t protocol,
		    uint32_t mode, uint32_t bit_rate_hz, uint8_t data_width)
{
	uint32_t ctl0_mask = SPI_CTL0_DSS_MASK | SPI_CTL0_FRF_MASK |
			     SPI_CTL0_SPO | SPI_CTL0_SPH;
	uint32_t clk1_mask = SPI_CLKCFG1_DSAMPLE_MASK | SPI_CLKCFG1_SCR_MASK;
	uint32_t dsample = 0U;
	uint32_t scr = 0U;
	uint32_t denom;
	uint32_t ratio;
	uint32_t reg32;

	if (data_width < 4U) {
		data_width = 4U;
	} else if (data_width > 16U) {
		data_width = 16U;
	}

	reg32 = SPI_CTL0(spi) & ~ctl0_mask;
	reg32 |= (protocol & (SPI_CTL0_FRF_MASK | SPI_CTL0_SPO |
			      SPI_CTL0_SPH));
	reg32 |= ((uint32_t)(data_width - 1U) & SPI_CTL0_DSS_MASK);
	SPI_CTL0(spi) = reg32;

	SPI_CTL1(spi) = (mode & (SPI_CTL1_MS | SPI_CTL1_POD)) | SPI_CTL1_MSB;

	if (bit_rate_hz >= SPI_DSAMPLE_HIGH_HZ) {
		dsample = 2U << SPI_CLKCFG1_DSAMPLE_SHIFT;
	} else if (bit_rate_hz >= SPI_DSAMPLE_MED_HZ) {
		dsample = 1U << SPI_CLKCFG1_DSAMPLE_SHIFT;
	}

	if (bit_rate_hz > 0U) {
		denom = 2U * bit_rate_hz;
		ratio = (spi_clk_hz + denom - 1U) / denom;
		if (ratio > 0U) {
			ratio -= 1U;
		}
		if (ratio > SPI_CLKCFG1_SCR_MASK) {
			scr = SPI_CLKCFG1_SCR_MASK;
		} else {
			scr = ratio;
		}
	}

	reg32 = SPI_CLKCFG1(spi) & ~clk1_mask;
	SPI_CLKCFG1(spi) = reg32 | dsample | scr;
}

/** @brief Configure SPI using the default 48 MHz CC23xx clock (@ref SPI_CLK_HZ).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] protocol Frame format preset (@ref spi_protocol).
 * @param[in] mode Operating mode (@ref spi_mode).
 * @param[in] bit_rate_hz Desired SPI bit rate in Hz.
 * @param[in] data_width Frame width in bits (4..16).
 */
void spi_config(uint32_t spi, uint32_t protocol, uint32_t mode,
		uint32_t bit_rate_hz, uint8_t data_width)
{
	spi_config_clk(spi, SPI_CLK_HZ, protocol, mode, bit_rate_hz,
		       data_width);
}

/** @brief Set the SPI clock prescaler (CLKCFG0.PRESC, divide by presc + 1).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] presc Prescaler value (0..7 => /1../8).
 */
void spi_set_prescaler(uint32_t spi, uint8_t presc)
{
	SPI_CLKCFG0(spi) = (uint32_t)presc & SPI_CLKCFG0_PRESC_MASK;
}

/** @brief Set the delayed input sampling count (CLKCFG1.DSAMPLE).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] dsample Delay in SPI input clock cycles (0..15).
 */
void spi_set_dsample(uint32_t spi, uint8_t dsample)
{
	uint32_t reg32 = SPI_CLKCFG1(spi) & ~SPI_CLKCFG1_DSAMPLE_MASK;

	reg32 |= ((uint32_t)dsample << SPI_CLKCFG1_DSAMPLE_SHIFT) &
		 SPI_CLKCFG1_DSAMPLE_MASK;
	SPI_CLKCFG1(spi) = reg32;
}

/** @brief Configure shift register bit order (CTL1.MSB).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] msb_first True for MSB first, false for LSB first.
 */
void spi_set_bit_order(uint32_t spi, bool msb_first)
{
	if (msb_first) {
		SPI_CTL1(spi) |= SPI_CTL1_MSB;
	} else {
		SPI_CTL1(spi) &= ~SPI_CTL1_MSB;
	}
}

/** @brief Configure RX and TX FIFO interrupt trigger levels (IFLS).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] rx_level RX FIFO trigger level (@ref spi_ifls).
 * @param[in] tx_level TX FIFO trigger level (@ref spi_ifls).
 */
void spi_set_fifo_levels(uint32_t spi, uint32_t rx_level, uint32_t tx_level)
{
	SPI_IFLS(spi) = (rx_level & SPI_IFLS_RXSEL_MASK) |
			(tx_level & SPI_IFLS_TXSEL_MASK);
}

/** @brief Trigger a reset of the SPI TX and RX FIFOs (CTL0.FIFORST).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 */
void spi_reset_fifos(uint32_t spi)
{
	SPI_CTL0(spi) |= SPI_CTL0_FIFORST;
}

/** @brief Enable internal loopback mode (CTL1.LBM).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 */
void spi_enable_loopback(uint32_t spi)
{
	SPI_CTL1(spi) |= SPI_CTL1_LBM;
}

/** @brief Disable internal loopback mode (CTL1.LBM).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 */
void spi_disable_loopback(uint32_t spi)
{
	SPI_CTL1(spi) &= ~SPI_CTL1_LBM;
}

/** @brief Write a data word to the TX FIFO if space is available.
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] data Data word to transmit.
 * @return True if written, false if TX FIFO is full.
 */
bool spi_put_data_nonblocking(uint32_t spi, uint16_t data)
{
	if ((SPI_STA(spi) & SPI_STA_TNF) == 0U) {
		return false;
	}
	SPI_TXDATA(spi) = (uint32_t)data;
	return true;
}

/** @brief Read a data word from the RX FIFO if available.
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[out] data Pointer to receive the data word.
 * @return True if data was read, false if RX FIFO is empty.
 */
bool spi_get_data_nonblocking(uint32_t spi, uint16_t *data)
{
	if ((SPI_STA(spi) & SPI_STA_RFE) != 0U) {
		return false;
	}
	*data = (uint16_t)SPI_RXDATA(spi);
	return true;
}

/** @brief Block until TX FIFO has space and write a data word.
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] data Data word to transmit.
 */
void spi_send_blocking(uint32_t spi, uint16_t data)
{
	while ((SPI_STA(spi) & SPI_STA_TNF) == 0U);
	SPI_TXDATA(spi) = (uint32_t)data;
}

/** @brief Block until RX FIFO is non-empty and read a data word.
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @return Received data word.
 */
uint16_t spi_recv_blocking(uint32_t spi)
{
	while ((SPI_STA(spi) & SPI_STA_RFE) != 0U);
	return (uint16_t)SPI_RXDATA(spi);
}

/** @brief Send one word and block until the corresponding word is received.
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] data Data word to transmit.
 * @return Received data word.
 */
uint16_t spi_xfer(uint32_t spi, uint16_t data)
{
	spi_send_blocking(spi, data);
	return spi_recv_blocking(spi);
}

/** @brief Check whether the SPI module is busy (STA.BUSY).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @return True if transmitting/receiving.
 */
bool spi_is_busy(uint32_t spi)
{
	return (SPI_STA(spi) & SPI_STA_BUSY) != 0U;
}

/** @brief Read the SPI status register (STA).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @return Raw STA value (@ref spi_status).
 */
uint32_t spi_get_status(uint32_t spi)
{
	return SPI_STA(spi);
}

/** @brief Enable one or more SPI interrupt sources (IMSET).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] mask Bitmask of @ref spi_int flags.
 */
void spi_enable_interrupts(uint32_t spi, uint32_t mask)
{
	SPI_IMSET(spi) = mask & SPI_INT_ALL;
}

/** @brief Disable one or more SPI interrupt sources (IMCLR).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] mask Bitmask of @ref spi_int flags.
 */
void spi_disable_interrupts(uint32_t spi, uint32_t mask)
{
	SPI_IMCLR(spi) = mask & SPI_INT_ALL;
}

/** @brief Clear one or more SPI interrupt flags (ICLR).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] mask Bitmask of @ref spi_int flags.
 */
void spi_clear_interrupts(uint32_t spi, uint32_t mask)
{
	SPI_ICLR(spi) = mask & SPI_INT_ALL;
}

/** @brief Read SPI interrupt status (MIS or RIS).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] masked True for masked status (MIS), false for raw (RIS).
 * @return Active interrupt flags (@ref spi_int).
 */
uint32_t spi_get_interrupt_status(uint32_t spi, bool masked)
{
	if (masked) {
		return SPI_MIS(spi) & SPI_INT_ALL;
	}
	return SPI_RIS(spi) & SPI_INT_ALL;
}

/** @brief Enable SPI DMA requests (DMACR).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] dma_flags Bitmask of @ref spi_dma flags (SPI_DMA_TX / SPI_DMA_RX).
 */
void spi_enable_dma(uint32_t spi, uint32_t dma_flags)
{
	SPI_DMACR(spi) |= dma_flags & (SPI_DMA_TX | SPI_DMA_RX);
}

/** @brief Disable SPI DMA requests (DMACR).
 *
 * @param[in] spi SPI register base address (@ref spi_reg_base).
 * @param[in] dma_flags Bitmask of @ref spi_dma flags (SPI_DMA_TX / SPI_DMA_RX).
 */
void spi_disable_dma(uint32_t spi, uint32_t dma_flags)
{
	SPI_DMACR(spi) &= ~(dma_flags & (SPI_DMA_TX | SPI_DMA_RX));
}

/**@}*/
