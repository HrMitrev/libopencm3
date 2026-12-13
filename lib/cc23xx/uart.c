/** @defgroup uart_file UART peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Universal Asynchronous Receiver/Transmitter</b>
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

#include <libopencm3/cc23xx/uart.h>

/** @brief Enable the UART module along with transmitter and receiver.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_enable(uint32_t uart)
{
	UART_CTL(uart) |= UART_CTL_UARTEN | UART_CTL_TXE | UART_CTL_RXE;
}

/** @brief Disable the UART and its FIFOs, optionally flushing TX first.
 *
 * When @p wait_tx_done is true, waits until any in-flight character finishes
 * shifting out before disabling the FIFOs, transmitter, receiver, and UART
 * module. When false, disables immediately without spinning.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] wait_tx_done True to wait for TX completion before disabling.
 */
void uart_disable(uint32_t uart, bool wait_tx_done)
{
	if (wait_tx_done) {
		uart_wait_tx_done(uart);
	}
	UART_LCRH(uart) &= ~UART_LCRH_FEN;
	UART_CTL(uart) &= ~(UART_CTL_UARTEN | UART_CTL_TXE | UART_CTL_RXE);
}

/** @brief Enable only the UART module (UARTEN), leaving TXE/RXE unchanged.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_enable_module(uint32_t uart)
{
	UART_CTL(uart) |= UART_CTL_UARTEN;
}

/** @brief Disable only the UART module (UARTEN), leaving TXE/RXE unchanged.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_disable_module(uint32_t uart)
{
	UART_CTL(uart) &= ~UART_CTL_UARTEN;
}

/** @brief Select UART transmit/receive enable mode (RXE/TXE).
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] mode Mode selection (@ref uart_mode).
 */
void uart_set_mode(uint32_t uart, enum uart_mode mode)
{
	uint32_t reg32 = UART_CTL(uart);

	reg32 &= ~(UART_CTL_TXE | UART_CTL_RXE);
	reg32 |= (uint32_t)mode & (UART_CTL_TXE | UART_CTL_RXE);
	UART_CTL(uart) = reg32;
}

/** @brief Configure UART baud rate using an explicit reference clock frequency.
 *
 * Computes the rounded integer (IBRD) and 6-bit fractional (FBRD) divisors and
 * rewrites LCRH so the updated divisor registers latch into the hardware.
 * The UART should be disabled before changing the baud rate.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] clk_hz UART reference clock frequency in Hz.
 * @param[in] baud Desired baud rate in bits per second (non-zero).
 */
void uart_set_baudrate_clk(uint32_t uart, uint32_t clk_hz, uint32_t baud)
{
	uint32_t div;
	uint32_t reg32;

	if (baud == 0U) {
		return;
	}

	/* 64 * (clk_hz / (16 * baud)) = (4 * clk_hz) / baud, rounded */
	div = (((clk_hz * 8U) / baud) + 1U) / 2U;
	if (div < 64U) {
		div = 64U;
	} else if (div > (UART_IBRD_DIVINT_MASK * 64U)) {
		div = UART_IBRD_DIVINT_MASK * 64U;
	}

	UART_IBRD(uart) = (div >> 6U) & UART_IBRD_DIVINT_MASK;
	UART_FBRD(uart) = div & UART_FBRD_DIVFRAC_MASK;

	/* PL011 latches IBRD/FBRD updates on a subsequent write to LCRH */
	reg32 = UART_LCRH(uart);
	UART_LCRH(uart) = reg32;
}

/** @brief Configure UART baud rate assuming the default 48 MHz reference clock.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] baud Desired baud rate in bits per second (non-zero).
 */
void uart_set_baudrate(uint32_t uart, uint32_t baud)
{
	uart_set_baudrate_clk(uart, UART_CLK_HZ, baud);
}

/** @brief Compute the configured UART baud rate for a given reference clock.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] clk_hz UART reference clock frequency in Hz.
 * @returns Effective baud rate in bps (0 if divisor is unprogrammed).
 */
uint32_t uart_get_baudrate_clk(uint32_t uart, uint32_t clk_hz)
{
	uint32_t ibrd = UART_IBRD(uart) & UART_IBRD_DIVINT_MASK;
	uint32_t fbrd = UART_FBRD(uart) & UART_FBRD_DIVFRAC_MASK;
	uint32_t div = (ibrd << 6U) | fbrd;

	if (div == 0U) {
		return 0U;
	}

	return ((4U * clk_hz) + (div / 2U)) / div;
}

/** @brief Compute the configured UART baud rate for the default 48 MHz clock.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @returns Effective baud rate in bps (0 if divisor is unprogrammed).
 */
