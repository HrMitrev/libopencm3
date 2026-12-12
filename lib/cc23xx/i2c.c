/** @defgroup i2c_file I2C peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Inter-Integrated Circuit (I2C)</b>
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

#include <libopencm3/cc23xx/i2c.h>

/** @brief Enable the I2C controller block (CCR.CFE and CCTL.RUN).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 */
void i2c_controller_enable(uint32_t i2c)
{
	I2C_CCR(i2c) |= I2C_CCR_CFE;
	I2C_CCTL(i2c) = I2C_CCTL_RUN;
}

/** @brief Disable the I2C controller block.
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 */
void i2c_controller_disable(uint32_t i2c)
{
	I2C_CCTL(i2c) = 0U;
	I2C_CCR(i2c) &= ~I2C_CCR_CFE;
}

/** @brief Configure the I2C controller SCL clock divider (CTPR).
 *
 * Computes the smallest timer period @c TPR such that the resulting SCL
 * frequency @c clk_hz / (20 * (TPR + 1)) does not exceed @p scl_hz.
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @param[in] clk_hz I2C peripheral clock frequency in Hz.
 * @param[in] scl_hz Desired SCL frequency in Hz (non-zero).
 */
void i2c_controller_set_clock(uint32_t i2c, uint32_t clk_hz, uint32_t scl_hz)
{
	uint32_t denom;
	uint32_t tpr;

	if (scl_hz == 0U) {
		return;
	}

	denom = 20U * scl_hz;
	tpr = (clk_hz + denom - 1U) / denom;
	if (tpr > 0U) {
		tpr -= 1U;
	}
	if (tpr > I2C_CTPR_TPR_MASK) {
		tpr = I2C_CTPR_TPR_MASK;
	}

	I2C_CTPR(i2c) = tpr;
}

/** @brief Enable and initialize the I2C controller for 100 kHz or 400 kHz.
 *
 * Uses the default 48 MHz CC23xx peripheral clock (@ref I2C_CLK_HZ).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @param[in] fast True for 400 kHz Fast mode, false for 100 kHz Standard mode.
 */
void i2c_controller_init(uint32_t i2c, bool fast)
{
	uint32_t scl_hz = fast ? I2C_SCL_FAST_HZ : I2C_SCL_STANDARD_HZ;

	i2c_controller_enable(i2c);
	i2c_controller_set_clock(i2c, I2C_CLK_HZ, scl_hz);
}

/** @brief Set the 7-bit target address and transfer direction (CTA).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @param[in] target_addr 7-bit I2C target address (0x00..0x7F).
 * @param[in] receive True for read (receive), false for write (transmit).
 */
void i2c_controller_set_target_addr(uint32_t i2c, uint8_t target_addr,
				    bool receive)
{
	uint32_t reg32 = ((uint32_t)target_addr << I2C_CTA_SA_SHIFT) &
			 I2C_CTA_SA_MASK;

	if (receive) {
		reg32 |= I2C_CTA_RS;
	}
	I2C_CTA(i2c) = reg32;
}

/** @brief Issue a controller command (CCTL) with settle delay.
 *
 * Waits four CPU cycles after writing CCTL so CSTA.BUSY reflects the new
 * operation before callers poll status.
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @param[in] cmd Controller command (@ref i2c_controller_cmd).
 */
void i2c_controller_command(uint32_t i2c, uint32_t cmd)
{
	I2C_CCTL(i2c) = cmd & (I2C_CCTL_ACK | I2C_CCTL_STOP | I2C_CCTL_START |
			       I2C_CCTL_RUN);
	__asm__ volatile ("nop\n\tnop\n\tnop\n\tnop" : : : "memory");
}

/** @brief Check whether the I2C controller is busy (CSTA.BUSY).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @return True if controller is busy.
 */
bool i2c_controller_busy(uint32_t i2c)
{
	return (I2C_CSTA(i2c) & I2C_CSTA_BUSY) != 0U;
}

/** @brief Check whether the I2C bus is busy (CSTA.BUSBSY).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @return True if the bus is busy.
 */
bool i2c_controller_bus_busy(uint32_t i2c)
{
	return (I2C_CSTA(i2c) & I2C_CSTA_BUSBSY) != 0U;
}

/** @brief Read the error status of the last controller operation.
 *
 * Returns I2C_ERR_NONE while CSTA.BUSY is set (other status bits are invalid
 * during an active transfer).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @return Bitmask of @ref i2c_controller_err flags.
 */
uint32_t i2c_controller_get_error(uint32_t i2c)
{
	uint32_t sta = I2C_CSTA(i2c);

	if ((sta & I2C_CSTA_BUSY) != 0U) {
		return I2C_ERR_NONE;
	}
	if ((sta & (I2C_CSTA_ERR | I2C_CSTA_ARBLST)) != 0U) {
		return sta & (I2C_ERR_ARB_LOST | I2C_ERR_DATA_ACK |
			      I2C_ERR_ADDR_ACK);
	}
	return I2C_ERR_NONE;
}

/** @brief Write a byte to the controller data register (CDR).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @param[in] data Byte to transmit.
 */
void i2c_controller_put_data(uint32_t i2c, uint8_t data)
{
	I2C_CDR(i2c) = (uint32_t)data;
}

/** @brief Read a received byte from the controller data register (CDR).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @return Received byte.
 */
