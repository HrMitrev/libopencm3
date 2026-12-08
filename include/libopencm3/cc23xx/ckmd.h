/** @defgroup ckmd_defines CKMD Defines
 *
 * @brief <b>TI CC23xx Clock Management Domain (CKMD) and Watchdog Registers</b>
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

#ifndef LIBOPENCM3_CC23XX_CKMD_H
#define LIBOPENCM3_CC23XX_CKMD_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- CKMD registers ------------------------------------------------------ */

#define CKMD_DESC			MMIO32(CKMD_BASE + 0x000U)
#define CKMD_IMASK			MMIO32(CKMD_BASE + 0x044U)
#define CKMD_RIS			MMIO32(CKMD_BASE + 0x048U)
#define CKMD_MIS			MMIO32(CKMD_BASE + 0x04CU)
#define CKMD_ISET			MMIO32(CKMD_BASE + 0x050U)
#define CKMD_ICLR			MMIO32(CKMD_BASE + 0x054U)
#define CKMD_IMSET			MMIO32(CKMD_BASE + 0x058U)
#define CKMD_IMCLR			MMIO32(CKMD_BASE + 0x05CU)
#define CKMD_HFOSCCTL			MMIO32(CKMD_BASE + 0x080U)
#define CKMD_HFXTCTL			MMIO32(CKMD_BASE + 0x084U)
#define CKMD_LFOSCCTL			MMIO32(CKMD_BASE + 0x08CU)
#define CKMD_LFXTCTL			MMIO32(CKMD_BASE + 0x090U)
#define CKMD_LFQUALCTL			MMIO32(CKMD_BASE + 0x094U)
#define CKMD_LFINCCTL			MMIO32(CKMD_BASE + 0x098U)
#define CKMD_LFINCOVR			MMIO32(CKMD_BASE + 0x09CU)
#define CKMD_AMPADCCTL			MMIO32(CKMD_BASE + 0x0A0U)
#define CKMD_HFTRACKCTL			MMIO32(CKMD_BASE + 0x0A4U)
#define CKMD_LDOCTL			MMIO32(CKMD_BASE + 0x0A8U)
#define CKMD_NABIASCTL			MMIO32(CKMD_BASE + 0x0ACU)
#define CKMD_LFMONCTL			MMIO32(CKMD_BASE + 0x0B0U)
#define CKMD_LFCLKSEL			MMIO32(CKMD_BASE + 0x0C0U)
#define CKMD_TDCCLKSEL			MMIO32(CKMD_BASE + 0x0C4U)
#define CKMD_ADCCLKSEL			MMIO32(CKMD_BASE + 0x0C8U)
#define CKMD_LFCLKSTAT			MMIO32(CKMD_BASE + 0x0E0U)
#define CKMD_HFXTSTAT			MMIO32(CKMD_BASE + 0x0E4U)
#define CKMD_AMPADCSTAT			MMIO32(CKMD_BASE + 0x0E8U)
#define CKMD_TRACKSTAT			MMIO32(CKMD_BASE + 0x0ECU)
#define CKMD_AMPSTAT			MMIO32(CKMD_BASE + 0x0F0U)
#define CKMD_TRIM0			MMIO32(CKMD_BASE + 0x110U)
#define CKMD_TRIM1			MMIO32(CKMD_BASE + 0x114U)
#define CKMD_HFXTINIT			MMIO32(CKMD_BASE + 0x118U)
#define CKMD_HFXTTARG			MMIO32(CKMD_BASE + 0x11CU)
#define CKMD_HFXTDYN			MMIO32(CKMD_BASE + 0x120U)
#define CKMD_AMPCFG0			MMIO32(CKMD_BASE + 0x124U)
#define CKMD_AMPCFG1			MMIO32(CKMD_BASE + 0x128U)
#define CKMD_LOOPCFG			MMIO32(CKMD_BASE + 0x12CU)
#define CKMD_TDCCTL			MMIO32(CKMD_BASE + 0x200U)
#define CKMD_TDCSTAT			MMIO32(CKMD_BASE + 0x204U)
#define CKMD_TDCRESULT			MMIO32(CKMD_BASE + 0x208U)
#define CKMD_TDCSATCFG			MMIO32(CKMD_BASE + 0x20CU)
#define CKMD_TDCTRIGSRC			MMIO32(CKMD_BASE + 0x210U)
#define CKMD_TDCTRIGCNT			MMIO32(CKMD_BASE + 0x214U)
#define CKMD_TDCTRIGCNTLOAD		MMIO32(CKMD_BASE + 0x218U)
#define CKMD_TDCTRIGCNTCFG		MMIO32(CKMD_BASE + 0x21CU)
#define CKMD_WDTCNT			MMIO32(CKMD_BASE + 0x300U)
#define CKMD_WDTTEST			MMIO32(CKMD_BASE + 0x304U)
#define CKMD_WDTLOCK			MMIO32(CKMD_BASE + 0x308U)

