/** @defgroup lgpt_file LGPT peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Low-Power General Purpose Timer (LGPT)</b>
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

#include <libopencm3/cc23xx/lgpt.h>

/** @brief Start the LGPT counter in the specified operating mode.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] mode Counter mode (@ref lgpt_mode).
 */
void lgpt_start(uint32_t lgpt, enum lgpt_mode mode)
{
	uint32_t reg32 = LGPT_CTL(lgpt);

	reg32 &= ~LGPT_CTL_MODE_MASK;
	reg32 |= (uint32_t)mode & LGPT_CTL_MODE_MASK;
	LGPT_CTL(lgpt) = reg32;
}

/** @brief Stop the LGPT counter (sets CTL.MODE to DIS).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 */
void lgpt_stop(uint32_t lgpt)
{
	LGPT_CTL(lgpt) &= ~LGPT_CTL_MODE_MASK;
}

/** @brief Read the current LGPT counter operating mode.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @return Current operating mode (@ref lgpt_mode).
 */
enum lgpt_mode lgpt_get_mode(uint32_t lgpt)
{
	return (enum lgpt_mode)(LGPT_CTL(lgpt) & LGPT_CTL_MODE_MASK);
}

/** @brief Select compare match direction for up/down counter mode.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] dir Compare direction (@ref lgpt_cmp_dir).
 */
void lgpt_set_cmp_dir(uint32_t lgpt, enum lgpt_cmp_dir dir)
{
	uint32_t reg32 = LGPT_CTL(lgpt);

	reg32 &= ~LGPT_CTL_CMPDIR_MASK;
	reg32 |= (uint32_t)dir & LGPT_CTL_CMPDIR_MASK;
	LGPT_CTL(lgpt) = reg32;
}

/** @brief Select early or late interrupt phase (CTL.INTP).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] late True for late interrupt phase, false for early (default).
 */
void lgpt_set_int_phase_late(uint32_t lgpt, bool late)
{
	if (late) {
		LGPT_CTL(lgpt) |= LGPT_CTL_INTP;
	} else {
		LGPT_CTL(lgpt) &= ~LGPT_CTL_INTP;
	}
}

/** @brief Read the current LGPT counter value.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @return Current counter value (16-bit for LGPT0..2, 24-bit for LGPT3).
 */
uint32_t lgpt_get_counter(uint32_t lgpt)
{
	return LGPT_CNTR(lgpt);
}

/** @brief Return the counter bitmask for the given LGPT instance.
 *
 * Queries DESCEX.CNTRW so the mask automatically matches 16-bit, 24-bit,
 * or 32-bit timer instances.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @return Counter bitmask (0xFFFFU, 0xFFFFFFU, or 0xFFFFFFFFU).
 */
uint32_t lgpt_get_counter_mask(uint32_t lgpt)
{
	uint32_t cntrw = LGPT_DESCEX(lgpt) & LGPT_DESCEX_CNTRW_MASK;

	if (cntrw == LGPT_DESCEX_CNTRW_CNTR24) {
		return LGPT_CNTR_MASK_24;
	}
	if (cntrw == LGPT_DESCEX_CNTRW_CNTR32) {
		return 0xFFFFFFFFU;
	}
	return LGPT_CNTR_MASK_16;
}

/** @brief Return the counter width in bits for the given LGPT instance.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @return Counter width in bits (16, 24, or 32).
 */
uint8_t lgpt_get_counter_width(uint32_t lgpt)
{
	uint32_t cntrw = LGPT_DESCEX(lgpt) & LGPT_DESCEX_CNTRW_MASK;

	if (cntrw == LGPT_DESCEX_CNTRW_CNTR24) {
		return 24U;
	}
	if (cntrw == LGPT_DESCEX_CNTRW_CNTR32) {
		return 32U;
	}
	return 16U;
}

/** @brief Configure the LGPT prescaler divider and tick source.
 *
 * Counter clock frequency equals tick source divided by (@p divider + 1).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] divider Prescaler division factor minus 1 (0..255).
 * @param[in] src Prescaler tick source (@ref lgpt_tick_src).
 */
void lgpt_set_prescaler(uint32_t lgpt, uint8_t divider, enum lgpt_tick_src src)
{
	LGPT_PRECFG(lgpt) = ((uint32_t)divider << LGPT_PRECFG_TICKDIV_SHIFT) |
			    ((uint32_t)src & LGPT_PRECFG_TICKSRC_MASK);
}

/** @brief Set the prescaler event comparison value (PREEVENT.VAL).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] val Prescaler count value at which prescaler event fires (0..255).
 */
