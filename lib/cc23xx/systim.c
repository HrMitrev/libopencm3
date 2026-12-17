/** @defgroup systim_file SYSTIM peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx System Timer (SYSTIM)</b>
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

#include <libopencm3/cc23xx/systim.h>

/** @brief Read the 32-bit SYSTIM counter in 1 us ticks (@ref SYSTIM_TIME1U).
 *
 * Represents bits [33:2] of the 34-bit 4 MHz counter; wraps every ~71.6 min.
 *
 * @returns Current 32-bit timestamp in microseconds.
 */
uint32_t systim_get_time_1us(void)
{
	return SYSTIM_TIME1U;
}

/** @brief Read the 32-bit SYSTIM counter in 250 ns ticks (@ref SYSTIM_TIME250N).
 *
 * Represents bits [31:0] of the 34-bit 4 MHz counter; wraps every ~17.9 min.
 *
 * @returns Current 32-bit timestamp in 250 ns ticks.
 */
uint32_t systim_get_time_250ns(void)
{
	return SYSTIM_TIME250N;
}

/** @brief Check whether SYSTIM is running and synchronized with RTC.
 *
 * Returns true only when @ref SYSTIM_STATUS_VAL is set and
 * @ref SYSTIM_STATUS_SYNCUP is clear.
 */
bool systim_is_synced(void)
{
	return (SYSTIM_STATUS & (SYSTIM_STATUS_VAL | SYSTIM_STATUS_SYNCUP)) ==
	       SYSTIM_STATUS_VAL;
}

/** @brief Wait until SYSTIM is running and synchronized with RTC.
 *
 * Must be called after standby wakeup before reading or restoring SYSTIM
 * channel registers. Completes within one LFCLK period.
 */
void systim_wait_sync(void)
{
	while (!systim_is_synced()) {
		continue;
	}
}

/** @brief Request SYSTIM resynchronization with RTC on the next LFTICK. */
void systim_request_sync(void)
{
	SYSTIM_STATUS = SYSTIM_STATUS_SYNCUP;
}

/** @brief Configure a SYSTIM channel mode, edge polarity, and CH0 resolution.
 *
 * @param[in] ch  Channel index (0..4).
 * @param[in] cfg Bitwise OR of `SYSTIM_CHCFG_*` flags. `SYSTIM_CHCFG_RES_*`
 *                is only valid on channel 0.
 */
void systim_set_channel_config(uint8_t ch, uint32_t cfg)
{
	if (ch < SYSTIM_CHANNEL_COUNT) {
		SYSTIM_CHCFG(ch) = cfg;
	}
}

/** @brief Read the configuration register of a SYSTIM channel.
 *
 * @param[in] ch Channel index (0..4).
 * @returns Current @ref SYSTIM_CHCFG register value, or 0 if out of range.
 */
uint32_t systim_get_channel_config(uint8_t ch)
{
	if (ch >= SYSTIM_CHANNEL_COUNT) {
		return 0U;
	}

	return SYSTIM_CHCFG(ch);
}

/** @brief Program a channel compare value and arm it in compare mode.
 *
 * Channel tick quantum: CH0 per @ref SYSTIM_CH0CFG (1 us default or 250 ns),
 * CH1 fixed 1 us, CH2..CH4 fixed 250 ns.
 *
 * @param[in] ch    Channel index (0..4).
 * @param[in] value Compare target in channel tick units.
 */
void systim_set_compare(uint8_t ch, uint32_t value)
{
	if (ch < SYSTIM_CHANNEL_COUNT) {
		SYSTIM_CHCC(ch) = value;
	}
}

/** @brief Read a channel capture/compare value without side effects.
 *
 * Reads from the save/restore alias @ref SYSTIM_CHCCSR.
 *
 * @param[in] ch Channel index (0..4).
 * @returns Current capture/compare value, or 0 if out of range.
 */
uint32_t systim_get_capture_compare(uint8_t ch)
{
	if (ch >= SYSTIM_CHANNEL_COUNT) {
		return 0U;
	}

	return SYSTIM_CHCCSR(ch);
}

/** @brief Read a channel capture/compare register (@ref SYSTIM_CHCC) and clear
 *         its pending event/output latch.
 *
 * Unlike @ref systim_get_capture_compare (which reads the side-effect-free
 * @ref SYSTIM_CHCCSR alias), reading @ref SYSTIM_CHCC acknowledges and clears
 * the channel event latch in hardware.
 *
 * @param[in] ch Channel index (0..4).
 * @returns Capture/compare register value, or 0 if out of range.
 */