/* --- CKMD interrupt bits (IMASK / RIS / MIS / ISET / ICLR / IMSET / IMCLR) */

#define CKMD_INT_HFXTGOOD		BIT0
#define CKMD_INT_HFXTFAULT		BIT1
#define CKMD_INT_HFXTAMPGOOD		BIT2
#define CKMD_INT_TRACKREFLOSS		BIT3
#define CKMD_INT_TRACKREFOOR		BIT4
#define CKMD_INT_ADCCOMPUPD		BIT5
#define CKMD_INT_ADCBIASUPD		BIT6
#define CKMD_INT_ADCPEAKUPD		BIT7
#define CKMD_INT_TDCDONE		BIT8
#define CKMD_INT_LFINCUPD		BIT9
#define CKMD_INT_LFCLKGOOD		BIT10
#define CKMD_INT_LFCLKOOR		BIT11
#define CKMD_INT_LFCLKLOSS		BIT12
#define CKMD_INT_PRELFEDGE		BIT13
#define CKMD_INT_AMPCTRLATTARG		BIT14
#define CKMD_INT_AMPSETTLED		BIT15
#define CKMD_INT_LFGEARRSTRT		BIT16
#define CKMD_INT_LFTICK			BIT17

/* --- CKMD_HFXTCTL / LFOSCCTL / LFXTCTL values ---------------------------- */

#define CKMD_HFXTCTL_HPBUFEN		BIT1
#define CKMD_HFXTCTL_EN			BIT0
#define CKMD_LFOSCCTL_EN		BIT0
#define CKMD_LFXTCTL_EN			BIT0

/* --- CKMD_LFINCCTL / CKMD_LFINCOVR values -------------------------------- */

#define CKMD_LFINCCTL_PREVENTSTBY	BIT31
#define CKMD_LFINCCTL_INT_SHIFT		8U
#define CKMD_LFINCCTL_INT_MASK		0x3FFFFFU

#define CKMD_LFINCOVR_OVERRIDE		BIT31
#define CKMD_LFINCOVR_LFINC_SHIFT	0U
#define CKMD_LFINCOVR_LFINC_MASK	0x3FFFFFU

/* --- CKMD_AMPADCCTL values ----------------------------------------------- */

#define CKMD_AMPADCCTL_SWOVR		BIT31
#define CKMD_AMPADCCTL_PEAKDETEN	BIT17
#define CKMD_AMPADCCTL_ADCEN		BIT16
#define CKMD_AMPADCCTL_SRCSEL_PEAK	BIT4
#define CKMD_AMPADCCTL_COMPSTRT		BIT1
#define CKMD_AMPADCCTL_SARSTRT		BIT0

/* --- CKMD_HFTRACKCTL values ---------------------------------------------- */

#define CKMD_HFTRACKCTL_EN		BIT31
#define CKMD_HFTRACKCTL_REFCLK_SHIFT	26U
#define CKMD_HFTRACKCTL_REFCLK_MASK	0x03U
#define CKMD_HFTRACKCTL_REFCLK_HFXT	(0U << CKMD_HFTRACKCTL_REFCLK_SHIFT)
#define CKMD_HFTRACKCTL_REFCLK_LRF	(1U << CKMD_HFTRACKCTL_REFCLK_SHIFT)
#define CKMD_HFTRACKCTL_REFCLK_GPI	(2U << CKMD_HFTRACKCTL_REFCLK_SHIFT)
#define CKMD_HFTRACKCTL_RATIO_SHIFT	0U
#define CKMD_HFTRACKCTL_RATIO_MASK	0x03FFFFFFU
#define CKMD_HFTRACKCTL_RATIO_REF48M	0x00400000U

/* --- CKMD_LDOCTL values -------------------------------------------------- */

