/** @defgroup gpio_file GPIO peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx General-Purpose I/O (GPIO)</b>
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

/* --- Register offsets relative to gpioport (GPIO_BASE) ------------------- */

#define GPIO_REG_RIS(port)		MMIO32((port) + 0x04CU)
#define GPIO_REG_MIS(port)		MMIO32((port) + 0x054U)
#define GPIO_REG_ISET(port)		MMIO32((port) + 0x05CU)
#define GPIO_REG_ICLR(port)		MMIO32((port) + 0x064U)
#define GPIO_REG_IMSET(port)		MMIO32((port) + 0x06CU)
#define GPIO_REG_IMCLR(port)		MMIO32((port) + 0x074U)
#define GPIO_REG_DOUT31_0(port)		MMIO32((port) + 0x200U)
#define GPIO_REG_DOUTSET31_0(port)	MMIO32((port) + 0x210U)
#define GPIO_REG_DOUTCLR31_0(port)	MMIO32((port) + 0x220U)
#define GPIO_REG_DOUTTGL31_0(port)	MMIO32((port) + 0x230U)
#define GPIO_REG_DOE31_0(port)		MMIO32((port) + 0x500U)
#define GPIO_REG_DOESET31_0(port)	MMIO32((port) + 0x510U)
#define GPIO_REG_DOECLR31_0(port)	MMIO32((port) + 0x520U)
#define GPIO_REG_DOETGL31_0(port)	MMIO32((port) + 0x530U)
#define GPIO_REG_DIN31_0(port)		MMIO32((port) + 0x700U)
#define GPIO_REG_EVTCFG(port)		MMIO32((port) + 0x800U)

/** @brief Atomically drive selected GPIO output pins high.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 */
void gpio_set(uint32_t gpioport, uint32_t gpios)
{
	GPIO_REG_DOUTSET31_0(gpioport) = gpios & GPIO_ALL;
}

/** @brief Atomically drive selected GPIO output pins low.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 */
void gpio_clear(uint32_t gpioport, uint32_t gpios)
{
	GPIO_REG_DOUTCLR31_0(gpioport) = gpios & GPIO_ALL;
}

/** @brief Atomically toggle selected GPIO output pins.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 */
void gpio_toggle(uint32_t gpioport, uint32_t gpios)
{
	GPIO_REG_DOUTTGL31_0(gpioport) = gpios & GPIO_ALL;
}

/** @brief Read input levels of selected GPIO pins.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 * @returns Bitwise AND of @ref GPIO_DIN31_0 and @p gpios.
 */
uint32_t gpio_get(uint32_t gpioport, uint32_t gpios)
{
	return GPIO_REG_DIN31_0(gpioport) & (gpios & GPIO_ALL);
}

/** @brief Read input levels of all GPIO pins on the port.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @returns Full 26-bit input state from @ref GPIO_DIN31_0.
 */
uint32_t gpio_port_read(uint32_t gpioport)
{
	return GPIO_REG_DIN31_0(gpioport) & GPIO_ALL;
}

/** @brief Write output levels for all GPIO pins on the port.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] data     Output bit vector written to @ref GPIO_DOUT31_0.
 */
void gpio_port_write(uint32_t gpioport, uint32_t data)
{
	GPIO_REG_DOUT31_0(gpioport) = data & GPIO_ALL;
}

/** @brief Read the output data latch register (@ref GPIO_DOUT31_0).
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @returns Current 26-bit output latch state.
 */
uint32_t gpio_port_read_output(uint32_t gpioport)
{
	return GPIO_REG_DOUT31_0(gpioport) & GPIO_ALL;
}

/** @brief Atomically enable output drivers for selected GPIO pins.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 */
void gpio_enable_output(uint32_t gpioport, uint32_t gpios)
{
	GPIO_REG_DOESET31_0(gpioport) = gpios & GPIO_ALL;
}

/** @brief Atomically disable output drivers (set to input/Hi-Z) for pins.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 */
void gpio_disable_output(uint32_t gpioport, uint32_t gpios)
{
	GPIO_REG_DOECLR31_0(gpioport) = gpios & GPIO_ALL;
}

/** @brief Atomically toggle output enable state for selected GPIO pins.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 */
void gpio_toggle_output_enable(uint32_t gpioport, uint32_t gpios)
{
	GPIO_REG_DOETGL31_0(gpioport) = gpios & GPIO_ALL;
}

/** @brief Read output enable status for selected GPIO pins.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 * @returns Bitwise AND of @ref GPIO_DOE31_0 and @p gpios.
 */
uint32_t gpio_get_output_enable(uint32_t gpioport, uint32_t gpios)
{
	return GPIO_REG_DOE31_0(gpioport) & (gpios & GPIO_ALL);
}

/** @brief Enable GPIO edge interrupts for selected pins.
 *
 * Call @ref gpio_clear_interrupts beforehand if stale cached edge events
 * in @ref GPIO_RIS should be discarded before unmasking.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 */
void gpio_enable_interrupts(uint32_t gpioport, uint32_t gpios)
{
	GPIO_REG_IMSET(gpioport) = gpios & GPIO_ALL;
}

/** @brief Disable GPIO edge interrupts for selected pins.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 */
void gpio_disable_interrupts(uint32_t gpioport, uint32_t gpios)
{
	GPIO_REG_IMCLR(gpioport) = gpios & GPIO_ALL;
}

/** @brief Clear pending GPIO edge interrupt flags for selected pins.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 */
void gpio_clear_interrupts(uint32_t gpioport, uint32_t gpios)
{
	GPIO_REG_ICLR(gpioport) = gpios & GPIO_ALL;
}

/** @brief Software-trigger GPIO interrupt flags for selected pins.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 */
void gpio_set_interrupts(uint32_t gpioport, uint32_t gpios)
{
	GPIO_REG_ISET(gpioport) = gpios & GPIO_ALL;
}

/** @brief Read raw GPIO interrupt status (@ref GPIO_RIS) for selected pins.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 * @returns Bitwise AND of @ref GPIO_RIS and @p gpios.
 */
uint32_t gpio_get_raw_interrupt_status(uint32_t gpioport, uint32_t gpios)
{
	return GPIO_REG_RIS(gpioport) & (gpios & GPIO_ALL);
}

/** @brief Read masked GPIO interrupt status (@ref GPIO_MIS) for selected pins.
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] gpios    Bitwise OR of @ref gpio_pin_id masks.
 * @returns Bitwise AND of @ref GPIO_MIS and @p gpios.
 */
uint32_t gpio_get_masked_interrupt_status(uint32_t gpioport, uint32_t gpios)
{
	return GPIO_REG_MIS(gpioport) & (gpios & GPIO_ALL);
}

/** @brief Configure the GPIO SVT event fabric publisher (@ref GPIO_EVTCFG).
 *
 * @param[in] gpioport GPIO port base address (@ref GPIO).
 * @param[in] dio      DIO pin index (0..25) selected as event source.
 * @param[in] enable   True to publish edge-qualified events to EVTSVT.
 */
void gpio_configure_svt_event(uint32_t gpioport, uint8_t dio, bool enable)
{
	if (dio < GPIO_PIN_COUNT) {
		uint32_t reg = ((uint32_t)dio << GPIO_EVTCFG_DIOSEL_SHIFT) &
			       GPIO_EVTCFG_DIOSEL_MASK;

		if (enable) {
			reg |= GPIO_EVTCFG_EVTEN;
		}

		GPIO_REG_EVTCFG(gpioport) = reg;
	}
}

/**@}*/
