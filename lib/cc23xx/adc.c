/** @defgroup adc_file ADC peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Analog-to-Digital Converter (ADC)</b>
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

#include <libopencm3/cm3/cortex.h>
#include <libopencm3/cc23xx/adc.h>
#include <libopencm3/cc23xx/fcfg.h>
#include <libopencm3/cc23xx/sys0.h>

/** @brief Set the ADC sample clock divider (CTL0.SCLKDIV).
 *
 * Must be called while conversion is disabled (@ref adc_disable_conversion).
 *
 * @param[in] div Sample clock divider relative to SYSCLK.
 */
void adc_set_clock_divider(enum adc_clk_div div)
{
	uint32_t ctl0 = ADC_CTL0 & ~ADC_CTL0_SCLKDIV_MASK;

	ADC_CTL0 = ctl0 | ((uint32_t)div & ADC_CTL0_SCLKDIV_MASK);
}

/** @brief Set a sample timer compare register (SCOMP0 or SCOMP1).
 *
 * Values of 0 and 1 both yield 1 divided sample clock cycle; values > 1 yield
 * @p clk_cycles divided sample clock cycles (clamped to @ref ADC_SCOMP_MAX).
 *
 * @param[in] timer Sample timer register to configure.
 * @param[in] clk_cycles Sample duration in divided ADC clock cycles (0..1023).
 */
void adc_set_sample_compare(enum adc_sample_timer timer, uint16_t clk_cycles)
{
	uint32_t val = (clk_cycles > ADC_SCOMP_MAX) ?
		       ADC_SCOMP_MAX : (uint32_t)clk_cycles;

	if (timer == ADC_STIME_SCOMP1) {
		ADC_SCOMP1 = val & ADC_SCOMP_VAL_MASK;
	} else {
		ADC_SCOMP0 = val & ADC_SCOMP_VAL_MASK;
	}
}

/** @brief Set the ADC clock divider and primary sample duration (SCOMP0).
 *
 * Convenience helper configuring CTL0.SCLKDIV and SCOMP0 together.
 *
 * @param[in] div Sample clock divider relative to SYSCLK.
 * @param[in] clk_cycles Sample duration in divided ADC clock cycles (0..1023).
 */
void adc_set_sample_duration(enum adc_clk_div div, uint16_t clk_cycles)
{
	adc_set_clock_divider(div);
	adc_set_sample_compare(ADC_STIME_SCOMP0, clk_cycles);
}

/** @brief Set the ADC conversion resolution (CTL2.RES).
 *
 * @param[in] res Bit resolution (8, 10, or 12 bits).
 */
void adc_set_resolution(enum adc_resolution res)
{
	uint32_t ctl2 = ADC_CTL2 & ~ADC_CTL2_RES_MASK;

	ADC_CTL2 = ctl2 | ((uint32_t)res & ADC_CTL2_RES_MASK);
}

/** @brief Set the ADC result read-back data format (CTL2.DF).
 *
 * @param[in] fmt Unsigned right-aligned or signed left-aligned 2's complement.
 */
void adc_set_data_format(enum adc_data_format fmt)
{
	uint32_t ctl2 = ADC_CTL2 & ~ADC_CTL2_DF;

	ADC_CTL2 = ctl2 | ((uint32_t)fmt & ADC_CTL2_DF);
}

/** @brief Configure voltage reference and input channel for a MEMCTL slot.
 *
 * Programs MEMCTL(index).VRSEL, MEMCTL(index).CHANSEL, and REFCFG. Selecting
 * an internal reference enables the internal reference buffer at 1.4 V or
 * 2.5 V; selecting VDDS or an external reference disables the internal
 * reference buffer.
 *
 * @param[in] ref Voltage reference source.
 * @param[in] channel ADC multiplexer channel (0..15).
 * @param[in] index MEMCTL slot index (0..3).
 */
