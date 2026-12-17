/** @defgroup ckmd_defines CKMD Defines
 *
 * @brief <b>TI CC23xx Clock Management Digital (CKMD) Registers and API</b>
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

/** Module Description Register */
#define CKMD_DESC			MMIO32(CKMD_BASE + 0x000U)
/** Interrupt Mask Register */
#define CKMD_IMASK			MMIO32(CKMD_BASE + 0x044U)
/** Raw Interrupt Status Register */
#define CKMD_RIS			MMIO32(CKMD_BASE + 0x048U)
/** Masked Interrupt Status Register */
#define CKMD_MIS			MMIO32(CKMD_BASE + 0x04CU)
/** Interrupt Set Register */
#define CKMD_ISET			MMIO32(CKMD_BASE + 0x050U)
/** Interrupt Clear Register */
#define CKMD_ICLR			MMIO32(CKMD_BASE + 0x054U)
/** Interrupt Mask Set Register */
#define CKMD_IMSET			MMIO32(CKMD_BASE + 0x058U)
/** Interrupt Mask Clear Register */
#define CKMD_IMCLR			MMIO32(CKMD_BASE + 0x05CU)

/** HFOSC Control Register */
#define CKMD_HFOSCCTL			MMIO32(CKMD_BASE + 0x080U)
/** HFXT Control Register */
#define CKMD_HFXTCTL			MMIO32(CKMD_BASE + 0x084U)
/** LFOSC Control Register */
#define CKMD_LFOSCCTL			MMIO32(CKMD_BASE + 0x08CU)
/** LFXT Control Register */
#define CKMD_LFXTCTL			MMIO32(CKMD_BASE + 0x090U)
/** LF Clock Qualification Control Register */
#define CKMD_LFQUALCTL			MMIO32(CKMD_BASE + 0x094U)
/** LF Time Increment Filter Control Register */
#define CKMD_LFINCCTL			MMIO32(CKMD_BASE + 0x098U)
/** LF Time Increment Override Register */
#define CKMD_LFINCOVR			MMIO32(CKMD_BASE + 0x09CU)
/** HFXT Amplitude ADC Control Register */
#define CKMD_AMPADCCTL			MMIO32(CKMD_BASE + 0x0A0U)
/** HFOSC Tracking Loop Control Register */
#define CKMD_HFTRACKCTL			MMIO32(CKMD_BASE + 0x0A4U)
/** CKMD LDO Control Register */
#define CKMD_LDOCTL			MMIO32(CKMD_BASE + 0x0A8U)
/** Nanoamp-Bias Control Register */
#define CKMD_NABIASCTL			MMIO32(CKMD_BASE + 0x0ACU)
/** LF Clock Monitor Control Register */
#define CKMD_LFMONCTL			MMIO32(CKMD_BASE + 0x0B0U)

/** LF Clock Source Selection Register */
#define CKMD_LFCLKSEL			MMIO32(CKMD_BASE + 0x0C0U)
/** TDC Reference Clock Selection Register */
#define CKMD_TDCCLKSEL			MMIO32(CKMD_BASE + 0x0C4U)
/** ADC Clock Source Selection Register */
#define CKMD_ADCCLKSEL			MMIO32(CKMD_BASE + 0x0C8U)

/** LF Clock Status Register */
#define CKMD_LFCLKSTAT			MMIO32(CKMD_BASE + 0x0E0U)
/** HFXT Status Register */
#define CKMD_HFXTSTAT			MMIO32(CKMD_BASE + 0x0E4U)
/** HFXT Amplitude ADC Status Register */
#define CKMD_AMPADCSTAT			MMIO32(CKMD_BASE + 0x0E8U)
/** HFOSC Tracking Loop Status Register */
#define CKMD_TRACKSTAT			MMIO32(CKMD_BASE + 0x0ECU)
/** HFXT Amplitude Compensation Status Register */
#define CKMD_AMPSTAT			MMIO32(CKMD_BASE + 0x0F0U)

/** Analog Test Bus Control Register 0 */
#define CKMD_ATBCTL0			MMIO32(CKMD_BASE + 0x100U)
/** Analog Test Bus Control Register 1 */
#define CKMD_ATBCTL1			MMIO32(CKMD_BASE + 0x104U)
/** Digital Test Bus Control Register */
#define CKMD_DTBCTL			MMIO32(CKMD_BASE + 0x108U)

