/** @defgroup sys0_defines SYS0 Defines
 *
 * @brief <b>TI CC23xx System 0 (SYS0) Analog, Comparator, Trim, and Device ID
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

#ifndef LIBOPENCM3_CC23XX_SYS0_H
#define LIBOPENCM3_CC23XX_SYS0_H

#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- SYS0 registers ------------------------------------------------------ */

/** Module Description Register */
#define SYS0_DESC			MMIO32(SYS0_BASE + 0x000U)
/** Mutable Section Unlock Register */
#define SYS0_MUNLOCK			MMIO32(SYS0_BASE + 0x00CU)
/** Analog Test (ATEST) Configuration Register */
#define SYS0_ATESTCFG			MMIO32(SYS0_BASE + 0x100U)
/** Temperature Sensor Configuration Register */
#define SYS0_TSENSCFG			MMIO32(SYS0_BASE + 0x108U)
/** Low-Power Comparator (LPCMP) Configuration Register */
#define SYS0_LPCMPCFG			MMIO32(SYS0_BASE + 0x10CU)
/** Device Identifier Register */
#define SYS0_DEVICEID			MMIO32(SYS0_BASE + 0x3FCU)
/** Part Identifier Register */
#define SYS0_PARTID			MMIO32(SYS0_BASE + 0x7F8U)
/** Mutable Trim Register 0 (SOCADC CDAC low bits) */
#define SYS0_TMUTE0			MMIO32(SYS0_BASE + 0x800U)
/** Mutable Trim Register 1 (SOCADC CDAC middle bits) */
#define SYS0_TMUTE1			MMIO32(SYS0_BASE + 0x804U)
/** Mutable Trim Register 2 (LPCOMP / SOCADC offset & ref trims) */
#define SYS0_TMUTE2			MMIO32(SYS0_BASE + 0x808U)
/** Mutable Trim Register 3 (BATMON / temperature trims) */
#define SYS0_TMUTE3			MMIO32(SYS0_BASE + 0x80CU)
/** Mutable Trim Register 4 (DCDC / recharge / IO strength trims) */
#define SYS0_TMUTE4			MMIO32(SYS0_BASE + 0x810U)
/** Mutable Trim Register 5 (DCDC driver / GLDO trims) */
#define SYS0_TMUTE5			MMIO32(SYS0_BASE + 0x814U)

/* --- SYS0_DESC fields ---------------------------------------------------- */

#define SYS0_DESC_MODID_SHIFT		16U
#define SYS0_DESC_MODID_MASK		0xFFFF0000U
#define SYS0_DESC_STDIPOFF_SHIFT	12U
#define SYS0_DESC_STDIPOFF_MASK		0x0000F000U
#define SYS0_DESC_INSTIDX_SHIFT		8U
#define SYS0_DESC_INSTIDX_MASK		0x00000F00U
#define SYS0_DESC_MAJREV_SHIFT		4U
#define SYS0_DESC_MAJREV_MASK		0x000000F0U
#define SYS0_DESC_MINREV_SHIFT		0U
#define SYS0_DESC_MINREV_MASK		0x0000000FU

/* --- SYS0_MUNLOCK values ------------------------------------------------- */

/** Unlock key for mutable trim registers (auto-relocks after 32 CLKULL) */
#define SYS0_MUNLOCK_KEY_UNLOCK		0xC5AF6927U
/** Immediate lock value for mutable trim registers */
#define SYS0_MUNLOCK_KEY_LOCK		0x00000000U

/* --- SYS0_ATESTCFG fields ------------------------------------------------ */

/** Write-enable key (must be 0x5A on write; reads as 0) */
#define SYS0_ATESTCFG_KEY_SHIFT		24U
#define SYS0_ATESTCFG_KEY_MASK		0xFF000000U
#define SYS0_ATESTCFG_KEY_UNLOCK	(0x5AU << SYS0_ATESTCFG_KEY_SHIFT)

