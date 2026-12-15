/** @defgroup evtsvt_defines EVTSVT Defines
 *
 * @brief <b>TI CC23xx Standard-Voltage Event Fabric (EVTSVT)
 * Registers and API</b>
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

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- EVTSVT registers ---------------------------------------------------- */

/** Module Description Register */
#define EVTSVT_DESC			MMIO32(EVTSVT_BASE + 0x000U)
/** Extended Description Register */
#define EVTSVT_DESCEX			MMIO32(EVTSVT_BASE + 0x004U)
/** Digital Test Bus Control Register */
#define EVTSVT_DTB			MMIO32(EVTSVT_BASE + 0x064U)

/** CPU NMI Output Selection Register */
#define EVTSVT_NMISEL			MMIO32(EVTSVT_BASE + 0x400U)
/** CPU Interrupt n Output Selection Register (n = 0..18) */
#define EVTSVT_CPUIRQSEL(n)		MMIO32(EVTSVT_BASE + 0x404U + \
					       ((n) * 4U))
#define EVTSVT_CPUIRQ0SEL		MMIO32(EVTSVT_BASE + 0x404U)
#define EVTSVT_CPUIRQ1SEL		MMIO32(EVTSVT_BASE + 0x408U)
#define EVTSVT_CPUIRQ2SEL		MMIO32(EVTSVT_BASE + 0x40CU)
#define EVTSVT_CPUIRQ3SEL		MMIO32(EVTSVT_BASE + 0x410U)
#define EVTSVT_CPUIRQ4SEL		MMIO32(EVTSVT_BASE + 0x414U)
#define EVTSVT_CPUIRQ5SEL		MMIO32(EVTSVT_BASE + 0x418U)
#define EVTSVT_CPUIRQ6SEL		MMIO32(EVTSVT_BASE + 0x41CU)
#define EVTSVT_CPUIRQ7SEL		MMIO32(EVTSVT_BASE + 0x420U)
#define EVTSVT_CPUIRQ8SEL		MMIO32(EVTSVT_BASE + 0x424U)
#define EVTSVT_CPUIRQ9SEL		MMIO32(EVTSVT_BASE + 0x428U)
#define EVTSVT_CPUIRQ10SEL		MMIO32(EVTSVT_BASE + 0x42CU)
#define EVTSVT_CPUIRQ11SEL		MMIO32(EVTSVT_BASE + 0x430U)
#define EVTSVT_CPUIRQ12SEL		MMIO32(EVTSVT_BASE + 0x434U)
#define EVTSVT_CPUIRQ13SEL		MMIO32(EVTSVT_BASE + 0x438U)
#define EVTSVT_CPUIRQ14SEL		MMIO32(EVTSVT_BASE + 0x43CU)
#define EVTSVT_CPUIRQ15SEL		MMIO32(EVTSVT_BASE + 0x440U)
#define EVTSVT_CPUIRQ16SEL		MMIO32(EVTSVT_BASE + 0x444U)
#define EVTSVT_CPUIRQ17SEL		MMIO32(EVTSVT_BASE + 0x448U)
#define EVTSVT_CPUIRQ18SEL		MMIO32(EVTSVT_BASE + 0x44CU)

/** SYSTIM Channel n Output Selection Register (n = 0..4; C1 is R/W) */
#define EVTSVT_SYSTIMCSEL(n)		MMIO32(EVTSVT_BASE + 0x450U + \
					       ((n) * 4U))
#define EVTSVT_SYSTIMC0SEL		MMIO32(EVTSVT_BASE + 0x450U)
#define EVTSVT_SYSTIMC1SEL		MMIO32(EVTSVT_BASE + 0x454U)
#define EVTSVT_SYSTIMC2SEL		MMIO32(EVTSVT_BASE + 0x458U)
#define EVTSVT_SYSTIMC3SEL		MMIO32(EVTSVT_BASE + 0x45CU)
#define EVTSVT_SYSTIMC4SEL		MMIO32(EVTSVT_BASE + 0x460U)

/** ADC Hardware Trigger Output Selection Register */
#define EVTSVT_ADCTRGSEL		MMIO32(EVTSVT_BASE + 0x464U)
/** LGPT Sync Output Selection Register */
#define EVTSVT_LGPTSYNCSEL		MMIO32(EVTSVT_BASE + 0x468U)

