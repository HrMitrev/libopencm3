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

#include <libopencm3/cc23xx/lrfd.h>
#include <libopencm3/cc23xx/ckmd.h>
#include <libopencm3/cc23xx/clkctl.h>
#include <libopencm3/cc23xx/fcfg.h>
#include <libopencm3/cc23xx/systim.h>
#include <libopencm3/cm3/cortex.h>

/* --- Internal constants -------------------------------------------------- */

/* 48 MHz reference crystal inverse: round(2^51 / 48e6) */
#define LRFD_FXTAL_INV_H			0x02CBD3F0U

/* TX shaping filter tap count (6 * 32-bit DTX registers = 24 bytes) */
#define LRFD_TX_SHAPE_TAPS			24U

/* Fractional resampler constants */
#define LRFD_FRAC_P_FACTOR			9U
#define LRFD_FRAC_P_SHIFT			4U
#define LRFD_FRAC_Q_MAGN_SHIFT			6U
#define LRFD_FRAC_EXTRA_BITS			4U

/* FCFG trim constants (CC23x0R5) */
#define LRFD_TRIM_REV_FULL_FEATURES		4U
#define LRFD_TRIM_REV_RSSI_ERRATA		4U
#define LRFD_TRIM_REV_DCOLDO_TCOMP		8U
#define LRFD_TRIM_RSSI_ERRATA_LIMIT		(-4)
#define LRFD_TRIM_RSSI_ERRATA_CORR		5

#define LRFD_TEMP_NOM_C				25
#define LRFD_TEMP_MIN_C				(-40)
#define LRFD_TEMP_MAX_C				125
#define LRFD_EXT1_TEMP_SCALE_EXP		4U
#define LRFD_ONE_THIRD_MANTISSA			21845U
#define LRFD_ONE_THIRD_NEG_EXP			16U
#define LRFD_DIVLDO_TEMP_ADJ_FACTOR		10U
#define LRFD_TDCLDO_TEMP_ADJ_FACTOR		10U
#define LRFD_RTRIM_TEMP_ADJ_FACTOR		1U
#define LRFD_RTRIM_MAX_DEFAULT			12U
#define LRFD_VOUTTRIM_MAX			0x7FU

#define LRFD_DCOLDO_DEADBAND_C			10
#define LRFD_DCOLDO_SECOND_CODED_MASK		(BIT3 | BIT5)
#define LRFD_DCOLDO_SECOND_MAX			63U
#define LRFD_DCOLDO_FIRST_MIN			(-8)
#define LRFD_DIV_BY_NINE_Q24			1864135

#define LRFD_RFE_SPARE0_LOW_GAIN_MASK		0x000FU
#define LRFD_RFE_SPARE0_HIGH_GAIN_SHIFT		4U
#define LRFD_RFE_SPARE0_HIGH_GAIN_MASK		0x00F0U
#define LRFD_RFE_SPARE1_AGC_MASK		0x00FFU

#define LRFD_PA0_IB_MIN				1
#define LRFD_TXPOWER_TEMP_SCALE			256

/* Precomputed 2440 MHz synthesizer constants for RF-ADC noise capture */
#define LRFD_ADC_NOISE_K5			0x9160U
#define LRFD_ADC_NOISE_CALMMID_CALMCRS		0x098604C4U
#define LRFD_ADC_NOISE_PLLM0			0x130E0000U
#define LRFD_ADC_NOISE_PLLM1			0x163B0000U
/* Bounded poll timeout for synchronous ADC-noise hardware handshakes (ticks) */
#define LRFD_ADC_NOISE_TIMEOUT_TICKS		40000U

/* Settings stream region operation codes */
#define LRFD_REGOP_HW_CLEAR			0U
#define LRFD_REGOP_HW_WRITE_16			1U
#define LRFD_REGOP_HW_WRITE_32			2U
#define LRFD_REGOP_HW_WRITE_16_SPARSE		3U
#define LRFD_REGOP_SW_CLEAR			4U
#define LRFD_REGOP_SW_WRITE_16			5U
#define LRFD_REGOP_SW_WRITE_32			6U
#define LRFD_REGOP_SW_WRITE_16_SPARSE		7U
#define LRFD_REGOP_HW_WRITE_16_MASKED		11U

/* --- Internal state ------------------------------------------------------ */

static uint16_t lrfd_clk_dep_sets[LRFD_NUM_CLK_DEP];
static bool lrfd_rx_fifo_deallocated = true;

/* --- Internal helpers ---------------------------------------------------- */

static uint32_t lrfd_clz16(uint16_t value)
{
	uint32_t zeros = 0U;

	if (value >= 0x0100U) {
		value >>= 8U;
	} else {
		zeros += 8U;
	}
	if (value >= 0x0010U) {
		value >>= 4U;
	} else {
		zeros += 4U;
	}
	if (value >= 0x0004U) {
		value >>= 2U;
	} else {
		zeros += 2U;
	}
	if (value < 0x0002U) {
		zeros += 1U;
	}
	return zeros;
}

static int32_t lrfd_sign_extend4(uint32_t val)
{
	val &= 0x0FU;
	if ((val & 0x08U) != 0U) {
		return (int32_t)val - 16;
	}
	return (int32_t)val;
}

static int32_t lrfd_div_floor_pow2(int32_t val, uint32_t shift)
{
	int32_t divisor = (int32_t)(1U << shift);

	if (val >= 0) {
		return val / divisor;
	}
	return -(((-val) + divisor - 1) / divisor);
}

static void lrfd_write_fifo_ptr(uint32_t value, uintptr_t reg_addr)
{
	bool irq_masked = cm_mask_interrupts(true);

	/* Workaround (RCL-367): redirect PBE FIFO commands to FSTAT while
	 * updating pointer registers so PBE cannot race on FCMD.
	 */
	LRFD_PBE_RAM_FIFOCMDADD = (uint16_t)(LRFDPBE_FSTAT_OFFSET >> 2U);
	(void)LRFD_PBE_RAM_FIFOCMDADD;
	(void)LRFD_PBE_RAM_FIFOCMDADD;
	MMIO32(reg_addr) = value;
	LRFD_PBE_RAM_FIFOCMDADD = (uint16_t)(LRFDPBE_FCMD_OFFSET >> 2U);

	(void)cm_mask_interrupts(irq_masked);
}

static void lrfd_write_fifo_ptrs(uint32_t value, uintptr_t reg_addr0,
				 uintptr_t reg_addr1)
{
	bool irq_masked = cm_mask_interrupts(true);

	LRFD_PBE_RAM_FIFOCMDADD = (uint16_t)(LRFDPBE_FSTAT_OFFSET >> 2U);
	(void)LRFD_PBE_RAM_FIFOCMDADD;
	(void)LRFD_PBE_RAM_FIFOCMDADD;
	MMIO32(reg_addr0) = value;
	MMIO32(reg_addr1) = value;
	LRFD_PBE_RAM_FIFOCMDADD = (uint16_t)(LRFDPBE_FCMD_OFFSET >> 2U);

	(void)cm_mask_interrupts(irq_masked);
}

static uint32_t lrfd_tx_fifo_size_bytes(void)
{
	return (LRFDPBE_FCFG2 & LRFDPBE_FCFG2_TXSIZE_MASK) << 2U;
}

static uint32_t lrfd_rx_fifo_size_bytes(void)
{
	return (LRFDPBE_FCFG4 & LRFDPBE_FCFG4_RXSIZE_MASK) << 2U;
}

/* --- Clock dependency management ----------------------------------------- */

static void lrfd_apply_clock_dependencies_locked(void)
{
	uint16_t clkctl = 0U;
	uint32_t i;
	bool lrfd_clocked = clkctl_periph_clock_is_enabled(CLKCTL_LRFD);

	for (i = 0U; i < (uint32_t)LRFD_NUM_CLK_DEP; i++) {
		clkctl |= lrfd_clk_dep_sets[i];
	}

	if (lrfd_clocked) {
		LRFDDBELL_CLKCTL = (uint32_t)clkctl & ~LRFD_CLK_DEP_LRFD;
		if (clkctl == 0U) {
			clkctl_periph_clock_disable(CLKCTL_LRFD);
		}
	} else if (clkctl != 0U) {
		clkctl_periph_clock_enable(CLKCTL_LRFD);
		while (!clkctl_periph_clock_is_enabled(CLKCTL_LRFD)) {
			/* Wait for LRFD peripheral clock to settle */
		}
		LRFDDBELL_CLKCTL = (uint32_t)clkctl & ~LRFD_CLK_DEP_LRFD;
	}
}

/** @brief Set LRFD module clock dependencies for a dependency set.
 *
 * Safe to call from both task and interrupt contexts.
 *
 * @param[in] mask Bitmask of @ref lrfd_clkctl flags (or @ref LRFD_CLK_DEP_LRFD).
 * @param[in] dep_set_id Dependency set ID (@ref lrfd_clk_dep_set).
 */
void lrfd_set_clock_dependency(uint16_t mask, uint8_t dep_set_id)
{
	bool irq_masked = cm_mask_interrupts(true);

	if (dep_set_id < (uint8_t)LRFD_NUM_CLK_DEP) {
		lrfd_clk_dep_sets[dep_set_id] |= mask;
	}
	lrfd_apply_clock_dependencies_locked();
	(void)cm_mask_interrupts(irq_masked);
}

/** @brief Release LRFD module clock dependencies for a dependency set.
 *
 * Safe to call from both task and interrupt contexts.
 *
 * @param[in] mask Bitmask of @ref lrfd_clkctl flags (or @ref LRFD_CLK_DEP_LRFD).
 * @param[in] dep_set_id Dependency set ID (@ref lrfd_clk_dep_set).
 */
void lrfd_release_clock_dependency(uint16_t mask, uint8_t dep_set_id)
{
	bool irq_masked = cm_mask_interrupts(true);

	if (dep_set_id < (uint8_t)LRFD_NUM_CLK_DEP) {
		lrfd_clk_dep_sets[dep_set_id] &= (uint16_t)(~mask);
	}
	lrfd_apply_clock_dependencies_locked();
	(void)cm_mask_interrupts(irq_masked);
}

/** @brief Apply the union of all active LRFD clock dependency sets.
 *
 * Enables or disables CLKCTL.LRFD (waiting for CLKCTL_CLKCFG0 settle) and
 * writes LRFDDBELL.CLKCTL accordingly. Call after waking from standby if LRFD
 * clock registers lost state.
 */
void lrfd_apply_clock_dependencies(void)
{
	bool irq_masked = cm_mask_interrupts(true);

	lrfd_apply_clock_dependencies_locked();
	(void)cm_mask_interrupts(irq_masked);
}

/** @brief Enable all standard radio sub-module clocks in the RCL set. */
void lrfd_enable_radio_clocks(void)
{
	lrfd_set_clock_dependency((uint16_t)LRFDDBELL_CLKCTL_RADIO_ALL,
				  (uint8_t)LRFD_CLK_DEP_RCL);
}

/** @brief Release all standard radio sub-module clocks in the RCL set. */
void lrfd_disable_radio_clocks(void)
{
	lrfd_release_clock_dependency((uint16_t)LRFDDBELL_CLKCTL_RADIO_ALL,
				      (uint8_t)LRFD_CLK_DEP_RCL);
}

/* --- Doorbell interrupt management --------------------------------------- */

/** @brief Enable LRFD Doorbell interrupts on an IRQ line (0..2).
 *
 * @param[in] irq_line Doorbell IRQ line index (0, 1, or 2).
 * @param[in] mask Bitmask of @ref lrfd_int flags to enable.
 */
void lrfd_enable_interrupts(uint8_t irq_line, uint32_t mask)
{
	if (irq_line > 2U) {
		return;
	}
	LRFDDBELL_IMASK(irq_line) |= mask;
}

