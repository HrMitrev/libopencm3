/** @defgroup lrfd_file LRFD peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Low-Power Radio Frequency Domain (LRFD)</b>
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
#include <libopencm3/cc23xx/ckmd.h>
#include <libopencm3/cc23xx/clkctl.h>
#include <libopencm3/cc23xx/fcfg.h>
#include <libopencm3/cc23xx/lrfd.h>
#include <libopencm3/cc23xx/systim.h>

/* TOPsm RAM size in 32-bit words (4 KiB) */
#define LRFD_TOPSM_RAM_WORDS		1024U
/* Start of PBE RAM in LRFDS2R sample address space (CC23x0R5) */
#define LRFD_S2R_PBERAM_START		2048U

/* FCFG trim revision thresholds & CC2340R5 errata (RCL-335) */
#define LRFD_TRIM_REV_FULL		4U
#define LRFD_TRIM_REV_DCOLDO_TC		8U
#define LRFD_TRIM_RSSI_ERR_LIMIT	(-4)
#define LRFD_TRIM_RSSI_ERR_CORR		5

/* Temperature trim scaling constants */
#define LRFD_TEMP_NOM			25
#define LRFD_TEMP_MIN			(-40)
#define LRFD_TEMP_MAX			125
#define LRFD_EXT1_TEMP_SHIFT		4U
#define LRFD_EXT0_TEMP_SHIFT		7
#define LRFD_ONE_THIRD_Q16		21845U
#define LRFD_RTRIM_MAX			12U
#define LRFD_DIVLDO_ADJ			10U
#define LRFD_TDCLDO_ADJ			10U
#define LRFD_DCOLDO_DEADBAND		10
#define LRFD_DCOLDO_SECOND_XOR		0x28U
#define LRFD_DCOLDO_SECOND_MAX		63U
#define LRFD_DCOLDO_FIRST_MIN		(-8)
#define LRFD_DIV_BY_NINE_Q24		1864135U

/* (FXTALINVH << 16) + FXTALINVL = round(2^67 / 48e6) */
#define LRFD_FXTALINVH			0x02CBD3F0U
#define LRFD_NUM_TX_TAPS		24U

static uint32_t lrfd_clk_mask;
static bool lrfd_rx_deallocated = true;

static int32_t sign_extend(uint32_t val, uint32_t bits)
{
	uint32_t shift = 32U - bits;

	return (int32_t)(val << shift) >> (int32_t)shift;
}

static uint32_t clz16(uint16_t val)
{
	uint32_t zeros = 0U;

	if (val >= 0x0100U) {
		val >>= 8U;
	} else {
		zeros += 8U;
	}
	if (val >= 0x0010U) {
		val >>= 4U;
	} else {
		zeros += 4U;
	}
	if (val >= 0x0004U) {
		val >>= 2U;
	} else {
		zeros += 2U;
	}
	if (val < 0x0002U) {
		zeros += 1U;
	}
	return zeros;
}

static void lrfd_apply_clk_state(void)
{
	if (lrfd_clk_mask != 0U) {
		CLKCTL_CLKENSET0 = CLKCTL_LRFD;
		while ((CLKCTL_CLKCFG0 & CLKCTL_LRFD) == 0U) {
		}
		LRFDDBELL_CLKCTL = lrfd_clk_mask & ~LRFDDBELL_CLKCTL_BRIDGE;
	} else if ((CLKCTL_CLKCFG0 & CLKCTL_LRFD) != 0U) {
		LRFDDBELL_CLKCTL = 0U;
		CLKCTL_CLKENCLR0 = CLKCTL_LRFD;
	}
}

/** @brief Enable one or more LRFD submodule clocks (and top-level CLKCTL).
 *
 * @param[in] mask Bitmask of @ref LRFDDBELL_CLKCTL_PBE etc.
 */
void lrfd_clock_enable(uint32_t mask)
{
	bool masked = cm_mask_interrupts(true);

	lrfd_clk_mask |= mask;
	lrfd_apply_clk_state();
	cm_mask_interrupts(masked);
}

/** @brief Disable one or more LRFD submodule clocks.
 *
 * @param[in] mask Bitmask of @ref LRFDDBELL_CLKCTL_PBE etc.
 */
void lrfd_clock_disable(uint32_t mask)
{
	bool masked = cm_mask_interrupts(true);

	lrfd_clk_mask &= ~mask;
	lrfd_apply_clk_state();
	cm_mask_interrupts(masked);
}

/** @brief Re-apply tracked LRFD clock enables after waking from standby. */
void lrfd_clock_reapply(void)
{
	bool masked = cm_mask_interrupts(true);

	lrfd_apply_clk_state();
	cm_mask_interrupts(masked);
}

/** @brief Copy a length-prefixed TOPsm microcode image into LRFD RAM.
 *
 * @param[in] ram_base Destination RAM base (@ref LRFD_PBERAM_BASE etc.).
 * @param[in] image    Pointer to image array (word[0] = word count).
 * @returns true on success, false if image length exceeds 4 KiB.
 */
bool lrfd_load_image(uint32_t ram_base, const uint32_t *image)
{
	uint32_t len;
	uint32_t i;

	if (image == NULL) {
		return true;
	}

	len = image[0];
	if (len > LRFD_TOPSM_RAM_WORDS) {
		return false;
	}

	for (i = 0U; i < len; i++) {
		MMIO32(ram_base + (i * 4U)) = image[i + 1U];
	}
	return true;
}

/** @brief Apply sparse 16-bit HW register writes relative to LRFDDBELL_BASE.
 *
 * Each entry packs `(offset16 << 16) | value16`.
 *
 * @param[in] pairs Array of packed offset/value words.
 * @param[in] count Number of entries in @p pairs.
 */
void lrfd_write_hw_sparse(const uint32_t *pairs, uint32_t count)
{
	uint32_t i;

	for (i = 0U; i < count; i++) {
		uint32_t entry = pairs[i];

		MMIO32(LRFDDBELL_BASE + (entry >> 16U)) = entry & 0xFFFFU;
	}
}

/** @brief Apply sparse 16-bit RAM writes relative to LRFD_PBERAM_BASE.
 *
 * Each entry packs `(offset16 << 16) | value16`.
 *
 * @param[in] pairs Array of packed offset/value words.
 * @param[in] count Number of entries in @p pairs.
 */
void lrfd_write_ram_sparse(const uint32_t *pairs, uint32_t count)
{
	uint32_t i;

	for (i = 0U; i < count; i++) {
		uint32_t entry = pairs[i];

		MMIO16(LRFD_PBERAM_BASE + (entry >> 16U)) =
			(uint16_t)(entry & 0xFFFFU);
	}
}

/** @brief Initialize and enable PBE, MCE (MDM), and RFE TOPsm cores. */
void lrfd_enable_tops(void)
{
	PBE_RAM_MSGBOX = 0U;

	LRFDPBE_INIT = LRFDPBE_INIT_MDMF | LRFDPBE_INIT_TOPSM;
	LRFDPBE_ENABLE = LRFDPBE_ENABLE_MDMF | LRFDPBE_ENABLE_TOPSM;

	LRFDMDM_INIT = LRFDMDM_INIT_TXRXFIFO | LRFDMDM_INIT_TOPSM;
	LRFDMDM_ENABLE = LRFDMDM_ENABLE_TXRXFIFO | LRFDMDM_ENABLE_TOPSM;

	LRFDRFE_INIT = LRFDRFE_INIT_TOPSM;
	LRFDRFE_ENABLE = LRFDRFE_ENABLE_TOPSM;
}

