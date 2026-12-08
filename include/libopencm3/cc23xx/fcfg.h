/** @defgroup fcfg_defines FCFG Defines
 *
 * @brief <b>TI CC23xx Factory Configuration (FCFG) Memory Offsets</b>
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

#ifndef LIBOPENCM3_CC23XX_FCFG_H
#define LIBOPENCM3_CC23XX_FCFG_H

#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- FCFG byte offsets (within 1 KiB sector at 0x4E000000) --------------- */

/** 64-bit unique device UUID */
#define FCFG_DEVICE_INFO_UUID_ADDR	(FCFG_BASE + 0x050U)
/** 48-bit factory-programmed BLE public address */
#define FCFG_DEVICE_INFO_BLE_ADDR	(FCFG_BASE + 0x058U)
/** 64-bit factory-programmed IEEE MAC address */
#define FCFG_DEVICE_INFO_MAC_ADDR	(FCFG_BASE + 0x060U)
/** 128-bit die identifier */
#define FCFG_DEVICE_INFO_DIE_ID_ADDR	(FCFG_BASE + 0x068U)
/** 32-bit PARTID register */
#define FCFG_DEVICE_INFO_PART_ID	MMIO32(FCFG_BASE + 0x07CU)

/** Extended app trims ATE FT trimState (layout revision >= 4) */
#define FCFG_TRIM_STATE_REV4		MMIO8(FCFG_BASE + 0x32FU)
/** Application trims layout revision byte */
#define FCFG_APP_TRIMS_REVISION		MMIO8(FCFG_BASE + 0x330U)
/** Legacy ATE FT trimState (layout revision < 4) */
#define FCFG_TRIM_STATE_LEGACY		MMIO8(FCFG_BASE + 0x3AFU)

/* --- FCFG ADC calibration trim words ------------------------------------- */

/** ADC offset trims (four signed 8-bit values) */
#define FCFG_ADC_OFFSET			MMIO32(FCFG_BASE + 0x384U)
#define FCFG_ADC_OFFSET_VDDS_SHIFT	0U
#define FCFG_ADC_OFFSET_EXTREF_SHIFT	8U
#define FCFG_ADC_OFFSET_INTREF2P5V_SHIFT 16U
#define FCFG_ADC_OFFSET_INTREF1P4V_SHIFT 24U
#define FCFG_ADC_OFFSET_MASK		0xFFU

/** ADC gain word 0 (VDDS and EXTREF, Q15 unsigned 16-bit) */
#define FCFG_ADC_GAIN0			MMIO32(FCFG_BASE + 0x388U)
#define FCFG_ADC_GAIN0_VDDS_SHIFT	0U
#define FCFG_ADC_GAIN0_EXTREF_SHIFT	16U

/** ADC gain word 1 (INTREF 2.5V and 1.4V, Q15 unsigned 16-bit) */
#define FCFG_ADC_GAIN1			MMIO32(FCFG_BASE + 0x38CU)
#define FCFG_ADC_GAIN1_INTREF2P5V_SHIFT	0U
#define FCFG_ADC_GAIN1_INTREF1P4V_SHIFT	16U
#define FCFG_ADC_GAIN_MASK		0xFFFFU

/**@}*/

#endif /* LIBOPENCM3_CC23XX_FCFG_H */
