/** @defgroup evtull_file EVTULL peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx ULL Event Fabric (EVTULL)</b>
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

#include <libopencm3/cc23xx/evtull.h>
#include <libopencm3/cc23xx/rtc.h>

/** @brief Write the full standby wakeup event mask register.
 *
 * @param[in] mask Bitmask of @ref EVTULL_WKUPMASK_AON_PMU_COMB etc.
 */
void evtull_set_wakeup_mask(uint32_t mask)
{
	EVTULL_WKUPMASK = mask;
}

/** @brief Enable one or more standby wakeup sources in EVTULL.
 *
 * @param[in] mask Bitmask of wakeup sources to enable.
 */
void evtull_enable_wakeup(uint32_t mask)
{
	EVTULL_WKUPMASK |= mask;
}

/** @brief Disable one or more standby wakeup sources in EVTULL.
 *
 * @param[in] mask Bitmask of wakeup sources to disable.
 */
void evtull_disable_wakeup(uint32_t mask)
{
	EVTULL_WKUPMASK &= ~mask;
}

/** @brief Synchronize pending writes to the ULL (AON) register domain.
 *
 * Performs a read from the ULL domain (RTC_DESC) to ensure all prior writes
 * to ULL peripherals have propagated before subsequent SVT accesses.
 */
void evtull_sync(void)
{
	(void)RTC_DESC;
}

/**@}*/
