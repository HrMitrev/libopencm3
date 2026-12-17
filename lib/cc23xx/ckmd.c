/** @defgroup ckmd_file CKMD peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Clock Management Digital (CKMD)</b>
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
#include <libopencm3/cc23xx/fcfg.h>
#include <libopencm3/cc23xx/hapi.h>

#define CKMD_LDO_SETTLE_US		66U
#define CKMD_AMPADC_SETTLE_US		6U
#define CKMD_FCFG_LFOSC_MIN_REV		5U
#define CKMD_LFOSC_DEFAULT_TRIM		20U

/* --- Interrupts ---------------------------------------------------------- */

/** @brief Enable selected CKMD interrupt sources.
 *
 * @param[in] mask Bitwise OR of @ref ckmd_int flags.
 */
void ckmd_enable_interrupts(uint32_t mask)
{
	CKMD_IMSET = mask & CKMD_INT_ALL;
}

/** @brief Disable selected CKMD interrupt sources.
 *
 * @param[in] mask Bitwise OR of @ref ckmd_int flags.
 */
void ckmd_disable_interrupts(uint32_t mask)
{
	CKMD_IMCLR = mask & CKMD_INT_ALL;
}

/** @brief Clear selected CKMD interrupt flags.
 *
 * @param[in] mask Bitwise OR of @ref ckmd_int flags.
 */
void ckmd_clear_interrupts(uint32_t mask)
{
	CKMD_ICLR = mask & CKMD_INT_ALL;
}

/** @brief Read CKMD raw interrupt status (@ref CKMD_RIS).
 *
 * @returns Bitwise OR of active @ref ckmd_int flags.
 */
uint32_t ckmd_get_raw_interrupt_status(void)
{
	return CKMD_RIS;
}

/** @brief Read CKMD masked interrupt status (@ref CKMD_MIS).
 *
 * @returns Bitwise OR of active masked @ref ckmd_int flags.
 */
uint32_t ckmd_get_masked_interrupt_status(void)
{
	return CKMD_MIS;
}

/* --- HFXT control, LDO, and amplitude ADC -------------------------------- */

/** @brief Enable the HFXT high-performance clock buffer for radio PLL. */
void ckmd_enable_hp_clock_buffer(void)
{
	CKMD_HFXTCTL |= CKMD_HFXTCTL_HPBUFEN;
}

/** @brief Disable the HFXT high-performance clock buffer. */
void ckmd_disable_hp_clock_buffer(void)
{
	CKMD_HFXTCTL &= ~CKMD_HFXTCTL_HPBUFEN;
}

/** @brief Start HFXT with manual LDO startup and ADC bias measurement.
 *
 * Performs the CC23xx HFXT startup sequence required to re-measure the
 * amplitude ADC bias across voltage and temperature before enabling HFXT.
 * Does nothing if @ref CKMD_HFXTCTL_EN is already set.
 *
 * Caller must ensure the CKMD interrupt cannot preempt this function.
 */
void ckmd_start_hfxt(void)
{
	if ((CKMD_HFXTCTL & CKMD_HFXTCTL_EN) != 0U) {
		return;
	}

	/* Start CKMD LDO and bypass reference low-pass filter for 66 us. */
	CKMD_LDOCTL = CKMD_LDOCTL_SWOVR | CKMD_LDOCTL_STARTCTL |
		      CKMD_LDOCTL_START | CKMD_LDOCTL_EN;
	hapi_wait_us(CKMD_LDO_SETTLE_US);

	/* Clear START bits while keeping LDO enabled under SW override. */
	CKMD_LDOCTL = CKMD_LDOCTL_SWOVR | CKMD_LDOCTL_HFXTLVLEN |
		      CKMD_LDOCTL_EN;

	/* Measure amplitude ADC bias (SRCSEL = BIAS) with peak detector on. */
	CKMD_AMPADCCTL = CKMD_AMPADCCTL_SWOVR | CKMD_AMPADCCTL_PEAKDETEN |
			 CKMD_AMPADCCTL_ADCEN;
	hapi_wait_us(CKMD_AMPADC_SETTLE_US);

	CKMD_ICLR = CKMD_INT_ADCBIASUPD;
	CKMD_AMPADCCTL |= CKMD_AMPADCCTL_SARSTRT;
	CKMD_AMPADCCTL &= ~CKMD_AMPADCCTL_SARSTRT;

	while ((CKMD_RIS & CKMD_INT_ADCBIASUPD) == 0U) {
		continue;
	}

	/* Release amplitude ADC override while keeping peak detector on. */
	CKMD_AMPADCCTL &= ~(CKMD_AMPADCCTL_SWOVR | CKMD_AMPADCCTL_ADCEN);

	/* Enable HFXT. */
	CKMD_HFXTCTL |= CKMD_HFXTCTL_EN;
}

