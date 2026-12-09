/** @defgroup adc_file ADC peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx 12-bit SAR ADC</b>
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

#include <libopencm3/cc23xx/adc.h>
#include <libopencm3/cc23xx/fcfg.h>
#include <libopencm3/cc23xx/sys0.h>

/** @brief Configure ADC sample clock divider and sample duration in cycles.
 *
 * @param[in] div Sample clock divider (@ref adc_clkdiv).
 * @param[in] cycles Sample duration in ADC clock cycles (0..1023).
 */
void adc_set_sample_duration(enum adc_clkdiv div, uint16_t cycles)
{
	uint32_t reg32 = ADC_CTL0;

	reg32 &= ~(ADC_CTL0_SCLKDIV_MASK << ADC_CTL0_SCLKDIV_SHIFT);
	reg32 |= ((uint32_t)div & ADC_CTL0_SCLKDIV_MASK) <<
		 ADC_CTL0_SCLKDIV_SHIFT;
	ADC_CTL0 = reg32;
	ADC_SCOMP0 = (uint32_t)cycles & ADC_SCOMP_VAL_MASK;
}

/** @brief Configure ADC conversion bit resolution.
 *
 * @param[in] res Resolution (@ref adc_resolution).
 */
void adc_set_resolution(enum adc_resolution res)
{
	uint32_t reg32 = ADC_CTL2;

	reg32 &= ~(ADC_CTL2_RES_MASK << ADC_CTL2_RES_SHIFT);
	reg32 |= ((uint32_t)res & ADC_CTL2_RES_MASK) << ADC_CTL2_RES_SHIFT;
	ADC_CTL2 = reg32;
}

/** @brief Configure ADC reference voltage and input channel for a MEMCTL slot.
 *
 * Also enables or disables the internal reference buffer (ADC_REFCFG).
 *
 * @param[in] ref Reference source (@ref adc_reference).
 * @param[in] channel Analog input channel (0..31).
 * @param[in] index MEMCTL slot index (0..3).
 */
void adc_set_input(enum adc_reference ref, uint8_t channel, uint32_t index)
{
	uint32_t reg32 = ADC_MEMCTL(index);
	uint32_t refcfg = 0U;

	reg32 &= ~((ADC_MEMCTL_VRSEL_MASK << ADC_MEMCTL_VRSEL_SHIFT) |
		   (ADC_MEMCTL_CHANSEL_MASK << ADC_MEMCTL_CHANSEL_SHIFT));
	reg32 |= ((uint32_t)channel & ADC_MEMCTL_CHANSEL_MASK) <<
		 ADC_MEMCTL_CHANSEL_SHIFT;

	if (ref == ADC_REF_INT_1V4 || ref == ADC_REF_INT_2V5) {
		refcfg = ADC_REFCFG_REFEN;
		if (ref == ADC_REF_INT_1V4) {
			refcfg |= ADC_REFCFG_REFVSEL_1V4;
		}
		reg32 |= ADC_MEMCTL_VRSEL_INTREF;
	} else if (ref == ADC_REF_EXT) {
		reg32 |= ADC_MEMCTL_VRSEL_EXTREF;
	} else {
		reg32 |= ADC_MEMCTL_VRSEL_VDDS;
	}

	ADC_MEMCTL(index) = reg32;
	ADC_REFCFG = refcfg;
}

/** @brief Select the start and end MEMCTL indices for conversion sequences.
 *
 * @param[in] start First MEMCTL index (0..3).
 * @param[in] stop Last MEMCTL index (0..3).
 */
void adc_set_memctl_range(uint32_t start, uint32_t stop)
{
	uint32_t reg32 = ADC_CTL2;

	reg32 &= ~((ADC_CTL2_STARTADD_MASK << ADC_CTL2_STARTADD_SHIFT) |
		   (ADC_CTL2_ENDADD_MASK << ADC_CTL2_ENDADD_SHIFT));
	reg32 |= (start & ADC_CTL2_STARTADD_MASK) << ADC_CTL2_STARTADD_SHIFT;
	reg32 |= (stop & ADC_CTL2_ENDADD_MASK) << ADC_CTL2_ENDADD_SHIFT;
	ADC_CTL2 = reg32;
}

/** @brief Configure ADC sampling mode (automatic timer vs manual).
 *
 * @param[in] mode Sampling mode (@ref adc_sample_mode).
 */
void adc_set_sample_mode(enum adc_sample_mode mode)
{
	if (mode == ADC_SAMPLE_MODE_MANUAL) {
		ADC_CTL1 |= ADC_CTL1_SAMPMODE_MANUAL;
	} else {
		ADC_CTL1 &= ~ADC_CTL1_SAMPMODE_MANUAL;
	}
}