void adc_set_input(enum adc_ref ref, uint8_t channel, uint8_t index)
{
	uint32_t memctl;
	uint32_t refcfg = 0U;

	if (index >= ADC_MEMCTL_COUNT) {
		return;
	}

	memctl = ADC_MEMCTL(index);
	memctl &= ~(ADC_MEMCTL_VRSEL_MASK | ADC_MEMCTL_CHANSEL_MASK);
	memctl |= ((uint32_t)channel << ADC_MEMCTL_CHANSEL_SHIFT) &
		  ADC_MEMCTL_CHANSEL_MASK;

	if ((ref == ADC_REF_1V4) || (ref == ADC_REF_2V5)) {
		refcfg = ADC_REFCFG_IBPROG_VAL0 | ADC_REFCFG_REFEN;
		if (ref == ADC_REF_1V4) {
			refcfg |= ADC_REFCFG_REFVSEL_V1P4;
		} else {
			refcfg |= ADC_REFCFG_REFVSEL_V2P5;
		}
		memctl |= ADC_MEMCTL_VRSEL_INTREF;
	} else if (ref == ADC_REF_EXT) {
		memctl |= ADC_MEMCTL_VRSEL_EXTREF;
	} else {
		memctl |= ADC_MEMCTL_VRSEL_VDDS;
	}

	ADC_MEMCTL(index) = memctl;
	ADC_REFCFG = refcfg;
}

/** @brief Select sample timer (SCOMP0 or SCOMP1) for a MEMCTL slot.
 *
 * @param[in] index MEMCTL slot index (0..3).
 * @param[in] timer Sample timer compare register to use.
 */
void adc_set_sample_timer(uint8_t index, enum adc_sample_timer timer)
{
	uint32_t memctl;

	if (index >= ADC_MEMCTL_COUNT) {
		return;
	}

	memctl = ADC_MEMCTL(index) & ~ADC_MEMCTL_STIME;
	ADC_MEMCTL(index) = memctl | ((uint32_t)timer & ADC_MEMCTL_STIME);
}

/** @brief Set the ADC sampling mode (CTL1.SAMPMODE).
 *
 * Manual sampling mode is only valid with software triggering.
 *
 * @param[in] mode Automatic timer-based or manual software-controlled sampling.
 */
void adc_set_sampling_mode(enum adc_sample_mode mode)
{
	uint32_t ctl1 = ADC_CTL1 & ~ADC_CTL1_SAMPMODE;

	ADC_CTL1 = ctl1 | ((uint32_t)mode & ADC_CTL1_SAMPMODE);
}

/** @brief Set the ADC conversion trigger source (CTL1.TRIGSRC).
 *
 * Clears CTL1.SC alongside updating CTL1.TRIGSRC.
 *
 * @param[in] src Software trigger or hardware event trigger.
 */
void adc_set_trigger_source(enum adc_trigger_source src)
{
	uint32_t ctl1 = ADC_CTL1 & ~(ADC_CTL1_SC | ADC_CTL1_TRIGSRC);

	ADC_CTL1 = ctl1 | ((uint32_t)src & ADC_CTL1_TRIGSRC);
}

/** @brief Set the per-slot trigger policy (MEMCTLx.TRG).
 *
 * Determines whether the next conversion in a sequence or repeat mode starts
 * automatically or waits for another trigger.
 *
 * @param[in] policy Trigger policy for the slot.
 * @param[in] index MEMCTL slot index (0..3).
 */
void adc_set_trigger_policy(enum adc_trigger_policy policy, uint8_t index)
{
	uint32_t memctl;

	if (index >= ADC_MEMCTL_COUNT) {
		return;
	}

	memctl = ADC_MEMCTL(index) & ~ADC_MEMCTL_TRG;
	ADC_MEMCTL(index) = memctl | ((uint32_t)policy & ADC_MEMCTL_TRG);
}

/** @brief Set the start and end MEMCTL indices for conversions (CTL2).
 *
 * @param[in] start First MEMCTL slot index (0..3).
 * @param[in] stop Last MEMCTL slot index (0..3).
 */
void adc_set_memctl_range(uint8_t start, uint8_t stop)
{
	uint32_t ctl2;

	if (start >= ADC_MEMCTL_COUNT) {
		start = ADC_MEMCTL_COUNT - 1U;
	}
	if (stop >= ADC_MEMCTL_COUNT) {
		stop = ADC_MEMCTL_COUNT - 1U;
	}

	ctl2 = ADC_CTL2 & ~(ADC_CTL2_STARTADD_MASK | ADC_CTL2_ENDADD_MASK);
	ctl2 |= ((uint32_t)start << ADC_CTL2_STARTADD_SHIFT) &
		ADC_CTL2_STARTADD_MASK;
	ctl2 |= ((uint32_t)stop << ADC_CTL2_ENDADD_SHIFT) &
		ADC_CTL2_ENDADD_MASK;
	ADC_CTL2 = ctl2;
}

/** @brief Set the ADC power-down policy (CTL0.PWRDN).
 *
 * @param[in] policy Automatic power-down when idle, or stay powered manually.
 */
