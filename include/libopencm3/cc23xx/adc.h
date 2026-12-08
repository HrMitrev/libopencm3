/** @defgroup adc_defines ADC Defines
 *
 * @brief <b>TI CC23xx 12-bit SAR ADC Registers and API</b>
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

#ifndef LIBOPENCM3_CC23XX_ADC_H
#define LIBOPENCM3_CC23XX_ADC_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- ADC registers ------------------------------------------------------- */

#define ADC_IMASK0			MMIO32(ADC_BASE + 0x028U)
#define ADC_RIS0			MMIO32(ADC_BASE + 0x030U)
#define ADC_MIS0			MMIO32(ADC_BASE + 0x038U)
#define ADC_ISET0			MMIO32(ADC_BASE + 0x040U)
#define ADC_ICLR0			MMIO32(ADC_BASE + 0x048U)
#define ADC_CTL0			MMIO32(ADC_BASE + 0x100U)
#define ADC_CTL1			MMIO32(ADC_BASE + 0x104U)
#define ADC_CTL2			MMIO32(ADC_BASE + 0x108U)
#define ADC_CTL3			MMIO32(ADC_BASE + 0x10CU)
#define ADC_SCOMP0			MMIO32(ADC_BASE + 0x114U)
#define ADC_SCOMP1			MMIO32(ADC_BASE + 0x118U)
#define ADC_REFCFG			MMIO32(ADC_BASE + 0x11CU)
#define ADC_WCLOW			MMIO32(ADC_BASE + 0x148U)
#define ADC_WCHIGH			MMIO32(ADC_BASE + 0x150U)
#define ADC_FIFODATA			MMIO32(ADC_BASE + 0x160U)
#define ADC_ASCRES			MMIO32(ADC_BASE + 0x170U)
#define ADC_MEMCTL(n)			MMIO32(ADC_BASE + 0x180U + ((n) * 4U))
#define ADC_MEMRES(n)			MMIO32(ADC_BASE + 0x280U + ((n) * 4U))
#define ADC_STA				MMIO32(ADC_BASE + 0x340U)
#define ADC_DEBUG1			MMIO32(ADC_BASE + 0xE20U)

/* --- ADC interrupt bits (IMASK0 / RIS0 / MIS0 / ISET0 / ICLR0) ----------- */

#define ADC_INT_OVIFG			BIT0
#define ADC_INT_TOVIFG			BIT1
#define ADC_INT_HIGHIFG			BIT2
#define ADC_INT_LOWIFG			BIT3
#define ADC_INT_INIFG			BIT4
#define ADC_INT_DMADONE			BIT5
#define ADC_INT_UVIFG			BIT6
#define ADC_INT_ASCDONE			BIT7
#define ADC_INT_MEMRES0			BIT8
#define ADC_INT_MEMRES1			BIT9
#define ADC_INT_MEMRES2			BIT10
#define ADC_INT_MEMRES3			BIT11

/* --- ADC_CTL0 fields ----------------------------------------------------- */

#define ADC_CTL0_SCLKDIV_SHIFT		24U
#define ADC_CTL0_SCLKDIV_MASK		0x07U
#define ADC_CTL0_PWRDN_MANUAL		BIT16
#define ADC_CTL0_ENC			BIT0

/* --- ADC_CTL1 fields ----------------------------------------------------- */

#define ADC_CTL1_SAMPMODE_MANUAL	BIT20
#define ADC_CTL1_CONSEQ_SHIFT		16U
#define ADC_CTL1_CONSEQ_MASK		0x03U
#define ADC_CTL1_SC			BIT8
#define ADC_CTL1_TRIGSRC_EVENT		BIT0

/* --- ADC_CTL2 fields ----------------------------------------------------- */

#define ADC_CTL2_ENDADD_SHIFT		24U
#define ADC_CTL2_ENDADD_MASK		0x1FU
#define ADC_CTL2_STARTADD_SHIFT		16U
#define ADC_CTL2_STARTADD_MASK		0x1FU
#define ADC_CTL2_FIFOEN			BIT10
#define ADC_CTL2_DMAEN			BIT8
#define ADC_CTL2_RES_SHIFT		1U
#define ADC_CTL2_RES_MASK		0x03U
#define ADC_CTL2_DF_SIGNED		BIT0

/* --- ADC_SCOMP0 / ADC_SCOMP1 fields -------------------------------------- */

#define ADC_SCOMP_VAL_MASK		0x03FFU

/* --- ADC_REFCFG fields --------------------------------------------------- */

