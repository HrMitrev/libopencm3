/** @defgroup gpio_defines GPIO Defines
 *
 * @brief <b>TI CC23xx General-Purpose I/O (GPIO) Registers and API</b>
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

/**@{*/

#ifndef LIBOPENCM3_CC23XX_GPIO_H
#define LIBOPENCM3_CC23XX_GPIO_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/* --- GPIO port and pin identifiers --------------------------------------- */

/** @defgroup gpio_port_id GPIO Port ID
 * @{*/
/** Single GPIO port base address on CC23xx */
#define GPIO				GPIO_BASE
/**@}*/

/** Maximum number of GPIO pins on CC2340R5 (DIO0..DIO25) */
#define GPIO_PIN_COUNT			26U

/** @defgroup gpio_pin_id GPIO Pin Identifiers
 * @{*/
#define GPIO0				BIT0
#define GPIO1				BIT1
#define GPIO2				BIT2
#define GPIO3				BIT3
#define GPIO4				BIT4
#define GPIO5				BIT5
#define GPIO6				BIT6
#define GPIO7				BIT7
#define GPIO8				BIT8
#define GPIO9				BIT9
#define GPIO10				BIT10
#define GPIO11				BIT11
#define GPIO12				BIT12
#define GPIO13				BIT13
#define GPIO14				BIT14
#define GPIO15				BIT15
#define GPIO16				BIT16
#define GPIO17				BIT17
#define GPIO18				BIT18
#define GPIO19				BIT19
#define GPIO20				BIT20
#define GPIO21				BIT21
#define GPIO22				BIT22
#define GPIO23				BIT23
#define GPIO24				BIT24
#define GPIO25				BIT25
/** Bitmask for DIO pin index n (0..25) */
#define GPIO_PIN(n)			(1U << (n))
/** Bitmask covering all 26 DIO pins (DIO0..DIO25) */
#define GPIO_ALL			0x03FFFFFFU
/**@}*/

/* --- GPIO registers ------------------------------------------------------ */

/** Module Description Register */
#define GPIO_DESC			MMIO32(GPIO_BASE + 0x000U)
/** Extended Module Description Register */
#define GPIO_DESCEX			MMIO32(GPIO_BASE + 0x004U)

/** Interrupt Mask Register */
#define GPIO_IMASK			MMIO32(GPIO_BASE + 0x044U)
/** Raw Interrupt Status Register */
#define GPIO_RIS			MMIO32(GPIO_BASE + 0x04CU)
/** Masked Interrupt Status Register */
#define GPIO_MIS			MMIO32(GPIO_BASE + 0x054U)
/** Interrupt Set Register */
#define GPIO_ISET			MMIO32(GPIO_BASE + 0x05CU)
/** Interrupt Clear Register */
#define GPIO_ICLR			MMIO32(GPIO_BASE + 0x064U)
/** Interrupt Mask Set Register */
#define GPIO_IMSET			MMIO32(GPIO_BASE + 0x06CU)
/** Interrupt Mask Clear Register */
#define GPIO_IMCLR			MMIO32(GPIO_BASE + 0x074U)

/** Byte-indexed single-pin Data Out alias (n = 0..25; reads/writes 0 or 1) */
#define GPIO_DOUT(n)			MMIO8(GPIO_BASE + 0x100U + \
					      (uint32_t)(n))
/** 32-bit Data Out Register (DIO31..DIO0) */
#define GPIO_DOUT31_0			MMIO32(GPIO_BASE + 0x200U)
/** 32-bit Data Out Set Register */
#define GPIO_DOUTSET31_0		MMIO32(GPIO_BASE + 0x210U)
/** 32-bit Data Out Clear Register */
#define GPIO_DOUTCLR31_0		MMIO32(GPIO_BASE + 0x220U)
/** 32-bit Data Out Toggle Register */
#define GPIO_DOUTTGL31_0		MMIO32(GPIO_BASE + 0x230U)

/** Byte-indexed single-pin Data Out Toggle alias (n = 0..25; write 1) */
#define GPIO_DOUTTGL(n)			MMIO8(GPIO_BASE + 0x300U + \
					      (uint32_t)(n))

/** Byte-indexed single-pin Data Out Enable alias (n = 0..25; 0 or 1) */
#define GPIO_DOE(n)			MMIO8(GPIO_BASE + 0x400U + \
					      (uint32_t)(n))
/** 32-bit Data Out Enable Register */
#define GPIO_DOE31_0			MMIO32(GPIO_BASE + 0x500U)
/** 32-bit Data Out Enable Set Register */
#define GPIO_DOESET31_0			MMIO32(GPIO_BASE + 0x510U)
/** 32-bit Data Out Enable Clear Register */
#define GPIO_DOECLR31_0			MMIO32(GPIO_BASE + 0x520U)
/** 32-bit Data Out Enable Toggle Register */
#define GPIO_DOETGL31_0			MMIO32(GPIO_BASE + 0x530U)

/** Byte-indexed single-pin Data Input alias (n = 0..25; reads 0 or 1) */
#define GPIO_DIN(n)			MMIO8(GPIO_BASE + 0x600U + \
					      (uint32_t)(n))
/** 32-bit Data Input Register */
#define GPIO_DIN31_0			MMIO32(GPIO_BASE + 0x700U)

/** SVT Event Fabric Publisher Configuration Register */
#define GPIO_EVTCFG			MMIO32(GPIO_BASE + 0x800U)

/* --- GPIO_DESCEX / GPIO_EVTCFG fields ------------------------------------ */

#define GPIO_DESCEX_NUMDIO_SHIFT	0U
#define GPIO_DESCEX_NUMDIO_MASK		0x0000003FU

/** Enable publishing selected DIO edge event onto EVTSVT */
#define GPIO_EVTCFG_EVTEN		BIT8
/** DIO pin index selected for EVTSVT event generation */
#define GPIO_EVTCFG_DIOSEL_SHIFT	0U
#define GPIO_EVTCFG_DIOSEL_MASK		0x0000003FU

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void gpio_set(uint32_t gpioport, uint32_t gpios);
void gpio_clear(uint32_t gpioport, uint32_t gpios);
void gpio_toggle(uint32_t gpioport, uint32_t gpios);
uint32_t gpio_get(uint32_t gpioport, uint32_t gpios);
uint32_t gpio_port_read(uint32_t gpioport);
void gpio_port_write(uint32_t gpioport, uint32_t data);
uint32_t gpio_port_read_output(uint32_t gpioport);

void gpio_enable_output(uint32_t gpioport, uint32_t gpios);
void gpio_disable_output(uint32_t gpioport, uint32_t gpios);
void gpio_toggle_output_enable(uint32_t gpioport, uint32_t gpios);
uint32_t gpio_get_output_enable(uint32_t gpioport, uint32_t gpios);

void gpio_enable_interrupts(uint32_t gpioport, uint32_t gpios);
void gpio_disable_interrupts(uint32_t gpioport, uint32_t gpios);
void gpio_clear_interrupts(uint32_t gpioport, uint32_t gpios);
void gpio_set_interrupts(uint32_t gpioport, uint32_t gpios);
uint32_t gpio_get_raw_interrupt_status(uint32_t gpioport, uint32_t gpios);
uint32_t gpio_get_masked_interrupt_status(uint32_t gpioport, uint32_t gpios);

void gpio_configure_svt_event(uint32_t gpioport, uint8_t dio, bool enable);

END_DECLS

#endif

/**@}*/
