/** @defgroup flash_file Flash Controller
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx Flash Controller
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

#include <libopencm3/msp432/e4/flash.h>

/** @brief Return total on-chip flash size in bytes. */
uint32_t flash_get_size(void)
{
	return 2048U * ((FLASH_PP & FLASH_PP_SIZE_MASK) + 1U);
}

/** @brief Return single erasable flash sector size in bytes. */
uint32_t flash_get_sector_size(void)
{
	uint32_t mainss = (FLASH_PP & FLASH_PP_MAINSS_MASK) >>
		FLASH_PP_MAINSS_SHIFT;

	return 1U << (10U + mainss);
}

/** @brief Return total internal SRAM size in bytes. */
uint32_t flash_get_sram_size(void)
{
	return (FLASH_SSIZE + 1U) * 256U;
}

/** @brief Erase a 16 KiB flash sector.
 *
 * @param[in] address Sector-aligned byte address in main flash.
 * @returns 0 on success, -1 on access/voltage/erase error.
 */
int32_t flash_erase_sector(uint32_t address)
{
	const uint32_t err_mask = FLASH_INT_ACCESS | FLASH_INT_VOLT |
		FLASH_INT_ERVER;

	FLASH_FCMISC = err_mask;
	FLASH_FMA = address;
	FLASH_FMC = FLASH_FMC_WRKEY | FLASH_FMC_ERASE;

	while ((FLASH_FMC & FLASH_FMC_ERASE) != 0U) {
	}

	if ((FLASH_FCRIS & err_mask) != 0U) {
		return -1;
	}

	return 0;
}

/** @brief Mass-erase the entire main flash array.
 *
 * @returns 0 on success, -1 on error.
 */
int32_t flash_mass_erase(void)
{
	const uint32_t err_mask = FLASH_INT_ACCESS | FLASH_INT_VOLT |
		FLASH_INT_ERVER;

	FLASH_FCMISC = err_mask;
	FLASH_FMC = FLASH_FMC_WRKEY | FLASH_FMC_MERASE;

	while ((FLASH_FMC & FLASH_FMC_MERASE) != 0U) {
	}

	if ((FLASH_FCRIS & err_mask) != 0U) {
		return -1;
	}

	return 0;
}

/** @brief Program a single 32-bit word into flash.
 *
 * @param[in] address Word-aligned flash byte address.
 * @param[in] data    32-bit word to write.
 * @returns 0 on success, -1 on error.
 */
int32_t flash_program_word(uint32_t address, uint32_t data)
{
	const uint32_t err_mask = FLASH_INT_ACCESS | FLASH_INT_VOLT |
		FLASH_INT_INVD | FLASH_INT_PROGVER;

	FLASH_FCMISC = err_mask;
	FLASH_FMA = address;
	FLASH_FMD = data;
	FLASH_FMC = FLASH_FMC_WRKEY | FLASH_FMC_WRITE;

	while ((FLASH_FMC & FLASH_FMC_WRITE) != 0U) {
	}

	if ((FLASH_FCRIS & err_mask) != 0U) {
		return -1;
	}

	return 0;
}

/** @brief Program a buffer of 32-bit words using the 32-word write buffer.
 *
 * @param[in] address    Word-aligned flash byte address.
 * @param[in] data       Source word buffer.
 * @param[in] word_count Number of 32-bit words to program.
 * @returns 0 on success, -1 on error.
 */
int32_t flash_program(uint32_t address, const uint32_t *data,
		      uint32_t word_count)
{
	const uint32_t err_mask = FLASH_INT_ACCESS | FLASH_INT_VOLT |
		FLASH_INT_INVD | FLASH_INT_PROGVER;

	FLASH_FCMISC = err_mask;

	while (word_count > 0U) {
		FLASH_FMA = address & ~0x7FU;

		while ((((address & 0x7CU) != 0U) || (FLASH_FWBVAL == 0U)) &&
		       (word_count > 0U)) {
			uint32_t idx = (address & 0x7CU) >> 2U;

			FLASH_FWBN(idx) = *data++;
			address += 4U;
			word_count--;
		}

		FLASH_FMC2 = FLASH_FMC2_WRKEY | FLASH_FMC2_WRBUF;
		while ((FLASH_FMC2 & FLASH_FMC2_WRBUF) != 0U) {
		}
	}

	if ((FLASH_FCRIS & err_mask) != 0U) {
		return -1;
	}

	return 0;
}

void flash_enable_interrupts(uint32_t ints)
{
	FLASH_FCIM |= ints;
}

void flash_disable_interrupts(uint32_t ints)
{
	FLASH_FCIM &= ~ints;
}

uint32_t flash_get_interrupt_status(bool masked)
{
	return masked ? FLASH_FCMISC : FLASH_FCRIS;
}

void flash_clear_interrupt_flags(uint32_t ints)
{
	FLASH_FCMISC = ints;
}
