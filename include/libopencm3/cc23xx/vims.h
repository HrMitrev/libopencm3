/** @defgroup vims_defines VIMS Defines
 *
 * @brief <b>TI CC23xx Versatile Instruction Memory System (VIMS)
 * Registers</b>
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

#ifndef LIBOPENCM3_CC23XX_VIMS_H
#define LIBOPENCM3_CC23XX_VIMS_H

#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- VIMS registers ------------------------------------------------------ */

/** Module Description Register */
#define VIMS_DESC			MMIO32(VIMS_BASE + 0x000U)
/** Extended Module Description Register */
#define VIMS_DESCEX			MMIO32(VIMS_BASE + 0x004U)
/** Flash 1T Wait-State Control Register */
#define VIMS_FLWS1T			MMIO32(VIMS_BASE + 0x008U)
/** Flash 2T Wait-State Control Register */
#define VIMS_FLWS2T			MMIO32(VIMS_BASE + 0x00CU)
/** Flash Pump Trim Control Register 0 */
#define VIMS_PTRMC0			MMIO32(VIMS_BASE + 0x018U)
/** Flash Bank 0 Trim Control Register 1 */
#define VIMS_B0TRMC1			MMIO32(VIMS_BASE + 0x01CU)
/** Flash Bank 0 Trim Control Register 0 */
#define VIMS_B0TRMC0			MMIO32(VIMS_BASE + 0x020U)
/** Flash Block Register */
#define VIMS_FLBLCK			MMIO32(VIMS_BASE + 0x100U)
/** VIMS Configuration Register */
#define VIMS_CFG			MMIO32(VIMS_BASE + 0x3FCU)
/** Flash Main Region Write/Erase Protection Register A (sectors 0..31) */
#define VIMS_WEPRA			MMIO32(VIMS_BASE + 0x410U)
/** Flash Main Region Write/Erase Protection Register B (sectors 32..255) */
#define VIMS_WEPRB			MMIO32(VIMS_BASE + 0x414U)
/** Flash Auxiliary Regions Write/Erase Protection Register */
#define VIMS_WEPRAUX			MMIO32(VIMS_BASE + 0x41CU)
/** Flash Status Register */
#define VIMS_FLBSTAT			MMIO32(VIMS_BASE + 0x420U)
/** Cache Control Register */
#define VIMS_CCHCTRL			MMIO32(VIMS_BASE + 0x424U)

/* --- VIMS_DESC fields ---------------------------------------------------- */

#define VIMS_DESC_MODID_SHIFT		16U
#define VIMS_DESC_MODID_MASK		0xFFFF0000U
#define VIMS_DESC_STDIPOFF_SHIFT	12U
#define VIMS_DESC_STDIPOFF_MASK		0x0000F000U
#define VIMS_DESC_INSTIDX_SHIFT		8U
#define VIMS_DESC_INSTIDX_MASK		0x00000F00U
#define VIMS_DESC_MAJREV_SHIFT		4U
#define VIMS_DESC_MAJREV_MASK		0x000000F0U
#define VIMS_DESC_MINREV_SHIFT		0U
#define VIMS_DESC_MINREV_MASK		0x0000000FU

/* --- VIMS_DESCEX fields -------------------------------------------------- */

/** Flash bank count bit */
#define VIMS_DESCEX_NBANK		BIT27
/** Total flash size in KiB: (FLSZ + 1) KiB */
#define VIMS_DESCEX_FLSZ_SHIFT		15U
#define VIMS_DESCEX_FLSZ_MASK		0x07FF8000U
/** ROM size in bytes */
#define VIMS_DESCEX_ROMSZ_SHIFT		0U
#define VIMS_DESCEX_ROMSZ_MASK		0x00007FFFU

/* --- VIMS_FLWS1T / VIMS_FLWS2T fields ------------------------------------ */

/** Flash wait-state count mask (0..7 wait states) */
#define VIMS_FLWS_VAL_MASK		0x00000007U
#define VIMS_FLWS_WS0			0x00000000U
#define VIMS_FLWS_WS1			0x00000001U
#define VIMS_FLWS_WS2			0x00000002U
#define VIMS_FLWS_WS3			0x00000003U
#define VIMS_FLWS_WS4			0x00000004U
#define VIMS_FLWS_WS5			0x00000005U
#define VIMS_FLWS_WS6			0x00000006U
#define VIMS_FLWS_WS7			0x00000007U

/* --- VIMS_FLBLCK fields -------------------------------------------------- */

/** Block flash access (1 = block, 0 = allow) */
#define VIMS_FLBLCK_VAL			BIT0

/* --- VIMS_CFG fields ----------------------------------------------------- */

/** Flash trim valid indicator */
#define VIMS_CFG_TRMVLID		BIT1
/** Trim region write/erase protection override */
#define VIMS_CFG_WEPRTRM		BIT0

/* --- VIMS_WEPRB fields --------------------------------------------------- */

/** Valid bitmask for VIMS_WEPRB (28 bits covering sectors 32..255, 8/bit) */
#define VIMS_WEPRB_VAL_MASK		0x0FFFFFFFU

/* --- VIMS_WEPRAUX fields ------------------------------------------------- */

/** Engineering sector (ENGR) write/erase protection bit (sticky-0) */
#define VIMS_WEPRAUX_WEPREGR		BIT2
/** Trim sector (FCFG) write/erase protection bit (sticky-0) */
#define VIMS_WEPRAUX_WEPRTRM		BIT1
/** Non-main sector (CCFG) write/erase protection bit (sticky-0) */
#define VIMS_WEPRAUX_WEPRNMN		BIT0

/* --- VIMS_FLBSTAT fields ------------------------------------------------- */

/** Sticky parity error on write/erase and read protection MMRs */
#define VIMS_FLBSTAT_PARERR		BIT3
/** Flash bank 0 busy indicator */
#define VIMS_FLBSTAT_B0BSY		BIT2
/** Flash ready in 2T mode */
#define VIMS_FLBSTAT_B2TRDY		BIT1
/** Flash ready in 1T mode */
#define VIMS_FLBSTAT_B1TRDY		BIT0

/* --- VIMS_CCHCTRL fields ------------------------------------------------- */

/** Enable cache micropredictor unit */
#define VIMS_CCHCTRL_CCHMPEN		BIT2
/** Enable cache prefetch unit */
#define VIMS_CCHCTRL_CCHPFEN		BIT1
/** Enable instruction/data cache */
#define VIMS_CCHCTRL_CCHEN		BIT0

/**@}*/

#endif /* LIBOPENCM3_CC23XX_VIMS_H */
