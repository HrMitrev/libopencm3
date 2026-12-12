/** @defgroup lgpt_defines LGPT Defines
 *
 * @brief <b>TI CC23xx Low-Power General Purpose Timer (LGPT)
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

#ifndef LIBOPENCM3_CC23XX_LGPT_H
#define LIBOPENCM3_CC23XX_LGPT_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- Convenience macros -------------------------------------------------- */

/** @defgroup lgpt_reg_base LGPT register base addresses
 * @{*/
#define LGPT0				LGPT0_BASE
#define LGPT1				LGPT1_BASE
#define LGPT2				LGPT2_BASE
#define LGPT3				LGPT3_BASE
/**@}*/

/** Default CC23xx LGPT reference clock frequency (48 MHz CLKSVT) */
#define LGPT_CLK_HZ			48000000U

/** Number of capture/compare channels per CC23xx LGPT instance */
#define LGPT_NUM_CHANNELS		3U

/** Counter value masks for 16-bit (LGPT0..2) and 24-bit (LGPT3) timers */
#define LGPT_CNTR_MASK_16		0x0000FFFFU
#define LGPT_CNTR_MASK_24		0x00FFFFFFU

/* --- LGPT registers ------------------------------------------------------ */

/** Description Register */
#define LGPT_DESC(lgpt_base)		MMIO32((lgpt_base) + 0x000U)
/** Extended Description Register */
#define LGPT_DESCEX(lgpt_base)		MMIO32((lgpt_base) + 0x004U)
/** Start Configuration Register */
#define LGPT_STARTCFG(lgpt_base)	MMIO32((lgpt_base) + 0x008U)
/** Control Register */
#define LGPT_CTL(lgpt_base)		MMIO32((lgpt_base) + 0x00CU)
/** Output Control Register (manual set/clear of channel outputs) */
#define LGPT_OUTCTL(lgpt_base)		MMIO32((lgpt_base) + 0x010U)
/** Counter Register */
#define LGPT_CNTR(lgpt_base)		MMIO32((lgpt_base) + 0x014U)
/** Prescaler Configuration Register */
#define LGPT_PRECFG(lgpt_base)		MMIO32((lgpt_base) + 0x018U)
/** Prescaler Event Value Register */
#define LGPT_PREEVENT(lgpt_base)	MMIO32((lgpt_base) + 0x01CU)
/** Channel Input Filter Register */
#define LGPT_CHFILT(lgpt_base)		MMIO32((lgpt_base) + 0x020U)
/** Fault Control Register (LGPT1 only; DESCEX.HDBF = 1) */
#define LGPT_FAULT(lgpt_base)		MMIO32((lgpt_base) + 0x024U)
/** Park Control Register (LGPT1 only; DESCEX.HDBF = 1) */
#define LGPT_PARK(lgpt_base)		MMIO32((lgpt_base) + 0x028U)
/** Deadband Delay Register (LGPT1 only; DESCEX.HDBF = 1) */
#define LGPT_DBDLY(lgpt_base)		MMIO32((lgpt_base) + 0x02CU)
/** Deadband Control Register (LGPT1 only; DESCEX.HDBF = 1) */
#define LGPT_DBCTL(lgpt_base)		MMIO32((lgpt_base) + 0x030U)
/** Quadrature Decoder Status Register */
#define LGPT_QDECSTAT(lgpt_base)	MMIO32((lgpt_base) + 0x034U)
/** IR Generation Control Register */
#define LGPT_IRGEN(lgpt_base)		MMIO32((lgpt_base) + 0x038U)
/** DMA Control Register */
#define LGPT_DMA(lgpt_base)		MMIO32((lgpt_base) + 0x03CU)
/** DMA Read/Write Tunnel Register */
#define LGPT_DMARW(lgpt_base)		MMIO32((lgpt_base) + 0x040U)
/** ADC Trigger Control Register */
#define LGPT_ADCTRG(lgpt_base)		MMIO32((lgpt_base) + 0x044U)
/** IO Control Register */
#define LGPT_IOCTL(lgpt_base)		MMIO32((lgpt_base) + 0x048U)

/** Interrupt Mask Register */
#define LGPT_IMASK(lgpt_base)		MMIO32((lgpt_base) + 0x068U)
/** Raw Interrupt Status Register */
#define LGPT_RIS(lgpt_base)		MMIO32((lgpt_base) + 0x06CU)
/** Masked Interrupt Status Register */
#define LGPT_MIS(lgpt_base)		MMIO32((lgpt_base) + 0x070U)
/** Interrupt Set Register */
#define LGPT_ISET(lgpt_base)		MMIO32((lgpt_base) + 0x074U)
/** Interrupt Clear Register */
#define LGPT_ICLR(lgpt_base)		MMIO32((lgpt_base) + 0x078U)
/** Interrupt Mask Set Register */
#define LGPT_IMSET(lgpt_base)		MMIO32((lgpt_base) + 0x07CU)
/** Interrupt Mask Clear Register */
#define LGPT_IMCLR(lgpt_base)		MMIO32((lgpt_base) + 0x080U)
/** Emulation (Debug Halt) Control Register */
#define LGPT_EMU(lgpt_base)		MMIO32((lgpt_base) + 0x084U)

