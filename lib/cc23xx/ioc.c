/** @defgroup ioc_file IOC peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx I/O Controller (IOC)</b>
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

#include <libopencm3/cc23xx/ioc.h>

/** @brief Return the number of DIO pins reported by @ref IOC_DESCEX.
 *
 * @returns Total DIO count (`NUMDIO + 1`).
 */
uint32_t ioc_get_dio_count(void)
{
	return ((IOC_DESCEX & IOC_DESCEX_NUMDIO_MASK) >>
		IOC_DESCEX_NUMDIO_SHIFT) + 1U;
}

/** @brief Configure both pad attributes and peripheral mux for a DIO pin.
 *
 * @param[in] dio     DIO pin index (0..25).
 * @param[in] config  Bitwise OR of pad configuration flags (`IOC_HYSTEN`,
 *                    `IOC_INPEN`, `IOC_IOMODE_*`, `IOC_PULLCTL_*`, etc.).
 * @param[in] portcfg Peripheral mux selection (`IOC_PORTCFG_*`).
 */
void ioc_configure_pin(uint8_t dio, uint32_t config, uint32_t portcfg)
{
	if (dio < IOC_DIO_COUNT) {
		IOC_IOC(dio) = (config & IOC_CONFIG_ALL_MASK) |
			       (portcfg & IOC_PORTCFG_MASK);
	}
}

/** @brief Reset a DIO pin IOC configuration register to its default (0).
 *
 * Restores the pin to base GPIO mode with input buffer, pulls, edge detection,
 * and wakeup disabled.
 *
 * @param[in] dio DIO pin index (0..25).
 */
void ioc_reset_pin(uint8_t dio)
{
	if (dio < IOC_DIO_COUNT) {
		IOC_IOC(dio) = 0U;
	}
}

/** @brief Update pad configuration bits for a DIO pin while preserving mux.
 *
 * @param[in] dio    DIO pin index (0..25).
 * @param[in] config Bitwise OR of pad configuration flags.
 */
void ioc_set_pin_config(uint8_t dio, uint32_t config)
{
	if (dio < IOC_DIO_COUNT) {
		uint32_t mux = IOC_IOC(dio) & IOC_PORTCFG_MASK;

		IOC_IOC(dio) = (config & IOC_CONFIG_ALL_MASK) | mux;
	}
}

/** @brief Read the pad configuration bits of a DIO pin (excluding mux).
 *
 * @param[in] dio DIO pin index (0..25).
 * @returns Pad configuration flags masked with @ref IOC_CONFIG_ALL_MASK.
 */
uint32_t ioc_get_pin_config(uint8_t dio)
{
	if (dio >= IOC_DIO_COUNT) {
		return 0U;
	}

	return IOC_IOC(dio) & IOC_CONFIG_ALL_MASK;
}

/** @brief Update the peripheral mux selection for a DIO pin.
 *
 * @param[in] dio     DIO pin index (0..25).
 * @param[in] portcfg Peripheral mux selection (`IOC_PORTCFG_*`).
 */
void ioc_set_pin_mux(uint8_t dio, uint32_t portcfg)
{
	if (dio < IOC_DIO_COUNT) {
		uint32_t reg = IOC_IOC(dio) & ~IOC_PORTCFG_MASK;

		IOC_IOC(dio) = reg | (portcfg & IOC_PORTCFG_MASK);
	}
}

/** @brief Read the peripheral mux selection of a DIO pin.
 *
 * @param[in] dio DIO pin index (0..25).
 * @returns One of `IOC_PORTCFG_*` (0 if out of range).
 */
uint32_t ioc_get_pin_mux(uint8_t dio)
{
	if (dio >= IOC_DIO_COUNT) {
		return 0U;
	}

	return IOC_IOC(dio) & IOC_PORTCFG_MASK;
}

/** @brief Configure the internal pull resistor of a DIO pin.
 *
 * @param[in] dio  DIO pin index (0..25).
 * @param[in] pull @ref IOC_PULLCTL_DIS, @ref IOC_PULLCTL_DOWN, or
 *                 @ref IOC_PULLCTL_UP.
 */