void adc_set_power_down_policy(enum adc_power_policy policy)
{
	uint32_t ctl0 = ADC_CTL0 & ~ADC_CTL0_PWRDN;

	ADC_CTL0 = ctl0 | ((uint32_t)policy & ADC_CTL0_PWRDN);
}

/** @brief Set the ADC conversion sequence mode (CTL1.CONSEQ).
 *
 * @param[in] seq Single, sequence, repeat-single, or repeat-sequence mode.
 */
void adc_set_sequence(enum adc_sequence seq)
{
	uint32_t ctl1 = ADC_CTL1 & ~ADC_CTL1_CONSEQ_MASK;

	ADC_CTL1 = ctl1 | ((uint32_t)seq & ADC_CTL1_CONSEQ_MASK);
}

/** @brief Configure window comparator low and high thresholds.
 *
 * Threshold format must match the configured CTL2.DF and CTL2.RES settings.
 *
 * @param[in] low Lower threshold written to ADC_WCLOW.
 * @param[in] high Upper threshold written to ADC_WCHIGH.
 */
void adc_set_window_comparator(uint16_t low, uint16_t high)
{
	ADC_WCLOW = (uint32_t)low & ADC_WC_DATA_MASK;
	ADC_WCHIGH = (uint32_t)high & ADC_WC_DATA_MASK;
}

/** @brief Enable or disable the window comparator for a MEMCTL slot.
 *
 * @param[in] index MEMCTL slot index (0..3).
 * @param[in] enable True to enable window comparison for the slot.
 */
void adc_enable_window_comparator(uint8_t index, bool enable)
{
	if (index >= ADC_MEMCTL_COUNT) {
		return;
	}

	if (enable) {
		ADC_MEMCTL(index) |= ADC_MEMCTL_WINCOMP;
	} else {
		ADC_MEMCTL(index) &= ~ADC_MEMCTL_WINCOMP;
	}
}

/** @brief Enable FIFO-based sample readout (CTL2.FIFOEN). */
void adc_enable_fifo(void)
{
	ADC_CTL2 |= ADC_CTL2_FIFOEN;
}

/** @brief Disable FIFO-based sample readout (CTL2.FIFOEN). */
void adc_disable_fifo(void)
{
	ADC_CTL2 &= ~ADC_CTL2_FIFOEN;
}

/** @brief Enable ADC uDMA trigger generation (CTL2.DMAEN).
 *
 * Hardware automatically clears CTL2.DMAEN on DMADONE; software must
 * re-enable it for subsequent DMA transfers.
 */
void adc_enable_dma_trigger(void)
{
	ADC_CTL2 |= ADC_CTL2_DMAEN;
}

/** @brief Disable ADC uDMA trigger generation (CTL2.DMAEN). */
void adc_disable_dma_trigger(void)
{
	ADC_CTL2 &= ~ADC_CTL2_DMAEN;
}

/** @brief Increase comparator output settling time (errata ADC_09 workaround).
 *
 * Sets ADC_DEBUG1 bits [10:9] to the maximum comparator settling time to
 * reduce conversion error rate as recommended by TI CC23xx errata ADC_09.
 */
void adc_increase_comparator_settling_time(void)
{
	ADC_DEBUG1 |= ADC_DEBUG1_COMP_SETTLE_MAX;
}

/** @brief Enable ADC conversions (CTL0.ENC = 1).
 *
 * All configuration registers must be written before calling this function.
 */
void adc_enable_conversion(void)
{
	ADC_CTL0 |= ADC_CTL0_ENC;
}

/** @brief Disable ADC conversions (CTL0.ENC = 0).
 *
 * Any conversion already in progress finishes and writes its result to
 * MEMRESx; subsequent conversions in a sequence are aborted.
 */
void adc_disable_conversion(void)
{
	ADC_CTL0 &= ~ADC_CTL0_ENC;
}

/** @brief Trigger a software-started ADC conversion (CTL1.SC = 1).
 *
 * Note: Hardware requires at least 9 system clock cycles after setting
 * CTL1.SC before STA.BUSY asserts. When polling for completion without an
 * intermediate delay, check @ref ADC_INT_MEMRES0 in @ref ADC_RIS0 (cleared
 * prior to starting) or wait >= 9 system clock cycles before calling
 * @ref adc_is_busy or @ref adc_read_result.
 */
void adc_start_conversion(void)
{
	ADC_CTL1 |= ADC_CTL1_SC;
}