/** Internal Trim Register 0 */
#define CKMD_TRIM0			MMIO32(CKMD_BASE + 0x110U)
/** Internal Trim Register 1 */
#define CKMD_TRIM1			MMIO32(CKMD_BASE + 0x114U)
/** Initial Values for HFXT Ramping Register */
#define CKMD_HFXTINIT			MMIO32(CKMD_BASE + 0x118U)
/** Target Values for HFXT Ramping Register */
#define CKMD_HFXTTARG			MMIO32(CKMD_BASE + 0x11CU)
/** Alternative Dynamic Target Values for HFXT Register */
#define CKMD_HFXTDYN			MMIO32(CKMD_BASE + 0x120U)
/** Amplitude Compensation Configuration Register 0 */
#define CKMD_AMPCFG0			MMIO32(CKMD_BASE + 0x124U)
/** Amplitude Compensation Configuration Register 1 */
#define CKMD_AMPCFG1			MMIO32(CKMD_BASE + 0x128U)
/** Tracking Loop Configuration Register */
#define CKMD_LOOPCFG			MMIO32(CKMD_BASE + 0x12CU)

/** Time-to-Digital Converter Control Register */
#define CKMD_TDCCTL			MMIO32(CKMD_BASE + 0x200U)
/** TDC Status Register */
#define CKMD_TDCSTAT			MMIO32(CKMD_BASE + 0x204U)
/** TDC Measurement Result Register */
#define CKMD_TDCRESULT			MMIO32(CKMD_BASE + 0x208U)
/** TDC Saturation Limit Configuration Register */
#define CKMD_TDCSATCFG			MMIO32(CKMD_BASE + 0x20CU)
/** TDC Start/Stop Trigger Source Register */
#define CKMD_TDCTRIGSRC			MMIO32(CKMD_BASE + 0x210U)
/** TDC Stop-Counter Current Value Register */
#define CKMD_TDCTRIGCNT			MMIO32(CKMD_BASE + 0x214U)
/** TDC Stop-Counter Load Value Register */
#define CKMD_TDCTRIGCNTLOAD		MMIO32(CKMD_BASE + 0x218U)
/** TDC Stop-Counter Configuration Register */
#define CKMD_TDCTRIGCNTCFG		MMIO32(CKMD_BASE + 0x21CU)
/** TDC Prescaler Control Register */
#define CKMD_TDCPRECTL			MMIO32(CKMD_BASE + 0x220U)
/** TDC Prescaler Counter Register */
#define CKMD_TDCPRECNTR			MMIO32(CKMD_BASE + 0x224U)

/** Watchdog Counter Value Register */
#define CKMD_WDTCNT			MMIO32(CKMD_BASE + 0x300U)
/** Watchdog Test Mode Register */
#define CKMD_WDTTEST			MMIO32(CKMD_BASE + 0x304U)
/** Watchdog Lock Register */
#define CKMD_WDTLOCK			MMIO32(CKMD_BASE + 0x308U)

/* --- Interrupt flags (IMASK / RIS / MIS / ISET / ICLR / IMSET / IMCLR) --- */

/** @defgroup ckmd_int CKMD interrupt flags
 * @{*/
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
#define CKMD_INT_ALL			0x0003FFFFU
/**@}*/

/* --- CKMD_HFOSCCTL fields ------------------------------------------------ */

#define CKMD_HFOSCCTL_PW_SHIFT		24U
#define CKMD_HFOSCCTL_PW_MASK		0xFF000000U
#define CKMD_HFOSCCTL_CLKSVTOVR		BIT8
#define CKMD_HFOSCCTL_FORCEOFF		BIT1
#define CKMD_HFOSCCTL_QUALBYP		BIT0

/* --- CKMD_HFXTCTL fields ------------------------------------------------- */

#define CKMD_HFXTCTL_AMPOVR		BIT31
#define CKMD_HFXTCTL_BIASEN		BIT26
#define CKMD_HFXTCTL_LPBUFEN		BIT25
#define CKMD_HFXTCTL_INJECT		BIT24
#define CKMD_HFXTCTL_QUALBYP		BIT23
#define CKMD_HFXTCTL_QUALDLY_SHIFT	8U
#define CKMD_HFXTCTL_QUALDLY_MASK	0x000FFF00U
#define CKMD_HFXTCTL_TCXOMODE		BIT7
#define CKMD_HFXTCTL_TCXOTYPE		BIT6
#define CKMD_HFXTCTL_TCXOTYPE_CLIPPEDSINE 0x00000000U
#define CKMD_HFXTCTL_TCXOTYPE_CMOS	BIT6
#define CKMD_HFXTCTL_AUTOEN		BIT2
#define CKMD_HFXTCTL_HPBUFEN		BIT1
#define CKMD_HFXTCTL_EN			BIT0