/** Channel Configuration Registers (ch = 0..2) */
#define LGPT_CCFG(lgpt_base, ch)	MMIO32((lgpt_base) + 0x0C0U + \
					       ((uint32_t)(ch) * 4U))
#define LGPT_C0CFG(lgpt_base)		MMIO32((lgpt_base) + 0x0C0U)
#define LGPT_C1CFG(lgpt_base)		MMIO32((lgpt_base) + 0x0C4U)
#define LGPT_C2CFG(lgpt_base)		MMIO32((lgpt_base) + 0x0C8U)

/** Pipeline Target Register (access clears TGT interrupt flag) */
#define LGPT_PTGT(lgpt_base)		MMIO32((lgpt_base) + 0x0FCU)
/** Pipeline Channel Capture/Compare Registers (access clears CxCC flag) */
#define LGPT_PCCC(lgpt_base, ch)	MMIO32((lgpt_base) + 0x100U + \
					       ((uint32_t)(ch) * 4U))
#define LGPT_PC0CC(lgpt_base)		MMIO32((lgpt_base) + 0x100U)
#define LGPT_PC1CC(lgpt_base)		MMIO32((lgpt_base) + 0x104U)
#define LGPT_PC2CC(lgpt_base)		MMIO32((lgpt_base) + 0x108U)

/** Target Register (access clears TGT interrupt flag) */
#define LGPT_TGT(lgpt_base)		MMIO32((lgpt_base) + 0x13CU)
/** Channel Capture/Compare Registers (access clears CxCC flag) */
#define LGPT_CCC(lgpt_base, ch)		MMIO32((lgpt_base) + 0x140U + \
					       ((uint32_t)(ch) * 4U))
#define LGPT_C0CC(lgpt_base)		MMIO32((lgpt_base) + 0x140U)
#define LGPT_C1CC(lgpt_base)		MMIO32((lgpt_base) + 0x144U)
#define LGPT_C2CC(lgpt_base)		MMIO32((lgpt_base) + 0x148U)

/** Pipeline Target Register - No Clear (does not clear TGT flag) */
#define LGPT_PTGTNC(lgpt_base)		MMIO32((lgpt_base) + 0x17CU)
/** Pipeline Channel Capture/Compare Registers - No Clear */
#define LGPT_PCCCNC(lgpt_base, ch)	MMIO32((lgpt_base) + 0x180U + \
					       ((uint32_t)(ch) * 4U))
#define LGPT_PC0CCNC(lgpt_base)		MMIO32((lgpt_base) + 0x180U)
#define LGPT_PC1CCNC(lgpt_base)		MMIO32((lgpt_base) + 0x184U)
#define LGPT_PC2CCNC(lgpt_base)		MMIO32((lgpt_base) + 0x188U)

/** Target Register - No Clear (does not clear TGT flag) */
#define LGPT_TGTNC(lgpt_base)		MMIO32((lgpt_base) + 0x1BCU)
/** Channel Capture/Compare Registers - No Clear */
#define LGPT_CCCNC(lgpt_base, ch)	MMIO32((lgpt_base) + 0x1C0U + \
					       ((uint32_t)(ch) * 4U))
#define LGPT_C0CCNC(lgpt_base)		MMIO32((lgpt_base) + 0x1C0U)
#define LGPT_C1CCNC(lgpt_base)		MMIO32((lgpt_base) + 0x1C4U)
#define LGPT_C2CCNC(lgpt_base)		MMIO32((lgpt_base) + 0x1C8U)

/* --- LGPT_DESC fields ---------------------------------------------------- */

#define LGPT_DESC_MODID_SHIFT		16U
#define LGPT_DESC_MODID_MASK		(0xFFFFU << LGPT_DESC_MODID_SHIFT)
#define LGPT_DESC_STDIPOFF_SHIFT	12U
#define LGPT_DESC_STDIPOFF_MASK		(0xFU << LGPT_DESC_STDIPOFF_SHIFT)
#define LGPT_DESC_INSTIDX_SHIFT		8U
#define LGPT_DESC_INSTIDX_MASK		(0xFU << LGPT_DESC_INSTIDX_SHIFT)
#define LGPT_DESC_MAJREV_SHIFT		4U
#define LGPT_DESC_MAJREV_MASK		(0xFU << LGPT_DESC_MAJREV_SHIFT)
#define LGPT_DESC_MINREV_SHIFT		0U
#define LGPT_DESC_MINREV_MASK		0xFU

