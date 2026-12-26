/** @defgroup watchdog_defines Watchdog Timer (WDT) Defines
 *
 * @ingroup MSP432E4xx_defines
 *
 * @brief Defined Constants and Types for the MSP432E4xx Watchdog Timer
 *
 * @version 1.0.0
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

/**@{*/

#ifndef LIBOPENCM3_MSP432_E4_WATCHDOG_H
#define LIBOPENCM3_MSP432_E4_WATCHDOG_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/msp432/e4/memorymap.h>
#include <stdbool.h>
#include <stdint.h>

#define WDT0			WDT0_BASE
#define WDT1			WDT1_BASE

#define WDT_LOAD(wdt)		MMIO32((wdt) + 0x000U)
#define WDT_VALUE(wdt)		MMIO32((wdt) + 0x004U)
#define WDT_CTL(wdt)		MMIO32((wdt) + 0x008U)
#define WDT_ICR(wdt)		MMIO32((wdt) + 0x00CU)
#define WDT_RIS(wdt)		MMIO32((wdt) + 0x010U)
#define WDT_MIS(wdt)		MMIO32((wdt) + 0x014U)
#define WDT_TEST(wdt)		MMIO32((wdt) + 0x418U)
#define WDT_LOCK(wdt)		MMIO32((wdt) + 0xC00U)

#define WDT_CTL_WRC		(1U << 31U)
#define WDT_CTL_INTTYPE		(1U << 2U)
#define WDT_CTL_RESEN		(1U << 1U)
#define WDT_CTL_INTEN		(1U << 0U)
#define WDT_TEST_STALL		(1U << 8U)

#define WDT_LOCK_UNLOCK_KEY	0x1ACCE551U

BEGIN_DECLS

void watchdog_enable(uint32_t wdt);
void watchdog_set_reload(uint32_t wdt, uint32_t value);
uint32_t watchdog_get_value(uint32_t wdt);
void watchdog_reset_enable(uint32_t wdt, bool enable);
void watchdog_stall_enable(uint32_t wdt, bool enable);
void watchdog_lock(uint32_t wdt);
void watchdog_unlock(uint32_t wdt);
void watchdog_clear_interrupt(uint32_t wdt);
bool watchdog_get_interrupt_status(uint32_t wdt, bool masked);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_MSP432_E4_WATCHDOG_H */
