/** @defgroup ccfg_defines CCFG Defines
 *
 * @brief <b>TI CC23xx Customer Configuration (CCFG) Layout and Constants</b>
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

/**@{*/

/* --- CCFG geometry constants --------------------------------------------- */

/** Total size of the CCFG 1T flash sector in bytes (2 KiB) */
#define CCFG_SECTOR_SIZE		2048U
/** Number of 32-bit words in hw_init_copy_list ((2048 / 4) - 61) */
#define CCFG_HW_INIT_COPY_LIST_WORDS	451U
/** Total size of the user_record area in bytes */
#define CCFG_USER_RECORD_SIZE		128U
/** Number of 32-bit data words in user_record (excluding trailing CRC32) */
#define CCFG_USER_RECORD_DATA_WORDS	31U

/* --- CCFG memory-mapped read accessors (at CCFG_BASE = 0x4E020000) ------- */

#define CCFG_PBLDR_VTOR			MMIO32(CCFG_BASE + 0x000U)
#define CCFG_BLDR_PARAM			MMIO32(CCFG_BASE + 0x004U)
#define CCFG_PAPP_VTOR			MMIO32(CCFG_BASE + 0x008U)
#define CCFG_BOOT_CFG_CRC32		MMIO32(CCFG_BASE + 0x00CU)
#define CCFG_PERMISSIONS		MMIO32(CCFG_BASE + 0x018U)
#define CCFG_MISC			MMIO32(CCFG_BASE + 0x01CU)
#define CCFG_WEPRA			MMIO32(CCFG_BASE + 0x020U)
#define CCFG_WEPRB			MMIO32(CCFG_BASE + 0x024U)
#define CCFG_WEPRAUX			MMIO32(CCFG_BASE + 0x028U)
#define CCFG_CHIP_ERASE_RETAIN_0_31	MMIO32(CCFG_BASE + 0x030U)
#define CCFG_CHIP_ERASE_RETAIN_32_255	MMIO32(CCFG_BASE + 0x034U)
#define CCFG_CRC32			MMIO32(CCFG_BASE + 0x74CU)
#define CCFG_USER_RECORD_CRC32		MMIO32(CCFG_BASE + 0x7CCU)
#define CCFG_DEBUG_AUTH			MMIO8(CCFG_BASE + 0x7D0U)
#define CCFG_DEBUG_ALLOW_BLDR		MMIO8(CCFG_BASE + 0x7D1U)
#define CCFG_DEBUG_CRC32		MMIO32(CCFG_BASE + 0x7FCU)

/* --- Boot configuration values ------------------------------------------- */

/** Use the default bootloader VTOR specified in FCFG */
#define CCFG_PBLDR_USE_FCFG		((const void *)(uintptr_t)0xFFFFFFF0U)
/** Forbid user/ROM bootloader execution */
#define CCFG_PBLDR_FORBID		((const void *)(uintptr_t)0xFFFFFFFCU)
/** Bootloader VTOR undefined (default erased state) */
#define CCFG_PBLDR_UNDEF		((const void *)(uintptr_t)0xFFFFFFFFU)
/** Undefined bootloader parameter word */
#define CCFG_BLDR_PARAM_UNDEF		0xFFFFFFFFU
/** No application vector table configured */
#define CCFG_PAPP_NONE			((const void *)(uintptr_t)0xFFFFFFFFU)

/* Serial ROM bootloader parameter word fields (boot_cfg.bldr_param) */
#define CCFG_BLDR_PARAM_ENABLE		BIT0
#define CCFG_BLDR_PARAM_PINTRIG_EN	BIT1
#define CCFG_BLDR_PARAM_PINTRIG_HI	BIT2
#define CCFG_BLDR_PARAM_PINTRIG_DIO_SHIFT 16U
#define CCFG_BLDR_PARAM_PINTRIG_DIO_MASK  0x003F0000U
#define CCFG_BLDR_PARAM_IOCFG_SHIFT	24U
#define CCFG_BLDR_PARAM_IOCFG_MASK	0x07000000U

/* --- Device permission fields (ccfg.permissions at +0x018) --------------- */

/** Permission nibble value that permits the operation */
#define CCFG_PERM_ALLOW			0xAU
/** Permission nibble value that forbids the operation */
#define CCFG_PERM_FORBID		0x0U

#define CCFG_PERM_RETURN_TO_FACTORY_SHIFT 0U
#define CCFG_PERM_RETURN_TO_FACTORY_MASK  0x0000000FU
#define CCFG_PERM_FAKE_STBY_SHIFT	4U
#define CCFG_PERM_FAKE_STBY_MASK	0x000000F0U
#define CCFG_PERM_TOOLS_CLIENT_SHIFT	8U
#define CCFG_PERM_TOOLS_CLIENT_MASK	0x00000F00U
#define CCFG_PERM_CHIP_ERASE_SHIFT	12U
#define CCFG_PERM_CHIP_ERASE_MASK	0x0000F000U
#define CCFG_PERM_FLASH_PROGRAM_SHIFT	16U
#define CCFG_PERM_FLASH_PROGRAM_MASK	0x000F0000U
#define CCFG_PERM_FLASH_VERIFY_SHIFT	20U
#define CCFG_PERM_FLASH_VERIFY_MASK	0x00F00000U
#define CCFG_PERM_ENERGY_TRACE_SHIFT	24U
#define CCFG_PERM_ENERGY_TRACE_MASK	0x0F000000U
#define CCFG_PERM_DEBUG_PORT_SHIFT	28U
#define CCFG_PERM_DEBUG_PORT_MASK	0xF0000000U