/* --- LGPT_DESCEX fields -------------------------------------------------- */

/** Has IR generation */
#define LGPT_DESCEX_HIR			BIT19
/** Has deadband and fault/park logic */
#define LGPT_DESCEX_HDBF		BIT18
/** Prescaler width */
#define LGPT_DESCEX_PREW_SHIFT		14U
#define LGPT_DESCEX_PREW_MASK		(0xFU << LGPT_DESCEX_PREW_SHIFT)
/** Has quadrature decoder */
#define LGPT_DESCEX_HQDEC		BIT13
/** Has channel input filter */
#define LGPT_DESCEX_HCIF		BIT12
/** Channel input filter size */
#define LGPT_DESCEX_CIFS_SHIFT		8U
#define LGPT_DESCEX_CIFS_MASK		(0xFU << LGPT_DESCEX_CIFS_SHIFT)
/** Has DMA support */
#define LGPT_DESCEX_HDMA		BIT7
/** Has interrupt support */
#define LGPT_DESCEX_HINT		BIT6
/** Counter width */
#define LGPT_DESCEX_CNTRW_SHIFT		4U
#define LGPT_DESCEX_CNTRW_MASK		(0x3U << LGPT_DESCEX_CNTRW_SHIFT)
#define LGPT_DESCEX_CNTRW_CNTR16	(0x0U << LGPT_DESCEX_CNTRW_SHIFT)
#define LGPT_DESCEX_CNTRW_CNTR24	(0x1U << LGPT_DESCEX_CNTRW_SHIFT)
#define LGPT_DESCEX_CNTRW_CNTR32	(0x2U << LGPT_DESCEX_CNTRW_SHIFT)
/** Number of channels */
#define LGPT_DESCEX_NCH_SHIFT		0U
#define LGPT_DESCEX_NCH_MASK		0xFU

/* --- LGPT_STARTCFG fields ------------------------------------------------ */

#define LGPT_STARTCFG_LGPT_SHIFT	0U
#define LGPT_STARTCFG_LGPT_MASK		0x3U
#define LGPT_STARTCFG_LGPT_EV_SYNC	0x0U

/* --- LGPT_CTL fields ----------------------------------------------------- */

/** Reset channel 2 logic */
#define LGPT_CTL_C2RST			BIT10
/** Reset channel 1 logic */
#define LGPT_CTL_C1RST			BIT9
/** Reset channel 0 logic */
#define LGPT_CTL_C0RST			BIT8
/** Interrupt phase: 0 = early (default), 1 = late */
#define LGPT_CTL_INTP			BIT5
#define LGPT_CTL_INTP_EARLY		0x0U
#define LGPT_CTL_INTP_LATE		BIT5
/** Compare direction in up/down mode */
#define LGPT_CTL_CMPDIR_SHIFT		3U
#define LGPT_CTL_CMPDIR_MASK		(0x3U << LGPT_CTL_CMPDIR_SHIFT)
#define LGPT_CTL_CMPDIR_BOTH		(0x0U << LGPT_CTL_CMPDIR_SHIFT)
#define LGPT_CTL_CMPDIR_UP		(0x1U << LGPT_CTL_CMPDIR_SHIFT)
#define LGPT_CTL_CMPDIR_DOWN		(0x2U << LGPT_CTL_CMPDIR_SHIFT)
/** Counter operating mode */
#define LGPT_CTL_MODE_SHIFT		0U
#define LGPT_CTL_MODE_MASK		0x7U
#define LGPT_CTL_MODE_DIS		0x0U
#define LGPT_CTL_MODE_UP_ONCE		0x1U
#define LGPT_CTL_MODE_UP_PER		0x2U
#define LGPT_CTL_MODE_UPDWN_PER		0x3U
#define LGPT_CTL_MODE_QDEC		0x4U
#define LGPT_CTL_MODE_SYNC_UP_ONCE	0x5U
#define LGPT_CTL_MODE_SYNC_UP_PER	0x6U
#define LGPT_CTL_MODE_SYNC_UPDWN_PER	0x7U

/* --- LGPT_OUTCTL fields -------------------------------------------------- */

#define LGPT_OUTCTL_SETOUT2		BIT5
#define LGPT_OUTCTL_CLROUT2		BIT4
#define LGPT_OUTCTL_SETOUT1		BIT3
#define LGPT_OUTCTL_CLROUT1		BIT2
#define LGPT_OUTCTL_SETOUT0		BIT1
#define LGPT_OUTCTL_CLROUT0		BIT0

/* --- LGPT_PRECFG fields -------------------------------------------------- */

