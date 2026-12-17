/** @defgroup fcfg_defines FCFG Defines
 *
 * @brief <b>TI CC23xx Factory Configuration (FCFG) Memory Offsets and
 * Trims</b>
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

/* --- FCFG permissions and device info (sector at 0x4E000000) ------------- */

/** Device permissions word (combined restrictively with CCFG) */
#define FCFG_PERMISSIONS		MMIO32(FCFG_BASE + 0x048U)
#define FCFG_PERMISSION_ALLOW		0xAU
#define FCFG_PERMISSION_FORBID		0x0U

/** Miscellaneous configuration word (SACI timeout exponent) */
#define FCFG_MISC			MMIO32(FCFG_BASE + 0x04CU)

/** 64-bit unique device UUID address */
#define FCFG_DEVICE_INFO_UUID_ADDR	(FCFG_BASE + 0x050U)
/** 48-bit factory-programmed BLE public address */
#define FCFG_DEVICE_INFO_BLE_ADDR	(FCFG_BASE + 0x058U)
/** 64-bit factory-programmed IEEE MAC address */
#define FCFG_DEVICE_INFO_MAC_ADDR	(FCFG_BASE + 0x060U)
/** 128-bit die identifier address */
#define FCFG_DEVICE_INFO_DIE_ID_ADDR	(FCFG_BASE + 0x068U)
/** 32-bit PARTID word (part, variant, minorRev, majorRev, valid) */
#define FCFG_DEVICE_INFO_PART_ID	MMIO32(FCFG_BASE + 0x07CU)

/* --- FCFG flash write/erase protection ----------------------------------- */

/** Main flash sectors 0..31 write/erase protection mask */
#define FCFG_FLASH_PROT_SECTORS_0_31	MMIO32(FCFG_BASE + 0x080U)
/** Main flash sectors 32..255 write/erase protection mask (8 sectors/bit) */
#define FCFG_FLASH_PROT_SECTORS_32_255	MMIO32(FCFG_BASE + 0x084U)
/** Auxiliary flash sectors (CCFG/FCFG/ENGR) write/erase protection mask */
#define FCFG_FLASH_PROT_AUX_SECTORS	MMIO32(FCFG_BASE + 0x088U)
#define FCFG_FLASH_PROT_AUX_CCFG	BIT0
#define FCFG_FLASH_PROT_AUX_FCFG	BIT1
#define FCFG_FLASH_PROT_AUX_ENGR	BIT2

/* --- FCFG application trims header & trim state -------------------------- */

/** Extended app trims ATE FT trimState (layout revision >= 4) */
#define FCFG_TRIM_STATE_REV4		MMIO8(FCFG_BASE + 0x32FU)
/** Application trims layout revision byte */
#define FCFG_APP_TRIMS_REVISION		MMIO8(FCFG_BASE + 0x330U)
/** Legacy ATE FT trimState (layout revision < 4) */
#define FCFG_TRIM_STATE_LEGACY		MMIO8(FCFG_BASE + 0x3AFU)

/* --- FCFG radio front-end trims (appTrims.cc23x0r5 at +0x334) ------------ */

