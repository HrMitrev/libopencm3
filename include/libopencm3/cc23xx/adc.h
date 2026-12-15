/** @defgroup adc_defines ADC Defines
 *
 * @brief <b>TI CC23xx Analog-to-Digital Converter (ADC) Registers and API</b>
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

/* --- ADC constants ------------------------------------------------------- */

/** @defgroup adc_constants ADC geometry and calibration constants
 * @{*/
/** Number of conversion memory control and result registers (MEMCTL0..3) */
#define ADC_MEMCTL_COUNT		4U
/** Total number of ADC multiplexer input channels (0..15) */
#define ADC_CHAN_COUNT			16U
/** Number of external analog input channels (AIN0..AIN11) */
#define ADC_CHAN_EXT_COUNT		12U
/** Internal analog test bus 1 channel (VA_ATEST1, e.g. temperature diode) */
#define ADC_CHAN_ATEST1			14U
/** Internal battery monitor channel (VDDS / 3) */
#define ADC_CHAN_VDDS_DIV3		15U
/** Maximum sample timer compare value (10-bit SCOMP0 / SCOMP1) */
#define ADC_SCOMP_MAX			1023U
/** Unity Q15 gain adjustment factor (0x8000 = 1.0) */
#define ADC_GAIN_UNITY			0x8000U
/** Nominal internal 1.4 V reference voltage in microvolts */
#define ADC_REF_1V4_UV			1400000U
/** Nominal internal 2.5 V reference voltage in microvolts */
#define ADC_REF_2V5_UV			2500000U
/**@}*/

/* --- ADC registers ------------------------------------------------------- */

/* Event / interrupt channel 0 (CPU / NVIC combined interrupt) */
/** Interrupt Mask Register 0 */
#define ADC_IMASK0			MMIO32(ADC_BASE + 0x028U)
/** Raw Interrupt Status Register 0 */
#define ADC_RIS0			MMIO32(ADC_BASE + 0x030U)
/** Masked Interrupt Status Register 0 */
#define ADC_MIS0			MMIO32(ADC_BASE + 0x038U)
/** Interrupt Set Register 0 */
#define ADC_ISET0			MMIO32(ADC_BASE + 0x040U)
/** Interrupt Clear Register 0 */
#define ADC_ICLR0			MMIO32(ADC_BASE + 0x048U)

/* Event / interrupt channel 1 (event fabric publisher ADC_EVT) */
/** Event Mask Register 1 */
#define ADC_IMASK1			MMIO32(ADC_BASE + 0x058U)
/** Raw Event Status Register 1 */
#define ADC_RIS1			MMIO32(ADC_BASE + 0x060U)
/** Masked Event Status Register 1 */
#define ADC_MIS1			MMIO32(ADC_BASE + 0x068U)
/** Event Set Register 1 */
#define ADC_ISET1			MMIO32(ADC_BASE + 0x070U)
/** Event Clear Register 1 */
#define ADC_ICLR1			MMIO32(ADC_BASE + 0x078U)

/* Event / interrupt channel 2 (uDMA trigger publisher ADC0TRG) */
/** DMA Event Mask Register 2 */
#define ADC_IMASK2			MMIO32(ADC_BASE + 0x088U)
/** Raw DMA Event Status Register 2 */
#define ADC_RIS2			MMIO32(ADC_BASE + 0x090U)
/** Masked DMA Event Status Register 2 */
#define ADC_MIS2			MMIO32(ADC_BASE + 0x098U)
/** DMA Event Set Register 2 */
#define ADC_ISET2			MMIO32(ADC_BASE + 0x0A0U)
/** DMA Event Clear Register 2 */
#define ADC_ICLR2			MMIO32(ADC_BASE + 0x0A8U)