/** @brief Configure ADC conversion sequence mode.
 *
 * @param[in] seq Conversion sequence (@ref adc_sequence).
 */
void adc_set_sequence(enum adc_sequence seq)
{
	uint32_t reg32 = ADC_CTL1;

	reg32 &= ~(ADC_CTL1_CONSEQ_MASK << ADC_CTL1_CONSEQ_SHIFT);
	reg32 |= ((uint32_t)seq & ADC_CTL1_CONSEQ_MASK) <<
		 ADC_CTL1_CONSEQ_SHIFT;
	ADC_CTL1 = reg32;
}

/** @brief Configure ADC trigger source (software or hardware event).
 *
 * @param[in] src Trigger source (@ref adc_trig_src).
 */
void adc_set_trigger_source(enum adc_trig_src src)
{
	uint32_t reg32 = ADC_CTL1 & ~(ADC_CTL1_SC | ADC_CTL1_TRIGSRC_EVENT);

	if (src == ADC_TRIG_EVENT) {
		reg32 |= ADC_CTL1_TRIGSRC_EVENT;
	}
	ADC_CTL1 = reg32;
}

/** @brief Configure ADC power-down policy between conversions.
 *
 * @param[in] manual True to stay powered on manually, false for auto
 *                    power-down.
 */
void adc_set_power_down_manual(bool manual)
{
	if (manual) {
		ADC_CTL0 |= ADC_CTL0_PWRDN_MANUAL;
	} else {
		ADC_CTL0 &= ~ADC_CTL0_PWRDN_MANUAL;
	}
}

/** @brief Enable ADC conversions (ADC_CTL0.ENC = 1). */
void adc_enable_conversion(void)
{
	ADC_CTL0 |= ADC_CTL0_ENC;
}

/** @brief Disable ADC conversions (ADC_CTL0.ENC = 0). */
void adc_disable_conversion(void)
{
	ADC_CTL0 &= ~ADC_CTL0_ENC;
}

/** @brief Trigger an ADC software conversion (ADC_CTL1.SC = 1). */
void adc_start_conversion(void)
{
	ADC_CTL1 |= ADC_CTL1_SC;
}

/** @brief Stop the manual sampling phase of an ADC conversion. */
void adc_stop_conversion(void)
{
	ADC_CTL1 &= ~ADC_CTL1_SC;
}

/** @brief Check whether the ADC is currently sampling or converting.
 *
 * @returns True if ADC_STA.BUSY is set.
 */
bool adc_is_busy(void)
{
	return (ADC_STA & ADC_STA_BUSY) != 0U;
}

/** @brief Wait for conversion completion and read a MEMRES result register.
 *
 * @param[in] index MEMRES register index (0..3).
 * @returns Raw unsigned ADC conversion result.
 */
uint32_t adc_read_result(uint32_t index)
{
	while ((ADC_STA & ADC_STA_BUSY) != 0U) {
	}
	return ADC_MEMRES(index);
}

/** @brief Read a MEMRES result register without waiting for BUSY.
 *
 * @param[in] index MEMRES register index (0..3).
 * @returns Raw unsigned ADC conversion result.
 */
uint32_t adc_read_result_nonblocking(uint32_t index)
{
	return ADC_MEMRES(index);
}

/** @brief Enable one or more ADC interrupt sources.
 *
 * @param[in] mask Bitmask of @ref ADC_INT_MEMRES0 etc.
 */
void adc_enable_interrupts(uint32_t mask)
{
	ADC_IMASK0 |= mask;
}

/** @brief Disable one or more ADC interrupt sources.
 *
 * @param[in] mask Bitmask of @ref ADC_INT_MEMRES0 etc.
 */
void adc_disable_interrupts(uint32_t mask)
{
	ADC_IMASK0 &= ~mask;
}

/** @brief Read raw ADC interrupt status (ADC_RIS0). */
uint32_t adc_get_raw_interrupt_status(void)
{
	return ADC_RIS0;
}

/** @brief Read masked ADC interrupt status (ADC_MIS0). */
uint32_t adc_get_masked_interrupt_status(void)
{
	return ADC_MIS0;
}

/** @brief Clear one or more ADC interrupt flags (ADC_ICLR0).
 *
 * @param[in] mask Bitmask of interrupt flags to clear.
 */
void adc_clear_interrupts(uint32_t mask)
{
	ADC_ICLR0 = mask;
}

/** @brief Apply errata ADC_09 workaround for comparator settling time. */
void adc_increase_comparator_settling_time(void)
{
	ADC_DEBUG1 |= ADC_DEBUG1_MAX_COMP_SETTLE;
}