/** Prescaler tick divider (counter clock = tick_src / (TICKDIV + 1)) */
#define LGPT_PRECFG_TICKDIV_SHIFT	8U
#define LGPT_PRECFG_TICKDIV_MASK	(0xFFU << LGPT_PRECFG_TICKDIV_SHIFT)
/** Prescaler tick source */
#define LGPT_PRECFG_TICKSRC_SHIFT	0U
#define LGPT_PRECFG_TICKSRC_MASK	0x3U
#define LGPT_PRECFG_TICKSRC_CLK		0x0U
#define LGPT_PRECFG_TICKSRC_RISE_TICK	0x1U
#define LGPT_PRECFG_TICKSRC_FALL_TICK	0x2U
#define LGPT_PRECFG_TICKSRC_BOTH_TICK	0x3U

/* --- LGPT_PREEVENT fields ------------------------------------------------ */

#define LGPT_PREEVENT_VAL_MASK		0xFFU

/* --- LGPT_CHFILT fields -------------------------------------------------- */

/** Channel input filter counter reload value */
#define LGPT_CHFILT_LOAD_SHIFT		8U
#define LGPT_CHFILT_LOAD_MASK		(0xFFU << LGPT_CHFILT_LOAD_SHIFT)
/** Channel input filter clock mode */
#define LGPT_CHFILT_MODE_SHIFT		0U
#define LGPT_CHFILT_MODE_MASK		0x3U
#define LGPT_CHFILT_MODE_BYPASS		0x0U
#define LGPT_CHFILT_MODE_CLK		0x1U
#define LGPT_CHFILT_MODE_TICKSRC	0x2U
#define LGPT_CHFILT_MODE_TIMERCLK	0x3U

/* --- LGPT_FAULT fields (LGPT1) ------------------------------------------- */

#define LGPT_FAULT_CTL_SHIFT		0U
#define LGPT_FAULT_CTL_MASK		0x3U
#define LGPT_FAULT_CTL_DIS		0x0U
#define LGPT_FAULT_CTL_IMMEDIATE	0x1U
#define LGPT_FAULT_CTL_ZERCOND		0x2U
#define LGPT_FAULT_CTL_IRQ		0x3U

/* --- LGPT_PARK fields (LGPT1) -------------------------------------------- */

#define LGPT_PARK_IOCPS2		BIT7
#define LGPT_PARK_IOPS2			BIT6
#define LGPT_PARK_IOCPS1		BIT5
#define LGPT_PARK_IOPS1			BIT4
#define LGPT_PARK_IOCPS0		BIT3
#define LGPT_PARK_IOPS0			BIT2
#define LGPT_PARK_CTL_SHIFT		0U
#define LGPT_PARK_CTL_MASK		0x3U
#define LGPT_PARK_CTL_DIS		0x0U
#define LGPT_PARK_CTL_FAULT		0x1U
#define LGPT_PARK_CTL_DEBUG		0x2U
#define LGPT_PARK_CTL_BOTH		0x3U

/* --- LGPT_DBDLY fields (LGPT1) ------------------------------------------- */

#define LGPT_DBDLY_FALLDLY_SHIFT	16U
#define LGPT_DBDLY_FALLDLY_MASK		(0xFFFU << LGPT_DBDLY_FALLDLY_SHIFT)
#define LGPT_DBDLY_RISEDLY_SHIFT	0U
#define LGPT_DBDLY_RISEDLY_MASK		0xFFFU

/* --- LGPT_DBCTL fields (LGPT1) ------------------------------------------- */

#define LGPT_DBCTL_IO2			BIT2
#define LGPT_DBCTL_IO1			BIT1
#define LGPT_DBCTL_IO0			BIT0

/* --- LGPT_QDECSTAT fields ------------------------------------------------ */

/** Double transition error detected */
#define LGPT_QDECSTAT_DBLTRANS		BIT1
/** Quadrature direction: 0 = up, 1 = down */
#define LGPT_QDECSTAT_QDIR		BIT0

/* --- LGPT_IRGEN fields --------------------------------------------------- */

#define LGPT_IRGEN_CTL			BIT0

/* --- LGPT_DMA fields ----------------------------------------------------- */

/** Number of consecutive registers to transfer minus 1 (0..15) */
#define LGPT_DMA_RWCNTR_SHIFT		16U
#define LGPT_DMA_RWCNTR_MASK		(0xFU << LGPT_DMA_RWCNTR_SHIFT)
/** Word offset of first register accessed through DMARW */
#define LGPT_DMA_RWADDR_SHIFT		8U
#define LGPT_DMA_RWADDR_MASK		(0x7FU << LGPT_DMA_RWADDR_SHIFT)
/** DMA trigger request source */
#define LGPT_DMA_REQ_SHIFT		0U
#define LGPT_DMA_REQ_MASK		0xFU
#define LGPT_DMA_REQ_DIS		0x0U
#define LGPT_DMA_REQ_TGT		0x1U
#define LGPT_DMA_REQ_ZERO		0x2U
#define LGPT_DMA_REQ_FAULT		0x3U
#define LGPT_DMA_REQ_C0CC		0x4U
#define LGPT_DMA_REQ_C1CC		0x5U
#define LGPT_DMA_REQ_C2CC		0x6U

