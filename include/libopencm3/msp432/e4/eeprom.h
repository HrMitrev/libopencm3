/** @defgroup eeprom_defines Internal EEPROM Defines
 *
 * @ingroup MSP432E4xx_defines
 *
 * @brief Defined Constants and Types for the MSP432E4xx Internal EEPROM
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

#ifndef LIBOPENCM3_MSP432_E4_EEPROM_H
#define LIBOPENCM3_MSP432_E4_EEPROM_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/msp432/e4/memorymap.h>
#include <stddef.h>
#include <stdint.h>

#define EEPROM_EESIZE		MMIO32(EEPROM_BASE + 0x000U)
#define EEPROM_EEBLOCK		MMIO32(EEPROM_BASE + 0x004U)
#define EEPROM_EEOFFSET		MMIO32(EEPROM_BASE + 0x008U)
#define EEPROM_EERDWR		MMIO32(EEPROM_BASE + 0x010U)
#define EEPROM_EERDWRINC	MMIO32(EEPROM_BASE + 0x014U)
#define EEPROM_EEDONE		MMIO32(EEPROM_BASE + 0x018U)
#define EEPROM_EESUPP		MMIO32(EEPROM_BASE + 0x01CU)
#define EEPROM_EEUNLOCK		MMIO32(EEPROM_BASE + 0x020U)
#define EEPROM_EEPROT		MMIO32(EEPROM_BASE + 0x030U)
#define EEPROM_EEINT		MMIO32(EEPROM_BASE + 0x040U)
#define EEPROM_EEDBGME		MMIO32(EEPROM_BASE + 0x080U)
#define EEPROM_PP		MMIO32(EEPROM_BASE + 0xFC0U)

#define EEPROM_EEDONE_WORKING	(1U << 0U)
#define EEPROM_EEDONE_WKERASE	(1U << 2U)
#define EEPROM_EEDONE_WKCOPY	(1U << 3U)
#define EEPROM_EEDONE_NOPERM	(1U << 4U)
#define EEPROM_EEDONE_WRBUSY	(1U << 5U)

#define EEPROM_EESUPP_ERETRY	(1U << 2U)
#define EEPROM_EESUPP_PRETRY	(1U << 3U)

BEGIN_DECLS

int32_t eeprom_init(void);
uint32_t eeprom_get_size(void);
uint32_t eeprom_get_block_count(void);
void eeprom_read(uint32_t *dst, uint32_t addr, size_t word_count);
int32_t eeprom_program(const uint32_t *src, uint32_t addr, size_t word_count);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_MSP432_E4_EEPROM_H */