/** @brief Disable LRFD Doorbell interrupts on an IRQ line (0..2).
 *
 * @param[in] irq_line Doorbell IRQ line index (0, 1, or 2).
 * @param[in] mask Bitmask of @ref lrfd_int flags to disable.
 */
void lrfd_disable_interrupts(uint8_t irq_line, uint32_t mask)
{
	if (irq_line > 2U) {
		return;
	}
	LRFDDBELL_IMASK(irq_line) &= ~mask;
}

/** @brief Force LRFD Doorbell interrupts in software on an IRQ line (0..2).
 *
 * @param[in] irq_line Doorbell IRQ line index (0, 1, or 2).
 * @param[in] mask Bitmask of @ref lrfd_int flags to set.
 */
void lrfd_set_interrupts(uint8_t irq_line, uint32_t mask)
{
	if (irq_line > 2U) {
		return;
	}
	LRFDDBELL_ISET(irq_line) = mask;
}

/** @brief Clear LRFD Doorbell interrupt flags on an IRQ line (0..2).
 *
 * @param[in] irq_line Doorbell IRQ line index (0, 1, or 2).
 * @param[in] mask Bitmask of @ref lrfd_int flags to clear.
 */
void lrfd_clear_interrupts(uint8_t irq_line, uint32_t mask)
{
	if (irq_line > 2U) {
		return;
	}
	LRFDDBELL_ICLR(irq_line) = mask;
}

/** @brief Read LRFD Doorbell interrupt status (MIS or RIS) on an IRQ line.
 *
 * @param[in] irq_line Doorbell IRQ line index (0, 1, or 2).
 * @param[in] masked True for masked status (MIS), false for raw status (RIS).
 * @returns Active interrupt bitmask (@ref lrfd_int), or 0 if invalid line.
 */
uint32_t lrfd_get_interrupt_status(uint8_t irq_line, bool masked)
{
	if (irq_line > 2U) {
		return 0U;
	}
	if (masked) {
		return LRFDDBELL_MIS(irq_line);
	}
	return LRFDDBELL_RIS(irq_line);
}

/* --- TOPsm firmware image loading & settings parser ---------------------- */

/** @brief Load a length-prefixed TOPsm firmware image into LRFD RAM.
 *
 * Word 0 of @p image holds the payload length in 32-bit words; words
 * 1..length are copied into @p dest_ram_base. A NULL @p image is a no-op.
 *
 * @param[in] image Pointer to length-prefixed 32-bit image array (or NULL).
 * @param[in] dest_ram_base Target LRFD RAM base (PBERAM, MCERAM, or RFERAM).
 * @param[in] max_ram_bytes Size of target RAM in bytes (4096 bytes on CC23xx).
 * @returns LRFD_SETUP_OK on success, or LRFD_SETUP_ERR_IMAGE_LEN if too large.
 */
enum lrfd_setup_result lrfd_load_image(const uint32_t *image,
				       uint32_t dest_ram_base,
				       uint32_t max_ram_bytes)
{
	uint32_t word_len;
	uint32_t i;

	if (image == NULL) {
		return LRFD_SETUP_OK;
	}

	word_len = image[0];
	if (word_len > (max_ram_bytes / sizeof(uint32_t))) {
		return LRFD_SETUP_ERR_IMAGE_LEN;
	}

	for (i = 0U; i < word_len; i++) {
		MMIO32(dest_ram_base + (i * 4U)) = image[1U + i];
	}

	return LRFD_SETUP_OK;
}

/** @brief Load the bundled BLE 5 PBE, MCE, and RFE TOPsm firmware images.
 *
 * LRFD RAM clocks (PBERAM, MCERAM, RFERAM) must be enabled before calling.
 *
 * @returns LRFD_SETUP_OK on success, or error code if any image fails.
 */
enum lrfd_setup_result lrfd_load_ble5_images(void)
{
	enum lrfd_setup_result res;

	res = lrfd_load_image(lrfd_pbe_binary_ble5, LRFD_PBERAM_BASE,
			      LRFD_PBERAM_SIZE);
	if (res != LRFD_SETUP_OK) {
		return res;
	}
	res = lrfd_load_image(lrfd_mce_binary_ble5, LRFD_MCERAM_BASE,
			      LRFD_MCERAM_SIZE);
	if (res != LRFD_SETUP_OK) {
		return res;
	}
	return lrfd_load_image(lrfd_rfe_binary_ble5, LRFD_RFERAM_BASE,
			       LRFD_RFERAM_SIZE);
}

/** @brief Apply a SimpleLink-format LRFD register configuration segment.
 *
 * Parses a single segment header followed by HW/SW region write/clear/sparse/
 * masked records targeting LRFD peripheral registers (base LRFDDBELL_BASE)
 * and PBE RAM (base LRFD_PBERAM_BASE).
 *
 * @param[in] config Pointer to 32-bit configuration word stream (or NULL).
 * @param[in] phy_features Active PHY feature bitmask for conditional segments.
 * @param[in] include_base True to apply base (featureMask == 0) segments.
 * @returns LRFD_SETUP_OK on success or negative @ref lrfd_setup_result error.
 */
enum lrfd_setup_result lrfd_apply_settings(const uint32_t *config,
					   uint16_t phy_features,
					   bool include_base)
{
	uint32_t seg_hdr;
	uint32_t seg_len;
	uint16_t feat_mask;
	bool inv_mask;
	const uint32_t *cur;

	if (config == NULL) {
		return LRFD_SETUP_OK;
	}

	cur = config;
	seg_hdr = *cur++;
	seg_len = seg_hdr & 0x3FFFU;
	inv_mask = ((seg_hdr & BIT14) != 0U);
	feat_mask = (uint16_t)(seg_hdr >> 16U);

	if ((!inv_mask &&
	     (((feat_mask != 0U) && ((feat_mask & phy_features) == 0U)) ||
	      ((feat_mask == 0U) && !include_base))) ||
	    (inv_mask &&
	     (feat_mask != (uint16_t)(feat_mask & (uint16_t)(~phy_features))))) {
		return LRFD_SETUP_OK;
	}

	if ((seg_len == 0U) || (seg_len >= LRFD_MAX_REG_CONFIG_LEN)) {
		return LRFD_SETUP_ERR_CONFIG_LEN;
	}

	while (seg_len > 0U) {
		uint32_t reg_hdr = *cur++;
		uint32_t reg_len = (reg_hdr & 0x0FFFU) + 1U;
		uint32_t op = (reg_hdr >> 12U) & 0x0FU;
		uint32_t start_off = reg_hdr >> 16U;
		uintptr_t addr;
		uint32_t num_words;
		uint32_t i;

		seg_len--;

		if ((op >= LRFD_REGOP_SW_CLEAR) &&
		    (op != LRFD_REGOP_HW_WRITE_16_MASKED)) {
			addr = LRFD_PBERAM_BASE + start_off;
		} else {
			addr = LRFDDBELL_BASE + start_off;
		}

		switch (op) {
		case LRFD_REGOP_HW_CLEAR:
			if ((addr & 3U) != 0U) {
				return LRFD_SETUP_ERR_ADDR_ALIGN;
			}
			for (i = 0U; i < reg_len; i++) {
				MMIO32(addr + (i * 4U)) = 0U;
			}
			break;

		case LRFD_REGOP_SW_CLEAR:
			if ((addr & 1U) != 0U) {
				return LRFD_SETUP_ERR_ADDR_ALIGN;
			}
			for (i = 0U; i < reg_len; i++) {
				MMIO16(addr + (i * 2U)) = 0U;
			}
			break;

		case LRFD_REGOP_HW_WRITE_16:
			if ((addr & 3U) != 0U) {
				return LRFD_SETUP_ERR_ADDR_ALIGN;
			}
			num_words = (reg_len + 1U) / 2U;
			if (num_words > seg_len) {
				return LRFD_SETUP_ERR_ELEM_LEN;
			}
			for (i = 0U; i < (reg_len / 2U); i++) {
				uint32_t w = *cur++;

				MMIO32(addr) = w & 0xFFFFU;
				addr += 4U;
				MMIO32(addr) = w >> 16U;
				addr += 4U;
			}
			if ((reg_len & 1U) != 0U) {
				MMIO32(addr) = (*cur++) & 0xFFFFU;
			}
			seg_len -= num_words;
			break;

		case LRFD_REGOP_SW_WRITE_16:
			if ((addr & 1U) != 0U) {
				return LRFD_SETUP_ERR_ADDR_ALIGN;
			}
			num_words = (reg_len + 1U) / 2U;
			if (num_words > seg_len) {
				return LRFD_SETUP_ERR_ELEM_LEN;
			}
			for (i = 0U; i < (reg_len / 2U); i++) {
				uint32_t w = *cur++;

				MMIO16(addr) = (uint16_t)(w & 0xFFFFU);
				addr += 2U;
				MMIO16(addr) = (uint16_t)(w >> 16U);
				addr += 2U;
			}
			if ((reg_len & 1U) != 0U) {
				MMIO16(addr) = (uint16_t)((*cur++) & 0xFFFFU);
			}
			seg_len -= num_words;
			break;

		case LRFD_REGOP_HW_WRITE_32:
		case LRFD_REGOP_SW_WRITE_32:
			if ((addr & 3U) != 0U) {
				return LRFD_SETUP_ERR_ADDR_ALIGN;
			}
			if (reg_len > seg_len) {
				return LRFD_SETUP_ERR_ELEM_LEN;
			}
			for (i = 0U; i < reg_len; i++) {
				MMIO32(addr + (i * 4U)) = *cur++;
			}
			seg_len -= reg_len;
			break;

		case LRFD_REGOP_HW_WRITE_16_MASKED:
			if ((addr & 3U) != 0U) {
				return LRFD_SETUP_ERR_ADDR_ALIGN;
			}
			if (reg_len > seg_len) {
				return LRFD_SETUP_ERR_ELEM_LEN;
			}
			for (i = 0U; i < reg_len; i++) {
				uint32_t w = *cur++;
				uint32_t val = w & 0xFFFFU;
				uint32_t mask = w >> 16U;

				if (include_base) {
					MMIO32(addr + (i * 4U)) = val;
				} else {
					uint32_t old = MMIO32(addr + (i * 4U));

					MMIO32(addr + (i * 4U)) =
						(old & ~mask) | val;
				}
			}
			seg_len -= reg_len;
			break;

		case LRFD_REGOP_HW_WRITE_16_SPARSE:
			if ((addr & 3U) != 0U) {
				return LRFD_SETUP_ERR_ADDR_ALIGN;
			}
			if (reg_len > seg_len) {
				return LRFD_SETUP_ERR_ELEM_LEN;
			}
			for (i = 0U; i < reg_len; i++) {
				uint32_t w = *cur++;
				uint32_t off = w >> 16U;
				uint16_t val = (uint16_t)(w & 0xFFFFU);

				if ((off & 3U) == 0U) {
					MMIO32(addr + off) = val;
				} else if ((off & 1U) == 0U) {
					MMIO16(addr + off) = val;
				} else {
					return LRFD_SETUP_ERR_ADDR_ALIGN;
				}
			}
			seg_len -= reg_len;
			break;

		case LRFD_REGOP_SW_WRITE_16_SPARSE:
			if ((addr & 3U) != 0U) {
				return LRFD_SETUP_ERR_ADDR_ALIGN;
			}
			if (reg_len > seg_len) {
				return LRFD_SETUP_ERR_ELEM_LEN;
			}
			for (i = 0U; i < reg_len; i++) {
				uint32_t w = *cur++;
				uint32_t off = w >> 16U;
				uint16_t val = (uint16_t)(w & 0xFFFFU);

				if ((off & 1U) != 0U) {
					return LRFD_SETUP_ERR_ADDR_ALIGN;
				}
				MMIO16(addr + off) = val;
			}
			seg_len -= reg_len;
			break;

		default:
			return LRFD_SETUP_ERR_ELEM_TYPE;
		}
	}

	return LRFD_SETUP_OK;
}