/* --- CKMD_LFOSCCTL / CKMD_LFXTCTL / CKMD_NABIASCTL / CKMD_LFMONCTL ------- */

#define CKMD_LFOSCCTL_EN		BIT0

#define CKMD_LFXTCTL_LEAKCOMP_SHIFT	13U
#define CKMD_LFXTCTL_LEAKCOMP_MASK	0x00006000U
#define CKMD_LFXTCTL_LEAKCOMP_FULL	0x00000000U
#define CKMD_LFXTCTL_LEAKCOMP_HALF	0x00002000U
#define CKMD_LFXTCTL_LEAKCOMP_OFF	0x00006000U
#define CKMD_LFXTCTL_BUFBIAS		BIT12
#define CKMD_LFXTCTL_AMPBIAS_SHIFT	8U
#define CKMD_LFXTCTL_AMPBIAS_MASK	0x00000F00U
#define CKMD_LFXTCTL_BIASBOOST_SHIFT	6U
#define CKMD_LFXTCTL_BIASBOOST_MASK	0x000000C0U
#define CKMD_LFXTCTL_REGBIAS_SHIFT	4U
#define CKMD_LFXTCTL_REGBIAS_MASK	0x00000030U
#define CKMD_LFXTCTL_HPBUFEN		BIT2
#define CKMD_LFXTCTL_AMPREGMODE		BIT1
#define CKMD_LFXTCTL_EN			BIT0

#define CKMD_NABIASCTL_EN		BIT0
#define CKMD_LFMONCTL_EN		BIT0

/* --- CKMD_LFQUALCTL fields ----------------------------------------------- */

#define CKMD_LFQUALCTL_MAXERR_SHIFT	8U
#define CKMD_LFQUALCTL_MAXERR_MASK	0x00003F00U
#define CKMD_LFQUALCTL_CONSEC_SHIFT	0U
#define CKMD_LFQUALCTL_CONSEC_MASK	0x000000FFU

/* --- CKMD_LFINCCTL / CKMD_LFINCOVR fields -------------------------------- */

#define CKMD_LFINCCTL_PREVENTSTBY	BIT31
#define CKMD_LFINCCTL_INT_SHIFT		8U
#define CKMD_LFINCCTL_INT_MASK		0x3FFFFF00U
#define CKMD_LFINCCTL_STOPGEAR		BIT7
#define CKMD_LFINCCTL_ERRTHR_SHIFT	5U
#define CKMD_LFINCCTL_ERRTHR_MASK	0x00000060U
#define CKMD_LFINCCTL_ERRTHR_LARGE	0x00000000U
#define CKMD_LFINCCTL_ERRTHR_MIDLARGE	0x00000020U
#define CKMD_LFINCCTL_ERRTHR_MIDSMALL	0x00000040U
#define CKMD_LFINCCTL_ERRTHR_SMALL	0x00000060U
#define CKMD_LFINCCTL_GEARRSTRT_SHIFT	3U
#define CKMD_LFINCCTL_GEARRSTRT_MASK	0x00000018U
#define CKMD_LFINCCTL_GEARRSTRT_NEVER	0x00000000U
#define CKMD_LFINCCTL_GEARRSTRT_ONETHR	0x00000008U
#define CKMD_LFINCCTL_GEARRSTRT_TWOTHR	0x00000010U
#define CKMD_LFINCCTL_SOFTRSTRT		BIT2

#define CKMD_LFINCOVR_OVERRIDE		BIT31
#define CKMD_LFINCOVR_LFINC_SHIFT	0U
#define CKMD_LFINCOVR_LFINC_MASK	0x003FFFFFU
/** Nominal 32.768 kHz LFXT period in Q16 microseconds (30.5176 * 2^16) */
#define CKMD_LFINC_32768HZ_Q16		0x001E8480U

/* --- CKMD_AMPADCCTL / CKMD_AMPADCSTAT fields ----------------------------- */

#define CKMD_AMPADCCTL_SWOVR		BIT31
#define CKMD_AMPADCCTL_PEAKDETEN	BIT17
#define CKMD_AMPADCCTL_ADCEN		BIT16
#define CKMD_AMPADCCTL_COMPVAL_SHIFT	8U
#define CKMD_AMPADCCTL_COMPVAL_MASK	0x00007F00U
#define CKMD_AMPADCCTL_SRCSEL		BIT4
#define CKMD_AMPADCCTL_SRCSEL_BIAS	0x00000000U
#define CKMD_AMPADCCTL_SRCSEL_PEAK	BIT4
#define CKMD_AMPADCCTL_COMPSTRT		BIT1
#define CKMD_AMPADCCTL_SARSTRT		BIT0

