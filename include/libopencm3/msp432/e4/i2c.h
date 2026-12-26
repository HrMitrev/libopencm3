/** @defgroup i2c_defines Inter-Integrated Circuit (I2C) Defines
 *
 * @ingroup MSP432E4xx_defines
 *
 * @brief Defined Constants and Types for the MSP432E4xx I2C Peripheral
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

#ifndef LIBOPENCM3_MSP432_E4_I2C_H
#define LIBOPENCM3_MSP432_E4_I2C_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/msp432/e4/memorymap.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* --- Convenience Base Macros --------------------------------------------- */

#define I2C0			I2C0_BASE
#define I2C1			I2C1_BASE
#define I2C2			I2C2_BASE
#define I2C3			I2C3_BASE
#define I2C4			I2C4_BASE
#define I2C5			I2C5_BASE
#define I2C6			I2C6_BASE
#define I2C7			I2C7_BASE
#define I2C8			I2C8_BASE
#define I2C9			I2C9_BASE

/* --- I2C Master Registers ------------------------------------------------ */

#define I2C_MSA(i2c)		MMIO32((i2c) + 0x000U)
#define I2C_MCS(i2c)		MMIO32((i2c) + 0x004U)
#define I2C_MDR(i2c)		MMIO32((i2c) + 0x008U)
#define I2C_MTPR(i2c)		MMIO32((i2c) + 0x00CU)
#define I2C_MIMR(i2c)		MMIO32((i2c) + 0x010U)
#define I2C_MRIS(i2c)		MMIO32((i2c) + 0x014U)
#define I2C_MMIS(i2c)		MMIO32((i2c) + 0x018U)
#define I2C_MICR(i2c)		MMIO32((i2c) + 0x01CU)
#define I2C_MCR(i2c)		MMIO32((i2c) + 0x020U)
#define I2C_MCLKOCNT(i2c)	MMIO32((i2c) + 0x024U)
#define I2C_MBMON(i2c)		MMIO32((i2c) + 0x02CU)
#define I2C_MBLEN(i2c)		MMIO32((i2c) + 0x030U)
#define I2C_MBCNT(i2c)		MMIO32((i2c) + 0x034U)

/* --- I2C Slave Registers ------------------------------------------------- */

#define I2C_SOAR(i2c)		MMIO32((i2c) + 0x800U)
#define I2C_SCSR(i2c)		MMIO32((i2c) + 0x804U)
#define I2C_SDR(i2c)		MMIO32((i2c) + 0x808U)
#define I2C_SIMR(i2c)		MMIO32((i2c) + 0x80CU)
#define I2C_SRIS(i2c)		MMIO32((i2c) + 0x810U)
#define I2C_SMIS(i2c)		MMIO32((i2c) + 0x814U)
#define I2C_SICR(i2c)		MMIO32((i2c) + 0x818U)
#define I2C_SOAR2(i2c)		MMIO32((i2c) + 0x81CU)
#define I2C_SACKCTL(i2c)	MMIO32((i2c) + 0x820U)

/* --- I2C FIFO & Properties Registers ------------------------------------- */

#define I2C_FIFODATA(i2c)	MMIO32((i2c) + 0xF00U)
#define I2C_FIFOCTL(i2c)	MMIO32((i2c) + 0xF04U)
#define I2C_FIFOSTATUS(i2c)	MMIO32((i2c) + 0xF08U)
#define I2C_PP(i2c)		MMIO32((i2c) + 0xFC0U)
#define I2C_PC(i2c)		MMIO32((i2c) + 0xFC4U)

/* --- I2C_MSA Values ------------------------------------------------------ */

#define I2C_MSA_RS		(1U << 0U)

/* --- I2C_MCS Read (Status) & Write (Command) Values ---------------------- */

#define I2C_MCS_BUSY		(1U << 0U)
#define I2C_MCS_ERROR		(1U << 1U)
#define I2C_MCS_ADRACK		(1U << 2U)
#define I2C_MCS_DATACK		(1U << 3U)
#define I2C_MCS_ARBLST		(1U << 4U)
#define I2C_MCS_IDLE		(1U << 5U)
#define I2C_MCS_BUSBSY		(1U << 6U)
#define I2C_MCS_CLKTO		(1U << 7U)

#define I2C_MCS_RUN		(1U << 0U)
#define I2C_MCS_START		(1U << 1U)
#define I2C_MCS_STOP		(1U << 2U)
#define I2C_MCS_ACK		(1U << 3U)
#define I2C_MCS_HS		(1U << 4U)

/* --- I2C_MCR Values ------------------------------------------------------ */

#define I2C_MCR_LPBK		(1U << 0U)
#define I2C_MCR_MFE		(1U << 4U)
#define I2C_MCR_SFE		(1U << 5U)

/* --- I2C_MTPR Values ----------------------------------------------------- */

#define I2C_MTPR_HS		(1U << 7U)
#define I2C_MTPR_TPR_MASK	0x0000007FU

BEGIN_DECLS

void i2c_master_init(uint32_t i2c, uint32_t sysclk_hz, bool fast_mode);
void i2c_master_enable(uint32_t i2c);
void i2c_master_disable(uint32_t i2c);
void i2c_master_set_slave_addr(uint32_t i2c, uint8_t addr7, bool read);
void i2c_master_put_data(uint32_t i2c, uint8_t data);
uint8_t i2c_master_get_data(uint32_t i2c);
void i2c_master_control(uint32_t i2c, uint32_t cmd);
bool i2c_master_busy(uint32_t i2c);
bool i2c_master_bus_busy(uint32_t i2c);
uint32_t i2c_master_err(uint32_t i2c);

int32_t i2c_master_transfer(uint32_t i2c, uint8_t addr7,
			    const uint8_t *w, size_t wn,
			    uint8_t *r, size_t rn);

void i2c_master_enable_interrupts(uint32_t i2c, uint32_t ints);
void i2c_master_disable_interrupts(uint32_t i2c, uint32_t ints);
uint32_t i2c_master_get_interrupt_status(uint32_t i2c, bool masked);
void i2c_master_clear_interrupt_flags(uint32_t i2c, uint32_t ints);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_MSP432_E4_I2C_H */
