/** @defgroup evtull_defines EVTULL Defines
 *
 * @brief <b>TI CC23xx Ultra-Low-Leakage Event Fabric (EVTULL) Registers and API</b>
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

#ifndef LIBOPENCM3_CC23XX_EVTULL_H
#define LIBOPENCM3_CC23XX_EVTULL_H

#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- EVTULL registers ---------------------------------------------------- */

#define EVTULL_DESC			MMIO32(EVTULL_BASE + 0x000U)
#define EVTULL_DESCEX			MMIO32(EVTULL_BASE + 0x004U)
#define EVTULL_DTB			MMIO32(EVTULL_BASE + 0x064U)
#define EVTULL_NMISEL			MMIO32(EVTULL_BASE + 0x400U)
#define EVTULL_RTCCPTSEL		MMIO32(EVTULL_BASE + 0x404U)
#define EVTULL_WKUPMASK			MMIO32(EVTULL_BASE + 0x800U)

/* --- EVTULL_NMISEL / EVTULL_RTCCPTSEL publisher IDs ---------------------- */

#define EVTULL_PUB_NONE			0U
#define EVTULL_PUB_AON_PMU_COMB		2U
#define EVTULL_PUB_AON_CKM_COMB		3U
#define EVTULL_PUB_AON_RTC_COMB		4U
#define EVTULL_PUB_AON_DBG_COMB		5U
#define EVTULL_PUB_AON_LPMCMP_IRQ	6U
#define EVTULL_PUB_AON_IOC_COMB		7U

/* --- EVTULL_WKUPMASK bits ------------------------------------------------ */

#define EVTULL_WKUPMASK_AON_PMU_COMB	BIT2
#define EVTULL_WKUPMASK_AON_CKM_COMB	BIT3
#define EVTULL_WKUPMASK_AON_RTC_COMB	BIT4
#define EVTULL_WKUPMASK_AON_DBG_COMB	BIT5
#define EVTULL_WKUPMASK_AON_LPMCMP_IRQ	BIT6
#define EVTULL_WKUPMASK_AON_IOC_COMB	BIT7

BEGIN_DECLS

void evtull_set_wakeup_mask(uint32_t mask);
void evtull_enable_wakeup(uint32_t mask);
void evtull_disable_wakeup(uint32_t mask);
void evtull_sync(void);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_EVTULL_H */
