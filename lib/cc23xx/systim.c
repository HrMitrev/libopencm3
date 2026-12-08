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

/** @brief Read the 32-bit 1 us resolution system timer counter.
 *
 * @returns Current SYSTIM counter value in 1 us ticks.
 */
uint32_t systim_get_time_1us(void)
{
	return SYSTIM_TIME1U;
}

/** @brief Read the 32-bit 250 ns resolution system timer counter.
 *
 * @returns Current SYSTIM counter value in 250 ns ticks.
 */
uint32_t systim_get_time_250ns(void)
{
	return SYSTIM_TIME250N;
}

/** @brief Write the channel configuration register for a SYSTIM channel.
 *
 * @param[in] ch Channel index (0..4).
 * @param[in] config Bitwise OR of SYSTIM_CHCFG_* flags.
 */
void systim_set_channel_config(uint32_t ch, uint32_t config)
{
	SYSTIM_CHCFG(ch) = config;
}

/** @brief Read the channel configuration register for a SYSTIM channel.
 *
 * @param[in] ch Channel index (0..4).
 * @returns Current SYSTIM_CHCFG(ch) register value.
 */
uint32_t systim_get_channel_config(uint32_t ch)
{
	return SYSTIM_CHCFG(ch);
}

/** @brief Program a compare value and arm the SYSTIM channel in compare mode.
 *
 * @param[in] ch Channel index (0..4).
 * @param[in] value Compare target in channel's native tick resolution.
 */
void systim_set_compare(uint32_t ch, uint32_t value)
{
	SYSTIM_CHCC(ch) = value;
}

/** @brief Read the capture/compare value without side effects (shadow register).
 *
 * @param[in] ch Channel index (0..4).
 * @returns Current SYSTIM_CHCCSR(ch) value.
 */
uint32_t systim_get_compare(uint32_t ch)
{
	return SYSTIM_CHCCSR(ch);
}

/** @brief Read SYSTIM_CHCC(ch), clearing any pending event on an unarmed channel.
 *
 * @param[in] ch Channel index (0..4).
 * @returns SYSTIM_CHCC(ch) value.
 */
uint32_t systim_read_cc_clear_event(uint32_t ch)
{
	return SYSTIM_CHCC(ch);
}

/** @brief Arm a SYSTIM channel using its existing capture/compare register value.
 *
 * @param[in] ch Channel index (0..4).
 */
void systim_arm_channel(uint32_t ch)
{
	SYSTIM_ARMSET = 1U << ch;
}

/** @brief Disarm a SYSTIM channel without triggering an event.
 *
 * @param[in] ch Channel index (0..4).
 */
void systim_disarm_channel(uint32_t ch)
{
	SYSTIM_ARMCLR = 1U << ch;
}

/** @brief Enable interrupt mask for a SYSTIM channel.
 *
 * @param[in] ch Channel index (0..4).
 */
void systim_enable_interrupt(uint32_t ch)
{
	SYSTIM_IMSET = 1U << ch;
}

/** @brief Disable interrupt mask for a SYSTIM channel.
 *
 * @param[in] ch Channel index (0..4).
 */
void systim_disable_interrupt(uint32_t ch)
{
	SYSTIM_IMCLR = 1U << ch;
}

/** @brief Clear pending interrupt flag for a SYSTIM channel.
 *
 * @param[in] ch Channel index (0..4).
 */
void systim_clear_interrupt(uint32_t ch)
{
	SYSTIM_ICLR = 1U << ch;
}

/** @brief Configure whether SYSTIM halts when the CPU is halted by debug.
 *
 * @param[in] halt True to freeze SYSTIM on debug halt, false to free-run.
 */
void systim_set_debug_halt(bool halt)
{
	SYSTIM_EMU = halt ? SYSTIM_EMU_HALT : 0U;
}

/**@}*/
