/** @defgroup i2c_defines I2C Defines
 *
 * @brief <b>TI CC23xx Inter-Integrated Circuit (I2C)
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

#ifndef LIBOPENCM3_CC23XX_I2C_H
#define LIBOPENCM3_CC23XX_I2C_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- Convenience macros -------------------------------------------------- */

/** @defgroup i2c_reg_base I2C register base addresses
 * @{*/
#define I2C0				I2C0_BASE
/**@}*/

/** Default CC23xx I2C reference clock frequency (48 MHz CLKSVT) */
#define I2C_CLK_HZ			48000000U

/** Standard and Fast-mode SCL frequencies */
#define I2C_SCL_STANDARD_HZ		100000U
#define I2C_SCL_FAST_HZ			400000U

/* --- I2C Target registers ------------------------------------------------ */

/** Target Own Address Register */
#define I2C_TOAR(i2c_base)		MMIO32((i2c_base) + 0x000U)
/** Target Status Register (read) */
#define I2C_TSTA(i2c_base)		MMIO32((i2c_base) + 0x004U)
/** Target Control Register (write) */
#define I2C_TCTL(i2c_base)		MMIO32((i2c_base) + 0x004U)
/** Target Data Register */
#define I2C_TDR(i2c_base)		MMIO32((i2c_base) + 0x008U)
/** Target Interrupt Mask Register */
#define I2C_TIMR(i2c_base)		MMIO32((i2c_base) + 0x00CU)
/** Target Raw Interrupt Status Register */
#define I2C_TRIS(i2c_base)		MMIO32((i2c_base) + 0x010U)
/** Target Masked Interrupt Status Register */
#define I2C_TMIS(i2c_base)		MMIO32((i2c_base) + 0x014U)
/** Target Interrupt Clear Register */
#define I2C_TICR(i2c_base)		MMIO32((i2c_base) + 0x018U)

/* --- I2C Controller registers -------------------------------------------- */

/** Controller Target Address Register */
#define I2C_CTA(i2c_base)		MMIO32((i2c_base) + 0x800U)
/** Controller Status Register (read) */
#define I2C_CSTA(i2c_base)		MMIO32((i2c_base) + 0x804U)
/** Controller Control Register (write) */
#define I2C_CCTL(i2c_base)		MMIO32((i2c_base) + 0x804U)
/** Controller Data Register */
#define I2C_CDR(i2c_base)		MMIO32((i2c_base) + 0x808U)
/** Controller Timer Period Register */
#define I2C_CTPR(i2c_base)		MMIO32((i2c_base) + 0x80CU)
/** Controller Interrupt Mask Register */
#define I2C_CIMR(i2c_base)		MMIO32((i2c_base) + 0x810U)
/** Controller Raw Interrupt Status Register */
#define I2C_CRIS(i2c_base)		MMIO32((i2c_base) + 0x814U)
/** Controller Masked Interrupt Status Register */
#define I2C_CMIS(i2c_base)		MMIO32((i2c_base) + 0x818U)
/** Controller Interrupt Clear Register */
#define I2C_CICR(i2c_base)		MMIO32((i2c_base) + 0x81CU)
/** Controller Configuration Register */
#define I2C_CCR(i2c_base)		MMIO32((i2c_base) + 0x820U)

/* --- I2C_TOAR fields ----------------------------------------------------- */

/** 7-bit target own address */
#define I2C_TOAR_OAR_MASK		0x0000007FU

/* --- I2C_TSTA fields ----------------------------------------------------- */

/** First byte received */
#define I2C_TSTA_FBR			BIT2
/** Transmit request (controller is reading from target) */
#define I2C_TSTA_TREQ			BIT1
/** Receive request (controller has written data to target) */
#define I2C_TSTA_RREQ			BIT0

/* --- I2C_TCTL fields ----------------------------------------------------- */

/** Device active (enable target operation) */
#define I2C_TCTL_DA			BIT0

/* --- I2C_TDR fields ------------------------------------------------------ */

#define I2C_TDR_DATA_MASK		0x000000FFU

/* --- Target interrupt flags (TIMR / TRIS / TMIS / TICR) ------------------ */

/** @defgroup i2c_target_int I2C target interrupt flags
 * @{*/
/** Stop condition detected */
#define I2C_TARGET_INT_STOP		BIT2
/** Start condition detected */
#define I2C_TARGET_INT_START		BIT1
/** Data received or requested */
#define I2C_TARGET_INT_DATA		BIT0
/** All target interrupt flags */
#define I2C_TARGET_INT_ALL		(I2C_TARGET_INT_STOP | \
					 I2C_TARGET_INT_START | \
					 I2C_TARGET_INT_DATA)
/**@}*/

/* --- Target action status values ----------------------------------------- */

/** @defgroup i2c_target_act I2C target action status
 * @{*/
#define I2C_TARGET_ACT_NONE		0x00000000U
#define I2C_TARGET_ACT_RREQ		I2C_TSTA_RREQ
#define I2C_TARGET_ACT_TREQ		I2C_TSTA_TREQ
#define I2C_TARGET_ACT_RREQ_FBR		(I2C_TSTA_RREQ | I2C_TSTA_FBR)
/**@}*/

/* --- I2C_CTA fields ------------------------------------------------------ */

/** 7-bit target address (bits [7:1]) */
#define I2C_CTA_SA_SHIFT		1U
#define I2C_CTA_SA_MASK			0x000000FEU
/** Receive/Send direction: 0 = transmit (write), 1 = receive (read) */
#define I2C_CTA_RS			BIT0

/* --- I2C_CSTA fields ----------------------------------------------------- */

