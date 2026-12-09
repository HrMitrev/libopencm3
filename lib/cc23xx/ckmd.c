/** @defgroup ckmd_file CKMD peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx CKMD and Watchdog</b>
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

#include <libopencm3/cc23xx/ckmd.h>
#include <libopencm3/cc23xx/hapi.h>

/** @brief Unlock write access to the CKMD watchdog registers. */
void ckmd_wdt_unlock(void)
{
	CKMD_WDTLOCK = CKMD_WDTLOCK_UNLOCK_KEY;
	while (CKMD_WDTLOCK == 1U) {
	}
}

/** @brief Lock write access to the CKMD watchdog registers. */
void ckmd_wdt_lock(void)
{
	CKMD_WDTLOCK = 0U;
}

/** @brief Read the current CKMD watchdog countdown value.
 *
 * @returns Remaining watchdog ticks (0 when disarmed).
 */
uint32_t ckmd_wdt_get_counter(void)
{
	return CKMD_WDTCNT;
}

/** @brief Load and start (or reload) the CKMD watchdog counter.
 *
 * Caller must unlock the watchdog via @ref ckmd_wdt_unlock() first.
 *
 * @param[in] ticks Countdown value in LFCLK ticks (0 resets immediately).
 */
void ckmd_wdt_set_counter(uint32_t ticks)
{
	CKMD_WDTCNT = ticks;
}

/** @brief Configure whether the watchdog stalls while CPU is halted by debug.
 *
 * Caller must unlock the watchdog via @ref ckmd_wdt_unlock() first.
 *
 * @param[in] stall_on_halt True to pause watchdog while halted in debugger.
 */
void ckmd_wdt_set_debug_stall(bool stall_on_halt)
{
	CKMD_WDTTEST = stall_on_halt ? CKMD_WDTTEST_STALLEN : 0U;
}

/** @brief Enable one or more CKMD interrupt sources (CKMD_IMSET).
 *
 * @param[in] mask Bitmask of @ref CKMD_INT_AMPSETTLED etc.
 */
void ckmd_enable_interrupts(uint32_t mask)
{
	CKMD_IMSET = mask;
}

/** @brief Disable one or more CKMD interrupt sources (CKMD_IMCLR).
 *
 * @param[in] mask Bitmask of @ref CKMD_INT_AMPSETTLED etc.
 */
void ckmd_disable_interrupts(uint32_t mask)
{
	CKMD_IMCLR = mask;
}

/** @brief Clear one or more CKMD interrupt flags (CKMD_ICLR).
 *
 * @param[in] mask Bitmask of @ref CKMD_INT_AMPSETTLED etc.
 */
void ckmd_clear_interrupts(uint32_t mask)
{
	CKMD_ICLR = mask;
}

/** @brief Read raw CKMD interrupt status (CKMD_RIS). */
uint32_t ckmd_get_raw_interrupt_status(void)
{
	return CKMD_RIS;
}

/** @brief Read masked CKMD interrupt status (CKMD_MIS). */
uint32_t ckmd_get_masked_interrupt_status(void)
{
	return CKMD_MIS;
}

/** @brief Set the target HFXT IREF trim field in CKMD_HFXTTARG.
 *
 * @param[in] iref Target IREF trim value (0..15).
 */
void ckmd_set_target_iref_trim(uint32_t iref)
{
	uint32_t reg32 = CKMD_HFXTTARG;

	reg32 &= ~(CKMD_HFXTTARG_IREF_MASK << CKMD_HFXTTARG_IREF_SHIFT);
	reg32 |= (iref & CKMD_HFXTTARG_IREF_MASK) << CKMD_HFXTTARG_IREF_SHIFT;
	CKMD_HFXTTARG = reg32;
}

/** @brief Read the current target HFXT IREF trim from CKMD_HFXTTARG. */
uint32_t ckmd_get_target_iref_trim(void)
{
	return (CKMD_HFXTTARG >> CKMD_HFXTTARG_IREF_SHIFT) &
	       CKMD_HFXTTARG_IREF_MASK;
}

/** @brief Disable automatic periodic HFXT amplitude adjustments in hardware. */
void ckmd_disable_periodic_amp_adjust(void)
{
	CKMD_AMPCFG1 &= ~(CKMD_AMPCFG1_INTERVAL_MASK <<
			  CKMD_AMPCFG1_INTERVAL_SHIFT);
}

/** @brief Start the 48 MHz HFXT crystal oscillator with ADC bias calibration.
 *
 * Performs the CC23xx manual LDO startup and amplitude-ADC bias measurement
 * workaround before asserting CKMD_HFXTCTL.EN, if HFXT is not already enabled.
 */