/* --- LGPT_ADCTRG fields -------------------------------------------------- */

#define LGPT_ADCTRG_SRC_SHIFT		0U
#define LGPT_ADCTRG_SRC_MASK		0xFU
#define LGPT_ADCTRG_SRC_DIS		0x0U
#define LGPT_ADCTRG_SRC_TGT		0x1U
#define LGPT_ADCTRG_SRC_ZERO		0x2U
#define LGPT_ADCTRG_SRC_FAULT		0x3U
#define LGPT_ADCTRG_SRC_C0CC		0x4U
#define LGPT_ADCTRG_SRC_C1CC		0x5U
#define LGPT_ADCTRG_SRC_C2CC		0x6U

/* --- LGPT_IOCTL fields --------------------------------------------------- */

#define LGPT_IOCTL_OUT0_SHIFT		0U
#define LGPT_IOCTL_COUT0_SHIFT		2U
#define LGPT_IOCTL_OUT1_SHIFT		4U
#define LGPT_IOCTL_COUT1_SHIFT		6U
#define LGPT_IOCTL_OUT2_SHIFT		8U
#define LGPT_IOCTL_COUT2_SHIFT		10U
#define LGPT_IOCTL_FIELD_MASK		0x3U
#define LGPT_IOCTL_NRM			0x0U
#define LGPT_IOCTL_LOW			0x1U
#define LGPT_IOCTL_HIGH			0x2U
#define LGPT_IOCTL_INV			0x3U

/* --- Interrupt flags (IMASK / RIS / MIS / ISET / ICLR / IMSET / IMCLR) --- */

/** @defgroup lgpt_int_flags LGPT interrupt flags
 * @{*/
/** Channel 2 capture/compare interrupt */
#define LGPT_INT_C2CC			BIT10
/** Channel 1 capture/compare interrupt */
#define LGPT_INT_C1CC			BIT9
/** Channel 0 capture/compare interrupt */
#define LGPT_INT_C0CC			BIT8
/** Fault interrupt (LGPT1) */
#define LGPT_INT_FAULT			BIT6
/** Quadrature index interrupt */
#define LGPT_INT_IDX			BIT5
/** Quadrature direction change interrupt */
#define LGPT_INT_DIRCHNG		BIT4
/** Counter change interrupt */
#define LGPT_INT_CNTRCHNG		BIT3
/** Quadrature double transition interrupt */
#define LGPT_INT_DBLTRANS		BIT2
/** Counter reached zero interrupt */
#define LGPT_INT_ZERO			BIT1
/** Counter reached target interrupt */
#define LGPT_INT_TGT			BIT0
/** All valid LGPT interrupt flags */
#define LGPT_INT_ALL			(LGPT_INT_C2CC | LGPT_INT_C1CC | \
					 LGPT_INT_C0CC | LGPT_INT_FAULT | \
					 LGPT_INT_IDX | LGPT_INT_DIRCHNG | \
					 LGPT_INT_CNTRCHNG | \
					 LGPT_INT_DBLTRANS | LGPT_INT_ZERO | \
					 LGPT_INT_TGT)
/**@}*/

/* --- LGPT_EMU fields ----------------------------------------------------- */

/** Debug halt behavior: 0 = immediate, 1 = halt when counter reaches zero */
#define LGPT_EMU_CTL			BIT1
#define LGPT_EMU_CTL_IMMEDIATE		0x0U
#define LGPT_EMU_CTL_ZERCOND		BIT1
/** Enable halt on CPU debug */
#define LGPT_EMU_HALT			BIT0

/* --- LGPT_CxCFG fields --------------------------------------------------- */

