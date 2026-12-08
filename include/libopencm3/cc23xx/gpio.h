/** @defgroup gpio_defines GPIO Defines
 *
 * @brief <b>TI CC23xx General Purpose I/O (GPIO) Registers</b>
 *
 * @ingroup CC23xx_defines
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

#ifndef LIBOPENCM3_CC23XX_GPIO_H
#define LIBOPENCM3_CC23XX_GPIO_H

#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- Port and pin definitions -------------------------------------------- */

/** @defgroup gpio_port_id GPIO Port ID
 * @{*/
#define GPIO                            GPIO_BASE
/**@}*/

/** Number of DIO pins on CC2340R5 (DIO0..DIO25) */
#define GPIO_PIN_COUNT                  26U

/** @defgroup gpio_pin_id GPIO Pin Identifiers
 * @{*/
#define GPIO0                           BIT0
#define GPIO1                           BIT1
#define GPIO2                           BIT2
#define GPIO3                           BIT3
#define GPIO4                           BIT4
#define GPIO5                           BIT5
#define GPIO6                           BIT6
#define GPIO7                           BIT7
#define GPIO8                           BIT8
#define GPIO9                           BIT9
#define GPIO10                          BIT10
#define GPIO11                          BIT11
#define GPIO12                          BIT12
#define GPIO13                          BIT13
#define GPIO14                          BIT14
#define GPIO15                          BIT15
#define GPIO16                          BIT16
#define GPIO17                          BIT17
#define GPIO18                          BIT18
#define GPIO19                          BIT19
#define GPIO20                          BIT20
#define GPIO21                          BIT21
#define GPIO22                          BIT22
#define GPIO23                          BIT23
#define GPIO24                          BIT24
#define GPIO25                          BIT25
#define GPIO_ALL                        0x03FFFFFFU
/**@}*/

/* --- GPIO registers ------------------------------------------------------ */

#define GPIO_DESC                       MMIO32(GPIO_BASE + 0x000U)
#define GPIO_DESCEX                     MMIO32(GPIO_BASE + 0x004U)
#define GPIO_IMASK                      MMIO32(GPIO_BASE + 0x044U)
#define GPIO_RIS                        MMIO32(GPIO_BASE + 0x04CU)
#define GPIO_MIS                        MMIO32(GPIO_BASE + 0x054U)
#define GPIO_ISET                       MMIO32(GPIO_BASE + 0x05CU)
#define GPIO_ICLR                       MMIO32(GPIO_BASE + 0x064U)
#define GPIO_IMSET                      MMIO32(GPIO_BASE + 0x06CU)
#define GPIO_IMCLR                      MMIO32(GPIO_BASE + 0x074U)

/** Single-pin byte-indexed output data register (DIO0..DIO25) */
#define GPIO_DOUT(pin)                  MMIO8(GPIO_BASE + 0x100U + (pin))
#define GPIO_DOUT31_0                   MMIO32(GPIO_BASE + 0x200U)
#define GPIO_DOUTSET31_0                MMIO32(GPIO_BASE + 0x210U)
#define GPIO_DOUTCLR31_0                MMIO32(GPIO_BASE + 0x220U)
#define GPIO_DOUTTGL31_0                MMIO32(GPIO_BASE + 0x230U)

/** Single-pin byte-indexed output toggle register (DIO0..DIO25) */
#define GPIO_DOUTTGL(pin)               MMIO8(GPIO_BASE + 0x300U + (pin))

/** Single-pin byte-indexed output enable register (DIO0..DIO25) */
#define GPIO_DOE(pin)                   MMIO8(GPIO_BASE + 0x400U + (pin))
#define GPIO_DOE31_0                    MMIO32(GPIO_BASE + 0x500U)
#define GPIO_DOESET31_0                 MMIO32(GPIO_BASE + 0x510U)
#define GPIO_DOECLR31_0                 MMIO32(GPIO_BASE + 0x520U)
#define GPIO_DOETGL31_0                 MMIO32(GPIO_BASE + 0x530U)

/** Single-pin byte-indexed input data register (DIO0..DIO25) */
#define GPIO_DIN(pin)                   MMIO8(GPIO_BASE + 0x600U + (pin))
#define GPIO_DIN31_0                    MMIO32(GPIO_BASE + 0x700U)

#define GPIO_EVTCFG                     MMIO32(GPIO_BASE + 0x800U)

BEGIN_DECLS

void gpio_set(uint32_t gpioport, uint32_t gpios);
void gpio_clear(uint32_t gpioport, uint32_t gpios);
uint32_t gpio_get(uint32_t gpioport, uint32_t gpios);
void gpio_toggle(uint32_t gpioport, uint32_t gpios);
void gpio_set_output_enable(uint32_t gpioport, uint32_t gpios);
void gpio_clear_output_enable(uint32_t gpioport, uint32_t gpios);
void gpio_enable_interrupts(uint32_t gpioport, uint32_t gpios);
void gpio_disable_interrupts(uint32_t gpioport, uint32_t gpios);
uint32_t gpio_get_interrupt_status(uint32_t gpioport, uint32_t gpios);
void gpio_clear_interrupts(uint32_t gpioport, uint32_t gpios);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_GPIO_H */
