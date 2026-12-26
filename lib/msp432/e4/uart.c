/** @defgroup uart_file UART
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx Universal Asynchronous Receiver/Transmitter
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

#include <libopencm3/msp432/e4/uart.h>

void uart_enable(uint32_t uart)
{
	UART_LCRH(uart) |= UART_LCRH_FEN;
	UART_CTL(uart) |= UART_CTL_UARTEN | UART_CTL_TXE | UART_CTL_RXE;
}

void uart_disable(uint32_t uart)
{
	while ((UART_FR(uart) & UART_FR_BUSY) != 0U) {
	}

	UART_LCRH(uart) &= ~UART_LCRH_FEN;
	UART_CTL(uart) &= ~(UART_CTL_UARTEN | UART_CTL_TXE | UART_CTL_RXE);
}

void uart_set_clock_source(uint32_t uart, uint32_t clock_src)
{
	UART_CC(uart) = clock_src & UART_CC_CS_MASK;
}

void uart_set_baudrate(uint32_t uart, uint32_t uart_clk_hz, uint32_t baud)
{
	uint32_t div;

	if (baud == 0U) {
		return;
	}

	if ((baud * 16U) > uart_clk_hz) {
		UART_CTL(uart) |= UART_CTL_HSE;
		baud /= 2U;
	} else {
		UART_CTL(uart) &= ~UART_CTL_HSE;
	}

	/* Fractional baud divisor in 1/64 units with rounding */
	div = (((uart_clk_hz * 8U) / baud) + 1U) / 2U;
	UART_IBRD(uart) = div / 64U;
	UART_FBRD(uart) = div % 64U;
}

void uart_set_databits(uint32_t uart, uint8_t databits)
{
	uint32_t reg = UART_LCRH(uart) & ~UART_LCRH_WLEN_MASK;

	switch (databits) {
	case 5U:
		reg |= UART_LCRH_WLEN_5;
		break;
	case 6U:
		reg |= UART_LCRH_WLEN_6;
		break;
	case 7U:
		reg |= UART_LCRH_WLEN_7;
		break;
	case 8U:
	default:
		reg |= UART_LCRH_WLEN_8;
		break;
	}

	UART_LCRH(uart) = reg;
}

void uart_set_stopbits(uint32_t uart, uint8_t stopbits)
{
	if (stopbits == 2U) {
		UART_LCRH(uart) |= UART_LCRH_STP2;
	} else {
		UART_LCRH(uart) &= ~UART_LCRH_STP2;
	}
}

void uart_set_parity(uint32_t uart, enum uart_parity parity)
{
	uint32_t reg = UART_LCRH(uart) &
		~(UART_LCRH_SPS | UART_LCRH_EPS | UART_LCRH_PEN);

	switch (parity) {
	case UART_PARITY_ODD:
		reg |= UART_LCRH_PEN;
		break;
	case UART_PARITY_EVEN:
		reg |= UART_LCRH_PEN | UART_LCRH_EPS;
		break;
	case UART_PARITY_ONE:
		reg |= UART_LCRH_PEN | UART_LCRH_SPS;
		break;
	case UART_PARITY_ZERO:
		reg |= UART_LCRH_PEN | UART_LCRH_EPS | UART_LCRH_SPS;
		break;
	case UART_PARITY_NONE:
	default:
		break;
	}

	UART_LCRH(uart) = reg;
}

void uart_set_flow_control(uint32_t uart, enum uart_flowctl flow)
{
	uint32_t reg = UART_CTL(uart) & ~(UART_CTL_RTSEN | UART_CTL_CTSEN);

	switch (flow) {
	case UART_FLOWCTL_RTS:
		reg |= UART_CTL_RTSEN;
		break;
	case UART_FLOWCTL_CTS:
		reg |= UART_CTL_CTSEN;
		break;
	case UART_FLOWCTL_RTS_CTS:
		reg |= UART_CTL_RTSEN | UART_CTL_CTSEN;
		break;
	case UART_FLOWCTL_NONE:
	default:
		break;
	}

	UART_CTL(uart) = reg;
}