/** Route channel action to output 2 */
#define LGPT_CCFG_OUT2			BIT10
/** Route channel action to output 1 */
#define LGPT_CCFG_OUT1			BIT9
/** Route channel action to output 0 */
#define LGPT_CCFG_OUT0			BIT8
/** Channel input source: 0 = event fabric, 1 = IO pin */
#define LGPT_CCFG_INPUT			BIT6
#define LGPT_CCFG_INPUT_EV		0x0U
#define LGPT_CCFG_INPUT_IO		BIT6
/** Input capture edge sensitivity */
#define LGPT_CCFG_EDGE_SHIFT		4U
#define LGPT_CCFG_EDGE_MASK		(0x3U << LGPT_CCFG_EDGE_SHIFT)
#define LGPT_CCFG_EDGE_NONE		(0x0U << LGPT_CCFG_EDGE_SHIFT)
#define LGPT_CCFG_EDGE_RISE		(0x1U << LGPT_CCFG_EDGE_SHIFT)
#define LGPT_CCFG_EDGE_FALL		(0x2U << LGPT_CCFG_EDGE_SHIFT)
#define LGPT_CCFG_EDGE_BOTH		(0x3U << LGPT_CCFG_EDGE_SHIFT)
/** Channel capture/compare action */
#define LGPT_CCFG_CCACT_SHIFT		0U
#define LGPT_CCFG_CCACT_MASK		0xFU
#define LGPT_CCFG_CCACT_DIS		0x0U
#define LGPT_CCFG_CCACT_SET_ON_CAPT_DIS	0x1U
#define LGPT_CCFG_CCACT_CLR_ON_0_TGL_ON_CMP_DIS	0x2U
#define LGPT_CCFG_CCACT_SET_ON_0_TGL_ON_CMP_DIS	0x3U
#define LGPT_CCFG_CCACT_CLR_ON_CMP_DIS	0x4U
#define LGPT_CCFG_CCACT_SET_ON_CMP_DIS	0x5U
#define LGPT_CCFG_CCACT_TGL_ON_CMP_DIS	0x6U
#define LGPT_CCFG_CCACT_PULSE_ON_CMP_DIS	0x7U
#define LGPT_CCFG_CCACT_PER_PULSE_WIDTH_MEAS	0x8U
#define LGPT_CCFG_CCACT_SET_ON_CAPT	0x9U
#define LGPT_CCFG_CCACT_CLR_ON_0_TGL_ON_CMP	0xAU
#define LGPT_CCFG_CCACT_SET_ON_0_TGL_ON_CMP	0xBU
#define LGPT_CCFG_CCACT_CLR_ON_CMP	0xCU
#define LGPT_CCFG_CCACT_SET_ON_CMP	0xDU
#define LGPT_CCFG_CCACT_TGL_ON_CMP	0xEU
#define LGPT_CCFG_CCACT_PULSE_ON_CMP	0xFU

/* --- Enumerations -------------------------------------------------------- */

/** LGPT channel index */
enum lgpt_channel {
	LGPT_CH0 = 0U,
	LGPT_CH1 = 1U,
	LGPT_CH2 = 2U,
};

/** LGPT counter operating mode */
enum lgpt_mode {
	LGPT_MODE_DIS = LGPT_CTL_MODE_DIS,
	LGPT_MODE_UP_ONCE = LGPT_CTL_MODE_UP_ONCE,
	LGPT_MODE_UP_PER = LGPT_CTL_MODE_UP_PER,
	LGPT_MODE_UPDWN_PER = LGPT_CTL_MODE_UPDWN_PER,
	LGPT_MODE_QDEC = LGPT_CTL_MODE_QDEC,
	LGPT_MODE_SYNC_UP_ONCE = LGPT_CTL_MODE_SYNC_UP_ONCE,
	LGPT_MODE_SYNC_UP_PER = LGPT_CTL_MODE_SYNC_UP_PER,
	LGPT_MODE_SYNC_UPDWN_PER = LGPT_CTL_MODE_SYNC_UPDWN_PER,
};

/** Compare direction in up/down mode */
enum lgpt_cmp_dir {
	LGPT_CMPDIR_BOTH = LGPT_CTL_CMPDIR_BOTH,
	LGPT_CMPDIR_UP = LGPT_CTL_CMPDIR_UP,
	LGPT_CMPDIR_DOWN = LGPT_CTL_CMPDIR_DOWN,
};

/** Prescaler tick source */
enum lgpt_tick_src {
	LGPT_TICKSRC_CLK = LGPT_PRECFG_TICKSRC_CLK,
	LGPT_TICKSRC_RISE = LGPT_PRECFG_TICKSRC_RISE_TICK,
	LGPT_TICKSRC_FALL = LGPT_PRECFG_TICKSRC_FALL_TICK,
	LGPT_TICKSRC_BOTH = LGPT_PRECFG_TICKSRC_BOTH_TICK,
};

