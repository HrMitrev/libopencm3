/** @defgroup watchdog_file Watchdog Timer (WDT)
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx Watchdog Timer Driver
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

#include <libopencm3/msp432/e4/watchdog.h>

static void watchdog_wait_write(uint32_t wdt)
{
	if (wdt == WDT1_BASE) {
		while ((WDT_CTL(wdt) & WDT_CTL_WRC) == 0U) {
		}
	}
}

void watchdog_enable(uint32_t wdt)
{
	watchdog_wait_write(wdt);
	WDT_CTL(wdt) |= WDT_CTL_INTEN;
}

void watchdog_set_reload(uint32_t wdt, uint32_t value)
{
	watchdog_wait_write(wdt);
	WDT_LOAD(wdt) = value;
}

uint32_t watchdog_get_value(uint32_t wdt)
{
	return WDT_VALUE(wdt);
}

void watchdog_reset_enable(uint32_t wdt, bool enable)
{
	watchdog_wait_write(wdt);
	if (enable) {
		WDT_CTL(wdt) |= WDT_CTL_RESEN;
	} else {
		WDT_CTL(wdt) &= ~WDT_CTL_RESEN;
	}
}

void watchdog_stall_enable(uint32_t wdt, bool enable)
{
	watchdog_wait_write(wdt);
	if (enable) {
		WDT_TEST(wdt) |= WDT_TEST_STALL;
	} else {
		WDT_TEST(wdt) &= ~WDT_TEST_STALL;
	}
}

void watchdog_lock(uint32_t wdt)
{
	watchdog_wait_write(wdt);
	WDT_LOCK(wdt) = 1U;
}

void watchdog_unlock(uint32_t wdt)
{
	watchdog_wait_write(wdt);
	WDT_LOCK(wdt) = WDT_LOCK_UNLOCK_KEY;
}

void watchdog_clear_interrupt(uint32_t wdt)
{
	watchdog_wait_write(wdt);
	WDT_ICR(wdt) = 0U;
}

bool watchdog_get_interrupt_status(uint32_t wdt, bool masked)
{
	return ((masked ? WDT_MIS(wdt) : WDT_RIS(wdt)) & 1U) != 0U;
}