/** @brief Write an array of sparse 16-bit HW register pairs to LRFD registers.
 *
 * Each 32-bit element encodes @c (offset << 16) | value16 where @c offset is
 * relative to @ref LRFDDBELL_BASE.
 *
 * @param[in] pairs Pointer to packed (offset, value) entries (or NULL).
 * @param[in] count Number of entries in @p pairs.
 */
void lrfd_write_hw_sparse(const uint32_t *pairs, uint32_t count)
{
	uint32_t i;

	if (pairs == NULL) {
		return;
	}

	for (i = 0U; i < count; i++) {
		uint32_t w = pairs[i];
		uint32_t off = w >> 16U;
		uint16_t val = (uint16_t)(w & 0xFFFFU);

		if ((off & 3U) == 0U) {
			MMIO32(LRFDDBELL_BASE + off) = val;
		} else if ((off & 1U) == 0U) {
			MMIO16(LRFDDBELL_BASE + off) = val;
		}
	}
}

/** @brief Write an array of sparse 16-bit values to LRFD RAM (PBE/MCE/RFE).
 *
 * Each 32-bit element encodes @c (offset << 16) | value16 where @c offset is
 * relative to @ref LRFD_PBERAM_BASE.
 *
 * @param[in] pairs Pointer to packed (offset, value) entries (or NULL).
 * @param[in] count Number of entries in @p pairs.
 */
void lrfd_write_ram_sparse(const uint32_t *pairs, uint32_t count)
{
	uint32_t i;

	if (pairs == NULL) {
		return;
	}

	for (i = 0U; i < count; i++) {
		uint32_t w = pairs[i];
		uint32_t off = w >> 16U;
		uint16_t val = (uint16_t)(w & 0xFFFFU);

		if ((off & 1U) == 0U) {
			MMIO16(LRFD_PBERAM_BASE + off) = val;
		}
	}
}

/* --- TOPsm lifecycle & PBE commands -------------------------------------- */

/** @brief Initialize and enable the PBE, MCE (MDM), and RFE TOPsm engines.
 *
 * Clears PBE MSGBOX, configures PBE FIFOCMDADD to point to FCMD, invalidates
 * RSSI, disables coex grant, and boots all three TOPsm state machines.
 */
void lrfd_enable_topsm(void)
{
	LRFD_PBE_RAM_MSGBOX = 0U;
	LRFD_PBE_RAM_FIFOCMDADD = (uint16_t)(LRFDPBE_FCMD_OFFSET >> 2U);
	LRFDRFE_RSSI = (uint32_t)LRFD_RSSI_INVALID;
	LRFD_RFE_RAM_GRANTPIN = LRFD_RFE_RAM_GRANTPIN_CFG_DIS;

	LRFDPBE_INIT = LRFDPBE_INIT_MDMF | LRFDPBE_INIT_TOPSM;
	LRFDPBE_ENABLE = LRFDPBE_ENABLE_MDMF | LRFDPBE_ENABLE_TOPSM;

	LRFDMDM_INIT = LRFDMDM_INIT_TXRXFIFO | LRFDMDM_INIT_TOPSM;
	LRFDMDM_ENABLE = LRFDMDM_ENABLE_TXRXFIFO | LRFDMDM_ENABLE_TOPSM;

	LRFDRFE_INIT = LRFDRFE_INIT_TOPSM;
	LRFDRFE_ENABLE = LRFDRFE_ENABLE_TOPSM;
}

/** @brief Power down and disable the PBE, MCE (MDM), and RFE TOPsm engines. */
void lrfd_disable_topsm(void)
{
	LRFDPBE_PDREQ = LRFDPBE_PDREQ_TOPSMPDREQ;
	LRFDPBE_ENABLE = 0U;
	LRFDPBE_PDREQ = 0U;

	LRFDMDM_PDREQ = LRFDMDM_PDREQ_TOPSMPDREQ;
	LRFDMDM_ENABLE = 0U;
	LRFDMDM_PDREQ = 0U;

	LRFDRFE_PDREQ = LRFDRFE_PDREQ_TOPSMPDREQ;
	LRFDRFE_ENABLE = 0U;
	LRFDRFE_PDREQ = 0U;
}

/** @brief Spin until PBE finishes booting (PBE common RAM MSGBOX != 0). */
void lrfd_wait_topsm_ready(void)
{
	while (LRFD_PBE_RAM_MSGBOX == 0U) {
		/* Busy wait for PBE boot handshake */
	}
}

/** @brief Issue a PBE API operation opcode (LRFDPBE_API).
 *
 * @param[in] op Operation code (@ref lrfd_pbe_api).
 */
void lrfd_pbe_send_cmd(uint32_t op)
{
	LRFDPBE_API = op & LRFDPBE_API_OP_MASK;
}

/** @brief Send an immediate hard stop (OP_STOP) to the PBE. */
void lrfd_pbe_hard_stop(void)
{
	LRFDPBE_API = LRFDPBE_API_OP_STOP;
}

/** @brief Send a graceful end-of-packet stop (OP_EOPSTOP) to the PBE. */
void lrfd_pbe_graceful_stop(void)
{
	LRFDPBE_API = LRFDPBE_API_OP_EOPSTOP;
}

/** @brief Read the PBE common RAM ENDCAUSE status code.
 *
 * @returns End cause code (@ref lrfd_pbe_endcause).
 */
uint8_t lrfd_pbe_get_end_cause(void)
{
	return (uint8_t)(LRFD_PBE_RAM_ENDCAUSE & LRFD_PBE_ENDCAUSE_MASK);
}

/* --- Synthesizer, frequency, TX power, RSSI & FCFG trims ----------------- */

/** @brief Enable the RFE synthesizer reference bias (ATSTREF.BIAS).
 *
 * @returns True if bias was newly enabled (caller should wait at least
 *         @ref LRFD_REFSYS_SETTLE_US before starting synth), false if it was
 *         already enabled.
 */
bool lrfd_enable_synth_refsys(void)
{
	uint32_t atstref = LRFDRFE32_ATSTREF;

	if ((atstref & LRFDRFE32_ATSTREF_BIAS) == 0U) {
		LRFDRFE32_ATSTREF = atstref | LRFDRFE32_ATSTREF_BIAS;
		return true;
	}
	return false;
}

/** @brief Disable the RFE synthesizer reference bias (ATSTREF.BIAS). */
void lrfd_disable_synth_refsys(void)
{
	LRFDRFE32_ATSTREF &= ~LRFDRFE32_ATSTREF_BIAS;
}

static uint32_t lrfd_scale_freq_hfxt(uint32_t freq_hz)
{
	uint32_t ratio = CKMD_HFTRACKCTL & CKMD_HFTRACKCTL_RATIO_MASK;

	if (ratio != CKMD_HFTRACKCTL_RATIO_REF48M) {
		uint32_t ah = freq_hz >> 16U;
		uint32_t al = freq_hz & 0xFFFFU;
		uint32_t bh = ratio >> 16U;
		uint32_t bl = ratio & 0xFFFFU;

		freq_hz = (((bl * ah) + (bh * al) + ((bl * al) >> 16U)) >> 6U) +
			  ((bh * ah) << 10U);
	}
	return freq_hz;
}

static uint32_t lrfd_find_pll_m_base(uint32_t freq_hz)
{
	uint32_t fref_inv = LRFD_FXTAL_INV_H;
	uint32_t pll_m_base = (fref_inv >> 16U) * (freq_hz >> 16U);
	uint32_t tmp;

	tmp = ((fref_inv >> 16U) * (freq_hz & 0xFFFFU)) >> 1U;
	tmp += ((fref_inv & 0xFFFFU) * (freq_hz >> 16U)) >> 1U;
	tmp = (tmp + (1U << 14U)) >> 15U;
	pll_m_base += tmp;

	return (pll_m_base + 1U) >> 1U;
}

static uint32_t lrfd_find_cal_m(uint32_t freq_hz, uint32_t prediv)
{
	uint32_t fref_inv = ((LRFD_FXTAL_INV_H >> 4U) * prediv + (1U << 15U)) >>
			    16U;
	uint32_t cal_m = fref_inv * ((freq_hz + (1U << 14U)) >> 15U);

	return (cal_m + (1U << 15U)) >> 16U;
}

static uint32_t lrfd_find_log2_bde1(uint32_t demmisc3)
{
	if ((demmisc3 & LRFDMDM_DEMMISC3_BDE1FILTMODE) != 0U) {
		return 0U;
	}
	return (demmisc3 & LRFDMDM_DEMMISC3_BDE1NUMSTAGES_MASK) >>
	       LRFDMDM_DEMMISC3_BDE1NUMSTAGES_SHIFT;
}

static uint32_t lrfd_program_pq(uint32_t pll_m_base)
{
	uint32_t rate_word = (LRFDMDM_BAUD << 5U) |
			     ((LRFDMDM_BAUDPRE &
			       LRFDMDM_BAUDPRE_EXTRATEWORD_MASK) >>
			      LRFDMDM_BAUDPRE_EXTRATEWORD_SHIFT);
	uint32_t pre = LRFDMDM_BAUDPRE & LRFDMDM_BAUDPRE_PRESCALER_MASK;
	uint32_t demmisc3 = LRFDMDM_DEMMISC3;
	uint32_t log2_bde1 = lrfd_find_log2_bde1(demmisc3);
	uint32_t bde2 = (demmisc3 & LRFDMDM_DEMMISC3_BDE2DECRATIO_MASK) >>
			LRFDMDM_DEMMISC3_BDE2DECRATIO_SHIFT;
	uint32_t log2_pdif = (demmisc3 & LRFDMDM_DEMMISC3_PDIFDECIM_MASK) >>
			     LRFDMDM_DEMMISC3_PDIFDECIM_SHIFT;
	int32_t left_shift_p = (int32_t)(log2_bde1 + log2_pdif +
					 LRFD_FRAC_P_SHIFT);
	uint32_t dem_frac_p = rate_word * bde2;
	uint32_t dem_frac_q;
	uint32_t num0_q;
	int32_t pll_m_shift;
	uint32_t pll_m_rounded;

	if (dem_frac_p > (0xFFFFFFFFU / LRFD_FRAC_P_FACTOR)) {
		dem_frac_p >>= 1U;
		left_shift_p -= 1;
	}
	dem_frac_p *= LRFD_FRAC_P_FACTOR;

	dem_frac_q = ((pll_m_base + ((1U << LRFD_FRAC_Q_MAGN_SHIFT) - 1U)) >>
		      LRFD_FRAC_Q_MAGN_SHIFT) * pre;
	num0_q = lrfd_clz16((uint16_t)(dem_frac_q >> 16U));
	pll_m_shift = (int32_t)(LRFD_FRAC_Q_MAGN_SHIFT + LRFD_FRAC_EXTRA_BITS) -
		      (int32_t)num0_q;

	if (pll_m_shift <= 0) {
		uint32_t left_shift_q = (uint32_t)(-pll_m_shift);

		pll_m_rounded = pll_m_base;
		dem_frac_q = (pll_m_base * pre) << left_shift_q;
		left_shift_p += (int32_t)left_shift_q;
	} else {
		uint32_t shift_u = (uint32_t)pll_m_shift;

		pll_m_rounded = (pll_m_base + (1U << (shift_u - 1U))) >> shift_u;
		dem_frac_q = pll_m_rounded * pre;
		pll_m_rounded <<= shift_u;
		left_shift_p -= pll_m_shift;
	}

	if (left_shift_p >= 0) {
		dem_frac_p <<= (uint32_t)left_shift_p;
	} else {
		dem_frac_p >>= (uint32_t)(-left_shift_p);
	}

	LRFDMDM32_DEMFRAC1_DEMFRAC0 = dem_frac_p;
	LRFDMDM32_DEMFRAC3_DEMFRAC2 = dem_frac_q;

	return pll_m_rounded;
}

