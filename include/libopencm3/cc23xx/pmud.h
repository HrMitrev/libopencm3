/** @defgroup pmud_defines PMUD Defines
 *
 * @brief <b>TI CC23xx Power Management Unit Digital (PMUD / BATMON)
 * Registers and API</b>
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

#ifndef LIBOPENCM3_CC23XX_PMUD_H
#define LIBOPENCM3_CC23XX_PMUD_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- PMUD registers ------------------------------------------------------ */

/** BATMON Control Register */
#define PMUD_CTL			MMIO32(PMUD_BASE + 0x000U)
/** BATMON Measurement Period Configuration Register */
#define PMUD_MEASCFG			MMIO32(PMUD_BASE + 0x004U)
/** Last Measured Battery Voltage Register (3.8 fixed-point V) */
#define PMUD_BAT			MMIO32(PMUD_BASE + 0x028U)
/** Battery Measurement Update Status Register (write 1 to clear) */
#define PMUD_BATUPD			MMIO32(PMUD_BASE + 0x02CU)
/** Last Measured Temperature Register (signed 9.2 fixed-point degC) */
#define PMUD_TEMP			MMIO32(PMUD_BASE + 0x030U)
/** Temperature Measurement Update Status Register (write 1 to clear) */
#define PMUD_TEMPUPD			MMIO32(PMUD_BASE + 0x034U)
/** BATMON Event Mask Register */
#define PMUD_EVENTMASK			MMIO32(PMUD_BASE + 0x048U)
/** BATMON Event Status / Clear Register (write 1 to clear) */
#define PMUD_EVENT			MMIO32(PMUD_BASE + 0x04CU)
/** Battery Voltage Upper Limit Register (3.8 fixed-point V) */
#define PMUD_BATTUL			MMIO32(PMUD_BASE + 0x050U)
/** Battery Voltage Lower Limit Register (3.8 fixed-point V) */
#define PMUD_BATTLL			MMIO32(PMUD_BASE + 0x054U)
/** Temperature Upper Limit Register (signed 9.2 fixed-point degC) */
#define PMUD_TEMPUL			MMIO32(PMUD_BASE + 0x058U)
/** Temperature Lower Limit Register (signed 9.2 fixed-point degC) */
#define PMUD_TEMPLL			MMIO32(PMUD_BASE + 0x05CU)
/** Internal Reference System Configuration Register */
#define PMUD_PREFSYS			MMIO32(PMUD_BASE + 0x080U)
/** Internal Power Regulator Control Register 0 */
#define PMUD_PREG0			MMIO32(PMUD_BASE + 0x090U)
/** Internal Power Regulator Control Register 1 */
#define PMUD_PREG1			MMIO32(PMUD_BASE + 0x094U)
/** Internal Power Regulator Control Register 2 */
#define PMUD_PREG2			MMIO32(PMUD_BASE + 0x098U)
/** DCDC Load Meter and Adaptive IPEAK Configuration Register */
#define PMUD_DCDCCFG			MMIO32(PMUD_BASE + 0x09CU)
/** DCDC Status Register */
#define PMUD_DCDCSTAT			MMIO32(PMUD_BASE + 0x0A0U)

/* --- PMUD_CTL fields ----------------------------------------------------- */

/** Enable hysteresis on battery and temperature measurements
 * (keep disabled on CC23xx to avoid temperature measurement inaccuracy).
 */
#define PMUD_CTL_HYST_EN		BIT2
/** Enable calculation block (converts raw measurements to V / degC) */
#define PMUD_CTL_CALC_EN		BIT1
/** Enable analog measurement block (battery voltage and temperature) */
#define PMUD_CTL_MEAS_EN		BIT0

/* --- PMUD_MEASCFG fields ------------------------------------------------- */

/** Measurement cycle period field */
#define PMUD_MEASCFG_PER_SHIFT		0U
#define PMUD_MEASCFG_PER_MASK		0x00000003U
#define PMUD_MEASCFG_PER_CONT		0x00000000U
#define PMUD_MEASCFG_PER_8CYC		0x00000001U
#define PMUD_MEASCFG_PER_16CYC		0x00000002U
#define PMUD_MEASCFG_PER_32CYC		0x00000003U

/* --- PMUD_BAT / PMUD_BATTUL / PMUD_BATTLL fields ------------------------- */