void lgpt_set_prescaler_event_val(uint32_t lgpt, uint8_t val)
{
	LGPT_PREEVENT(lgpt) = (uint32_t)val;
}

/** @brief Set the immediate counter target value (TGT or TGTNC).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] value Target value (masked to the timer's counter width).
 * @param[in] clear_int True to write TGT (clears TGT interrupt flag),
 *                      false to write TGTNC (preserves TGT flag).
 */
void lgpt_set_target(uint32_t lgpt, uint32_t value, bool clear_int)
{
	uint32_t masked = value & lgpt_get_counter_mask(lgpt);

	if (clear_int) {
		LGPT_TGT(lgpt) = masked;
	} else {
		LGPT_TGTNC(lgpt) = masked;
	}
}

/** @brief Set the pipelined counter target value for the next period.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] value Next-period target value (masked to counter width).
 * @param[in] clear_int True to write PTGT (clears TGT interrupt flag),
 *                      false to write PTGTNC (preserves TGT flag).
 */
void lgpt_set_next_target(uint32_t lgpt, uint32_t value, bool clear_int)
{
	uint32_t masked = value & lgpt_get_counter_mask(lgpt);

	if (clear_int) {
		LGPT_PTGT(lgpt) = masked;
	} else {
		LGPT_PTGTNC(lgpt) = masked;
	}
}

/** @brief Read the active counter target value without clearing TGT flag.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @return Active target register value.
 */
uint32_t lgpt_get_target(uint32_t lgpt)
{
	return LGPT_TGTNC(lgpt);
}

/** @brief Read the pipelined counter target value without clearing TGT flag.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @return Pipelined target register value.
 */
uint32_t lgpt_get_next_target(uint32_t lgpt)
{
	return LGPT_PTGTNC(lgpt);
}

/** @brief Configure a capture/compare channel.
 *
 * When @p action is not LGPT_CH_ACT_DIS, also enables the channel's default
 * output routing bit (OUTx for channel x). Use
 * @ref lgpt_set_channel_output_routing() to customize cross-channel routing.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] ch Channel index (@ref lgpt_channel).
 * @param[in] action Capture/compare action (@ref lgpt_ch_action).
 * @param[in] edge Input capture edge (@ref lgpt_ch_edge).
 * @param[in] input Input source (@ref lgpt_ch_input).
 */
void lgpt_config_channel(uint32_t lgpt, enum lgpt_channel ch,
			 enum lgpt_ch_action action, enum lgpt_ch_edge edge,
			 enum lgpt_ch_input input)
{
	uint32_t reg32;

	if ((uint32_t)ch >= LGPT_NUM_CHANNELS) {
		return;
	}

	reg32 = ((uint32_t)action & LGPT_CCFG_CCACT_MASK) |
		((uint32_t)edge & LGPT_CCFG_EDGE_MASK) |
		((uint32_t)input & LGPT_CCFG_INPUT);
	if (action != LGPT_CH_ACT_DIS) {
		reg32 |= (LGPT_CCFG_OUT0 << (uint32_t)ch);
	}
	LGPT_CCFG(lgpt, ch) = reg32;
}

/** @brief Configure which channel outputs (OUT0..OUT2) a channel drives.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] ch Channel index (@ref lgpt_channel).
 * @param[in] out_mask Bitmask of LGPT_CCFG_OUT0, LGPT_CCFG_OUT1,
 *                     LGPT_CCFG_OUT2.
 */
void lgpt_set_channel_output_routing(uint32_t lgpt, enum lgpt_channel ch,
				     uint32_t out_mask)
{
	uint32_t all_out = LGPT_CCFG_OUT0 | LGPT_CCFG_OUT1 | LGPT_CCFG_OUT2;
	uint32_t reg32;

	if ((uint32_t)ch >= LGPT_NUM_CHANNELS) {
		return;
	}

	reg32 = LGPT_CCFG(lgpt, ch);
	reg32 &= ~all_out;
	reg32 |= out_mask & all_out;
	LGPT_CCFG(lgpt, ch) = reg32;
}

/** @brief Disable a capture/compare channel (sets CCACT to DIS).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] ch Channel index (@ref lgpt_channel).
 */
void lgpt_disable_channel(uint32_t lgpt, enum lgpt_channel ch)
{
	if ((uint32_t)ch >= LGPT_NUM_CHANNELS) {
		return;
	}

	LGPT_CCFG(lgpt, ch) &= ~LGPT_CCFG_CCACT_MASK;
}