#define ADC_REFCFG_IBPROG_SHIFT		3U
#define ADC_REFCFG_IBPROG_MASK		0x03U
#define ADC_REFCFG_REFVSEL_1V4		BIT1
#define ADC_REFCFG_REFVSEL_2V5		0U
#define ADC_REFCFG_REFEN		BIT0

/* --- ADC_MEMCTL(n) fields ------------------------------------------------ */

#define ADC_MEMCTL_WINCOMP		BIT28
#define ADC_MEMCTL_TRG_NEXT		BIT24
#define ADC_MEMCTL_STIME_SCOMP1		BIT12
#define ADC_MEMCTL_VRSEL_SHIFT		8U
#define ADC_MEMCTL_VRSEL_MASK		0x03U
#define ADC_MEMCTL_VRSEL_VDDS		(0U << ADC_MEMCTL_VRSEL_SHIFT)
#define ADC_MEMCTL_VRSEL_EXTREF		(1U << ADC_MEMCTL_VRSEL_SHIFT)
#define ADC_MEMCTL_VRSEL_INTREF		(2U << ADC_MEMCTL_VRSEL_SHIFT)
#define ADC_MEMCTL_CHANSEL_SHIFT	0U
#define ADC_MEMCTL_CHANSEL_MASK		0x1FU

/* --- ADC_STA fields ------------------------------------------------------ */

#define ADC_STA_ASCACT			BIT2
#define ADC_STA_BUSY			BIT0

/* --- ADC_DEBUG1 errata ADC_09 settling time ------------------------------ */

#define ADC_DEBUG1_MAX_COMP_SETTLE	(0x03U << 9U)

/* --- ADC configuration enumerations -------------------------------------- */

/** @defgroup adc_enums ADC Configuration Enumerations
 * @{*/
enum adc_clkdiv {
	ADC_CLKDIV_1	= 0U,
	ADC_CLKDIV_2	= 1U,
	ADC_CLKDIV_4	= 2U,
	ADC_CLKDIV_8	= 3U,
	ADC_CLKDIV_16	= 4U,
	ADC_CLKDIV_24	= 5U,
	ADC_CLKDIV_32	= 6U,
	ADC_CLKDIV_48	= 7U,
};

enum adc_resolution {
	ADC_RES_12BIT	= 0U,
	ADC_RES_10BIT	= 1U,
	ADC_RES_8BIT	= 2U,
};

enum adc_reference {
	ADC_REF_INT_1V4	= 0U,
	ADC_REF_INT_2V5	= 1U,
	ADC_REF_EXT	= 2U,
	ADC_REF_VDDS	= 3U,
};

enum adc_sample_mode {
	ADC_SAMPLE_MODE_AUTO	= 0U,
	ADC_SAMPLE_MODE_MANUAL	= 1U,
};

enum adc_sequence {
	ADC_SEQ_SINGLE		= 0U,
	ADC_SEQ_SEQUENCE	= 1U,
	ADC_SEQ_REPEAT_SINGLE	= 2U,
	ADC_SEQ_REPEAT_SEQUENCE	= 3U,
};

enum adc_trig_src {
	ADC_TRIG_SOFTWARE	= 0U,
	ADC_TRIG_EVENT		= 1U,
};
/**@}*/

BEGIN_DECLS

void adc_set_sample_duration(enum adc_clkdiv div, uint16_t cycles);
void adc_set_resolution(enum adc_resolution res);
void adc_set_input(enum adc_reference ref, uint8_t channel, uint32_t index);
void adc_set_memctl_range(uint32_t start, uint32_t stop);
void adc_set_sample_mode(enum adc_sample_mode mode);
void adc_set_sequence(enum adc_sequence seq);
void adc_set_trigger_source(enum adc_trig_src src);
void adc_set_power_down_manual(bool manual);
void adc_enable_conversion(void);
void adc_disable_conversion(void);
void adc_start_conversion(void);
void adc_stop_conversion(void);
bool adc_is_busy(void);
uint32_t adc_read_result(uint32_t index);
uint32_t adc_read_result_nonblocking(uint32_t index);
void adc_enable_interrupts(uint32_t mask);
void adc_disable_interrupts(uint32_t mask);
uint32_t adc_get_raw_interrupt_status(void);
uint32_t adc_get_masked_interrupt_status(void);
void adc_clear_interrupts(uint32_t mask);
void adc_increase_comparator_settling_time(void);
uint16_t adc_get_adjustment_gain(enum adc_reference ref);
void adc_set_adjustment_offset(enum adc_reference ref);
uint32_t adc_adjust_value_for_gain(uint32_t raw, enum adc_resolution res,
				   uint16_t gain);
uint32_t adc_value_to_microvolts(uint32_t code, enum adc_resolution res,
				 uint32_t ref_uv);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_ADC_H */