void uart_config(uint32_t uart, uint32_t uart_clk_hz, uint32_t baud,
		 uint8_t databits, uint8_t stopbits, enum uart_parity parity)
{
	uart_disable(uart);
	uart_set_baudrate(uart, uart_clk_hz, baud);
	uart_set_databits(uart, databits);
	uart_set_stopbits(uart, stopbits);
	uart_set_parity(uart, parity);
	/* Writing LCRH latches IBRD/FBRD; uart_enable sets FEN + UARTEN */
	uart_enable(uart);
}

void uart_enable_fifo(uint32_t uart)
{
	UART_LCRH(uart) |= UART_LCRH_FEN;
}

void uart_disable_fifo(uint32_t uart)
{
	UART_LCRH(uart) &= ~UART_LCRH_FEN;
}

void uart_set_fifo_trigger_levels(uint32_t uart,
				  enum uart_rx_fifo_level rx_level,
				  enum uart_tx_fifo_level tx_level)
{
	UART_IFLS(uart) = (uint32_t)rx_level | (uint32_t)tx_level;
}

void uart_set_tx_int_eot(uint32_t uart, bool eot)
{
	if (eot) {
		UART_CTL(uart) |= UART_CTL_EOT;
	} else {
		UART_CTL(uart) &= ~UART_CTL_EOT;
	}
}

void uart_send(uint32_t uart, uint8_t data)
{
	UART_DR(uart) = data;
}

uint8_t uart_recv(uint32_t uart)
{
	return (uint8_t)(UART_DR(uart) & UART_DR_DATA_MASK);
}

void uart_send_blocking(uint32_t uart, uint8_t data)
{
	uart_wait_send_ready(uart);
	uart_send(uart, data);
}

uint8_t uart_recv_blocking(uint32_t uart)
{
	uart_wait_recv_ready(uart);
	return uart_recv(uart);
}

bool uart_is_tx_fifo_full(uint32_t uart)
{
	return (UART_FR(uart) & UART_FR_TXFF) != 0U;
}

bool uart_is_tx_fifo_empty(uint32_t uart)
{
	return (UART_FR(uart) & UART_FR_TXFE) != 0U;
}

bool uart_is_rx_fifo_empty(uint32_t uart)
{
	return (UART_FR(uart) & UART_FR_RXFE) != 0U;
}

bool uart_is_rx_fifo_full(uint32_t uart)
{
	return (UART_FR(uart) & UART_FR_RXFF) != 0U;
}

bool uart_is_busy(uint32_t uart)
{
	return (UART_FR(uart) & UART_FR_BUSY) != 0U;
}

void uart_wait_send_ready(uint32_t uart)
{
	while (uart_is_tx_fifo_full(uart)) {
	}
}

void uart_wait_recv_ready(uint32_t uart)
{
	while (uart_is_rx_fifo_empty(uart)) {
	}
}

uint32_t uart_get_rx_errors(uint32_t uart)
{
	return UART_RSR(uart) & 0x0FU;
}

void uart_clear_rx_errors(uint32_t uart)
{
	UART_ECR(uart) = 0U;
}

void uart_enable_interrupts(uint32_t uart, uint32_t ints)
{
	UART_IM(uart) |= ints;
}

void uart_disable_interrupts(uint32_t uart, uint32_t ints)
{
	UART_IM(uart) &= ~ints;
}

uint32_t uart_get_interrupt_status(uint32_t uart, bool masked)
{
	return masked ? UART_MIS(uart) : UART_RIS(uart);
}

void uart_clear_interrupt_flags(uint32_t uart, uint32_t ints)
{
	UART_ICR(uart) = ints;
}

void uart_enable_dma(uint32_t uart, uint32_t dma_flags)
{
	UART_DMACTL(uart) |= dma_flags;
}

void uart_disable_dma(uint32_t uart, uint32_t dma_flags)
{
	UART_DMACTL(uart) &= ~dma_flags;
}