#define CKMD_LDOCTL_SWOVR		BIT31
#define CKMD_LDOCTL_HFXTLVLEN		BIT4
#define CKMD_LDOCTL_STARTCTL		BIT3
#define CKMD_LDOCTL_START		BIT2
#define CKMD_LDOCTL_BYPASS		BIT1
#define CKMD_LDOCTL_EN			BIT0

/* --- CKMD_LFMONCTL / CKMD_LFCLKSEL / CKMD_TDCCLKSEL values --------------- */

#define CKMD_LFMONCTL_EN		BIT0

#define CKMD_LFCLKSEL_PRE_SHIFT		2U
#define CKMD_LFCLKSEL_PRE_MASK		0x03U
#define CKMD_LFCLKSEL_PRE_NONE		(0U << CKMD_LFCLKSEL_PRE_SHIFT)
#define CKMD_LFCLKSEL_PRE_LFOSC		(1U << CKMD_LFCLKSEL_PRE_SHIFT)
#define CKMD_LFCLKSEL_PRE_LFXT		(2U << CKMD_LFCLKSEL_PRE_SHIFT)
#define CKMD_LFCLKSEL_PRE_EXTLF		(3U << CKMD_LFCLKSEL_PRE_SHIFT)

#define CKMD_LFCLKSEL_MAIN_SHIFT	0U
#define CKMD_LFCLKSEL_MAIN_MASK		0x03U
#define CKMD_LFCLKSEL_MAIN_FAKE		0U
#define CKMD_LFCLKSEL_MAIN_LFOSC	1U
#define CKMD_LFCLKSEL_MAIN_LFXT		2U
#define CKMD_LFCLKSEL_MAIN_EXTLF	3U

#define CKMD_TDCCLKSEL_REFCLK_NONE	0U
#define CKMD_TDCCLKSEL_REFCLK_CLKSVT	1U
#define CKMD_TDCCLKSEL_REFCLK_CLKULL	2U
#define CKMD_TDCCLKSEL_REFCLK_GPI	3U

/* --- CKMD_LFCLKSTAT / AMPADCSTAT / AMPSTAT values ------------------------ */

#define CKMD_LFCLKSTAT_GOOD		BIT31
#define CKMD_LFCLKSTAT_FLTSETTLED	BIT25
#define CKMD_LFCLKSTAT_LFTICKSRC_FAKE	BIT24

#define CKMD_AMPADCSTAT_PEAKRAW_SHIFT	16U
#define CKMD_AMPADCSTAT_PEAKRAW_MASK	0x7FU
#define CKMD_AMPADCSTAT_BIAS_SHIFT	0U
#define CKMD_AMPADCSTAT_BIAS_MASK	0x7FU

#define CKMD_AMPSTAT_STATE_SHIFT	25U
#define CKMD_AMPSTAT_STATE_MASK		0x0FU
#define CKMD_AMPSTAT_STATE_RAMP0	(5U << CKMD_AMPSTAT_STATE_SHIFT)
#define CKMD_AMPSTAT_STATE_SETTLED	(15U << CKMD_AMPSTAT_STATE_SHIFT)

/* --- CKMD_TRIM1 / CKMD_AMPCFG1 values ------------------------------------ */

#define CKMD_TRIM1_NABIAS_LFOSC		BIT15

#define CKMD_AMPCFG1_INTERVAL_SHIFT	0U
#define CKMD_AMPCFG1_INTERVAL_MASK	0x0FFFU

/* --- CKMD_HFXTINIT field shifts and unshifted masks ---------------------- */

#define CKMD_HFXTINIT_AMPTHR_SHIFT	23U
#define CKMD_HFXTINIT_AMPTHR_MASK	0x7FU
#define CKMD_HFXTINIT_IDAC_SHIFT	16U
#define CKMD_HFXTINIT_IDAC_MASK		0x7FU
#define CKMD_HFXTINIT_IREF_SHIFT	12U
#define CKMD_HFXTINIT_IREF_MASK		0x0FU
#define CKMD_HFXTINIT_Q2CAP_SHIFT	6U
#define CKMD_HFXTINIT_Q2CAP_MASK	0x3FU
#define CKMD_HFXTINIT_Q1CAP_SHIFT	0U
#define CKMD_HFXTINIT_Q1CAP_MASK	0x3FU