/** LGPT0 Input / Timer Enable Selection Registers */
#define EVTSVT_LGPT0IN0SEL		MMIO32(EVTSVT_BASE + 0x46CU)
#define EVTSVT_LGPT0IN1SEL		MMIO32(EVTSVT_BASE + 0x470U)
#define EVTSVT_LGPT0IN2SEL		MMIO32(EVTSVT_BASE + 0x474U)
#define EVTSVT_LGPT0TENSEL		MMIO32(EVTSVT_BASE + 0x478U)

/** LGPT1 Input / Timer Enable Selection Registers */
#define EVTSVT_LGPT1IN0SEL		MMIO32(EVTSVT_BASE + 0x47CU)
#define EVTSVT_LGPT1IN1SEL		MMIO32(EVTSVT_BASE + 0x480U)
#define EVTSVT_LGPT1IN2SEL		MMIO32(EVTSVT_BASE + 0x484U)
#define EVTSVT_LGPT1TENSEL		MMIO32(EVTSVT_BASE + 0x488U)

/** LGPT2 Input / Timer Enable Selection Registers */
#define EVTSVT_LGPT2IN0SEL		MMIO32(EVTSVT_BASE + 0x48CU)
#define EVTSVT_LGPT2IN1SEL		MMIO32(EVTSVT_BASE + 0x490U)
#define EVTSVT_LGPT2IN2SEL		MMIO32(EVTSVT_BASE + 0x494U)
#define EVTSVT_LGPT2TENSEL		MMIO32(EVTSVT_BASE + 0x498U)

/** LGPT3 Input / Timer Enable Selection Registers */
#define EVTSVT_LGPT3IN0SEL		MMIO32(EVTSVT_BASE + 0x49CU)
#define EVTSVT_LGPT3IN1SEL		MMIO32(EVTSVT_BASE + 0x4A0U)
#define EVTSVT_LGPT3IN2SEL		MMIO32(EVTSVT_BASE + 0x4A4U)
#define EVTSVT_LGPT3TENSEL		MMIO32(EVTSVT_BASE + 0x4A8U)

/** LRFD Input Selection Registers (read-only: SYSTIM2..4) */
#define EVTSVT_LRFDIN0SEL		MMIO32(EVTSVT_BASE + 0x4ACU)
#define EVTSVT_LRFDIN1SEL		MMIO32(EVTSVT_BASE + 0x4B0U)
#define EVTSVT_LRFDIN2SEL		MMIO32(EVTSVT_BASE + 0x4B4U)

/** DMA Channel n Output Selection Register (n = 0..7) */
#define EVTSVT_DMACHSEL(n)		MMIO32(EVTSVT_BASE + 0xC00U + \
					       ((n) * 4U))
#define EVTSVT_DMACH0SEL		MMIO32(EVTSVT_BASE + 0xC00U)
#define EVTSVT_DMACH1SEL		MMIO32(EVTSVT_BASE + 0xC04U)
#define EVTSVT_DMACH2SEL		MMIO32(EVTSVT_BASE + 0xC08U)
#define EVTSVT_DMACH3SEL		MMIO32(EVTSVT_BASE + 0xC0CU)
#define EVTSVT_DMACH4SEL		MMIO32(EVTSVT_BASE + 0xC10U)
#define EVTSVT_DMACH5SEL		MMIO32(EVTSVT_BASE + 0xC14U)
#define EVTSVT_DMACH6SEL		MMIO32(EVTSVT_BASE + 0xC18U)
#define EVTSVT_DMACH7SEL		MMIO32(EVTSVT_BASE + 0xC1CU)

/* --- Register field masks ------------------------------------------------ */

/** Publisher ID field mask (6-bit PUBID in subscriber and DMACH6/7 regs) */
#define EVTSVT_PUBID_MASK		0x0000003FU
/** Dedicated DMA channel trigger ID field mask (3-bit IPID in DMACH0..5) */
#define EVTSVT_DMACH_IPID_MASK		0x00000007U
/** Edge detect disable on event-driven DMA channels 6 and 7 (0 = enabled) */
#define EVTSVT_DMACH_EDGDETDIS		BIT16