/** LRFDRFE PA0 trim word */
#define FCFG_RF_PA0			MMIO16(FCFG_BASE + 0x334U)
/** LRFDRFE ATSTREFH trim word */
#define FCFG_RF_ATSTREFH		MMIO16(FCFG_BASE + 0x336U)
/** LRFDRFE LNA trim word */
#define FCFG_RF_LNA			MMIO16(FCFG_BASE + 0x338U)
/** LRFDRFE IFAMPRFLDO trim word */
#define FCFG_RF_IFAMPRFLDO		MMIO16(FCFG_BASE + 0x33AU)
/** LRFDRFE DIVLDO trim word */
#define FCFG_RF_DIVLDO			MMIO16(FCFG_BASE + 0x33CU)
/** LRFDRFE TDCLDO trim word */
#define FCFG_RF_TDCLDO			MMIO16(FCFG_BASE + 0x33EU)
/** LRFDRFE DCOLDO0 trim word */
#define FCFG_RF_DCOLDO0			MMIO16(FCFG_BASE + 0x340U)
/** LRFDRFE IFADCALDO trim word */
#define FCFG_RF_IFADCALDO		MMIO16(FCFG_BASE + 0x342U)
/** LRFDRFE IFADCDLDO trim word */
#define FCFG_RF_IFADCDLDO		MMIO16(FCFG_BASE + 0x344U)
/** LRFDRFE DCO tail resistor trim word */
#define FCFG_RF_DCO			MMIO16(FCFG_BASE + 0x346U)
/** LRFDRFE IFADCQUANT trim word (bw = 0 normal, 1 wide-bandwidth) */
#define FCFG_RF_IFADCQUANT(bw)		MMIO16(FCFG_BASE + 0x348U + ((bw) * 8U))
/** LRFDRFE IFADC0 trim word (bw = 0 normal, 1 wide-bandwidth) */
#define FCFG_RF_IFADC0(bw)		MMIO16(FCFG_BASE + 0x34AU + ((bw) * 8U))
/** LRFDRFE IFADC1 trim word (bw = 0 normal, 1 wide-bandwidth) */
#define FCFG_RF_IFADC1(bw)		MMIO16(FCFG_BASE + 0x34CU + ((bw) * 8U))
/** LRFDRFE IFADCLF trim word (bw = 0 normal, 1 wide-bandwidth) */
#define FCFG_RF_IFADCLF(bw)		MMIO16(FCFG_BASE + 0x34EU + ((bw) * 8U))
/** LRFDRFE extended trim word 1 (RTRIM, synth LDO, HFXT PD, DCOLDO offsets) */
#define FCFG_RF_EXT_TRIM1		MMIO32(FCFG_BASE + 0x358U)
/** LRFDRFE extended trim word 0 (RSSI/AGC temperature & fab offsets) */
#define FCFG_RF_EXT_TRIM0		MMIO32(FCFG_BASE + 0x35CU)
/** Front-end 0 RSSI offset byte */
#define FCFG_RF_RSSI_OFFSET		MMIO8(FCFG_BASE + 0x360U)
/** Front-end 0 RSSI trim status byte (bit 0 = trimCompleteN) */
#define FCFG_RF_RSSI_STATUS		MMIO8(FCFG_BASE + 0x361U)
/** IQ mismatch compensation trim word (DEMIQMC0) */
#define FCFG_RF_DEMIQMC0		MMIO16(FCFG_BASE + 0x362U)
/** IFAMP AAFCAP trim byte (bw = 0 normal, 1 wide-bandwidth) */
#define FCFG_RF_IFAMPRFLDO_BW(bw)	MMIO8(FCFG_BASE + 0x366U + (bw))

/* FCFG_RF_EXT_TRIM1 field shifts and pre-shifted masks */
#define FCFG_RF_EXT1_RTRIM_MIN_SHIFT	0U
#define FCFG_RF_EXT1_RTRIM_MIN_MASK	(0x03U << FCFG_RF_EXT1_RTRIM_MIN_SHIFT)
#define FCFG_RF_EXT1_RTRIM_MAX_SHIFT	2U
#define FCFG_RF_EXT1_RTRIM_MAX_MASK	(0x03U << FCFG_RF_EXT1_RTRIM_MAX_SHIFT)
#define FCFG_RF_EXT1_DIVLDO_MIN_SHIFT	4U
#define FCFG_RF_EXT1_DIVLDO_MIN_MASK	(0x03U << FCFG_RF_EXT1_DIVLDO_MIN_SHIFT)
#define FCFG_RF_EXT1_DIVLDO_MAX_SHIFT	6U
#define FCFG_RF_EXT1_DIVLDO_MAX_MASK	(0x03U << FCFG_RF_EXT1_DIVLDO_MAX_SHIFT)
#define FCFG_RF_EXT1_TDCLDO_MIN_SHIFT	8U
#define FCFG_RF_EXT1_TDCLDO_MIN_MASK	(0x03U << FCFG_RF_EXT1_TDCLDO_MIN_SHIFT)
#define FCFG_RF_EXT1_TDCLDO_MAX_SHIFT	10U
#define FCFG_RF_EXT1_TDCLDO_MAX_MASK	(0x03U << FCFG_RF_EXT1_TDCLDO_MAX_SHIFT)
#define FCFG_RF_EXT1_TTHRL_SHIFT	12U
#define FCFG_RF_EXT1_TTHRL_MASK		(0x03U << FCFG_RF_EXT1_TTHRL_SHIFT)
#define FCFG_RF_EXT1_TTHRH_SHIFT	14U
#define FCFG_RF_EXT1_TTHRH_MASK		(0x03U << FCFG_RF_EXT1_TTHRH_SHIFT)
#define FCFG_RF_EXT1_HFXT_PD_ERR_SHIFT	16U
#define FCFG_RF_EXT1_HFXT_PD_ERR_MASK	0x00FF0000U
#define FCFG_RF_EXT1_DCOLDO_FMIN_SHIFT	24U
#define FCFG_RF_EXT1_DCOLDO_FMIN_MASK	(0x03U << \
					 FCFG_RF_EXT1_DCOLDO_FMIN_SHIFT)