uint32_t uart_get_baudrate(uint32_t uart)
{
	return uart_get_baudrate_clk(uart, UART_CLK_HZ);
}

/** @brief Set UART frame word length in bits (5, 6, 7, or 8).
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] databits Number of data bits per frame (clamped to 5..8).
 */
void uart_set_databits(uint32_t uart, uint8_t databits)
{
	uint32_t reg32 = UART_LCRH(uart);
	uint32_t wlen;

	if (databits <= 5U) {
		wlen = UART_LCRH_WLEN_5;
	} else if (databits == 6U) {
		wlen = UART_LCRH_WLEN_6;
	} else if (databits == 7U) {
		wlen = UART_LCRH_WLEN_7;
	} else {
		wlen = UART_LCRH_WLEN_8;
	}

	reg32 &= ~(UART_LCRH_WLEN_MASK << UART_LCRH_WLEN_SHIFT);
	reg32 |= wlen;
	UART_LCRH(uart) = reg32;
}

/** @brief Get configured UART word length in bits (5..8).
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @returns Word length in bits (5..8).
 */
uint8_t uart_get_databits(uint32_t uart)
{
	uint32_t wlen = (UART_LCRH(uart) >> UART_LCRH_WLEN_SHIFT) &
			UART_LCRH_WLEN_MASK;

	return (uint8_t)(wlen + 5U);
}

/** @brief Set number of UART stop bits (1 or 2).
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] stopbits Number of stop bits (2 enables STP2; otherwise 1).
 */
void uart_set_stopbits(uint32_t uart, uint8_t stopbits)
{
	if (stopbits == 2U) {
		UART_LCRH(uart) |= UART_LCRH_STP2;
	} else {
		UART_LCRH(uart) &= ~UART_LCRH_STP2;
	}
}

/** @brief Get configured number of UART stop bits (1 or 2).
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @returns 2 if STP2 is set, otherwise 1.
 */
uint8_t uart_get_stopbits(uint32_t uart)
{
	if ((UART_LCRH(uart) & UART_LCRH_STP2) != 0U) {
		return 2U;
	}
	return 1U;
}

/** @brief Set UART parity mode.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] parity Parity selection (@ref uart_parity).
 */
void uart_set_parity(uint32_t uart, enum uart_parity parity)
{
	uint32_t reg32 = UART_LCRH(uart);

	reg32 &= ~(UART_LCRH_SPS | UART_LCRH_EPS | UART_LCRH_PEN);

	switch (parity) {
	case UART_PARITY_NONE:
		break;
	case UART_PARITY_ODD:
		reg32 |= UART_LCRH_PEN;
		break;
	case UART_PARITY_EVEN:
		reg32 |= UART_LCRH_PEN | UART_LCRH_EPS;
		break;
	case UART_PARITY_STICK_1:
		reg32 |= UART_LCRH_PEN | UART_LCRH_SPS;
		break;
	case UART_PARITY_STICK_0:
		reg32 |= UART_LCRH_PEN | UART_LCRH_SPS | UART_LCRH_EPS;
		break;
	default:
		break;
	}

	UART_LCRH(uart) = reg32;
}

/** @brief Get configured UART parity mode.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @returns Configured @ref uart_parity.
 */
enum uart_parity uart_get_parity(uint32_t uart)
{
	uint32_t reg32 = UART_LCRH(uart);

	if ((reg32 & UART_LCRH_PEN) == 0U) {
		return UART_PARITY_NONE;
	}
	if ((reg32 & UART_LCRH_SPS) != 0U) {
		if ((reg32 & UART_LCRH_EPS) != 0U) {
			return UART_PARITY_STICK_0;
		}
		return UART_PARITY_STICK_1;
	}
	if ((reg32 & UART_LCRH_EPS) != 0U) {
		return UART_PARITY_EVEN;
	}
	return UART_PARITY_ODD;
}

/** @brief Configure RTS/CTS hardware flow control.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] flow Flow control mode (@ref uart_flowctl).
 */
void uart_set_flow_control(uint32_t uart, enum uart_flowctl flow)
{
	uint32_t reg32 = UART_CTL(uart);

	reg32 &= ~(UART_CTL_RTSEN | UART_CTL_CTSEN);

	switch (flow) {
	case UART_FLOWCTL_NONE:
		break;
	case UART_FLOWCTL_RTS:
		reg32 |= UART_CTL_RTSEN;
		break;
	case UART_FLOWCTL_CTS:
		reg32 |= UART_CTL_CTSEN;
		break;
	case UART_FLOWCTL_RTS_CTS:
		reg32 |= UART_CTL_RTSEN | UART_CTL_CTSEN;
		break;
	default:
		break;
	}

	UART_CTL(uart) = reg32;
}