/** @brief Stop HFXT by clearing @ref CKMD_HFXTCTL_EN. */
void ckmd_stop_hfxt(void)
{
	CKMD_HFXTCTL &= ~CKMD_HFXTCTL_EN;
}

/** @brief Release CKMD LDO software override before entering STANDBY.
 *
 * Clears @ref CKMD_LDOCTL_SWOVR first before zeroing the remaining control
 * bits to avoid clock loss in the HFOSC tracking loop.
 */
void ckmd_clear_ldo_swovr(void)
{
	CKMD_LDOCTL &= ~CKMD_LDOCTL_SWOVR;
	CKMD_LDOCTL = 0U;
}

/** @brief Start continuous HFXT amplitude peak measurements. */
void ckmd_start_cont_hfxt_amp_meas(void)
{
	CKMD_AMPADCCTL = CKMD_AMPADCCTL_SWOVR | CKMD_AMPADCCTL_PEAKDETEN |
			 CKMD_AMPADCCTL_ADCEN | CKMD_AMPADCCTL_SRCSEL_PEAK |
			 CKMD_AMPADCCTL_SARSTRT;
}

/** @brief Stop continuous HFXT amplitude peak measurements. */
void ckmd_stop_cont_hfxt_amp_meas(void)
{
	CKMD_AMPADCCTL &= ~CKMD_AMPADCCTL_SWOVR;
}

/** @brief Read the latest HFXT amplitude measurement (2 * PEAKRAW - BIAS).
 *
 * Clamps negative differences to 0. Requires continuous amplitude measurements
 * to have been started via @ref ckmd_start_cont_hfxt_amp_meas.
 *
 * @returns Computed HFXT amplitude value (0 if 2 * PEAKRAW <= BIAS).
 */
uint32_t ckmd_get_hfxt_amp_meas(void)
{
	uint32_t stat = CKMD_AMPADCSTAT;
	uint32_t peak_raw = (stat & CKMD_AMPADCSTAT_PEAKRAW_MASK) >>
			    CKMD_AMPADCSTAT_PEAKRAW_SHIFT;
	uint32_t bias = (stat & CKMD_AMPADCSTAT_BIAS_MASK) >>
			CKMD_AMPADCSTAT_BIAS_SHIFT;

	return ((2U * peak_raw) > bias) ? ((2U * peak_raw) - bias) : 0U;
}

/** @brief Disable periodic hardware HFXT amplitude adjustments. */
void ckmd_disable_periodic_amp_adjust(void)
{
	CKMD_AMPCFG1 &= ~CKMD_AMPCFG1_INTERVAL_MASK;
}

/** @brief Force the HFXT amplitude FSM out of RAMP0 into RAMP1 if stuck.
 *
 * Does nothing if the FSM is not currently in @ref CKMD_AMPSTAT_STATE_RAMP0.
 *
 * @param[in] iref Target IREF trim value (typically max IREF) to apply first.
 */
void ckmd_force_hfxt_fsm_to_ramp1(uint32_t iref)
{
	if ((CKMD_AMPSTAT & CKMD_AMPSTAT_STATE_MASK) !=
	    CKMD_AMPSTAT_STATE_RAMP0) {
		return;
	}

	ckmd_set_target_iref_trim(iref);

	CKMD_AMPADCCTL = CKMD_AMPADCCTL_SWOVR | CKMD_AMPADCCTL_SRCSEL_PEAK |
			 CKMD_AMPADCCTL_ADCEN | CKMD_AMPADCCTL_COMPSTRT;

	while ((CKMD_AMPSTAT & CKMD_AMPSTAT_STATE_MASK) ==
	       CKMD_AMPSTAT_STATE_RAMP0) {
		continue;
	}

	CKMD_AMPADCCTL &= ~CKMD_AMPADCCTL_SWOVR;
}