uint8_t i2c_controller_get_data(uint32_t i2c)
{
	return (uint8_t)(I2C_CDR(i2c) & I2C_CDR_DATA_MASK);
}

/** @brief Enable the I2C controller interrupt (CIMR.IM).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 */
void i2c_controller_enable_interrupt(uint32_t i2c)
{
	I2C_CIMR(i2c) = I2C_CIMR_IM;
}

/** @brief Disable the I2C controller interrupt (CIMR.IM).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 */
void i2c_controller_disable_interrupt(uint32_t i2c)
{
	I2C_CIMR(i2c) = 0U;
}

/** @brief Clear the I2C controller interrupt flag (CICR.IC).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 */
void i2c_controller_clear_interrupt(uint32_t i2c)
{
	I2C_CICR(i2c) = I2C_CICR_IC;
}

/** @brief Read the I2C controller interrupt status (CMIS or CRIS).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @param[in] masked True for masked status (CMIS), false for raw (CRIS).
 * @return True if the controller interrupt is active.
 */
bool i2c_controller_get_interrupt_status(uint32_t i2c, bool masked)
{
	if (masked) {
		return (I2C_CMIS(i2c) & I2C_CMIS_MIS) != 0U;
	}
	return (I2C_CRIS(i2c) & I2C_CRIS_RIS) != 0U;
}

/** @brief Enable internal loopback mode (CCR.LPBK).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 */
void i2c_enable_loopback(uint32_t i2c)
{
	I2C_CCR(i2c) |= I2C_CCR_LPBK;
}

/** @brief Disable internal loopback mode (CCR.LPBK).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 */
void i2c_disable_loopback(uint32_t i2c)
{
	I2C_CCR(i2c) &= ~I2C_CCR_LPBK;
}

/** @brief Enable the I2C target block (CCR.TFE and TCTL.DA).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 */
void i2c_target_enable(uint32_t i2c)
{
	I2C_CCR(i2c) |= I2C_CCR_TFE;
	I2C_TCTL(i2c) = I2C_TCTL_DA;
}

/** @brief Disable the I2C target block.
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 */
void i2c_target_disable(uint32_t i2c)
{
	I2C_TCTL(i2c) = 0U;
	I2C_CCR(i2c) &= ~I2C_CCR_TFE;
}

/** @brief Enable the I2C target block and configure its 7-bit own address.
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @param[in] own_addr 7-bit I2C target own address (0x00..0x7F).
 */
void i2c_target_init(uint32_t i2c, uint8_t own_addr)
{
	i2c_target_enable(i2c);
	I2C_TOAR(i2c) = (uint32_t)own_addr & I2C_TOAR_OAR_MASK;
}

/** @brief Set the 7-bit I2C target own address (TOAR).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @param[in] own_addr 7-bit I2C target own address (0x00..0x7F).
 */
void i2c_target_set_address(uint32_t i2c, uint8_t own_addr)
{
	I2C_TOAR(i2c) = (uint32_t)own_addr & I2C_TOAR_OAR_MASK;
}

/** @brief Read the I2C target action status register (TSTA).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @return Target status flags (@ref i2c_target_act).
 */
uint32_t i2c_target_get_status(uint32_t i2c)
{
	return I2C_TSTA(i2c) & (I2C_TSTA_FBR | I2C_TSTA_TREQ | I2C_TSTA_RREQ);
}

/** @brief Write a byte to the target data register (TDR).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @param[in] data Byte to transmit to the controller.
 */
void i2c_target_put_data(uint32_t i2c, uint8_t data)
{
	I2C_TDR(i2c) = (uint32_t)data;
}

/** @brief Read a received byte from the target data register (TDR).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @return Byte received from the controller.
 */
uint8_t i2c_target_get_data(uint32_t i2c)
{
	return (uint8_t)(I2C_TDR(i2c) & I2C_TDR_DATA_MASK);
}

/** @brief Enable one or more I2C target interrupt sources (TIMR).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @param[in] mask Bitmask of @ref i2c_target_int flags.
 */
void i2c_target_enable_interrupts(uint32_t i2c, uint32_t mask)
{
	I2C_TIMR(i2c) |= mask & I2C_TARGET_INT_ALL;
}

/** @brief Disable one or more I2C target interrupt sources (TIMR).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @param[in] mask Bitmask of @ref i2c_target_int flags.
 */
void i2c_target_disable_interrupts(uint32_t i2c, uint32_t mask)
{
	I2C_TIMR(i2c) &= ~(mask & I2C_TARGET_INT_ALL);
}

/** @brief Clear one or more I2C target interrupt flags (TICR).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @param[in] mask Bitmask of @ref i2c_target_int flags.
 */
void i2c_target_clear_interrupts(uint32_t i2c, uint32_t mask)
{
	I2C_TICR(i2c) = mask & I2C_TARGET_INT_ALL;
}

/** @brief Read I2C target interrupt status (TMIS or TRIS).
 *
 * @param[in] i2c I2C register base address (@ref i2c_reg_base).
 * @param[in] masked True for masked status (TMIS), false for raw (TRIS).
 * @return Active target interrupt flags (@ref i2c_target_int).
 */
uint32_t i2c_target_get_interrupt_status(uint32_t i2c, bool masked)
{
	if (masked) {
		return I2C_TMIS(i2c) & I2C_TARGET_INT_ALL;
	}
	return I2C_TRIS(i2c) & I2C_TARGET_INT_ALL;
}

/**@}*/
