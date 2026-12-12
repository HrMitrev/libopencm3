/** @defgroup dbgss_file DBGSS peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Debug Subsystem (DBGSS)</b>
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

#include <libopencm3/cc23xx/dbgss.h>

/** @brief Enable one or more DBGSS interrupt sources (IMSET).
 *
 * @param[in] mask Bitmask of @ref dbgss_int flags.
 */
void dbgss_enable_interrupts(uint32_t mask)
{
	DBGSS_IMSET = mask & DBGSS_INT_ALL;
}

/** @brief Disable one or more DBGSS interrupt sources (IMCLR).
 *
 * @param[in] mask Bitmask of @ref dbgss_int flags.
 */
void dbgss_disable_interrupts(uint32_t mask)
{
	DBGSS_IMCLR = mask & DBGSS_INT_ALL;
}

/** @brief Clear one or more DBGSS interrupt flags (ICLR).
 *
 * @param[in] mask Bitmask of @ref dbgss_int flags.
 */
void dbgss_clear_interrupts(uint32_t mask)
{
	DBGSS_ICLR = mask & DBGSS_INT_ALL;
}

/** @brief Read DBGSS interrupt status (MIS or RIS).
 *
 * @param[in] masked True for masked status (MIS), false for raw (RIS).
 * @return Active interrupt flags (@ref dbgss_int).
 */
uint32_t dbgss_get_interrupt_status(bool masked)
{
	if (masked) {
		return DBGSS_MIS & DBGSS_INT_ALL;
	}
	return DBGSS_RIS & DBGSS_INT_ALL;
}

/** @brief Check whether a host-to-device SACI word is available in TXD.
 *
 * @return True if TXCTL.TXDSTA is set.
 */
bool dbgss_host_tx_ready(void)
{
	return (DBGSS_TXCTL & DBGSS_TXCTL_TXDSTA) != 0U;
}

/** @brief Read a host-to-device SACI word from TXD (clears TXCTL.TXDSTA).
 *
 * @return 32-bit SACI command/parameter word.
 */
uint32_t dbgss_read_txd(void)
{
	return DBGSS_TXD;
}

/** @brief Peek the host-to-device SACI word without clearing TXCTL.TXDSTA.
 *
 * @return 32-bit SACI command/parameter word.
 */
uint32_t dbgss_peek_txd(void)
{
	return DBGSS_TXDPEEK;
}

/** @brief Read the 7-bit host-to-device SACI flags from TXCTL.FLAGS.
 *
 * @return 7-bit software-defined flags (0x00..0x7F).
 */
uint8_t dbgss_get_tx_flags(void)
{
	return (uint8_t)((DBGSS_TXCTL & DBGSS_TXCTL_FLAGS_MASK) >>
			 DBGSS_TXCTL_FLAGS_SHIFT);
}

/** @brief Check whether a device-to-host SACI word is still pending in RXD.
 *
 * @return True if RXCTL.RXDSTA is set (host has not yet read RXD).
 */
bool dbgss_host_rx_busy(void)
{
	return (DBGSS_RXCTL & DBGSS_RXCTL_RXDSTA) != 0U;
}

/** @brief Write a device-to-host SACI response word to RXD (sets RXDSTA).
 *
 * @param[in] word 32-bit SACI response word.
 */
void dbgss_write_rxd(uint32_t word)
{
	DBGSS_RXD = word;
}

/** @brief Peek the device-to-host SACI response word without clearing RXDSTA.
 *
 * @return 32-bit SACI response word.
 */
uint32_t dbgss_peek_rxd(void)
{
	return DBGSS_RXDPEEK;
}

/** @brief Write the 7-bit device-to-host SACI flags in RXCTL.FLAGS.
 *
 * @param[in] flags 7-bit software-defined flags (0x00..0x7F).
 */
void dbgss_set_rx_flags(uint8_t flags)
{
	uint32_t reg32 = DBGSS_RXCTL & ~DBGSS_RXCTL_FLAGS_MASK;

	reg32 |= ((uint32_t)flags << DBGSS_RXCTL_FLAGS_SHIFT) &
		 DBGSS_RXCTL_FLAGS_MASK;
	DBGSS_RXCTL = reg32;
}