uint32_t systim_read_cc_clear_event(uint8_t ch)
{
	if (ch >= SYSTIM_CHANNEL_COUNT) {
		return 0U;
	}

	return SYSTIM_CHCC(ch);
}

/** @brief Write a channel compare value via @ref SYSTIM_CHCCSR without arming.
 *
 * Intended for restoring saved compare values after standby wakeup before
 * re-arming via @ref SYSTIM_ARMSET.
 *
 * @param[in] ch    Channel index (0..4).
 * @param[in] value Compare value to restore.
 */
void systim_set_compare_shadow(uint8_t ch, uint32_t value)
{
	if (ch < SYSTIM_CHANNEL_COUNT) {
		SYSTIM_CHCCSR(ch) = value;
	}
}

/** @brief Arm a SYSTIM channel using its current configuration/compare value.
 *
 * @param[in] ch Channel index (0..4).
 */
void systim_arm_channel(uint8_t ch)
{
	if (ch < SYSTIM_CHANNEL_COUNT) {
		SYSTIM_ARMSET = SYSTIM_ARM_CH(ch);
	}
}

/** @brief Disarm a SYSTIM channel without triggering an event.
 *
 * @param[in] ch Channel index (0..4).
 */
void systim_disarm_channel(uint8_t ch)
{
	if (ch < SYSTIM_CHANNEL_COUNT) {
		SYSTIM_ARMCLR = SYSTIM_ARM_CH(ch);
	}
}

/** @brief Check whether a SYSTIM channel is currently armed.
 *
 * @param[in] ch Channel index (0..4).
 * @returns True if armed in @ref SYSTIM_ARMSET, false otherwise.
 */
bool systim_channel_is_armed(uint8_t ch)
{
	if (ch >= SYSTIM_CHANNEL_COUNT) {
		return false;
	}

	return (SYSTIM_ARMSET & SYSTIM_ARM_CH(ch)) != 0U;
}

/** @brief Read the SYSTIM channel output status register (@ref SYSTIM_OUT). */
uint32_t systim_get_output_status(void)
{
	return SYSTIM_OUT;
}

/** @brief Enable selected SYSTIM interrupt sources.
 *
 * @param[in] mask Bitwise OR of @ref systim_int flags.
 */
void systim_enable_interrupts(uint32_t mask)
{
	SYSTIM_IMSET = mask & SYSTIM_INT_ALL;
}

/** @brief Disable selected SYSTIM interrupt sources.
 *
 * @param[in] mask Bitwise OR of @ref systim_int flags.
 */
void systim_disable_interrupts(uint32_t mask)
{
	SYSTIM_IMCLR = mask & SYSTIM_INT_ALL;
}

/** @brief Clear selected SYSTIM interrupt flags.
 *
 * @param[in] mask Bitwise OR of @ref systim_int flags.
 */
void systim_clear_interrupts(uint32_t mask)
{
	SYSTIM_ICLR = mask & SYSTIM_INT_ALL;
}

/** @brief Software-trigger selected SYSTIM interrupt flags.
 *
 * @param[in] mask Bitwise OR of @ref systim_int flags.
 */
void systim_set_interrupts(uint32_t mask)
{
	SYSTIM_ISET = mask & SYSTIM_INT_ALL;
}

/** @brief Read raw SYSTIM interrupt status (@ref SYSTIM_RIS). */
uint32_t systim_get_raw_interrupt_status(void)
{
	return SYSTIM_RIS;
}

/** @brief Read masked SYSTIM interrupt status (@ref SYSTIM_MIS). */
uint32_t systim_get_masked_interrupt_status(void)
{
	return SYSTIM_MIS;
}

/** @brief Select SYSTIM counter bit(s) forwarded to the event fabric.
 *
 * @param[in] bit_mask Bitwise OR of @ref SYSTIM_TIMEBIT_BIT values (0 = none).
 */
void systim_set_timebit(uint32_t bit_mask)
{
	SYSTIM_TIMEBIT = bit_mask & SYSTIM_TIMEBIT_VAL_MASK;
}

/** @brief Configure whether SYSTIM freezes while the CPU is debug-halted.
 *
 * @param[in] halt True to freeze SYSTIM on debug halt, false to free-run.
 */
void systim_set_debug_halt(bool halt)
{
	SYSTIM_EMU = halt ? SYSTIM_EMU_HALT_STOP : SYSTIM_EMU_HALT_RUN;
}

/**@}*/
