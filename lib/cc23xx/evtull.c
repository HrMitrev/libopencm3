/** @defgroup evtull_file EVTULL peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Ultra-Low-Leakage Event Fabric (EVTULL)</b>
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

/** @brief Select the AON publisher routed to the EVTULL NMI output (NMISEL).
 *
 * @param[in] pub_id AON publisher ID (@ref evtull_publishers).
 */
void evtull_set_nmi_source(uint32_t pub_id)
{
	EVTULL_NMISEL = pub_id & EVTULL_PUBID_MASK;
}

/** @brief Read the AON publisher routed to the EVTULL NMI output (NMISEL).
 *
 * @returns Selected AON publisher ID (@ref evtull_publishers).
 */
uint32_t evtull_get_nmi_source(void)
{
	return EVTULL_NMISEL & EVTULL_PUBID_MASK;
}

/** @brief Select the AON publisher routed to RTC capture input (RTCCPTSEL).
 *
 * @param[in] pub_id AON publisher ID (@ref evtull_publishers).
 */
void evtull_set_rtc_capture_source(uint32_t pub_id)
{
	EVTULL_RTCCPTSEL = pub_id & EVTULL_PUBID_MASK;
}

/** @brief Read the AON publisher routed to RTC capture input (RTCCPTSEL).
 *
 * @returns Selected AON publisher ID (@ref evtull_publishers).
 */
uint32_t evtull_get_rtc_capture_source(void)
{
	return EVTULL_RTCCPTSEL & EVTULL_PUBID_MASK;
}

/** @brief Replace the standby wakeup event mask (EVTULL_WKUPMASK).
 *
 * @param[in] mask Bitmask of @ref evtull_wkupmask sources to enable.
 */
void evtull_set_wakeup_mask(uint32_t mask)
{
	EVTULL_WKUPMASK = mask & EVTULL_WKUPMASK_ALL;
}

/** @brief Enable one or more standby wakeup sources in EVTULL_WKUPMASK.
 *
 * @param[in] mask Bitmask of @ref evtull_wkupmask sources to enable.
 */
void evtull_enable_wakeup(uint32_t mask)
{
	EVTULL_WKUPMASK |= mask & EVTULL_WKUPMASK_ALL;
}

/** @brief Disable one or more standby wakeup sources in EVTULL_WKUPMASK.
 *
 * @param[in] mask Bitmask of @ref evtull_wkupmask sources to disable.
 */
void evtull_disable_wakeup(uint32_t mask)
{
	EVTULL_WKUPMASK &= ~mask;
}

/** @brief Read the current standby wakeup event mask (EVTULL_WKUPMASK).
 *
 * @returns Bitmask of enabled @ref evtull_wkupmask sources.
 */
uint32_t evtull_get_wakeup_mask(void)
{
	return EVTULL_WKUPMASK & EVTULL_WKUPMASK_ALL;
}

/** @brief Synchronize pending writes to the ULL (Always-On) register domain.
 *
 * The SVT and ULL bus domains are not strictly ordered against each other.
 * Performing a read from the ULL domain guarantees that all preceding writes
 * to ULL registers (such as RTC interrupt clears or EVTULL_WKUPMASK updates)
 * have propagated to hardware before subsequent SVT or NVIC accesses execute.
 */
void evtull_sync(void)
{
	(void)EVTULL_DESC;
}

/**@}*/