#define CKMD_AMPADCSTAT_COMPOUT		BIT24
#define CKMD_AMPADCSTAT_PEAKRAW_SHIFT	16U
#define CKMD_AMPADCSTAT_PEAKRAW_MASK	0x007F0000U
#define CKMD_AMPADCSTAT_PEAK_SHIFT	8U
#define CKMD_AMPADCSTAT_PEAK_MASK	0x0000FF00U
#define CKMD_AMPADCSTAT_BIAS_SHIFT	0U
#define CKMD_AMPADCSTAT_BIAS_MASK	0x0000007FU

/* --- CKMD_HFTRACKCTL / CKMD_TRACKSTAT fields ----------------------------- */

#define CKMD_HFTRACKCTL_EN		BIT31
#define CKMD_HFTRACKCTL_DSMBYP		BIT30
#define CKMD_HFTRACKCTL_REFCLK_SHIFT	26U
#define CKMD_HFTRACKCTL_REFCLK_MASK	0x0C000000U
#define CKMD_HFTRACKCTL_REFCLK_HFXT	0x00000000U
#define CKMD_HFTRACKCTL_REFCLK_LRF	0x04000000U
#define CKMD_HFTRACKCTL_REFCLK_GPI	0x08000000U
#define CKMD_HFTRACKCTL_RATIO_SHIFT	0U
#define CKMD_HFTRACKCTL_RATIO_MASK	0x03FFFFFFU
#define CKMD_HFTRACKCTL_RATIO_REF48M	0x00400000U
#define CKMD_HFTRACKCTL_RATIO_REF8M	0x01800000U
#define CKMD_HFTRACKCTL_RATIO_REF4M	0x03000000U

#define CKMD_TRACKSTAT_LOOPERRVLD	BIT31
#define CKMD_TRACKSTAT_LOOPERR_SHIFT	16U
#define CKMD_TRACKSTAT_LOOPERR_MASK	0x3FFF0000U
#define CKMD_TRACKSTAT_FINETRIM_SHIFT	0U
#define CKMD_TRACKSTAT_FINETRIM_MASK	0x00001FFFU

/* --- CKMD_LDOCTL fields -------------------------------------------------- */

#define CKMD_LDOCTL_SWOVR		BIT31
#define CKMD_LDOCTL_HFXTLVLEN		BIT4
#define CKMD_LDOCTL_STARTCTL		BIT3
#define CKMD_LDOCTL_START		BIT2
#define CKMD_LDOCTL_BYPASS		BIT1
#define CKMD_LDOCTL_EN			BIT0

/* --- CKMD_LFCLKSEL / CKMD_TDCCLKSEL / CKMD_ADCCLKSEL fields -------------- */

#define CKMD_LFCLKSEL_PRE_SHIFT		2U
#define CKMD_LFCLKSEL_PRE_MASK		0x0000000CU
#define CKMD_LFCLKSEL_PRE_NONE		0x00000000U
#define CKMD_LFCLKSEL_PRE_LFOSC		0x00000004U
#define CKMD_LFCLKSEL_PRE_LFXT		0x00000008U
#define CKMD_LFCLKSEL_PRE_EXTLF		0x0000000CU

#define CKMD_LFCLKSEL_MAIN_SHIFT	0U
#define CKMD_LFCLKSEL_MAIN_MASK		0x00000003U
#define CKMD_LFCLKSEL_MAIN_FAKE		0x00000000U
#define CKMD_LFCLKSEL_MAIN_LFOSC	0x00000001U
#define CKMD_LFCLKSEL_MAIN_LFXT		0x00000002U
#define CKMD_LFCLKSEL_MAIN_EXTLF	0x00000003U

#define CKMD_TDCCLKSEL_REFCLK_SHIFT	0U
#define CKMD_TDCCLKSEL_REFCLK_MASK	0x00000003U
#define CKMD_TDCCLKSEL_REFCLK_NONE	0x00000000U
#define CKMD_TDCCLKSEL_REFCLK_CLKSVT	0x00000001U
#define CKMD_TDCCLKSEL_REFCLK_CLKULL	0x00000002U
#define CKMD_TDCCLKSEL_REFCLK_GPI	0x00000003U