/** @brief Poll until PBE writes non-zero boot handshake to MSGBOX. */
void lrfd_wait_topsm_ready(void)
{
	while (PBE_RAM_MSGBOX == 0U) {
	}
}

/** @brief Power down and disable PBE, MCE (MDM), and RFE TOPsm cores. */
void lrfd_disable_tops(void)
{
	LRFDPBE_PDREQ = LRFDPBE_PDREQ_TOPSM;
	LRFDPBE_ENABLE = 0U;
	LRFDPBE_PDREQ = 0U;

	LRFDMDM_PDREQ = LRFDMDM_PDREQ_TOPSM;
	LRFDMDM_ENABLE = 0U;
	LRFDMDM_PDREQ = 0U;

	LRFDRFE_PDREQ = LRFDRFE_PDREQ_TOPSM;
	LRFDRFE_ENABLE = 0U;
	LRFDRFE_PDREQ = 0U;
}

/** @brief Enable the RF synthesizer reference bias (ATSTREF.BIAS).
 *
 * @returns true if bias was newly enabled (caller must wait 30 us),
 *          false if already enabled.
 */
bool lrfd_enable_synth_refsys(void)
{
	uint32_t reg32 = LRFDRFE32_ATSTREF;

	if ((reg32 & LRFDRFE32_ATSTREF_BIAS) == 0U) {
		LRFDRFE32_ATSTREF = reg32 | LRFDRFE32_ATSTREF_BIAS;
		return true;
	}
	return false;
}

/** @brief Disable the RF synthesizer reference bias (ATSTREF.BIAS). */
void lrfd_disable_synth_refsys(void)
{
	LRFDRFE32_ATSTREF &= ~LRFDRFE32_ATSTREF_BIAS;
}

/** @brief Route MCE sync-found event to SYSTIM channel 4 capture input. */
void lrfd_setup_sync_found_capture(void)
{
	LRFDMDM_SYSTIMEVTMUX0 = LRFDMDM_SYSTIMEVTMUX0_SYNCFOUND;
	LRFDDBELL_SYSTIMOEV = LRFDDBELL_SYSTIMOEV_SRC2_MCE0;
	SYSTIM_CHCFG(4U) |= SYSTIM_CHCFG_INP_RISE | SYSTIM_CHCFG_MODE_CAPT |
			    SYSTIM_CHCFG_REARM;
}

/* --- Factory trims & temperature compensation ---------------------------- */

static uint32_t ext1_temp_adjust(uint32_t temp_diff, uint32_t thr_fac,
				 uint32_t max_adj)
{
	switch (thr_fac) {
	case 1U:
		return ((temp_diff * max_adj) +
			(1U << (LRFD_EXT1_TEMP_SHIFT - 1U))) >>
		       LRFD_EXT1_TEMP_SHIFT;
	case 2U:
		return ((temp_diff * max_adj) +
			(1U << LRFD_EXT1_TEMP_SHIFT)) >>
		       (LRFD_EXT1_TEMP_SHIFT + 1U);
	case 3U:
		return ((temp_diff * max_adj * LRFD_ONE_THIRD_Q16) +
			(1U << (LRFD_EXT1_TEMP_SHIFT + 15U))) >>
		       (LRFD_EXT1_TEMP_SHIFT + 16U);
	default:
		return 0U;
	}
}

static int32_t ext0_temp_adjust(int32_t temp_c, int32_t tcomp, int32_t offset)
{
	return (((temp_c - LRFD_TEMP_NOM) * tcomp) >> LRFD_EXT0_TEMP_SHIFT) +
	       offset;
}

static void trim_dcoldo_temp(int32_t temp_c, uint8_t rev, uint32_t ext1)
{
	uint32_t reg32 = FCFG_RF_DCOLDO0;

	if (rev >= LRFD_TRIM_REV_DCOLDO_TC) {
		int32_t off_first = 0;
		int32_t off_second = 0;
		uint32_t second;
		int32_t first;

		if (temp_c >= (LRFD_TEMP_NOM + LRFD_DCOLDO_DEADBAND) ||
		    temp_c <= (LRFD_TEMP_NOM - LRFD_DCOLDO_DEADBAND)) {
			int32_t fmin = (int32_t)((ext1 >>
				FCFG_RF_EXT1_DCOLDO_FMIN_SHIFT) &
				FCFG_RF_EXT1_FIELD2_MASK);
			int32_t fmax = (int32_t)((ext1 >>
				FCFG_RF_EXT1_DCOLDO_FMAX_SHIFT) &
				FCFG_RF_EXT1_FIELD2_MASK);
			int32_t smin = (int32_t)((ext1 >>
				FCFG_RF_EXT1_DCOLDO_SMIN_SHIFT) &
				FCFG_RF_EXT1_FIELD2_MASK);
			int32_t smax = (int32_t)((ext1 >>
				FCFG_RF_EXT1_DCOLDO_SMAX_SHIFT) &
				FCFG_RF_EXT1_FIELD2_MASK);
			int32_t tdiff = LRFD_TEMP_NOM - temp_c;
			int32_t sat_first;
			int32_t sat_second;

			if (temp_c > LRFD_TEMP_NOM) {
				int32_t dt = (-tdiff) - LRFD_DCOLDO_DEADBAND;

				off_second = ((dt * 2 * smax) + 16) >> 5;
				off_first = ((dt * fmax) + 16) >> 5;
				sat_second = smax * 5;
				sat_first = (fmax * 5) >> 1;
			} else {
				int32_t dt = tdiff - LRFD_DCOLDO_DEADBAND;

				off_second = (int32_t)(((uint32_t)((dt * 2 *
					smin) + 9) * LRFD_DIV_BY_NINE_Q24) >>
					25U);
				off_first = (int32_t)(((uint32_t)((dt * fmin) +
					9) * LRFD_DIV_BY_NINE_Q24) >> 25U);
				sat_second = smin * 5;
				sat_first = (fmin * 5) >> 1;
			}

			if (off_second > sat_second) {
				off_second = sat_second;
			}
			if (off_second < 0) {
				off_second = 0;
			}
			if (off_first > sat_first) {
				off_first = sat_first;
			}
			if (off_first < 0) {
				off_first = 0;
			}
		}

		second = ((reg32 >> LRFDRFE_DCOLDO0_SECOND_SHIFT) &
			  LRFDRFE_DCOLDO0_SECOND_MASK) ^ LRFD_DCOLDO_SECOND_XOR;
		first = sign_extend((reg32 >> LRFDRFE_DCOLDO0_FIRST_SHIFT) &
				    LRFDRFE_DCOLDO0_FIRST_MASK, 4U);

		second += (uint32_t)off_second;
		if (second > LRFD_DCOLDO_SECOND_MAX) {
			second = LRFD_DCOLDO_SECOND_MAX;
		}
		first -= off_first;
		if (first < LRFD_DCOLDO_FIRST_MIN) {
			first = LRFD_DCOLDO_FIRST_MIN;
		}

		second ^= LRFD_DCOLDO_SECOND_XOR;
		reg32 &= ~((LRFDRFE_DCOLDO0_FIRST_MASK <<
			    LRFDRFE_DCOLDO0_FIRST_SHIFT) |
			   (LRFDRFE_DCOLDO0_SECOND_MASK <<
			    LRFDRFE_DCOLDO0_SECOND_SHIFT));
		reg32 |= (((uint32_t)first & LRFDRFE_DCOLDO0_FIRST_MASK) <<
			  LRFDRFE_DCOLDO0_FIRST_SHIFT) |
			 (second << LRFDRFE_DCOLDO0_SECOND_SHIFT);
	}

	LRFDRFE_DCOLDO0 |= reg32;
}

