/** @defgroup flash_file FLASH peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Internal Flash</b>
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

/** @brief Return the main flash sector size in bytes. */
uint32_t flash_get_sector_size(void)
{
	return FLASH_SECTOR_SIZE;
}

/** @brief Return the total main flash bank size in bytes. */
uint32_t flash_get_size(void)
{
	return FLASH_MAIN_SIZE;
}

/** @brief Check whether the flash state machine has completed its command. */
bool flash_fsm_is_ready(void)
{
	return (FLASH_STATCMD & FLASH_STATCMD_CMDDONE) != 0U;
}

/** @brief Check whether the last completed flash FSM command passed. */
bool flash_fsm_passed(void)
{
	return (FLASH_STATCMD & FLASH_STATCMD_CMDPASS) != 0U;
}

/** @brief Erase a single main or CCFG flash sector via ROM HAPI.
 *
 * Caller must mask interrupts that execute from flash while erasing.
 *
 * @param[in] sector_addr Base address of the sector to erase.
 * @returns ROM FAPI status code (@ref FLASH_FAPI_STATUS_SUCCESS on success).
 */
uint32_t flash_erase_sector(uint32_t sector_addr)
{
	uint32_t reg32 = VIMS_CCHCTRL;
	uint32_t status;

	VIMS_CCHCTRL = 0U;
	status = hapi_flash_sector_erase(HAPI_FLASH_API_KEY, sector_addr);
	VIMS_CCHCTRL = reg32;
	return status;
}

/** @brief Erase all unprotected sectors in the main flash bank via ROM HAPI.
 *
 * Caller must mask interrupts that execute from flash while erasing.
 *
 * @returns ROM FAPI status code (@ref FLASH_FAPI_STATUS_SUCCESS on success).
 */
uint32_t flash_erase_bank(void)
{
	uint32_t reg32 = VIMS_CCHCTRL;
	uint32_t status;

	VIMS_CCHCTRL = 0U;
	status = hapi_flash_bank_erase(HAPI_FLASH_API_KEY);
	VIMS_CCHCTRL = reg32;
	return status;
}

/** @brief Program a block of bytes into flash via ROM HAPI.
 *
 * Caller must mask interrupts that execute from flash and ensure @p data
 * does not reside in flash.
 *
 * @param[in] addr Destination address in flash.
 * @param[in] data Pointer to source data buffer in SRAM.
 * @param[in] len Number of bytes to program.
 * @returns ROM FAPI status code (@ref FLASH_FAPI_STATUS_SUCCESS on success).
 */
uint32_t flash_program(uint32_t addr, const uint8_t *data, uint32_t len)
{
	uint32_t reg32 = VIMS_CCHCTRL;
	uint32_t status;

	VIMS_CCHCTRL = 0U;
	status = hapi_flash_program(HAPI_FLASH_API_KEY, data, addr, len);
	VIMS_CCHCTRL = reg32;
	return status;
}

/**@}*/
