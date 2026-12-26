/** @defgroup eeprom_file Internal EEPROM
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx Internal EEPROM Driver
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

#include <libopencm3/msp432/e4/eeprom.h>
#include <libopencm3/msp432/e4/systemcontrol.h>

static void eeprom_wait_done(void)
{
	while ((EEPROM_EEDONE & EEPROM_EEDONE_WORKING) != 0U) {
	}
}

int32_t eeprom_init(void)
{
	sysctl_delay(2U);
	eeprom_wait_done();

	if ((EEPROM_EESUPP & (EEPROM_EESUPP_PRETRY | EEPROM_EESUPP_ERETRY)) != 0U) {
		return -1;
	}

	sysctl_periph_reset_pulse(PERIPH_EEPROM);
	sysctl_delay(2U);
	while (!sysctl_periph_is_ready(PERIPH_EEPROM)) {
	}
	eeprom_wait_done();

	if ((EEPROM_EESUPP & (EEPROM_EESUPP_PRETRY | EEPROM_EESUPP_ERETRY)) != 0U) {
		return -1;
	}

	return 0;
}

uint32_t eeprom_get_size(void)
{
	return (EEPROM_EESIZE & 0xFFFFU) * 4U;
}

uint32_t eeprom_get_block_count(void)
{
	return (EEPROM_EESIZE >> 16U) & 0x07FFU;
}

void eeprom_read(uint32_t *dst, uint32_t addr, size_t word_count)
{
	uint32_t block = addr >> 6U;
	uint32_t offset = (addr >> 2U) & 0x0FU;

	EEPROM_EEBLOCK = block;
	EEPROM_EEOFFSET = offset;

	while (word_count > 0U) {
		*dst++ = EEPROM_EERDWRINC;
		word_count--;
		if ((word_count > 0U) && (EEPROM_EEOFFSET == 0U)) {
			EEPROM_EEBLOCK = ++block;
		}
	}
}

int32_t eeprom_program(const uint32_t *src, uint32_t addr, size_t word_count)
{
	uint32_t block = addr >> 6U;
	uint32_t offset = (addr >> 2U) & 0x0FU;

	eeprom_wait_done();
	EEPROM_EEBLOCK = block;
	EEPROM_EEOFFSET = offset;

	while (word_count > 0U) {
		EEPROM_EERDWRINC = *src++;
		sysctl_delay(2U);
		eeprom_wait_done();

		if ((EEPROM_EEDONE & EEPROM_EEDONE_NOPERM) != 0U) {
			return -1;
		}

		word_count--;
		if ((word_count > 0U) && (EEPROM_EEOFFSET == 0U)) {
			EEPROM_EEBLOCK = ++block;
		}
	}

	return 0;
}