/** ATEST switch supply select (0 = VDDBOOST, 1 = VDDA) */
#define SYS0_ATESTCFG_VSEL		BIT8
#define SYS0_ATESTCFG_VSEL_VDDBST	0x00000000U
#define SYS0_ATESTCFG_VSEL_VDDA		BIT8

/** Isolation switch between VA_ATEST_A1 and VA_PAD_A1 */
#define SYS0_ATESTCFG_VA2VA1		BIT7
/** Isolation switch between VA_ATEST_A0 and VA_PAD_A0 */
#define SYS0_ATESTCFG_VA2VA0		BIT6
/** Isolation switch between VR_ATEST_A1 and VA_ATEST_A1 */
#define SYS0_ATESTCFG_VR2VA1		BIT5
/** Isolation switch between VR_ATEST_A0 and VA_ATEST_A0 */
#define SYS0_ATESTCFG_VR2VA0		BIT4
/** Short VA_ATEST_A1 to ground */
#define SYS0_ATESTCFG_SHTVA1		BIT3
/** Short VA_ATEST_A0 to ground */
#define SYS0_ATESTCFG_SHTVA0		BIT2
/** Short VR_ATEST_A1 to ground */
#define SYS0_ATESTCFG_SHTVR1		BIT1
/** Short VR_ATEST_A0 to ground */
#define SYS0_ATESTCFG_SHTVR0		BIT0

/* --- SYS0_TSENSCFG fields ------------------------------------------------ */

#define SYS0_TSENSCFG_SPARE_SHIFT	8U
#define SYS0_TSENSCFG_SPARE_MASK	0x00000F00U

/** Temperature diode configuration select */
#define SYS0_TSENSCFG_SEL_SHIFT		0U
#define SYS0_TSENSCFG_SEL_MASK		0x00000003U
#define SYS0_TSENSCFG_SEL_DISABLE	0x00000000U
#define SYS0_TSENSCFG_SEL_VALUE		0x00000001U
#define SYS0_TSENSCFG_SEL_GND		0x00000002U

/* Note: SYS0_LPCMPCFG bitfields are defined in <libopencm3/cc23xx/lpcmp.h>. */

/* --- SYS0_DEVICEID fields ------------------------------------------------ */

#define SYS0_DEVICEID_VERSION_SHIFT	28U
#define SYS0_DEVICEID_VERSION_MASK	0xF0000000U
#define SYS0_DEVICEID_DEVICE_SHIFT	12U
#define SYS0_DEVICEID_DEVICE_MASK	0x0FFFF000U
#define SYS0_DEVICEID_MANUF_SHIFT	1U
#define SYS0_DEVICEID_MANUF_MASK	0x00000FFEU
#define SYS0_DEVICEID_ALWAYSONE		BIT0

/* --- SYS0_PARTID fields -------------------------------------------------- */

#define SYS0_PARTID_START		BIT31
#define SYS0_PARTID_MAJORREV_SHIFT	28U
#define SYS0_PARTID_MAJORREV_MASK	0x70000000U
#define SYS0_PARTID_MINORREV_SHIFT	24U
#define SYS0_PARTID_MINORREV_MASK	0x0F000000U
#define SYS0_PARTID_VARIANT_SHIFT	16U
#define SYS0_PARTID_VARIANT_MASK	0x00FF0000U
#define SYS0_PARTID_PART_SHIFT		0U
#define SYS0_PARTID_PART_MASK		0x0000FFFFU

/* --- SYS0_TMUTE2 fields -------------------------------------------------- */