static void trim_bw_fields(const struct lrfd_sw_config *sw_cfg)
{
	uint8_t rev = FCFG_APP_TRIMS_REVISION;
	uint32_t bw = 0U;
	uint32_t bw_dither = 0U;

	if (rev >= LRFD_TRIM_REV_FULL && sw_cfg != NULL) {
		bw = sw_cfg->bw_index;
		bw_dither = sw_cfg->bw_index_dither;
	}

	LRFDRFE_IFADCQUANT |= FCFG_RF_IFADCQUANT(bw);
	LRFDRFE_IFADC0 |= FCFG_RF_IFADC0(bw);
	LRFDRFE_IFADC1 |= FCFG_RF_IFADC1(bw);
	LRFDRFE_IFADCLF |= FCFG_RF_IFADCLF(bw);

	if (rev >= LRFD_TRIM_REV_FULL) {
		LRFDRFE_IFAMPRFLDO |= FCFG_RF_IFAMPRFLDO_BW(bw);
		if (bw_dither != bw) {
			uint32_t reg32 = LRFDRFE_IFADC0;
			uint32_t dither_m = LRFDRFE_IFADC0_DITHER_MASK <<
					    LRFDRFE_IFADC0_DITHER_SHIFT;

			reg32 &= ~dither_m;
			reg32 |= (uint32_t)FCFG_RF_IFADC0(bw_dither) & dither_m;
			LRFDRFE_IFADC0 = reg32;
		}
	}
}

static void trim_temp_compensate(int32_t temp_c)
{
	uint8_t rev = FCFG_APP_TRIMS_REVISION;
	uint32_t ext1 = FCFG_RF_EXT_TRIM1;
	uint32_t ext0 = FCFG_RF_EXT_TRIM0;
	uint32_t div_off = 0U;
	uint32_t tdc_off = 0U;
	uint32_t rtrim_off = 0U;
	int32_t rssi_tcomp = 0;
	int32_t agc_val_off = 0;
	int32_t agc_hi_off = 0;
	int32_t agc_lo_off = 0;
	uint32_t vout;
	uint32_t rtrim;
	uint32_t min_rtrim;
	int32_t rssi_off;
	uint32_t reg32;
	bool fast_agc = (RFE_RAM_AGCINFO & RFE_RAM_AGCINFO_MODE_GEN) == 0U;

	if (rev >= LRFD_TRIM_REV_FULL) {
		uint32_t tthrl = (ext1 >> FCFG_RF_EXT1_TTHRL_SHIFT) &
				 FCFG_RF_EXT1_FIELD2_MASK;
		uint32_t tthrh = (ext1 >> FCFG_RF_EXT1_TTHRH_SHIFT) &
				 FCFG_RF_EXT1_FIELD2_MASK;
		int32_t thr_lo = LRFD_TEMP_MIN +
			(int32_t)(tthrl << LRFD_EXT1_TEMP_SHIFT);
		int32_t thr_hi = LRFD_TEMP_MAX -
			(int32_t)(tthrh << LRFD_EXT1_TEMP_SHIFT);

		if (temp_c < thr_lo) {
			uint32_t dt = (uint32_t)(thr_lo - temp_c);

			div_off = ext1_temp_adjust(dt, tthrl, LRFD_DIVLDO_ADJ *
				((ext1 >> FCFG_RF_EXT1_DIVLDO_MIN_SHIFT) &
				 FCFG_RF_EXT1_FIELD2_MASK));
			tdc_off = ext1_temp_adjust(dt, tthrl, LRFD_TDCLDO_ADJ *
				((ext1 >> FCFG_RF_EXT1_TDCLDO_MIN_SHIFT) &
				 FCFG_RF_EXT1_FIELD2_MASK));
			rtrim_off = ext1_temp_adjust(dt, tthrl,
				(ext1 >> FCFG_RF_EXT1_RTRIM_MIN_SHIFT) &
				FCFG_RF_EXT1_FIELD2_MASK);
		} else if (temp_c > thr_hi) {
			uint32_t dt = (uint32_t)(temp_c - thr_hi);

			div_off = ext1_temp_adjust(dt, tthrh, LRFD_DIVLDO_ADJ *
				((ext1 >> FCFG_RF_EXT1_DIVLDO_MAX_SHIFT) &
				 FCFG_RF_EXT1_FIELD2_MASK));
			tdc_off = ext1_temp_adjust(dt, tthrh, LRFD_TDCLDO_ADJ *
				((ext1 >> FCFG_RF_EXT1_TDCLDO_MAX_SHIFT) &
				 FCFG_RF_EXT1_FIELD2_MASK));
			rtrim_off = ext1_temp_adjust(dt, tthrh,
				(ext1 >> FCFG_RF_EXT1_RTRIM_MAX_SHIFT) &
				FCFG_RF_EXT1_FIELD2_MASK);
		}

		rssi_tcomp = ext0_temp_adjust(temp_c,
			sign_extend((ext0 >> FCFG_RF_EXT0_RSSI_TCOMP_SHIFT) &
				    FCFG_RF_EXT0_FIELD4_MASK, 4U), 0);

		if (fast_agc) {
			agc_val_off = ext0_temp_adjust(temp_c,
				sign_extend((ext0 >>
					FCFG_RF_EXT0_AGCTHR_TC_SHIFT) &
					FCFG_RF_EXT0_FIELD4_MASK, 4U),
				sign_extend((ext0 >>
					FCFG_RF_EXT0_AGCTHR_OFF_SHIFT) &
					FCFG_RF_EXT0_FIELD4_MASK, 4U));
			agc_hi_off = sign_extend((ext0 >>
				FCFG_RF_EXT0_HIGHGAIN_SHIFT) &
				FCFG_RF_EXT0_FIELD4_MASK, 4U);
			agc_lo_off = sign_extend((ext0 >>
				FCFG_RF_EXT0_LOWGAIN_SHIFT) &
				FCFG_RF_EXT0_FIELD4_MASK, 4U);
		} else {
			agc_val_off = ext0_temp_adjust(temp_c,
				sign_extend((ext0 >>
					FCFG_RF_EXT0_MAGN_TCOMP_SHIFT) &
					FCFG_RF_EXT0_FIELD4_MASK, 4U),
				sign_extend((ext0 >>
					FCFG_RF_EXT0_MAGN_OFF_SHIFT) &
					FCFG_RF_EXT0_FIELD4_MASK, 4U));
		}
	}

	trim_dcoldo_temp(temp_c, rev, ext1);

	/* DIVLDOF / DIVLDOI (MSB of 7-bit VOUTTRIM is inverted) */
	vout = (((uint32_t)FCFG_RF_DIVLDO >> LRFDRFE_LDO_VOUTTRIM_SHIFT) &
		LRFDRFE_LDO_VOUTTRIM_MASK) ^ 0x40U;
	vout += div_off;
	if (vout > LRFDRFE_LDO_VOUTTRIM_MASK) {
		vout = LRFDRFE_LDO_VOUTTRIM_MASK;
	}
	RFE_RAM_DIVLDOF |= (uint16_t)((vout ^ 0x40U) <<
				      LRFDRFE_LDO_VOUTTRIM_SHIFT);

	vout += RFE_RAM_DIVLDOIOFF;
	if (vout > LRFDRFE_LDO_VOUTTRIM_MASK) {
		vout = LRFDRFE_LDO_VOUTTRIM_MASK;
	}
	RFE_RAM_DIVLDOI |= (uint16_t)((vout ^ 0x40U) <<
				      LRFDRFE_LDO_VOUTTRIM_SHIFT);

	/* TDCLDO */
	vout = ((uint32_t)FCFG_RF_TDCLDO >> LRFDRFE_LDO_VOUTTRIM_SHIFT) &
	       LRFDRFE_LDO_VOUTTRIM_MASK;
	if (tdc_off > 0U) {
		vout ^= 0x40U;
		vout += tdc_off;
		if (vout > LRFDRFE_LDO_VOUTTRIM_MASK) {
			vout = LRFDRFE_LDO_VOUTTRIM_MASK;
		}
		vout ^= 0x40U;
	}
	LRFDRFE_TDCLDO |= vout << LRFDRFE_LDO_VOUTTRIM_SHIFT;

	/* DCO RTRIM */
	rtrim = ((uint32_t)FCFG_RF_DCO >> LRFDRFE_DCO_TAILRES_SHIFT) &
		LRFDRFE_DCO_TAILRES_MASK;
	if (rtrim < LRFD_RTRIM_MAX) {
		rtrim += rtrim_off + RFE_RAM_RTRIMOFF;
		if (rtrim > LRFD_RTRIM_MAX) {
			rtrim = LRFD_RTRIM_MAX;
		}
	}
	min_rtrim = RFE_RAM_RTRIMMIN;
	if (rtrim < min_rtrim) {
		rtrim = min_rtrim;
	}
	LRFDRFE_DCO |= rtrim << LRFDRFE_DCO_TAILRES_SHIFT;

	/* RSSI offset (with CC2340R5 RCL-335 rev-4 erratum correction) */
	rssi_off = (int32_t)(int8_t)FCFG_RF_RSSI_OFFSET;
	if (rev == LRFD_TRIM_REV_FULL && rssi_off <= LRFD_TRIM_RSSI_ERR_LIMIT) {
		rssi_off += LRFD_TRIM_RSSI_ERR_CORR;
	}
	rssi_off += rssi_tcomp + (int32_t)RFE_RAM_PHYRSSIOFFSET;
	LRFDRFE_RSSIOFFSET = (uint32_t)rssi_off;

	/* Fast AGC SPARE0 gain offsets */
	if (fast_agc) {
		reg32 = RFE_RAM_SPARE0SHADOW;

		if (agc_hi_off != 0 || agc_lo_off != 0) {
			int32_t lo = (int32_t)(reg32 & 0x0FU) + agc_lo_off;
			int32_t hi = (int32_t)((reg32 >> 4U) & 0x0FU) +
				     agc_hi_off;

			if (lo < 0) {
				lo = 0;
			} else if (lo > 15) {
				lo = 15;
			}
			if (hi < 0) {
				hi = 0;
			} else if (hi > 15) {
				hi = 15;
			}
			reg32 = (reg32 & ~0xFFU) | (uint32_t)lo |
				((uint32_t)hi << 4U);
		}
		LRFDRFE_SPARE0 = reg32;
	}

	/* AGC threshold / magnitude SPARE1 */
	reg32 = RFE_RAM_SPARE1SHADOW;
	if (agc_val_off != 0) {
		int32_t val = (int32_t)(reg32 & 0xFFU) + agc_val_off;

		if (val < 0) {
			val = 0;
		} else if (val > 255) {
			val = 255;
		}
		reg32 = (reg32 & ~0xFFU) | (uint32_t)val;
	}
	LRFDRFE_SPARE1 = reg32;
}

