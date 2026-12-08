/** @defgroup evtsvt_defines EVTSVT Defines
 *
 * @brief <b>TI CC23xx SVT Event Fabric (EVTSVT) Registers and Routing IDs</b>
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

#ifndef LIBOPENCM3_CC23XX_EVTSVT_H
#define LIBOPENCM3_CC23XX_EVTSVT_H

#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- EVTSVT registers ---------------------------------------------------- */

#define EVTSVT_DESC                     MMIO32(EVTSVT_BASE + 0x000U)
#define EVTSVT_DESCEX                   MMIO32(EVTSVT_BASE + 0x004U)
#define EVTSVT_DTB                      MMIO32(EVTSVT_BASE + 0x064U)
#define EVTSVT_SUB(sub)                 MMIO32(EVTSVT_BASE + (sub))
#define EVTSVT_DMACH(ch)                MMIO32(EVTSVT_BASE + 0xC00U + ((ch) * 4U))

/* --- Subscriber register offsets ----------------------------------------- */

/** @defgroup evtsvt_subscribers EVTSVT Event Subscribers
 * @{*/
#define EVTSVT_SUB_NMI                  0x400U
#define EVTSVT_SUB_CPUIRQ0              0x404U
#define EVTSVT_SUB_CPUIRQ1              0x408U
#define EVTSVT_SUB_CPUIRQ2              0x40CU
#define EVTSVT_SUB_CPUIRQ3              0x410U
#define EVTSVT_SUB_CPUIRQ4              0x414U
#define EVTSVT_SUB_CPUIRQ16             0x444U
#define EVTSVT_SUB_SYSTIMC0             0x450U
#define EVTSVT_SUB_SYSTIMC1             0x454U
#define EVTSVT_SUB_SYSTIMC2             0x458U
#define EVTSVT_SUB_SYSTIMC3             0x45CU
#define EVTSVT_SUB_SYSTIMC4             0x460U
#define EVTSVT_SUB_ADCTRG               0x464U
#define EVTSVT_SUB_LGPTSYNC             0x468U
#define EVTSVT_SUB_LGPT0IN0             0x46CU
#define EVTSVT_SUB_LGPT0IN1             0x470U
#define EVTSVT_SUB_LGPT0IN2             0x474U
#define EVTSVT_SUB_LGPT0TEN             0x478U
#define EVTSVT_SUB_LGPT1IN0             0x47CU
#define EVTSVT_SUB_LGPT1IN1             0x480U
#define EVTSVT_SUB_LGPT1IN2             0x484U
#define EVTSVT_SUB_LGPT1TEN             0x488U
#define EVTSVT_SUB_LGPT2IN0             0x48CU
#define EVTSVT_SUB_LGPT2IN1             0x490U
#define EVTSVT_SUB_LGPT2IN2             0x494U
#define EVTSVT_SUB_LGPT2TEN             0x498U
#define EVTSVT_SUB_LGPT3IN0             0x49CU
#define EVTSVT_SUB_LGPT3IN1             0x4A0U
#define EVTSVT_SUB_LGPT3IN2             0x4A4U
#define EVTSVT_SUB_LGPT3TEN             0x4A8U
#define EVTSVT_SUB_LRFDIN0              0x4ACU
#define EVTSVT_SUB_LRFDIN1              0x4B0U
#define EVTSVT_SUB_LRFDIN2              0x4B4U
/**@}*/

/* --- DMA channel subscriber offsets -------------------------------------- */

/** @defgroup evtsvt_dma_ch EVTSVT DMA Channel Selectors
 * @{*/
#define EVTSVT_DMA_CH0                  0xC00U
#define EVTSVT_DMA_CH1                  0xC04U
#define EVTSVT_DMA_CH2                  0xC08U
#define EVTSVT_DMA_CH3                  0xC0CU
#define EVTSVT_DMA_CH4                  0xC10U
#define EVTSVT_DMA_CH5                  0xC14U
#define EVTSVT_DMA_CH6                  0xC18U
#define EVTSVT_DMA_CH7                  0xC1CU
/**@}*/

/** Edge detect disable bit on event-driven DMA channels 6 and 7 */
#define EVTSVT_DMACH_EDGDETDIS          BIT16

/* --- Dedicated DMA channel trigger IDs (channels 0..5) ------------------- */

/** @defgroup evtsvt_dma_trig EVTSVT Dedicated DMA Triggers
 * @{*/