#define SYS0_TMUTE2_IBTRIM_SHIFT	26U
#define SYS0_TMUTE2_IBTRIM_MASK		0x7C000000U
#define SYS0_TMUTE2_TRIM_SHIFT		23U
#define SYS0_TMUTE2_TRIM_MASK		0x03800000U
#define SYS0_TMUTE2_LATCH_SHIFT		16U
#define SYS0_TMUTE2_LATCH_MASK		0x007F0000U
#define SYS0_TMUTE2_OFFSET_SHIFT	4U
#define SYS0_TMUTE2_OFFSET_MASK		0x0000FFF0U
#define SYS0_TMUTE2_RES_SHIFT		2U
#define SYS0_TMUTE2_RES_MASK		0x0000000CU
#define SYS0_TMUTE2_CDACU_SHIFT		0U
#define SYS0_TMUTE2_CDACU_MASK		0x00000003U

/* --- SYS0_TMUTE3 fields -------------------------------------------------- */

#define SYS0_TMUTE3_BATC1_SHIFT		26U
#define SYS0_TMUTE3_BATC1_MASK		0xFC000000U
#define SYS0_TMUTE3_BATC0_SHIFT		19U
#define SYS0_TMUTE3_BATC0_MASK		0x03F80000U
#define SYS0_TMUTE3_TEMPC2_SHIFT	14U
#define SYS0_TMUTE3_TEMPC2_MASK		0x0007C000U
#define SYS0_TMUTE3_TEMPC1_SHIFT	8U
#define SYS0_TMUTE3_TEMPC1_MASK		0x00003F00U
#define SYS0_TMUTE3_TEMPC0_SHIFT	0U
#define SYS0_TMUTE3_TEMPC0_MASK		0x000000FFU

/* --- SYS0_TMUTE4 fields -------------------------------------------------- */

#define SYS0_TMUTE4_RECHCOMPREFLVL_SHIFT 28U
#define SYS0_TMUTE4_RECHCOMPREFLVL_MASK	0xF0000000U
#define SYS0_TMUTE4_IOSTRCFG2_SHIFT	26U
#define SYS0_TMUTE4_IOSTRCFG2_MASK	0x0C000000U
#define SYS0_TMUTE4_IOSTRCFG1_SHIFT	22U
#define SYS0_TMUTE4_IOSTRCFG1_MASK	0x03C00000U
#define SYS0_TMUTE4_MAX_SHIFT		19U
#define SYS0_TMUTE4_MAX_MASK		0x00380000U
#define SYS0_TMUTE4_MED_SHIFT		16U
#define SYS0_TMUTE4_MED_MASK		0x00070000U
#define SYS0_TMUTE4_MIN_SHIFT		13U
#define SYS0_TMUTE4_MIN_MASK		0x0000E000U
#define SYS0_TMUTE4_DCDCLOAD_SHIFT	11U
#define SYS0_TMUTE4_DCDCLOAD_MASK	0x00001800U
#define SYS0_TMUTE4_IPEAK_SHIFT		8U
#define SYS0_TMUTE4_IPEAK_MASK		0x00000700U
#define SYS0_TMUTE4_DTIME_SHIFT		6U
#define SYS0_TMUTE4_DTIME_MASK		0x000000C0U
#define SYS0_TMUTE4_LENSEL_SHIFT	3U
#define SYS0_TMUTE4_LENSEL_MASK		0x00000038U
#define SYS0_TMUTE4_HENSEL_SHIFT	0U
#define SYS0_TMUTE4_HENSEL_MASK		0x00000007U

/* --- SYS0_TMUTE5 fields -------------------------------------------------- */

#define SYS0_TMUTE5_DCDCDRVDS_SHIFT	10U
#define SYS0_TMUTE5_DCDCDRVDS_MASK	0x00001C00U
#define SYS0_TMUTE5_GLDOISCLR_SHIFT	5U
#define SYS0_TMUTE5_GLDOISCLR_MASK	0x000003E0U
#define SYS0_TMUTE5_GLDOISSET_SHIFT	0U
#define SYS0_TMUTE5_GLDOISSET_MASK	0x0000001FU

/**@}*/

#endif /* LIBOPENCM3_CC23XX_SYS0_H */