/** @brief Apply full FCFG radio trims after loading base register settings.
 *
 * Must be called after writing base + PHY register tables because factory trim
 * bitfields are ORed onto base settings.
 *
 * @param[in] sw_cfg Software PHY configuration (selects BW trim bank).
 * @param[in] temp_c Current die temperature in degrees C.
 */
void lrfd_apply_trim(const struct lrfd_sw_config *sw_cfg, int32_t temp_c)
{
	LRFDRFE_PA0 |= FCFG_RF_PA0;
	LRFDRFE_ATSTREFH |= FCFG_RF_ATSTREFH;
	LRFDRFE_LNA |= FCFG_RF_LNA;
	LRFDRFE_IFAMPRFLDO |= FCFG_RF_IFAMPRFLDO;
	LRFDRFE_IFADCALDO |= FCFG_RF_IFADCALDO;
	LRFDRFE_IFADCDLDO |= FCFG_RF_IFADCDLDO;
	LRFDMDM_DEMIQMC0 = FCFG_RF_DEMIQMC0;

	RFE_RAM_IFAMPRFLDO_DEF = (uint16_t)(LRFDRFE_IFAMPRFLDO &
					    (LRFDRFE_IFAMPRFLDO_TRIM_MASK <<
					     LRFDRFE_IFAMPRFLDO_TRIM_SHIFT));

	trim_bw_fields(sw_cfg);
	trim_temp_compensate(temp_c);
}

/** @brief Re-apply bandwidth- and temperature-dependent trims on PHY switch.
 *
 * @param[in] sw_cfg New software PHY configuration.
 * @param[in] temp_c Current die temperature in degrees C.
 */
void lrfd_update_trim(const struct lrfd_sw_config *sw_cfg, int32_t temp_c)
{
	LRFDRFE_IFADCQUANT &= ~LRFDRFE_IFADCQUANT_THR_MASK;
	LRFDRFE_IFADC0 &= ~(LRFDRFE_IFADC0_TRIM_MASK <<
			    LRFDRFE_IFADC0_TRIM_SHIFT);
	LRFDRFE_IFADC1 &= ~(LRFDRFE_IFADC1_TRIM_MASK <<
			    LRFDRFE_IFADC1_TRIM_SHIFT);
	LRFDRFE_IFADCLF = 0U;
	LRFDRFE_IFAMPRFLDO &= ~(LRFDRFE_IFAMPRFLDO_AAFCAP_MASK <<
				LRFDRFE_IFAMPRFLDO_AAFCAP_SHIFT);

	trim_bw_fields(sw_cfg);
	lrfd_set_temperature_trim(temp_c);
}

/** @brief Refresh temperature-dependent radio trims only.
 *
 * @param[in] temp_c Current die temperature in degrees C.
 */
void lrfd_set_temperature_trim(int32_t temp_c)
{
	uint16_t vout_m = (uint16_t)(LRFDRFE_LDO_VOUTTRIM_MASK <<
				     LRFDRFE_LDO_VOUTTRIM_SHIFT);

	RFE_RAM_DIVLDOF &= (uint16_t)~vout_m;
	RFE_RAM_DIVLDOI &= (uint16_t)~vout_m;
	LRFDRFE_TDCLDO &= ~(LRFDRFE_LDO_VOUTTRIM_MASK <<
			    LRFDRFE_LDO_VOUTTRIM_SHIFT);
	LRFDRFE_DCO &= ~(LRFDRFE_DCO_TAILRES_MASK <<
			 LRFDRFE_DCO_TAILRES_SHIFT);
	LRFDRFE_DCOLDO0 &= ~((LRFDRFE_DCOLDO0_SECOND_MASK <<
			      LRFDRFE_DCOLDO0_SECOND_SHIFT) |
			     (LRFDRFE_DCOLDO0_FIRST_MASK <<
			      LRFDRFE_DCOLDO0_FIRST_SHIFT));

	trim_temp_compensate(temp_c);
}