/** @brief End the manual sampling phase (CTL1.SC = 0).
 *
 * Only applicable in manual sampling mode (@ref ADC_SAMPLE_MANUAL) with
 * software triggering (@ref ADC_TRIG_SOFTWARE).
 */
void adc_stop_conversion(void)
{
	ADC_CTL1 &= ~ADC_CTL1_SC;
}

/** @brief Check whether an ADC sampling or conversion operation is active.
 *
 * @returns True if STA.BUSY is set, false otherwise.
 */
bool adc_is_busy(void)
{
	return (ADC_STA & ADC_STA_BUSY) != 0U;
}

/** @brief Wait until the ADC is idle and read a MEMRES result register.
 *
 * @param[in] index MEMRES slot index (0..3).
 * @returns Raw 16-bit conversion result (0 if @p index is out of range).
 */
uint16_t adc_read_result(uint8_t index)
{
	if (index >= ADC_MEMCTL_COUNT) {
		return 0U;
	}

	while ((ADC_STA & ADC_STA_BUSY) != 0U) {
		continue;
	}

	return (uint16_t)(ADC_MEMRES(index) & ADC_MEMRES_DATA_MASK);
}

/** @brief Read a MEMRES result register without waiting for STA.BUSY.
 *
 * @param[in] index MEMRES slot index (0..3).
 * @returns Raw 16-bit conversion result (0 if @p index is out of range).
 */
uint16_t adc_read_result_nonblocking(uint8_t index)
{
	if (index >= ADC_MEMCTL_COUNT) {
		return 0U;
	}

	return (uint16_t)(ADC_MEMRES(index) & ADC_MEMRES_DATA_MASK);
}

/** @brief Read one 32-bit entry from the ADC FIFO data register.
 *
 * @returns 32-bit word popped from ADC_FIFODATA.
 */
uint32_t adc_read_fifo(void)
{
	return ADC_FIFODATA;
}

/** @brief Perform a complete blocking single-shot ADC conversion on slot 0.
 *
 * Configures MEMCTL0 for a software-triggered automatic-sampling single
 * conversion, applies the FCFG offset trim for @p ref and the errata ADC_09
 * comparator settling time workaround, runs the conversion, and optionally
 * applies FCFG gain adjustment.
 *
 * Caller must ensure the ADC0 peripheral clock is enabled in CLKCTL and any
 * external analog input/reference pins are configured in IOC.
 *
 * @param[in] channel ADC multiplexer channel (0..15).
 * @param[in] ref Voltage reference source.
 * @param[in] res Conversion bit resolution.
 * @param[in] div Sample clock divider relative to SYSCLK.
 * @param[in] sample_cycles Sample duration in divided ADC clock cycles.
 * @param[in] adjust_gain True to apply FCFG gain calibration to the result.
 * @returns Raw or gain-adjusted unsigned conversion code.
 */
uint16_t adc_convert_single(uint8_t channel, enum adc_ref ref,
			    enum adc_resolution res, enum adc_clk_div div,
			    uint16_t sample_cycles, bool adjust_gain)
{
	uint32_t value;

	adc_disable_conversion();
	adc_set_memctl_range(0U, 0U);
	adc_set_sample_duration(div, sample_cycles);
	adc_set_sampling_mode(ADC_SAMPLE_AUTO);
	adc_set_resolution(res);
	adc_set_data_format(ADC_FORMAT_UNSIGNED);
	adc_set_input(ref, channel, 0U);
	adc_set_adjustment_offset(ref);
	adc_set_sequence(ADC_SEQ_SINGLE);
	adc_set_trigger_source(ADC_TRIG_SOFTWARE);
	adc_increase_comparator_settling_time();

	adc_clear_interrupts(ADC_INT_ALL);
	(void)ADC_RIS0;

	adc_enable_conversion();
	adc_start_conversion();

	while ((ADC_RIS0 & ADC_INT_MEMRES0) == 0U) {
		continue;
	}

	value = adc_read_result(0U);
	adc_disable_conversion();
	adc_clear_interrupts(ADC_INT_ALL);

	if (adjust_gain) {
		uint16_t gain = adc_get_adjustment_gain(ref);

		value = adc_adjust_value_for_gain(value, res, gain);
	}

	return (uint16_t)value;
}

/** @brief Enable CPU/NVIC interrupt sources (IMASK0).
 *
 * @param[in] mask Bitmask of @ref adc_int flags to enable.
 */
void adc_enable_interrupts(uint32_t mask)
{
	ADC_IMASK0 |= mask & ADC_INT_ALL;
}