/** @brief Read the 7-bit device-to-host SACI flags from RXCTL.FLAGS.
 *
 * @return 7-bit software-defined flags (0x00..0x7F).
 */
uint8_t dbgss_get_rx_flags(void)
{
	return (uint8_t)((DBGSS_RXCTL & DBGSS_RXCTL_FLAGS_MASK) >>
			 DBGSS_RXCTL_FLAGS_SHIFT);
}

/** @brief Read the SPECIAL_AUTH status register.
 *
 * @return Bitmask of @ref dbgss_special_auth flags.
 */
uint32_t dbgss_get_special_auth(void)
{
	return DBGSS_SPECIAL_AUTH & DBGSS_SPECIAL_AUTH_MASK;
}

/** @brief Set one or more bits in SPECIAL_AUTH via keyed SPECIAL_AUTH_SET.
 *
 * @param[in] flags Bitmask of @ref dbgss_special_auth flags to set.
 */
void dbgss_set_special_auth(uint32_t flags)
{
	DBGSS_SPECIAL_AUTH_SET = DBGSS_SPECIAL_AUTH_SET_KEY |
				 (flags & DBGSS_SPECIAL_AUTH_MASK);
}

/** @brief Clear one or more bits in SPECIAL_AUTH via keyed SPECIAL_AUTH_CLR.
 *
 * @param[in] flags Bitmask of @ref dbgss_special_auth flags to clear.
 */
void dbgss_clear_special_auth(uint32_t flags)
{
	DBGSS_SPECIAL_AUTH_CLR = DBGSS_SPECIAL_AUTH_CLR_KEY |
				 (flags & DBGSS_SPECIAL_AUTH_MASK);
}

/** @brief Read the APP_AUTH status register.
 *
 * @return Bitmask of @ref dbgss_app_auth flags.
 */
uint32_t dbgss_get_app_auth(void)
{
	return DBGSS_APP_AUTH & DBGSS_APP_AUTH_MASK;
}

/** @brief Set one or more bits in APP_AUTH via keyed APP_AUTH_SET.
 *
 * @param[in] flags Bitmask of @ref dbgss_app_auth flags to set.
 */
void dbgss_set_app_auth(uint32_t flags)
{
	DBGSS_APP_AUTH_SET = DBGSS_APP_AUTH_SET_KEY |
			     (flags & DBGSS_APP_AUTH_MASK);
}

/** @brief Clear one or more bits in APP_AUTH via keyed APP_AUTH_CLR.
 *
 * @param[in] flags Bitmask of @ref dbgss_app_auth flags to clear.
 */
void dbgss_clear_app_auth(uint32_t flags)
{
	DBGSS_APP_AUTH_CLR = DBGSS_APP_AUTH_CLR_KEY |
			     (flags & DBGSS_APP_AUTH_MASK);
}

/** @brief Read the DBGCTL debug control/status register.
 *
 * @return Raw DBGCTL value (@ref dbgss_dbgctl).
 */
uint32_t dbgss_get_dbgctl(void)
{
	return DBGSS_DBGCTL;
}

/** @brief Check whether an SWD debug connection is active (DBGCTL.SWDSEL).
 *
 * @return True if SWDSEL is set.
 */
bool dbgss_is_swd_connected(void)
{
	return (DBGSS_DBGCTL & DBGSS_DBGCTL_SWDSEL) != 0U;
}

/** @brief Enable or disable SWD IceMelter override (DBGCTL.SWDOVR).
 *
 * @param[in] enable True to force SWD pad connection bypassing IceMelter.
 */
void dbgss_set_swd_override(bool enable)
{
	if (enable) {
		DBGSS_DBGCTL |= DBGSS_DBGCTL_SWDOVR;
	} else {
		DBGSS_DBGCTL &= ~DBGSS_DBGCTL_SWDOVR;
	}
}

/** @brief Enable or disable SWD-pad-to-IceMelter connection (DBGCTL.SWDCEN).
 *
 * @param[in] enable True to enable IceMelter debug probe wakeup detection.
 */
void dbgss_set_swd_connect_enable(bool enable)
{
	if (enable) {
		DBGSS_DBGCTL |= DBGSS_DBGCTL_SWDCEN;
	} else {
		DBGSS_DBGCTL &= ~DBGSS_DBGCTL_SWDCEN;
	}
}

/**@}*/
