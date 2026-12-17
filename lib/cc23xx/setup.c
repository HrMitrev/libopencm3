/** @defgroup setup_file Device Setup API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Early Device Trim and Errata Setup</b>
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

#include <libopencm3/cc23xx/ccfg.h>
#include <libopencm3/cc23xx/ckmd.h>
#include <libopencm3/cc23xx/fcfg.h>
#include <libopencm3/cc23xx/setup.h>

/* Verify CCFG struct matches hardware 2 KiB sector and CRC offsets */
struct ccfg_layout_check {
	char size_ok[
		(sizeof(struct cc23xx_ccfg) == CCFG_SECTOR_SIZE) ? 1 : -1];
	char boot_crc_off_ok[
		(offsetof(struct cc23xx_ccfg, boot_cfg.crc32) == 0x00CU) ?
		1 : -1];
	char main_crc_off_ok[
		(offsetof(struct cc23xx_ccfg, crc32) == 0x74CU) ? 1 : -1];
	char dbg_crc_off_ok[
		(offsetof(struct cc23xx_ccfg, debug_cfg.crc32) == 0x7FCU) ?
		1 : -1];
};

/** @brief Apply CC23xx early silicon trim and HFXT ramp errata workarounds. */
void setup_trim_device(void)
{
	uint8_t reg8;

	if (FCFG_APP_TRIMS_REVISION >= 4U) {
		reg8 = FCFG_TRIM_STATE_REV4;
	} else {
		reg8 = FCFG_TRIM_STATE_LEGACY;
	}

	if (reg8 > 0xFCU) {
		/* Override HFXT trims on state D and earlier silicon */
		CKMD_HFXTINIT = (0x23U << CKMD_HFXTINIT_Q1CAP_SHIFT) |
				(0x23U << CKMD_HFXTINIT_Q2CAP_SHIFT) |
				(0x08U << CKMD_HFXTINIT_IREF_SHIFT) |
				(0x12U << CKMD_HFXTINIT_AMPTHR_SHIFT) |
				(0x7FU << CKMD_HFXTINIT_IDAC_SHIFT);

		CKMD_HFXTTARG = (0x23U << CKMD_HFXTTARG_Q1CAP_SHIFT) |
				(0x23U << CKMD_HFXTTARG_Q2CAP_SHIFT) |
				(0x03U << CKMD_HFXTTARG_IREF_SHIFT) |
				(0x12U << CKMD_HFXTTARG_AMPTHR_SHIFT) |
				(0x7FU << CKMD_HFXTTARG_IDAC_SHIFT) |
				(0x01U << CKMD_HFXTTARG_AMPHYST_SHIFT);
	}
}

/**@}*/