/** @brief Enable UART transmit and receive FIFOs.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_enable_fifo(uint32_t uart)
{
	UART_LCRH(uart) |= UART_LCRH_FEN;
}

/** @brief Disable UART transmit and receive FIFOs (1-byte holding mode).
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_disable_fifo(uint32_t uart)
{
	UART_LCRH(uart) &= ~UART_LCRH_FEN;
}

/** @brief Configure RX and TX FIFO interrupt trigger levels.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] rx_level Receive FIFO trigger threshold.
 * @param[in] tx_level Transmit FIFO trigger threshold.
 */
void uart_set_fifo_trigger_levels(uint32_t uart,
				  enum uart_fifo_rx_trigger_level rx_level,
				  enum uart_fifo_tx_trigger_level tx_level)
{
	UART_IFLS(uart) = (uint32_t)rx_level | (uint32_t)tx_level;
}

/** @brief Enable TX FIFO concatenation (16-entry TX FIFO mode).
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_enable_fifo_concat(uint32_t uart)
{
	UART_CTL(uart) |= UART_CTL_FCEN;
}

/** @brief Disable TX FIFO concatenation (normal 8-entry TX/RX FIFOs).
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_disable_fifo_concat(uint32_t uart)
{
	UART_CTL(uart) &= ~UART_CTL_FCEN;
}

/** @brief Enable internal TX-to-RX loopback mode.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_enable_loopback(uint32_t uart)
{
	UART_CTL(uart) |= UART_CTL_LBE;
}

/** @brief Disable internal loopback mode.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_disable_loopback(uint32_t uart)
{
	UART_CTL(uart) &= ~UART_CTL_LBE;
}

/** @brief Assert or release a continuous break condition on TXD.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] enable True to hold TXD low (break), false for normal operation.
 */
void uart_set_break(uint32_t uart, bool enable)
{
	if (enable) {
		UART_LCRH(uart) |= UART_LCRH_BRK;
	} else {
		UART_LCRH(uart) &= ~UART_LCRH_BRK;
	}
}

/** @brief Enable IrDA SIR encoder/decoder (normal or low-power mode).
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] low_power True to enable SIR low-power mode (SIRLP).
 * @param[in] ilpdvsr 8-bit IrDA low-power divisor (written when low_power).
 */
void uart_enable_sir(uint32_t uart, bool low_power, uint8_t ilpdvsr)
{
	uint32_t reg32 = UART_CTL(uart);

	if (low_power) {
		UART_ILPR(uart) = (uint32_t)ilpdvsr & UART_ILPR_ILPDVSR_MASK;
		reg32 |= UART_CTL_SIREN | UART_CTL_SIRLP;
	} else {
		reg32 &= ~UART_CTL_SIRLP;
		reg32 |= UART_CTL_SIREN;
	}
	UART_CTL(uart) = reg32;
}

/** @brief Disable IrDA SIR encoder/decoder.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_disable_sir(uint32_t uart)
{
	UART_CTL(uart) &= ~(UART_CTL_SIREN | UART_CTL_SIRLP);
}

/** @brief Check whether the transmit FIFO is full.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @returns True if the TX FIFO cannot accept another byte.
 */
bool uart_is_tx_fifo_full(uint32_t uart)
{
	return (UART_FR(uart) & UART_FR_TXFF) != 0U;
}

/** @brief Check whether the transmit FIFO is empty.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @returns True if the TX FIFO holds no pending bytes.
 */
bool uart_is_tx_fifo_empty(uint32_t uart)
{
	return (UART_FR(uart) & UART_FR_TXFE) != 0U;
}

/** @brief Check whether the receive FIFO is empty.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @returns True if no received byte is available.
 */
bool uart_is_rx_fifo_empty(uint32_t uart)
{
	return (UART_FR(uart) & UART_FR_RXFE) != 0U;
}

/** @brief Check whether the receive FIFO is full.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @returns True if the RX FIFO is full.
 */
bool uart_is_rx_fifo_full(uint32_t uart)
{
	return (UART_FR(uart) & UART_FR_RXFF) != 0U;
}

/** @brief Check whether the UART transmitter is currently busy shifting data.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @returns True while TX FIFO is non-empty or shift register is active.
 */
bool uart_is_busy(uint32_t uart)
{
	return (UART_FR(uart) & UART_FR_BUSY) != 0U;
}

