/** @defgroup lpcmp_file LPCMP peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Low-Power Comparator (LPCMP)</b>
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

#include <libopencm3/cc23xx/lpcmp.h>

/** @brief Enable the low-power comparator (SYS0_LPCMPCFG.EN). */
void lpcmp_enable(void)
{
	SYS0_LPCMPCFG |= SYS0_LPCMPCFG_EN;
}

/** @brief Disable the low-power comparator (SYS0_LPCMPCFG.EN). */
void lpcmp_disable(void)
{
	SYS0_LPCMPCFG &= ~SYS0_LPCMPCFG_EN;
}

/** @brief Enable comparator event generation to the ULL event fabric. */
void lpcmp_enable_event(void)
{
	SYS0_LPCMPCFG |= SYS0_LPCMPCFG_EVTEN;
}

/** @brief Disable comparator event generation to the ULL event fabric. */
void lpcmp_disable_event(void)
{
	SYS0_LPCMPCFG &= ~SYS0_LPCMPCFG_EVTEN;
}

/** @brief Clear the comparator event flag (SYS0_LPCMPCFG.EVTIFG). */
void lpcmp_clear_event(void)
{
	SYS0_LPCMPCFG &= ~SYS0_LPCMPCFG_EVTIFG;
}

/** @brief Check whether the comparator event flag is set.
 *
 * @return True if EVTIFG is set.
 */
bool lpcmp_event_flag_is_set(void)
{
	return (SYS0_LPCMPCFG & SYS0_LPCMPCFG_EVTIFG) != 0U;
}

/** @brief Enable comparator wakeup from standby (SYS0_LPCMPCFG.WUENSB). */
void lpcmp_enable_wakeup(void)
{
	SYS0_LPCMPCFG |= SYS0_LPCMPCFG_WUENSB;
}

/** @brief Disable comparator wakeup from standby (SYS0_LPCMPCFG.WUENSB). */
void lpcmp_disable_wakeup(void)
{
	SYS0_LPCMPCFG &= ~SYS0_LPCMPCFG_WUENSB;
}

/** @brief Enable comparator output on the device pin (SYS0_LPCMPCFG.COUTEN). */
void lpcmp_enable_output_pin(void)
{
	SYS0_LPCMPCFG |= SYS0_LPCMPCFG_COUTEN;
}

/** @brief Disable comparator output on the device pin. */
void lpcmp_disable_output_pin(void)
{
	SYS0_LPCMPCFG &= ~SYS0_LPCMPCFG_COUTEN;
}

/** @brief Read the raw comparator output state (SYS0_LPCMPCFG.COUT).
 *
 * @return True if raw comparator output is high, false if low.
 */
bool lpcmp_is_output_high(void)
{
	return (SYS0_LPCMPCFG & SYS0_LPCMPCFG_COUT) != 0U;
}

/** @brief Select the positive comparator input (SYS0_LPCMPCFG.PSEL).
 *
 * Should be configured before calling @ref lpcmp_enable().
 *
 * @param[in] input Positive input source (@ref lpcmp_pos_input).
 */
void lpcmp_select_positive_input(uint32_t input)
{
	uint32_t reg32 = SYS0_LPCMPCFG & ~SYS0_LPCMPCFG_PSEL_MASK;

	SYS0_LPCMPCFG = reg32 | (input & SYS0_LPCMPCFG_PSEL_MASK);
}

/** @brief Select the negative comparator input (SYS0_LPCMPCFG.NSEL).
 *
 * Should be configured before calling @ref lpcmp_enable().
 *
 * @param[in] input Negative input source (@ref lpcmp_neg_input).
 */
void lpcmp_select_negative_input(uint32_t input)
{
	uint32_t reg32 = SYS0_LPCMPCFG & ~SYS0_LPCMPCFG_NSEL_MASK;

	SYS0_LPCMPCFG = reg32 | (input & SYS0_LPCMPCFG_NSEL_MASK);
}

/** @brief Select the comparator output edge polarity that triggers events.
 *
 * @param[in] polarity Edge polarity (@ref lpcmp_polarity).
 */
void lpcmp_set_polarity(uint32_t polarity)
{
	if (polarity == LPCMP_POLARITY_FALL) {
		SYS0_LPCMPCFG |= SYS0_LPCMPCFG_EDGCFG;
	} else {
		SYS0_LPCMPCFG &= ~SYS0_LPCMPCFG_EDGCFG;
	}
}

/** @brief Select the reference voltage divider ratio (SYS0_LPCMPCFG.DIV).
 *
 * @param[in] ratio Divider ratio (@ref lpcmp_div_ratio).
 */
void lpcmp_set_divider_ratio(uint32_t ratio)
{
	uint32_t reg32 = SYS0_LPCMPCFG & ~SYS0_LPCMPCFG_DIV_MASK;

	SYS0_LPCMPCFG = reg32 | (ratio & SYS0_LPCMPCFG_DIV_MASK);
}

/** @brief Select which comparator input uses the voltage divider.
 *
 * @param[in] path Divider path (@ref lpcmp_div_path).
 */
void lpcmp_set_divider_path(uint32_t path)
{
	if (path == LPCMP_DIVPATH_POS) {
		SYS0_LPCMPCFG |= SYS0_LPCMPCFG_DIVPATH;
	} else {
		SYS0_LPCMPCFG &= ~SYS0_LPCMPCFG_DIVPATH;
	}
}

/** @brief Configure comparator hysteresis level (SYS0_LPCMPCFG.HYSSEL).
 *
 * @param[in] level Hysteresis level (0 = disabled, 1..7 = enabled).
 */
void lpcmp_set_hysteresis(uint8_t level)
{
	uint32_t reg32 = SYS0_LPCMPCFG & ~SYS0_LPCMPCFG_HYSSEL_MASK;

	reg32 |= ((uint32_t)level << SYS0_LPCMPCFG_HYSSEL_SHIFT) &
		 SYS0_LPCMPCFG_HYSSEL_MASK;
	SYS0_LPCMPCFG = reg32;
}

/**@}*/