/** Integer voltage part (3-bit unsigned, volts) */
#define PMUD_BAT_INT_SHIFT		8U
#define PMUD_BAT_INT_MASK		0x00000700U
/** Fractional voltage part (8-bit unsigned, 1/256 V steps) */
#define PMUD_BAT_FRAC_SHIFT		0U
#define PMUD_BAT_FRAC_MASK		0x000000FFU
/** Combined 3.8 fixed-point battery voltage field mask */
#define PMUD_BAT_MASK			0x000007FFU

/* --- PMUD_BATUPD / PMUD_TEMPUPD fields ----------------------------------- */

/** New battery measurement available (write 1 to clear) */
#define PMUD_BATUPD_STA			BIT0
/** New temperature measurement available (write 1 to clear) */
#define PMUD_TEMPUPD_STA		BIT0

/* --- PMUD_TEMP / PMUD_TEMPUL / PMUD_TEMPLL fields ------------------------ */

/** Integer temperature part (9-bit signed two's complement, degC) */
#define PMUD_TEMP_INT_SHIFT		8U
#define PMUD_TEMP_INT_MASK		0x0001FF00U
/** Fractional temperature part (2-bit unsigned, 0.25 degC steps) */
#define PMUD_TEMP_FRAC_SHIFT		6U
#define PMUD_TEMP_FRAC_MASK		0x000000C0U
/** Combined signed 9.2 fixed-point temperature field mask */
#define PMUD_TEMP_MASK			0x0001FFC0U

/* --- PMUD_EVENT / PMUD_EVENTMASK flags ----------------------------------- */

/** @defgroup pmud_events PMUD BATMON event flags
 * @{*/
/** New temperature measurement ready (alias of PMUD_TEMPUPD.STA) */
#define PMUD_EVENT_TEMP_UPDATE		BIT5
/** New battery measurement ready (alias of PMUD_BATUPD.STA) */
#define PMUD_EVENT_BATT_UPDATE		BIT4
/** Temperature fell below TEMPLL */
#define PMUD_EVENT_TEMP_BELOW_LL	BIT3
/** Temperature rose above TEMPUL */
#define PMUD_EVENT_TEMP_OVER_UL		BIT2
/** Battery voltage fell below BATTLL */
#define PMUD_EVENT_BATT_BELOW_LL	BIT1
/** Battery voltage rose above BATTUL */
#define PMUD_EVENT_BATT_OVER_UL		BIT0
/** All PMUD BATMON event flags */
#define PMUD_EVENT_ALL			0x0000003FU
/**@}*/

/* --- PMUD_PREFSYS fields ------------------------------------------------- */

#define PMUD_PREFSYS_SPARE_SHIFT	11U
#define PMUD_PREFSYS_SPARE_MASK		0x0000F800U
#define PMUD_PREFSYS_TEST10		BIT10
#define PMUD_PREFSYS_TEST9		BIT9
#define PMUD_PREFSYS_TEST8		BIT8
#define PMUD_PREFSYS_TEST7		BIT7
#define PMUD_PREFSYS_TEST6		BIT6
#define PMUD_PREFSYS_TEST5		BIT5
#define PMUD_PREFSYS_TEST4		BIT4
#define PMUD_PREFSYS_TEST3		BIT3
#define PMUD_PREFSYS_TEST2		BIT2
#define PMUD_PREFSYS_TEST1		BIT1
#define PMUD_PREFSYS_TEST0		BIT0

/* --- PMUD_PREG0 fields --------------------------------------------------- */

#define PMUD_PREG0_LOW_IPEAK_DIS	BIT11
#define PMUD_PREG0_SOCLDO_ITESTEN	BIT10
#define PMUD_PREG0_SOCLDO_ATBSEL_SHIFT	7U
#define PMUD_PREG0_SOCLDO_ATBSEL_MASK	0x00000380U
#define PMUD_PREG0_UDIGLDO_ATBSEL_SHIFT	5U
#define PMUD_PREG0_UDIGLDO_ATBSEL_MASK	0x00000060U
#define PMUD_PREG0_DIGLDO_ATBSEL_SHIFT	2U
#define PMUD_PREG0_DIGLDO_ATBSEL_MASK	0x0000001CU
#define PMUD_PREG0_SPARE		BIT1
#define PMUD_PREG0_UDIGLDO_EN		BIT0

