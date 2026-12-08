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

#include <libopencm3/cc23xx/flash.h>
#include <libopencm3/cc23xx/hapi.h>
#include <libopencm3/cc23xx/vims.h>

uint32_t flash_get_sector_size(void)
{
	return CC23XX_FLASH_SECTOR_SIZE;
}

uint32_t flash_get_size(void)
{
	return FLASH_MAIN_SIZE;
}

bool flash_fsm_is_ready(void)
{
	return (FLASH_STATCMD & FLASH_STATCMD_CMDDONE) != 0U;
}

bool flash_fsm_passed(void)
{
	return (FLASH_STATCMD & FLASH_STATCMD_CMDPASS) != 0U;
}

uint32_t flash_erase_sector(uint32_t sector_addr)
{
	uint32_t cchctrl = VIMS_CCHCTRL;
	VIMS_CCHCTRL = 0U;

	uint32_t status = cc23xx_hapi_flash_sector_erase(CC23XX_FLASH_API_KEY,
							 sector_addr);

	VIMS_CCHCTRL = cchctrl;
	return status;
}

uint32_t flash_erase_bank(void)
{
	uint32_t cchctrl = VIMS_CCHCTRL;
	VIMS_CCHCTRL = 0U;

	uint32_t status = cc23xx_hapi_flash_bank_erase(CC23XX_FLASH_API_KEY);

	VIMS_CCHCTRL = cchctrl;
	return status;
}

uint32_t flash_program(const uint8_t *data, uint32_t addr, uint32_t count)
{
	uint32_t cchctrl = VIMS_CCHCTRL;
	VIMS_CCHCTRL = 0U;

	uint32_t status = cc23xx_hapi_flash_program(CC23XX_FLASH_API_KEY,
						    data, addr, count);

	VIMS_CCHCTRL = cchctrl;
	return status;
}
