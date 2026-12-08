/** @defgroup pmctl_file PMCTL peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Power Management Controller</b>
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

#include <libopencm3/cm3/cortex.h>
#include <libopencm3/cc23xx/pmctl.h>

/** @brief Read the raw reset status register (PMCTL_RSTSTA). */
uint32_t pmctl_get_reset_reason(void)
{
	return PMCTL_RSTSTA;
}

/** @brief Trigger an immediate system reset (does not return). */
void pmctl_reset_system(void)
{
	cm_disable_interrupts();
	PMCTL_RSTCTL |= PMCTL_RSTCTL_SYSRST;
	while (true) {
	}
}

/** @brief Read the ROM boot status flag byte (PMCTL_BOOTSTA). */
uint32_t pmctl_get_boot_status(void)
{
	return (PMCTL_BOOTSTA >> PMCTL_BOOTSTA_FLAG_SHIFT) &
	       PMCTL_BOOTSTA_FLAG_MASK;
}

/** @brief Select the VDDR voltage regulator (DCDC or GLDO).
 *
 * @param[in] regulator @ref PMCTL_VDDRCTL_SELECT_DCDC or
 *            @ref PMCTL_VDDRCTL_SELECT_GLDO.
 */
void pmctl_set_vddr_regulator(uint32_t regulator)
{
	uint32_t reg32 = PMCTL_VDDRCTL & ~PMCTL_VDDRCTL_SELECT;
	PMCTL_VDDRCTL = reg32 | (regulator & PMCTL_VDDRCTL_SELECT);
}

/** @brief Read the currently selected VDDR voltage regulator. */
uint32_t pmctl_get_vddr_regulator(void)
{
	return PMCTL_VDDRCTL & PMCTL_VDDRCTL_SELECT;
}

/**@}*/
