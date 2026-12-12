/** @defgroup uart_defines UART Defines
 *
 * @brief <b>TI CC23xx Universal Asynchronous Receiver/Transmitter (UART)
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

#ifndef LIBOPENCM3_CC23XX_UART_H
#define LIBOPENCM3_CC23XX_UART_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- Convenience macros -------------------------------------------------- */

/** @defgroup uart_reg_base UART register base addresses
 * @{*/
#define UART0				UART0_BASE
/**@}*/

/** Default CC23xx UART reference clock frequency (48 MHz SVTCLK) */
#define UART_CLK_HZ			48000000U

/* --- UART registers ------------------------------------------------------ */

/** Data Register */
#define UART_DR(uart_base)		MMIO32((uart_base) + 0x000U)
/** Receive Status Register (read) / Error Clear Register (write) */
#define UART_RSR(uart_base)		MMIO32((uart_base) + 0x004U)
#define UART_ECR(uart_base)		MMIO32((uart_base) + 0x004U)
/** Flag Register */
#define UART_FR(uart_base)		MMIO32((uart_base) + 0x018U)
/** IrDA Low-Power Counter Register */
#define UART_ILPR(uart_base)		MMIO32((uart_base) + 0x020U)
/** Integer Baud-Rate Divisor Register */
#define UART_IBRD(uart_base)		MMIO32((uart_base) + 0x024U)
/** Fractional Baud-Rate Divisor Register */
#define UART_FBRD(uart_base)		MMIO32((uart_base) + 0x028U)
/** Line Control Register */
#define UART_LCRH(uart_base)		MMIO32((uart_base) + 0x02CU)
/** Control Register */
#define UART_CTL(uart_base)		MMIO32((uart_base) + 0x030U)
/** Interrupt FIFO Level Select Register */
#define UART_IFLS(uart_base)		MMIO32((uart_base) + 0x034U)
/** Interrupt Mask Set/Clear Register */
#define UART_IMSC(uart_base)		MMIO32((uart_base) + 0x038U)
/** Raw Interrupt Status Register */
#define UART_RIS(uart_base)		MMIO32((uart_base) + 0x03CU)
/** Masked Interrupt Status Register */
#define UART_MIS(uart_base)		MMIO32((uart_base) + 0x040U)
/** Interrupt Clear Register */
#define UART_ICR(uart_base)		MMIO32((uart_base) + 0x044U)
/** DMA Control Register */
#define UART_DMACTL(uart_base)		MMIO32((uart_base) + 0x048U)

/* --- UART_DR fields ------------------------------------------------------ */

/** Overrun error */
#define UART_DR_OE			BIT11
/** Break error */
#define UART_DR_BE			BIT10
/** Parity error */
#define UART_DR_PE			BIT9
/** Framing error */
#define UART_DR_FE			BIT8
/** Data byte mask */
#define UART_DR_DATA_MASK		0x00FFU

/* --- UART_RSR / UART_ECR fields ------------------------------------------ */

/** Overrun error */
#define UART_RSR_OE			BIT3
/** Break error */
#define UART_RSR_BE			BIT2
/** Parity error */
#define UART_RSR_PE			BIT1
/** Framing error */
#define UART_RSR_FE			BIT0
/** All receiver error flags */
#define UART_RSR_ERROR_MASK		0x000FU

/* --- UART_FR fields ------------------------------------------------------ */

/** Transmit FIFO empty */
#define UART_FR_TXFE			BIT7
/** Receive FIFO full */
#define UART_FR_RXFF			BIT6
/** Transmit FIFO full */
#define UART_FR_TXFF			BIT5
/** Receive FIFO empty */
#define UART_FR_RXFE			BIT4
/** UART transmitter busy */
#define UART_FR_BUSY			BIT3
/** Clear to send (complement of active-low CTS pin) */
#define UART_FR_CTS			BIT0

/* --- UART_ILPR / UART_IBRD / UART_FBRD fields ---------------------------- */

#define UART_ILPR_ILPDVSR_MASK		0x00FFU
#define UART_IBRD_DIVINT_MASK		0xFFFFU
#define UART_FBRD_DIVFRAC_MASK		0x003FU

/* --- UART_LCRH fields ---------------------------------------------------- */

/** Stick parity select */
#define UART_LCRH_SPS			BIT7

/** @defgroup uart_wlen UART Word Length
 * @{*/
#define UART_LCRH_WLEN_SHIFT		5U
#define UART_LCRH_WLEN_MASK		0x03U
#define UART_LCRH_WLEN_5		(0U << UART_LCRH_WLEN_SHIFT)
#define UART_LCRH_WLEN_6		(1U << UART_LCRH_WLEN_SHIFT)
#define UART_LCRH_WLEN_7		(2U << UART_LCRH_WLEN_SHIFT)
#define UART_LCRH_WLEN_8		(3U << UART_LCRH_WLEN_SHIFT)
/**@}*/

