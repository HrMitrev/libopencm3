/** @defgroup clkctl_file CLKCTL peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Peripheral Clock Controller (CLKCTL)</b>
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

/** @brief Enable a peripheral clock in CLKCTL.
 *
 * @param[in] periph Peripheral identifier (@ref clkctl_periph).
 */
void clkctl_periph_clock_enable(enum clkctl_periph periph)
{
	CLKCTL_CLKENSET0 = (uint32_t)periph;
}

/** @brief Disable a peripheral clock in CLKCTL.
 *
 * @param[in] periph Peripheral identifier (@ref clkctl_periph).
 */
void clkctl_periph_clock_disable(enum clkctl_periph periph)
{
	CLKCTL_CLKENCLR0 = (uint32_t)periph;
}

/** @brief Check whether a peripheral clock is enabled in CLKCTL.
 *
 * @param[in] periph Peripheral identifier (@ref clkctl_periph).
 * @returns True if the clock is currently enabled.
 */
bool clkctl_periph_clock_is_enabled(enum clkctl_periph periph)
{
	return (CLKCTL_CLKCFG0 & (uint32_t)periph) != 0U;
}

/** @brief Configure whether the flash LDO powers down during CPU IDLE (WFI).
 *
 * @param[in] enable True to allow flash LDO power-down in IDLE, false to keep
 *            it powered on.
 */
void clkctl_set_flash_ldo_off_in_idle(bool enable)
{
	CLKCTL_IDLECFG = enable ? CLKCTL_IDLECFG_MODE : 0U;
}

/**@}*/