/* --- Synthesizer frequency & TX power programming ------------------------ */

static uint32_t scale_freq_hfxt(uint32_t freq)
{
	uint32_t ratio = (CKMD_HFTRACKCTL >> CKMD_HFTRACKCTL_RATIO_SHIFT) &
			 CKMD_HFTRACKCTL_RATIO_MASK;

	if (ratio != CKMD_HFTRACKCTL_RATIO_REF48M) {
		uint32_t ah = freq >> 16U;
		uint32_t al = freq & 0xFFFFU;
		uint32_t bh = ratio >> 16U;
		uint32_t bl = ratio & 0xFFFFU;

		freq = (((bl * ah) + (bh * al) + ((bl * al) >> 16U)) >> 6U) +
		       ((bh * ah) << 10U);
	}
	return freq;
}

static uint32_t find_pllm_base(uint32_t freq)
{
	uint32_t inv = LRFD_FXTALINVH;
	uint32_t base = (inv >> 16U) * (freq >> 16U);
	uint32_t tmp = ((inv >> 16U) * (freq & 0xFFFFU)) >> 1U;

	tmp += ((inv & 0xFFFFU) * (freq >> 16U)) >> 1U;
	tmp += (1U << 14U);
	tmp >>= 15U;
	base += tmp;
	return (base + 1U) >> 1U;
}

static uint32_t find_calm(uint32_t freq, uint32_t prediv)
{
	uint32_t inv = (LRFD_FXTALINVH >> 4U) * prediv;
	uint32_t calm;

	inv = (inv + (1U << 15U)) >> 16U;
	calm = inv * ((freq + (1U << 14U)) >> 15U);
	return (calm + (1U << 15U)) >> 16U;
}

static uint32_t find_foff(int32_t freq_off, uint32_t inv_synth)
{
	uint32_t abs_off;
	int32_t res;

	if (freq_off == 0) {
		return 0U;
	}

	abs_off = (freq_off < 0) ? (uint32_t)(-freq_off) : (uint32_t)freq_off;
	abs_off = (abs_off + (1U << 5U)) >> 6U;
	abs_off *= inv_synth;
	abs_off = (abs_off + (1U << 19U)) >> 20U;
	res = (freq_off < 0) ? -(int32_t)abs_off : (int32_t)abs_off;
	return (uint32_t)res & LRFDRFE_MOD1_FOFF_MASK;
}

static uint32_t find_log2_bde1(uint32_t demmisc3)
{
	if ((demmisc3 & LRFDMDM_DEMMISC3_BDE1M) != 0U) {
		return 0U;
	}
	return (demmisc3 >> LRFDMDM_DEMMISC3_BDE1N_SHIFT) &
	       LRFDMDM_DEMMISC3_BDE1N_MASK;
}

static uint32_t program_pq(uint32_t pllm_base)
{
	uint32_t baudpre = LRFDMDM_BAUDPRE;
	uint32_t rate = (LRFDMDM_BAUD << 5U) |
		((baudpre >> LRFDMDM_BAUDPRE_EXT_SHIFT) &
		 LRFDMDM_BAUDPRE_EXT_MASK);
	uint32_t pre = baudpre & LRFDMDM_BAUDPRE_PRE_MASK;
	uint32_t demmisc3 = LRFDMDM_DEMMISC3;
	uint32_t bde2 = demmisc3 & LRFDMDM_DEMMISC3_BDE2_MASK;
	uint32_t pdif = (demmisc3 >> LRFDMDM_DEMMISC3_PDIF_SHIFT) &
			LRFDMDM_DEMMISC3_PDIF_MASK;
	int32_t lshift_p = (int32_t)(find_log2_bde1(demmisc3) + pdif + 4U);
	uint32_t frac_p = rate * bde2;
	uint32_t frac_q;
	uint32_t num0_q;
	int32_t pllm_shift;
	uint32_t pllm_round;

	if (frac_p > 477218588U) {
		frac_p >>= 1U;
		lshift_p -= 1;
	}
	frac_p *= 9U;

	frac_q = ((pllm_base + 63U) >> 6U) * pre;
	num0_q = clz16((uint16_t)(frac_q >> 16U));
	pllm_shift = (int32_t)(6U + 4U - num0_q);

	if (pllm_shift <= 0) {
		int32_t lshift_q = -pllm_shift;

		pllm_round = pllm_base;
		frac_q = (pllm_base * pre) << (uint32_t)lshift_q;
		lshift_p += lshift_q;
	} else {
		uint32_t sh = (uint32_t)pllm_shift;

		pllm_round = (pllm_base + (1U << (sh - 1U))) >> sh;
		frac_q = pllm_round * pre;
		pllm_round <<= sh;
		lshift_p -= pllm_shift;
	}

	if (lshift_p >= 0) {
		frac_p <<= (uint32_t)lshift_p;
	} else {
		frac_p >>= (uint32_t)(-lshift_p);
	}

	LRFDMDM32_DEMFRAC1_0 = frac_p;
	LRFDMDM32_DEMFRAC3_2 = frac_q;
	return pllm_round;
}

static void program_cmixn(int32_t rx_if, uint32_t inv_synth)
{
	uint32_t abs_if = (rx_if < 0) ? (uint32_t)(-rx_if) : (uint32_t)rx_if;
	uint32_t cmix;
	uint32_t rshift;
	int32_t signed_cmix;

	abs_if = (abs_if + (1U << 5U)) >> 6U;
	cmix = abs_if * inv_synth;
	cmix = ((cmix + (1U << 3U)) >> 4U) * 9U;
	rshift = 22U - find_log2_bde1(LRFDMDM_DEMMISC3);
	cmix = (cmix + (1U << (rshift - 1U))) >> rshift;
	signed_cmix = (rx_if > 0) ? -(int32_t)cmix : (int32_t)cmix;
	cmix = (uint32_t)signed_cmix & LRFDMDM_DEMMISC0_CMIXN_MASK;
	LRFDMDM_DEMMISC0 = cmix;
	LRFDMDM_SPARE3 = cmix;
}