/* --- HFXT initial and target ramp trims ---------------------------------- */

/** @brief Set both initial HFXT Q1 and Q2 capacitor ramp trims. */
void ckmd_set_initial_cap_trim(uint32_t q1_cap, uint32_t q2_cap)
{
	uint32_t reg = CKMD_HFXTINIT &
		       ~(CKMD_HFXTINIT_Q1CAP_MASK | CKMD_HFXTINIT_Q2CAP_MASK);

	reg |= (q1_cap << CKMD_HFXTINIT_Q1CAP_SHIFT) &
	       CKMD_HFXTINIT_Q1CAP_MASK;
	reg |= (q2_cap << CKMD_HFXTINIT_Q2CAP_SHIFT) &
	       CKMD_HFXTINIT_Q2CAP_MASK;
	CKMD_HFXTINIT = reg;
}

/** @brief Set initial HFXT Q1 capacitor ramp trim. */
void ckmd_set_initial_q1_cap_trim(uint32_t q1_cap)
{
	uint32_t reg = CKMD_HFXTINIT & ~CKMD_HFXTINIT_Q1CAP_MASK;

	CKMD_HFXTINIT = reg | ((q1_cap << CKMD_HFXTINIT_Q1CAP_SHIFT) &
			       CKMD_HFXTINIT_Q1CAP_MASK);
}

/** @brief Set initial HFXT Q2 capacitor ramp trim. */
void ckmd_set_initial_q2_cap_trim(uint32_t q2_cap)
{
	uint32_t reg = CKMD_HFXTINIT & ~CKMD_HFXTINIT_Q2CAP_MASK;

	CKMD_HFXTINIT = reg | ((q2_cap << CKMD_HFXTINIT_Q2CAP_SHIFT) &
			       CKMD_HFXTINIT_Q2CAP_MASK);
}

/** @brief Set initial HFXT IREF ramp trim. */
void ckmd_set_initial_iref_trim(uint32_t iref)
{
	uint32_t reg = CKMD_HFXTINIT & ~CKMD_HFXTINIT_IREF_MASK;

	CKMD_HFXTINIT = reg | ((iref << CKMD_HFXTINIT_IREF_SHIFT) &
			       CKMD_HFXTINIT_IREF_MASK);
}

/** @brief Set initial HFXT IDAC ramp trim. */
void ckmd_set_initial_idac_trim(uint32_t idac)
{
	uint32_t reg = CKMD_HFXTINIT & ~CKMD_HFXTINIT_IDAC_MASK;

	CKMD_HFXTINIT = reg | ((idac << CKMD_HFXTINIT_IDAC_SHIFT) &
			       CKMD_HFXTINIT_IDAC_MASK);
}

/** @brief Set initial HFXT amplitude threshold ramp trim. */
void ckmd_set_initial_amp_thr_trim(uint32_t amp_thr)
{
	uint32_t reg = CKMD_HFXTINIT & ~CKMD_HFXTINIT_AMPTHR_MASK;

	CKMD_HFXTINIT = reg | ((amp_thr << CKMD_HFXTINIT_AMPTHR_SHIFT) &
			       CKMD_HFXTINIT_AMPTHR_MASK);
}

/** @brief Get initial HFXT Q1 capacitor ramp trim. */
uint32_t ckmd_get_initial_q1_cap_trim(void)
{
	return (CKMD_HFXTINIT & CKMD_HFXTINIT_Q1CAP_MASK) >>
	       CKMD_HFXTINIT_Q1CAP_SHIFT;
}

/** @brief Get initial HFXT Q2 capacitor ramp trim. */
uint32_t ckmd_get_initial_q2_cap_trim(void)
{
	return (CKMD_HFXTINIT & CKMD_HFXTINIT_Q2CAP_MASK) >>
	       CKMD_HFXTINIT_Q2CAP_SHIFT;
}