/** Control Register 0 (clock divider, power-down policy, ENC) */
#define ADC_CTL0			MMIO32(ADC_BASE + 0x100U)
/** Control Register 1 (sample mode, sequence, start, trigger source) */
#define ADC_CTL1			MMIO32(ADC_BASE + 0x104U)
/** Control Register 2 (sequence range, FIFO, DMA, resolution, data format) */
#define ADC_CTL2			MMIO32(ADC_BASE + 0x108U)
/** Control Register 3 (Ad-Hoc Single Conversion configuration) */
#define ADC_CTL3			MMIO32(ADC_BASE + 0x10CU)
/** Sample Time Compare 0 Register */
#define ADC_SCOMP0			MMIO32(ADC_BASE + 0x114U)
/** Sample Time Compare 1 Register */
#define ADC_SCOMP1			MMIO32(ADC_BASE + 0x118U)
/** Reference Buffer Configuration Register */
#define ADC_REFCFG			MMIO32(ADC_BASE + 0x11CU)
/** Window Comparator Low Threshold Register */
#define ADC_WCLOW			MMIO32(ADC_BASE + 0x148U)
/** Window Comparator High Threshold Register */
#define ADC_WCHIGH			MMIO32(ADC_BASE + 0x150U)
/** FIFO Data Register address (for uDMA transfers) */
#define ADC_FIFODATA_ADDR		(ADC_BASE + 0x160U)
/** FIFO Data Register */
#define ADC_FIFODATA			MMIO32(ADC_FIFODATA_ADDR)
/** Ad-Hoc Single Conversion Result Register */
#define ADC_ASCRES			MMIO32(ADC_BASE + 0x170U)

/** Conversion Memory Control Register block base address */
#define ADC_MEMCTL_BASE			(ADC_BASE + 0x180U)
/** Conversion Memory Control Register n (n = 0..3) */
#define ADC_MEMCTL(n)			MMIO32(ADC_MEMCTL_BASE + ((n) * 4U))
/** Conversion Memory Control Register 0 */
#define ADC_MEMCTL0			MMIO32(ADC_BASE + 0x180U)
/** Conversion Memory Control Register 1 */
#define ADC_MEMCTL1			MMIO32(ADC_BASE + 0x184U)
/** Conversion Memory Control Register 2 */
#define ADC_MEMCTL2			MMIO32(ADC_BASE + 0x188U)
/** Conversion Memory Control Register 3 */
#define ADC_MEMCTL3			MMIO32(ADC_BASE + 0x18CU)

/** Conversion Memory Result Register block base address */
#define ADC_MEMRES_BASE			(ADC_BASE + 0x280U)
/** Conversion Memory Result Register n address (for uDMA transfers) */
#define ADC_MEMRES_ADDR(n)		(ADC_MEMRES_BASE + ((n) * 4U))
/** Conversion Memory Result Register n (n = 0..3) */
#define ADC_MEMRES(n)			MMIO32(ADC_MEMRES_ADDR(n))
/** Conversion Memory Result Register 0 */
#define ADC_MEMRES0			MMIO32(ADC_BASE + 0x280U)
/** Conversion Memory Result Register 1 */
#define ADC_MEMRES1			MMIO32(ADC_BASE + 0x284U)
/** Conversion Memory Result Register 2 */
#define ADC_MEMRES2			MMIO32(ADC_BASE + 0x288U)
/** Conversion Memory Result Register 3 */
#define ADC_MEMRES3			MMIO32(ADC_BASE + 0x28CU)

/** Status Register */
#define ADC_STA				MMIO32(ADC_BASE + 0x340U)
/** Internal Debug Control Register 1 (used for errata ADC_09 workaround) */
#define ADC_DEBUG1			MMIO32(ADC_BASE + 0xE20U)

/* --- Interrupt and event flags (IMASKx / RISx / MISx / ISETx / ICLRx) ---- */

/** @defgroup adc_int ADC interrupt and event flags
 * @{*/
/** Result ready in MEMRES3 */
#define ADC_INT_MEMRES3			BIT11
/** Result ready in MEMRES2 */
#define ADC_INT_MEMRES2			BIT10
/** Result ready in MEMRES1 */
#define ADC_INT_MEMRES1			BIT9
/** Result ready in MEMRES0 */
#define ADC_INT_MEMRES0			BIT8
/** Result ready in MEMRESn (n = 0..3) */
#define ADC_INT_MEMRES(n)		(BIT8 << (n))
/** Ad-Hoc Single Conversion done */
#define ADC_INT_ASCDONE			BIT7
/** Conversion result underflow */
#define ADC_INT_UVIFG			BIT6
/** DMA transfer done */
#define ADC_INT_DMADONE			BIT5
/** Window comparator in-range result */
#define ADC_INT_INIFG			BIT4
/** Window comparator below WCLOW threshold */
#define ADC_INT_LOWIFG			BIT3
/** Window comparator above WCHIGH threshold */
#define ADC_INT_HIGHIFG			BIT2
/** Sequence conversion trigger overflow */
#define ADC_INT_TOVIFG			BIT1
/** Conversion result overflow */
#define ADC_INT_OVIFG			BIT0
/** All channel 0 (CPU/NVIC) interrupt flags */
#define ADC_INT_ALL			0x00000FFFU
/** All channel 1 (ADC_EVT event publisher) flags */
#define ADC_EVT_ALL			(ADC_INT_MEMRES0 | ADC_INT_INIFG | \
					 ADC_INT_LOWIFG | ADC_INT_HIGHIFG)