static uint32_t lrfd_find_foff(int32_t freq_offset_hz, uint32_t inv_synth_freq)
{
	uint32_t abs_off;
	int32_t foff;

	if (freq_offset_hz == 0) {
		return 0U;
	}

	abs_off = (freq_offset_hz < 0) ? (uint32_t)(-freq_offset_hz) :
					 (uint32_t)freq_offset_hz;
	abs_off = (abs_off + (1U << 5U)) >> 6U;
	abs_off *= inv_synth_freq;
	abs_off = (abs_off + (1U << 19U)) >> 20U;

	foff = (freq_offset_hz < 0) ? -(int32_t)abs_off : (int32_t)abs_off;
	return (uint32_t)foff & LRFDRFE_MOD1_FOFF_MASK;
}

static void lrfd_program_cmixn(int32_t rx_if_hz, uint32_t inv_synth_freq)
{
	uint32_t abs_if = (rx_if_hz < 0) ? (uint32_t)(-rx_if_hz) :
					   (uint32_t)rx_if_hz;
	uint32_t cmixn;
	uint32_t rshift;
	int32_t signed_cmixn;

	abs_if = (abs_if + (1U << 5U)) >> 6U;
	cmixn = abs_if * inv_synth_freq;
	cmixn = ((cmixn + (1U << 3U)) >> 4U) * 9U;
	rshift = (37U - 15U) - lrfd_find_log2_bde1(LRFDMDM_DEMMISC3);
	cmixn = (cmixn + (1U << (rshift - 1U))) >> rshift;

	signed_cmixn = (rx_if_hz > 0) ? -(int32_t)cmixn : (int32_t)cmixn;
	cmixn = (uint32_t)signed_cmixn & LRFDMDM_DEMMISC0_CMIXN_MASK;
	LRFDMDM_DEMMISC0 = cmixn;
	LRFDMDM_SPARE3 = cmixn;
}

static void lrfd_program_tx_shape(const struct lrfd_tx_shape *shape,
				  uint32_t deviation_hz,
				  uint32_t inv_synth_freq)
{
	uint8_t coeff_bytes[LRFD_TX_SHAPE_TAPS];
	uint32_t dev1;
	uint32_t dev2;
	int32_t shape_gain;
	uint32_t num_coeff;
	uint32_t start;
	uint32_t i;

	if ((shape == NULL) || (shape->coeff == NULL)) {
		return;
	}

	num_coeff = shape->num_coeff;
	if (num_coeff > LRFD_TX_SHAPE_TAPS) {
		num_coeff = LRFD_TX_SHAPE_TAPS;
	}

	dev1 = ((deviation_hz >> 12U) * inv_synth_freq) +
	       (((deviation_hz & 0x0FFFU) * inv_synth_freq) >> 12U);
	dev2 = ((((dev1 >> 15U) * shape->scale) >> 1U) +
		(((dev1 & 0x7FFFU) * shape->scale) >> 16U) + (1U << 4U)) >> 5U;

	shape_gain = 8 - (int32_t)lrfd_clz16((uint16_t)(dev2 >> 11U));
	if (shape_gain < 0) {
		shape_gain = 0;
	}

	start = LRFD_TX_SHAPE_TAPS - num_coeff;
	for (i = 0U; i < start; i++) {
		coeff_bytes[i] = 0U;
	}
	for (i = 0U; i < num_coeff; i++) {
		uint32_t shift = 19U + (uint32_t)shape_gain;

		coeff_bytes[start + i] = (uint8_t)(
			((dev2 * (uint32_t)shape->coeff[i]) +
			 (1U << (shift - 1U))) >> shift);
	}

	for (i = 0U; i < (LRFD_TX_SHAPE_TAPS / 4U); i++) {
		uint32_t base = i * 4U;

		LRFDRFE32_DTX(i) = ((uint32_t)coeff_bytes[base]) |
				   ((uint32_t)coeff_bytes[base + 1U] << 8U) |
				   ((uint32_t)coeff_bytes[base + 2U] << 16U) |
				   ((uint32_t)coeff_bytes[base + 3U] << 24U);
	}

	if (shape_gain > 3) {
		shape_gain = 3;
	}

	LRFDRFE_MOD0 = (LRFDRFE_MOD0 & ~LRFDRFE_MOD0_SHPGAIN_MASK) |
		       ((uint32_t)shape_gain << LRFDRFE_MOD0_SHPGAIN_SHIFT);
}

/** @brief Program the RF synthesizer, resampler, IF, and TX pulse shape.
 *
 * Uses the RFE hardware divider and CKMD HFXT tracking ratio to compute
 * coarse/mid calibration targets, PLLM0/1, demodulator fractional resampler
 * P/Q, RXIF/TXIF, CMIXN, and optional GFSK TX pulse-shaping coefficients.
 *
 * @param[in] freq_hz Target RF carrier frequency in Hz (e.g., 2402000000U).
 * @param[in] tx True for TX frequency calculation, false for RX.
 * @param[in] cfg PHY frequency/IF/modulation configuration.
 */
void lrfd_program_frequency(uint32_t freq_hz, bool tx,
			    const struct lrfd_freq_config *cfg)
{
	uint32_t synth_freq;
	uint32_t synth_freq_comp;
	uint32_t freq_div2_16;
	uint32_t pre32;
	uint32_t crs_precal;
	uint32_t mid_precal;
	uint32_t cal_m_crs;
	uint32_t cal_m_mid;
	uint32_t pre10;
	uint32_t plldiv0;
	uint32_t plldiv1;
	uint32_t pll_m_base;
	uint32_t pll_m_comp;
	uint32_t inv_synth_freq;

	if (cfg == NULL) {
		return;
	}

	if (tx) {
		synth_freq = freq_hz - (uint32_t)cfg->tx_freq_offset_hz;
	} else {
		synth_freq = freq_hz - (uint32_t)cfg->rx_freq_offset_hz -
			     (uint32_t)cfg->rx_if_hz;
	}

	synth_freq_comp = lrfd_scale_freq_hfxt(synth_freq);
	freq_div2_16 = (synth_freq + (1U << 15U)) >> 16U;

	/* Hardware divider computes 2^47 / synth_freq ~= 2^31 / freq_div2_16 */
	LRFDRFE32_DIVIDEND = 1U << 31U;
	LRFDRFE32_DIVISOR = freq_div2_16;
	LRFD_RFE_RAM_K5 = (uint16_t)freq_div2_16;

	pre32 = LRFDRFE32_PRE3_PRE2;
	crs_precal = (pre32 & LRFDRFE32_PRE3_PRE2_CRSCALDIV_MASK) >>
		     LRFDRFE32_PRE3_PRE2_CRSCALDIV_SHIFT;
	mid_precal = (pre32 & LRFDRFE32_PRE3_PRE2_MIDCALDIV_MASK) >>
		     LRFDRFE32_PRE3_PRE2_MIDCALDIV_SHIFT;

	cal_m_crs = lrfd_find_cal_m(synth_freq, crs_precal);
	cal_m_mid = (crs_precal == mid_precal) ?
		    cal_m_crs : lrfd_find_cal_m(synth_freq, mid_precal);
	LRFDRFE32_CALMMID_CALMCRS = (cal_m_crs << LRFDRFE32_CALMCRS_SHIFT) |
				    (cal_m_mid << LRFDRFE32_CALMMID_SHIFT);

	pre10 = LRFDRFE32_PRE1_PRE0;
	plldiv0 = (pre10 & LRFDRFE32_PRE1_PRE0_PLLDIV0_MASK) >>
		  LRFDRFE32_PRE1_PRE0_PLLDIV0_SHIFT;
	plldiv1 = (pre10 & LRFDRFE32_PRE1_PRE0_PLLDIV1_MASK) >>
		  LRFDRFE32_PRE1_PRE0_PLLDIV1_SHIFT;

	pll_m_base = lrfd_find_pll_m_base(synth_freq);
	pll_m_base = lrfd_program_pq(pll_m_base);

	if (synth_freq_comp == synth_freq) {
		pll_m_comp = pll_m_base;
	} else {
		pll_m_comp = lrfd_find_pll_m_base(synth_freq_comp);
	}

	LRFDRFE32_PLLM0 = (pll_m_comp * plldiv0) << LRFDRFE32_PLLM0_VAL_SHIFT;
	LRFDRFE32_PLLM1 = (pll_m_comp * plldiv1) << LRFDRFE32_PLLM1_VAL_SHIFT;

	while ((LRFDRFE_DIVSTA & LRFDRFE_DIVSTA_STAT_BUSY) != 0U) {
		/* Wait for hardware divider */
	}
	inv_synth_freq = LRFDRFE32_QUOTIENT;

	LRFD_RFE_RAM_RXIF = (uint16_t)lrfd_find_foff(cfg->rx_freq_offset_hz,
						     inv_synth_freq);
	LRFD_RFE_RAM_TXIF = (uint16_t)lrfd_find_foff(cfg->tx_freq_offset_hz,
						     inv_synth_freq);

	lrfd_program_cmixn(cfg->rx_if_hz, inv_synth_freq);
	lrfd_program_tx_shape(cfg->tx_shape, cfg->mod_deviation_hz,
			      inv_synth_freq << 4U);
}

/** @brief Program raw PA TX power setting into RFE SPARE5 with temp comp.
 *
 * Applies linear IB bias compensation relative to 25 C when @p temp_coeff is
 * non-zero, clamping IB to [1, 63] to prevent turning the PA off.
 *
 * @param[in] raw_pa_val Raw 16-bit PA setting (ib[10:5], gain[13:11], mode[14]).
 * @param[in] temp_coeff Linear IB temperature coefficient (0 = disabled).
 * @param[in] temp_c Current die temperature in degrees Celsius.
 */
void lrfd_set_tx_power_raw(uint16_t raw_pa_val, uint8_t temp_coeff,
			   int32_t temp_c)
{
	uint16_t val = raw_pa_val;

	if (temp_coeff != 0U) {
		int32_t ib = (int32_t)((val & LRFDRFE_PA0_IB_MASK) >>
				       LRFDRFE_PA0_IB_SHIFT);

		ib += ((temp_c - LRFD_TEMP_NOM_C) *
		       (int32_t)temp_coeff) / LRFD_TXPOWER_TEMP_SCALE;
		if (ib < LRFD_PA0_IB_MIN) {
			ib = LRFD_PA0_IB_MIN;
		} else if (ib > (int32_t)LRFDRFE_PA0_IB_MAX) {
			ib = (int32_t)LRFDRFE_PA0_IB_MAX;
		}
		val = (uint16_t)((val & ~LRFDRFE_PA0_IB_MASK) |
				 ((uint32_t)ib << LRFDRFE_PA0_IB_SHIFT));
	}

	LRFDRFE_SPARE5 = val;
}

