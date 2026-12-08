/** @defgroup clkctl_defines CLKCTL Defines
 *
 * @brief <b>TI CC23xx Peripheral Clock Controller (CLKCTL) Registers</b>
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

#ifndef LIBOPENCM3_CC23XX_CLKCTL_H
#define LIBOPENCM3_CC23XX_CLKCTL_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- CLKCTL registers ---------------------------------------------------- */

#define CLKCTL_DESC                     MMIO32(CLKCTL_BASE + 0x000U)
#define CLKCTL_DESCEX0                  MMIO32(CLKCTL_BASE + 0x004U)
#define CLKCTL_DESCEX1                  MMIO32(CLKCTL_BASE + 0x008U)
#define CLKCTL_CLKCFG0                  MMIO32(CLKCTL_BASE + 0x00CU)
#define CLKCTL_CLKCFG1                  MMIO32(CLKCTL_BASE + 0x010U)
#define CLKCTL_CLKENSET0                MMIO32(CLKCTL_BASE + 0x014U)
#define CLKCTL_CLKENSET1                MMIO32(CLKCTL_BASE + 0x018U)
#define CLKCTL_CLKENCLR0                MMIO32(CLKCTL_BASE + 0x020U)
#define CLKCTL_CLKENCLR1                MMIO32(CLKCTL_BASE + 0x024U)
#define CLKCTL_STBYPTR                  MMIO32(CLKCTL_BASE + 0x03CU)
#define CLKCTL_IDLECFG                  MMIO32(CLKCTL_BASE + 0x048U)

/* --- Peripheral clock enable bit masks (CLKCFG0 / CLKENSET0 / CLKENCLR0) - */

/** @defgroup clkctl_periph CLKCTL Peripheral Clock Bits
 * @{*/
#define CLKCTL_GPIO                     BIT0
#define CLKCTL_LRFD                     BIT1
#define CLKCTL_UART0                    BIT2
#define CLKCTL_I2C0                     BIT6
#define CLKCTL_SPI0                     BIT10
#define CLKCTL_ADC0                     BIT14
#define CLKCTL_LAES                     BIT16
#define CLKCTL_DMA                      BIT17
#define CLKCTL_LGPT0                    BIT27
#define CLKCTL_LGPT1                    BIT28
#define CLKCTL_LGPT2                    BIT29
#define CLKCTL_LGPT3                    BIT30
/**@}*/

/* --- CLKCTL_IDLECFG values ----------------------------------------------- */

/** Flash LDO off in SLEEP/IDLE mode (0 = LDO on, 1 = LDO off) */
#define CLKCTL_IDLECFG_MODE             BIT0

BEGIN_DECLS

void clkctl_periph_clock_enable(uint32_t periph);
void clkctl_periph_clock_disable(uint32_t periph);
bool clkctl_periph_clock_is_enabled(uint32_t periph);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_CLKCTL_H */