/** @brief Get initial HFXT IREF ramp trim. */
uint32_t ckmd_get_initial_iref_trim(void)
{
	return (CKMD_HFXTINIT & CKMD_HFXTINIT_IREF_MASK) >>
	       CKMD_HFXTINIT_IREF_SHIFT;
}

/** @brief Get initial HFXT IDAC ramp trim. */
uint32_t ckmd_get_initial_idac_trim(void)
{
	return (CKMD_HFXTINIT & CKMD_HFXTINIT_IDAC_MASK) >>
	       CKMD_HFXTINIT_IDAC_SHIFT;
}

/** @brief Get initial HFXT amplitude threshold ramp trim. */
uint32_t ckmd_get_initial_amp_thr_trim(void)
{
	return (CKMD_HFXTINIT & CKMD_HFXTINIT_AMPTHR_MASK) >>
	       CKMD_HFXTINIT_AMPTHR_SHIFT;
}

/** @brief Set both target HFXT Q1 and Q2 capacitor ramp trims. */
void ckmd_set_target_cap_trim(uint32_t q1_cap, uint32_t q2_cap)
{
	uint32_t reg = CKMD_HFXTTARG &
		       ~(CKMD_HFXTTARG_Q1CAP_MASK | CKMD_HFXTTARG_Q2CAP_MASK);

	reg |= (q1_cap << CKMD_HFXTTARG_Q1CAP_SHIFT) &
	       CKMD_HFXTTARG_Q1CAP_MASK;
	reg |= (q2_cap << CKMD_HFXTTARG_Q2CAP_SHIFT) &
	       CKMD_HFXTTARG_Q2CAP_MASK;
	CKMD_HFXTTARG = reg;
}

/** @brief Set target HFXT Q1 capacitor ramp trim. */
void ckmd_set_target_q1_cap_trim(uint32_t q1_cap)
{
	uint32_t reg = CKMD_HFXTTARG & ~CKMD_HFXTTARG_Q1CAP_MASK;

	CKMD_HFXTTARG = reg | ((q1_cap << CKMD_HFXTTARG_Q1CAP_SHIFT) &
			       CKMD_HFXTTARG_Q1CAP_MASK);
}

/** @brief Set target HFXT Q2 capacitor ramp trim. */
void ckmd_set_target_q2_cap_trim(uint32_t q2_cap)
{
	uint32_t reg = CKMD_HFXTTARG & ~CKMD_HFXTTARG_Q2CAP_MASK;

	CKMD_HFXTTARG = reg | ((q2_cap << CKMD_HFXTTARG_Q2CAP_SHIFT) &
			       CKMD_HFXTTARG_Q2CAP_MASK);
}

/** @brief Set target HFXT IREF ramp trim. */
void ckmd_set_target_iref_trim(uint32_t iref)
{
	uint32_t reg = CKMD_HFXTTARG & ~CKMD_HFXTTARG_IREF_MASK;

	CKMD_HFXTTARG = reg | ((iref << CKMD_HFXTTARG_IREF_SHIFT) &
			       CKMD_HFXTTARG_IREF_MASK);
}

/** @brief Set target HFXT IDAC ramp trim. */
void ckmd_set_target_idac_trim(uint32_t idac)
{
	uint32_t reg = CKMD_HFXTTARG & ~CKMD_HFXTTARG_IDAC_MASK;

	CKMD_HFXTTARG = reg | ((idac << CKMD_HFXTTARG_IDAC_SHIFT) &
			       CKMD_HFXTTARG_IDAC_MASK);
}

/** @brief Set target HFXT amplitude threshold ramp trim. */
void ckmd_set_target_amp_thr_trim(uint32_t amp_thr)
{
	uint32_t reg = CKMD_HFXTTARG & ~CKMD_HFXTTARG_AMPTHR_MASK;

	CKMD_HFXTTARG = reg | ((amp_thr << CKMD_HFXTTARG_AMPTHR_SHIFT) &
			       CKMD_HFXTTARG_AMPTHR_MASK);
}