/** @brief Read the factory FCFG gain adjustment factor for a reference source.
 *
 * Returns unity gain (0x8000) on untrimmed parts where FCFG reads 0xFFFF.
 *
 * @param[in] ref Reference source (@ref adc_reference).
 * @returns 16-bit Q15 gain factor (actual gain = gain / 0x8000).
 */
uint16_t adc_get_adjustment_gain(enum adc_reference ref)
{
	uint32_t gain;

	switch (ref) {
	case ADC_REF_INT_1V4:
		gain = (FCFG_ADC_GAIN1 >> FCFG_ADC_GAIN1_INTREF1P4V_SHIFT) &
		       FCFG_ADC_GAIN_MASK;
		break;
	case ADC_REF_INT_2V5:
		gain = (FCFG_ADC_GAIN1 >> FCFG_ADC_GAIN1_INTREF2P5V_SHIFT) &
		       FCFG_ADC_GAIN_MASK;
		break;
	case ADC_REF_EXT:
		gain = (FCFG_ADC_GAIN0 >> FCFG_ADC_GAIN0_EXTREF_SHIFT) &
		       FCFG_ADC_GAIN_MASK;
		break;
	case ADC_REF_VDDS:
		gain = (FCFG_ADC_GAIN0 >> FCFG_ADC_GAIN0_VDDS_SHIFT) &
		       FCFG_ADC_GAIN_MASK;
		break;
	default:
		gain = 0x8000U;
		break;
	}

	if (gain == 0xFFFFU) {
		gain = 0x8000U;
	}

	return (uint16_t)gain;
}

/** @brief Apply the factory FCFG offset trim in SYS0_TMUTE2 for a reference.
 *
 * Unlocks SYS0 mutable registers, writes the sign-extended 8-bit FCFG offset
 * into SYS0_TMUTE2.OFFSET, and immediately relocks SYS0.
 *
 * @param[in] ref Reference source (@ref adc_reference).
 */
void adc_set_adjustment_offset(enum adc_reference ref)
{
	uint32_t shift;
	int8_t offset;
	uint32_t reg32;

	switch (ref) {
	case ADC_REF_INT_1V4:
		shift = FCFG_ADC_OFFSET_INTREF1P4V_SHIFT;
		break;
	case ADC_REF_INT_2V5:
		shift = FCFG_ADC_OFFSET_INTREF2P5V_SHIFT;
		break;
	case ADC_REF_EXT:
		shift = FCFG_ADC_OFFSET_EXTREF_SHIFT;
		break;
	case ADC_REF_VDDS:
		shift = FCFG_ADC_OFFSET_VDDS_SHIFT;
		break;
	default:
		shift = 0U;
		break;
	}

	offset = (int8_t)((FCFG_ADC_OFFSET >> shift) & FCFG_ADC_OFFSET_MASK);

	reg32 = SYS0_TMUTE2;
	reg32 &= ~(SYS0_TMUTE2_OFFSET_MASK << SYS0_TMUTE2_OFFSET_SHIFT);
	reg32 |= ((uint32_t)(int32_t)offset & SYS0_TMUTE2_OFFSET_MASK) <<
		 SYS0_TMUTE2_OFFSET_SHIFT;

	SYS0_MUNLOCK = SYS0_MUNLOCK_KEY_UNLOCK;
	SYS0_TMUTE2 = reg32;
	SYS0_MUNLOCK = SYS0_MUNLOCK_KEY_LOCK;
}

/** @brief Adjust a raw ADC conversion code using a Q15 FCFG gain factor.
 *
 * @param[in] raw Raw unsigned ADC code.
 * @param[in] res Bit resolution (@ref adc_resolution).
 * @param[in] gain Gain factor from @ref adc_get_adjustment_gain().
 * @returns Gain-adjusted ADC code clamped to full scale.
 */
uint32_t adc_adjust_value_for_gain(uint32_t raw, enum adc_resolution res,
				   uint16_t gain)
{
	uint32_t max_code;
	uint32_t adjusted = ((raw * (uint32_t)gain) + 0x4000U) >> 15U;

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

/** @brief Convert an adjusted ADC code to microvolts.
 *
 * @param[in] code Gain-adjusted ADC code.
 * @param[in] res Bit resolution (@ref adc_resolution).
 * @param[in] ref_uv Reference voltage in microvolts.
 * @returns Measured voltage in microvolts.
 */
uint32_t adc_value_to_microvolts(uint32_t code, enum adc_resolution res,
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
	uv = ((code * ref_uv) + (max_code >> 1U)) / max_code;
	return uv << shift;
}

/**@}*/