/* --- Subscriber IDs (register byte offsets from EVTSVT_BASE) ------------- */

/** @defgroup evtsvt_subscribers EVTSVT configurable subscriber IDs
 * @{*/
#define EVTSVT_SUB_NMI			0x00000400U
#define EVTSVT_SUB_CPUIRQ0		0x00000404U
#define EVTSVT_SUB_CPUIRQ1		0x00000408U
#define EVTSVT_SUB_CPUIRQ2		0x0000040CU
#define EVTSVT_SUB_CPUIRQ3		0x00000410U
#define EVTSVT_SUB_CPUIRQ4		0x00000414U
#define EVTSVT_SUB_CPUIRQ16		0x00000444U
#define EVTSVT_SUB_SYSTIMC1		0x00000454U
#define EVTSVT_SUB_ADCTRG		0x00000464U
#define EVTSVT_SUB_LGPTSYNC		0x00000468U
#define EVTSVT_SUB_LGPT0IN0		0x0000046CU
#define EVTSVT_SUB_LGPT0IN1		0x00000470U
#define EVTSVT_SUB_LGPT0IN2		0x00000474U
#define EVTSVT_SUB_LGPT0TEN		0x00000478U
#define EVTSVT_SUB_LGPT1IN0		0x0000047CU
#define EVTSVT_SUB_LGPT1IN1		0x00000480U
#define EVTSVT_SUB_LGPT1IN2		0x00000484U
#define EVTSVT_SUB_LGPT1TEN		0x00000488U
#define EVTSVT_SUB_LGPT2IN0		0x0000048CU
#define EVTSVT_SUB_LGPT2IN1		0x00000490U
#define EVTSVT_SUB_LGPT2IN2		0x00000494U
#define EVTSVT_SUB_LGPT2TEN		0x00000498U
#define EVTSVT_SUB_LGPT3IN0		0x0000049CU
#define EVTSVT_SUB_LGPT3IN1		0x000004A0U
#define EVTSVT_SUB_LGPT3IN2		0x000004A4U
#define EVTSVT_SUB_LGPT3TEN		0x000004A8U
/**@}*/

/** Minimum valid configurable subscriber register offset */
#define EVTSVT_SUB_MIN			EVTSVT_SUB_NMI
/** Maximum valid configurable subscriber register offset */
#define EVTSVT_SUB_MAX			EVTSVT_SUB_LGPT3TEN

/* --- DMA channel IDs (register byte offsets from EVTSVT_BASE) ------------ */

/** @defgroup evtsvt_dma_ch EVTSVT DMA channel subscriber IDs
 * @{*/
/** Dedicated DMA channel 0 (DCH: SPI0TXTRG / UART0RXTRG) */
#define EVTSVT_DMA_CH0			0x00000C00U
/** Dedicated DMA channel 1 (DCH: SPI0RXTRG / UART0TXTRG) */
#define EVTSVT_DMA_CH1			0x00000C04U
/** Dedicated DMA channel 2 (DCH: UART0TXTRG) */
#define EVTSVT_DMA_CH2			0x00000C08U
/** Dedicated DMA channel 3 (DCH: ADC0TRG / UART0RXTRG) */
#define EVTSVT_DMA_CH3			0x00000C0CU
/** Dedicated DMA channel 4 (DCH: LAESTRGA) */
#define EVTSVT_DMA_CH4			0x00000C10U
/** Dedicated DMA channel 5 (DCH: LAESTRGB / ADC0TRG) */
#define EVTSVT_DMA_CH5			0x00000C14U
/** Event-driven DMA channel 6 (ECH: any EVTSVT_PUB_*) */
#define EVTSVT_DMA_CH6			0x00000C18U
/** Event-driven DMA channel 7 (ECH: any EVTSVT_PUB_*) */
#define EVTSVT_DMA_CH7			0x00000C1CU
/**@}*/

/** Minimum valid DMA channel register offset */
#define EVTSVT_DMA_CH_MIN		EVTSVT_DMA_CH0
/** Maximum valid DMA channel register offset */
#define EVTSVT_DMA_CH_MAX		EVTSVT_DMA_CH7

/* --- Dedicated DMA trigger IDs (IPID for DMA channels 0..5) -------------- */

