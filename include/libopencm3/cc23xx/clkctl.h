/** @defgroup clkctl_defines CLKCTL Defines
 *
 * @brief <b>TI CC23xx Clock Controller (CLKCTL) Registers and API</b>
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

/** Module Description Register */
#define CLKCTL_DESC			MMIO32(CLKCTL_BASE + 0x000U)
/** Extended Description Register 0 (peripheral IP availability) */
#define CLKCTL_DESCEX0			MMIO32(CLKCTL_BASE + 0x004U)
/** Extended Description Register 1 (flash/SRAM/radio options) */
#define CLKCTL_DESCEX1			MMIO32(CLKCTL_BASE + 0x008U)
/** Clock Configuration Register 0 (read-only enabled clock status) */
#define CLKCTL_CLKCFG0			MMIO32(CLKCTL_BASE + 0x00CU)
/** Clock Configuration Register 1 */
#define CLKCTL_CLKCFG1			MMIO32(CLKCTL_BASE + 0x010U)
/** Clock Enable Set Register 0 (write 1 to enable peripheral clocks) */
#define CLKCTL_CLKENSET0		MMIO32(CLKCTL_BASE + 0x014U)
/** Clock Enable Set Register 1 */
#define CLKCTL_CLKENSET1		MMIO32(CLKCTL_BASE + 0x018U)
/** Clock Enable Clear Register 0 (write 1 to disable peripheral clocks) */
#define CLKCTL_CLKENCLR0		MMIO32(CLKCTL_BASE + 0x020U)
/** Clock Enable Clear Register 1 */
#define CLKCTL_CLKENCLR1		MMIO32(CLKCTL_BASE + 0x024U)
/** Standby Pointer Register (saved MSP across standby) */
#define CLKCTL_STBYPTR			MMIO32(CLKCTL_BASE + 0x03CU)
/** IDLE Configuration Register (flash LDO mode in SLEEP/IDLE) */
#define CLKCTL_IDLECFG			MMIO32(CLKCTL_BASE + 0x048U)

/* --- CLKCTL_DESC fields -------------------------------------------------- */

/** Module ID field */
#define CLKCTL_DESC_MODID_SHIFT		16U
#define CLKCTL_DESC_MODID_MASK		0xFFFF0000U
/** Standard IP MMR block offset field */
#define CLKCTL_DESC_STDIPOFF_SHIFT	12U
#define CLKCTL_DESC_STDIPOFF_MASK	0x0000F000U
/** IP instance index field */
#define CLKCTL_DESC_INSTIDX_SHIFT	8U
#define CLKCTL_DESC_INSTIDX_MASK	0x00000F00U
/** Major revision field */
#define CLKCTL_DESC_MAJREV_SHIFT	4U
#define CLKCTL_DESC_MAJREV_MASK		0x000000F0U
/** Minor revision field */
#define CLKCTL_DESC_MINREV_SHIFT	0U
#define CLKCTL_DESC_MINREV_MASK		0x0000000FU

/* --- Peripheral clock bits (DESCEX0 / CLKCFG0 / CLKENSET0 / CLKENCLR0) --- */

/** @defgroup clkctl_periphs CLKCTL peripheral clock bitmasks
 * @{*/
/** GPIO peripheral clock */
#define CLKCTL_GPIO			BIT0
/** Low-power RF domain (LRFD) bridge clock */
#define CLKCTL_LRFD			BIT1
/** UART0 peripheral clock */
#define CLKCTL_UART0			BIT2
/** I2C0 peripheral clock */
#define CLKCTL_I2C0			BIT6
/** SPI0 peripheral clock */
#define CLKCTL_SPI0			BIT10
/** ADC0 peripheral clock */
#define CLKCTL_ADC0			BIT14
/** LAES (AES accelerator) peripheral clock */
#define CLKCTL_LAES			BIT16
/** uDMA peripheral clock */
#define CLKCTL_DMA			BIT17
/** LGPT0 peripheral clock */
#define CLKCTL_LGPT0			BIT27
/** LGPT1 peripheral clock */
#define CLKCTL_LGPT1			BIT28
/** LGPT2 peripheral clock */
#define CLKCTL_LGPT2			BIT29
/** LGPT3 peripheral clock */
#define CLKCTL_LGPT3			BIT30
/** Mask of all valid peripheral clock bits in group 0 */
#define CLKCTL_PERIPH_ALL		(CLKCTL_GPIO | CLKCTL_LRFD | \
					 CLKCTL_UART0 | CLKCTL_I2C0 | \
					 CLKCTL_SPI0 | CLKCTL_ADC0 | \
					 CLKCTL_LAES | CLKCTL_DMA | \
					 CLKCTL_LGPT0 | CLKCTL_LGPT1 | \
					 CLKCTL_LGPT2 | CLKCTL_LGPT3)
/**@}*/

/* --- CLKCTL_DESCEX1 fields ----------------------------------------------- */

/** System flash size level field */
#define CLKCTL_DESCEX1_FLASHSZ_SHIFT	30U
#define CLKCTL_DESCEX1_FLASHSZ_MASK	0xC0000000U
#define CLKCTL_DESCEX1_FLASHSZ_SZ0	0x00000000U
#define CLKCTL_DESCEX1_FLASHSZ_SZ1	0x40000000U
#define CLKCTL_DESCEX1_FLASHSZ_SZ2	0x80000000U
#define CLKCTL_DESCEX1_FLASHSZ_SZ3	0xC0000000U

/** System SRAM size level field */
#define CLKCTL_DESCEX1_SRAMSZ_SHIFT	28U
#define CLKCTL_DESCEX1_SRAMSZ_MASK	0x30000000U
#define CLKCTL_DESCEX1_SRAMSZ_SZ0	0x00000000U
#define CLKCTL_DESCEX1_SRAMSZ_SZ1	0x10000000U
#define CLKCTL_DESCEX1_SRAMSZ_SZ2	0x20000000U
#define CLKCTL_DESCEX1_SRAMSZ_SZ3	0x30000000U

/** System radio feature availability field */
#define CLKCTL_DESCEX1_ROPT_SHIFT	8U
#define CLKCTL_DESCEX1_ROPT_MASK	0x0000FF00U
#define CLKCTL_DESCEX1_ROPT_MAX		0x0000FF00U

/* --- CLKCTL_IDLECFG fields ----------------------------------------------- */

/** Flash LDO mode in SLEEP/IDLE (0 = LDO on, 1 = LDO off) */
#define CLKCTL_IDLECFG_MODE		BIT0
#define CLKCTL_IDLECFG_MODE_LDO_ON	0x00000000U
#define CLKCTL_IDLECFG_MODE_LDO_OFF	BIT0

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void clkctl_periph_clock_enable(uint32_t periph);
void clkctl_periph_clock_disable(uint32_t periph);
bool clkctl_periph_clock_is_enabled(uint32_t periph);
void clkctl_periph_clock_wait_enabled(uint32_t periph);
uint32_t clkctl_get_enabled_clocks(void);
bool clkctl_periph_is_available(uint32_t periph);

void clkctl_enable_flash_ldo_off_in_idle(void);
void clkctl_disable_flash_ldo_off_in_idle(void);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_CLKCTL_H */
