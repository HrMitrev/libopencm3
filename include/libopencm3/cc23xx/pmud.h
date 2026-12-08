/** @defgroup pmud_defines PMUD Defines
 *
 * @brief <b>TI CC23xx Power Management Unit Digital (PMUD / BATMON) Registers and API</b>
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

#define PMUD_CTL			MMIO32(PMUD_BASE + 0x000U)
#define PMUD_MEASCFG			MMIO32(PMUD_BASE + 0x004U)
#define PMUD_BAT			MMIO32(PMUD_BASE + 0x028U)
#define PMUD_BATUPD			MMIO32(PMUD_BASE + 0x02CU)
#define PMUD_TEMP			MMIO32(PMUD_BASE + 0x030U)
#define PMUD_TEMPUPD			MMIO32(PMUD_BASE + 0x034U)
#define PMUD_EVENTMASK			MMIO32(PMUD_BASE + 0x048U)
#define PMUD_EVENT			MMIO32(PMUD_BASE + 0x04CU)
#define PMUD_BATTUL			MMIO32(PMUD_BASE + 0x050U)
#define PMUD_BATTLL			MMIO32(PMUD_BASE + 0x054U)
#define PMUD_TEMPUL			MMIO32(PMUD_BASE + 0x058U)
#define PMUD_TEMPLL			MMIO32(PMUD_BASE + 0x05CU)
#define PMUD_PREFSYS			MMIO32(PMUD_BASE + 0x080U)
#define PMUD_DCDCCFG			MMIO32(PMUD_BASE + 0x09CU)
#define PMUD_DCDCSTAT			MMIO32(PMUD_BASE + 0x0A0U)

/* --- PMUD_CTL values ----------------------------------------------------- */

#define PMUD_CTL_HYST_EN		BIT2
#define PMUD_CTL_CALC_EN		BIT1
#define PMUD_CTL_MEAS_EN		BIT0

/* --- PMUD_BAT / PMUD_BATTUL / PMUD_BATTLL fields ------------------------- */

#define PMUD_BAT_INT_SHIFT		8U
#define PMUD_BAT_INT_MASK		0x07U
#define PMUD_BAT_FRAC_SHIFT		0U
#define PMUD_BAT_FRAC_MASK		0xFFU
#define PMUD_BAT_FULL_MASK		0x07FFU

/* --- PMUD_BATUPD / PMUD_TEMPUPD values ----------------------------------- */

#define PMUD_BATUPD_STA			BIT0
#define PMUD_TEMPUPD_STA		BIT0

/* --- PMUD_TEMP / PMUD_TEMPUL / PMUD_TEMPLL fields ------------------------ */

#define PMUD_TEMP_INT_SHIFT		8U
#define PMUD_TEMP_INT_MASK		0x01FFU
#define PMUD_TEMP_FRAC_SHIFT		6U
#define PMUD_TEMP_FRAC_MASK		0x03U
#define PMUD_TEMP_FULL_SHIFT		6U
#define PMUD_TEMP_FULL_MASK		0x07FFU
#define PMUD_TEMP_SIGN_BIT		BIT10

/* --- PMUD_EVENTMASK / PMUD_EVENT bits ------------------------------------ */

#define PMUD_EVENT_BATT_OVER_UL		BIT0
#define PMUD_EVENT_BATT_BELOW_LL	BIT1
#define PMUD_EVENT_TEMP_OVER_UL		BIT2
#define PMUD_EVENT_TEMP_BELOW_LL	BIT3
#define PMUD_EVENT_BATT_UPDATE		BIT4
#define PMUD_EVENT_TEMP_UPDATE		BIT5

/* --- PMUD_PREFSYS bits --------------------------------------------------- */

#define PMUD_PREFSYS_TEST2		BIT2

BEGIN_DECLS

void pmud_enable(void);
void pmud_wait_temp_ready(void);
void pmud_wait_bat_ready(void);
int16_t pmud_get_temperature_c(void);
uint16_t pmud_get_battery_mv(void);
void pmud_set_temp_upper_limit(int16_t temp_c);
void pmud_set_temp_lower_limit(int16_t temp_c);
void pmud_enable_events(uint32_t mask);
void pmud_disable_events(uint32_t mask);
uint32_t pmud_get_events(void);
void pmud_clear_events(uint32_t mask);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_PMUD_H */