/** I2C bus busy */
#define I2C_CSTA_BUSBSY			BIT6
/** Controller idle */
#define I2C_CSTA_IDLE			BIT5
/** Arbitration lost */
#define I2C_CSTA_ARBLST			BIT4
/** Data not acknowledged */
#define I2C_CSTA_DATACKN		BIT3
/** Address not acknowledged */
#define I2C_CSTA_ADRACKN		BIT2
/** Error occurred on last operation */
#define I2C_CSTA_ERR			BIT1
/** Controller busy */
#define I2C_CSTA_BUSY			BIT0

/* --- I2C_CCTL fields ----------------------------------------------------- */

/** Acknowledge data byte */
#define I2C_CCTL_ACK			BIT3
/** Generate STOP condition */
#define I2C_CCTL_STOP			BIT2
/** Generate START / repeated START condition */
#define I2C_CCTL_START			BIT1
/** Enable controller operation */
#define I2C_CCTL_RUN			BIT0

/* --- Controller commands ------------------------------------------------- */

/** @defgroup i2c_controller_cmd I2C controller commands
 * @{*/
#define I2C_CMD_SINGLE_SEND		(I2C_CCTL_STOP | I2C_CCTL_START | \
					 I2C_CCTL_RUN)
#define I2C_CMD_SINGLE_RECEIVE		(I2C_CCTL_STOP | I2C_CCTL_START | \
					 I2C_CCTL_RUN)
#define I2C_CMD_BURST_SEND_START	(I2C_CCTL_START | I2C_CCTL_RUN)
#define I2C_CMD_BURST_SEND_CONT		I2C_CCTL_RUN
#define I2C_CMD_BURST_SEND_FINISH	(I2C_CCTL_STOP | I2C_CCTL_RUN)
#define I2C_CMD_BURST_SEND_ERROR_STOP	I2C_CCTL_STOP
#define I2C_CMD_BURST_RECEIVE_START	(I2C_CCTL_ACK | I2C_CCTL_START | \
					 I2C_CCTL_RUN)
#define I2C_CMD_BURST_RECEIVE_CONT	(I2C_CCTL_ACK | I2C_CCTL_RUN)
#define I2C_CMD_BURST_RECEIVE_FINISH	(I2C_CCTL_STOP | I2C_CCTL_RUN)
#define I2C_CMD_BURST_RECEIVE_ERROR_STOP I2C_CCTL_STOP
/**@}*/

/* --- Controller error flags ---------------------------------------------- */

/** @defgroup i2c_controller_err I2C controller error flags
 * @{*/
#define I2C_ERR_NONE			0x00000000U
#define I2C_ERR_ADDR_ACK		I2C_CSTA_ADRACKN
#define I2C_ERR_DATA_ACK		I2C_CSTA_DATACKN
#define I2C_ERR_ARB_LOST		I2C_CSTA_ARBLST
/**@}*/

/* --- I2C_CDR fields ------------------------------------------------------ */

#define I2C_CDR_DATA_MASK		0x000000FFU

/* --- I2C_CTPR fields ----------------------------------------------------- */

/** Must be 0 (reserved bit 7) */
#define I2C_CTPR_TPR_7			BIT7
/** SCL clock period divider (0..127) */
#define I2C_CTPR_TPR_MASK		0x0000007FU

/* --- I2C_CIMR / CRIS / CMIS / CICR fields -------------------------------- */

#define I2C_CIMR_IM			BIT0
#define I2C_CRIS_RIS			BIT0
#define I2C_CMIS_MIS			BIT0
#define I2C_CICR_IC			BIT0

/* --- I2C_CCR fields ------------------------------------------------------ */

/** Target function enable */
#define I2C_CCR_TFE			BIT5
/** Controller function enable */
#define I2C_CCR_CFE			BIT4
/** Internal loopback mode */
#define I2C_CCR_LPBK			BIT0

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void i2c_controller_enable(uint32_t i2c);
void i2c_controller_disable(uint32_t i2c);
void i2c_controller_set_clock(uint32_t i2c, uint32_t clk_hz, uint32_t scl_hz);
void i2c_controller_init(uint32_t i2c, bool fast);
void i2c_controller_set_target_addr(uint32_t i2c, uint8_t target_addr,
				    bool receive);
void i2c_controller_command(uint32_t i2c, uint32_t cmd);
bool i2c_controller_busy(uint32_t i2c);
bool i2c_controller_bus_busy(uint32_t i2c);
uint32_t i2c_controller_get_error(uint32_t i2c);
void i2c_controller_put_data(uint32_t i2c, uint8_t data);
uint8_t i2c_controller_get_data(uint32_t i2c);

void i2c_controller_enable_interrupt(uint32_t i2c);
void i2c_controller_disable_interrupt(uint32_t i2c);
void i2c_controller_clear_interrupt(uint32_t i2c);
bool i2c_controller_get_interrupt_status(uint32_t i2c, bool masked);

void i2c_enable_loopback(uint32_t i2c);
void i2c_disable_loopback(uint32_t i2c);

void i2c_target_enable(uint32_t i2c);
void i2c_target_disable(uint32_t i2c);
void i2c_target_init(uint32_t i2c, uint8_t own_addr);
void i2c_target_set_address(uint32_t i2c, uint8_t own_addr);
uint32_t i2c_target_get_status(uint32_t i2c);
void i2c_target_put_data(uint32_t i2c, uint8_t data);
uint8_t i2c_target_get_data(uint32_t i2c);

void i2c_target_enable_interrupts(uint32_t i2c, uint32_t mask);
void i2c_target_disable_interrupts(uint32_t i2c, uint32_t mask);
void i2c_target_clear_interrupts(uint32_t i2c, uint32_t mask);
uint32_t i2c_target_get_interrupt_status(uint32_t i2c, bool masked);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_I2C_H */
