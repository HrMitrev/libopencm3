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

#include <libopencm3/cc23xx/ckmd.h>

void ckmd_wdt_unlock(void)
{
	CKMD_WDTLOCK = CKMD_WDTLOCK_UNLOCK_KEY;
	while (CKMD_WDTLOCK == 1U) {
	}
}

void ckmd_wdt_lock(void)
{
	CKMD_WDTLOCK = 0U;
}

uint32_t ckmd_wdt_get_counter(void)
{
	return CKMD_WDTCNT;
}

void ckmd_wdt_set_counter(uint32_t ticks)
{
	CKMD_WDTCNT = ticks;
}

void ckmd_wdt_set_debug_stall(bool stall_on_halt)
{
	CKMD_WDTTEST = stall_on_halt ? CKMD_WDTTEST_STALLEN : 0U;
}