#define CKMD_ADCCLKSEL_SRC_SHIFT	0U
#define CKMD_ADCCLKSEL_SRC_MASK		0x00000003U
#define CKMD_ADCCLKSEL_SRC_CLKSVT	0x00000000U
#define CKMD_ADCCLKSEL_SRC_HFXT		0x00000001U

/* --- CKMD_LFCLKSTAT / CKMD_HFXTSTAT / CKMD_AMPSTAT fields ---------------- */

#define CKMD_LFCLKSTAT_GOOD		BIT31
#define CKMD_LFCLKSTAT_FLTSETTLED	BIT25
#define CKMD_LFCLKSTAT_LFTICKSRC	BIT24
#define CKMD_LFCLKSTAT_LFTICKSRC_LFCLK	0x00000000U
#define CKMD_LFCLKSTAT_LFTICKSRC_FAKE	BIT24
#define CKMD_LFCLKSTAT_LFINCSRC_SHIFT	22U
#define CKMD_LFCLKSTAT_LFINCSRC_MASK	0x00C00000U
#define CKMD_LFCLKSTAT_LFINCSRC_MEAS	0x00000000U
#define CKMD_LFCLKSTAT_LFINCSRC_AVG	0x00400000U
#define CKMD_LFCLKSTAT_LFINCSRC_OVERRIDE 0x00800000U
#define CKMD_LFCLKSTAT_LFINCSRC_FAKE	0x00C00000U
#define CKMD_LFCLKSTAT_LFINC_SHIFT	0U
#define CKMD_LFCLKSTAT_LFINC_MASK	0x003FFFFFU

#define CKMD_HFXTSTAT_STARTUPTIME_SHIFT	16U
#define CKMD_HFXTSTAT_STARTUPTIME_MASK	0x7FFF0000U
#define CKMD_HFXTSTAT_FAULT		BIT1
#define CKMD_HFXTSTAT_GOOD		BIT0

#define CKMD_AMPSTAT_STATE_SHIFT	25U
#define CKMD_AMPSTAT_STATE_MASK		0x1E000000U
#define CKMD_AMPSTAT_STATE_IDLE		0x00000000U
#define CKMD_AMPSTAT_STATE_LDOSTART	0x02000000U
#define CKMD_AMPSTAT_STATE_SHUTDN1	0x04000000U
#define CKMD_AMPSTAT_STATE_INJECT	0x06000000U
#define CKMD_AMPSTAT_STATE_RAMP1	0x08000000U
#define CKMD_AMPSTAT_STATE_RAMP0	0x0A000000U
#define CKMD_AMPSTAT_STATE_UPDATEDN	0x0C000000U
#define CKMD_AMPSTAT_STATE_INJWAIT	0x0E000000U
#define CKMD_AMPSTAT_STATE_SHUTDN0	0x14000000U
#define CKMD_AMPSTAT_STATE_TCXOMODE	0x18000000U
#define CKMD_AMPSTAT_STATE_UPDATEUP	0x1C000000U
#define CKMD_AMPSTAT_STATE_SETTLED	0x1E000000U
#define CKMD_AMPSTAT_IDAC_SHIFT		18U
#define CKMD_AMPSTAT_IDAC_MASK		0x01FC0000U
#define CKMD_AMPSTAT_IREF_SHIFT		14U
#define CKMD_AMPSTAT_IREF_MASK		0x0003C000U
#define CKMD_AMPSTAT_Q2CAP_SHIFT	8U
#define CKMD_AMPSTAT_Q2CAP_MASK		0x00003F00U
#define CKMD_AMPSTAT_Q1CAP_SHIFT	2U
#define CKMD_AMPSTAT_Q1CAP_MASK		0x000000FCU
#define CKMD_AMPSTAT_CTRLATTARGET	BIT1
#define CKMD_AMPSTAT_AMPGOOD		BIT0

/* --- CKMD_TRIM0 / CKMD_TRIM1 fields -------------------------------------- */

#define CKMD_TRIM0_HFOSC_CAP_SHIFT	5U
#define CKMD_TRIM0_HFOSC_CAP_MASK	0x000001E0U
#define CKMD_TRIM0_HFOSC_COARSE_SHIFT	0U
#define CKMD_TRIM0_HFOSC_COARSE_MASK	0x0000001FU