static uint32_t lrfd_ext1_trim_adj(uint32_t temp_diff, uint32_t thresh_factor,
				   uint32_t max_adj)
{
	switch (thresh_factor) {
	case 1U:
		return ((temp_diff * max_adj) +
			(1U << (LRFD_EXT1_TEMP_SCALE_EXP - 1U))) >>
		       LRFD_EXT1_TEMP_SCALE_EXP;
	case 2U:
		return ((temp_diff * max_adj) +
			(1U << LRFD_EXT1_TEMP_SCALE_EXP)) >>
		       (LRFD_EXT1_TEMP_SCALE_EXP + 1U);
	case 3U:
		return ((temp_diff * max_adj * LRFD_ONE_THIRD_MANTISSA) +
			(1U << (LRFD_EXT1_TEMP_SCALE_EXP +
				LRFD_ONE_THIRD_NEG_EXP - 1U))) >>
		       (LRFD_EXT1_TEMP_SCALE_EXP + LRFD_ONE_THIRD_NEG_EXP);
	case 0U:
	default:
		return 0U;
	}
}

static int32_t lrfd_ext0_trim_adj(int32_t temp_c, int32_t tcomp, int32_t offset)
{
	return lrfd_div_floor_pow2((temp_c - LRFD_TEMP_NOM_C) * tcomp, 7U) +
	       offset;
}

static void lrfd_apply_dcoldo_temp_trim(uint8_t rev, int32_t temp_c)
{
	uint32_t dco_val = FCFG_RF_DCOLDO0;

	if (rev >= LRFD_TRIM_REV_DCOLDO_TCOMP) {
		uint32_t ext1 = FCFG_RF_EXT_TRIM1;
		int32_t off_first = 0;
		int32_t off_second = 0;
		uint32_t second_raw;
		uint32_t second_dec;
		uint32_t second_new;
		int32_t first_val;
		int32_t first_new;

		if ((temp_c >= (LRFD_TEMP_NOM_C + LRFD_DCOLDO_DEADBAND_C)) ||
		    (temp_c <= (LRFD_TEMP_NOM_C - LRFD_DCOLDO_DEADBAND_C))) {
			int32_t fmin = (int32_t)((ext1 &
						  FCFG_RF_EXT1_DCOLDO_FMIN_MASK) >>
						 FCFG_RF_EXT1_DCOLDO_FMIN_SHIFT);
			int32_t fmax = (int32_t)((ext1 &
						  FCFG_RF_EXT1_DCOLDO_FMAX_MASK) >>
						 FCFG_RF_EXT1_DCOLDO_FMAX_SHIFT);
			int32_t smin = (int32_t)((ext1 &
						  FCFG_RF_EXT1_DCOLDO_SMIN_MASK) >>
						 FCFG_RF_EXT1_DCOLDO_SMIN_SHIFT);
			int32_t smax = (int32_t)((ext1 &
						  FCFG_RF_EXT1_DCOLDO_SMAX_MASK) >>
						 FCFG_RF_EXT1_DCOLDO_SMAX_SHIFT);
			int32_t diff = LRFD_TEMP_NOM_C - temp_c;
			int32_t sat_first;
			int32_t sat_second;

			if (temp_c > LRFD_TEMP_NOM_C) {
				int32_t d = (-diff) - LRFD_DCOLDO_DEADBAND_C;

				off_second = lrfd_div_floor_pow2(
					(d * 2 * smax) + 16, 5U);
				off_first = lrfd_div_floor_pow2(
					(d * fmax) + 16, 5U);
				sat_second = smax * 5;
				sat_first = (fmax * 5) / 2;
			} else {
				int32_t d = diff - LRFD_DCOLDO_DEADBAND_C;

				off_second = lrfd_div_floor_pow2(
					((d * 2 * smin) + 9) *
					LRFD_DIV_BY_NINE_Q24, 25U);
				off_first = lrfd_div_floor_pow2(
					((d * fmin) + 9) *
					LRFD_DIV_BY_NINE_Q24, 25U);
				sat_second = smin * 5;
				sat_first = (fmin * 5) / 2;
			}

			if (off_second > sat_second) {
				off_second = sat_second;
			} else if (off_second < 0) {
				off_second = 0;
			}

			if (off_first > sat_first) {
				off_first = sat_first;
			} else if (off_first < 0) {
				off_first = 0;
			}
		}

		second_raw = (dco_val & LRFDRFE_DCOLDO0_SECONDTRIM_MASK) >>
			     LRFDRFE_DCOLDO0_SECONDTRIM_SHIFT;
		first_val = lrfd_sign_extend4(
			(dco_val & LRFDRFE_DCOLDO0_FIRSTTRIM_MASK) >>
			LRFDRFE_DCOLDO0_FIRSTTRIM_SHIFT);

		second_dec = second_raw ^ LRFD_DCOLDO_SECOND_CODED_MASK;
		second_new = second_dec + (uint32_t)off_second;
		if (second_new > LRFD_DCOLDO_SECOND_MAX) {
			second_new = LRFD_DCOLDO_SECOND_MAX;
		}

		first_new = first_val - off_first;
		if (first_new < LRFD_DCOLDO_FIRST_MIN) {
			first_new = LRFD_DCOLDO_FIRST_MIN;
		}

		dco_val = (dco_val & ~(LRFDRFE_DCOLDO0_FIRSTTRIM_MASK |
				       LRFDRFE_DCOLDO0_SECONDTRIM_MASK)) |
			  (((uint32_t)first_new <<
			    LRFDRFE_DCOLDO0_FIRSTTRIM_SHIFT) &
			   LRFDRFE_DCOLDO0_FIRSTTRIM_MASK) |
			  ((second_new ^ LRFD_DCOLDO_SECOND_CODED_MASK) <<
			   LRFDRFE_DCOLDO0_SECONDTRIM_SHIFT);
	}

	LRFDRFE_DCOLDO0 |= dco_val;
}

static void lrfd_apply_temp_trims_internal(int32_t temp_c)
{
	uint8_t rev = FCFG_APP_TRIMS_REVISION;
	uint32_t divldo_off = 0U;
	uint32_t tdcldo_off = 0U;
	uint32_t rtrim_off = 0U;
	int32_t rssi_temp_off = 0;
	int32_t agc_val_off = 0;
	int32_t agc_hi_off = 0;
	int32_t agc_lo_off = 0;
	bool fast_agc = (LRFD_RFE_RAM_AGCINFO &
			 LRFD_RFE_RAM_AGCINFO_MODE_GEN) == 0U;
	uint32_t divldo_trim;
	uint32_t tdcldo_trim;
	uint32_t rtrim;
	uint32_t min_rtrim;
	int32_t rssi_off;

	if (rev >= LRFD_TRIM_REV_FULL_FEATURES) {
		uint32_t ext1 = FCFG_RF_EXT_TRIM1;
		uint32_t ext0 = FCFG_RF_EXT_TRIM0;
		uint32_t tthrl = (ext1 & FCFG_RF_EXT1_TTHRL_MASK) >>
				 FCFG_RF_EXT1_TTHRL_SHIFT;
		uint32_t tthrh = (ext1 & FCFG_RF_EXT1_TTHRH_MASK) >>
				 FCFG_RF_EXT1_TTHRH_SHIFT;
		int32_t low_thr = LRFD_TEMP_MIN_C +
				  (int32_t)(tthrl << LRFD_EXT1_TEMP_SCALE_EXP);
		int32_t high_thr = LRFD_TEMP_MAX_C -
				   (int32_t)(tthrh << LRFD_EXT1_TEMP_SCALE_EXP);

		if (temp_c < low_thr) {
			uint32_t diff = (uint32_t)(low_thr - temp_c);

			divldo_off = lrfd_ext1_trim_adj(
				diff, tthrl, LRFD_DIVLDO_TEMP_ADJ_FACTOR *
				((ext1 & FCFG_RF_EXT1_DIVLDO_MIN_MASK) >>
				 FCFG_RF_EXT1_DIVLDO_MIN_SHIFT));
			tdcldo_off = lrfd_ext1_trim_adj(
				diff, tthrl, LRFD_TDCLDO_TEMP_ADJ_FACTOR *
				((ext1 & FCFG_RF_EXT1_TDCLDO_MIN_MASK) >>
				 FCFG_RF_EXT1_TDCLDO_MIN_SHIFT));
			rtrim_off = lrfd_ext1_trim_adj(
				diff, tthrl, LRFD_RTRIM_TEMP_ADJ_FACTOR *
				((ext1 & FCFG_RF_EXT1_RTRIM_MIN_MASK) >>
				 FCFG_RF_EXT1_RTRIM_MIN_SHIFT));
		} else if (temp_c > high_thr) {
			uint32_t diff = (uint32_t)(temp_c - high_thr);

			divldo_off = lrfd_ext1_trim_adj(
				diff, tthrh, LRFD_DIVLDO_TEMP_ADJ_FACTOR *
				((ext1 & FCFG_RF_EXT1_DIVLDO_MAX_MASK) >>
				 FCFG_RF_EXT1_DIVLDO_MAX_SHIFT));
			tdcldo_off = lrfd_ext1_trim_adj(
				diff, tthrh, LRFD_TDCLDO_TEMP_ADJ_FACTOR *
				((ext1 & FCFG_RF_EXT1_TDCLDO_MAX_MASK) >>
				 FCFG_RF_EXT1_TDCLDO_MAX_SHIFT));
			rtrim_off = lrfd_ext1_trim_adj(
				diff, tthrh, LRFD_RTRIM_TEMP_ADJ_FACTOR *
				((ext1 & FCFG_RF_EXT1_RTRIM_MAX_MASK) >>
				 FCFG_RF_EXT1_RTRIM_MAX_SHIFT));
		}

		rssi_temp_off = lrfd_ext0_trim_adj(
			temp_c,
			lrfd_sign_extend4(ext0 >>
					  FCFG_RF_EXT0_RSSI_TCOMP_SHIFT), 0);

		if (fast_agc) {
			agc_val_off = lrfd_ext0_trim_adj(
				temp_c,
				lrfd_sign_extend4(ext0 >>
						  FCFG_RF_EXT0_AGCTHR_TC_SHIFT),
				lrfd_sign_extend4(ext0 >>
						  FCFG_RF_EXT0_AGCTHR_OFF_SHIFT));
			agc_hi_off = lrfd_sign_extend4(
				ext0 >> FCFG_RF_EXT0_HIGHGAIN_SHIFT);
			agc_lo_off = lrfd_sign_extend4(
				ext0 >> FCFG_RF_EXT0_LOWGAIN_SHIFT);
		} else {
			agc_val_off = lrfd_ext0_trim_adj(
				temp_c,
				lrfd_sign_extend4(ext0 >>
						  FCFG_RF_EXT0_MAGN_TCOMP_SHIFT),
				lrfd_sign_extend4(ext0 >>
						  FCFG_RF_EXT0_MAGN_OFF_SHIFT));
		}
	}

	lrfd_apply_dcoldo_temp_trim(rev, temp_c);

	/* DIVLDOF & DIVLDOI (MSB of 7-bit vouttrim is inverted in HW) */
	divldo_trim = ((uint32_t)FCFG_RF_DIVLDO &
		       LRFDRFE_DIVLDO_VOUTTRIM_MASK) >>
		      LRFDRFE_DIVLDO_VOUTTRIM_SHIFT;
	divldo_trim = (divldo_trim ^ 0x40U) + divldo_off;
	if (divldo_trim > LRFD_VOUTTRIM_MAX) {
		divldo_trim = LRFD_VOUTTRIM_MAX;
	}
	LRFD_RFE_RAM_DIVLDOF |= (uint16_t)((divldo_trim ^ 0x40U) <<
					   LRFD_RFE_RAM_DIVLDO_VOUTTRIM_SHIFT);

	divldo_trim += (uint32_t)LRFD_RFE_RAM_DIVLDOIOFF;
	if (divldo_trim > LRFD_VOUTTRIM_MAX) {
		divldo_trim = LRFD_VOUTTRIM_MAX;
	}
	LRFD_RFE_RAM_DIVLDOI |= (uint16_t)((divldo_trim ^ 0x40U) <<
					   LRFD_RFE_RAM_DIVLDO_VOUTTRIM_SHIFT);

	/* TDCLDO */
	tdcldo_trim = ((uint32_t)FCFG_RF_TDCLDO &
		       LRFDRFE_TDCLDO_VOUTTRIM_MASK) >>
		      LRFDRFE_TDCLDO_VOUTTRIM_SHIFT;
	if (tdcldo_off > 0U) {
		tdcldo_trim = (tdcldo_trim ^ 0x40U) + tdcldo_off;
		if (tdcldo_trim > LRFD_VOUTTRIM_MAX) {
			tdcldo_trim = LRFD_VOUTTRIM_MAX;
		}
		tdcldo_trim ^= 0x40U;
	}
	LRFDRFE_TDCLDO |= tdcldo_trim << LRFDRFE_TDCLDO_VOUTTRIM_SHIFT;

	/* DCO RTRIM */
	rtrim = ((uint32_t)FCFG_RF_DCO & LRFDRFE_DCO_TAILRESTRIM_MASK) >>
		LRFDRFE_DCO_TAILRESTRIM_SHIFT;
	if (rtrim < LRFD_RTRIM_MAX_DEFAULT) {
		rtrim += rtrim_off + (uint32_t)LRFD_RFE_RAM_RTRIMOFF;
		if (rtrim > LRFD_RTRIM_MAX_DEFAULT) {
			rtrim = LRFD_RTRIM_MAX_DEFAULT;
		}
	}
	min_rtrim = LRFD_RFE_RAM_RTRIMMIN;
	if (rtrim < min_rtrim) {
		rtrim = min_rtrim;
	}
	LRFDRFE_DCO |= rtrim << LRFDRFE_DCO_TAILRESTRIM_SHIFT;

	/* RSSI offset with CC23x0R5 rev-4 errata correction (RCL-335) */
	rssi_off = (int32_t)(int8_t)FCFG_RF_RSSI_OFFSET;
	if ((rev == LRFD_TRIM_REV_RSSI_ERRATA) &&
	    (rssi_off <= LRFD_TRIM_RSSI_ERRATA_LIMIT)) {
		rssi_off += LRFD_TRIM_RSSI_ERRATA_CORR;
	}
	rssi_off += rssi_temp_off + (int32_t)(uint32_t)LRFD_RFE_RAM_PHYRSSIOFFSET;
	LRFDRFE_RSSIOFFSET = (uint32_t)rssi_off;

	/* AGC SPARE0 / SPARE1 */
	if (fast_agc) {
		uint32_t sp0 = LRFD_RFE_RAM_SPARE0SHADOW;

		if ((agc_hi_off != 0) || (agc_lo_off != 0)) {
			int32_t lo = (int32_t)(sp0 &
					       LRFD_RFE_SPARE0_LOW_GAIN_MASK);
			int32_t hi = (int32_t)((sp0 &
						LRFD_RFE_SPARE0_HIGH_GAIN_MASK) >>
					       LRFD_RFE_SPARE0_HIGH_GAIN_SHIFT);

			lo += agc_lo_off;
			if (lo < 0) {
				lo = 0;
			} else if (lo > 15) {
				lo = 15;
			}
			hi += agc_hi_off;
			if (hi < 0) {
				hi = 0;
			} else if (hi > 15) {
				hi = 15;
			}
			sp0 = (sp0 & ~(LRFD_RFE_SPARE0_LOW_GAIN_MASK |
				       LRFD_RFE_SPARE0_HIGH_GAIN_MASK)) |
			      (uint32_t)lo |
			      ((uint32_t)hi << LRFD_RFE_SPARE0_HIGH_GAIN_SHIFT);
		}
		LRFDRFE_SPARE0 = sp0;
	}

	{
		uint32_t sp1 = LRFD_RFE_RAM_SPARE1SHADOW;

		if (agc_val_off != 0) {
			int32_t val = (int32_t)(sp1 & LRFD_RFE_SPARE1_AGC_MASK);

			val += agc_val_off;
			if (val < 0) {
				val = 0;
			} else if (val > 255) {
				val = 255;
			}
			sp1 = (sp1 & ~LRFD_RFE_SPARE1_AGC_MASK) | (uint32_t)val;
		}
		LRFDRFE_SPARE1 = sp1;
	}
}

