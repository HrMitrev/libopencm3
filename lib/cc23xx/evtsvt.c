/** @defgroup evtsvt_file EVTSVT peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Standard-Voltage Event Fabric (EVTSVT)</b>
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

static bool evtsvt_is_valid_subscriber(uint32_t subscriber)
{
	return (subscriber >= EVTSVT_SUB_MIN) &&
	       (subscriber <= EVTSVT_SUB_MAX) &&
	       ((subscriber & 0x3U) == 0U);
}

static bool evtsvt_is_valid_dma_channel(uint32_t channel)
{
	return (channel >= EVTSVT_DMA_CH_MIN) &&
	       (channel <= EVTSVT_DMA_CH_MAX) &&
	       ((channel & 0x3U) == 0U);
}

/** @brief Connect an EVTSVT event publisher to a subscriber.
 *
 * Writes @p pub_id to the subscriber selection register at
 * `EVTSVT_BASE + subscriber`. Out-of-range or unaligned subscriber offsets and
 * out-of-range publisher IDs are ignored.
 *
 * @param[in] subscriber Subscriber register offset (@ref evtsvt_subscribers).
 * @param[in] pub_id Event publisher ID (@ref evtsvt_publishers).
 */
void evtsvt_configure_event(uint32_t subscriber, uint32_t pub_id)
{
	if (!evtsvt_is_valid_subscriber(subscriber) ||
	    (pub_id > EVTSVT_PUB_MAX)) {
		return;
	}

	MMIO32(EVTSVT_BASE + subscriber) = pub_id & EVTSVT_PUBID_MASK;
}

/** @brief Read the currently selected publisher ID for a subscriber.
 *
 * @param[in] subscriber Subscriber register offset (@ref evtsvt_subscribers).
 * @returns Selected publisher ID, or @ref EVTSVT_PUB_NONE if @p subscriber is
 *          invalid.
 */
uint32_t evtsvt_get_event(uint32_t subscriber)
{
	if (!evtsvt_is_valid_subscriber(subscriber)) {
		return EVTSVT_PUB_NONE;
	}

	return MMIO32(EVTSVT_BASE + subscriber) & EVTSVT_PUBID_MASK;
}

/** @brief Configure a uDMA channel trigger or event publisher in EVTSVT.
 *
 * Channels 0..5 are dedicated DMA channels (DCH) and accept
 * @ref evtsvt_dma_trig values. Channels 6..7 are event-driven DMA channels
 * (ECH) and accept @ref evtsvt_publishers values; edge detection is enabled
 * (`EDGDETDIS = 0`).
 *
 * @param[in] channel DMA channel register offset (@ref evtsvt_dma_ch).
 * @param[in] trigger_id IPID (@ref evtsvt_dma_trig) for CH0..5, or PUBID
 *                       (@ref evtsvt_publishers) for CH6..7.
 */
void evtsvt_configure_dma(uint32_t channel, uint32_t trigger_id)
{
	if (!evtsvt_is_valid_dma_channel(channel)) {
		return;
	}

	if (channel <= EVTSVT_DMA_CH5) {
		if (trigger_id > EVTSVT_DMA_TRIG_MAX) {
			return;
		}
		MMIO32(EVTSVT_BASE + channel) =
			trigger_id & EVTSVT_DMACH_IPID_MASK;
	} else {
		if (trigger_id > EVTSVT_PUB_MAX) {
			return;
		}
		/* Writing only PUBID clears EDGDETDIS, enabling edge detect. */
		MMIO32(EVTSVT_BASE + channel) = trigger_id & EVTSVT_PUBID_MASK;
	}
}

/** @brief Configure an event-driven DMA channel (CH6 or CH7) with edge control.
 *
 * @param[in] channel @ref EVTSVT_DMA_CH6 or @ref EVTSVT_DMA_CH7.
 * @param[in] pub_id Event publisher ID (@ref evtsvt_publishers).
 * @param[in] edge_detect True to enable edge detection (EDGDETDIS = 0),
 *                        false to disable edge detection (EDGDETDIS = 1).
 */
void evtsvt_configure_dma_event(uint32_t channel, uint32_t pub_id,
				bool edge_detect)
{
	uint32_t val;

	if ((channel != EVTSVT_DMA_CH6) && (channel != EVTSVT_DMA_CH7)) {
		return;
	}
	if (pub_id > EVTSVT_PUB_MAX) {
		return;
	}

	val = pub_id & EVTSVT_PUBID_MASK;
	if (!edge_detect) {
		val |= EVTSVT_DMACH_EDGDETDIS;
	}

	MMIO32(EVTSVT_BASE + channel) = val;
}

/** @brief Read the current EVTSVT DMA channel selection register.
 *
 * @param[in] channel DMA channel register offset (@ref evtsvt_dma_ch).
 * @returns Raw `EVTSVT_DMACHxSEL` register value, or 0 if @p channel is
 *          invalid.
 */
uint32_t evtsvt_get_dma(uint32_t channel)
{
	if (!evtsvt_is_valid_dma_channel(channel)) {
		return 0U;
	}

	return MMIO32(EVTSVT_BASE + channel);
}

/** @brief Select the event publisher routed to the CPU NMI input (NMISEL).
 *
 * To route an AON/ULL event to NMI, configure the source in EVTULL_NMISEL and
 * pass @ref EVTSVT_PUB_AON_NMI_SEL here.
 *
 * @param[in] pub_id Event publisher ID (@ref evtsvt_publishers).
 */
void evtsvt_configure_nmi(uint32_t pub_id)
{
	evtsvt_configure_event(EVTSVT_SUB_NMI, pub_id);
}

/**@}*/