void ioc_set_pin_pull(uint8_t dio, uint32_t pull)
{
	if (dio < IOC_DIO_COUNT) {
		uint32_t reg = IOC_IOC(dio) & ~IOC_PULLCTL_MASK;

		IOC_IOC(dio) = reg | (pull & IOC_PULLCTL_MASK);
	}
}

/** @brief Configure edge detection on a DIO pin.
 *
 * @param[in] dio  DIO pin index (0..25).
 * @param[in] edge One of `IOC_EDGEDET_*`.
 */
void ioc_set_pin_edge_detect(uint8_t dio, uint32_t edge)
{
	if (dio < IOC_DIO_COUNT) {
		uint32_t reg = IOC_IOC(dio) & ~IOC_EDGEDET_MASK;

		IOC_IOC(dio) = reg | (edge & IOC_EDGEDET_MASK);
	}
}

/** @brief Enable or disable the digital input buffer of a DIO pin.
 *
 * @param[in] dio    DIO pin index (0..25).
 * @param[in] enable True to enable digital input, false to disable.
 */
void ioc_set_pin_input_enable(uint8_t dio, bool enable)
{
	if (dio < IOC_DIO_COUNT) {
		if (enable) {
			IOC_IOC(dio) |= IOC_INPEN;
		} else {
			IOC_IOC(dio) &= ~IOC_INPEN;
		}
	}
}

/** @brief Enable or disable input hysteresis on a DIO pin.
 *
 * @param[in] dio    DIO pin index (0..25).
 * @param[in] enable True to enable hysteresis, false to disable.
 */
void ioc_set_pin_hysteresis(uint8_t dio, bool enable)
{
	if (dio < IOC_DIO_COUNT) {
		if (enable) {
			IOC_IOC(dio) |= IOC_HYSTEN;
		} else {
			IOC_IOC(dio) &= ~IOC_HYSTEN;
		}
	}
}

/** @brief Enable or disable standby wakeup on edge detection for a DIO pin.
 *
 * @param[in] dio    DIO pin index (0..25).
 * @param[in] enable True to enable standby wakeup, false to disable.
 */
void ioc_set_pin_standby_wakeup(uint8_t dio, bool enable)
{
	if (dio < IOC_DIO_COUNT) {
		if (enable) {
			IOC_IOC(dio) |= IOC_WUENSB;
		} else {
			IOC_IOC(dio) &= ~IOC_WUENSB;
		}
	}
}

/** @brief Configure shutdown wakeup pad level for a DIO pin.
 *
 * @param[in] dio   DIO pin index (0..25).
 * @param[in] wucfg @ref IOC_WUCFGSD_DIS, @ref IOC_WUCFGSD_WAKE_LOW, or
 *                  @ref IOC_WUCFGSD_WAKE_HIGH.
 */
void ioc_set_pin_shutdown_wakeup(uint8_t dio, uint32_t wucfg)
{
	if (dio < IOC_DIO_COUNT) {
		uint32_t reg = IOC_IOC(dio) & ~IOC_WUCFGSD_MASK;

		IOC_IOC(dio) = reg | (wucfg & IOC_WUCFGSD_MASK);
	}
}

/** @brief Configure the IOC AON event publisher for a DIO pin.
 *
 * @param[in] dio    DIO pin index (0..25).
 * @param[in] enable True to enable publishing edge events on EVTULL.
 */
void ioc_configure_aon_event(uint8_t dio, bool enable)
{
	if (dio < IOC_DIO_COUNT) {
		uint32_t reg = ((uint32_t)dio << IOC_EVTCFG_DIOSEL_SHIFT) &
			       IOC_EVTCFG_DIOSEL_MASK;

		if (enable) {
			reg |= IOC_EVTCFG_EVTEN;
		}

		IOC_EVTCFG = reg;
	}
}

/** @brief Check whether the IOC AON event flag (@ref IOC_EVTCFG_EVTIFG) is set. */
bool ioc_get_aon_event_flag(void)
{
	return (IOC_EVTCFG & IOC_EVTCFG_EVTIFG) != 0U;
}

/** @brief Clear the IOC AON event flag (@ref IOC_EVTCFG_EVTIFG). */
void ioc_clear_aon_event_flag(void)
{
	IOC_EVTCFG &= ~IOC_EVTCFG_EVTIFG;
}

/**@}*/
