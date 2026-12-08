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

/** @brief Enable peripheral clock(s) in CLKCTL.
 *
 * @param[in] periph Bitmask of @ref clkctl_periph clocks to enable.
 */
void clkctl_periph_clock_enable(uint32_t periph)
{
	CLKCTL_CLKENSET0 = periph;
}

/** @brief Disable peripheral clock(s) in CLKCTL.
 *
 * @param[in] periph Bitmask of @ref clkctl_periph clocks to disable.
 */
void clkctl_periph_clock_disable(uint32_t periph)
{
	CLKCTL_CLKENCLR0 = periph;
}

/** @brief Check whether peripheral clock(s) are enabled in CLKCTL.
 *
 * @param[in] periph Bitmask of @ref clkctl_periph clocks to test.
 * @returns True if all bits in @p periph are currently enabled.
 */
bool clkctl_periph_clock_is_enabled(uint32_t periph)
{
	return (CLKCTL_CLKCFG0 & periph) == periph;
}

/**@}*/