/** All channel 2 (ADC0TRG uDMA trigger) flags */
#define ADC_DMA_EVT_ALL			(ADC_INT_MEMRES0 | ADC_INT_MEMRES1 | \
					 ADC_INT_MEMRES2 | ADC_INT_MEMRES3)
/**@}*/

/* --- ADC_CTL0 fields ----------------------------------------------------- */

/** Sample clock divider field */
#define ADC_CTL0_SCLKDIV_SHIFT		24U
#define ADC_CTL0_SCLKDIV_MASK		0x07000000U
#define ADC_CTL0_SCLKDIV_DIV_BY_1	(0U << ADC_CTL0_SCLKDIV_SHIFT)
#define ADC_CTL0_SCLKDIV_DIV_BY_2	(1U << ADC_CTL0_SCLKDIV_SHIFT)
#define ADC_CTL0_SCLKDIV_DIV_BY_4	(2U << ADC_CTL0_SCLKDIV_SHIFT)
#define ADC_CTL0_SCLKDIV_DIV_BY_8	(3U << ADC_CTL0_SCLKDIV_SHIFT)
#define ADC_CTL0_SCLKDIV_DIV_BY_16	(4U << ADC_CTL0_SCLKDIV_SHIFT)
#define ADC_CTL0_SCLKDIV_DIV_BY_24	(5U << ADC_CTL0_SCLKDIV_SHIFT)
#define ADC_CTL0_SCLKDIV_DIV_BY_32	(6U << ADC_CTL0_SCLKDIV_SHIFT)
#define ADC_CTL0_SCLKDIV_DIV_BY_48	(7U << ADC_CTL0_SCLKDIV_SHIFT)

/** Power-down policy (0 = automatic, 1 = manual) */
#define ADC_CTL0_PWRDN			BIT16
#define ADC_CTL0_PWRDN_AUTO		0x00000000U
#define ADC_CTL0_PWRDN_MANUAL		BIT16

/** Enable conversion */
#define ADC_CTL0_ENC			BIT0

/* --- ADC_CTL1 fields ----------------------------------------------------- */

/** Sampling mode (0 = auto timer, 1 = manual SC control) */
#define ADC_CTL1_SAMPMODE		BIT20
#define ADC_CTL1_SAMPMODE_AUTO		0x00000000U
#define ADC_CTL1_SAMPMODE_MANUAL	BIT20

/** Conversion sequence mode field */
#define ADC_CTL1_CONSEQ_SHIFT		16U
#define ADC_CTL1_CONSEQ_MASK		0x00030000U
#define ADC_CTL1_CONSEQ_SINGLE		(0U << ADC_CTL1_CONSEQ_SHIFT)
#define ADC_CTL1_CONSEQ_SEQUENCE	(1U << ADC_CTL1_CONSEQ_SHIFT)
#define ADC_CTL1_CONSEQ_REPEATSINGLE	(2U << ADC_CTL1_CONSEQ_SHIFT)
#define ADC_CTL1_CONSEQ_REPEATSEQUENCE	(3U << ADC_CTL1_CONSEQ_SHIFT)

/** Software start of conversion */
#define ADC_CTL1_SC			BIT8

/** Sample trigger source (0 = software, 1 = hardware event) */
#define ADC_CTL1_TRIGSRC		BIT0
#define ADC_CTL1_TRIGSRC_SOFTWARE	0x00000000U
#define ADC_CTL1_TRIGSRC_EVENT		BIT0

/* --- ADC_CTL2 fields ----------------------------------------------------- */

/** Sequence end MEMCTL index (0..3) */
#define ADC_CTL2_ENDADD_SHIFT		24U
#define ADC_CTL2_ENDADD_MASK		0x1F000000U

/** Sequence start MEMCTL index (0..3) */
#define ADC_CTL2_STARTADD_SHIFT		16U
#define ADC_CTL2_STARTADD_MASK		0x001F0000U