static void lrfd_apply_bw_trims(uint8_t rev, uint8_t bw_index,
				uint8_t bw_index_dither)
{
	uint8_t bw = (rev >= LRFD_TRIM_REV_FULL_FEATURES) ?
		     (bw_index & 1U) : 0U;
	uint8_t bw_dith = (rev >= LRFD_TRIM_REV_FULL_FEATURES) ?
			  (bw_index_dither & 1U) : 0U;

	LRFDRFE_IFADCQUANT |= FCFG_RF_IFADCQUANT(bw);
	LRFDRFE_IFADC0 |= FCFG_RF_IFADC0(bw);
	LRFDRFE_IFADC1 |= FCFG_RF_IFADC1(bw);
	LRFDRFE_IFADCLF |= FCFG_RF_IFADCLF(bw);

	if (rev >= LRFD_TRIM_REV_FULL_FEATURES) {
		LRFDRFE_IFAMPRFLDO |= FCFG_RF_IFAMPRFLDO_BW(bw);
		if (bw_dith != bw) {
			uint32_t dith_mask = LRFDRFE_IFADC0_DITHEREN_MASK |
					     LRFDRFE_IFADC0_DITHERTRIM_MASK;

			LRFDRFE_IFADC0 = (LRFDRFE_IFADC0 & ~dith_mask) |
					 ((uint32_t)FCFG_RF_IFADC0(bw_dith) &
					  dith_mask);
		}
	}
}

/** @brief Apply factory FCFG radio trims to RFE, MDM, and RFE RAM.
 *
 * Call after applying base PHY register settings and before starting RF
 * operations.
 *
 * @param[in] bw_index Bandwidth trim variant index (0 = normal, 1 = high).
 * @param[in] bw_index_dither ADC dither bandwidth variant index (0 or 1).
 * @param[in] temp_c Current die temperature in degrees Celsius.
 */
void lrfd_apply_fcfg_trims(uint8_t bw_index, uint8_t bw_index_dither,
			   int32_t temp_c)
{
	uint8_t rev = FCFG_APP_TRIMS_REVISION;

	LRFDRFE_PA0 |= FCFG_RF_PA0;
	LRFDRFE_ATSTREFH |= FCFG_RF_ATSTREFH;
	LRFDRFE_LNA |= FCFG_RF_LNA;
	LRFDRFE_IFAMPRFLDO |= FCFG_RF_IFAMPRFLDO;
	LRFDRFE_IFADCALDO |= FCFG_RF_IFADCALDO;
	LRFDRFE_IFADCDLDO |= FCFG_RF_IFADCDLDO;
	LRFDMDM_DEMIQMC0 = FCFG_RF_DEMIQMC0;

	LRFD_RFE_RAM_IFAMPRFLDODEFAULT =
		(uint16_t)(LRFDRFE_IFAMPRFLDO & LRFDRFE_IFAMPRFLDO_TRIM_MASK);

	lrfd_apply_bw_trims(rev, bw_index, bw_index_dither);
	lrfd_apply_temp_trims_internal(temp_c);
}

/** @brief Update bandwidth- and temperature-dependent FCFG trims on PHY switch.
 *
 * Clears the previous bandwidth-variant trim fields before applying the new
 * variant and recomputing temperature-compensated trims. Preserves static
 * common trims applied by @ref lrfd_apply_fcfg_trims().
 *
 * @param[in] bw_index Bandwidth trim variant index (0 = normal, 1 = high).
 * @param[in] bw_index_dither ADC dither bandwidth variant index (0 or 1).
 * @param[in] temp_c Current die temperature in degrees Celsius.
 */
void lrfd_update_fcfg_trims(uint8_t bw_index, uint8_t bw_index_dither,
			    int32_t temp_c)
{
	uint8_t rev = FCFG_APP_TRIMS_REVISION;

	LRFDRFE_IFADCQUANT &= ~LRFDRFE_IFADCQUANT_QUANTTHR_MASK;
	LRFDRFE_IFADC0 &= ~(LRFDRFE_IFADC0_AAFCAP_MASK |
			    LRFDRFE_IFADC0_INT2ADJ_MASK |
			    LRFDRFE_IFADC0_DITHEREN_MASK |
			    LRFDRFE_IFADC0_DITHERTRIM_MASK);
	LRFDRFE_IFADC1 &= ~(LRFDRFE_IFADC1_TRIM_MASK | LRFDRFE_IFADC1_NRZ);
	LRFDRFE_IFADCLF = 0U;
	LRFDRFE_IFAMPRFLDO &= ~LRFDRFE_IFAMPRFLDO_AAFCAP_MASK;

	lrfd_apply_bw_trims(rev, bw_index, bw_index_dither);
	lrfd_update_temperature_trims(temp_c);
}

/** @brief Re-apply temperature-compensated FCFG trims at a new temperature.
 *
 * Clears the previous temperature-compensated fields before recomputing them.
 *
 * @param[in] temp_c Current die temperature in degrees Celsius.
 */
void lrfd_update_temperature_trims(int32_t temp_c)
{
	LRFD_RFE_RAM_DIVLDOF &= (uint16_t)(~LRFD_RFE_RAM_DIVLDO_VOUTTRIM_MASK);
	LRFD_RFE_RAM_DIVLDOI &= (uint16_t)(~LRFD_RFE_RAM_DIVLDO_VOUTTRIM_MASK);
	LRFDRFE_TDCLDO &= ~LRFDRFE_TDCLDO_VOUTTRIM_MASK;
	LRFDRFE_DCO &= ~LRFDRFE_DCO_TAILRESTRIM_MASK;
	LRFDRFE_DCOLDO0 &= ~(LRFDRFE_DCOLDO0_SECONDTRIM_MASK |
			     LRFDRFE_DCOLDO0_FIRSTTRIM_MASK);

	lrfd_apply_temp_trims_internal(temp_c);
}

/** @brief Read the current signed RSSI value in dBm (LRFDRFE_RSSI).
 *
 * @returns Signed RSSI in dBm, or @ref LRFD_RSSI_INVALID (127) if invalid.
 */
int8_t lrfd_read_rssi(void)
{
	return (int8_t)(LRFDRFE_RSSI & LRFDRFE_RSSI_VAL_MASK);
}

/** @brief Read the peak signed RSSI value in dBm (LRFDRFE_RSSIMAX).
 *
 * @returns Signed maximum RSSI in dBm.
 */
int8_t lrfd_read_max_rssi(void)
{
	return (int8_t)(LRFDRFE_RSSIMAX & LRFDRFE_RSSIMAX_VAL_MASK);
}

/** @brief Initialize the peak RSSI tracking register (LRFDRFE_RSSIMAX).
 *
 * @param[in] init_rssi Initial signed RSSI threshold in dBm.
 */
void lrfd_init_max_rssi(int8_t init_rssi)
{
	LRFDRFE_RSSIMAX = (uint32_t)(uint8_t)init_rssi &
			  LRFDRFE_RSSIMAX_VAL_MASK;
}

/* --- TX / RX FIFO management --------------------------------------------- */

/** @brief Issue a PBE FIFO command (LRFDPBE_FCMD).
 *
 * Only safe when the PBE is not actively running (RCL-367).
 *
 * @param[in] fcmd FIFO command opcode (@ref lrfd_pbe_fcmd).
 */
void lrfd_fifo_cmd(uint32_t fcmd)
{
	LRFDPBE_FCMD = fcmd;
}

/** @brief Reset and configure the TX FIFO (auto-commit, manual deallocate).
 *
 * Must be called only while PBE is idle.
 *
 * @returns Available writable bytes in the TX FIFO.
 */