#define CKMD_TRIM1_HFXTSLICER_SHIFT	30U
#define CKMD_TRIM1_HFXTSLICER_MASK	0xC0000000U
#define CKMD_TRIM1_PEAKIBIAS_SHIFT	28U
#define CKMD_TRIM1_PEAKIBIAS_MASK	0x30000000U
#define CKMD_TRIM1_NABIAS_UDIGLDO	BIT27
#define CKMD_TRIM1_LDOBW_SHIFT		24U
#define CKMD_TRIM1_LDOBW_MASK		0x07000000U
#define CKMD_TRIM1_LDOFB_SHIFT		20U
#define CKMD_TRIM1_LDOFB_MASK		0x00F00000U
#define CKMD_TRIM1_LFDLY_SHIFT		16U
#define CKMD_TRIM1_LFDLY_MASK		0x000F0000U
#define CKMD_TRIM1_NABIAS_LFOSC		BIT15
#define CKMD_TRIM1_NABIAS_RES_SHIFT	8U
#define CKMD_TRIM1_NABIAS_RES_MASK	0x00007F00U
#define CKMD_TRIM1_LFOSC_CAP_SHIFT	0U
#define CKMD_TRIM1_LFOSC_CAP_MASK	0x000000FFU

/* --- CKMD_HFXTINIT / CKMD_HFXTTARG / CKMD_HFXTDYN fields ----------------- */

#define CKMD_HFXTINIT_AMPTHR_SHIFT	23U
#define CKMD_HFXTINIT_AMPTHR_MASK	0x3F800000U
#define CKMD_HFXTINIT_IDAC_SHIFT	16U
#define CKMD_HFXTINIT_IDAC_MASK		0x007F0000U
#define CKMD_HFXTINIT_IREF_SHIFT	12U
#define CKMD_HFXTINIT_IREF_MASK		0x0000F000U
#define CKMD_HFXTINIT_Q2CAP_SHIFT	6U
#define CKMD_HFXTINIT_Q2CAP_MASK	0x00000FC0U
#define CKMD_HFXTINIT_Q1CAP_SHIFT	0U
#define CKMD_HFXTINIT_Q1CAP_MASK	0x0000003FU

#define CKMD_HFXTTARG_AMPHYST_SHIFT	30U
#define CKMD_HFXTTARG_AMPHYST_MASK	0xC0000000U
#define CKMD_HFXTTARG_AMPTHR_SHIFT	23U
#define CKMD_HFXTTARG_AMPTHR_MASK	0x3F800000U
#define CKMD_HFXTTARG_IDAC_SHIFT	16U
#define CKMD_HFXTTARG_IDAC_MASK		0x007F0000U
#define CKMD_HFXTTARG_IREF_SHIFT	12U
#define CKMD_HFXTTARG_IREF_MASK		0x0000F000U
#define CKMD_HFXTTARG_Q2CAP_SHIFT	6U
#define CKMD_HFXTTARG_Q2CAP_MASK	0x00000FC0U
#define CKMD_HFXTTARG_Q1CAP_SHIFT	0U
#define CKMD_HFXTTARG_Q1CAP_MASK	0x0000003FU

#define CKMD_HFXTDYN_SEL		BIT31
#define CKMD_HFXTDYN_AMPTHR_SHIFT	23U
#define CKMD_HFXTDYN_AMPTHR_MASK	0x3F800000U
#define CKMD_HFXTDYN_IDAC_SHIFT		16U
#define CKMD_HFXTDYN_IDAC_MASK		0x007F0000U
#define CKMD_HFXTDYN_IREF_SHIFT		12U
#define CKMD_HFXTDYN_IREF_MASK		0x0000F000U
#define CKMD_HFXTDYN_Q2CAP_SHIFT	6U
#define CKMD_HFXTDYN_Q2CAP_MASK		0x00000FC0U
#define CKMD_HFXTDYN_Q1CAP_SHIFT	0U
#define CKMD_HFXTDYN_Q1CAP_MASK		0x0000003FU

/* --- CKMD_AMPCFG0 / CKMD_AMPCFG1 fields ---------------------------------- */