/** @brief Get target HFXT Q1 capacitor ramp trim. */
uint32_t ckmd_get_target_q1_cap_trim(void)
{
	return (CKMD_HFXTTARG & CKMD_HFXTTARG_Q1CAP_MASK) >>
	       CKMD_HFXTTARG_Q1CAP_SHIFT;
}

/** @brief Get target HFXT Q2 capacitor ramp trim. */
uint32_t ckmd_get_target_q2_cap_trim(void)
{
	return (CKMD_HFXTTARG & CKMD_HFXTTARG_Q2CAP_MASK) >>
	       CKMD_HFXTTARG_Q2CAP_SHIFT;
}

/** @brief Get target HFXT IREF ramp trim. */
uint32_t ckmd_get_target_iref_trim(void)
{
	return (CKMD_HFXTTARG & CKMD_HFXTTARG_IREF_MASK) >>
	       CKMD_HFXTTARG_IREF_SHIFT;
}

/** @brief Get target HFXT IDAC ramp trim. */
uint32_t ckmd_get_target_idac_trim(void)
{
	return (CKMD_HFXTTARG & CKMD_HFXTTARG_IDAC_MASK) >>
	       CKMD_HFXTTARG_IDAC_SHIFT;
}

/** @brief Get target HFXT amplitude threshold ramp trim. */
uint32_t ckmd_get_target_amp_thr_trim(void)
{
	return (CKMD_HFXTTARG & CKMD_HFXTTARG_AMPTHR_MASK) >>
	       CKMD_HFXTTARG_AMPTHR_SHIFT;
}

/* --- HFOSC tracking loop ------------------------------------------------- */

/** @brief Enable the HFOSC tracking loop with the specified reference clock.
 *
 * @param[in] refclk One of `CKMD_HFTRACKCTL_REFCLK_*`.
 */
void ckmd_enable_hftrack(uint32_t refclk)
{
	uint32_t reg = CKMD_HFTRACKCTL & ~CKMD_HFTRACKCTL_REFCLK_MASK;

	CKMD_HFTRACKCTL = reg | (refclk & CKMD_HFTRACKCTL_REFCLK_MASK) |
			  CKMD_HFTRACKCTL_EN;
}

/** @brief Disable the HFOSC tracking loop. */
void ckmd_disable_hftrack(void)
{
	CKMD_HFTRACKCTL &= ~CKMD_HFTRACKCTL_EN;
}

/** @brief Restart the HFOSC tracking loop (e.g. after TRACKREFLOSS). */
void ckmd_restart_hftrack(void)
{
	CKMD_HFTRACKCTL &= ~CKMD_HFTRACKCTL_EN;
	CKMD_HFTRACKCTL |= CKMD_HFTRACKCTL_EN;
}

/** @brief Set the HFOSC tracking loop reference frequency ratio.
 *
 * @param[in] ratio 26-bit ratio (`CKMD_HFTRACKCTL_RATIO_*`).
 */
void ckmd_set_hftrack_ratio(uint32_t ratio)
{
	uint32_t reg = CKMD_HFTRACKCTL & ~CKMD_HFTRACKCTL_RATIO_MASK;

	CKMD_HFTRACKCTL = reg | (ratio & CKMD_HFTRACKCTL_RATIO_MASK);
}

/** @brief Read the HFOSC tracking loop reference frequency ratio. */
uint32_t ckmd_get_hftrack_ratio(void)
{
	return (CKMD_HFTRACKCTL & CKMD_HFTRACKCTL_RATIO_MASK) >>
	       CKMD_HFTRACKCTL_RATIO_SHIFT;
}

/* --- Low-frequency clocks and TDC ---------------------------------------- */

/** @brief Enable LFOSC with 150 nA bias to minimize RTN.
 *
 * Also clears @ref CKMD_LFINCCTL_PREVENTSTBY so the LFINC filter does not
 * block standby entry.
 */
void ckmd_start_lfosc(void)
{
	CKMD_TRIM1 |= CKMD_TRIM1_NABIAS_LFOSC;
	CKMD_LFOSCCTL = CKMD_LFOSCCTL_EN;
	CKMD_LFINCCTL &= ~CKMD_LFINCCTL_PREVENTSTBY;
}