void ckmd_start_hfxt(void)
{
	if ((CKMD_HFXTCTL & CKMD_HFXTCTL_EN) == 0U) {
		CKMD_LDOCTL = CKMD_LDOCTL_SWOVR | CKMD_LDOCTL_STARTCTL |
			      CKMD_LDOCTL_START | CKMD_LDOCTL_EN;
		hapi_wait_us(66U);

		CKMD_LDOCTL = CKMD_LDOCTL_SWOVR | CKMD_LDOCTL_HFXTLVLEN |
			      CKMD_LDOCTL_EN;

		CKMD_AMPADCCTL = CKMD_AMPADCCTL_SWOVR |
				 CKMD_AMPADCCTL_PEAKDETEN |
				 CKMD_AMPADCCTL_ADCEN;
		hapi_wait_us(6U);

		CKMD_ICLR = CKMD_INT_ADCBIASUPD;
		CKMD_AMPADCCTL |= CKMD_AMPADCCTL_SARSTRT;
		CKMD_AMPADCCTL &= ~CKMD_AMPADCCTL_SARSTRT;

		while ((CKMD_RIS & CKMD_INT_ADCBIASUPD) == 0U) {
		}

		CKMD_AMPADCCTL &= ~(CKMD_AMPADCCTL_SWOVR |
				    CKMD_AMPADCCTL_ADCEN);

		CKMD_HFXTCTL |= CKMD_HFXTCTL_EN;
	}
}

/** @brief Disable the 48 MHz HFXT crystal oscillator. */
void ckmd_stop_hfxt(void)
{
	CKMD_HFXTCTL &= ~CKMD_HFXTCTL_EN;
}

/** @brief Release CKMD LDO software override before entering standby.
 *
 * Clears SWOVR first before zeroing CKMD_LDOCTL to prevent tracking loop
 * clock loss.
 */
void ckmd_clear_ldo_swovr(void)
{
	CKMD_LDOCTL &= ~CKMD_LDOCTL_SWOVR;
	CKMD_LDOCTL = 0U;
}

/** @brief Start continuous HFXT peak amplitude measurements. */
void ckmd_start_cont_hfxt_amp_meas(void)
{
	CKMD_AMPADCCTL = CKMD_AMPADCCTL_SWOVR | CKMD_AMPADCCTL_PEAKDETEN |
			 CKMD_AMPADCCTL_ADCEN | CKMD_AMPADCCTL_SRCSEL_PEAK |
			 CKMD_AMPADCCTL_SARSTRT;
}

/** @brief Stop continuous HFXT peak amplitude measurements. */
void ckmd_stop_cont_hfxt_amp_meas(void)
{
	CKMD_AMPADCCTL &= ~CKMD_AMPADCCTL_SWOVR;
}

/** @brief Read the latest HFXT peak amplitude (2 * PEAKRAW - BIAS, min 0).
 *
 * @returns Peak amplitude measurement in ADC counts (clamped at 0).
 */
uint32_t ckmd_get_hfxt_amp_meas(void)
{
	uint32_t reg32 = CKMD_AMPADCSTAT;
	uint32_t peak_raw = (reg32 >> CKMD_AMPADCSTAT_PEAKRAW_SHIFT) &
			    CKMD_AMPADCSTAT_PEAKRAW_MASK;
	uint32_t bias = (reg32 >> CKMD_AMPADCSTAT_BIAS_SHIFT) &
			CKMD_AMPADCSTAT_BIAS_MASK;

	if ((2U * peak_raw) > bias) {
		return (2U * peak_raw) - bias;
	}
	return 0U;
}

/** @brief Force the HFXT amplitude FSM from RAMP0 into RAMP1 if stuck.
 *
 * @param[in] max_iref Maximum IREF trim value to apply while forcing RAMP1.
 */
void ckmd_force_hfxt_ramp1(uint32_t max_iref)
{
	if ((CKMD_AMPSTAT &
	     (CKMD_AMPSTAT_STATE_MASK << CKMD_AMPSTAT_STATE_SHIFT)) ==
	    CKMD_AMPSTAT_STATE_RAMP0) {
		ckmd_set_target_iref_trim(max_iref);
		CKMD_AMPADCCTL = CKMD_AMPADCCTL_SWOVR |
				 CKMD_AMPADCCTL_SRCSEL_PEAK |
				 CKMD_AMPADCCTL_ADCEN |
				 CKMD_AMPADCCTL_COMPSTRT;
		while ((CKMD_AMPSTAT &
			(CKMD_AMPSTAT_STATE_MASK <<
			 CKMD_AMPSTAT_STATE_SHIFT)) ==
		       CKMD_AMPSTAT_STATE_RAMP0) {
		}
		CKMD_AMPADCCTL &= ~CKMD_AMPADCCTL_SWOVR;
	}
}

/** @brief Enable the HFOSC frequency tracking loop with a given reference.
 *
 * @param[in] refclk @ref CKMD_HFTRACKCTL_REFCLK_HFXT, LRF, or GPI.
 */
void ckmd_enable_hftrack(uint32_t refclk)
{
	uint32_t reg32 = CKMD_HFTRACKCTL;

	reg32 &= ~(CKMD_HFTRACKCTL_REFCLK_MASK <<
		   CKMD_HFTRACKCTL_REFCLK_SHIFT);
	reg32 |= (refclk & (CKMD_HFTRACKCTL_REFCLK_MASK <<
			    CKMD_HFTRACKCTL_REFCLK_SHIFT)) |
		 CKMD_HFTRACKCTL_EN;
	CKMD_HFTRACKCTL = reg32;
}