/** Channel capture/compare action */
enum lgpt_ch_action {
	LGPT_CH_ACT_DIS = LGPT_CCFG_CCACT_DIS,
	LGPT_CH_ACT_SET_ON_CAPT_ONCE = LGPT_CCFG_CCACT_SET_ON_CAPT_DIS,
	LGPT_CH_ACT_CLR_ON_0_TGL_ON_CMP_ONCE =
		LGPT_CCFG_CCACT_CLR_ON_0_TGL_ON_CMP_DIS,
	LGPT_CH_ACT_SET_ON_0_TGL_ON_CMP_ONCE =
		LGPT_CCFG_CCACT_SET_ON_0_TGL_ON_CMP_DIS,
	LGPT_CH_ACT_CLR_ON_CMP_ONCE = LGPT_CCFG_CCACT_CLR_ON_CMP_DIS,
	LGPT_CH_ACT_SET_ON_CMP_ONCE = LGPT_CCFG_CCACT_SET_ON_CMP_DIS,
	LGPT_CH_ACT_TGL_ON_CMP_ONCE = LGPT_CCFG_CCACT_TGL_ON_CMP_DIS,
	LGPT_CH_ACT_PULSE_ON_CMP_ONCE = LGPT_CCFG_CCACT_PULSE_ON_CMP_DIS,
	LGPT_CH_ACT_PER_PULSE_WIDTH_MEAS =
		LGPT_CCFG_CCACT_PER_PULSE_WIDTH_MEAS,
	LGPT_CH_ACT_SET_ON_CAPT = LGPT_CCFG_CCACT_SET_ON_CAPT,
	LGPT_CH_ACT_CLR_ON_0_TGL_ON_CMP = LGPT_CCFG_CCACT_CLR_ON_0_TGL_ON_CMP,
	LGPT_CH_ACT_SET_ON_0_TGL_ON_CMP = LGPT_CCFG_CCACT_SET_ON_0_TGL_ON_CMP,
	LGPT_CH_ACT_CLR_ON_CMP = LGPT_CCFG_CCACT_CLR_ON_CMP,
	LGPT_CH_ACT_SET_ON_CMP = LGPT_CCFG_CCACT_SET_ON_CMP,
	LGPT_CH_ACT_TGL_ON_CMP = LGPT_CCFG_CCACT_TGL_ON_CMP,
	LGPT_CH_ACT_PULSE_ON_CMP = LGPT_CCFG_CCACT_PULSE_ON_CMP,
};

/** Channel input capture edge */
enum lgpt_ch_edge {
	LGPT_CH_EDGE_NONE = LGPT_CCFG_EDGE_NONE,
	LGPT_CH_EDGE_RISE = LGPT_CCFG_EDGE_RISE,
	LGPT_CH_EDGE_FALL = LGPT_CCFG_EDGE_FALL,
	LGPT_CH_EDGE_BOTH = LGPT_CCFG_EDGE_BOTH,
};

/** Channel input source */
enum lgpt_ch_input {
	LGPT_CH_INPUT_EV = LGPT_CCFG_INPUT_EV,
	LGPT_CH_INPUT_IO = LGPT_CCFG_INPUT_IO,
};

/** Manual channel output level */
enum lgpt_out_level {
	LGPT_OUT_LOW = 0U,
	LGPT_OUT_HIGH = 1U,
};

/** Channel IOCTL output override/polarity mode */
enum lgpt_ioctl_mode {
	LGPT_IOCTL_MODE_NRM = LGPT_IOCTL_NRM,
	LGPT_IOCTL_MODE_LOW = LGPT_IOCTL_LOW,
	LGPT_IOCTL_MODE_HIGH = LGPT_IOCTL_HIGH,
	LGPT_IOCTL_MODE_INV = LGPT_IOCTL_INV,
};

/** Channel input filter clock mode */
enum lgpt_chfilt_mode {
	LGPT_CHFILT_BYPASS = LGPT_CHFILT_MODE_BYPASS,
	LGPT_CHFILT_CLK = LGPT_CHFILT_MODE_CLK,
	LGPT_CHFILT_TICKSRC = LGPT_CHFILT_MODE_TICKSRC,
	LGPT_CHFILT_TIMERCLK = LGPT_CHFILT_MODE_TIMERCLK,
};

/** DMA / ADC trigger event source */
enum lgpt_trig_src {
	LGPT_TRIG_DIS = LGPT_DMA_REQ_DIS,
	LGPT_TRIG_TGT = LGPT_DMA_REQ_TGT,
	LGPT_TRIG_ZERO = LGPT_DMA_REQ_ZERO,
	LGPT_TRIG_FAULT = LGPT_DMA_REQ_FAULT,
	LGPT_TRIG_C0CC = LGPT_DMA_REQ_C0CC,
	LGPT_TRIG_C1CC = LGPT_DMA_REQ_C1CC,
	LGPT_TRIG_C2CC = LGPT_DMA_REQ_C2CC,
};

/** Fault handling mode (LGPT1) */
enum lgpt_fault_mode {
	LGPT_FAULT_DIS = LGPT_FAULT_CTL_DIS,
	LGPT_FAULT_IMMEDIATE = LGPT_FAULT_CTL_IMMEDIATE,
	LGPT_FAULT_ZERCOND = LGPT_FAULT_CTL_ZERCOND,
	LGPT_FAULT_IRQ = LGPT_FAULT_CTL_IRQ,
};

