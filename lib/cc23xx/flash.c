/** @defgroup flash_file FLASH peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Flash Controller and ROM HAPI Wrappers</b>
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

#include <libopencm3/cc23xx/flash.h>
#include <libopencm3/cc23xx/hapi.h>
#include <libopencm3/cc23xx/vims.h>

/** @brief Return the flash sector size in bytes from @ref FLASH_GBLINFO0. */
uint32_t flash_get_sector_size(void)
{
	return (FLASH_GBLINFO0 & FLASH_GBLINFO0_SECTORSIZE_MASK) >>
	       FLASH_GBLINFO0_SECTORSIZE_SHIFT;
}

/** @brief Return the total main flash bank size in bytes. */
uint32_t flash_get_size(void)
{
	uint32_t sectors = (FLASH_BANK0INFO0 & FLASH_BANK0INFO0_MAINSIZE_MASK) >>
			   FLASH_BANK0INFO0_MAINSIZE_SHIFT;

	return sectors * flash_get_sector_size();
}

/** @brief Check whether the flash state machine has completed its command.
 *
 * @returns True if @ref FLASH_STATCMD_CMDDONE is set, false while busy.
 */
bool flash_fsm_is_ready(void)
{
	return (FLASH_STATCMD & FLASH_STATCMD_CMDDONE) != 0U;
}

/** @brief Check whether the last completed flash command passed.
 *
 * @returns True if @ref FLASH_STATCMD_CMDPASS is set, false on error.
 */
bool flash_fsm_passed(void)
{
	return (FLASH_STATCMD & FLASH_STATCMD_CMDPASS) != 0U;
}

/** @brief Read the raw flash command status register (@ref FLASH_STATCMD). */
uint32_t flash_get_status(void)
{
	return FLASH_STATCMD;
}

/** @brief Erase a single flash sector via ROM HAPI.
 *
 * Disables and invalidates the VIMS instruction cache for the duration of the
 * ROM call and restores @ref VIMS_CCHCTRL on return.
 *
 * Callers must disable any interrupts whose handlers reside in flash while
 * the erase executes.
 *
 * @param[in] sector_addr Start address of the flash sector to erase.
 * @returns @ref FLASH_STATUS_SUCCESS (0) or an error code from
 *          @ref flash_status.
 */
uint32_t flash_erase_sector(uint32_t sector_addr)
{
	uint32_t cchctrl = VIMS_CCHCTRL;
	uint32_t status;

	VIMS_CCHCTRL = 0U;
	status = hapi_flash_sector_erase(HAPI_FLASH_API_KEY, sector_addr);
	VIMS_CCHCTRL = cchctrl;

	return status;
}

/** @brief Erase all unprotected sectors in the main flash bank via ROM HAPI.
 *
 * Disables and invalidates the VIMS instruction cache for the duration of the
 * ROM call and restores @ref VIMS_CCHCTRL on return.
 *
 * Callers must disable any interrupts whose handlers reside in flash while
 * the erase executes.
 *
 * @returns @ref FLASH_STATUS_SUCCESS (0) or an error code from
 *          @ref flash_status.
 */
uint32_t flash_erase_bank(void)
{
	uint32_t cchctrl = VIMS_CCHCTRL;
	uint32_t status;

	VIMS_CCHCTRL = 0U;
	status = hapi_flash_bank_erase(HAPI_FLASH_API_KEY);
	VIMS_CCHCTRL = cchctrl;

	return status;
}

/** @brief Program bytes into unprotected main flash via ROM HAPI.
 *
 * Disables and invalidates the VIMS instruction cache for the duration of the
 * ROM call and restores @ref VIMS_CCHCTRL on return.
 *
 * Callers must disable any interrupts whose handlers reside in flash, and
 * @p data must reside in SRAM (never in flash).
 *
 * @param[in] address Destination starting address in flash.
 * @param[in] data    Pointer to source bytes in SRAM.
 * @param[in] len     Number of bytes to program.
 * @returns @ref FLASH_STATUS_SUCCESS (0) or an error code from
 *          @ref flash_status.
 */
uint32_t flash_program(uint32_t address, const uint8_t *data, uint32_t len)
{
	uint32_t cchctrl = VIMS_CCHCTRL;
	uint32_t status;

	VIMS_CCHCTRL = 0U;
	status = hapi_flash_program(HAPI_FLASH_API_KEY, data, address, len);
	VIMS_CCHCTRL = cchctrl;

	return status;
}

/** @brief Enable selected flash controller interrupts.
 *
 * @param[in] mask Bitwise OR of @ref flash_int flags.
 */
void flash_enable_interrupts(uint32_t mask)
{
	FLASH_IMASK |= mask & FLASH_INT_ALL;
}

/** @brief Disable selected flash controller interrupts.
 *
 * @param[in] mask Bitwise OR of @ref flash_int flags.
 */
void flash_disable_interrupts(uint32_t mask)
{
	FLASH_IMASK &= ~(mask & FLASH_INT_ALL);
}

/** @brief Clear selected flash controller interrupt flags.
 *
 * @param[in] mask Bitwise OR of @ref flash_int flags.
 */
void flash_clear_interrupts(uint32_t mask)
{
	FLASH_ICLR = mask & FLASH_INT_ALL;
}

/** @brief Read raw flash controller interrupt status (@ref FLASH_RIS). */
uint32_t flash_get_raw_interrupt_status(void)
{
	return FLASH_RIS;
}

/** @brief Read masked flash controller interrupt status (@ref FLASH_MIS). */
uint32_t flash_get_masked_interrupt_status(void)
{
	return FLASH_MIS;
}

/**@}*/