/** @brief Disable CPU/NVIC interrupt sources (IMASK0).
 *
 * @param[in] mask Bitmask of @ref adc_int flags to disable.
 */
void adc_disable_interrupts(uint32_t mask)
{
	ADC_IMASK0 &= ~mask;
}

/** @brief Read ADC interrupt status (RIS0 or MIS0).
 *
 * @param[in] masked True for masked status (MIS0), false for raw status (RIS0).
 * @returns Bitmask of pending @ref adc_int flags.
 */
uint32_t adc_get_interrupt_status(bool masked)
{
	return masked ? ADC_MIS0 : ADC_RIS0;
}

/** @brief Software-trigger ADC interrupt flags (ISET0).
 *
 * @param[in] mask Bitmask of @ref adc_int flags to assert.
 */
void adc_set_interrupts(uint32_t mask)
{
	ADC_ISET0 = mask & ADC_INT_ALL;
}

/** @brief Clear pending ADC interrupt flags (ICLR0).
 *
 * @param[in] mask Bitmask of @ref adc_int flags to clear.
 */
void adc_clear_interrupts(uint32_t mask)
{
	ADC_ICLR0 = mask & ADC_INT_ALL;
}

/** @brief Enable event fabric publisher sources on channel 1 (IMASK1).
 *
 * @param[in] mask Bitmask of @ref ADC_EVT_ALL flags to enable.
 */
void adc_enable_event_triggers(uint32_t mask)
{
	ADC_IMASK1 |= mask & ADC_EVT_ALL;
}

/** @brief Disable event fabric publisher sources on channel 1 (IMASK1).
 *
 * @param[in] mask Bitmask of @ref ADC_EVT_ALL flags to disable.
 */
void adc_disable_event_triggers(uint32_t mask)
{
	ADC_IMASK1 &= ~mask;
}

/** @brief Enable uDMA trigger event sources on channel 2 (IMASK2).
 *
 * @param[in] mask Bitmask of @ref ADC_DMA_EVT_ALL flags to enable.
 */
void adc_enable_dma_events(uint32_t mask)
{
	ADC_IMASK2 |= mask & ADC_DMA_EVT_ALL;
}

/** @brief Disable uDMA trigger event sources on channel 2 (IMASK2).
 *
 * @param[in] mask Bitmask of @ref ADC_DMA_EVT_ALL flags to disable.
 */
void adc_disable_dma_events(uint32_t mask)
{
	ADC_IMASK2 &= ~mask;
}

/** @brief Read the factory Q15 gain trim from FCFG for a reference source.
 *
 * Returns @ref ADC_GAIN_UNITY (0x8000) on untrimmed parts where FCFG reads
 * 0xFFFF or for an unknown reference enum value.
 *
 * @param[in] ref Voltage reference source.
 * @returns Q15 unsigned gain factor for @ref adc_adjust_value_for_gain.
 */
uint16_t adc_get_adjustment_gain(enum adc_ref ref)
{
	uint16_t gain;

	switch (ref) {
	case ADC_REF_1V4:
		gain = (uint16_t)((FCFG_ADC_GAIN1 &
				   FCFG_ADC_GAIN1_INTREF1P4V_MASK) >>
				  FCFG_ADC_GAIN1_INTREF1P4V_SHIFT);
		break;
	case ADC_REF_2V5:
		gain = (uint16_t)((FCFG_ADC_GAIN1 &
				   FCFG_ADC_GAIN1_INTREF2P5V_MASK) >>
				  FCFG_ADC_GAIN1_INTREF2P5V_SHIFT);
		break;
	case ADC_REF_EXT:
		gain = (uint16_t)((FCFG_ADC_GAIN0 &
				   FCFG_ADC_GAIN0_EXTREF_MASK) >>
				  FCFG_ADC_GAIN0_EXTREF_SHIFT);
		break;
	case ADC_REF_VDDS:
		gain = (uint16_t)((FCFG_ADC_GAIN0 &
				   FCFG_ADC_GAIN0_VDDS_MASK) >>
				  FCFG_ADC_GAIN0_VDDS_SHIFT);
		break;
	default:
		gain = ADC_GAIN_UNITY;
		break;
	}

	if (gain == 0xFFFFU) {
		gain = ADC_GAIN_UNITY;
	}

	return gain;
}