/** Park activation mode (LGPT1) */
enum lgpt_park_mode {
	LGPT_PARK_DIS = LGPT_PARK_CTL_DIS,
	LGPT_PARK_FAULT = LGPT_PARK_CTL_FAULT,
	LGPT_PARK_DEBUG = LGPT_PARK_CTL_DEBUG,
	LGPT_PARK_BOTH = LGPT_PARK_CTL_BOTH,
};

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void lgpt_start(uint32_t lgpt, enum lgpt_mode mode);
void lgpt_stop(uint32_t lgpt);
enum lgpt_mode lgpt_get_mode(uint32_t lgpt);
void lgpt_set_cmp_dir(uint32_t lgpt, enum lgpt_cmp_dir dir);
void lgpt_set_int_phase_late(uint32_t lgpt, bool late);

uint32_t lgpt_get_counter(uint32_t lgpt);
uint32_t lgpt_get_counter_mask(uint32_t lgpt);
uint8_t lgpt_get_counter_width(uint32_t lgpt);

void lgpt_set_prescaler(uint32_t lgpt, uint8_t divider,
			enum lgpt_tick_src src);
void lgpt_set_prescaler_event_val(uint32_t lgpt, uint8_t val);

void lgpt_set_target(uint32_t lgpt, uint32_t value, bool clear_int);
void lgpt_set_next_target(uint32_t lgpt, uint32_t value, bool clear_int);
uint32_t lgpt_get_target(uint32_t lgpt);
uint32_t lgpt_get_next_target(uint32_t lgpt);

void lgpt_config_channel(uint32_t lgpt, enum lgpt_channel ch,
			 enum lgpt_ch_action action, enum lgpt_ch_edge edge,
			 enum lgpt_ch_input input);
void lgpt_set_channel_output_routing(uint32_t lgpt, enum lgpt_channel ch,
				     uint32_t out_mask);
void lgpt_disable_channel(uint32_t lgpt, enum lgpt_channel ch);
void lgpt_reset_channel(uint32_t lgpt, enum lgpt_channel ch);

void lgpt_set_channel_compare(uint32_t lgpt, enum lgpt_channel ch,
			      uint32_t value, bool clear_int);
void lgpt_set_next_channel_compare(uint32_t lgpt, enum lgpt_channel ch,
				   uint32_t value, bool clear_int);
uint32_t lgpt_get_channel_value(uint32_t lgpt, enum lgpt_channel ch);
uint32_t lgpt_get_next_channel_value(uint32_t lgpt, enum lgpt_channel ch);

void lgpt_set_channel_output(uint32_t lgpt, enum lgpt_channel ch,
			     enum lgpt_out_level level);
void lgpt_set_ioctl(uint32_t lgpt, enum lgpt_channel ch, bool complementary,
		    enum lgpt_ioctl_mode mode);

void lgpt_set_input_filter(uint32_t lgpt, enum lgpt_chfilt_mode mode,
			   uint8_t load);

void lgpt_enable_interrupts(uint32_t lgpt, uint32_t mask);
void lgpt_disable_interrupts(uint32_t lgpt, uint32_t mask);
uint32_t lgpt_get_interrupt_mask(uint32_t lgpt);
uint32_t lgpt_get_raw_interrupt_status(uint32_t lgpt);
uint32_t lgpt_get_masked_interrupt_status(uint32_t lgpt);
void lgpt_set_interrupts(uint32_t lgpt, uint32_t mask);
void lgpt_clear_interrupts(uint32_t lgpt, uint32_t mask);

void lgpt_set_debug_halt(uint32_t lgpt, bool enable, bool wait_zero);

void lgpt_config_dma(uint32_t lgpt, enum lgpt_trig_src req,
		     uint8_t reg_word_offset, uint8_t count_minus_1);
void lgpt_set_adc_trigger(uint32_t lgpt, enum lgpt_trig_src src);

uint32_t lgpt_get_qdec_status(uint32_t lgpt);
void lgpt_enable_irgen(uint32_t lgpt);
void lgpt_disable_irgen(uint32_t lgpt);
void lgpt_set_start_sync(uint32_t lgpt, uint8_t sync_sel);

void lgpt_set_fault_mode(uint32_t lgpt, enum lgpt_fault_mode mode);
void lgpt_config_park(uint32_t lgpt, enum lgpt_park_mode mode,
		      uint32_t park_states);
void lgpt_set_deadband_delay(uint32_t lgpt, uint16_t rise_delay,
			     uint16_t fall_delay);
void lgpt_enable_deadband(uint32_t lgpt, uint32_t ch_mask);
void lgpt_disable_deadband(uint32_t lgpt, uint32_t ch_mask);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_LGPT_H */
