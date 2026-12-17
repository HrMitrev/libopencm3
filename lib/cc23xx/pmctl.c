/** @defgroup pmctl_file PMCTL peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Power Management Controller (PMCTL)</b>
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

#include <stddef.h>

#include <libopencm3/cm3/cortex.h>
#include <libopencm3/cc23xx/hapi.h>
#include <libopencm3/cc23xx/pmctl.h>

/** @brief Read the system reset status register.
 *
 * Compare the return value against @ref pmctl_reset_reasons constants.
 *
 * @returns Raw @ref PMCTL_RSTSTA register value.
 */
uint32_t pmctl_get_reset_reason(void)
{
	return PMCTL_RSTSTA;
}

/** @brief Trigger an immediate software system reset.
 *
 * Disables interrupts, asserts @ref PMCTL_RSTCTL_SYSRST, and waits for the
 * hardware reset to take effect. After reboot, @ref pmctl_get_reset_reason
 * returns @ref PMCTL_RESET_SYSTEM.
 */
void pmctl_reset_system(void)
{
	cm_disable_interrupts();
	PMCTL_RSTCTL |= PMCTL_RSTCTL_SYSRST;

	for (;;) {
		continue;
	}
}

/** @brief Arm LF clock loss detection to trigger a system reset. */
void pmctl_enable_lf_clock_loss_reset(void)
{
	PMCTL_RSTCTL |= PMCTL_RSTCTL_LFLOSS;
}

/** @brief Disarm LF clock loss system reset. */
void pmctl_disable_lf_clock_loss_reset(void)
{
	PMCTL_RSTCTL &= ~PMCTL_RSTCTL_LFLOSS;
}

/** @brief Enable the thermal shutdown (TSD) comparator reset. */
void pmctl_enable_thermal_shutdown(void)
{
	PMCTL_RSTCTL |= PMCTL_RSTCTL_TSDEN;
}

/** @brief Enter STANDBY mode via ROM HapiEnterStandby() with a copy list.
 *
 * Saves CONTROL in a callee-saved register, switches to MSP (`CONTROL = 0`)
 * as required by CC23xx ROM `HapiEnterStandby()`, invokes the ROM standby
 * routine, and restores CONTROL upon wakeup — all within a single inline
 * assembly block so the compiler cannot spill across the stack-pointer switch.
 *
 * Preconditions:
 * - Interrupts must be masked (`PRIMASK = 1`) with wakeup IRQs enabled in NVIC.
 * - Wakeup events must be configured in EVTULL and `SCB_SCR.SLEEPDEEP` cleared.
 * - CKMD LDO SW override (`CKMD_LDOCTL`) should be cleared beforehand.
 *
 * @param[in] copy_list Optional HAPI copy list applied on wakeup, or NULL.
 */
__attribute__((noinline))
void pmctl_enter_standby_copylist(const uint32_t *copy_list)
{
	register const uint32_t *r0 __asm__("r0") = copy_list;
	register void (*fn)(const uint32_t *) __asm__("r3") =
		HAPI_TABLE->enter_standby;
	uint32_t saved_ctrl;

	/*
	 * ROM HapiEnterStandby() requires execution on MSP (CONTROL.SPSEL=0)
	 * and follows AAPCS (clobbers r0-r3, r12, lr; preserves r4-r11).
	 * With r0-r3 bound/clobbered, %0 ("=&l") is allocated in r4-r7.
	 */
	__asm__ __volatile__ (
		"mrs %0, control\n\t"
		"movs r1, #0\n\t"
		"msr control, r1\n\t"
		"isb\n\t"
		"blx %2\n\t"
		"msr control, %0\n\t"
		"isb"
		: "=&l" (saved_ctrl), "+r" (r0), "+r" (fn)
		:
		: "r1", "r2", "r12", "lr", "cc", "memory"
	);
}

/** @brief Enter STANDBY mode via ROM HapiEnterStandby() with no copy list.
 *
 * Equivalent to `pmctl_enter_standby_copylist(NULL)`.
 */
void pmctl_enter_standby(void)
{
	pmctl_enter_standby_copylist(NULL);
}

/** @brief Request entry into SHUTDOWN mode.
 *
 * Writes the unlock key @ref PMCTL_SHTDWN_KEY_VALID to @ref PMCTL_SHTDWN.
 * Callers must configure wakeup I/Os beforehand; if no wakeup event is
 * pending, the device powers down immediately and does not return.
 */
