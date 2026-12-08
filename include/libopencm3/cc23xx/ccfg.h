/** @defgroup ccfg_defines CCFG Defines
 *
 * @brief <b>TI CC23xx Customer Configuration (CCFG) Sector Layout</b>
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

#ifndef LIBOPENCM3_CC23XX_CCFG_H
#define LIBOPENCM3_CC23XX_CCFG_H

#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>
#include <libopencm3/cc23xx/flash.h>

/**@{*/

/* --- Bootloader/Application configuration constants ---------------------- */

#define CCFG_BC_PBLDR_USE_FCFG          ((const void *)(uintptr_t)0xFFFFFFF0U)
#define CCFG_BC_PBLDR_FORBID            ((const void *)(uintptr_t)0xFFFFFFFCU)
#define CCFG_BC_PBLDR_UNDEF             ((const void *)(uintptr_t)0xFFFFFFFFU)
#define CCFG_BC_BLDRCFG_UNDEF           0xFFFFFFFFU
#define CCFG_BC_PAPP_NONE               ((const void *)(uintptr_t)0xFFFFFFFFU)

/* --- Device permissions (4-bit nibbles, 0xA = allow, anything else = forbid) */

#define CCFG_PERMISSION_ALLOW           0xAU
#define CCFG_PERMISSION_FORBID          0x0U
#define CCFG_PERMISSION_MASK            0xFU

#define CCFG_PERM_RET_TO_FACTORY_SHIFT  0U
#define CCFG_PERM_FAKE_STBY_SHIFT       4U
#define CCFG_PERM_TOOLS_CLIENT_SHIFT    8U
#define CCFG_PERM_CHIP_ERASE_SHIFT      12U
#define CCFG_PERM_FLASH_PROGRAM_SHIFT   16U
#define CCFG_PERM_FLASH_VERIFY_SHIFT    20U
#define CCFG_PERM_ENERGY_TRACE_SHIFT    24U
#define CCFG_PERM_DEBUG_PORT_SHIFT      28U

#define CCFG_PERM_ALLOW_RET_TO_FACTORY  (CCFG_PERMISSION_ALLOW << CCFG_PERM_RET_TO_FACTORY_SHIFT)
#define CCFG_PERM_ALLOW_FAKE_STBY       (CCFG_PERMISSION_ALLOW << CCFG_PERM_FAKE_STBY_SHIFT)
#define CCFG_PERM_ALLOW_TOOLS_CLIENT    (CCFG_PERMISSION_ALLOW << CCFG_PERM_TOOLS_CLIENT_SHIFT)
#define CCFG_PERM_ALLOW_CHIP_ERASE      (CCFG_PERMISSION_ALLOW << CCFG_PERM_CHIP_ERASE_SHIFT)
#define CCFG_PERM_ALLOW_FLASH_PROGRAM   (CCFG_PERMISSION_ALLOW << CCFG_PERM_FLASH_PROGRAM_SHIFT)
#define CCFG_PERM_ALLOW_FLASH_VERIFY    (CCFG_PERMISSION_ALLOW << CCFG_PERM_FLASH_VERIFY_SHIFT)
#define CCFG_PERM_ALLOW_ENERGY_TRACE    (CCFG_PERMISSION_ALLOW << CCFG_PERM_ENERGY_TRACE_SHIFT)
#define CCFG_PERM_ALLOW_DEBUG_PORT      (CCFG_PERMISSION_ALLOW << CCFG_PERM_DEBUG_PORT_SHIFT)
#define CCFG_PERM_ALLOW_ALL             0xAAAAAAAAU

/* --- Miscellaneous field masks and shifts -------------------------------- */

#define CCFG_MISC_SACI_TO_EXP_SHIFT     0U
#define CCFG_MISC_SACI_TO_EXP_MASK      0x7U
#define CCFG_MISC_SACI_TO_OVERRIDE      BIT3

/* --- Copy list command helpers ------------------------------------------- */

#define CCFG_CPYLST_EOL                 0x00000000U
#define CCFG_CPYLST_NOP                 0x10000000U

/* --- User record size ---------------------------------------------------- */

#define CCFG_USER_RECORD_SIZE           128U

/* --- Debug authorization constants --------------------------------------- */

#define CCFG_DBGAUTH_REQPWD             0xA5U
#define CCFG_DBGAUTH_DBGOPEN            0x5AU
#define CCFG_DBGAUTH_DBGFORBID          0x00U

#define CCFG_DBGBLDR_ALLOW              0xA5U
#define CCFG_DBGBLDR_FORBID             0x00U

/* --- Aux sector write/erase protection bits ------------------------------ */

#define CCFG_WEPRAUX_CCFG_ALLOW         BIT0
#define CCFG_WEPRAUX_FCFG_ALLOW         BIT1
#define CCFG_WEPRAUX_ENGR_ALLOW         BIT2

/* --- CCFG sector structure (2048 bytes at 0x4E020000) -------------------- */

struct ccfg_boot_cfg {
	const void *p_bldr_vtor;
	uint32_t bldr_param;
	const void *p_app_vtor;
	uint32_t crc32;
};

struct ccfg_weprot {
	uint32_t main_sectors_0_31;
	uint32_t main_sectors_32_255;
	uint32_t aux_sectors;
};

struct ccfg_chip_erase_retain {
	uint32_t main_sectors_0_31;
	uint32_t main_sectors_32_255;
};

struct ccfg_flash_prot {
	struct ccfg_weprot write_erase_prot;
	uint32_t reserved;
	struct ccfg_chip_erase_retain chip_erase_retain;
	uint32_t reserved0[2];
};

struct ccfg_user_record {
	uint32_t val32[(CCFG_USER_RECORD_SIZE / 4U) - 1U];
	uint32_t crc32;
};

struct ccfg_debug_cfg {
	uint8_t authorization;
	uint8_t allow_bldr;
	uint8_t reserved[2];
	uint8_t pwd_id[8];
	uint8_t pwd_hash[32];
	uint32_t crc32;
};

struct ccfg {
	/* [0x000] Bootloader / application vector configuration (16 B) */
	struct ccfg_boot_cfg boot_cfg;
	/* [0x010] Reserved (8 B) */
	uint32_t res0[2];
	/* [0x018] Device permissions (4 B, CCFG_PERM_* bits) */
	uint32_t permissions;
	/* [0x01C] Miscellaneous fields (4 B, CCFG_MISC_* bits) */
	uint32_t misc;
	/* [0x020] Flash write/erase protection and chip-erase retain (32 B) */
	struct ccfg_flash_prot flash_prot;
	/* [0x040] Optional HW init copy list, pads CCFG to 2048 B */
	uint32_t hw_init_copy_list[(FLASH_1T_SECTOR_SIZE / 4U) - 61U];
	/* [0x74C] CRC-32 covering [0x010 .. 0x74B] (4 B) */
	uint32_t crc32;
	/* [0x750] User record (128 B) */
	struct ccfg_user_record user_record;
	/* [0x7D0] Debug configuration and password hash (48 B) */
	struct ccfg_debug_cfg debug_cfg;
};

/* NOLINTBEGIN(performance-no-int-to-ptr,clang-diagnostic-int-to-pointer-cast) */
#define CCFG ((const struct ccfg *)(uintptr_t)CCFG_BASE)
/* NOLINTEND(performance-no-int-to-ptr,clang-diagnostic-int-to-pointer-cast) */

/**@}*/

#endif /* LIBOPENCM3_CC23XX_CCFG_H */