/** Enable FIFO-based operation */
#define ADC_CTL2_FIFOEN			BIT10

/** Enable DMA trigger generation (auto-cleared on DMADONE) */
#define ADC_CTL2_DMAEN			BIT8

/** Conversion resolution field */
#define ADC_CTL2_RES_SHIFT		1U
#define ADC_CTL2_RES_MASK		0x00000006U
#define ADC_CTL2_RES_12BIT		(0U << ADC_CTL2_RES_SHIFT)
#define ADC_CTL2_RES_10BIT		(1U << ADC_CTL2_RES_SHIFT)
#define ADC_CTL2_RES_8BIT		(2U << ADC_CTL2_RES_SHIFT)

/** Data read-back format (0 = unsigned right-aligned, 1 = signed left-aligned) */
#define ADC_CTL2_DF			BIT0
#define ADC_CTL2_DF_UNSIGNED		0x00000000U
#define ADC_CTL2_DF_SIGNED		BIT0

/* --- ADC_CTL3 fields (Ad-Hoc Single Conversion) -------------------------- */

/** ASC voltage reference selection */
#define ADC_CTL3_ASCVRSEL_SHIFT		12U
#define ADC_CTL3_ASCVRSEL_MASK		0x00003000U
#define ADC_CTL3_ASCVRSEL_VDDS		(0U << ADC_CTL3_ASCVRSEL_SHIFT)
#define ADC_CTL3_ASCVRSEL_EXTREF	(1U << ADC_CTL3_ASCVRSEL_SHIFT)
#define ADC_CTL3_ASCVRSEL_INTREF	(2U << ADC_CTL3_ASCVRSEL_SHIFT)

/** ASC sample timer selection (0 = SCOMP0, 1 = SCOMP1) */
#define ADC_CTL3_ASCSTIME		BIT8
#define ADC_CTL3_ASCSTIME_SCOMP0	0x00000000U
#define ADC_CTL3_ASCSTIME_SCOMP1	BIT8

/** ASC input channel selection (0..15) */
#define ADC_CTL3_ASCCHSEL_SHIFT		0U
#define ADC_CTL3_ASCCHSEL_MASK		0x0000001FU

/* --- ADC_SCOMP0 / ADC_SCOMP1 fields -------------------------------------- */

/** Sample clock count field (10-bit, 0..1023) */
#define ADC_SCOMP_VAL_MASK		0x000003FFU

/* --- ADC_REFCFG fields --------------------------------------------------- */

/** Reference buffer bias current programming */
#define ADC_REFCFG_IBPROG_SHIFT		3U
#define ADC_REFCFG_IBPROG_MASK		0x00000018U
#define ADC_REFCFG_IBPROG_VAL0		(0U << ADC_REFCFG_IBPROG_SHIFT)
#define ADC_REFCFG_IBPROG_VAL1		(1U << ADC_REFCFG_IBPROG_SHIFT)
#define ADC_REFCFG_IBPROG_VAL2		(2U << ADC_REFCFG_IBPROG_SHIFT)
#define ADC_REFCFG_IBPROG_VAL3		(3U << ADC_REFCFG_IBPROG_SHIFT)

/** Internal reference output voltage selection (0 = 2.5 V, 1 = 1.4 V) */
#define ADC_REFCFG_REFVSEL		BIT1
#define ADC_REFCFG_REFVSEL_V2P5		0x00000000U
#define ADC_REFCFG_REFVSEL_V1P4		BIT1

/** Internal reference buffer enable */
#define ADC_REFCFG_REFEN		BIT0

/* --- ADC_WCLOW / ADC_WCHIGH fields --------------------------------------- */

/** Window comparator threshold value mask */
#define ADC_WC_DATA_MASK		0x0000FFFFU

/* --- ADC_MEMCTLx fields -------------------------------------------------- */

/** Enable window comparator for this MEMCTL slot */
#define ADC_MEMCTL_WINCOMP		BIT28

/** Trigger policy (0 = automatic next, 1 = trigger required for next) */
#define ADC_MEMCTL_TRG			BIT24
#define ADC_MEMCTL_TRG_AUTO_NEXT	0x00000000U
#define ADC_MEMCTL_TRG_TRIGGER_NEXT	BIT24