/** Enable FIFOs */
#define UART_LCRH_FEN			BIT4
/** Two stop bits select */
#define UART_LCRH_STP2			BIT3
/** Even parity select */
#define UART_LCRH_EPS			BIT2
/** Parity enable */
#define UART_LCRH_PEN			BIT1
/** Send break */
#define UART_LCRH_BRK			BIT0

/* --- UART_CTL fields ----------------------------------------------------- */

/** CTS hardware flow control enable */
#define UART_CTL_CTSEN			BIT15
/** RTS hardware flow control enable */
#define UART_CTL_RTSEN			BIT14
/** Request to send (complement of active-low RTS pin) */
#define UART_CTL_RTS			BIT11
/** Receive enable */
#define UART_CTL_RXE			BIT9
/** Transmit enable */
#define UART_CTL_TXE			BIT8
/** Loopback enable */
#define UART_CTL_LBE			BIT7
/** FIFO concatenation enable (16-entry TX FIFO mode) */
#define UART_CTL_FCEN			BIT6
/** SIR low-power IrDA mode */
#define UART_CTL_SIRLP			BIT2
/** SIR IrDA enable */
#define UART_CTL_SIREN			BIT1
/** UART module enable */
#define UART_CTL_UARTEN			BIT0

/* --- UART_IFLS fields ---------------------------------------------------- */

#define UART_IFLS_RXSEL_SHIFT		3U
#define UART_IFLS_RXSEL_MASK		0x07U
#define UART_IFLS_RXSEL_1_4		(1U << UART_IFLS_RXSEL_SHIFT)
#define UART_IFLS_RXSEL_1_2		(2U << UART_IFLS_RXSEL_SHIFT)
#define UART_IFLS_RXSEL_3_4		(3U << UART_IFLS_RXSEL_SHIFT)

#define UART_IFLS_TXSEL_SHIFT		0U
#define UART_IFLS_TXSEL_MASK		0x07U
#define UART_IFLS_TXSEL_1_4		(1U << UART_IFLS_TXSEL_SHIFT)
#define UART_IFLS_TXSEL_1_2		(2U << UART_IFLS_TXSEL_SHIFT)
#define UART_IFLS_TXSEL_3_4		(3U << UART_IFLS_TXSEL_SHIFT)

/* --- UART interrupt bits (IMSC / RIS / MIS / ICR) ------------------------ */

/** @defgroup uart_interrupts UART Interrupt Flags
 * @{*/
/** RX DMA done interrupt */
#define UART_INT_RXDMADONE		BIT13
/** TX DMA done interrupt */
#define UART_INT_TXDMADONE		BIT12
/** End of transmission interrupt */
#define UART_INT_EOT			BIT11
/** Overrun error interrupt */
#define UART_INT_OE			BIT10
/** Break error interrupt */
#define UART_INT_BE			BIT9
/** Parity error interrupt */
#define UART_INT_PE			BIT8
/** Framing error interrupt */
#define UART_INT_FE			BIT7
/** Receive timeout interrupt */
#define UART_INT_RT			BIT6
/** Transmit interrupt */
#define UART_INT_TX			BIT5
/** Receive interrupt */
#define UART_INT_RX			BIT4
/** CTS modem interrupt */
#define UART_INT_CTSM			BIT1
/** All UART interrupt sources */
#define UART_INT_ALL			(UART_INT_RXDMADONE | \
					 UART_INT_TXDMADONE | \
					 UART_INT_EOT | \
					 UART_INT_OE | \
					 UART_INT_BE | \
					 UART_INT_PE | \
					 UART_INT_FE | \
					 UART_INT_RT | \
					 UART_INT_TX | \
					 UART_INT_RX | \
					 UART_INT_CTSM)
/**@}*/

/* --- UART_DMACTL fields -------------------------------------------------- */

/** Disable RX DMA requests on UART receive error */
#define UART_DMACTL_DMAONERR		BIT2
/** Transmit DMA enable */
#define UART_DMACTL_TXDMAE		BIT1
/** Receive DMA enable */
#define UART_DMACTL_RXDMAE		BIT0

/* --- Configuration enums ------------------------------------------------- */

/** UART parity selection */
enum uart_parity {
	UART_PARITY_NONE = 0,
	UART_PARITY_ODD,
	UART_PARITY_EVEN,
	UART_PARITY_STICK_1,
	UART_PARITY_STICK_0,
};