#define CKMD_AMPCFG0_Q2DLY_SHIFT	28U
#define CKMD_AMPCFG0_Q2DLY_MASK		0xF0000000U
#define CKMD_AMPCFG0_Q1DLY_SHIFT	24U
#define CKMD_AMPCFG0_Q1DLY_MASK		0x0F000000U
#define CKMD_AMPCFG0_ADCDLY_SHIFT	20U
#define CKMD_AMPCFG0_ADCDLY_MASK	0x00F00000U
#define CKMD_AMPCFG0_LDOSTART_SHIFT	15U
#define CKMD_AMPCFG0_LDOSTART_MASK	0x000F8000U
#define CKMD_AMPCFG0_INJWAIT_SHIFT	10U
#define CKMD_AMPCFG0_INJWAIT_MASK	0x00007C00U
#define CKMD_AMPCFG0_INJTIME_SHIFT	5U
#define CKMD_AMPCFG0_INJTIME_MASK	0x000003E0U
#define CKMD_AMPCFG0_FSMRATE_SHIFT	0U
#define CKMD_AMPCFG0_FSMRATE_MASK	0x0000001FU
#define CKMD_AMPCFG0_FSMRATE_6M		0x00000000U
#define CKMD_AMPCFG0_FSMRATE_3M		0x00000001U
#define CKMD_AMPCFG0_FSMRATE_2M		0x00000002U
#define CKMD_AMPCFG0_FSMRATE_1M		0x00000005U
#define CKMD_AMPCFG0_FSMRATE_500K	0x0000000BU
#define CKMD_AMPCFG0_FSMRATE_250K	0x00000017U

#define CKMD_AMPCFG1_IDACDLY_SHIFT	28U
#define CKMD_AMPCFG1_IDACDLY_MASK	0xF0000000U
#define CKMD_AMPCFG1_IREFDLY_SHIFT	24U
#define CKMD_AMPCFG1_IREFDLY_MASK	0x0F000000U
#define CKMD_AMPCFG1_BIASLT_SHIFT	12U
#define CKMD_AMPCFG1_BIASLT_MASK	0x00FFF000U
#define CKMD_AMPCFG1_INTERVAL_SHIFT	0U
#define CKMD_AMPCFG1_INTERVAL_MASK	0x00000FFFU

/* --- CKMD_TDC* fields ---------------------------------------------------- */

#define CKMD_TDCCTL_CMD_SHIFT		0U
#define CKMD_TDCCTL_CMD_MASK		0x00000003U
#define CKMD_TDCCTL_CMD_CLR_RESULT	0x00000000U
#define CKMD_TDCCTL_CMD_RUN_SYNC_START	0x00000001U
#define CKMD_TDCCTL_CMD_RUN		0x00000002U
#define CKMD_TDCCTL_CMD_ABORT		0x00000003U

#define CKMD_TDCSTAT_STOP_BF		BIT9
#define CKMD_TDCSTAT_START_BF		BIT8
#define CKMD_TDCSTAT_SAT		BIT7
#define CKMD_TDCSTAT_DONE		BIT6
#define CKMD_TDCSTAT_STATE_SHIFT	0U
#define CKMD_TDCSTAT_STATE_MASK		0x0000003FU

#define CKMD_TDCTRIGSRC_STOP_POL	BIT15
#define CKMD_TDCTRIGSRC_STOP_POL_HIGH	0x00000000U
#define CKMD_TDCTRIGSRC_STOP_POL_LOW	BIT15
#define CKMD_TDCTRIGSRC_STOP_SRC_SHIFT	8U
#define CKMD_TDCTRIGSRC_STOP_SRC_MASK	0x00001F00U
#define CKMD_TDCTRIGSRC_STOP_SRC_LFTICK	0x00000000U
#define CKMD_TDCTRIGSRC_STOP_SRC_LFOSC	0x00000100U
#define CKMD_TDCTRIGSRC_STOP_SRC_LFXT	0x00000200U
#define CKMD_TDCTRIGSRC_STOP_SRC_LFCLK_DLY 0x00000300U
#define CKMD_TDCTRIGSRC_STOP_SRC_GPI	0x00000400U
#define CKMD_TDCTRIGSRC_STOP_SRC_TDC_PRE 0x00001F00U

#define CKMD_TDCTRIGSRC_START_POL	BIT7
#define CKMD_TDCTRIGSRC_START_POL_HIGH	0x00000000U
#define CKMD_TDCTRIGSRC_START_POL_LOW	BIT7
#define CKMD_TDCTRIGSRC_START_SRC_SHIFT	0U
#define CKMD_TDCTRIGSRC_START_SRC_MASK	0x0000001FU
#define CKMD_TDCTRIGSRC_START_SRC_LFTICK 0x00000000U
#define CKMD_TDCTRIGSRC_START_SRC_LFOSC	0x00000001U
#define CKMD_TDCTRIGSRC_START_SRC_LFXT	0x00000002U
#define CKMD_TDCTRIGSRC_START_SRC_LFCLK_DLY 0x00000003U
#define CKMD_TDCTRIGSRC_START_SRC_GPI	0x00000004U
#define CKMD_TDCTRIGSRC_START_SRC_TDC_PRE 0x0000001FU

