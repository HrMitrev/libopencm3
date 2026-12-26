/** @defgroup uart_defines UART Defines
 *
 * @ingroup MSP432E4xx_defines
 *
 * @brief Defined Constants and Types for the MSP432E4xx UART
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

#ifndef LIBOPENCM3_MSP432_E4_UART_H
#define LIBOPENCM3_MSP432_E4_UART_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/msp432/e4/memorymap.h>
#include <stdbool.h>
#include <stdint.h>

/* --- Convenience Base Macros --------------------------------------------- */

#define UART0			UART0_BASE
#define UART1			UART1_BASE
#define UART2			UART2_BASE
#define UART3			UART3_BASE
#define UART4			UART4_BASE
#define UART5			UART5_BASE
#define UART6			UART6_BASE
#define UART7			UART7_BASE

/* --- UART Registers ------------------------------------------------------ */

#define UART_DR(uart)		MMIO32((uart) + 0x000U)
#define UART_RSR(uart)		MMIO32((uart) + 0x004U)
#define UART_ECR(uart)		MMIO32((uart) + 0x004U)
#define UART_FR(uart)		MMIO32((uart) + 0x018U)
#define UART_ILPR(uart)		MMIO32((uart) + 0x020U)
#define UART_IBRD(uart)		MMIO32((uart) + 0x024U)
#define UART_FBRD(uart)		MMIO32((uart) + 0x028U)
#define UART_LCRH(uart)		MMIO32((uart) + 0x02CU)
#define UART_CTL(uart)		MMIO32((uart) + 0x030U)
#define UART_IFLS(uart)		MMIO32((uart) + 0x034U)
#define UART_IM(uart)		MMIO32((uart) + 0x038U)
#define UART_RIS(uart)		MMIO32((uart) + 0x03CU)
#define UART_MIS(uart)		MMIO32((uart) + 0x040U)
#define UART_ICR(uart)		MMIO32((uart) + 0x044U)
#define UART_DMACTL(uart)	MMIO32((uart) + 0x048U)
#define UART_9BITADDR(uart)	MMIO32((uart) + 0x0A4U)
#define UART_9BITAMASK(uart)	MMIO32((uart) + 0x0A8U)
#define UART_PP(uart)		MMIO32((uart) + 0xFC0U)
#define UART_CC(uart)		MMIO32((uart) + 0xFC8U)

/* --- UART_DR Values ------------------------------------------------------ */

#define UART_DR_OE		(1U << 11U)
#define UART_DR_BE		(1U << 10U)
#define UART_DR_PE		(1U << 9U)
#define UART_DR_FE		(1U << 8U)
#define UART_DR_DATA_MASK	0x000000FFU

/* --- UART_RSR Values ----------------------------------------------------- */

#define UART_RSR_OE		(1U << 3U)
#define UART_RSR_BE		(1U << 2U)
#define UART_RSR_PE		(1U << 1U)
#define UART_RSR_FE		(1U << 0U)

/* --- UART_FR Values ------------------------------------------------------ */

#define UART_FR_RI		(1U << 8U)
#define UART_FR_TXFE		(1U << 7U)
#define UART_FR_RXFF		(1U << 6U)
#define UART_FR_TXFF		(1U << 5U)
#define UART_FR_RXFE		(1U << 4U)
#define UART_FR_BUSY		(1U << 3U)
#define UART_FR_DCD		(1U << 2U)
#define UART_FR_DSR		(1U << 1U)
#define UART_FR_CTS		(1U << 0U)

/* --- UART_LCRH Values ---------------------------------------------------- */

#define UART_LCRH_SPS		(1U << 7U)
#define UART_LCRH_WLEN_MASK	(0x3U << 5U)
#define UART_LCRH_WLEN_5	(0x0U << 5U)
#define UART_LCRH_WLEN_6	(0x1U << 5U)
#define UART_LCRH_WLEN_7	(0x2U << 5U)
#define UART_LCRH_WLEN_8	(0x3U << 5U)
#define UART_LCRH_FEN		(1U << 4U)
#define UART_LCRH_STP2		(1U << 3U)
#define UART_LCRH_EPS		(1U << 2U)
#define UART_LCRH_PEN		(1U << 1U)
#define UART_LCRH_BRK		(1U << 0U)

/* --- UART_CTL Values ----------------------------------------------------- */

#define UART_CTL_CTSEN		(1U << 15U)
#define UART_CTL_RTSEN		(1U << 14U)
#define UART_CTL_RTS		(1U << 11U)
#define UART_CTL_DTR		(1U << 10U)
#define UART_CTL_RXE		(1U << 9U)
#define UART_CTL_TXE		(1U << 8U)
#define UART_CTL_LBE		(1U << 7U)
#define UART_CTL_HSE		(1U << 5U)
#define UART_CTL_EOT		(1U << 4U)
#define UART_CTL_SMART		(1U << 3U)
#define UART_CTL_SIRLP		(1U << 2U)
#define UART_CTL_SIREN		(1U << 1U)
#define UART_CTL_UARTEN		(1U << 0U)

/* --- UART_IFLS Values ---------------------------------------------------- */

#define UART_IFLS_RX_MASK	(0x7U << 3U)
#define UART_IFLS_RX_1_8	(0x0U << 3U)
#define UART_IFLS_RX_2_8	(0x1U << 3U)
#define UART_IFLS_RX_4_8	(0x2U << 3U)
#define UART_IFLS_RX_6_8	(0x3U << 3U)
#define UART_IFLS_RX_7_8	(0x4U << 3U)
#define UART_IFLS_TX_MASK	(0x7U << 0U)
#define UART_IFLS_TX_1_8	(0x0U << 0U)
#define UART_IFLS_TX_2_8	(0x1U << 0U)
#define UART_IFLS_TX_4_8	(0x2U << 0U)
#define UART_IFLS_TX_6_8	(0x3U << 0U)
#define UART_IFLS_TX_7_8	(0x4U << 0U)