#define EVTSVT_DMA_TRIG_SPI0TXTRG       0x00U
#define EVTSVT_DMA_TRIG_SPI0RXTRG       0x01U
#define EVTSVT_DMA_TRIG_LAESTRGA        0x03U
#define EVTSVT_DMA_TRIG_LAESTRGB        0x04U
#define EVTSVT_DMA_TRIG_ADC0TRG         0x05U
#define EVTSVT_DMA_TRIG_UART0TXTRG      0x06U
#define EVTSVT_DMA_TRIG_UART0RXTRG      0x07U
/**@}*/

/* --- Event publisher IDs ------------------------------------------------- */

/** @defgroup evtsvt_publishers EVTSVT Event Publishers
 * @{*/
#define EVTSVT_PUB_NONE                 0x00U
#define EVTSVT_PUB_AON_NMI_SEL          0x01U
#define EVTSVT_PUB_AON_PMU_COMB         0x02U
#define EVTSVT_PUB_AON_CKM_COMB         0x03U
#define EVTSVT_PUB_AON_RTC_COMB         0x04U
#define EVTSVT_PUB_AON_DBG_COMB         0x05U
#define EVTSVT_PUB_AON_LPMCMP_IRQ       0x06U
#define EVTSVT_PUB_AON_IOC_COMB         0x07U
#define EVTSVT_PUB_SYSTIM_COMB          0x08U
#define EVTSVT_PUB_GPIO_COMB            0x09U
#define EVTSVT_PUB_GPIO_EVT             0x0AU
#define EVTSVT_PUB_FLASH_IRQ            0x0BU
#define EVTSVT_PUB_LRFD_IRQ0            0x0CU
#define EVTSVT_PUB_LRFD_IRQ1            0x0DU
#define EVTSVT_PUB_LRFD_IRQ2            0x0EU
#define EVTSVT_PUB_SPI0_COMB            0x0FU
#define EVTSVT_PUB_ADC_COMB             0x10U
#define EVTSVT_PUB_ADC_EVT              0x11U
#define EVTSVT_PUB_LGPT0_COMB           0x12U
#define EVTSVT_PUB_LGPT1_COMB           0x13U
#define EVTSVT_PUB_DMA_DONE_COMB        0x14U
#define EVTSVT_PUB_DMA_ERR              0x15U
#define EVTSVT_PUB_AES_COMB             0x16U
#define EVTSVT_PUB_UART0_COMB           0x17U
#define EVTSVT_PUB_I2C0_IRQ             0x18U
#define EVTSVT_PUB_SYSTIM_HB            0x19U
#define EVTSVT_PUB_SYSTIM_LT            0x1AU
#define EVTSVT_PUB_SYSTIM0              0x1BU
#define EVTSVT_PUB_SYSTIM1              0x1CU
#define EVTSVT_PUB_SYSTIM2              0x1DU
#define EVTSVT_PUB_SYSTIM3              0x1EU
#define EVTSVT_PUB_SYSTIM4              0x1FU
#define EVTSVT_PUB_LGPT0C0              0x20U
#define EVTSVT_PUB_LGPT0C1              0x21U
#define EVTSVT_PUB_LGPT0C2              0x22U
#define EVTSVT_PUB_LGPT0_DMA            0x23U
#define EVTSVT_PUB_LGPT0_ADC            0x24U
#define EVTSVT_PUB_LGPT1C0              0x25U
#define EVTSVT_PUB_LGPT1C1              0x26U
#define EVTSVT_PUB_LGPT1C2              0x27U
#define EVTSVT_PUB_LGPT1_DMA            0x28U
#define EVTSVT_PUB_LGPT1_ADC            0x29U
#define EVTSVT_PUB_LRFD_EVT0            0x2AU
#define EVTSVT_PUB_LRFD_EVT1            0x2BU
#define EVTSVT_PUB_LRFD_EVT2            0x2CU
#define EVTSVT_PUB_LGPT2C0              0x2EU
#define EVTSVT_PUB_LGPT2C1              0x2FU
#define EVTSVT_PUB_LGPT2C2              0x30U
#define EVTSVT_PUB_LGPT2_COMB           0x31U
#define EVTSVT_PUB_LGPT2_DMA            0x32U
#define EVTSVT_PUB_LGPT2_ADC            0x33U
#define EVTSVT_PUB_LGPT3C0              0x34U
#define EVTSVT_PUB_LGPT3C1              0x35U
#define EVTSVT_PUB_LGPT3C2              0x36U
#define EVTSVT_PUB_LGPT3_COMB           0x37U
#define EVTSVT_PUB_LGPT3_DMA            0x38U
#define EVTSVT_PUB_LGPT3_ADC            0x39U
/**@}*/

BEGIN_DECLS

void evtsvt_configure_event(uint32_t subscriber, uint32_t pub_id);
void evtsvt_configure_dma(uint32_t channel, uint32_t id);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_EVTSVT_H */