/** @brief Block until space is available in the transmit FIFO.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_wait_send_ready(uint32_t uart)
{
	while ((UART_FR(uart) & UART_FR_TXFF) != 0U);
}

/** @brief Block until all bytes and stop bits have finished transmitting.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_wait_tx_done(uint32_t uart)
{
	while ((UART_FR(uart) & UART_FR_BUSY) != 0U);
}

/** @brief Block until at least one byte is available in the receive FIFO.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_wait_recv_ready(uint32_t uart)
{
	while ((UART_FR(uart) & UART_FR_RXFE) != 0U);
}

/** @brief Write one byte directly to the UART data register (non-blocking).
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] data Byte to transmit.
 */
void uart_send(uint32_t uart, uint8_t data)
{
	UART_DR(uart) = data;
}

/** @brief Wait for TX FIFO space and transmit one byte.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] data Byte to transmit.
 */
void uart_send_blocking(uint32_t uart, uint8_t data)
{
	uart_wait_send_ready(uart);
	uart_send(uart, data);
}

/** @brief Read one byte directly from the UART data register (non-blocking).
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @returns Received byte.
 */
uint8_t uart_recv(uint32_t uart)
{
	return (uint8_t)(UART_DR(uart) & UART_DR_DATA_MASK);
}

/** @brief Wait for a received byte and return it.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @returns Received byte.
 */
uint8_t uart_recv_blocking(uint32_t uart)
{
	uart_wait_recv_ready(uart);
	return uart_recv(uart);
}

/** @brief Read sticky receiver error flags (OE, BE, PE, FE).
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @returns Bitmask of @ref UART_RSR_OE, @ref UART_RSR_BE, @ref UART_RSR_PE,
 *          and @ref UART_RSR_FE.
 */
uint32_t uart_get_rx_error(uint32_t uart)
{
	return UART_RSR(uart) & UART_RSR_ERROR_MASK;
}

/** @brief Clear all sticky receiver error flags via UART_ECR.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_clear_rx_error(uint32_t uart)
{
	UART_ECR(uart) = 0U;
}

/** @brief Enable one or more UART interrupt sources in UART_IMSC.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] ints Bitmask of @ref uart_interrupts flags to enable.
 */
void uart_enable_interrupts(uint32_t uart, uint32_t ints)
{
	UART_IMSC(uart) |= ints;
}

/** @brief Disable one or more UART interrupt sources in UART_IMSC.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] ints Bitmask of @ref uart_interrupts flags to disable.
 */
void uart_disable_interrupts(uint32_t uart, uint32_t ints)
{
	UART_IMSC(uart) &= ~ints;
}

/** @brief Read masked (MIS) or raw (RIS) UART interrupt status.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] masked True to read UART_MIS, false to read UART_RIS.
 * @returns Bitmask of pending @ref uart_interrupts flags.
 */
uint32_t uart_get_interrupt_status(uint32_t uart, bool masked)
{
	if (masked) {
		return UART_MIS(uart);
	}
	return UART_RIS(uart);
}

/** @brief Check whether any of the specified masked interrupts are active.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] ints Bitmask of @ref uart_interrupts flags to test.
 * @returns True if any flag in @p ints is set in UART_MIS.
 */
bool uart_is_interrupt_source(uint32_t uart, uint32_t ints)
{
	return (UART_MIS(uart) & ints) != 0U;
}

/** @brief Clear one or more UART interrupt flags via write-1-to-clear UART_ICR.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] ints Bitmask of @ref uart_interrupts flags to clear.
 */
void uart_clear_interrupt_flag(uint32_t uart, uint32_t ints)
{
	UART_ICR(uart) = ints;
}

/** @brief Enable UART receive DMA requests.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_enable_rx_dma(uint32_t uart)
{
	UART_DMACTL(uart) |= UART_DMACTL_RXDMAE;
}

/** @brief Disable UART receive DMA requests.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_disable_rx_dma(uint32_t uart)
{
	UART_DMACTL(uart) &= ~UART_DMACTL_RXDMAE;
}

/** @brief Enable UART transmit DMA requests.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_enable_tx_dma(uint32_t uart)
{
	UART_DMACTL(uart) |= UART_DMACTL_TXDMAE;
}

/** @brief Disable UART transmit DMA requests.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 */
void uart_disable_tx_dma(uint32_t uart)
{
	UART_DMACTL(uart) &= ~UART_DMACTL_TXDMAE;
}

/** @brief Configure whether receive DMA requests stop on UART receive errors.
 *
 * @param[in] uart UART register base address (@ref uart_reg_base).
 * @param[in] disable_on_err True to set DMAONERR, false to clear it.
 */
void uart_set_dma_on_error(uint32_t uart, bool disable_on_err)
{
	if (disable_on_err) {
		UART_DMACTL(uart) |= UART_DMACTL_DMAONERR;
	} else {
		UART_DMACTL(uart) &= ~UART_DMACTL_DMAONERR;
	}
}

/**@}*/