#define CKMD_TDCTRIGCNTCFG_EN		BIT0

/* --- Watchdog fields and constants --------------------------------------- */

/** Magic key to unlock write access to CKMD_WDTCNT and CKMD_WDTTEST */
#define CKMD_WATCHDOG_UNLOCK		0x1ACCE551U
/** Stall watchdog counter while CPU is halted by debugger */
#define CKMD_WDTTEST_STALLEN		BIT0
/** LFOSC mid-range temperature coefficient upper limit (degC) */
#define CKMD_LFOSC_MID_TEMP_MAX_C	70

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void ckmd_enable_interrupts(uint32_t mask);
void ckmd_disable_interrupts(uint32_t mask);
void ckmd_clear_interrupts(uint32_t mask);
uint32_t ckmd_get_raw_interrupt_status(void);
uint32_t ckmd_get_masked_interrupt_status(void);

void ckmd_enable_hp_clock_buffer(void);
void ckmd_disable_hp_clock_buffer(void);
void ckmd_start_hfxt(void);
void ckmd_stop_hfxt(void);
void ckmd_clear_ldo_swovr(void);
void ckmd_start_cont_hfxt_amp_meas(void);
void ckmd_stop_cont_hfxt_amp_meas(void);
uint32_t ckmd_get_hfxt_amp_meas(void);
void ckmd_disable_periodic_amp_adjust(void);
void ckmd_force_hfxt_fsm_to_ramp1(uint32_t iref);

void ckmd_set_initial_cap_trim(uint32_t q1_cap, uint32_t q2_cap);
void ckmd_set_initial_q1_cap_trim(uint32_t q1_cap);
void ckmd_set_initial_q2_cap_trim(uint32_t q2_cap);
void ckmd_set_initial_iref_trim(uint32_t iref);
void ckmd_set_initial_idac_trim(uint32_t idac);
void ckmd_set_initial_amp_thr_trim(uint32_t amp_thr);
uint32_t ckmd_get_initial_q1_cap_trim(void);
uint32_t ckmd_get_initial_q2_cap_trim(void);
uint32_t ckmd_get_initial_iref_trim(void);
uint32_t ckmd_get_initial_idac_trim(void);
uint32_t ckmd_get_initial_amp_thr_trim(void);

void ckmd_set_target_cap_trim(uint32_t q1_cap, uint32_t q2_cap);
void ckmd_set_target_q1_cap_trim(uint32_t q1_cap);
void ckmd_set_target_q2_cap_trim(uint32_t q2_cap);
void ckmd_set_target_iref_trim(uint32_t iref);
void ckmd_set_target_idac_trim(uint32_t idac);
void ckmd_set_target_amp_thr_trim(uint32_t amp_thr);
uint32_t ckmd_get_target_q1_cap_trim(void);
uint32_t ckmd_get_target_q2_cap_trim(void);
uint32_t ckmd_get_target_iref_trim(void);
uint32_t ckmd_get_target_idac_trim(void);
uint32_t ckmd_get_target_amp_thr_trim(void);

void ckmd_enable_hftrack(uint32_t refclk);
void ckmd_disable_hftrack(void);
void ckmd_restart_hftrack(void);
void ckmd_set_hftrack_ratio(uint32_t ratio);
uint32_t ckmd_get_hftrack_ratio(void);

void ckmd_start_lfosc(void);
void ckmd_start_lfxt(void);
void ckmd_select_lfclk(uint32_t src);
void ckmd_seed_lfinc(uint32_t lfinc_q16);
void ckmd_set_lfinc_override(uint32_t lfinc_q16);
bool ckmd_is_lfinc_filter_settled(void);
void ckmd_enable_lfmon(void);
void ckmd_disable_lfmon(void);

void ckmd_tdc_start(uint32_t trig_src, uint16_t count);
void ckmd_tdc_restart(void);
uint32_t ckmd_tdc_get_result(void);

uint16_t ckmd_get_lfosc_rtn_ppm(void);
uint16_t ckmd_get_lfosc_mid_temp_coeff_ppm_per_c(void);
uint16_t ckmd_get_lfosc_ext_temp_coeff_ppm_per_c(void);

void ckmd_wdt_unlock(void);
void ckmd_wdt_lock(void);
void ckmd_wdt_set_counter(uint32_t value);
uint32_t ckmd_wdt_get_counter(void);
void ckmd_wdt_set_debug_stall(bool stall_on_halt);
void ckmd_wdt_feed(uint32_t ticks);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_CKMD_H */
