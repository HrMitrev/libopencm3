/** @defgroup lpcmp_defines LPCMP Defines
 *
 * @brief <b>TI CC23xx Low-Power Comparator (LPCMP)
 * Registers and API</b>
 *
 * @ingroup CC23xx_defines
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

#ifndef LIBOPENCM3_CC23XX_LPCMP_H
#define LIBOPENCM3_CC23XX_LPCMP_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/sys0.h>

/**@{*/

/* --- SYS0_LPCMPCFG register fields --------------------------------------- */

/** Hysteresis polarity spare bit */
#define SYS0_LPCMPCFG_HYSPOL		BIT30

/** ATEST mux configuration (write-protected on production devices) */
#define SYS0_LPCMPCFG_ATESTMUX_SHIFT	28U
#define SYS0_LPCMPCFG_ATESTMUX_MASK	0x30000000U
#define SYS0_LPCMPCFG_ATESTMUX_OFF	(0U << 28U)
#define SYS0_LPCMPCFG_ATESTMUX_COMPOUT	(1U << 28U)
#define SYS0_LPCMPCFG_ATESTMUX_VIN_NEG	(2U << 28U)
#define SYS0_LPCMPCFG_ATESTMUX_IBIASOUT	(3U << 28U)

/** Event flag (cleared by writing 0) */
#define SYS0_LPCMPCFG_EVTIFG		BIT24
/** Enable comparator output on device pin */
#define SYS0_LPCMPCFG_COUTEN		BIT21
/** Raw comparator output status (read-only: 1 = high, 0 = low) */
#define SYS0_LPCMPCFG_COUT		BIT20
/** Enable wakeup from standby on comparator event */
#define SYS0_LPCMPCFG_WUENSB		BIT18
/** Enable event generation to ULL event fabric */
#define SYS0_LPCMPCFG_EVTEN		BIT17
/** Event edge polarity (1 = falling edge, 0 = rising edge) */
#define SYS0_LPCMPCFG_EDGCFG		BIT16
#define SYS0_LPCMPCFG_EDGCFG_RISE	0x00000000U
#define SYS0_LPCMPCFG_EDGCFG_FALL	BIT16

/** Negative input selection (bits [14:12]) */
#define SYS0_LPCMPCFG_NSEL_SHIFT	12U
#define SYS0_LPCMPCFG_NSEL_MASK		0x00007000U
#define SYS0_LPCMPCFG_NSEL_OPEN		(0U << 12U)
#define SYS0_LPCMPCFG_NSEL_VA_PAD_A2	(1U << 12U)
#define SYS0_LPCMPCFG_NSEL_VA_PAD_A3	(2U << 12U)
#define SYS0_LPCMPCFG_NSEL_VDDA		(3U << 12U)
#define SYS0_LPCMPCFG_NSEL_VDDD		(4U << 12U)

/** Positive input selection (bits [11:8]) */
#define SYS0_LPCMPCFG_PSEL_SHIFT	8U
#define SYS0_LPCMPCFG_PSEL_MASK		0x00000F00U
#define SYS0_LPCMPCFG_PSEL_OPEN		(0U << 8U)
#define SYS0_LPCMPCFG_PSEL_VA_PAD_A1	(1U << 8U)
#define SYS0_LPCMPCFG_PSEL_VA_PAD_A2	(2U << 8U)
#define SYS0_LPCMPCFG_PSEL_VA_PAD_A3	(3U << 8U)
#define SYS0_LPCMPCFG_PSEL_VR_ATEST_A0	(4U << 8U)
#define SYS0_LPCMPCFG_PSEL_VR_ATEST_A1	(5U << 8U)
#define SYS0_LPCMPCFG_PSEL_VA_ATEST_A0	(6U << 8U)
#define SYS0_LPCMPCFG_PSEL_VA_ATEST_A1	(7U << 8U)
#define SYS0_LPCMPCFG_PSEL_VDDA		(8U << 8U)

/** Hysteresis level selection (bits [7:5], 0 = disabled, 1..7 = enabled) */
#define SYS0_LPCMPCFG_HYSSEL_SHIFT	5U
#define SYS0_LPCMPCFG_HYSSEL_MASK	0x000000E0U

/** Voltage divider path (1 = positive input, 0 = negative input) */
#define SYS0_LPCMPCFG_DIVPATH		BIT4
#define SYS0_LPCMPCFG_DIVPATH_NSIDE	0x00000000U
#define SYS0_LPCMPCFG_DIVPATH_PSIDE	BIT4

