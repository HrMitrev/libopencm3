/** @defgroup evtsvt_file EVTSVT peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx SVT Event Fabric (EVTSVT)</b>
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

#include <libopencm3/cc23xx/evtsvt.h>

/** @brief Connect an EVTSVT event publisher to an event subscriber.
 *
 * @param[in] subscriber Subscriber register offset (@ref evtsvt_subscribers).
 * @param[in] pub_id Publisher identifier (@ref evtsvt_publishers).
 */
void evtsvt_configure_event(uint32_t subscriber, uint32_t pub_id)
{
	EVTSVT_SUB(subscriber) = pub_id;
}

/** @brief Configure a DMA channel trigger or event publisher in EVTSVT.
 *
 * Channels 0..5 accept @ref evtsvt_dma_trig values; channels 6..7 accept
 * @ref evtsvt_publishers values (with edge detect enabled by default).
 *
 * @param[in] channel DMA channel selector offset (@ref evtsvt_dma_ch).
 * @param[in] id Trigger or publisher identifier.
 */
void evtsvt_configure_dma(uint32_t channel, uint32_t id)
{
	EVTSVT_SUB(channel) = id;
}

/**@}*/