uint32_t lrfd_tx_fifo_prepare(void)
{
	uint32_t fcfg0;

	LRFDPBE_FCMD = LRFDPBE_FCMD_TXFIFO_RESET;
	fcfg0 = LRFDPBE_FCFG0;
	fcfg0 &= ~LRFDPBE_FCFG0_TXADEAL;
	fcfg0 |= LRFDPBE_FCFG0_TXACOM;
	LRFDPBE_FCFG0 = fcfg0;
	return LRFDPBE_TXFWRITABLE;
}

/** @brief Get the number of writable bytes currently free in the TX FIFO.
 *
 * @returns Free space in bytes.
 */
uint32_t lrfd_tx_fifo_writable(void)
{
	return LRFDPBE_TXFWRITABLE;
}

/** @brief Return the unwrapped BUFRAM address at @p byte_offset past TXFWP.
 *
 * Useful for patching header bytes (e.g., BLE MD bit) of a queued TX PDU in
 * place inside unwrapped TX FIFO memory.
 *
 * @param[in] byte_offset Signed byte offset from current TXFWP.
 * @returns Byte address in unwrapped TX FIFO BUFRAM.
 */
uintptr_t lrfd_tx_fifo_write_addr(int32_t byte_offset)
{
	uint32_t fifo_start = (LRFDPBE_FCFG1 & LRFDPBE_FCFG1_TXSTRT_MASK) << 2U;
	int32_t idx = (int32_t)LRFDPBE_TXFWP + byte_offset;

	return (uintptr_t)(LRFD_TXF_UNWRAPPED_BASE + fifo_start +
			   (uint32_t)idx);
}

/** @brief Write 32-bit words into the TX FIFO via unwrapped BUFRAM.
 *
 * Writes directly to unwrapped TX FIFO RAM and advances TXFWP using the
 * RCL-367 protected pointer update.
 *
 * @param[in] data Pointer to word-aligned source data.
 * @param[in] num_words Number of 32-bit words to write.
 */
void lrfd_tx_fifo_write_words(const uint32_t *data, uint32_t num_words)
{
	uint32_t fifo_start = (LRFDPBE_FCFG1 & LRFDPBE_FCFG1_TXSTRT_MASK) << 2U;
	uint32_t wp = LRFDPBE_TXFWP & ~3U;
	uintptr_t dst = LRFD_TXF_UNWRAPPED_BASE + fifo_start + wp;
	uint32_t fifosz = lrfd_tx_fifo_size_bytes();
	uint32_t idx;
	uint32_t i;

	for (i = 0U; i < num_words; i++) {
		MMIO32(dst + (i * 4U)) = data[i];
	}

	idx = wp + (num_words * 4U);
	if (idx >= fifosz) {
		idx -= fifosz;
	}
	lrfd_write_fifo_ptr(idx, LRFDPBE_BASE + LRFDPBE_TXFWP_OFFSET);
}

/** @brief Advance the TX FIFO read pointer by @p num_words 32-bit words.
 *
 * @param[in] num_words Number of 32-bit words to skip.
 */
void lrfd_tx_fifo_skip_words(uint32_t num_words)
{
	uint32_t idx = LRFDPBE_TXFRP + (num_words * 4U);
	uint32_t fifosz = lrfd_tx_fifo_size_bytes();

	if (idx >= fifosz) {
		idx -= fifosz;
	}
	lrfd_write_fifo_ptr(idx, LRFDPBE_BASE + LRFDPBE_TXFRP_OFFSET);
}

/** @brief Peek a 32-bit word from the TX FIFO at @p byte_offset past TXFRP.
 *
 * @param[in] byte_offset Word-aligned byte offset from current TXFRP.
 * @returns 32-bit word stored in BUFRAM at the wrapped offset.
 */
uint32_t lrfd_tx_fifo_peek_word(uint32_t byte_offset)
{
	uint32_t fifo_start = (LRFDPBE_FCFG1 & LRFDPBE_FCFG1_TXSTRT_MASK) << 2U;
	uint32_t fifosz = lrfd_tx_fifo_size_bytes();
	uint32_t idx = LRFDPBE_TXFRP + byte_offset;

	if (idx >= fifosz) {
		idx -= fifosz;
	}
	return MMIO32(LRFD_BUFRAM_BASE + fifo_start + idx);
}

/** @brief Issue TXFIFO_RETRY to re-expose the last packet for retransmission.
 *
 * Call only when PBE is idle.
 */
void lrfd_tx_fifo_retry(void)
{
	LRFDPBE_FCMD = LRFDPBE_FCMD_TXFIFO_RETRY;
}

/** @brief Reset and configure the RX FIFO (manual commit and deallocate).
 *
 * Sets RXFSRP to 0 (no space available until @ref lrfd_rx_fifo_set_eff_size()
 * is called). Must be called only while PBE is idle.
 *
 * @returns Total RX FIFO capacity in bytes.
 */
uint32_t lrfd_rx_fifo_prepare(void)
{
	uint32_t fifo_size;

	LRFDPBE_FCMD = LRFDPBE_FCMD_RXFIFO_RESET;
	LRFDPBE_FCFG0 &= ~(LRFDPBE_FCFG0_RXADEAL | LRFDPBE_FCFG0_RXACOM);
	fifo_size = LRFDPBE_RXFWRITABLE;
	LRFDPBE_RXFSRP = 0U;
	lrfd_rx_fifo_deallocated = false;
	return fifo_size;
}

/** @brief Get the number of committed readable bytes currently in the RX FIFO.
 *
 * @returns Readable byte count (LRFDPBE_RXFREADABLE).
 */
uint32_t lrfd_rx_fifo_readable(void)
{
	return LRFDPBE_RXFREADABLE;
}

/** @brief Check whether at least one full 32-bit word is readable in RX FIFO.
 *
 * @returns True if RXFREADABLE >= 4 bytes.
 */
bool lrfd_rx_fifo_has_word(void)
{
	return LRFDPBE_RXFREADABLE >= 4U;
}

/** @brief Read 32-bit words from the RX FIFO via unwrapped BUFRAM.
 *
 * Advances RXFRP using the RCL-367 protected pointer update.
 *
 * @param[out] data Destination word-aligned buffer.
 * @param[in] num_words Number of 32-bit words to read.
 */
void lrfd_rx_fifo_read_words(uint32_t *data, uint32_t num_words)
{
	uint32_t fifo_start = (LRFDPBE_FCFG3 & LRFDPBE_FCFG3_RXSTRT_MASK) << 2U;
	uint32_t rp = LRFDPBE_RXFRP & ~3U;
	uintptr_t src = LRFD_RXF_UNWRAPPED_BASE + fifo_start + rp;
	uint32_t fifosz = lrfd_rx_fifo_size_bytes();
	uint32_t idx;
	uint32_t i;

	for (i = 0U; i < num_words; i++) {
		data[i] = MMIO32(src + (i * 4U));
	}

	idx = rp + (num_words * 4U);
	if (idx >= fifosz) {
		idx -= fifosz;
	}
	lrfd_write_fifo_ptr(idx, LRFDPBE_BASE + LRFDPBE_RXFRP_OFFSET);
	lrfd_rx_fifo_deallocated = false;
}

/** @brief Advance both RXFRP and RXFSRP to discard and deallocate words.
 *
 * @param[in] num_words Number of 32-bit words to discard.
 */
void lrfd_rx_fifo_discard_words(uint32_t num_words)
{
	uint32_t idx = LRFDPBE_RXFRP + (num_words * 4U);
	uint32_t fifosz = lrfd_rx_fifo_size_bytes();

	if (idx >= fifosz) {
		idx -= fifosz;
	}
	lrfd_write_fifo_ptrs(idx, LRFDPBE_BASE + LRFDPBE_RXFRP_OFFSET,
			     LRFDPBE_BASE + LRFDPBE_RXFSRP_OFFSET);
	lrfd_rx_fifo_deallocated = true;
}

/** @brief Limit or unrestrict the effective RX FIFO writable space via RXFSRP.
 *
 * @param[in] max_bytes Maximum writable bytes to expose (>= FIFO size removes
 *                      restriction and deallocates the RX FIFO).
 */
void lrfd_rx_fifo_set_eff_size(uint32_t max_bytes)
{
	uint32_t fifosz = lrfd_rx_fifo_size_bytes();

	if (max_bytes >= fifosz) {
		if (!lrfd_rx_fifo_deallocated) {
			lrfd_write_fifo_ptr(LRFDPBE_RXFRP,
					    LRFDPBE_BASE +
					    LRFDPBE_RXFSRP_OFFSET);
			lrfd_rx_fifo_deallocated = true;
		}
	} else {
		uint32_t new_srp;

		if (max_bytes == 0U) {
			max_bytes = 1U;
		}
		new_srp = LRFDPBE_RXFRP + max_bytes;
		if (new_srp >= fifosz) {
			new_srp -= fifosz;
		}
		if (LRFDPBE_RXFSRP != new_srp) {
			lrfd_write_fifo_ptr(new_srp,
					    LRFDPBE_BASE +
					    LRFDPBE_RXFSRP_OFFSET);
			lrfd_rx_fifo_deallocated = false;
		}
	}
}

/** @brief Peek a 32-bit word from the RX FIFO at @p byte_offset past RXFRP.
 *
 * @param[in] byte_offset Word-aligned byte offset from current RXFRP.
 * @returns 32-bit word stored in BUFRAM at the wrapped offset.
 */
uint32_t lrfd_rx_fifo_peek_word(uint32_t byte_offset)
{
	uint32_t fifo_start = (LRFDPBE_FCFG3 & LRFDPBE_FCFG3_RXSTRT_MASK) << 2U;
	uint32_t fifosz = lrfd_rx_fifo_size_bytes();
	uint32_t idx = LRFDPBE_RXFRP + byte_offset;

	if (idx >= fifosz) {
		idx -= fifosz;
	}
	return MMIO32(LRFD_BUFRAM_BASE + fifo_start + idx);
}

/** @brief Peek multiple 32-bit words from the RX FIFO starting at @p start_rp.
 *
 * @param[out] data Destination word-aligned buffer.
 * @param[in] num_words Number of 32-bit words to read.
 * @param[in] start_rp Starting RX FIFO read pointer (byte offset).
 */
void lrfd_rx_fifo_peek_words(uint32_t *data, uint32_t num_words,
			     uint32_t start_rp)
{
	uint32_t fifo_start = (LRFDPBE_FCFG3 & LRFDPBE_FCFG3_RXSTRT_MASK) << 2U;
	uintptr_t src = LRFD_RXF_UNWRAPPED_BASE + fifo_start +
			(start_rp & ~3U);
	uint32_t i;

	for (i = 0U; i < num_words; i++) {
		data[i] = MMIO32(src + (i * 4U));
	}
}

/** @brief Return bytes currently in RX FIFO including uncommitted bytes.
 *
 * @param[out] current_rp Optional pointer receiving the sampled RXFRP value.
 * @returns Byte distance from RXFRP to RXFWP (modulo RX FIFO size).
 */
uint32_t lrfd_rx_fifo_uncommitted_bytes(uint32_t *current_rp)
{
	uint32_t fifosz = lrfd_rx_fifo_size_bytes();
	bool irq_masked = cm_mask_interrupts(true);
	uint32_t rp = LRFDPBE_RXFRP;
	uint32_t wp = LRFDPBE_RXFWP;
	int32_t diff;

	(void)cm_mask_interrupts(irq_masked);

	diff = (int32_t)wp - (int32_t)rp;
	if (diff < 0) {
		diff += (int32_t)fifosz;
	}
	if (current_rp != NULL) {
		*current_rp = rp;
	}
	return (uint32_t)diff;
}

/* --- SYSTIM capture & GPO helpers ---------------------------------------- */

