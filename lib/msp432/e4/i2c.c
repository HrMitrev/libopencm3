/** @defgroup i2c_file Inter-Integrated Circuit (I2C)
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx I2C Driver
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

#include <libopencm3/msp432/e4/i2c.h>

void i2c_master_init(uint32_t i2c, uint32_t sysclk_hz, bool fast_mode)
{
	uint32_t scl_hz = fast_mode ? 400000U : 100000U;
	uint32_t tpr = ((sysclk_hz + (20U * scl_hz) - 1U) / (20U * scl_hz));

	if (tpr > 0U) {
		tpr -= 1U;
	}
	if (tpr > I2C_MTPR_TPR_MASK) {
		tpr = I2C_MTPR_TPR_MASK;
	}

	i2c_master_enable(i2c);
	I2C_MTPR(i2c) = tpr;
}

void i2c_master_enable(uint32_t i2c)
{
	I2C_MCR(i2c) |= I2C_MCR_MFE;
}

void i2c_master_disable(uint32_t i2c)
{
	I2C_MCR(i2c) &= ~I2C_MCR_MFE;
}

void i2c_master_set_slave_addr(uint32_t i2c, uint8_t addr7, bool read)
{
	I2C_MSA(i2c) = ((uint32_t)addr7 << 1U) | (read ? I2C_MSA_RS : 0U);
}

void i2c_master_put_data(uint32_t i2c, uint8_t data)
{
	I2C_MDR(i2c) = data;
}

uint8_t i2c_master_get_data(uint32_t i2c)
{
	return (uint8_t)(I2C_MDR(i2c) & 0xFFU);
}

void i2c_master_control(uint32_t i2c, uint32_t cmd)
{
	I2C_MCS(i2c) = cmd;
}

bool i2c_master_busy(uint32_t i2c)
{
	return (I2C_MCS(i2c) & I2C_MCS_BUSY) != 0U;
}

bool i2c_master_bus_busy(uint32_t i2c)
{
	return (I2C_MCS(i2c) & I2C_MCS_BUSBSY) != 0U;
}

uint32_t i2c_master_err(uint32_t i2c)
{
	uint32_t mcs = I2C_MCS(i2c);

	if ((mcs & I2C_MCS_BUSY) != 0U) {
		return 0U;
	}

	return mcs & (I2C_MCS_ERROR | I2C_MCS_ADRACK | I2C_MCS_DATACK |
		      I2C_MCS_ARBLST | I2C_MCS_CLKTO);
}

static int32_t i2c_wait_done(uint32_t i2c)
{
	while (i2c_master_busy(i2c)) {
	}

	if ((I2C_MCS(i2c) & (I2C_MCS_ERROR | I2C_MCS_ARBLST | I2C_MCS_CLKTO)) != 0U) {
		return -1;
	}

	return 0;
}

int32_t i2c_master_transfer(uint32_t i2c, uint8_t addr7,
			    const uint8_t *w, size_t wn,
			    uint8_t *r, size_t rn)
{
	size_t i;

	if (wn > 0U) {
		i2c_master_set_slave_addr(i2c, addr7, false);
		for (i = 0U; i < wn; i++) {
			uint32_t cmd = I2C_MCS_RUN;

			i2c_master_put_data(i2c, w[i]);
			if (i == 0U) {
				cmd |= I2C_MCS_START;
			}
			if ((i == (wn - 1U)) && (rn == 0U)) {
				cmd |= I2C_MCS_STOP;
			}
			i2c_master_control(i2c, cmd);
			if (i2c_wait_done(i2c) != 0) {
				i2c_master_control(i2c, I2C_MCS_STOP);
				return -1;
			}
		}
	}

	if (rn > 0U) {
		i2c_master_set_slave_addr(i2c, addr7, true);
		for (i = 0U; i < rn; i++) {
			uint32_t cmd = I2C_MCS_RUN;

			if (i == 0U) {
				cmd |= I2C_MCS_START;
			}
			if (i < (rn - 1U)) {
				cmd |= I2C_MCS_ACK;
			} else {
				cmd |= I2C_MCS_STOP;
			}
			i2c_master_control(i2c, cmd);
			if (i2c_wait_done(i2c) != 0) {
				i2c_master_control(i2c, I2C_MCS_STOP);
				return -1;
			}
			r[i] = i2c_master_get_data(i2c);
		}
	}

	return 0;
}

void i2c_master_enable_interrupts(uint32_t i2c, uint32_t ints)
{
	I2C_MIMR(i2c) |= ints;
}

void i2c_master_disable_interrupts(uint32_t i2c, uint32_t ints)
{
	I2C_MIMR(i2c) &= ~ints;
}

uint32_t i2c_master_get_interrupt_status(uint32_t i2c, bool masked)
{
	return masked ? I2C_MMIS(i2c) : I2C_MRIS(i2c);
}

void i2c_master_clear_interrupt_flags(uint32_t i2c, uint32_t ints)
{
	I2C_MICR(i2c) = ints;
}
