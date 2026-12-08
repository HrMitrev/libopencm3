/** @defgroup peripheral_addresses Peripheral Addresses
 *
 * @brief <b>TI CC23xx Memory Map</b>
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

#ifndef LIBOPENCM3_CC23XX_MEMORYMAP_H
#define LIBOPENCM3_CC23XX_MEMORYMAP_H

#include <libopencm3/cm3/memorymap.h>

/**@{*/

/* --- Memory map ---------------------------------------------------------- */

#define FLASH_BASE                      (0x00000000U)
#define FLASH_MAIN_SIZE                 (0x00080000U)

#define ROM_BASE                        (0x0F000000U)
#define ROM_SIZE                        (0x00003000U)

#define SRAM_MAIN_BASE                  (0x20000000U)
#define SRAM_MAIN_SIZE                  (0x00009000U)

#define PERIPH_BASE                     (0x40000000U)

/* Always-On / ULL peripherals */
#define PMCTL_BASE                      (PERIPH_BASE + 0x00000U)
#define CKMD_BASE                       (PERIPH_BASE + 0x01000U)
#define RTC_BASE                        (PERIPH_BASE + 0x02000U)
#define IOC_BASE                        (PERIPH_BASE + 0x03000U)
#define SYS0_BASE                       (PERIPH_BASE + 0x04000U)
#define EVTULL_BASE                     (PERIPH_BASE + 0x05000U)
#define PMUD_BASE                       (PERIPH_BASE + 0x06000U)
#define DBGSS_BASE                      (PERIPH_BASE + 0x0F000U)

/* SVT / system peripherals */
#define CLKCTL_BASE                     (PERIPH_BASE + 0x20000U)
#define FLASH_CTRL_BASE                 (PERIPH_BASE + 0x21000U)
#define SYSTIM_BASE                     (PERIPH_BASE + 0x22000U)
#define GPIO_BASE                       (PERIPH_BASE + 0x23000U)
#define VIMS_BASE                       (PERIPH_BASE + 0x24000U)
#define EVTSVT_BASE                     (PERIPH_BASE + 0x25000U)
#define DMA_BASE                        (PERIPH_BASE + 0x26000U)

/* Serial and analog peripherals */
#define SPI0_BASE                       (PERIPH_BASE + 0x30000U)
#define UART0_BASE                      (PERIPH_BASE + 0x34000U)
#define I2C0_BASE                       (PERIPH_BASE + 0x38000U)
#define ADC_BASE                        (PERIPH_BASE + 0x50000U)

/* Low-power general purpose timers */
#define LGPT0_BASE                      (PERIPH_BASE + 0x60000U)
#define LGPT1_BASE                      (PERIPH_BASE + 0x61000U)
#define LGPT2_BASE                      (PERIPH_BASE + 0x62000U)
#define LGPT3_BASE                      (PERIPH_BASE + 0x63000U)

/* Low-power radio frequency domain (LRFD) */
#define LRFDDBELL_BASE                  (PERIPH_BASE + 0x80000U)
#define LRFDPBE_BASE                    (PERIPH_BASE + 0x81000U)
#define LRFDPBE32_BASE                  (PERIPH_BASE + 0x81400U)
#define LRFDTXF_BASE                    (PERIPH_BASE + 0x81800U)
#define LRFDRXF_BASE                    (PERIPH_BASE + 0x81C00U)
#define LRFDMDM_BASE                    (PERIPH_BASE + 0x82000U)
#define LRFDMDM32_BASE                  (PERIPH_BASE + 0x82400U)
#define LRFDRFE_BASE                    (PERIPH_BASE + 0x83000U)
#define LRFDRFE32_BASE                  (PERIPH_BASE + 0x83400U)
#define LRFDTRC_BASE                    (PERIPH_BASE + 0x84000U)
#define LRFDS2R_BASE                    (PERIPH_BASE + 0x85000U)

#define LRFD_PBERAM_BASE                (PERIPH_BASE + 0x90000U)
#define LRFD_PBERAM_SIZE                (0x00001000U)
#define LRFD_BUFRAM_BASE                (PERIPH_BASE + 0x92000U)
#define LRFD_BUFRAM_SIZE                (0x00000600U)
#define LRFD_MCERAM_BASE                (PERIPH_BASE + 0x94000U)
#define LRFD_MCERAM_SIZE                (0x00001000U)
#define LRFD_RFERAM_BASE                (PERIPH_BASE + 0x96000U)
#define LRFD_RFERAM_SIZE                (0x00001000U)
#define LRFD_S2RRAM_BASE                (PERIPH_BASE + 0x98000U)
#define LRFD_S2RRAM_SIZE                (0x00001000U)

/* AES accelerator */
#define AES_BASE                        (PERIPH_BASE + 0xC0000U)

/* Configuration flash sectors */
#define FCFG_BASE                       (0x4E000000U)
#define FCFG_SIZE                       (0x00000400U)
#define CCFG_BASE                       (0x4E020000U)
#define CCFG_SIZE                       (0x00000800U)

/**@}*/

#endif /* LIBOPENCM3_CC23XX_MEMORYMAP_H */