/** @brief Pulse the channel reset bit (CTL.CxRST) for a channel.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] ch Channel index (@ref lgpt_channel).
 */
void lgpt_reset_channel(uint32_t lgpt, enum lgpt_channel ch)
{
	if ((uint32_t)ch >= LGPT_NUM_CHANNELS) {
		return;
	}

	LGPT_CTL(lgpt) |= (LGPT_CTL_C0RST << (uint32_t)ch);
}

/** @brief Set the immediate compare value for a channel (CxCC or CxCCNC).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] ch Channel index (@ref lgpt_channel).
 * @param[in] value Compare value (masked to the timer's counter width).
 * @param[in] clear_int True to write CxCC (clears CxCC interrupt flag),
 *                      false to write CxCCNC (preserves CxCC flag).
 */
void lgpt_set_channel_compare(uint32_t lgpt, enum lgpt_channel ch,
			      uint32_t value, bool clear_int)
{
	uint32_t masked;

	if ((uint32_t)ch >= LGPT_NUM_CHANNELS) {
		return;
	}

	masked = value & lgpt_get_counter_mask(lgpt);
	if (clear_int) {
		LGPT_CCC(lgpt, ch) = masked;
	} else {
		LGPT_CCCNC(lgpt, ch) = masked;
	}
}

/** @brief Set the pipelined compare value for a channel's next period.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] ch Channel index (@ref lgpt_channel).
 * @param[in] value Next-period compare value (masked to counter width).
 * @param[in] clear_int True to write PCxCC (clears CxCC interrupt flag),
 *                      false to write PCxCCNC (preserves CxCC flag).
 */
void lgpt_set_next_channel_compare(uint32_t lgpt, enum lgpt_channel ch,
				   uint32_t value, bool clear_int)
{
	uint32_t masked;

	if ((uint32_t)ch >= LGPT_NUM_CHANNELS) {
		return;
	}

	masked = value & lgpt_get_counter_mask(lgpt);
	if (clear_int) {
		LGPT_PCCC(lgpt, ch) = masked;
	} else {
		LGPT_PCCCNC(lgpt, ch) = masked;
	}
}

/** @brief Read a channel's active capture/compare value without clearing flags.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] ch Channel index (@ref lgpt_channel).
 * @return Active capture/compare register value (0 if @p ch is out of range).
 */
uint32_t lgpt_get_channel_value(uint32_t lgpt, enum lgpt_channel ch)
{
	if ((uint32_t)ch >= LGPT_NUM_CHANNELS) {
		return 0U;
	}

	return LGPT_CCCNC(lgpt, ch);
}

/** @brief Read a channel's pipelined capture/compare value without clearing flags.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] ch Channel index (@ref lgpt_channel).
 * @return Pipelined capture/compare register value (0 if @p ch is out of range).
 */
uint32_t lgpt_get_next_channel_value(uint32_t lgpt, enum lgpt_channel ch)
{
	if ((uint32_t)ch >= LGPT_NUM_CHANNELS) {
		return 0U;
	}

	return LGPT_PCCCNC(lgpt, ch);
}

/** @brief Manually override a channel output level via OUTCTL.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] ch Channel index (@ref lgpt_channel).
 * @param[in] level Desired output level (@ref lgpt_out_level).
 */
void lgpt_set_channel_output(uint32_t lgpt, enum lgpt_channel ch,
			     enum lgpt_out_level level)
{
	uint32_t bit;

	if ((uint32_t)ch >= LGPT_NUM_CHANNELS) {
		return;
	}

	bit = (level == LGPT_OUT_HIGH) ? LGPT_OUTCTL_SETOUT0 :
					 LGPT_OUTCTL_CLROUT0;
	LGPT_OUTCTL(lgpt) = bit << ((uint32_t)ch * 2U);
}

/** @brief Configure IOCTL output mode for a channel or its complementary output.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] ch Channel index (@ref lgpt_channel).
 * @param[in] complementary False for OUTx, true for COUTx.
 * @param[in] mode IOCTL output mode (@ref lgpt_ioctl_mode).
 */
void lgpt_set_ioctl(uint32_t lgpt, enum lgpt_channel ch, bool complementary,
		    enum lgpt_ioctl_mode mode)
{
	uint32_t shift;
	uint32_t reg32;

	if ((uint32_t)ch >= LGPT_NUM_CHANNELS) {
		return;
	}

	shift = ((uint32_t)ch * 4U) + (complementary ? 2U : 0U);
	reg32 = LGPT_IOCTL(lgpt);
	reg32 &= ~(LGPT_IOCTL_FIELD_MASK << shift);
	reg32 |= ((uint32_t)mode & LGPT_IOCTL_FIELD_MASK) << shift;
	LGPT_IOCTL(lgpt) = reg32;
}

