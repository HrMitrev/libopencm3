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

/* --- Aux sector write/erase protection bitfield -------------------------- */

#define CCFG_WEPRAUX_CCFG_ALLOW         (1U << 0U)
#define CCFG_WEPRAUX_FCFG_ALLOW         (1U << 1U)
#define CCFG_WEPRAUX_ENGR_ALLOW         (1U << 2U)

/* --- CCFG sector structure (2048 bytes at 0x4E020000) -------------------- */

struct cc23xx_ccfg_boot_cfg {
	const void *p_bldr_vtor;
	uint32_t bldr_param;
	const void *p_app_vtor;
	uint32_t crc32;
};

struct cc23xx_ccfg_permissions {
	uint32_t allow_return_to_factory : 4;
	uint32_t allow_fake_stby         : 4;
	uint32_t allow_tools_client_mode : 4;
	uint32_t allow_chip_erase        : 4;
	uint32_t allow_flash_program     : 4;
	uint32_t allow_flash_verify      : 4;
	uint32_t allow_energy_trace      : 4;
	uint32_t allow_debug_port        : 4;
};

struct cc23xx_ccfg_misc {
	uint32_t saci_timeout_exp      : 3;
	uint32_t saci_timeout_override : 1;
	uint32_t reserved              : 28;
};

struct cc23xx_ccfg_weprot {
	uint32_t main_sectors_0_31;
	uint32_t main_sectors_32_255;
	uint32_t aux_sectors;
};

struct cc23xx_ccfg_chip_erase_retain {
	uint32_t main_sectors_0_31;
	uint32_t main_sectors_32_255;
};

struct cc23xx_ccfg_flash_prot {
	struct cc23xx_ccfg_weprot write_erase_prot;
	uint32_t reserved;
	struct cc23xx_ccfg_chip_erase_retain chip_erase_retain;
	uint32_t reserved0[2];
};

struct cc23xx_ccfg_user_record {
	uint32_t val32[(CCFG_USER_RECORD_SIZE / 4U) - 1U];
	uint32_t crc32;
};

struct cc23xx_ccfg_debug_cfg {
	uint8_t authorization;
	uint8_t allow_bldr;
	uint8_t reserved[2];
	uint8_t pwd_id[8];
	uint8_t pwd_hash[32];
	uint32_t crc32;
};

struct cc23xx_ccfg {
	/* [0x000] Bootloader / application vector configuration (16 B) */
	struct cc23xx_ccfg_boot_cfg boot_cfg;
	/* [0x010] Reserved (8 B) */
	uint32_t res0[2];
	/* [0x018] Device permissions (4 B) */
	struct cc23xx_ccfg_permissions permissions;
	/* [0x01C] Miscellaneous fields (4 B) */
	struct cc23xx_ccfg_misc misc;
	/* [0x020] Flash write/erase protection and chip-erase retain (32 B) */
	struct cc23xx_ccfg_flash_prot flash_prot;
	/* [0x040] Optional HW init copy list, pads CCFG to 2048 B */
	uint32_t hw_init_copy_list[(CC23XX_FLASH_1T_SECTOR_SIZE / 4U) - 61U];
	/* [0x74C] CRC-32 covering [0x010 .. 0x74B] (4 B) */
	uint32_t crc32;
	/* [0x750] User record (128 B) */
	struct cc23xx_ccfg_user_record user_record;
	/* [0x7D0] Debug configuration and password hash (48 B) */
	struct cc23xx_ccfg_debug_cfg debug_cfg;
};

/* NOLINTBEGIN(performance-no-int-to-ptr,clang-diagnostic-int-to-pointer-cast) */
#define CC23XX_CCFG ((const struct cc23xx_ccfg *)(uintptr_t)CCFG_BASE)
/* NOLINTEND(performance-no-int-to-ptr,clang-diagnostic-int-to-pointer-cast) */

/**@}*/

#endif /* LIBOPENCM3_CC23XX_CCFG_H */