/** @defgroup evtsvt_dma_trig EVTSVT dedicated DMA channel triggers (IPID)
 * @{*/
#define EVTSVT_DMA_TRIG_SPI0TXTRG	0x00U
#define EVTSVT_DMA_TRIG_SPI0RXTRG	0x01U
#define EVTSVT_DMA_TRIG_LAESTRGA	0x03U
#define EVTSVT_DMA_TRIG_LAESTRGB	0x04U
#define EVTSVT_DMA_TRIG_ADC0TRG		0x05U
#define EVTSVT_DMA_TRIG_UART0TXTRG	0x06U
#define EVTSVT_DMA_TRIG_UART0RXTRG	0x07U
/**@}*/

/** Maximum valid dedicated DMA trigger IPID */
#define EVTSVT_DMA_TRIG_MAX		EVTSVT_DMA_TRIG_UART0RXTRG

/* --- Event publisher IDs (PUBID) ----------------------------------------- */

/** @defgroup evtsvt_publishers EVTSVT event publisher IDs (PUBID)
 * @{*/
/** Always inactive (no event) */
#define EVTSVT_PUB_NONE			0x00U
/** AON NMI selected via EVTULL_NMISEL (valid for EVTSVT_SUB_NMI only) */
#define EVTSVT_PUB_AON_NMI_SEL		0x01U
/** PMU combined interrupt (BATMON) */
#define EVTSVT_PUB_AON_PMU_COMB		0x02U
/** CKMD combined interrupt */
#define EVTSVT_PUB_AON_CKM_COMB		0x03U
/** AON RTC combined event */
#define EVTSVT_PUB_AON_RTC_COMB		0x04U
/** DebugSS combined interrupt */
#define EVTSVT_PUB_AON_DBG_COMB		0x05U
/** AON low-power comparator interrupt */
#define EVTSVT_PUB_AON_LPMCMP_IRQ	0x06U
/** IOC synchronous combined event */
#define EVTSVT_PUB_AON_IOC_COMB		0x07U
/** SYSTIM combined interrupt */
#define EVTSVT_PUB_SYSTIM_COMB		0x08U
/** GPIO combined wakeup interrupt */
#define EVTSVT_PUB_GPIO_COMB		0x09U
/** GPIO generic published event */
#define EVTSVT_PUB_GPIO_EVT		0x0AU
/** Alias for @ref EVTSVT_PUB_GPIO_EVT matching TI driverlib naming */
#define EVTSVT_PUB_GPIO_EVT0		EVTSVT_PUB_GPIO_EVT
/** Flash controller interrupt */
#define EVTSVT_PUB_FLASH_IRQ		0x0BU
/** LRFD combined interrupt 0 (LRFDDBELL_MIS0) */
#define EVTSVT_PUB_LRFD_IRQ0		0x0CU
/** LRFD combined interrupt 1 (LRFDDBELL_MIS1) */
#define EVTSVT_PUB_LRFD_IRQ1		0x0DU
/** LRFD combined interrupt 2 (LRFDDBELL_MIS2) */
#define EVTSVT_PUB_LRFD_IRQ2		0x0EU
/** SPI0 combined interrupt */
#define EVTSVT_PUB_SPI0_COMB		0x0FU
/** ADC combined interrupt (ADC_MIS0) */
#define EVTSVT_PUB_ADC_COMB		0x10U
/** ADC published event (ADC_MIS1) */
#define EVTSVT_PUB_ADC_EVT		0x11U
/** LGPT0 combined interrupt */
#define EVTSVT_PUB_LGPT0_COMB		0x12U
/** LGPT1 combined interrupt */
#define EVTSVT_PUB_LGPT1_COMB		0x13U
/** uDMA combined transfer-done interrupt */
#define EVTSVT_PUB_DMA_DONE_COMB	0x14U
/** uDMA bus error interrupt */
#define EVTSVT_PUB_DMA_ERR		0x15U
/** AES combined interrupt */
#define EVTSVT_PUB_AES_COMB		0x16U
/** UART0 combined interrupt */
#define EVTSVT_PUB_UART0_COMB		0x17U
/** I2C0 interrupt */
#define EVTSVT_PUB_I2C0_IRQ		0x18U
/** SYSTIM heartbeat event */
#define EVTSVT_PUB_SYSTIM_HB		0x19U
/** SYSTIM synchronized LFTICK event */
#define EVTSVT_PUB_SYSTIM_LT		0x1AU
/** SYSTIM channel 0 event */
#define EVTSVT_PUB_SYSTIM0		0x1BU
/** SYSTIM channel 1 event */
#define EVTSVT_PUB_SYSTIM1		0x1CU
/** SYSTIM channel 2 event */
#define EVTSVT_PUB_SYSTIM2		0x1DU
/** SYSTIM channel 3 event */
#define EVTSVT_PUB_SYSTIM3		0x1EU
/** SYSTIM channel 4 event */
#define EVTSVT_PUB_SYSTIM4		0x1FU
/** LGPT0 compare/capture channel 0 event */
#define EVTSVT_PUB_LGPT0C0		0x20U
/** LGPT0 compare/capture channel 1 event */
#define EVTSVT_PUB_LGPT0C1		0x21U
/** LGPT0 compare/capture channel 2 event */
#define EVTSVT_PUB_LGPT0C2		0x22U
/** LGPT0 DMA request event */
#define EVTSVT_PUB_LGPT0_DMA		0x23U
/** LGPT0 ADC trigger event */
#define EVTSVT_PUB_LGPT0_ADC		0x24U
/** LGPT1 compare/capture channel 0 event */
#define EVTSVT_PUB_LGPT1C0		0x25U
/** LGPT1 compare/capture channel 1 event */
#define EVTSVT_PUB_LGPT1C1		0x26U
/** LGPT1 compare/capture channel 2 event */
#define EVTSVT_PUB_LGPT1C2		0x27U
/** LGPT1 DMA request event */
#define EVTSVT_PUB_LGPT1_DMA		0x28U
/** LGPT1 ADC trigger event */
#define EVTSVT_PUB_LGPT1_ADC		0x29U
/** LRFD to SYSTIM event 0 */
#define EVTSVT_PUB_LRFD_EVT0		0x2AU
/** LRFD to SYSTIM event 1 */
#define EVTSVT_PUB_LRFD_EVT1		0x2BU
/** LRFD to SYSTIM event 2 */
#define EVTSVT_PUB_LRFD_EVT2		0x2CU
/** LGPT2 compare/capture channel 0 event */
#define EVTSVT_PUB_LGPT2C0		0x2EU
/** LGPT2 compare/capture channel 1 event */
#define EVTSVT_PUB_LGPT2C1		0x2FU
/** LGPT2 compare/capture channel 2 event */
#define EVTSVT_PUB_LGPT2C2		0x30U
/** LGPT2 combined interrupt */
#define EVTSVT_PUB_LGPT2_COMB		0x31U
/** LGPT2 DMA request event */
#define EVTSVT_PUB_LGPT2_DMA		0x32U
/** LGPT2 ADC trigger event */
#define EVTSVT_PUB_LGPT2_ADC		0x33U
/** LGPT3 compare/capture channel 0 event */
#define EVTSVT_PUB_LGPT3C0		0x34U
/** LGPT3 compare/capture channel 1 event */
#define EVTSVT_PUB_LGPT3C1		0x35U
/** LGPT3 compare/capture channel 2 event */
#define EVTSVT_PUB_LGPT3C2		0x36U
/** LGPT3 combined interrupt */
#define EVTSVT_PUB_LGPT3_COMB		0x37U
/** LGPT3 DMA request event */
#define EVTSVT_PUB_LGPT3_DMA		0x38U
/** LGPT3 ADC trigger event */
#define EVTSVT_PUB_LGPT3_ADC		0x39U
/**@}*/

/** Maximum valid event publisher ID */
#define EVTSVT_PUB_MAX			EVTSVT_PUB_LGPT3_ADC

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void evtsvt_configure_event(uint32_t subscriber, uint32_t pub_id);
uint32_t evtsvt_get_event(uint32_t subscriber);
void evtsvt_configure_dma(uint32_t channel, uint32_t trigger_id);
void evtsvt_configure_dma_event(uint32_t channel, uint32_t pub_id,
				bool edge_detect);
uint32_t evtsvt_get_dma(uint32_t channel);
void evtsvt_configure_nmi(uint32_t pub_id);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_EVTSVT_H */
