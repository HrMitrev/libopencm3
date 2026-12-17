/** @defgroup clkctl_file CLKCTL peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Clock Controller (CLKCTL)</b>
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

#include <libopencm3/cc23xx/clkctl.h>

/** @brief Enable one or more peripheral clocks in CLKCTL.
 *
 * @param[in] periph Bitwise OR of @ref clkctl_periphs flags.
 */
void clkctl_periph_clock_enable(uint32_t periph)
{
	CLKCTL_CLKENSET0 = periph;
}

/** @brief Disable one or more peripheral clocks in CLKCTL.
 *
 * @param[in] periph Bitwise OR of @ref clkctl_periphs flags.
 */
void clkctl_periph_clock_disable(uint32_t periph)
{
	CLKCTL_CLKENCLR0 = periph;
}

/** @brief Check whether all specified peripheral clocks are enabled.
 *
 * @param[in] periph Bitwise OR of @ref clkctl_periphs flags.
 * @returns True if @p periph is non-zero and every requested clock bit is set
 *          in @ref CLKCTL_CLKCFG0.
 */
bool clkctl_periph_clock_is_enabled(uint32_t periph)
{
	return (periph != 0U) && ((CLKCTL_CLKCFG0 & periph) == periph);
}

/** @brief Wait until all specified peripheral clocks read back enabled.
 *
 * Polls @ref CLKCTL_CLKCFG0 until every bit in @p periph is set. Returns
 * immediately if @p periph is zero.
 *
 * @param[in] periph Bitwise OR of @ref clkctl_periphs flags.
 */
void clkctl_periph_clock_wait_enabled(uint32_t periph)
{
	while ((CLKCTL_CLKCFG0 & periph) != periph) {
		continue;
	}
}

/** @brief Read the bitmask of currently enabled peripheral clocks.
 *
 * @returns Raw @ref CLKCTL_CLKCFG0 register value.
 */
uint32_t clkctl_get_enabled_clocks(void)
{
	return CLKCTL_CLKCFG0;
}

/** @brief Check whether all specified peripherals are available on the device.
 *
 * @param[in] periph Bitwise OR of @ref clkctl_periphs flags.
 * @returns True if @p periph is non-zero and every requested IP bit is set in
 *          @ref CLKCTL_DESCEX0.
 */
bool clkctl_periph_is_available(uint32_t periph)
{
	return (periph != 0U) && ((CLKCTL_DESCEX0 & periph) == periph);
}

/** @brief Configure the flash LDO to turn off in SLEEP/IDLE mode.
 *
 * Reduces SLEEP/IDLE current at the expense of longer wake-up latency.
 * Software must ensure DMA never accesses flash/NVM while in IDLE.
 */
void clkctl_enable_flash_ldo_off_in_idle(void)
{
	CLKCTL_IDLECFG = CLKCTL_IDLECFG_MODE_LDO_OFF;
}

/** @brief Keep the flash LDO enabled in SLEEP/IDLE mode.
 *
 * Provides faster wake-up latency from SLEEP/IDLE mode.
 */
void clkctl_disable_flash_ldo_off_in_idle(void)
{
	CLKCTL_IDLECFG = CLKCTL_IDLECFG_MODE_LDO_ON;
}

/**@}*/