/** @brief Configure the channel input glitch filter (CHFILT).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] mode Filter clock mode (@ref lgpt_chfilt_mode).
 * @param[in] load Filter counter reload value (0..255).
 */
void lgpt_set_input_filter(uint32_t lgpt, enum lgpt_chfilt_mode mode,
			   uint8_t load)
{
	LGPT_CHFILT(lgpt) = ((uint32_t)load << LGPT_CHFILT_LOAD_SHIFT) |
			    ((uint32_t)mode & LGPT_CHFILT_MODE_MASK);
}

/** @brief Enable one or more LGPT interrupt sources (via IMSET).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] mask Bitmask of interrupt flags (@ref lgpt_int_flags).
 */
void lgpt_enable_interrupts(uint32_t lgpt, uint32_t mask)
{
	LGPT_IMSET(lgpt) = mask & LGPT_INT_ALL;
}

/** @brief Disable one or more LGPT interrupt sources (via IMCLR).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] mask Bitmask of interrupt flags (@ref lgpt_int_flags).
 */
void lgpt_disable_interrupts(uint32_t lgpt, uint32_t mask)
{
	LGPT_IMCLR(lgpt) = mask & LGPT_INT_ALL;
}

/** @brief Read the currently enabled LGPT interrupt mask (IMASK).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @return Enabled interrupt bitmask (@ref lgpt_int_flags).
 */
uint32_t lgpt_get_interrupt_mask(uint32_t lgpt)
{
	return LGPT_IMASK(lgpt) & LGPT_INT_ALL;
}

/** @brief Read raw interrupt status (RIS).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @return Raw interrupt status bitmask (@ref lgpt_int_flags).
 */
uint32_t lgpt_get_raw_interrupt_status(uint32_t lgpt)
{
	return LGPT_RIS(lgpt) & LGPT_INT_ALL;
}

/** @brief Read masked interrupt status (MIS).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @return Masked interrupt status bitmask (@ref lgpt_int_flags).
 */
uint32_t lgpt_get_masked_interrupt_status(uint32_t lgpt)
{
	return LGPT_MIS(lgpt) & LGPT_INT_ALL;
}

/** @brief Software-trigger one or more LGPT interrupt flags (ISET).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] mask Bitmask of interrupt flags (@ref lgpt_int_flags).
 */
void lgpt_set_interrupts(uint32_t lgpt, uint32_t mask)
{
	LGPT_ISET(lgpt) = mask & LGPT_INT_ALL;
}

/** @brief Clear one or more LGPT interrupt flags (ICLR).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] mask Bitmask of interrupt flags (@ref lgpt_int_flags).
 */
void lgpt_clear_interrupts(uint32_t lgpt, uint32_t mask)
{
	LGPT_ICLR(lgpt) = mask & LGPT_INT_ALL;
}

/** @brief Configure debug halt behavior (EMU).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] enable True to halt counter when CPU is halted in debug.
 * @param[in] wait_zero True to halt only when counter reaches zero,
 *                      false to halt immediately.
 */
void lgpt_set_debug_halt(uint32_t lgpt, bool enable, bool wait_zero)
{
	uint32_t reg32 = 0U;

	if (enable) {
		reg32 |= LGPT_EMU_HALT;
	}
	if (wait_zero) {
		reg32 |= LGPT_EMU_CTL_ZERCOND;
	}
	LGPT_EMU(lgpt) = reg32;
}

/** @brief Configure LGPT DMA request source and tunnel register window.
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] req DMA trigger event source (@ref lgpt_trig_src).
 * @param[in] reg_word_offset 32-bit word offset (0..127) of first register
 *                            accessed via DMARW.
 * @param[in] count_minus_1 Number of consecutive registers minus 1 (0..15).
 */
void lgpt_config_dma(uint32_t lgpt, enum lgpt_trig_src req,
		     uint8_t reg_word_offset, uint8_t count_minus_1)
{
	LGPT_DMA(lgpt) =
		(((uint32_t)count_minus_1 << LGPT_DMA_RWCNTR_SHIFT) &
		 LGPT_DMA_RWCNTR_MASK) |
		(((uint32_t)reg_word_offset << LGPT_DMA_RWADDR_SHIFT) &
		 LGPT_DMA_RWADDR_MASK) |
		((uint32_t)req & LGPT_DMA_REQ_MASK);
}

