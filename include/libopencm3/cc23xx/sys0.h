/** @defgroup sys0_defines SYS0 Defines
 *
 * @brief <b>TI CC23xx System 0 (SYS0) Analog/Trim Registers</b>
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

#ifndef LIBOPENCM3_CC23XX_SYS0_H
#define LIBOPENCM3_CC23XX_SYS0_H

#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- SYS0 registers ------------------------------------------------------ */

#define SYS0_DESC			MMIO32(SYS0_BASE + 0x000U)
#define SYS0_MUNLOCK			MMIO32(SYS0_BASE + 0x00CU)
#define SYS0_ATESTCFG			MMIO32(SYS0_BASE + 0x100U)
#define SYS0_TSENSCFG			MMIO32(SYS0_BASE + 0x108U)
#define SYS0_LPCMPCFG			MMIO32(SYS0_BASE + 0x10CU)
#define SYS0_DEVICEID			MMIO32(SYS0_BASE + 0x3FCU)
#define SYS0_PARTID			MMIO32(SYS0_BASE + 0x7F8U)
#define SYS0_TMUTE0			MMIO32(SYS0_BASE + 0x800U)
#define SYS0_TMUTE1			MMIO32(SYS0_BASE + 0x804U)
#define SYS0_TMUTE2			MMIO32(SYS0_BASE + 0x808U)
#define SYS0_TMUTE3			MMIO32(SYS0_BASE + 0x80CU)
#define SYS0_TMUTE4			MMIO32(SYS0_BASE + 0x810U)
#define SYS0_TMUTE5			MMIO32(SYS0_BASE + 0x814U)

/* --- SYS0_MUNLOCK values ------------------------------------------------- */

#define SYS0_MUNLOCK_KEY_UNLOCK		0xC5AF6927U
#define SYS0_MUNLOCK_KEY_LOCK		0x00000000U

/* --- SYS0_ATESTCFG values ------------------------------------------------ */

#define SYS0_ATESTCFG_KEY_SHIFT		24U
#define SYS0_ATESTCFG_KEY_MASK		0xFFU
#define SYS0_ATESTCFG_KEY_UNLOCK	(0x5AU << SYS0_ATESTCFG_KEY_SHIFT)
#define SYS0_ATESTCFG_VSEL_VDDA		BIT8
#define SYS0_ATESTCFG_VA2VA1		BIT7
#define SYS0_ATESTCFG_VA2VA0		BIT6
#define SYS0_ATESTCFG_VR2VA1		BIT5
#define SYS0_ATESTCFG_VR2VA0		BIT4
#define SYS0_ATESTCFG_SHTVA1		BIT3
#define SYS0_ATESTCFG_SHTVA0		BIT2
#define SYS0_ATESTCFG_SHTVR1		BIT1
#define SYS0_ATESTCFG_SHTVR0		BIT0

/* --- SYS0_TSENSCFG values ------------------------------------------------ */

#define SYS0_TSENSCFG_SEL_SHIFT		0U
#define SYS0_TSENSCFG_SEL_MASK		0x03U
#define SYS0_TSENSCFG_SEL_DISABLE	0x00U
#define SYS0_TSENSCFG_SEL_VALUE		0x01U
#define SYS0_TSENSCFG_SEL_GND		0x02U

/* --- SYS0_TMUTE2 field shifts and unshifted masks ------------------------ */

#define SYS0_TMUTE2_IBTRIM_SHIFT	26U
#define SYS0_TMUTE2_IBTRIM_MASK		0x1FU
#define SYS0_TMUTE2_TRIM_SHIFT		23U
#define SYS0_TMUTE2_TRIM_MASK		0x07U
#define SYS0_TMUTE2_LATCH_SHIFT		16U
#define SYS0_TMUTE2_LATCH_MASK		0x7FU
#define SYS0_TMUTE2_OFFSET_SHIFT	4U
#define SYS0_TMUTE2_OFFSET_MASK		0x0FFFU
#define SYS0_TMUTE2_RES_SHIFT		2U
#define SYS0_TMUTE2_RES_MASK		0x03U
#define SYS0_TMUTE2_CDACU_SHIFT		0U
#define SYS0_TMUTE2_CDACU_MASK		0x03U

/**@}*/

#endif /* LIBOPENCM3_CC23XX_SYS0_H */