static void program_tx_shape(const struct lrfd_tx_shape *shape,
			     uint32_t dev_hz, uint32_t inv_synth_q51)
{
	uint8_t taps[LRFD_NUM_TX_TAPS];
	uint32_t f1;
	uint32_t f2;
	int32_t gain;
	uint32_t start;
	uint32_t i;
	uint32_t reg32;

	if (shape == NULL) {
		return;
	}

	f1 = ((dev_hz >> 12U) * inv_synth_q51) +
	     (((dev_hz & 0x0FFFU) * inv_synth_q51) >> 12U);
	f2 = ((((f1 >> 15U) * shape->scale) >> 1U) +
	      (((f1 & 0x7FFFU) * shape->scale) >> 16U) + (1U << 4U)) >> 5U;

	gain = (int32_t)(8U - clz16((uint16_t)(f2 >> 11U)));
	if (gain < 0) {
		gain = 0;
	}

	start = LRFD_NUM_TX_TAPS - shape->num_coeff;
	for (i = 0U; i < start; i++) {
		taps[i] = 0U;
	}
	for (i = 0U; i < shape->num_coeff; i++) {
		uint32_t sh = 19U + (uint32_t)gain;

		taps[start + i] = (uint8_t)(((f2 * shape->coeff[i]) +
					     (1U << (sh - 1U))) >> sh);
	}

	for (i = 0U; i < (LRFD_NUM_TX_TAPS / 4U); i++) {
		uint32_t w = ((uint32_t)taps[i * 4U]) |
			     ((uint32_t)taps[(i * 4U) + 1U] << 8U) |
			     ((uint32_t)taps[(i * 4U) + 2U] << 16U) |
			     ((uint32_t)taps[(i * 4U) + 3U] << 24U);

		LRFDRFE32_DTX(i) = w;
	}

	if (gain > 3) {
		gain = 3;
	}
	reg32 = LRFDRFE_MOD0;
	reg32 &= ~(LRFDRFE_MOD0_SHPGAIN_MASK << LRFDRFE_MOD0_SHPGAIN_SHIFT);
	reg32 |= (uint32_t)gain << LRFDRFE_MOD0_SHPGAIN_SHIFT;
	LRFDRFE_MOD0 = reg32;
}

/** @brief Program RF synthesizer, demodulator resampler, and TX GFSK filter.
 *
 * Must be called while TOPsm cores are disabled.
 *
 * @param[in] sw_cfg  Software PHY configuration.
 * @param[in] freq_hz Target RF channel frequency in Hz (e.g. 2402000000).
 * @param[in] tx      true if first radio operation is TX, false if RX.
 */
void lrfd_program_frequency(const struct lrfd_sw_config *sw_cfg,
			    uint32_t freq_hz, bool tx)
{
	uint32_t synth_freq;
	uint32_t synth_comp;
	uint32_t freq_q16;
	uint32_t reg32;
	uint32_t crs_div;
	uint32_t mid_div;
	uint32_t calm_crs;
	uint32_t calm_mid;
	uint32_t pllm_base;
	uint32_t pllm_comp;
	uint32_t inv_synth;

	if (tx) {
		synth_freq = freq_hz - (uint32_t)sw_cfg->tx_freq_offset;
	} else {
		synth_freq = freq_hz - (uint32_t)sw_cfg->rx_freq_offset -
			     (uint32_t)sw_cfg->rx_int_freq;
	}

	synth_comp = scale_freq_hfxt(synth_freq);
	freq_q16 = (synth_freq + (1U << 15U)) >> 16U;

	/* Start RFE HW divider for 2^47 / synth_freq */
	LRFDRFE32_DIVIDEND = 1U << 31U;
	LRFDRFE32_DIVISOR = freq_q16;
	RFE_RAM_K5 = (uint16_t)freq_q16;

	reg32 = LRFDRFE32_PRE3_PRE2;
	crs_div = (reg32 >> LRFDRFE32_PRE3_PRE2_CRSCALDIV_SHIFT) &
		  LRFDRFE32_PRE3_PRE2_CRSCALDIV_MASK;
	mid_div = (reg32 >> LRFDRFE32_PRE3_PRE2_MIDCALDIV_SHIFT) &
		  LRFDRFE32_PRE3_PRE2_MIDCALDIV_MASK;
	calm_crs = find_calm(synth_freq, crs_div);
	calm_mid = (crs_div == mid_div) ? calm_crs :
					  find_calm(synth_freq, mid_div);
	LRFDRFE32_CALMMID_CRS = calm_crs |
				(calm_mid << LRFDRFE32_CALMMID_CRS_MID_SHIFT);

	reg32 = LRFDRFE32_PRE1_PRE0;
	pllm_base = program_pq(find_pllm_base(synth_freq));
	pllm_comp = (synth_comp == synth_freq) ? pllm_base :
						 find_pllm_base(synth_comp);

	LRFDRFE32_PLLM0 = (pllm_comp *
			   ((reg32 >> LRFDRFE32_PRE1_PRE0_PLLDIV0_SHIFT) &
			    LRFDRFE32_PRE1_PRE0_PLLDIV_MASK)) <<
			  LRFDRFE32_PLLM_SHIFT;
	LRFDRFE32_PLLM1 = (pllm_comp *
			   ((reg32 >> LRFDRFE32_PRE1_PRE0_PLLDIV1_SHIFT) &
			    LRFDRFE32_PRE1_PRE0_PLLDIV_MASK)) <<
			  LRFDRFE32_PLLM_SHIFT;

	while ((LRFDRFE_DIVSTA & LRFDRFE_DIVSTA_BUSY) != 0U) {
	}
	inv_synth = LRFDRFE32_QUOTIENT;

	RFE_RAM_RXIF = (uint16_t)find_foff(sw_cfg->rx_freq_offset, inv_synth);
	RFE_RAM_TXIF = (uint16_t)find_foff(sw_cfg->tx_freq_offset, inv_synth);
	program_cmixn(sw_cfg->rx_int_freq, inv_synth);
	program_tx_shape(sw_cfg->tx_shape, sw_cfg->mod_freq_dev,
			 inv_synth << 4U);
}

/** @brief Program temperature-compensated PA TX power into LRFDRFE_SPARE5.
 *
 * @param[in] pa_raw     16-bit PA table value (ib/gain/mode/bypass fields).
 * @param[in] temp_coeff Linear temperature coefficient (scaled by 1/256).
 * @param[in] temp_c     Current die temperature in degrees C.
 */
void lrfd_program_tx_power(uint16_t pa_raw, uint8_t temp_coeff, int32_t temp_c)
{
	uint32_t reg32 = pa_raw;

	if (temp_coeff != 0U) {
		int32_t ib = (int32_t)((reg32 >> LRFDRFE_PA0_IB_SHIFT) &
				       LRFDRFE_PA0_IB_MASK);

		ib += ((temp_c - LRFD_TEMP_NOM) * (int32_t)temp_coeff) / 256;
		if (ib < 1) {
			ib = 1;
		} else if (ib > (int32_t)LRFDRFE_PA0_IB_MASK) {
			ib = (int32_t)LRFDRFE_PA0_IB_MASK;
		}
		reg32 &= ~(LRFDRFE_PA0_IB_MASK << LRFDRFE_PA0_IB_SHIFT);
		reg32 |= (uint32_t)ib << LRFDRFE_PA0_IB_SHIFT;
	}

	LRFDRFE_SPARE5 = reg32;
}

/* --- RCL-367-safe BUFRAM FIFO operations --------------------------------- */

static void write_fifo_ptr(uint32_t val, uint32_t reg_addr)
{
	bool masked = cm_mask_interrupts(true);

	PBE_RAM_FIFOCMDADD = LRFDPBE_O_FSTAT_WORD;
	(void)PBE_RAM_FIFOCMDADD;
	(void)PBE_RAM_FIFOCMDADD;
	MMIO32(reg_addr) = val;
	PBE_RAM_FIFOCMDADD = LRFDPBE_O_FCMD_WORD;
	cm_mask_interrupts(masked);
}

/** @brief Reset and configure the PBE TX FIFO (call only when PBE is idle).
 *
 * @returns TX FIFO capacity in bytes.
 */
