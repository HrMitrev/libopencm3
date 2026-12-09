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

/** @brief Write full IOC configuration and port mux for a DIO pin.
 *
 * @param[in] pin DIO index (0..25).
 * @param[in] config Bitwise OR of IOC_* electrical/edge/pull flags.
 * @param[in] portcfg Port mux selection (@ref ioc_portcfg).
 */
void ioc_set_config(uint32_t pin, uint32_t config, uint32_t portcfg)
{
	uint32_t reg32 = config & ~(IOC_PORTCFG_MASK << IOC_PORTCFG_SHIFT);

	reg32 |= (portcfg & IOC_PORTCFG_MASK) << IOC_PORTCFG_SHIFT;
	IOC_IOC(pin) = reg32;
}

/** @brief Read raw IOC configuration register for a DIO pin.
 *
 * @param[in] pin DIO index (0..25).
 * @returns Current IOC_IOC(pin) register value.
 */
uint32_t ioc_get_config(uint32_t pin)
{
	return IOC_IOC(pin);
}

/** @brief Update only the port multiplexer selection for a DIO pin.
 *
 * @param[in] pin DIO index (0..25).
 * @param[in] portcfg Port mux selection (@ref ioc_portcfg).
 */
void ioc_set_mux(uint32_t pin, uint32_t portcfg)
{
	uint32_t reg32 = IOC_IOC(pin);

	reg32 &= ~(IOC_PORTCFG_MASK << IOC_PORTCFG_SHIFT);
	reg32 |= (portcfg & IOC_PORTCFG_MASK) << IOC_PORTCFG_SHIFT;
	IOC_IOC(pin) = reg32;
}

/** @brief Reset a DIO pin's IOC configuration to its default Hi-Z state.
 *
 * @param[in] pin DIO index (0..25).
 */
void ioc_reset_pin(uint32_t pin)
{
	IOC_IOC(pin) = 0U;
}

/**@}*/