/* --- PMUD_PREG1 fields --------------------------------------------------- */

#define PMUD_PREG1_TEST_DCDC_NMOS	BIT19
#define PMUD_PREG1_TEST_DCDC_PMOS	BIT18
#define PMUD_PREG1_DITHER_EN		BIT17
#define PMUD_PREG1_GLDO_AON		BIT16
#define PMUD_PREG1_RCHG_BLK_VTRIG_EN	BIT15
#define PMUD_PREG1_RCHG_BLK_ATEST_EN	BIT14
#define PMUD_PREG1_RCHG_FORCE_SAMP_VREF	BIT13
#define PMUD_PREG1_RCHG_COMP_CLK_DIS	BIT12
#define PMUD_PREG1_SPARE		BIT7
#define PMUD_PREG1_VDDR_ATBSEL		BIT6
#define PMUD_PREG1_GLDO_EA_BIAS_DIS	BIT5
#define PMUD_PREG1_GLDO_ATBSEL_SHIFT	1U
#define PMUD_PREG1_GLDO_ATBSEL_MASK	0x0000001EU

/* --- PMUD_PREG2 fields --------------------------------------------------- */

#define PMUD_PREG2_RSTNMASK		BIT5
#define PMUD_PREG2_DCDC_RCHG_ATBSEL	BIT4
#define PMUD_PREG2_PMUREG_ATBSEL_SHIFT	0U
#define PMUD_PREG2_PMUREG_ATBSEL_MASK	0x0000000FU

/* --- PMUD_DCDCCFG fields ------------------------------------------------- */

/** DCDC load meter high threshold percentage (1..100) */
#define PMUD_DCDCCFG_LM_HIGHTH_SHIFT	16U
#define PMUD_DCDCCFG_LM_HIGHTH_MASK	0x007F0000U
/** DCDC load meter low threshold percentage (1..100) */
#define PMUD_DCDCCFG_LM_LOWTH_SHIFT	8U
#define PMUD_DCDCCFG_LM_LOWTH_MASK	0x00007F00U
/** Enable hardware adaptive IPEAK adjustment */
#define PMUD_DCDCCFG_ADP_IPEAK_EN	BIT4
/** Enable DCDC load meter */
#define PMUD_DCDCCFG_LMEN		BIT0

/* --- PMUD_DCDCSTAT fields ------------------------------------------------ */

/** Current DCDC IPEAK value */
#define PMUD_DCDCSTAT_IPEAK_SHIFT	8U
#define PMUD_DCDCSTAT_IPEAK_MASK	0x00000700U
/** Current DCDC load meter percentage (1..100) */
#define PMUD_DCDCSTAT_LOAD_SHIFT	0U
#define PMUD_DCDCSTAT_LOAD_MASK		0x0000007FU

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void pmud_enable(void);
void pmud_disable(void);
void pmud_set_meas_period(uint32_t period);

bool pmud_battery_is_updated(void);
void pmud_wait_battery_ready(void);
void pmud_clear_battery_updated(void);
uint32_t pmud_get_battery_raw(void);
uint16_t pmud_get_battery_mv(void);
void pmud_set_battery_upper_limit_mv(uint16_t mv);
void pmud_set_battery_lower_limit_mv(uint16_t mv);

bool pmud_temperature_is_updated(void);
void pmud_wait_temperature_ready(void);
void pmud_clear_temperature_updated(void);
int16_t pmud_get_temperature_raw_quarter_c(void);
int16_t pmud_get_temperature_c(void);
void pmud_set_temperature_upper_limit_c(int16_t temp_c);
void pmud_set_temperature_lower_limit_c(int16_t temp_c);

void pmud_enable_events(uint32_t mask);
void pmud_disable_events(uint32_t mask);
uint32_t pmud_get_event_status(bool masked);
void pmud_clear_events(uint32_t mask);

void pmud_enable_dcdc_load_meter(void);
void pmud_disable_dcdc_load_meter(void);
void pmud_configure_dcdc_adaptive_ipeak(bool enable, uint8_t low_th,
					uint8_t high_th);
uint8_t pmud_get_dcdc_load(void);
uint8_t pmud_get_dcdc_ipeak(void);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_PMUD_H */