/** Reference voltage divider ratio (bits [3:1]) */
#define SYS0_LPCMPCFG_DIV_SHIFT		1U
#define SYS0_LPCMPCFG_DIV_MASK		0x0000000EU
#define SYS0_LPCMPCFG_DIV_1_1		(0U << 1U)
#define SYS0_LPCMPCFG_DIV_3_4		(1U << 1U)
#define SYS0_LPCMPCFG_DIV_1_2		(2U << 1U)
#define SYS0_LPCMPCFG_DIV_1_3		(3U << 1U)
#define SYS0_LPCMPCFG_DIV_1_4		(4U << 1U)

/** Comparator enable */
#define SYS0_LPCMPCFG_EN		BIT0

/* --- Convenience configuration constants --------------------------------- */

/** @defgroup lpcmp_div_path LPCMP voltage divider path
 * @{*/
#define LPCMP_DIVPATH_NEG		SYS0_LPCMPCFG_DIVPATH_NSIDE
#define LPCMP_DIVPATH_POS		SYS0_LPCMPCFG_DIVPATH_PSIDE
/**@}*/

/** @defgroup lpcmp_div_ratio LPCMP voltage divider ratio
 * @{*/
#define LPCMP_DIV_1_1			SYS0_LPCMPCFG_DIV_1_1
#define LPCMP_DIV_3_4			SYS0_LPCMPCFG_DIV_3_4
#define LPCMP_DIV_1_2			SYS0_LPCMPCFG_DIV_1_2
#define LPCMP_DIV_1_3			SYS0_LPCMPCFG_DIV_1_3
#define LPCMP_DIV_1_4			SYS0_LPCMPCFG_DIV_1_4
/**@}*/

/** @defgroup lpcmp_polarity LPCMP event edge polarity
 * @{*/
#define LPCMP_POLARITY_RISE		SYS0_LPCMPCFG_EDGCFG_RISE
#define LPCMP_POLARITY_FALL		SYS0_LPCMPCFG_EDGCFG_FALL
/**@}*/

/** @defgroup lpcmp_neg_input LPCMP negative input sources
 * @{*/
#define LPCMP_NEG_INPUT_OPEN		SYS0_LPCMPCFG_NSEL_OPEN
#define LPCMP_NEG_INPUT_A2		SYS0_LPCMPCFG_NSEL_VA_PAD_A2
#define LPCMP_NEG_INPUT_A3		SYS0_LPCMPCFG_NSEL_VA_PAD_A3
#define LPCMP_NEG_INPUT_VDDS		SYS0_LPCMPCFG_NSEL_VDDA
#define LPCMP_NEG_INPUT_VDDD		SYS0_LPCMPCFG_NSEL_VDDD
/**@}*/

/** @defgroup lpcmp_pos_input LPCMP positive input sources
 * @{*/
#define LPCMP_POS_INPUT_OPEN		SYS0_LPCMPCFG_PSEL_OPEN
#define LPCMP_POS_INPUT_A1		SYS0_LPCMPCFG_PSEL_VA_PAD_A1
#define LPCMP_POS_INPUT_A2		SYS0_LPCMPCFG_PSEL_VA_PAD_A2
#define LPCMP_POS_INPUT_A3		SYS0_LPCMPCFG_PSEL_VA_PAD_A3
#define LPCMP_POS_INPUT_VDDS		SYS0_LPCMPCFG_PSEL_VDDA
/**@}*/

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void lpcmp_enable(void);
void lpcmp_disable(void);
void lpcmp_enable_event(void);
void lpcmp_disable_event(void);
void lpcmp_clear_event(void);
bool lpcmp_event_flag_is_set(void);
void lpcmp_enable_wakeup(void);
void lpcmp_disable_wakeup(void);
void lpcmp_enable_output_pin(void);
void lpcmp_disable_output_pin(void);
bool lpcmp_is_output_high(void);

void lpcmp_select_positive_input(uint32_t input);
void lpcmp_select_negative_input(uint32_t input);
void lpcmp_set_polarity(uint32_t polarity);
void lpcmp_set_divider_ratio(uint32_t ratio);
void lpcmp_set_divider_path(uint32_t path);
void lpcmp_set_hysteresis(uint8_t level);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_LPCMP_H */