void pmctl_enter_shutdown(void)
{
	PMCTL_SHTDWN = PMCTL_SHTDWN_KEY_VALID;
}

/** @brief Release I/O pad sleep latches after waking from SHUTDOWN.
 *
 * Sets @ref PMCTL_SLPCTL_SLPN_DIS, disabling I/O sleep mode and clearing the
 * @ref PMCTL_RSTSTA_SDDET and @ref PMCTL_RSTSTA_IOWUSD status flags.
 * Reconfigure all I/O pins before calling this function to avoid glitches.
 */
void pmctl_release_io_latches(void)
{
	PMCTL_SLPCTL = PMCTL_SLPCTL_SLPN_DIS;
}

/** @brief Read the wakeup source from @ref PMCTL_WUSTA.
 *
 * @returns @ref PMCTL_WUSTA_SRC_STBY or @ref PMCTL_WUSTA_SRC_RST_SHTDWN.
 */
uint32_t pmctl_get_wakeup_source(void)
{
	return PMCTL_WUSTA & PMCTL_WUSTA_SRC_MASK;
}

/** @brief Select the VDDR voltage regulator (GLDO or DCDC).
 *
 * Preserves the standby VDDR regulation mode bit in @ref PMCTL_VDDRCTL.
 *
 * @param[in] regulator @ref PMCTL_VOLTAGE_REGULATOR_GLDO or
 *                      @ref PMCTL_VOLTAGE_REGULATOR_DCDC.
 */
void pmctl_set_voltage_regulator(uint32_t regulator)
{
	uint32_t reg = PMCTL_VDDRCTL & ~PMCTL_VDDRCTL_SELECT;

	PMCTL_VDDRCTL = reg | (regulator & PMCTL_VDDRCTL_SELECT);
}

/** @brief Read the currently selected VDDR voltage regulator.
 *
 * @returns @ref PMCTL_VOLTAGE_REGULATOR_GLDO or
 *          @ref PMCTL_VOLTAGE_REGULATOR_DCDC.
 */
uint32_t pmctl_get_voltage_regulator(void)
{
	return PMCTL_VDDRCTL & PMCTL_VDDRCTL_SELECT;
}

/** @brief Configure VDDR regulation mode during STANDBY.
 *
 * Preserves the regulator selection bit in @ref PMCTL_VDDRCTL.
 *
 * @param[in] mode @ref PMCTL_VDDRCTL_STBY_NORMAL (duty-cycled) or
 *                 @ref PMCTL_VDDRCTL_STBY_PSEUDO (continuous).
 */
void pmctl_set_standby_vddr_mode(uint32_t mode)
{
	uint32_t reg = PMCTL_VDDRCTL & ~PMCTL_VDDRCTL_STBY;

	PMCTL_VDDRCTL = reg | (mode & PMCTL_VDDRCTL_STBY);
}

/** @brief Read the 8-bit ROM/application boot status code.
 *
 * @returns Boot status byte from @ref PMCTL_BOOTSTA.
 */
uint8_t pmctl_get_boot_status(void)
{
	return (uint8_t)(PMCTL_BOOTSTA & PMCTL_BOOTSTA_FLAG_MASK);
}

/** @brief Read the 18-bit always-on persistent flags register.
 *
 * @returns Active flag bitmask from @ref PMCTL_AONRSTA1.
 */
uint32_t pmctl_get_aon_flags(void)
{
	return PMCTL_AONRSTA1 & PMCTL_AONR1_FLAG_MASK;
}

/** @brief Set bits in the 18-bit always-on persistent flags register.
 *
 * @param[in] flags Bitmask of flags to set (bits [17:0]).
 */
void pmctl_set_aon_flags(uint32_t flags)
{
	PMCTL_AONRSET1 = flags & PMCTL_AONR1_FLAG_MASK;
}

/** @brief Clear bits in the 18-bit always-on persistent flags register.
 *
 * @param[in] flags Bitmask of flags to clear (bits [17:0]).
 */
void pmctl_clear_aon_flags(uint32_t flags)
{
	PMCTL_AONRCLR1 = flags & PMCTL_AONR1_FLAG_MASK;
}

/**@}*/