/* --- CKMD_HFXTTARG field shifts and unshifted masks ---------------------- */

#define CKMD_HFXTTARG_AMPHYST_SHIFT	30U
#define CKMD_HFXTTARG_AMPHYST_MASK	0x03U
#define CKMD_HFXTTARG_AMPTHR_SHIFT	23U
#define CKMD_HFXTTARG_AMPTHR_MASK	0x7FU
#define CKMD_HFXTTARG_IDAC_SHIFT	16U
#define CKMD_HFXTTARG_IDAC_MASK		0x7FU
#define CKMD_HFXTTARG_IREF_SHIFT	12U
#define CKMD_HFXTTARG_IREF_MASK		0x0FU
#define CKMD_HFXTTARG_Q2CAP_SHIFT	6U
#define CKMD_HFXTTARG_Q2CAP_MASK	0x3FU
#define CKMD_HFXTTARG_Q1CAP_SHIFT	0U
#define CKMD_HFXTTARG_Q1CAP_MASK	0x3FU

/* --- CKMD TDC registers values ------------------------------------------- */

#define CKMD_TDCCTL_CMD_CLR_RESULT	0U
#define CKMD_TDCCTL_CMD_RUN_SYNC_START	1U
#define CKMD_TDCCTL_CMD_RUN		2U
#define CKMD_TDCCTL_CMD_ABORT		3U

#define CKMD_TDCTRIGSRC_STOP_POL_LOW	BIT15
#define CKMD_TDCTRIGSRC_STOP_SRC_SHIFT	8U
#define CKMD_TDCTRIGSRC_STOP_SRC_LFOSC	(1U << CKMD_TDCTRIGSRC_STOP_SRC_SHIFT)
#define CKMD_TDCTRIGSRC_STOP_SRC_LFXT	(2U << CKMD_TDCTRIGSRC_STOP_SRC_SHIFT)
#define CKMD_TDCTRIGSRC_START_POL_LOW	BIT7
#define CKMD_TDCTRIGSRC_START_SRC_SHIFT	0U
#define CKMD_TDCTRIGSRC_START_SRC_LFOSC	1U
#define CKMD_TDCTRIGSRC_START_SRC_LFXT	2U

#define CKMD_TDCTRIGCNTCFG_EN		BIT0

/* --- CKMD Watchdog values ------------------------------------------------ */

#define CKMD_WDTTEST_STALLEN		BIT0
#define CKMD_WDTLOCK_UNLOCK_KEY		0x1ACCE551U

BEGIN_DECLS

void ckmd_wdt_unlock(void);
void ckmd_wdt_lock(void);
uint32_t ckmd_wdt_get_counter(void);
void ckmd_wdt_set_counter(uint32_t ticks);
void ckmd_wdt_set_debug_stall(bool stall_on_halt);

void ckmd_enable_interrupts(uint32_t mask);
void ckmd_disable_interrupts(uint32_t mask);
void ckmd_clear_interrupts(uint32_t mask);
uint32_t ckmd_get_raw_interrupt_status(void);
uint32_t ckmd_get_masked_interrupt_status(void);

void ckmd_set_target_iref_trim(uint32_t iref);
uint32_t ckmd_get_target_iref_trim(void);
void ckmd_disable_periodic_amp_adjust(void);
void ckmd_start_hfxt(void);
void ckmd_stop_hfxt(void);
void ckmd_clear_ldo_swovr(void);
void ckmd_start_cont_hfxt_amp_meas(void);
void ckmd_stop_cont_hfxt_amp_meas(void);
uint32_t ckmd_get_hfxt_amp_meas(void);
void ckmd_force_hfxt_ramp1(uint32_t max_iref);

void ckmd_enable_hftrack(uint32_t refclk);
void ckmd_restart_hftrack(void);

void ckmd_start_lfosc(void);
void ckmd_start_lfxt(void);
void ckmd_select_lfclk(uint32_t sel);
void ckmd_set_lfinc_int(uint32_t val);
void ckmd_set_lfinc_override(uint32_t val);
void ckmd_enable_lfmon(void);
bool ckmd_is_lfinc_filter_settled(void);

void ckmd_tdc_start(uint32_t trig_src, uint32_t count);
void ckmd_tdc_restart(void);
uint32_t ckmd_tdc_get_result(void);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_CKMD_H */