/* --- UART Interrupt Bits (UART_IM / UART_RIS / UART_MIS / UART_ICR) ------ */

#define UART_INT_DMATX		(1U << 17U)
#define UART_INT_DMARX		(1U << 16U)
#define UART_INT_9BIT		(1U << 12U)
#define UART_INT_EOT		(1U << 11U)
#define UART_INT_OE		(1U << 10U)
#define UART_INT_BE		(1U << 9U)
#define UART_INT_PE		(1U << 8U)
#define UART_INT_FE		(1U << 7U)
#define UART_INT_RT		(1U << 6U)
#define UART_INT_TX		(1U << 5U)
#define UART_INT_RX		(1U << 4U)
#define UART_INT_DSR		(1U << 3U)
#define UART_INT_DCD		(1U << 2U)
#define UART_INT_CTS		(1U << 1U)
#define UART_INT_RI		(1U << 0U)

/* --- UART_DMACTL Values -------------------------------------------------- */

#define UART_DMACTL_DMAERR	(1U << 2U)
#define UART_DMACTL_TXDMAE	(1U << 1U)
#define UART_DMACTL_RXDMAE	(1U << 0U)

/* --- UART_CC Values ------------------------------------------------------ */

#define UART_CC_CS_MASK		0x0000000FU
#define UART_CC_CS_SYSCLK	0x00000000U
#define UART_CC_CS_ALTCLK	0x00000005U

/* --- Enums --------------------------------------------------------------- */

enum uart_parity {
	UART_PARITY_NONE,
	UART_PARITY_ODD,
	UART_PARITY_EVEN,
	UART_PARITY_ONE,
	UART_PARITY_ZERO,
};

enum uart_flowctl {
	UART_FLOWCTL_NONE,
	UART_FLOWCTL_RTS,
	UART_FLOWCTL_CTS,
	UART_FLOWCTL_RTS_CTS,
};

enum uart_rx_fifo_level {
	UART_FIFO_RX_1_8 = UART_IFLS_RX_1_8,
	UART_FIFO_RX_2_8 = UART_IFLS_RX_2_8,
	UART_FIFO_RX_4_8 = UART_IFLS_RX_4_8,
	UART_FIFO_RX_6_8 = UART_IFLS_RX_6_8,
	UART_FIFO_RX_7_8 = UART_IFLS_RX_7_8,
};

enum uart_tx_fifo_level {
	UART_FIFO_TX_1_8 = UART_IFLS_TX_1_8,
	UART_FIFO_TX_2_8 = UART_IFLS_TX_2_8,
	UART_FIFO_TX_4_8 = UART_IFLS_TX_4_8,
	UART_FIFO_TX_6_8 = UART_IFLS_TX_6_8,
	UART_FIFO_TX_7_8 = UART_IFLS_TX_7_8,
};

BEGIN_DECLS

void uart_enable(uint32_t uart);
void uart_disable(uint32_t uart);
void uart_set_clock_source(uint32_t uart, uint32_t clock_src);
void uart_set_baudrate(uint32_t uart, uint32_t uart_clk_hz, uint32_t baud);
void uart_set_databits(uint32_t uart, uint8_t databits);
void uart_set_stopbits(uint32_t uart, uint8_t stopbits);
void uart_set_parity(uint32_t uart, enum uart_parity parity);
void uart_set_flow_control(uint32_t uart, enum uart_flowctl flow);
void uart_config(uint32_t uart, uint32_t uart_clk_hz, uint32_t baud,
		 uint8_t databits, uint8_t stopbits, enum uart_parity parity);

void uart_enable_fifo(uint32_t uart);
void uart_disable_fifo(uint32_t uart);
void uart_set_fifo_trigger_levels(uint32_t uart,
				  enum uart_rx_fifo_level rx_level,
				  enum uart_tx_fifo_level tx_level);
void uart_set_tx_int_eot(uint32_t uart, bool eot);

void uart_send(uint32_t uart, uint8_t data);
uint8_t uart_recv(uint32_t uart);
void uart_send_blocking(uint32_t uart, uint8_t data);
uint8_t uart_recv_blocking(uint32_t uart);
bool uart_is_tx_fifo_full(uint32_t uart);
bool uart_is_tx_fifo_empty(uint32_t uart);
bool uart_is_rx_fifo_empty(uint32_t uart);
bool uart_is_rx_fifo_full(uint32_t uart);
bool uart_is_busy(uint32_t uart);
void uart_wait_send_ready(uint32_t uart);
void uart_wait_recv_ready(uint32_t uart);

uint32_t uart_get_rx_errors(uint32_t uart);
void uart_clear_rx_errors(uint32_t uart);

void uart_enable_interrupts(uint32_t uart, uint32_t ints);
void uart_disable_interrupts(uint32_t uart, uint32_t ints);
uint32_t uart_get_interrupt_status(uint32_t uart, bool masked);
void uart_clear_interrupt_flags(uint32_t uart, uint32_t ints);

void uart_enable_dma(uint32_t uart, uint32_t dma_flags);
void uart_disable_dma(uint32_t uart, uint32_t dma_flags);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_MSP432_E4_UART_H */