uint32_t lrfd_prepare_tx_fifo(void)
{
	uint32_t reg32;

	LRFDPBE_FCMD = LRFDPBE_FCMD_TX_RESET;
	reg32 = LRFDPBE_FCFG0;
	reg32 &= ~LRFDPBE_FCFG0_TXADEAL;
	reg32 |= LRFDPBE_FCFG0_TXACOM;
	LRFDPBE_FCFG0 = reg32;
	return LRFDPBE_TXFWRITABLE;
}

/** @brief Reset and configure the PBE RX FIFO (call only when PBE is idle).
 *
 * Sets RXFSRP = 0 (0 effective space); caller must call
 * @ref lrfd_rx_fifo_set_eff_size before starting RX.
 *
 * @returns RX FIFO capacity in bytes.
 */
uint32_t lrfd_prepare_rx_fifo(void)
{
	uint32_t sz;

	LRFDPBE_FCMD = LRFDPBE_FCMD_RX_RESET;
	LRFDPBE_FCFG0 &= ~(LRFDPBE_FCFG0_RXADEAL | LRFDPBE_FCFG0_RXACOM);
	sz = LRFDPBE_RXFWRITABLE;
	LRFDPBE_RXFSRP = 0U;
	lrfd_rx_deallocated = false;
	return sz;
}

/** @brief Return writable bytes currently available in the TX FIFO.
 *
 * @returns Number of writable bytes in the PBE TX FIFO.
 */
uint32_t lrfd_tx_fifo_writable(void)
{
	return LRFDPBE_TXFWRITABLE;
}

/** @brief Return committed readable bytes currently in the RX FIFO.
 *
 * @returns Number of readable bytes in the PBE RX FIFO.
 */
uint32_t lrfd_rx_fifo_readable(void)
{
	return LRFDPBE_RXFREADABLE;
}

/** @brief Write 32-bit words to the TX FIFO using unwrapped aperture + RCL-367.
 *
 * @param[in] words     Aligned source words.
 * @param[in] num_words Number of 32-bit words to write.
 */
void lrfd_tx_fifo_write(const uint32_t *words, uint32_t num_words)
{
	uint32_t start = (LRFDPBE_FCFG1 & LRFDPBE_FCFG_STRT_MASK) << 2U;
	uint32_t wp = LRFDPBE_TXFWP & ~3U;
	uint32_t base = LRFD_TXF_UNWRAPPED_BASE + start + wp;
	uint32_t sz = (LRFDPBE_FCFG2 & LRFDPBE_FCFG_SIZE_MASK) << 2U;
	uint32_t idx;
	uint32_t i;

	for (i = 0U; i < num_words; i++) {
		MMIO32(base + (i * 4U)) = words[i];
	}

	idx = wp + (num_words * 4U);
	if (idx >= sz) {
		idx -= sz;
	}
	write_fifo_ptr(idx, LRFDPBE_BASE + LRFDPBE_TXFWP_OFFSET);
}

/** @brief Return byte address in unwrapped TX FIFO relative to current TXFWP.
 *
 * @param[in] offset Signed byte offset from current TXFWP.
 * @returns Volatile byte pointer into @ref LRFD_TXF_UNWRAPPED_BASE.
 */
volatile uint8_t *lrfd_tx_fifo_wr_addr(int32_t offset)
{
	uint32_t start = (LRFDPBE_FCFG1 & LRFDPBE_FCFG_STRT_MASK) << 2U;
	int32_t idx = (int32_t)LRFDPBE_TXFWP + offset;

	return &MMIO8(LRFD_TXF_UNWRAPPED_BASE + start + (uint32_t)idx);
}

/** @brief Advance TXFRP without advancing TXFSRP (for peripheral retransmit).
 *
 * @param[in] num_words Number of 32-bit words to skip.
 */
void lrfd_tx_fifo_skip(uint32_t num_words)
{
	uint32_t idx = LRFDPBE_TXFRP + (num_words * 4U);
	uint32_t sz = (LRFDPBE_FCFG2 & LRFDPBE_FCFG_SIZE_MASK) << 2U;

	if (idx >= sz) {
		idx -= sz;
	}
	write_fifo_ptr(idx, LRFDPBE_BASE + LRFDPBE_TXFRP_OFFSET);
}

/** @brief Rewind TX FIFO read pointer to shadow pointer (PBE must be idle). */
void lrfd_tx_fifo_retry(void)
{
	LRFDPBE_FCMD = LRFDPBE_FCMD_TX_RETRY;
}

/** @brief Peek a 32-bit word from the RX FIFO without advancing RXFRP.
 *
 * @param[in] offset Byte offset from current RXFRP.
 * @returns 32-bit word from BUFRAM RX FIFO.
 */
uint32_t lrfd_rx_fifo_peek(int32_t offset)
{
	uint32_t start = (LRFDPBE_FCFG3 & LRFDPBE_FCFG_STRT_MASK) << 2U;
	uint32_t sz = (LRFDPBE_FCFG4 & LRFDPBE_FCFG_SIZE_MASK) << 2U;
	uint32_t idx = (uint32_t)((int32_t)LRFDPBE_RXFRP + offset);

	if (idx >= sz) {
		idx -= sz;
	}
	return MMIO32(LRFD_BUFRAM_BASE + start + idx);
}

/** @brief Read 32-bit words from the RX FIFO via unwrapped aperture + RCL-367.
 *
 * @param[out] words     Aligned destination buffer.
 * @param[in]  num_words Number of 32-bit words to read.
 */
void lrfd_rx_fifo_read(uint32_t *words, uint32_t num_words)
{
	uint32_t start = (LRFDPBE_FCFG3 & LRFDPBE_FCFG_STRT_MASK) << 2U;
	uint32_t rp = LRFDPBE_RXFRP & ~3U;
	uint32_t base = LRFD_RXF_UNWRAPPED_BASE + start + rp;
	uint32_t sz = (LRFDPBE_FCFG4 & LRFDPBE_FCFG_SIZE_MASK) << 2U;
	uint32_t idx;
	uint32_t i;

	for (i = 0U; i < num_words; i++) {
		words[i] = MMIO32(base + (i * 4U));
	}

	idx = rp + (num_words * 4U);
	if (idx >= sz) {
		idx -= sz;
	}
	write_fifo_ptr(idx, LRFDPBE_BASE + LRFDPBE_RXFRP_OFFSET);
	lrfd_rx_deallocated = false;
}

/** @brief Set effective RX FIFO writable limit via RXFSRP (RCL-367 safe).
 *
 * @param[in] max_bytes Available software receive buffer space in bytes.
 */
void lrfd_rx_fifo_set_eff_size(uint32_t max_bytes)
{
	uint32_t sz = (LRFDPBE_FCFG4 & LRFDPBE_FCFG_SIZE_MASK) << 2U;

	if (max_bytes >= sz) {
		if (!lrfd_rx_deallocated) {
			write_fifo_ptr(LRFDPBE_RXFRP,
				       LRFDPBE_BASE + LRFDPBE_RXFSRP_OFFSET);
			lrfd_rx_deallocated = true;
		}
	} else {
		uint32_t new_srp;

		if (max_bytes == 0U) {
			max_bytes = 1U;
		}
		new_srp = LRFDPBE_RXFRP + max_bytes;
		if (new_srp >= sz) {
			new_srp -= sz;
		}
		if (LRFDPBE_RXFSRP != new_srp) {
			write_fifo_ptr(new_srp,
				       LRFDPBE_BASE + LRFDPBE_RXFSRP_OFFSET);
			lrfd_rx_deallocated = false;
		}
	}
}

