/** @defgroup gpio_file GPIO peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx General Purpose I/O (GPIO)</b>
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

#include <libopencm3/cc23xx/gpio.h>

/** @brief Atomically drive one or more GPIO output pins high.
 *
 * @param[in] gpioport Port identifier (@ref gpio_port_id).
 * @param[in] gpios Bitmask of pins (@ref gpio_pin_id).
 */
void gpio_set(uint32_t gpioport, uint32_t gpios)
{
	(void)gpioport;
	GPIO_DOUTSET31_0 = gpios;
}

/** @brief Atomically drive one or more GPIO output pins low.
 *
 * @param[in] gpioport Port identifier (@ref gpio_port_id).
 * @param[in] gpios Bitmask of pins (@ref gpio_pin_id).
 */
void gpio_clear(uint32_t gpioport, uint32_t gpios)
{
	(void)gpioport;
	GPIO_DOUTCLR31_0 = gpios;
}

/** @brief Read input levels of one or more GPIO pins.
 *
 * @param[in] gpioport Port identifier (@ref gpio_port_id).
 * @param[in] gpios Bitmask of pins (@ref gpio_pin_id).
 * @returns Masked bitfield of input pin states.
 */
uint32_t gpio_get(uint32_t gpioport, uint32_t gpios)
{
	(void)gpioport;
	return GPIO_DIN31_0 & gpios;
}

/** @brief Atomically toggle one or more GPIO output pins.
 *
 * @param[in] gpioport Port identifier (@ref gpio_port_id).
 * @param[in] gpios Bitmask of pins (@ref gpio_pin_id).
 */
void gpio_toggle(uint32_t gpioport, uint32_t gpios)
{
	(void)gpioport;
	GPIO_DOUTTGL31_0 = gpios;
}

/** @brief Enable output drivers for one or more GPIO pins.
 *
 * @param[in] gpioport Port identifier (@ref gpio_port_id).
 * @param[in] gpios Bitmask of pins (@ref gpio_pin_id).
 */
void gpio_set_output_enable(uint32_t gpioport, uint32_t gpios)
{
	(void)gpioport;
	GPIO_DOESET31_0 = gpios;
}

/** @brief Disable output drivers (Hi-Z) for one or more GPIO pins.
 *
 * @param[in] gpioport Port identifier (@ref gpio_port_id).
 * @param[in] gpios Bitmask of pins (@ref gpio_pin_id).
 */
void gpio_clear_output_enable(uint32_t gpioport, uint32_t gpios)
{
	(void)gpioport;
	GPIO_DOECLR31_0 = gpios;
}

/** @brief Enable GPIO interrupts for one or more pins.
 *
 * @param[in] gpioport Port identifier (@ref gpio_port_id).
 * @param[in] gpios Bitmask of pins (@ref gpio_pin_id).
 */
void gpio_enable_interrupts(uint32_t gpioport, uint32_t gpios)
{
	(void)gpioport;
	GPIO_IMSET = gpios;
}

/** @brief Disable GPIO interrupts for one or more pins.
 *
 * @param[in] gpioport Port identifier (@ref gpio_port_id).
 * @param[in] gpios Bitmask of pins (@ref gpio_pin_id).
 */
void gpio_disable_interrupts(uint32_t gpioport, uint32_t gpios)
{
	(void)gpioport;
	GPIO_IMCLR = gpios;
}

/** @brief Read masked interrupt status for one or more GPIO pins.
 *
 * @param[in] gpioport Port identifier (@ref gpio_port_id).
 * @param[in] gpios Bitmask of pins (@ref gpio_pin_id).
 * @returns Masked interrupt flags.
 */
uint32_t gpio_get_interrupt_status(uint32_t gpioport, uint32_t gpios)
{
	(void)gpioport;
	return GPIO_MIS & gpios;
}

/** @brief Clear pending GPIO interrupts for one or more pins.
 *
 * @param[in] gpioport Port identifier (@ref gpio_port_id).
 * @param[in] gpios Bitmask of pins (@ref gpio_pin_id).
 */
void gpio_clear_interrupts(uint32_t gpioport, uint32_t gpios)
{
	(void)gpioport;
	GPIO_ICLR = gpios;
}

/**@}*/