/** @brief Toggle CKMD_HFTRACKCTL.EN off and back on after TRACKREFLOSS. */
void ckmd_restart_hftrack(void)
{
	CKMD_HFTRACKCTL &= ~CKMD_HFTRACKCTL_EN;
	CKMD_HFTRACKCTL |= CKMD_HFTRACKCTL_EN;
}

/** @brief Enable the internal 32 kHz LFOSC with 150 nA bias trim. */
void ckmd_start_lfosc(void)
{
	CKMD_TRIM1 |= CKMD_TRIM1_NABIAS_LFOSC;
	CKMD_LFOSCCTL = CKMD_LFOSCCTL_EN;
	CKMD_LFINCCTL &= ~CKMD_LFINCCTL_PREVENTSTBY;
}

/** @brief Enable the external 32.768 kHz LFXT crystal oscillator. */
void ckmd_start_lfxt(void)
{
	CKMD_LFXTCTL = CKMD_LFXTCTL_EN;
}

/** @brief Select the PRE and MAIN low-frequency clock sources.
 *
 * @param[in] sel Bitwise OR of CKMD_LFCLKSEL_PRE_* and CKMD_LFCLKSEL_MAIN_*.
 */
void ckmd_select_lfclk(uint32_t sel)
{
	CKMD_LFCLKSEL = sel;
}

/** @brief Seed the LFINC filter integral register (CKMD_LFINCCTL.INT).
 *
 * @param[in] val 22-bit period in 1/65536 us units.
 */
void ckmd_set_lfinc_int(uint32_t val)
{
	uint32_t reg32 = CKMD_LFINCCTL;

	reg32 &= ~(CKMD_LFINCCTL_INT_MASK << CKMD_LFINCCTL_INT_SHIFT);
	reg32 |= (val & CKMD_LFINCCTL_INT_MASK) << CKMD_LFINCCTL_INT_SHIFT;
	CKMD_LFINCCTL = reg32;
}

/** @brief Configure and enable the LFINC override value (CKMD_LFINCOVR).
 *
 * @param[in] val 22-bit period in 1/65536 us units.
 */
void ckmd_set_lfinc_override(uint32_t val)
{
	CKMD_LFINCOVR = (val & CKMD_LFINCOVR_LFINC_MASK) |
			CKMD_LFINCOVR_OVERRIDE;
}

/** @brief Enable the LF clock loss monitor (CKMD_LFMONCTL.EN). */
void ckmd_enable_lfmon(void)
{
	CKMD_LFMONCTL = CKMD_LFMONCTL_EN;
}

/** @brief Check whether the LFINC filter allows entering standby.
 *
 * For LFOSC, verifies both LFCLKSTAT.FLTSETTLED and a post-AMPSETTLED LFTICK.
 * For LFXT/EXTLF, returns true immediately.
 *
 * @returns True if standby entry is allowed by the LFINC filter.
 */
bool ckmd_is_lfinc_filter_settled(void)
{
	if ((CKMD_LFCLKSEL & CKMD_LFCLKSEL_MAIN_MASK) ==
	    CKMD_LFCLKSEL_MAIN_LFOSC) {
		bool settled = (CKMD_LFCLKSTAT & CKMD_LFCLKSTAT_FLTSETTLED) !=
			       0U;
		bool lf_tick = (CKMD_RIS & CKMD_INT_LFTICK) != 0U;
		return settled && lf_tick;
	}
	return true;
}

/** @brief Start a TDC frequency measurement using 48 MHz CLKSVT (96 MHz edges).
 *
 * Enables CKMD_INT_TDCDONE upon start.
 *
 * @param[in] trig_src Trigger source configuration for CKMD_TDCTRIGSRC.
 * @param[in] count Number of LFCLK periods to measure (e.g. 512).
 */
void ckmd_tdc_start(uint32_t trig_src, uint32_t count)
{
	CKMD_TDCTRIGSRC = trig_src;
	CKMD_TDCTRIGCNTCFG = CKMD_TDCTRIGCNTCFG_EN;
	CKMD_TDCCLKSEL = CKMD_TDCCLKSEL_REFCLK_CLKSVT;
	CKMD_TDCTRIGCNTLOAD = count;
	CKMD_TDCCTL = CKMD_TDCCTL_CMD_CLR_RESULT;
	CKMD_ICLR = CKMD_INT_TDCDONE;
	CKMD_TDCCTL = CKMD_TDCCTL_CMD_RUN_SYNC_START;
	CKMD_IMSET = CKMD_INT_TDCDONE;
}

/** @brief Clear the previous TDC result and start another measurement. */
void ckmd_tdc_restart(void)
{
	CKMD_TDCCTL = CKMD_TDCCTL_CMD_CLR_RESULT;
	CKMD_TDCCTL = CKMD_TDCCTL_CMD_RUN_SYNC_START;
	CKMD_IMSET = CKMD_INT_TDCDONE;
}

/** @brief Read the completed TDC edge count from CKMD_TDCRESULT. */
uint32_t ckmd_tdc_get_result(void)
{
	return CKMD_TDCRESULT;
}

/**@}*/