/** @brief Enable the 32.768 kHz LFXT crystal oscillator. */
void ckmd_start_lfxt(void)
{
	CKMD_LFXTCTL = CKMD_LFXTCTL_EN;
}

/** @brief Select the pre- and main low-frequency clock sources.
 *
 * @param[in] src Bitwise OR of `CKMD_LFCLKSEL_PRE_*` and
 *                `CKMD_LFCLKSEL_MAIN_*`.
 */
void ckmd_select_lfclk(uint32_t src)
{
	CKMD_LFCLKSEL = src & (CKMD_LFCLKSEL_PRE_MASK |
			       CKMD_LFCLKSEL_MAIN_MASK);
}

/** @brief Seed the LFINC filter integral state.
 *
 * @param[in] lfinc_q16 LF clock period in Q16 microseconds (22-bit value).
 */
void ckmd_seed_lfinc(uint32_t lfinc_q16)
{
	uint32_t reg = CKMD_LFINCCTL & ~CKMD_LFINCCTL_INT_MASK;

	CKMD_LFINCCTL = reg | ((lfinc_q16 << CKMD_LFINCCTL_INT_SHIFT) &
			       CKMD_LFINCCTL_INT_MASK);
}

/** @brief Set and enable the LFINC override value (e.g. for LFXT / EXTLF).
 *
 * @param[in] lfinc_q16 LF clock period in Q16 microseconds (22-bit value).
 */
void ckmd_set_lfinc_override(uint32_t lfinc_q16)
{
	CKMD_LFINCOVR = (lfinc_q16 & CKMD_LFINCOVR_LFINC_MASK) |
			CKMD_LFINCOVR_OVERRIDE;
}

/** @brief Check whether the LFINC filter is settled and allows STANDBY.
 *
 * When LFOSC is selected as the main LF clock source, requires both
 * @ref CKMD_LFCLKSTAT_FLTSETTLED and @ref CKMD_INT_LFTICK (working around
 * the brief spurious FLTSETTLED pulse ~130 us after HFXT startup, provided
 * the caller clears @ref CKMD_INT_LFTICK on @ref CKMD_INT_AMPSETTLED).
 * Always returns true when LFOSC is not the selected main LF clock.
 *
 * @returns True if standby entry is safe with respect to LFINC settling.
 */
bool ckmd_is_lfinc_filter_settled(void)
{
	if ((CKMD_LFCLKSEL & CKMD_LFCLKSEL_MAIN_MASK) ==
	    CKMD_LFCLKSEL_MAIN_LFOSC) {
		bool settled = (CKMD_LFCLKSTAT & CKMD_LFCLKSTAT_FLTSETTLED) !=
			       0U;
		bool lftick = (CKMD_RIS & CKMD_INT_LFTICK) != 0U;

		return settled && lftick;
	}

	return true;
}

/** @brief Enable the low-frequency clock monitor. */
void ckmd_enable_lfmon(void)
{
	CKMD_LFMONCTL = CKMD_LFMONCTL_EN;
}

/** @brief Disable the low-frequency clock monitor. */
void ckmd_disable_lfmon(void)
{
	CKMD_LFMONCTL = 0U;
}

/** @brief Configure and start a TDC measurement using CLKSVT (96 MHz edges).
 *
 * Clears any pending @ref CKMD_INT_TDCDONE flag, starts a synchronous TDC
 * measurement for @p count trigger periods, and enables @ref CKMD_INT_TDCDONE.
 *
 * @param[in] trig_src Trigger source/polarity value for @ref CKMD_TDCTRIGSRC.
 * @param[in] count Number of stop-trigger periods to measure.
 */
void ckmd_tdc_start(uint32_t trig_src, uint16_t count)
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

/** @brief Restart a previously configured TDC measurement. */
void ckmd_tdc_restart(void)
{
	CKMD_TDCCTL = CKMD_TDCCTL_CMD_CLR_RESULT;
	CKMD_TDCCTL = CKMD_TDCCTL_CMD_RUN_SYNC_START;
	CKMD_IMSET = CKMD_INT_TDCDONE;
}