/** Sample timer selection (0 = SCOMP0, 1 = SCOMP1) */
#define ADC_MEMCTL_STIME		BIT12
#define ADC_MEMCTL_STIME_SCOMP0		0x00000000U
#define ADC_MEMCTL_STIME_SCOMP1		BIT12

/** Voltage reference selection */
#define ADC_MEMCTL_VRSEL_SHIFT		8U
#define ADC_MEMCTL_VRSEL_MASK		0x00000300U
#define ADC_MEMCTL_VRSEL_VDDS		(0U << ADC_MEMCTL_VRSEL_SHIFT)
#define ADC_MEMCTL_VRSEL_EXTREF		(1U << ADC_MEMCTL_VRSEL_SHIFT)
#define ADC_MEMCTL_VRSEL_INTREF		(2U << ADC_MEMCTL_VRSEL_SHIFT)

/** Input channel selection (0..15) */
#define ADC_MEMCTL_CHANSEL_SHIFT	0U
#define ADC_MEMCTL_CHANSEL_MASK		0x0000001FU

/* --- ADC_MEMRESx / ADC_ASCRES fields ------------------------------------- */

/** Conversion result data mask */
#define ADC_MEMRES_DATA_MASK		0x0000FFFFU
/** Ad-Hoc Single Conversion result data mask */
#define ADC_ASCRES_DATA_MASK		0x0000FFFFU

/* --- ADC_STA fields ------------------------------------------------------ */

/** Ad-Hoc Single Conversion active */
#define ADC_STA_ASCACT			BIT2
/** Sampling or conversion in progress */
#define ADC_STA_BUSY			BIT0

/* --- ADC_DEBUG1 fields (errata ADC_09) ----------------------------------- */

/** Comparator output settling time control bits [10:9] */
#define ADC_DEBUG1_COMP_SETTLE_SHIFT	9U
#define ADC_DEBUG1_COMP_SETTLE_MASK	(0x3U << ADC_DEBUG1_COMP_SETTLE_SHIFT)
/** Maximum comparator output settling time (errata ADC_09 workaround) */
#define ADC_DEBUG1_COMP_SETTLE_MAX	(0x3U << ADC_DEBUG1_COMP_SETTLE_SHIFT)

/* --- Configuration enums ------------------------------------------------- */

/** ADC sample clock divider (from SYSCLK) */
enum adc_clk_div {
	ADC_CLK_DIV_1  = ADC_CTL0_SCLKDIV_DIV_BY_1,
	ADC_CLK_DIV_2  = ADC_CTL0_SCLKDIV_DIV_BY_2,
	ADC_CLK_DIV_4  = ADC_CTL0_SCLKDIV_DIV_BY_4,
	ADC_CLK_DIV_8  = ADC_CTL0_SCLKDIV_DIV_BY_8,
	ADC_CLK_DIV_16 = ADC_CTL0_SCLKDIV_DIV_BY_16,
	ADC_CLK_DIV_24 = ADC_CTL0_SCLKDIV_DIV_BY_24,
	ADC_CLK_DIV_32 = ADC_CTL0_SCLKDIV_DIV_BY_32,
	ADC_CLK_DIV_48 = ADC_CTL0_SCLKDIV_DIV_BY_48,
};

/** ADC conversion resolution */
enum adc_resolution {
	ADC_RES_12BIT = ADC_CTL2_RES_12BIT,
	ADC_RES_10BIT = ADC_CTL2_RES_10BIT,
	ADC_RES_8BIT  = ADC_CTL2_RES_8BIT,
};

/** ADC result read-back format */
enum adc_data_format {
	ADC_FORMAT_UNSIGNED = ADC_CTL2_DF_UNSIGNED,
	ADC_FORMAT_SIGNED   = ADC_CTL2_DF_SIGNED,
};

/** ADC voltage reference source */
enum adc_ref {
	/** Internal fixed 1.4 V reference */
	ADC_REF_1V4 = 0,
	/** Internal fixed 2.5 V reference */
	ADC_REF_2V5 = 1,
	/** External reference on AREF+/AREF- pins */
	ADC_REF_EXT = 2,
	/** Supply voltage VDDS reference */
	ADC_REF_VDDS = 3,
};

/** ADC power-down policy */
enum adc_power_policy {
	ADC_PWRDN_AUTO   = ADC_CTL0_PWRDN_AUTO,
	ADC_PWRDN_MANUAL = ADC_CTL0_PWRDN_MANUAL,
};