#define FCFG_RF_EXT1_DCOLDO_FMAX_SHIFT	26U
#define FCFG_RF_EXT1_DCOLDO_FMAX_MASK	(0x03U << \
					 FCFG_RF_EXT1_DCOLDO_FMAX_SHIFT)
#define FCFG_RF_EXT1_DCOLDO_SMIN_SHIFT	28U
#define FCFG_RF_EXT1_DCOLDO_SMIN_MASK	(0x03U << \
					 FCFG_RF_EXT1_DCOLDO_SMIN_SHIFT)
#define FCFG_RF_EXT1_DCOLDO_SMAX_SHIFT	30U
#define FCFG_RF_EXT1_DCOLDO_SMAX_MASK	(0x03U << \
					 FCFG_RF_EXT1_DCOLDO_SMAX_SHIFT)

/* FCFG_RF_EXT_TRIM0 signed 4-bit field shifts and pre-shifted masks */
#define FCFG_RF_EXT0_RSSI_TCOMP_SHIFT	0U
#define FCFG_RF_EXT0_RSSI_TCOMP_MASK	(0x0FU << FCFG_RF_EXT0_RSSI_TCOMP_SHIFT)
#define FCFG_RF_EXT0_MAGN_TCOMP_SHIFT	4U
#define FCFG_RF_EXT0_MAGN_TCOMP_MASK	(0x0FU << FCFG_RF_EXT0_MAGN_TCOMP_SHIFT)
#define FCFG_RF_EXT0_MAGN_OFF_SHIFT	8U
#define FCFG_RF_EXT0_MAGN_OFF_MASK	(0x0FU << FCFG_RF_EXT0_MAGN_OFF_SHIFT)
#define FCFG_RF_EXT0_AGCTHR_TC_SHIFT	16U
#define FCFG_RF_EXT0_AGCTHR_TC_MASK	(0x0FU << FCFG_RF_EXT0_AGCTHR_TC_SHIFT)
#define FCFG_RF_EXT0_AGCTHR_OFF_SHIFT	20U
#define FCFG_RF_EXT0_AGCTHR_OFF_MASK	(0x0FU << FCFG_RF_EXT0_AGCTHR_OFF_SHIFT)
#define FCFG_RF_EXT0_LOWGAIN_SHIFT	24U
#define FCFG_RF_EXT0_LOWGAIN_MASK	(0x0FU << FCFG_RF_EXT0_LOWGAIN_SHIFT)
#define FCFG_RF_EXT0_HIGHGAIN_SHIFT	28U
#define FCFG_RF_EXT0_HIGHGAIN_MASK	(0x0FU << FCFG_RF_EXT0_HIGHGAIN_SHIFT)

/* --- FCFG temperature diode & miscellaneous trims ------------------------ */

/** AUX temperature diode 30 C ground calibration word */
#define FCFG_AUX_DIODE_30C_GND		MMIO16(FCFG_BASE + 0x368U)
/** AUX temperature diode 30 C voltage calibration word */
#define FCFG_AUX_DIODE_30C_VOLT		MMIO16(FCFG_BASE + 0x36AU)
/** AUX temperature diode 125 C ground calibration word */
#define FCFG_AUX_DIODE_125C_GND		MMIO16(FCFG_BASE + 0x36CU)
/** AUX temperature diode 125 C voltage calibration word */
#define FCFG_AUX_DIODE_125C_VOLT	MMIO16(FCFG_BASE + 0x36EU)

