/** @defgroup flash_defines Flash Controller Defines
 *
 * @ingroup MSP432E4xx_defines
 *
 * @brief Defined Constants and Types for the MSP432E4xx Flash Controller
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

#ifndef LIBOPENCM3_MSP432_E4_FLASH_H
#define LIBOPENCM3_MSP432_E4_FLASH_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/msp432/e4/memorymap.h>
#include <stdbool.h>
#include <stdint.h>

/* --- Flash Controller Registers ------------------------------------------ */

/** Flash Memory Address */
#define FLASH_FMA		MMIO32(FLASH_CTRL_BASE + 0x000U)
/** Flash Memory Data */
#define FLASH_FMD		MMIO32(FLASH_CTRL_BASE + 0x004U)
/** Flash Memory Control */
#define FLASH_FMC		MMIO32(FLASH_CTRL_BASE + 0x008U)
/** Flash Controller Raw Interrupt Status */
#define FLASH_FCRIS		MMIO32(FLASH_CTRL_BASE + 0x00CU)
/** Flash Controller Interrupt Mask */
#define FLASH_FCIM		MMIO32(FLASH_CTRL_BASE + 0x010U)
/** Flash Controller Masked Interrupt Status and Clear */
#define FLASH_FCMISC		MMIO32(FLASH_CTRL_BASE + 0x014U)
/** Flash Memory Control 2 */
#define FLASH_FMC2		MMIO32(FLASH_CTRL_BASE + 0x020U)
/** Flash Write Buffer Valid */
#define FLASH_FWBVAL		MMIO32(FLASH_CTRL_BASE + 0x030U)
/** Flash Program/Erase Key */
#define FLASH_FLPEKEY		MMIO32(FLASH_CTRL_BASE + 0x03CU)
/** Flash Write Buffer n (n = 0..31) */
#define FLASH_FWBN(n)		MMIO32(FLASH_CTRL_BASE + 0x100U + ((n) * 4U))
/** Flash Peripheral Properties / Size */
#define FLASH_PP		MMIO32(FLASH_CTRL_BASE + 0xFC0U)
/** SRAM Size */
#define FLASH_SSIZE		MMIO32(FLASH_CTRL_BASE + 0xFC4U)
/** Flash Configuration Register */
#define FLASH_CONF		MMIO32(FLASH_CTRL_BASE + 0xFC8U)
/** ROM Software Map */
#define FLASH_ROMSWMAP		MMIO32(FLASH_CTRL_BASE + 0xFCCU)
/** Flash DMA Address Size */
#define FLASH_DMASZ		MMIO32(FLASH_CTRL_BASE + 0xFD0U)
/** Flash DMA Starting Address */
#define FLASH_DMAST		MMIO32(FLASH_CTRL_BASE + 0xFD4U)

/* System-control-mapped flash configuration registers */
/** Boot Configuration */
#define FLASH_BOOTCFG		MMIO32(SYSCTL_BASE + 0x1D0U)
/** User Register n (n = 0..3) */
#define FLASH_USERREG(n)	MMIO32(SYSCTL_BASE + 0x1E0U + ((n) * 4U))
/** Flash Memory Protection Read Enable n (n = 0..15) */
#define FLASH_FMPRE(n)		MMIO32(SYSCTL_BASE + 0x200U + ((n) * 4U))
/** Flash Memory Protection Program Enable n (n = 0..15) */
#define FLASH_FMPPE(n)		MMIO32(SYSCTL_BASE + 0x400U + ((n) * 4U))

/* --- FLASH_FMC / FLASH_FMC2 Values --------------------------------------- */

#define FLASH_FMC_WRKEY		0xA4420000U
#define FLASH_FMC_COMT		(1U << 3U)
#define FLASH_FMC_MERASE	(1U << 2U)
#define FLASH_FMC_ERASE		(1U << 1U)
#define FLASH_FMC_WRITE		(1U << 0U)

#define FLASH_FMC2_WRKEY	0xA4420000U
#define FLASH_FMC2_WRBUF	(1U << 0U)

/* --- FLASH_FCRIS / FLASH_FCIM / FLASH_FCMISC Values ---------------------- */

#define FLASH_INT_PROGVER	(1U << 13U)
#define FLASH_INT_ERVER		(1U << 11U)
#define FLASH_INT_INVD		(1U << 10U)
#define FLASH_INT_VOLT		(1U << 9U)
#define FLASH_INT_EEPROM	(1U << 2U)
#define FLASH_INT_PROGRAM	(1U << 1U)
#define FLASH_INT_ACCESS	(1U << 0U)

/* --- FLASH_PP Values ----------------------------------------------------- */

#define FLASH_PP_SIZE_MASK	0x0000FFFFU
#define FLASH_PP_MAINSS_SHIFT	16U
#define FLASH_PP_MAINSS_MASK	(0x7U << FLASH_PP_MAINSS_SHIFT)

/* --- FLASH_CONF Values --------------------------------------------------- */

#define FLASH_CONF_FMME		(1U << 30U)
#define FLASH_CONF_SPFE		(1U << 29U)
#define FLASH_CONF_CLRTV	(1U << 20U)
#define FLASH_CONF_FPF0		(1U << 17U)
#define FLASH_CONF_FPF1		(1U << 16U)

BEGIN_DECLS

uint32_t flash_get_size(void);
uint32_t flash_get_sector_size(void);
uint32_t flash_get_sram_size(void);
int32_t flash_erase_sector(uint32_t address);
int32_t flash_mass_erase(void);
int32_t flash_program_word(uint32_t address, uint32_t data);
int32_t flash_program(uint32_t address, const uint32_t *data,
		      uint32_t word_count);
void flash_enable_interrupts(uint32_t ints);
void flash_disable_interrupts(uint32_t ints);
uint32_t flash_get_interrupt_status(bool masked);
void flash_clear_interrupt_flags(uint32_t ints);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_MSP432_E4_FLASH_H */