/** ADC conversion sequence mode */
enum adc_sequence {
	ADC_SEQ_SINGLE          = ADC_CTL1_CONSEQ_SINGLE,
	ADC_SEQ_SEQUENCE        = ADC_CTL1_CONSEQ_SEQUENCE,
	ADC_SEQ_REPEAT_SINGLE   = ADC_CTL1_CONSEQ_REPEATSINGLE,
	ADC_SEQ_REPEAT_SEQUENCE = ADC_CTL1_CONSEQ_REPEATSEQUENCE,
};

/** ADC sampling phase control mode */
enum adc_sample_mode {
	ADC_SAMPLE_AUTO   = ADC_CTL1_SAMPMODE_AUTO,
	ADC_SAMPLE_MANUAL = ADC_CTL1_SAMPMODE_MANUAL,
};

/** ADC conversion trigger source */
enum adc_trigger_source {
	ADC_TRIG_SOFTWARE = ADC_CTL1_TRIGSRC_SOFTWARE,
	ADC_TRIG_EVENT    = ADC_CTL1_TRIGSRC_EVENT,
};

/** ADC per-slot trigger policy for multi-step or repeat conversions */
enum adc_trigger_policy {
	ADC_TRIG_AUTO_NEXT    = ADC_MEMCTL_TRG_AUTO_NEXT,
	ADC_TRIG_TRIGGER_NEXT = ADC_MEMCTL_TRG_TRIGGER_NEXT,
};

/** ADC sample timer compare register selection */
enum adc_sample_timer {
	ADC_STIME_SCOMP0 = ADC_MEMCTL_STIME_SCOMP0,
	ADC_STIME_SCOMP1 = ADC_MEMCTL_STIME_SCOMP1,
};

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void adc_set_clock_divider(enum adc_clk_div div);
void adc_set_sample_compare(enum adc_sample_timer timer, uint16_t clk_cycles);
void adc_set_sample_duration(enum adc_clk_div div, uint16_t clk_cycles);
void adc_set_resolution(enum adc_resolution res);
void adc_set_data_format(enum adc_data_format fmt);
void adc_set_input(enum adc_ref ref, uint8_t channel, uint8_t index);
void adc_set_sample_timer(uint8_t index, enum adc_sample_timer timer);
void adc_set_sampling_mode(enum adc_sample_mode mode);
void adc_set_trigger_source(enum adc_trigger_source src);
void adc_set_trigger_policy(enum adc_trigger_policy policy, uint8_t index);
void adc_set_memctl_range(uint8_t start, uint8_t stop);
void adc_set_power_down_policy(enum adc_power_policy policy);
void adc_set_sequence(enum adc_sequence seq);
void adc_set_window_comparator(uint16_t low, uint16_t high);
void adc_enable_window_comparator(uint8_t index, bool enable);
void adc_enable_fifo(void);
void adc_disable_fifo(void);
void adc_enable_dma_trigger(void);
void adc_disable_dma_trigger(void);
void adc_increase_comparator_settling_time(void);

void adc_enable_conversion(void);
void adc_disable_conversion(void);
void adc_start_conversion(void);
void adc_stop_conversion(void);
bool adc_is_busy(void);
uint16_t adc_read_result(uint8_t index);
uint16_t adc_read_result_nonblocking(uint8_t index);
uint32_t adc_read_fifo(void);
uint16_t adc_convert_single(uint8_t channel, enum adc_ref ref,
			    enum adc_resolution res, enum adc_clk_div div,
			    uint16_t sample_cycles, bool adjust_gain);

void adc_enable_interrupts(uint32_t mask);
void adc_disable_interrupts(uint32_t mask);
uint32_t adc_get_interrupt_status(bool masked);
void adc_set_interrupts(uint32_t mask);
void adc_clear_interrupts(uint32_t mask);
void adc_enable_event_triggers(uint32_t mask);
void adc_disable_event_triggers(uint32_t mask);
void adc_enable_dma_events(uint32_t mask);
void adc_disable_dma_events(uint32_t mask);

uint16_t adc_get_adjustment_gain(enum adc_ref ref);
void adc_set_adjustment_offset(enum adc_ref ref);
uint32_t adc_adjust_value_for_gain(uint32_t adc_value, enum adc_resolution res,
				   uint16_t gain);
uint32_t adc_value_to_microvolts(uint32_t adc_code, enum adc_resolution res,
				 uint32_t ref_uv);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_ADC_H */