/** @brief Read the 32-bit TDC edge count result. */
uint32_t ckmd_tdc_get_result(void)
{
	return CKMD_TDCRESULT;
}

/* --- FCFG LFOSC accuracy characterization -------------------------------- */

/** @brief Get worst-case LFOSC frequency jump due to RTN in ppm. */
uint16_t ckmd_get_lfosc_rtn_ppm(void)
{
	uint32_t trim = CKMD_LFOSC_DEFAULT_TRIM;

	if (FCFG_APP_TRIMS_REVISION >= CKMD_FCFG_LFOSC_MIN_REV) {
		trim = (FCFG_MISC0 & FCFG_MISC0_LFOSC_PPM_RTN_MASK) >>
		       FCFG_MISC0_LFOSC_PPM_RTN_SHIFT;
	}

	return (uint16_t)(trim * 30U);
}

/** @brief Get worst-case LFOSC mid-range temperature coefficient (ppm/degC). */
uint16_t ckmd_get_lfosc_mid_temp_coeff_ppm_per_c(void)
{
	uint32_t trim = CKMD_LFOSC_DEFAULT_TRIM;

	if (FCFG_APP_TRIMS_REVISION >= CKMD_FCFG_LFOSC_MIN_REV) {
		trim = (FCFG_MISC0 & FCFG_MISC0_LFOSC_PPM_MID_MASK) >>
		       FCFG_MISC0_LFOSC_PPM_MID_SHIFT;
	}

	return (uint16_t)(trim * 13U);
}

/** @brief Get worst-case LFOSC extended temperature coefficient (ppm/degC). */
uint16_t ckmd_get_lfosc_ext_temp_coeff_ppm_per_c(void)
{
	uint32_t trim = CKMD_LFOSC_DEFAULT_TRIM;

	if (FCFG_APP_TRIMS_REVISION >= CKMD_FCFG_LFOSC_MIN_REV) {
		trim = (FCFG_MISC0 & FCFG_MISC0_LFOSC_PPM_EXT_MASK) >>
		       FCFG_MISC0_LFOSC_PPM_EXT_SHIFT;
	}

	return (uint16_t)(trim * 35U);
}

/* --- Watchdog timer ------------------------------------------------------ */

/** @brief Unlock write access to @ref CKMD_WDTCNT and @ref CKMD_WDTTEST.
 *
 * Waits until @ref CKMD_WDTLOCK reads 0 (unlocked) before returning.
 */
void ckmd_wdt_unlock(void)
{
	CKMD_WDTLOCK = CKMD_WATCHDOG_UNLOCK;

	while (CKMD_WDTLOCK != 0U) {
		continue;
	}
}

/** @brief Lock write access to the watchdog registers. */
void ckmd_wdt_lock(void)
{
	CKMD_WDTLOCK = 0U;
}

/** @brief Write the watchdog countdown value (starts/restarts and re-locks).
 *
 * The watchdog must be unlocked via @ref ckmd_wdt_unlock first. Writing 0
 * immediately triggers a watchdog system reset.
 *
 * @param[in] value Countdown value in 32.768 kHz LFTICK cycles.
 */
void ckmd_wdt_set_counter(uint32_t value)
{
	CKMD_WDTCNT = value;
}

/** @brief Read the current watchdog countdown register value. */
uint32_t ckmd_wdt_get_counter(void)
{
	return CKMD_WDTCNT;
}

/** @brief Configure whether the watchdog stalls when the CPU is debug-halted.
 *
 * The watchdog must be unlocked via @ref ckmd_wdt_unlock first.
 *
 * @param[in] stall_on_halt True to stall while halted by a debugger.
 */
void ckmd_wdt_set_debug_stall(bool stall_on_halt)
{
	CKMD_WDTTEST = stall_on_halt ? CKMD_WDTTEST_STALLEN : 0U;
}

/** @brief Unlock and reload the watchdog counter (automatically re-locks).
 *
 * @param[in] ticks Reload count in 32.768 kHz LFTICK cycles (non-zero).
 */
void ckmd_wdt_feed(uint32_t ticks)
{
	ckmd_wdt_unlock();
	CKMD_WDTCNT = ticks;
}

/**@}*/