/** Miscellaneous trim word 0 (LFOSC PPM & BATMON temp delta) */
#define FCFG_MISC0			MMIO32(FCFG_BASE + 0x370U)
#define FCFG_MISC0_LFOSC_PPM_RTN_SHIFT	0U
#define FCFG_MISC0_LFOSC_PPM_RTN_MASK	0x000000FFU
#define FCFG_MISC0_LFOSC_PPM_MID_SHIFT	8U
#define FCFG_MISC0_LFOSC_PPM_MID_MASK	0x0000FF00U
#define FCFG_MISC0_LFOSC_PPM_EXT_SHIFT	16U
#define FCFG_MISC0_LFOSC_PPM_EXT_MASK	0x00FF0000U
#define FCFG_MISC0_BATMON_DELTA_SHIFT	24U
#define FCFG_MISC0_BATMON_DELTA_MASK	0xFF000000U

/* --- FCFG ADC calibration trim words ------------------------------------- */

/** ADC offset trims (four signed 8-bit values) */
#define FCFG_ADC_OFFSET				MMIO32(FCFG_BASE + 0x384U)
#define FCFG_ADC_OFFSET_VDDS_SHIFT		0U
#define FCFG_ADC_OFFSET_VDDS_MASK		0x000000FFU
#define FCFG_ADC_OFFSET_EXTREF_SHIFT		8U
#define FCFG_ADC_OFFSET_EXTREF_MASK		0x0000FF00U
#define FCFG_ADC_OFFSET_INTREF2P5V_SHIFT	16U
#define FCFG_ADC_OFFSET_INTREF2P5V_MASK		0x00FF0000U
#define FCFG_ADC_OFFSET_INTREF1P4V_SHIFT	24U
#define FCFG_ADC_OFFSET_INTREF1P4V_MASK		0xFF000000U

/** ADC gain word 0 (VDDS and EXTREF, Q15 unsigned 16-bit) */
#define FCFG_ADC_GAIN0				MMIO32(FCFG_BASE + 0x388U)
#define FCFG_ADC_GAIN0_VDDS_SHIFT		0U
#define FCFG_ADC_GAIN0_VDDS_MASK		0x0000FFFFU
#define FCFG_ADC_GAIN0_EXTREF_SHIFT		16U
#define FCFG_ADC_GAIN0_EXTREF_MASK		0xFFFF0000U

/** ADC gain word 1 (INTREF 2.5V and 1.4V, Q15 unsigned 16-bit) */
#define FCFG_ADC_GAIN1				MMIO32(FCFG_BASE + 0x38CU)
#define FCFG_ADC_GAIN1_INTREF2P5V_SHIFT		0U
#define FCFG_ADC_GAIN1_INTREF2P5V_MASK		0x0000FFFFU
#define FCFG_ADC_GAIN1_INTREF1P4V_SHIFT		16U
#define FCFG_ADC_GAIN1_INTREF1P4V_MASK		0xFFFF0000U

/* --- FCFG bootloader configuration, CRC, and lifecycle ------------------- */

/** Default bootloader VTOR pointer */
#define FCFG_BOOT_CFG_PBLDR_VTOR	MMIO32(FCFG_BASE + 0x3B0U)
/** Serial ROM bootloader parameter word */
#define FCFG_BOOT_CFG_BLDR_PARAM	MMIO32(FCFG_BASE + 0x3B4U)
/** CRC32 across FCFG body (after criticalTrim through res1) */
#define FCFG_CRC32			MMIO32(FCFG_BASE + 0x3BCU)
/** Lifecycle state word n (n = 0..3) */
#define FCFG_LIFECYCLE(n)		MMIO32(FCFG_BASE + 0x3C0U + ((n) * 4U))
#define FCFG_LIFECYCLE_SET32		0x41008002U
#define FCFG_LIFECYCLE_UNSET32		0x41FFFFFFU

/**@}*/

#endif /* LIBOPENCM3_CC23XX_FCFG_H */