/* --- RF ADC noise capture (for hardware RNG seeding) --------------------- */

/** @brief Capture internal RF ADC thermal noise words via RFE TOPsm + S2R.
 *
 * Captures @p num_words 32-bit samples into @ref LRFD_PBERAM_BASE, copies them
 * to @p out_words, zeroes PBE RAM, and powers down RFE/S2R/MDM. Because S2R
 * overwrites PBE RAM, the caller must reload the PBE image afterwards.
 *
 * @param[out] out_words Destination buffer of at least @p num_words words.
 * @param[in]  num_words Number of 32-bit noise words (1..1024).
 * @param[in]  rfe_image RFE TOPsm microcode image (@ref lrfd_rfe_binary_ble5).
 * @param[in]  hw_pairs  ADC-noise sparse HW register pairs.
 * @param[in]  hw_count  Number of entries in @p hw_pairs.
 * @param[in]  ram_pairs ADC-noise sparse RAM pairs.
 * @param[in]  ram_count Number of entries in @p ram_pairs.
 * @param[in]  temp_c    Current die temperature in degrees C.
 * @returns true on success, false on invalid arguments.
 */
bool lrfd_capture_adc_noise(uint32_t *out_words, uint32_t num_words,
			    const uint32_t *rfe_image,
			    const uint32_t *hw_pairs, uint32_t hw_count,
			    const uint32_t *ram_pairs, uint32_t ram_count,
			    int32_t temp_c)
{
	static const struct lrfd_sw_config sw_adc_noise = {
		.rx_int_freq = 0,
		.rx_freq_offset = 0,
		.tx_freq_offset = 0,
		.mod_freq_dev = 0U,
		.tx_shape = NULL,
		.bw_index = 1U,
		.bw_index_dither = 1U,
	};
	uint32_t t0;
	uint32_t i;

	if (out_words == NULL || num_words == 0U ||
	    num_words > LRFD_TOPSM_RAM_WORDS) {
		return false;
	}

	CKMD_HFXTCTL |= CKMD_HFXTCTL_HPBUFEN;
	lrfd_clock_enable(LRFD_CLK_RADIO_MASK | LRFDDBELL_CLKCTL_S2R);

	if (!lrfd_load_image(LRFD_RFERAM_BASE, rfe_image)) {
		lrfd_clock_disable(LRFDDBELL_CLKCTL_S2R);
		return false;
	}

	lrfd_write_hw_sparse(hw_pairs, hw_count);
	lrfd_write_ram_sparse(ram_pairs, ram_count);
	LRFDRFE_RSSI = LRFD_RSSI_INVALID;
	RFE_RAM_GRANTPIN = RFE_RAM_GRANTPIN_DIS;
	lrfd_apply_trim(&sw_adc_noise, temp_c);

	/* Enable synth refsys and wait >= 30 us */
	if (lrfd_enable_synth_refsys()) {
		t0 = systim_get_time_250ns();
		while ((uint32_t)(systim_get_time_250ns() - t0) <
		       LRFD_REFSYS_SETTLE_TICKS) {
		}
	}

	/* Precomputed 2440 MHz synth parameters */
	RFE_RAM_K5 = 0x9160U;
	LRFDRFE32_CALMMID_CRS = 0x098604C4U;
	LRFDRFE32_PLLM0 = 0x130E0000U;
	LRFDRFE32_PLLM1 = 0x163B0000U;
	RFE_RAM_RXIF = 0U;

	/* Boot RFE TOPsm and calibrate PLL */
	LRFDRFE_MSGBOX = 0U;
	LRFDRFE_INIT = LRFDRFE_INIT_TOPSM;
	LRFDRFE_ENABLE = LRFDRFE_ENABLE_TOPSM;
	while (LRFDRFE_MSGBOX != LRFDRFE_MSGBOX_BOOT_DONE) {
	}

	LRFDRFE_MSGBOX = 0U;
	LRFDDBELL_ICLR0 = LRFD_IRQ_RFEDONE;
	LRFDPBE_RFEAPI = LRFDPBE_RFEAPI_CAL;

	/* Configure S2R one-shot capture into PBE RAM */
	LRFDMDM_ADCDIGCONF = LRFDMDM_ADCDIGCONF_Q | LRFDMDM_ADCDIGCONF_I;
	LRFDS2R_CFG = LRFDS2R_CFG_SEL_ADCDIG | LRFDS2R_CFG_CTL_EN;
	LRFDS2R_START = LRFD_S2R_PBERAM_START;
	LRFDS2R_STOP = LRFD_S2R_PBERAM_START + num_words - 1U;

	/* Wait for PLL calibration done */
	while ((LRFDDBELL_RIS0 & LRFD_IRQ_RFEDONE) == 0U) {
	}
	LRFDDBELL_ICLR0 = LRFD_IRQ_RFEDONE;

	/* Start RX, mute LNA and mixer LO dividers for pure internal noise */
	LRFDRFE_MSGBOX = 0U;
	LRFDPBE_RFEAPI = LRFDPBE_RFEAPI_RX;
	while ((LRFDMDM_RFECMDIN & LRFDMDM_RFECMDIN_RX_ACTIVE) == 0U) {
	}
	LRFDRFE_LNA &= ~LRFDRFE_LNA_EN;
	LRFDRFE_DIVCTL &= ~(LRFDRFE_DIVCTL_RXPH90DIV |
			    LRFDRFE_DIVCTL_RXPH0DIV);

	/* Enable digital ADC and trigger one-shot S2R capture */
	LRFDMDM_INIT = LRFDMDM_INIT_ADCDIG;
	LRFDMDM_ENABLE = LRFDMDM_ENABLE_ADCDIG;
	LRFDS2R_TRIG = LRFDS2R_TRIG_ARM;

	/* Wait for S2R completion (~num_words / 3 ticks + final poll) */
	t0 = systim_get_time_250ns();
	while ((uint32_t)(systim_get_time_250ns() - t0) < (num_words / 3U)) {
	}
	while ((LRFDS2R_STAT & LRFDS2R_STAT_RUNNING) != 0U) {
	}

	/* Power down RFE, S2R, MDM, and synth refsys */
	LRFDRFE_MSGBOX = 0U;
	LRFDPBE_RFEAPI = LRFDPBE_RFEAPI_STOP;
	while (LRFDPBE_RFEMSGBOX == 0U) {
	}
	LRFDRFE_MSGBOX = 0U;
	LRFDPBE_RFEAPI = LRFDPBE_RFEAPI_PWRDOWN;
	while (LRFDPBE_RFEMSGBOX == 0U) {
	}

	LRFDS2R_CFG = 0U;
	LRFDMDM_INIT = LRFDMDM_INIT_ALL;
	LRFDMDM_ENABLE = 0U;
	LRFDRFE_PDREQ = LRFDRFE_PDREQ_TOPSM;
	LRFDRFE_ENABLE = 0U;
	LRFDRFE_PDREQ = 0U;
	lrfd_disable_synth_refsys();

	/* Read captured samples and wipe PBE RAM */
	for (i = 0U; i < num_words; i++) {
		out_words[i] = MMIO32(LRFD_PBERAM_BASE + (i * 4U));
		MMIO32(LRFD_PBERAM_BASE + (i * 4U)) = 0U;
	}

	lrfd_clock_disable(LRFDDBELL_CLKCTL_S2R);
	return true;
}

/**@}*/