/** Convenience word enabling all eight CCFG device permissions */
#define CCFG_PERMISSIONS_ALL_ALLOW	0xAAAAAAAAU

/* --- Miscellaneous configuration fields (ccfg.misc at +0x01C) ------------ */

/** SACI timeout exponent: 0 = infinite, else (2^exp) * 64 ms */
#define CCFG_MISC_SACI_TO_EXP_SHIFT	0U
#define CCFG_MISC_SACI_TO_EXP_MASK	0x00000007U
#define CCFG_MISC_SACI_TO_INFINITE	0U
#define CCFG_MISC_SACI_TO_1SEC		4U
#define CCFG_MISC_SACI_TO_8SEC		7U
/** Override FCFG SACI timeout with CCFG value */
#define CCFG_MISC_SACI_TO_OVERRIDE	BIT3

/* --- Auxiliary flash protection bits (ccfg.flash_prot.wepraux at +0x028) - */

/** Allow write/erase of CCFG sector (0 = write/erase protected) */
#define CCFG_WEPRAUX_CCFG_ALLOW		BIT0
/** Allow write/erase of FCFG sector (0 = write/erase protected) */
#define CCFG_WEPRAUX_FCFG_ALLOW		BIT1
/** Allow write/erase of ENGR sector (0 = write/erase protected) */
#define CCFG_WEPRAUX_ENGR_ALLOW		BIT2

/* --- Hardware initialization copy-list commands -------------------------- */

#define CCFG_CPYLST_EOL			0x00000000U
#define CCFG_CPYLST_NOP			0x10000000U
#define CCFG_CPYLST_WAIT(x)		(0x10000000U + \
					 (((uint32_t)(x) << 2U) & 0x000FFFFCU))
#define CCFG_CPYLST_CPY(addr, n)	(((uint32_t)(addr)) + \
					 (((uint32_t)(n) << 20U) & 0x0FF00000U))
#define CCFG_CPYLST_CPYFULLADDR(addr)	(((uint32_t)(addr)) + 1U)
#define CCFG_CPYLST_JUMP(addr)		(((uint32_t)(addr)) + 2U)
#define CCFG_CPYLST_CALL(addr)		(((uint32_t)(addr)) + 3U)

/* --- Debug configuration constants (ccfg.debug_cfg at +0x7D0) ------------ */

/** Debug requires password authentication */
#define CCFG_DBGAUTH_REQPWD		0xA5U
/** Debug open without password */
#define CCFG_DBGAUTH_DBGOPEN		0x5AU
/** Debug forbidden */
#define CCFG_DBGAUTH_DBGFORBID		0x00U

/** Allow debugging during bootloader execution */
#define CCFG_DBGBLDR_ALLOW		0xA5U
/** Forbid debugging during bootloader execution */
#define CCFG_DBGBLDR_FORBID		0x00U

/* --- CCFG binary sector layout (2048 bytes at 0x4E020000) ---------------- */

/** Bootloader and application vector table configuration (16 B at +0x000) */
struct cc23xx_ccfg_boot_cfg {
	const void *p_bldr_vtor;
	uint32_t bldr_param;
	const void *p_app_vtor;
	uint32_t crc32;
};

/** Flash write/erase protection and chip-erase retention (32 B at +0x020) */
struct cc23xx_ccfg_flash_prot {
	uint32_t wepra;
	uint32_t weprb;
	uint32_t wepraux;
	uint32_t res;
	uint32_t chip_erase_retain_0_31;
	uint32_t chip_erase_retain_32_255;
	uint32_t res0[2];
};

/** User record block (128 B at +0x750) */
struct cc23xx_ccfg_user_record {
	uint32_t data[CCFG_USER_RECORD_DATA_WORDS];
	uint32_t crc32;
};

/** Debug authorization and password configuration (48 B at +0x7D0) */
struct cc23xx_ccfg_debug_cfg {
	uint8_t authorization;
	uint8_t allow_bldr;
	uint8_t res0[2];
	uint8_t pwd_id[8];
	uint8_t pwd_hash[32];
	uint32_t crc32;
};

/** Complete 2048-byte CC23xx CCFG sector structure */
struct cc23xx_ccfg {
	struct cc23xx_ccfg_boot_cfg boot_cfg;
	uint32_t res0[2];
	uint32_t permissions;
	uint32_t misc;
	struct cc23xx_ccfg_flash_prot flash_prot;
	uint32_t hw_init_copy_list[CCFG_HW_INIT_COPY_LIST_WORDS];
	uint32_t crc32;
	struct cc23xx_ccfg_user_record user_record;
	struct cc23xx_ccfg_debug_cfg debug_cfg;
};

/**@}*/

#endif /* LIBOPENCM3_CC23XX_CCFG_H */
