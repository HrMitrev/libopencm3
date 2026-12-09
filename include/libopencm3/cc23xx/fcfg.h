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
#define FCFG_ADC_OFFSET				MMIO32(FCFG_BASE + 0x384U)
#define FCFG_ADC_OFFSET_VDDS_SHIFT		0U
#define FCFG_ADC_OFFSET_EXTREF_SHIFT		8U
#define FCFG_ADC_OFFSET_INTREF2P5V_SHIFT	16U
#define FCFG_ADC_OFFSET_INTREF1P4V_SHIFT	24U
#define FCFG_ADC_OFFSET_MASK			0xFFU

/** ADC gain word 0 (VDDS and EXTREF, Q15 unsigned 16-bit) */
#define FCFG_ADC_GAIN0			MMIO32(FCFG_BASE + 0x388U)
#define FCFG_ADC_GAIN0_VDDS_SHIFT	0U
#define FCFG_ADC_GAIN0_EXTREF_SHIFT	16U

/** ADC gain word 1 (INTREF 2.5V and 1.4V, Q15 unsigned 16-bit) */
#define FCFG_ADC_GAIN1			MMIO32(FCFG_BASE + 0x38CU)
#define FCFG_ADC_GAIN1_INTREF2P5V_SHIFT	0U
#define FCFG_ADC_GAIN1_INTREF1P4V_SHIFT	16U
#define FCFG_ADC_GAIN_MASK		0xFFFFU

/* --- FCFG radio front-end trims (appTrims.cc23x0r5 at +0x334) ------------ */

#define FCFG_RF_PA0			MMIO16(FCFG_BASE + 0x334U)
#define FCFG_RF_ATSTREFH		MMIO16(FCFG_BASE + 0x336U)
#define FCFG_RF_LNA			MMIO16(FCFG_BASE + 0x338U)
#define FCFG_RF_IFAMPRFLDO		MMIO16(FCFG_BASE + 0x33AU)
#define FCFG_RF_DIVLDO			MMIO16(FCFG_BASE + 0x33CU)
#define FCFG_RF_TDCLDO			MMIO16(FCFG_BASE + 0x33EU)
#define FCFG_RF_DCOLDO0			MMIO16(FCFG_BASE + 0x340U)
#define FCFG_RF_IFADCALDO		MMIO16(FCFG_BASE + 0x342U)
#define FCFG_RF_IFADCDLDO		MMIO16(FCFG_BASE + 0x344U)
#define FCFG_RF_DCO			MMIO16(FCFG_BASE + 0x346U)
#define FCFG_RF_IFADCQUANT(bw)		MMIO16(FCFG_BASE + 0x348U + ((bw) * 8U))
#define FCFG_RF_IFADC0(bw)		MMIO16(FCFG_BASE + 0x34AU + ((bw) * 8U))
#define FCFG_RF_IFADC1(bw)		MMIO16(FCFG_BASE + 0x34CU + ((bw) * 8U))
#define FCFG_RF_IFADCLF(bw)		MMIO16(FCFG_BASE + 0x34EU + ((bw) * 8U))
#define FCFG_RF_EXT_TRIM1		MMIO32(FCFG_BASE + 0x358U)
#define FCFG_RF_EXT_TRIM0		MMIO32(FCFG_BASE + 0x35CU)
#define FCFG_RF_RSSI_OFFSET		MMIO8(FCFG_BASE + 0x360U)
#define FCFG_RF_DEMIQMC0		MMIO16(FCFG_BASE + 0x362U)
#define FCFG_RF_IFAMPRFLDO_BW(bw)	MMIO8(FCFG_BASE + 0x366U + (bw))

/* FCFG_RF_EXT_TRIM1 field shifts and unshifted masks */
#define FCFG_RF_EXT1_RTRIM_MIN_SHIFT	0U
#define FCFG_RF_EXT1_RTRIM_MAX_SHIFT	2U
#define FCFG_RF_EXT1_DIVLDO_MIN_SHIFT	4U
#define FCFG_RF_EXT1_DIVLDO_MAX_SHIFT	6U
#define FCFG_RF_EXT1_TDCLDO_MIN_SHIFT	8U
#define FCFG_RF_EXT1_TDCLDO_MAX_SHIFT	10U
#define FCFG_RF_EXT1_TTHRL_SHIFT	12U
#define FCFG_RF_EXT1_TTHRH_SHIFT	14U
#define FCFG_RF_EXT1_DCOLDO_FMIN_SHIFT	24U
#define FCFG_RF_EXT1_DCOLDO_FMAX_SHIFT	26U
#define FCFG_RF_EXT1_DCOLDO_SMIN_SHIFT	28U
#define FCFG_RF_EXT1_DCOLDO_SMAX_SHIFT	30U
#define FCFG_RF_EXT1_FIELD2_MASK	0x03U

/* FCFG_RF_EXT_TRIM0 signed 4-bit field shifts and unshifted mask */
#define FCFG_RF_EXT0_RSSI_TCOMP_SHIFT	0U
#define FCFG_RF_EXT0_MAGN_TCOMP_SHIFT	4U
#define FCFG_RF_EXT0_MAGN_OFF_SHIFT	8U
#define FCFG_RF_EXT0_AGCTHR_TC_SHIFT	16U
#define FCFG_RF_EXT0_AGCTHR_OFF_SHIFT	20U
#define FCFG_RF_EXT0_LOWGAIN_SHIFT	24U
#define FCFG_RF_EXT0_HIGHGAIN_SHIFT	28U
#define FCFG_RF_EXT0_FIELD4_MASK	0x0FU

/**@}*/

#endif /* LIBOPENCM3_CC23XX_FCFG_H */