/** @brief Program the FCFG offset trim for @p ref into SYS0_TMUTE2.
 *
 * Unlocks SYS0 mutable trim registers under an interrupt-masked critical
 * section (hardware auto-relocks 32 cycles after unlock) and writes the
 * sign-extended 8-bit FCFG offset into SYS0_TMUTE2.OFFSET[15:4].
 *
 * @param[in] ref Voltage reference source.
 */
void adc_set_adjustment_offset(enum adc_ref ref)
{
	uint32_t offset_reg = FCFG_ADC_OFFSET;
	int8_t offset;
	uint32_t offset_field;
	uint32_t tmute2;
	bool irq_masked;

	switch (ref) {
	case ADC_REF_1V4:
		offset = (int8_t)((offset_reg &
				   FCFG_ADC_OFFSET_INTREF1P4V_MASK) >>
				  FCFG_ADC_OFFSET_INTREF1P4V_SHIFT);
		break;
	case ADC_REF_2V5:
		offset = (int8_t)((offset_reg &
				   FCFG_ADC_OFFSET_INTREF2P5V_MASK) >>
				  FCFG_ADC_OFFSET_INTREF2P5V_SHIFT);
		break;
	case ADC_REF_EXT:
		offset = (int8_t)((offset_reg &
				   FCFG_ADC_OFFSET_EXTREF_MASK) >>
				  FCFG_ADC_OFFSET_EXTREF_SHIFT);
		break;
	case ADC_REF_VDDS:
		offset = (int8_t)((offset_reg &
				   FCFG_ADC_OFFSET_VDDS_MASK) >>
				  FCFG_ADC_OFFSET_VDDS_SHIFT);
		break;
	default:
		offset = 0;
		break;
	}

	offset_field = (((uint32_t)(int32_t)offset) <<
			SYS0_TMUTE2_OFFSET_SHIFT) & SYS0_TMUTE2_OFFSET_MASK;

	irq_masked = cm_mask_interrupts(true);
	tmute2 = SYS0_TMUTE2;
	tmute2 &= ~SYS0_TMUTE2_OFFSET_MASK;
	tmute2 |= offset_field;

	SYS0_MUNLOCK = SYS0_MUNLOCK_KEY_UNLOCK;
	SYS0_TMUTE2 = tmute2;
	SYS0_MUNLOCK = SYS0_MUNLOCK_KEY_LOCK;
	(void)cm_mask_interrupts(irq_masked);
}

/** @brief Apply Q15 gain trim to a raw unsigned ADC conversion code.
 *
 * Computes round(adc_value * gain / 32768) and clamps to the full-scale code
 * for @p res.
 *
 * @param[in] adc_value Unadjusted unsigned ADC code.
 * @param[in] res Bit resolution used for the conversion.
 * @param[in] gain Q15 gain factor from @ref adc_get_adjustment_gain.
 * @returns Gain-adjusted unsigned ADC code.
 */
uint32_t adc_adjust_value_for_gain(uint32_t adc_value, enum adc_resolution res,
				   uint16_t gain)
{
	uint32_t max_code;
	uint32_t adjusted;

	adjusted = ((adc_value * (uint32_t)gain) + 0x4000U) >> 15U;

	switch (res) {
	case ADC_RES_8BIT:
		max_code = 0xFFU;
		break;
	case ADC_RES_10BIT:
		max_code = 0x3FFU;
		break;
	case ADC_RES_12BIT:
	default:
		max_code = 0xFFFU;
		break;
	}

	if (adjusted > max_code) {
		adjusted = max_code;
	}

	return adjusted;
}

/** @brief Convert an adjusted unsigned ADC code to microvolts.
 *
 * @param[in] adc_code Gain-adjusted unsigned ADC code.
 * @param[in] res Bit resolution used for the conversion.
 * @param[in] ref_uv Reference voltage in microvolts (e.g. @ref ADC_REF_1V4_UV).
 * @returns Input voltage in microvolts.
 */
uint32_t adc_value_to_microvolts(uint32_t adc_code, enum adc_resolution res,
				 uint32_t ref_uv)
{
	uint32_t max_code;
	uint32_t shift;
	uint32_t uv;

	switch (res) {
	case ADC_RES_8BIT:
		max_code = 0xFFU;
		shift = 0U;
		break;
	case ADC_RES_10BIT:
		max_code = 0x3FFU;
		shift = 2U;
		break;
	case ADC_RES_12BIT:
	default:
		max_code = 0xFFFU;
		shift = 4U;
		break;
	}

	ref_uv >>= shift;
	uv = ((adc_code * ref_uv) + (max_code >> 1U)) / max_code;

	return uv << shift;
}

/**@}*/