/** UART hardware flow control selection */
enum uart_flowctl {
	UART_FLOWCTL_NONE = 0,
	UART_FLOWCTL_RTS,
	UART_FLOWCTL_CTS,
	UART_FLOWCTL_RTS_CTS,
};

/** UART transmit/receive enable mode */
enum uart_mode {
	UART_MODE_RX = UART_CTL_RXE,
	UART_MODE_TX = UART_CTL_TXE,
	UART_MODE_TX_RX = UART_CTL_TXE | UART_CTL_RXE,
};

/** UART receive FIFO interrupt trigger level */
enum uart_fifo_rx_trigger_level {
	UART_FIFO_RX_TRIG_1_4 = UART_IFLS_RXSEL_1_4,
	UART_FIFO_RX_TRIG_1_2 = UART_IFLS_RXSEL_1_2,
	UART_FIFO_RX_TRIG_3_4 = UART_IFLS_RXSEL_3_4,
};

/** UART transmit FIFO interrupt trigger level */
enum uart_fifo_tx_trigger_level {
	UART_FIFO_TX_TRIG_1_4 = UART_IFLS_TXSEL_1_4,
	UART_FIFO_TX_TRIG_1_2 = UART_IFLS_TXSEL_1_2,
	UART_FIFO_TX_TRIG_3_4 = UART_IFLS_TXSEL_3_4,
};

BEGIN_DECLS

void uart_enable(uint32_t uart);
void uart_disable(uint32_t uart, bool wait_tx_done);
void uart_enable_module(uint32_t uart);
void uart_disable_module(uint32_t uart);
void uart_set_mode(uint32_t uart, enum uart_mode mode);

void uart_set_baudrate_clk(uint32_t uart, uint32_t clk_hz, uint32_t baud);
void uart_set_baudrate(uint32_t uart, uint32_t baud);
uint32_t uart_get_baudrate_clk(uint32_t uart, uint32_t clk_hz);
uint32_t uart_get_baudrate(uint32_t uart);

void uart_set_databits(uint32_t uart, uint8_t databits);
uint8_t uart_get_databits(uint32_t uart);
void uart_set_stopbits(uint32_t uart, uint8_t stopbits);
uint8_t uart_get_stopbits(uint32_t uart);
void uart_set_parity(uint32_t uart, enum uart_parity parity);
enum uart_parity uart_get_parity(uint32_t uart);
void uart_set_flow_control(uint32_t uart, enum uart_flowctl flow);

void uart_enable_fifo(uint32_t uart);
void uart_disable_fifo(uint32_t uart);
void uart_set_fifo_trigger_levels(uint32_t uart,
				  enum uart_fifo_rx_trigger_level rx_level,
				  enum uart_fifo_tx_trigger_level tx_level);
void uart_enable_fifo_concat(uint32_t uart);
void uart_disable_fifo_concat(uint32_t uart);

void uart_enable_loopback(uint32_t uart);
void uart_disable_loopback(uint32_t uart);
void uart_set_break(uint32_t uart, bool enable);
void uart_enable_sir(uint32_t uart, bool low_power, uint8_t ilpdvsr);
void uart_disable_sir(uint32_t uart);

bool uart_is_tx_fifo_full(uint32_t uart);
bool uart_is_tx_fifo_empty(uint32_t uart);
bool uart_is_rx_fifo_empty(uint32_t uart);
bool uart_is_rx_fifo_full(uint32_t uart);
bool uart_is_busy(uint32_t uart);

void uart_wait_send_ready(uint32_t uart);
void uart_wait_tx_done(uint32_t uart);
void uart_wait_recv_ready(uint32_t uart);
void uart_send(uint32_t uart, uint8_t data);
void uart_send_blocking(uint32_t uart, uint8_t data);
uint8_t uart_recv(uint32_t uart);
uint8_t uart_recv_blocking(uint32_t uart);

uint32_t uart_get_rx_error(uint32_t uart);
void uart_clear_rx_error(uint32_t uart);

void uart_enable_interrupts(uint32_t uart, uint32_t ints);
void uart_disable_interrupts(uint32_t uart, uint32_t ints);
uint32_t uart_get_interrupt_status(uint32_t uart, bool masked);
bool uart_is_interrupt_source(uint32_t uart, uint32_t ints);
void uart_clear_interrupt_flag(uint32_t uart, uint32_t ints);

void uart_enable_rx_dma(uint32_t uart);
void uart_disable_rx_dma(uint32_t uart);
void uart_enable_tx_dma(uint32_t uart);
void uart_disable_tx_dma(uint32_t uart);
void uart_set_dma_on_error(uint32_t uart, bool disable_on_err);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_UART_H */