/** @brief Select the LGPT event that triggers the ADC (ADCTRG).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] src ADC trigger event source (@ref lgpt_trig_src).
 */
void lgpt_set_adc_trigger(uint32_t lgpt, enum lgpt_trig_src src)
{
	LGPT_ADCTRG(lgpt) = (uint32_t)src & LGPT_ADCTRG_SRC_MASK;
}

/** @brief Read quadrature decoder status (QDECSTAT).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @return Raw QDECSTAT bits (LGPT_QDECSTAT_QDIR, LGPT_QDECSTAT_DBLTRANS).
 */
uint32_t lgpt_get_qdec_status(uint32_t lgpt)
{
	return LGPT_QDECSTAT(lgpt) &
	       (LGPT_QDECSTAT_DBLTRANS | LGPT_QDECSTAT_QDIR);
}

/** @brief Enable IR signal generation mode (IRGEN.CTL).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 */
void lgpt_enable_irgen(uint32_t lgpt)
{
	LGPT_IRGEN(lgpt) = LGPT_IRGEN_CTL;
}

/** @brief Disable IR signal generation mode (IRGEN.CTL).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 */
void lgpt_disable_irgen(uint32_t lgpt)
{
	LGPT_IRGEN(lgpt) = 0U;
}

/** @brief Configure synchronized start selection (STARTCFG.LGPT).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] sync_sel Synchronized start selection (0..3).
 */
void lgpt_set_start_sync(uint32_t lgpt, uint8_t sync_sel)
{
	LGPT_STARTCFG(lgpt) = (uint32_t)sync_sel & LGPT_STARTCFG_LGPT_MASK;
}

/** @brief Configure fault handling mode (LGPT1 only; DESCEX.HDBF = 1).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] mode Fault handling mode (@ref lgpt_fault_mode).
 */
void lgpt_set_fault_mode(uint32_t lgpt, enum lgpt_fault_mode mode)
{
	LGPT_FAULT(lgpt) = (uint32_t)mode & LGPT_FAULT_CTL_MASK;
}

/** @brief Configure park mode and output park states (LGPT1 only).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] mode Park activation mode (@ref lgpt_park_mode).
 * @param[in] park_states Bitmask of LGPT_PARK_IOPSx / LGPT_PARK_IOCPSx bits.
 */
void lgpt_config_park(uint32_t lgpt, enum lgpt_park_mode mode,
		      uint32_t park_states)
{
	uint32_t states_mask = LGPT_PARK_IOCPS2 | LGPT_PARK_IOPS2 |
			       LGPT_PARK_IOCPS1 | LGPT_PARK_IOPS1 |
			       LGPT_PARK_IOCPS0 | LGPT_PARK_IOPS0;

	LGPT_PARK(lgpt) = (park_states & states_mask) |
			  ((uint32_t)mode & LGPT_PARK_CTL_MASK);
}

/** @brief Configure deadband rising and falling edge delays (LGPT1 only).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] rise_delay Rising-edge delay in timer ticks (12-bit, 0..4095).
 * @param[in] fall_delay Falling-edge delay in timer ticks (12-bit, 0..4095).
 */
void lgpt_set_deadband_delay(uint32_t lgpt, uint16_t rise_delay,
			     uint16_t fall_delay)
{
	LGPT_DBDLY(lgpt) =
		(((uint32_t)fall_delay << LGPT_DBDLY_FALLDLY_SHIFT) &
		 LGPT_DBDLY_FALLDLY_MASK) |
		((uint32_t)rise_delay & LGPT_DBDLY_RISEDLY_MASK);
}

/** @brief Enable deadband insertion on one or more outputs (LGPT1 only).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] ch_mask Bitmask of LGPT_DBCTL_IO0..IO2.
 */
void lgpt_enable_deadband(uint32_t lgpt, uint32_t ch_mask)
{
	LGPT_DBCTL(lgpt) |= ch_mask &
			    (LGPT_DBCTL_IO0 | LGPT_DBCTL_IO1 | LGPT_DBCTL_IO2);
}

/** @brief Disable deadband insertion on one or more outputs (LGPT1 only).
 *
 * @param[in] lgpt LGPT register base address (@ref lgpt_reg_base).
 * @param[in] ch_mask Bitmask of LGPT_DBCTL_IO0..IO2.
 */
void lgpt_disable_deadband(uint32_t lgpt, uint32_t ch_mask)
{
	LGPT_DBCTL(lgpt) &= ~(ch_mask & (LGPT_DBCTL_IO0 | LGPT_DBCTL_IO1 |
					 LGPT_DBCTL_IO2));
}

/**@}*/