/** @brief Route modem sync-found event to SYSTIM channel 4 capture input.
 *
 * Connects MDM ibus event 21 through MCESYSTIM0 to SYSTIM capture channel 4
 * and arms CH4 for rising-edge re-arming capture.
 */
void lrfd_setup_sync_found_capture(void)
{
	LRFDMDM_SYSTIMEVTMUX0 = LRFDMDM_SYSTIMEVTMUX0_SYNCFOUND;
	LRFDDBELL_SYSTIMOEV = LRFDDBELL_SYSTIMOEV_MCESYSTIM0 <<
			      LRFDDBELL_SYSTIMOEV_SRC2_SHIFT;
	SYSTIM_CHCFG(4U) |= SYSTIM_CHCFG_INP_RISE | SYSTIM_CHCFG_MODE_CAPT |
			    SYSTIM_CHCFG_REARM;
}

/** @brief Update selected PBE general-purpose output bits (LRFDPBE_GPOCTRL).
 *
 * @param[in] mask 8-bit mask of GPO bits to modify.
 * @param[in] value 8-bit values to apply on masked bits.
 */
void lrfd_set_pbe_gpo(uint8_t mask, uint8_t value)
{
	uint32_t gpo = LRFDPBE_GPOCTRL;

	gpo &= ~((uint32_t)mask & LRFDPBE_GPOCTRL_MASK);
	gpo |= (uint32_t)(value & mask);
	LRFDPBE_GPOCTRL = gpo;
}

/* --- Synchronous RF-ADC thermal noise capture ---------------------------- */

static void lrfd_wait_systim_ticks(uint32_t ticks)
{
	uint32_t start = systim_get_time_250ns();

	while ((uint32_t)(systim_get_time_250ns() - start) < ticks) {
		/* Busy wait on SYSTIM 250 ns counter */
	}
}

/** @brief Synchronously capture RF-ADC thermal noise words via S2R.
 *
 * Loads @p rfe_image, applies sparse ADC-noise HW/RAM settings and FCFG trims,
 * calibrates the synth at 2440 MHz, starts RX with LNA and mixer clocks gated
 * off to isolate internal ADC thermal noise, captures @p num_words 32-bit
 * samples into PBE RAM via S2R, powers down RFE/MDM/S2R/REFSYS, copies the
 * samples into @p out_words, and scrubs PBE RAM.
 *
 * Note: S2R overwrites PBE RAM; callers must reload the PBE firmware image
 * before running subsequent radio operations.
 *
 * @param[out] out_words Destination buffer for @p num_words noise words.
 * @param[in] num_words Number of 32-bit words to capture (1..1024).
 * @param[in] rfe_image Length-prefixed RFE TOPsm firmware image.
 * @param[in] hw_cfg Sparse HW register pairs (base LRFDDBELL_BASE).
 * @param[in] hw_cfg_len Entry count in @p hw_cfg.
 * @param[in] ram_cfg Sparse RAM register pairs (base LRFD_PBERAM_BASE).
 * @param[in] ram_cfg_len Entry count in @p ram_cfg.
 * @param[in] temp_c Current die temperature in degrees Celsius.
 * @returns True on success, false on invalid arguments or hardware timeout.
 */
bool lrfd_capture_adc_noise(uint32_t *out_words, uint32_t num_words,
			    const uint32_t *rfe_image,
			    const uint32_t *hw_cfg, uint32_t hw_cfg_len,
			    const uint32_t *ram_cfg, uint32_t ram_cfg_len,
			    int32_t temp_c)
{
	uint16_t saved_rcl_clk;
	bool irq_masked;
	bool ok = true;
	uint32_t t0;
	uint32_t i;

	if ((out_words == NULL) || (rfe_image == NULL) ||
	    (num_words == 0U) || (num_words > LRFD_ADC_NOISE_MAX_WORDS)) {
		return false;
	}

	CKMD_HFXTCTL |= CKMD_HFXTCTL_HPBUFEN;
	irq_masked = cm_mask_interrupts(true);
	saved_rcl_clk = lrfd_clk_dep_sets[LRFD_CLK_DEP_RCL];
	lrfd_clk_dep_sets[LRFD_CLK_DEP_RCL] |=
		(uint16_t)(LRFDDBELL_CLKCTL_RADIO_ALL | LRFDDBELL_CLKCTL_S2R);
	lrfd_apply_clock_dependencies_locked();
	(void)cm_mask_interrupts(irq_masked);

	if (lrfd_load_image(rfe_image, LRFD_RFERAM_BASE,
			    LRFD_RFERAM_SIZE) != LRFD_SETUP_OK) {
		irq_masked = cm_mask_interrupts(true);
		lrfd_clk_dep_sets[LRFD_CLK_DEP_RCL] = saved_rcl_clk;
		lrfd_apply_clock_dependencies_locked();
		(void)cm_mask_interrupts(irq_masked);
		return false;
	}

	lrfd_write_hw_sparse(hw_cfg, hw_cfg_len);
	lrfd_write_ram_sparse(ram_cfg, ram_cfg_len);
	LRFDRFE_RSSI = (uint32_t)LRFD_RSSI_INVALID;
	LRFD_RFE_RAM_GRANTPIN = LRFD_RFE_RAM_GRANTPIN_CFG_DIS;
	lrfd_apply_fcfg_trims(1U, 1U, temp_c);

	if (lrfd_enable_synth_refsys()) {
		lrfd_wait_systim_ticks(LRFD_REFSYS_SETTLE_TICKS);
	}

	/* Precomputed 2440 MHz synthesizer parameters */
	LRFD_RFE_RAM_K5 = LRFD_ADC_NOISE_K5;
	LRFDRFE32_CALMMID_CALMCRS = LRFD_ADC_NOISE_CALMMID_CALMCRS;
	LRFDRFE32_PLLM0 = LRFD_ADC_NOISE_PLLM0;
	LRFDRFE32_PLLM1 = LRFD_ADC_NOISE_PLLM1;
	LRFD_RFE_RAM_RXIF = 0U;

	/* Configure S2R one-shot capture from ADCDIG into PBE RAM */
	LRFDMDM_ADCDIGCONF = LRFDMDM_ADCDIGCONF_QBRANCHEN |
			     LRFDMDM_ADCDIGCONF_IBRANCHEN;
	LRFDS2R_CFG = LRFDS2R_CFG_TRIGMODE_ONESHOT |
		      LRFDS2R_CFG_SEL_ADCDIG | LRFDS2R_CFG_CTL_EN;
	LRFDS2R_START = LRFD_ADC_NOISE_S2R_START;
	LRFDS2R_STOP = LRFD_ADC_NOISE_S2R_START + num_words - 1U;

	/* Boot RFE TOPsm */
	LRFDDBELL_ICLR0 = LRFDDBELL_INT_RFEDONE;
	LRFDRFE_MSGBOX = 0U;
	LRFDRFE_INIT = LRFDRFE_INIT_TOPSM;
	LRFDRFE_ENABLE = LRFDRFE_ENABLE_TOPSM;

	t0 = systim_get_time_250ns();
	while (LRFDRFE_MSGBOX != LRFDRFE_MSGBOX_BOOT_DONE) {
		if ((uint32_t)(systim_get_time_250ns() - t0) >=
		    LRFD_ADC_NOISE_TIMEOUT_TICKS) {
			ok = false;
			break;
		}
	}

	/* Calibrate PLL */
	if (ok) {
		LRFDRFE_MSGBOX = 0U;
		LRFDDBELL_ICLR0 = LRFDDBELL_INT_RFEDONE;
		LRFDPBE_RFEAPI = LRFDPBE_RFEAPI_CALPLL;

		t0 = systim_get_time_250ns();
		while ((LRFDDBELL_RIS0 & LRFDDBELL_INT_RFEDONE) == 0U) {
			if ((uint32_t)(systim_get_time_250ns() - t0) >=
			    LRFD_ADC_NOISE_TIMEOUT_TICKS) {
				ok = false;
				break;
			}
		}
		LRFDDBELL_ICLR0 = LRFDDBELL_INT_RFEDONE;
	}

	/* Start RX, gate off LNA/mixer clocks, enable ADCDIG, trigger S2R */
	if (ok) {
		LRFDRFE_MSGBOX = 0U;
		LRFDPBE_RFEAPI = LRFDPBE_RFEAPI_RX;

		t0 = systim_get_time_250ns();
		while ((LRFDMDM_RFECMDIN & LRFDMDM_RFECMDIN_RX_RUNNING) == 0U) {
			if ((uint32_t)(systim_get_time_250ns() - t0) >=
			    LRFD_ADC_NOISE_TIMEOUT_TICKS) {
				ok = false;
				break;
			}
		}
	}

	if (ok) {
		LRFDRFE_LNA &= ~LRFDRFE_LNA_EN;
		LRFDRFE_DIVCTL &= ~(LRFDRFE_DIVCTL_RXPH90DIV |
				    LRFDRFE_DIVCTL_RXPH0DIV);

		LRFDMDM_INIT = LRFDMDM_INIT_ADCDIG;
		LRFDMDM_ENABLE = LRFDMDM_ENABLE_ADCDIG;
		LRFDS2R_TRIG = LRFDS2R_TRIG_ARM;

		/* ~3 words / 260 ns at 11.5 MSPS; ensure S2R has started */
		lrfd_wait_systim_ticks((num_words / 3U) + 4U);

		t0 = systim_get_time_250ns();
		while ((LRFDS2R_STAT & LRFDS2R_STAT_RUNNING) != 0U) {
			if ((uint32_t)(systim_get_time_250ns() - t0) >=
			    LRFD_ADC_NOISE_TIMEOUT_TICKS) {
				ok = false;
				break;
			}
		}
	}

	/* Power down radio, PLL, S2R, modem, RFE, and synth refsys */
	LRFDRFE_MSGBOX = 0U;
	LRFDPBE_RFEAPI = LRFDPBE_RFEAPI_STOP;
	t0 = systim_get_time_250ns();
	while ((LRFDPBE_RFEMSGBOX == 0U) &&
	       ((uint32_t)(systim_get_time_250ns() - t0) <
		LRFD_ADC_NOISE_TIMEOUT_TICKS)) {
		/* Wait for RFE stop acknowledge */
	}

	LRFDRFE_MSGBOX = 0U;
	LRFDPBE_RFEAPI = LRFDPBE_RFEAPI_STOPPLL;
	t0 = systim_get_time_250ns();
	while ((LRFDPBE_RFEMSGBOX == 0U) &&
	       ((uint32_t)(systim_get_time_250ns() - t0) <
		LRFD_ADC_NOISE_TIMEOUT_TICKS)) {
		/* Wait for PLL stop acknowledge */
	}

	LRFDS2R_CFG = 0U;
	LRFDMDM_INIT = LRFDMDM_INIT_ALL;
	LRFDMDM_ENABLE = 0U;

	LRFDRFE_PDREQ = LRFDRFE_PDREQ_TOPSMPDREQ;
	LRFDRFE_ENABLE = 0U;
	LRFDRFE_PDREQ = 0U;
	lrfd_disable_synth_refsys();

	/* Copy samples out and scrub PBE RAM */
	for (i = 0U; i < num_words; i++) {
		uintptr_t addr = LRFD_PBERAM_BASE + (i * 4U);

		if (ok) {
			out_words[i] = MMIO32(addr);
		}
		MMIO32(addr) = 0U;
	}

	irq_masked = cm_mask_interrupts(true);
	lrfd_clk_dep_sets[LRFD_CLK_DEP_RCL] = saved_rcl_clk;
	lrfd_apply_clock_dependencies_locked();
	(void)cm_mask_interrupts(irq_masked);

	return ok;
}

/**@}*/
