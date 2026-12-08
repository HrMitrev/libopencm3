/** @defgroup flash_defines FLASH Defines
 *
 * @brief <b>TI CC23xx Internal Flash Controller Registers and API</b>
 *
 * @ingroup CC23xx_defines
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

#ifndef LIBOPENCM3_CC23XX_FLASH_H
#define LIBOPENCM3_CC23XX_FLASH_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- Flash geometry ------------------------------------------------------ */

#define FLASH_1T_SECTOR_SIZE            2048U
#define FLASH_2T_SECTOR_SIZE            1024U
#define FLASH_SECTOR_SIZE               FLASH_1T_SECTOR_SIZE

/* --- Flash controller registers ------------------------------------------ */

#define FLASH_STATCMD                   MMIO32(FLASH_CTRL_BASE + 0x3D0U)
#define FLASH_STATADDR                  MMIO32(FLASH_CTRL_BASE + 0x3D4U)
#define FLASH_STATMODE                  MMIO32(FLASH_CTRL_BASE + 0x3DCU)

/* --- FLASH_STATCMD values ------------------------------------------------ */

#define FLASH_STATCMD_CMDINPROGRESS     BIT2
#define FLASH_STATCMD_CMDPASS           BIT1
#define FLASH_STATCMD_CMDDONE           BIT0

/* --- ROM FAPI status codes ----------------------------------------------- */

#define FLASH_FAPI_STATUS_SUCCESS       0x00000000U
#define FLASH_FAPI_STATUS_FSM_BUSY      0x00000001U
#define FLASH_FAPI_STATUS_FSM_READY     0x00000002U
#define FLASH_FAPI_STATUS_INVALID_LEN   0x00000003U
#define FLASH_FAPI_STATUS_FSM_ERROR     0x00000004U
#define FLASH_FAPI_STATUS_ADDRESS_ERROR 0x00000005U
#define FLASH_FAPI_STATUS_INVALID_KEY   0x00000010U

BEGIN_DECLS

uint32_t flash_get_sector_size(void);
uint32_t flash_get_size(void);
bool flash_fsm_is_ready(void);
bool flash_fsm_passed(void);
uint32_t flash_erase_sector(uint32_t sector_addr);
uint32_t flash_erase_bank(void);
uint32_t flash_program(uint32_t addr, const uint8_t *data, uint32_t len);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_FLASH_H */
