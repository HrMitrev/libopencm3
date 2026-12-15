/** @defgroup lrfd_defines LRFD Defines
 *
 * @brief <b>TI CC23xx Low-Power Radio Frequency Domain (LRFD)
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

#ifndef LIBOPENCM3_CC23XX_LRFD_H
#define LIBOPENCM3_CC23XX_LRFD_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- LRFD constants ------------------------------------------------------ */

/** Invalid RSSI sentinel value (dBm) */
#define LRFD_RSSI_INVALID			127
/** Maximum number of settings words in a single register config segment */
#define LRFD_MAX_REG_CONFIG_LEN			1024U
/** Required settling time (us) after enabling RFE synth REFSYS bias */
#define LRFD_REFSYS_SETTLE_US			30U
/** Required settling time (250 ns SYSTIM ticks) for RFE synth REFSYS bias */
#define LRFD_REFSYS_SETTLE_TICKS		(LRFD_REFSYS_SETTLE_US * 4U)
/** Maximum 32-bit words captured in one RF-ADC noise session (4 KiB PBERAM) */
#define LRFD_ADC_NOISE_MAX_WORDS		1024U
/** Start address of PBE RAM in S2R address space on CC2340R5 */
#define LRFD_ADC_NOISE_S2R_START		2048U

/* --- BLE5 timing overhead constants (250 ns SYSTIM ticks) ---------------- */

/** @defgroup lrfd_ble5_timing BLE5 radio timing overhead constants
 * @{*/
/** Time from start of preamble to SYSTIM capture at sync found (1M PHY) */
#define LRFD_BLE5_TS_ADJ_1MBPS			240U
/** Time from start of preamble to SYSTIM capture at sync found (2M PHY) */
#define LRFD_BLE5_TS_ADJ_2MBPS			148U
/** Time from start of preamble to SYSTIM capture at sync found (Coded PHY) */
#define LRFD_BLE5_TS_ADJ_CODED			1662U
/** RX start LRFD overhead before synth cal timeout (1M PHY) */
#define LRFD_BLE5_RX_START_1MBPS		140U
/** RX start LRFD overhead before synth cal timeout (2M PHY) */
#define LRFD_BLE5_RX_START_2MBPS		140U
/** RX start LRFD overhead before synth cal timeout (Coded PHY) */
#define LRFD_BLE5_RX_START_CODED		200U
/** TX start LRFD overhead before synth cal timeout (1M PHY) */
#define LRFD_BLE5_TX_START_1MBPS		62U
/** TX start LRFD overhead before synth cal timeout (2M PHY) */
#define LRFD_BLE5_TX_START_2MBPS		39U
/** TX start LRFD overhead before synth cal timeout (Coded PHY) */
#define LRFD_BLE5_TX_START_CODED		57U
/**@}*/

/* --- LRFDDBELL registers (Doorbell) -------------------------------------- */

/** Doorbell Module Description Register */
#define LRFDDBELL_DESC				MMIO32(LRFDDBELL_BASE + 0x000U)
/** Doorbell Internal Clock Control Register */
#define LRFDDBELL_CLKCTL			MMIO32(LRFDDBELL_BASE + 0x004U)
/** Doorbell DMA Configuration Register */
#define LRFDDBELL_DMACFG			MMIO32(LRFDDBELL_BASE + 0x008U)
/** Doorbell SYSTIM Output Event Control Register */
#define LRFDDBELL_SYSTIMOEV			MMIO32(LRFDDBELL_BASE + 0x00CU)
/** Doorbell Manual SYSTIM / DMA Trigger Register */
#define LRFDDBELL_SYSTDMATRIG			MMIO32(LRFDDBELL_BASE + 0x010U)
/** Doorbell Radio GPO Select Register 0 (lines 0..3) */
#define LRFDDBELL_GPOSEL0			MMIO32(LRFDDBELL_BASE + 0x014U)
/** Doorbell Radio GPO Select Register 1 (lines 4..7) */
#define LRFDDBELL_GPOSEL1			MMIO32(LRFDDBELL_BASE + 0x018U)

/** Doorbell Interrupt Mask Register for IRQ line n (n = 0..2) */
#define LRFDDBELL_IMASK(n)			MMIO32(LRFDDBELL_BASE + \
						       0x044U + ((n) * 0x40U))
/** Doorbell Raw Interrupt Status Register for IRQ line n (n = 0..2) */
#define LRFDDBELL_RIS(n)			MMIO32(LRFDDBELL_BASE + \
						       0x048U + ((n) * 0x40U))
/** Doorbell Masked Interrupt Status Register for IRQ line n (n = 0..2) */
#define LRFDDBELL_MIS(n)			MMIO32(LRFDDBELL_BASE + \
						       0x04CU + ((n) * 0x40U))
/** Doorbell Interrupt Set Register for IRQ line n (n = 0..2) */
#define LRFDDBELL_ISET(n)			MMIO32(LRFDDBELL_BASE + \
						       0x050U + ((n) * 0x40U))
/** Doorbell Interrupt Clear Register for IRQ line n (n = 0..2) */
#define LRFDDBELL_ICLR(n)			MMIO32(LRFDDBELL_BASE + \
						       0x054U + ((n) * 0x40U))

#define LRFDDBELL_IMASK0			LRFDDBELL_IMASK(0U)
#define LRFDDBELL_RIS0				LRFDDBELL_RIS(0U)
#define LRFDDBELL_MIS0				LRFDDBELL_MIS(0U)
#define LRFDDBELL_ISET0				LRFDDBELL_ISET(0U)
#define LRFDDBELL_ICLR0				LRFDDBELL_ICLR(0U)

#define LRFDDBELL_IMASK1			LRFDDBELL_IMASK(1U)
#define LRFDDBELL_RIS1				LRFDDBELL_RIS(1U)
#define LRFDDBELL_MIS1				LRFDDBELL_MIS(1U)
#define LRFDDBELL_ISET1				LRFDDBELL_ISET(1U)
#define LRFDDBELL_ICLR1				LRFDDBELL_ICLR(1U)

#define LRFDDBELL_IMASK2			LRFDDBELL_IMASK(2U)
#define LRFDDBELL_RIS2				LRFDDBELL_RIS(2U)
#define LRFDDBELL_MIS2				LRFDDBELL_MIS(2U)
#define LRFDDBELL_ISET2				LRFDDBELL_ISET(2U)
#define LRFDDBELL_ICLR2				LRFDDBELL_ICLR(2U)

/* --- LRFDDBELL_CLKCTL fields --------------------------------------------- */

/** @defgroup lrfd_clkctl LRFD internal clock control bits
 * @{*/
/** Demodulator free-running clock */
#define LRFDDBELL_CLKCTL_DEM			BIT13
/** Modulator free-running clock */
#define LRFDDBELL_CLKCTL_MOD			BIT12
/** Samples-to-RAM clock */
#define LRFDDBELL_CLKCTL_S2RRAM			BIT11
/** Buffer RAM clock */
#define LRFDDBELL_CLKCTL_BUFRAM			BIT10
/** DSB RAM clock */
#define LRFDDBELL_CLKCTL_DSBRAM			BIT9
/** RFE RAM clock */
#define LRFDDBELL_CLKCTL_RFERAM			BIT8
/** MCE RAM clock */
#define LRFDDBELL_CLKCTL_MCERAM			BIT7
/** PBE RAM clock */
#define LRFDDBELL_CLKCTL_PBERAM			BIT6
/** Tracer clock */
#define LRFDDBELL_CLKCTL_TRC			BIT5
/** Samples2RAM logic clock */
#define LRFDDBELL_CLKCTL_S2R			BIT4
/** RF Engine (RFE) clock */
#define LRFDDBELL_CLKCTL_RFE			BIT3
/** Modem (MDM/MCE) clock */
#define LRFDDBELL_CLKCTL_MDM			BIT2
/** Packet Building Engine (PBE) clock */
#define LRFDDBELL_CLKCTL_PBE			BIT1
/** AHB bridge clock override (also used as LRFD module-only dependency bit) */
#define LRFDDBELL_CLKCTL_BRIDGE			BIT0
/** Standard set of radio clocks required during active RF operations */
#define LRFDDBELL_CLKCTL_RADIO_ALL		(LRFDDBELL_CLKCTL_BUFRAM | \
						 LRFDDBELL_CLKCTL_DSBRAM | \
						 LRFDDBELL_CLKCTL_RFERAM | \
						 LRFDDBELL_CLKCTL_MCERAM | \
						 LRFDDBELL_CLKCTL_PBERAM | \
						 LRFDDBELL_CLKCTL_RFE | \
						 LRFDDBELL_CLKCTL_MDM | \
						 LRFDDBELL_CLKCTL_PBE)
/**@}*/

/** Special clock dependency bit requesting the LRFD module clock itself */
#define LRFD_CLK_DEP_LRFD			LRFDDBELL_CLKCTL_BRIDGE

/** Clock dependency set identifiers */
enum lrfd_clk_dep_set {
	LRFD_CLK_DEP_POWER = 0,
	LRFD_CLK_DEP_RCL = 1,
	LRFD_NUM_CLK_DEP = 2,
};

/* --- LRFDDBELL_DMACFG fields --------------------------------------------- */

#define LRFDDBELL_DMACFG_TRIGSRC_SHIFT		1U
#define LRFDDBELL_DMACFG_TRIGSRC_MASK		0x00000006U
#define LRFDDBELL_DMACFG_TRIGSRC_PBEFW		(0U << 1U)
#define LRFDDBELL_DMACFG_TRIGSRC_MCEFW		(1U << 1U)
#define LRFDDBELL_DMACFG_TRIGSRC_RFEFW		(2U << 1U)
#define LRFDDBELL_DMACFG_TRIGSRC_FIFO		(3U << 1U)
#define LRFDDBELL_DMACFG_EN			BIT0

/* --- LRFDDBELL_SYSTIMOEV fields ------------------------------------------ */

#define LRFDDBELL_SYSTIMOEV_SRC2_SHIFT		8U
#define LRFDDBELL_SYSTIMOEV_SRC2_MASK		0x00000F00U
#define LRFDDBELL_SYSTIMOEV_SRC1_SHIFT		4U
#define LRFDDBELL_SYSTIMOEV_SRC1_MASK		0x000000F0U
#define LRFDDBELL_SYSTIMOEV_SRC0_SHIFT		0U
#define LRFDDBELL_SYSTIMOEV_SRC0_MASK		0x0000000FU

#define LRFDDBELL_SYSTIMOEV_DIS			0U
#define LRFDDBELL_SYSTIMOEV_RFESYSTIM0		1U
#define LRFDDBELL_SYSTIMOEV_RFESYSTIM1		2U
#define LRFDDBELL_SYSTIMOEV_RFESYSTIM2		3U
#define LRFDDBELL_SYSTIMOEV_MCESYSTIM0		4U
#define LRFDDBELL_SYSTIMOEV_MCESYSTIM1		5U
#define LRFDDBELL_SYSTIMOEV_MCESYSTIM2		6U
#define LRFDDBELL_SYSTIMOEV_MDMHW0		7U
#define LRFDDBELL_SYSTIMOEV_MDMHW1		8U
#define LRFDDBELL_SYSTIMOEV_MDMHW2		9U
#define LRFDDBELL_SYSTIMOEV_PBESYSTIM0		10U
#define LRFDDBELL_SYSTIMOEV_PBESYSTIM1		11U
#define LRFDDBELL_SYSTIMOEV_PBESYSTIM2		12U

/* --- LRFDDBELL_SYSTDMATRIG fields ---------------------------------------- */

#define LRFDDBELL_SYSTDMATRIG_DMA		BIT3
#define LRFDDBELL_SYSTDMATRIG_SYST2		BIT2
#define LRFDDBELL_SYSTDMATRIG_SYST1		BIT1
#define LRFDDBELL_SYSTDMATRIG_SYST0		BIT0

/* --- LRFDDBELL interrupt flags (IMASK / RIS / MIS / ISET / ICLR) --------- */

/** @defgroup lrfd_int LRFD Doorbell interrupt flags
 * @{*/
#define LRFDDBELL_INT_PBE0			BIT0
#define LRFDDBELL_INT_PBE1			BIT1
#define LRFDDBELL_INT_PBE2			BIT2
#define LRFDDBELL_INT_PBE3			BIT3
#define LRFDDBELL_INT_PBE4			BIT4
#define LRFDDBELL_INT_PBE5			BIT5
#define LRFDDBELL_INT_PBE6			BIT6
#define LRFDDBELL_INT_PBE7			BIT7
#define LRFDDBELL_INT_PBE8			BIT8
#define LRFDDBELL_INT_PBE9			BIT9
#define LRFDDBELL_INT_PBE10			BIT10
#define LRFDDBELL_INT_PBE11			BIT11
#define LRFDDBELL_INT_PBE12			BIT12
#define LRFDDBELL_INT_PBE13			BIT13
#define LRFDDBELL_INT_PBE14			BIT14
#define LRFDDBELL_INT_PBE15			BIT15

/* Standard PBE firmware IRQ aliases (common / BLE5) */
#define LRFDDBELL_INT_OPDONE			LRFDDBELL_INT_PBE0
#define LRFDDBELL_INT_PINGRSP			LRFDDBELL_INT_PBE1
#define LRFDDBELL_INT_RXCTRL			LRFDDBELL_INT_PBE2
#define LRFDDBELL_INT_RXCTRLACK			LRFDDBELL_INT_PBE3
#define LRFDDBELL_INT_RXNOK			LRFDDBELL_INT_PBE4
#define LRFDDBELL_INT_RXIGN			LRFDDBELL_INT_PBE5
#define LRFDDBELL_INT_RXEMPTY			LRFDDBELL_INT_PBE6
#define LRFDDBELL_INT_RXFOVFL			LRFDDBELL_INT_PBE7
#define LRFDDBELL_INT_RXOK			LRFDDBELL_INT_PBE8
#define LRFDDBELL_INT_TXCTRL			LRFDDBELL_INT_PBE9
#define LRFDDBELL_INT_TXCTRLACKACK		LRFDDBELL_INT_PBE10
#define LRFDDBELL_INT_TXRETRANS			LRFDDBELL_INT_PBE11
#define LRFDDBELL_INT_TXACK			LRFDDBELL_INT_PBE12
#define LRFDDBELL_INT_TXDONE			LRFDDBELL_INT_PBE13
#define LRFDDBELL_INT_TXCTRLACK			LRFDDBELL_INT_PBE14
#define LRFDDBELL_INT_OPERROR			LRFDDBELL_INT_PBE15

#define LRFDDBELL_INT_RXFIFO			BIT16
#define LRFDDBELL_INT_TXFIFO			BIT17
#define LRFDDBELL_INT_LOL			BIT18
#define LRFDDBELL_INT_LOCK			BIT19
#define LRFDDBELL_INT_RFESOFT0			BIT20
#define LRFDDBELL_INT_RFESOFT1			BIT21
#define LRFDDBELL_INT_RFEDONE			BIT22
#define LRFDDBELL_INT_MDMSOFT0			BIT23
#define LRFDDBELL_INT_MDMSOFT1			BIT24
#define LRFDDBELL_INT_MDMSOFT2			BIT25
#define LRFDDBELL_INT_MDMOUT			BIT26
#define LRFDDBELL_INT_MDMIN			BIT27
#define LRFDDBELL_INT_MDMDONE			BIT28
#define LRFDDBELL_INT_SYSTIM0			BIT29
#define LRFDDBELL_INT_SYSTIM1			BIT30
#define LRFDDBELL_INT_SYSTIM2			BIT31
#define LRFDDBELL_INT_ALL			0xFFFFFFFFU
/**@}*/

/* --- LRFDPBE / LRFDPBE32 / FIFO registers -------------------------------- */

#define LRFDPBE_ENABLE				MMIO32(LRFDPBE_BASE + 0x000U)
#define LRFDPBE_FWSRC				MMIO32(LRFDPBE_BASE + 0x004U)
#define LRFDPBE_INIT				MMIO32(LRFDPBE_BASE + 0x008U)
#define LRFDPBE_IRQ				MMIO32(LRFDPBE_BASE + 0x010U)
#define LRFDPBE_EVT0				MMIO32(LRFDPBE_BASE + 0x014U)
#define LRFDPBE_EVT1				MMIO32(LRFDPBE_BASE + 0x018U)
#define LRFDPBE_EVTMSK0				MMIO32(LRFDPBE_BASE + 0x01CU)
#define LRFDPBE_EVTMSK1				MMIO32(LRFDPBE_BASE + 0x020U)
#define LRFDPBE_EVTCLR0				MMIO32(LRFDPBE_BASE + 0x024U)
#define LRFDPBE_EVTCLR1				MMIO32(LRFDPBE_BASE + 0x028U)
#define LRFDPBE_PDREQ				MMIO32(LRFDPBE_BASE + 0x02CU)
#define LRFDPBE_API				MMIO32(LRFDPBE_BASE + 0x030U)
#define LRFDPBE_RFEAPI				MMIO32(LRFDPBE_BASE + 0x064U)
#define LRFDPBE_RFEMSGBOX			MMIO32(LRFDPBE_BASE + 0x070U)
#define LRFDPBE_MDMSYNCAL			MMIO32(LRFDPBE_BASE + 0x080U)
#define LRFDPBE_MDMSYNCAH			MMIO32(LRFDPBE_BASE + 0x084U)
#define LRFDPBE_MDMSYNCBL			MMIO32(LRFDPBE_BASE + 0x088U)
#define LRFDPBE_MDMSYNCBH			MMIO32(LRFDPBE_BASE + 0x08CU)
#define LRFDPBE_POLY0L				MMIO32(LRFDPBE_BASE + 0x0A0U)
#define LRFDPBE_POLY0H				MMIO32(LRFDPBE_BASE + 0x0A4U)
#define LRFDPBE_POLY1L				MMIO32(LRFDPBE_BASE + 0x0A8U)
#define LRFDPBE_POLY1H				MMIO32(LRFDPBE_BASE + 0x0ACU)
#define LRFDPBE_PHACFG				MMIO32(LRFDPBE_BASE + 0x0B0U)
#define LRFDPBE_FCFG0				MMIO32(LRFDPBE_BASE + 0x0B4U)
#define LRFDPBE_FCFG1				MMIO32(LRFDPBE_BASE + 0x0B8U)
#define LRFDPBE_FCFG2				MMIO32(LRFDPBE_BASE + 0x0BCU)
#define LRFDPBE_FCFG3				MMIO32(LRFDPBE_BASE + 0x0C0U)
#define LRFDPBE_FCFG4				MMIO32(LRFDPBE_BASE + 0x0C4U)
#define LRFDPBE_FCFG5				MMIO32(LRFDPBE_BASE + 0x0C8U)
#define LRFDPBE_RXFWBTHRS			MMIO32(LRFDPBE_BASE + 0x0CCU)
#define LRFDPBE_RXFRBTHRS			MMIO32(LRFDPBE_BASE + 0x0D0U)
#define LRFDPBE_TXFWBTHRS			MMIO32(LRFDPBE_BASE + 0x0D4U)
#define LRFDPBE_TXFRBTHRS			MMIO32(LRFDPBE_BASE + 0x0D8U)
#define LRFDPBE_GPOCTRL				MMIO32(LRFDPBE_BASE + 0x114U)
#define LRFDPBE_FCMD_OFFSET			0x1A0U
#define LRFDPBE_FSTAT_OFFSET			0x1A4U
#define LRFDPBE_RXFRP_OFFSET			0x1ACU
#define LRFDPBE_RXFSRP_OFFSET			0x1B4U
#define LRFDPBE_TXFWP_OFFSET			0x1B8U
#define LRFDPBE_TXFRP_OFFSET			0x1BCU
#define LRFDPBE_FCMD				MMIO32(LRFDPBE_BASE + \
						       LRFDPBE_FCMD_OFFSET)
#define LRFDPBE_FSTAT				MMIO32(LRFDPBE_BASE + \
						       LRFDPBE_FSTAT_OFFSET)
#define LRFDPBE_RXFWP				MMIO32(LRFDPBE_BASE + 0x1A8U)
#define LRFDPBE_RXFRP				MMIO32(LRFDPBE_BASE + \
						       LRFDPBE_RXFRP_OFFSET)
#define LRFDPBE_RXFSWP				MMIO32(LRFDPBE_BASE + 0x1B0U)
#define LRFDPBE_RXFSRP				MMIO32(LRFDPBE_BASE + \
						       LRFDPBE_RXFSRP_OFFSET)
#define LRFDPBE_TXFWP				MMIO32(LRFDPBE_BASE + \
						       LRFDPBE_TXFWP_OFFSET)
#define LRFDPBE_TXFRP				MMIO32(LRFDPBE_BASE + \
						       LRFDPBE_TXFRP_OFFSET)
#define LRFDPBE_TXFSWP				MMIO32(LRFDPBE_BASE + 0x1C0U)
#define LRFDPBE_TXFSRP				MMIO32(LRFDPBE_BASE + 0x1C4U)
#define LRFDPBE_RXFWRITABLE			MMIO32(LRFDPBE_BASE + 0x1C8U)
#define LRFDPBE_RXFREADABLE			MMIO32(LRFDPBE_BASE + 0x1CCU)
#define LRFDPBE_TXFWRITABLE			MMIO32(LRFDPBE_BASE + 0x1D0U)
#define LRFDPBE_TXFREADABLE			MMIO32(LRFDPBE_BASE + 0x1D4U)

#define LRFDPBE32_MDMSYNCA			MMIO32(LRFDPBE32_BASE + 0x040U)
#define LRFDPBE32_MDMSYNCB			MMIO32(LRFDPBE32_BASE + 0x044U)
#define LRFDPBE32_POLY0				MMIO32(LRFDPBE32_BASE + 0x050U)
#define LRFDPBE32_POLY1				MMIO32(LRFDPBE32_BASE + 0x054U)

/** TX FIFO direct data port (8/16/32-bit accesses push/pop 1/2/4 bytes) */
#define LRFDTXF_TXD				MMIO32(LRFDTXF_BASE + 0x000U)
/** RX FIFO direct data port (8/16/32-bit accesses push/pop 1/2/4 bytes) */
#define LRFDRXF_RXD				MMIO32(LRFDRXF_BASE + 0x000U)

/* --- LRFDPBE field definitions ------------------------------------------- */

#define LRFDPBE_ENABLE_MDMF			BIT2
#define LRFDPBE_ENABLE_LOCTIM			BIT1
#define LRFDPBE_ENABLE_TOPSM			BIT0

#define LRFDPBE_INIT_RFE			BIT4
#define LRFDPBE_INIT_MDMF			BIT2
#define LRFDPBE_INIT_LOCTIM			BIT1
#define LRFDPBE_INIT_TOPSM			BIT0

#define LRFDPBE_PDREQ_TOPSMPDREQ		BIT0

/** @defgroup lrfd_pbe_api PBE API operation opcodes (common and BLE5)
 * @{*/
#define LRFDPBE_API_OP_MASK			0x0000001FU
#define LRFDPBE_API_OP_PING			0x00U
#define LRFDPBE_API_OP_STOP			0x01U
#define LRFDPBE_API_OP_EOPSTOP			0x02U
#define LRFDPBE_API_OP_BLE5_PERIPHERAL		0x03U
#define LRFDPBE_API_OP_BLE5_CENTRAL		0x04U
#define LRFDPBE_API_OP_BLE5_ADV			0x05U
#define LRFDPBE_API_OP_BLE5_SCAN		0x06U
#define LRFDPBE_API_OP_BLE5_INITIATOR		0x07U
#define LRFDPBE_API_OP_BLE5_RXRAW		0x08U
#define LRFDPBE_API_OP_BLE5_TXRAW		0x09U
#define LRFDPBE_API_OP_BLE5_CONNECT		0x0AU
/**@}*/

/** @defgroup lrfd_pbe_rfeapi PBE-to-RFE command opcodes (LRFDPBE_RFEAPI)
 * @{*/
#define LRFDPBE_RFEAPI_STOP			0x01U
#define LRFDPBE_RFEAPI_RX			0x03U
#define LRFDPBE_RFEAPI_CALPLL			0x04U
#define LRFDPBE_RFEAPI_STOPPLL			0x05U
/**@}*/

#define LRFDPBE_FCFG0_TXIRQMET			BIT7
#define LRFDPBE_FCFG0_RXIRQMET			BIT6
#define LRFDPBE_FCFG0_TXACOM			BIT5
#define LRFDPBE_FCFG0_TXADEAL			BIT4
#define LRFDPBE_FCFG0_RXACOM			BIT1
#define LRFDPBE_FCFG0_RXADEAL			BIT0

#define LRFDPBE_FCFG1_TXSTRT_MASK		0x000001FFU
#define LRFDPBE_FCFG2_TXHSIZE_SHIFT		8U
#define LRFDPBE_FCFG2_TXHSIZE_MASK		0x00000700U
#define LRFDPBE_FCFG2_TXSIZE_MASK		0x000000FFU
#define LRFDPBE_FCFG3_RXSTRT_MASK		0x000001FFU
#define LRFDPBE_FCFG4_RXHSIZE_SHIFT		8U
#define LRFDPBE_FCFG4_RXHSIZE_MASK		0x00000700U
#define LRFDPBE_FCFG4_RXSIZE_MASK		0x000000FFU

#define LRFDPBE_GPOCTRL_MASK			0x000000FFU

/** @defgroup lrfd_pbe_fcmd PBE FIFO command opcodes
 * @{*/
#define LRFDPBE_FCMD_RXFIFO_RESET		0x01U
#define LRFDPBE_FCMD_RXFIFO_DEALLOC		0x02U
#define LRFDPBE_FCMD_TXFIFO_COMMIT		0x03U
#define LRFDPBE_FCMD_TXFIFO_DISCARD		0x04U
#define LRFDPBE_FCMD_TXFIFO_RETRY		0x05U
#define LRFDPBE_FCMD_TXFIFO_DEALLOC		0x06U
#define LRFDPBE_FCMD_TXFIFO_RESET		0x07U
#define LRFDPBE_FCMD_RXFIFO_COMMIT		0x08U
#define LRFDPBE_FCMD_RXFIFO_DISCARD		0x09U
#define LRFDPBE_FCMD_RXFIFO_RETRY		0x0AU
#define LRFDPBE_FCMD_FIFO_RESET			0x0BU
#define LRFDPBE_FCMD_FIFO_DEALLOC		0x0CU
#define LRFDPBE_FCMD_FIFO_RETRY			0x0DU
#define LRFDPBE_FCMD_FIFO_DISCARD		0x0EU
#define LRFDPBE_FCMD_FIFO_COMMIT		0x0FU
/**@}*/

/** @defgroup lrfd_pbe_fstat PBE FIFO status flags
 * @{*/
#define LRFDPBE_FSTAT_TXUNFL			BIT11
#define LRFDPBE_FSTAT_TXOVFL			BIT10
#define LRFDPBE_FSTAT_TXEMPTY			BIT9
#define LRFDPBE_FSTAT_TXFULL			BIT8
#define LRFDPBE_FSTAT_RXUNFL			BIT3
#define LRFDPBE_FSTAT_RXOVFL			BIT2
#define LRFDPBE_FSTAT_RXEMPTY			BIT1
#define LRFDPBE_FSTAT_RXFULL			BIT0
/**@}*/

/* --- LRFDMDM / LRFDMDM32 registers (Modem) ------------------------------- */

#define LRFDMDM_ENABLE				MMIO32(LRFDMDM_BASE + 0x000U)
#define LRFDMDM_FWSRC				MMIO32(LRFDMDM_BASE + 0x004U)
#define LRFDMDM_INIT				MMIO32(LRFDMDM_BASE + 0x008U)
#define LRFDMDM_PDREQ				MMIO32(LRFDMDM_BASE + 0x058U)
#define LRFDMDM_RFECMDIN			MMIO32(LRFDMDM_BASE + 0x09CU)
#define LRFDMDM_SYSTIMEVTMUX0			MMIO32(LRFDMDM_BASE + 0x0B8U)
#define LRFDMDM_ADCDIGCONF			MMIO32(LRFDMDM_BASE + 0x0C0U)
#define LRFDMDM_BAUD				MMIO32(LRFDMDM_BASE + 0x0D4U)
#define LRFDMDM_BAUDPRE				MMIO32(LRFDMDM_BASE + 0x0D8U)
#define LRFDMDM_DEMMISC0			MMIO32(LRFDMDM_BASE + 0x0E0U)
#define LRFDMDM_DEMMISC1			MMIO32(LRFDMDM_BASE + 0x0E4U)
#define LRFDMDM_DEMMISC2			MMIO32(LRFDMDM_BASE + 0x0E8U)
#define LRFDMDM_DEMMISC3			MMIO32(LRFDMDM_BASE + 0x0ECU)
#define LRFDMDM_DEMIQMC0			MMIO32(LRFDMDM_BASE + 0x0F0U)
#define LRFDMDM_SPARE0				MMIO32(LRFDMDM_BASE + 0x124U)
#define LRFDMDM_SPARE3				MMIO32(LRFDMDM_BASE + 0x130U)
#define LRFDMDM_MODCTRL				MMIO32(LRFDMDM_BASE + 0x148U)

#define LRFDMDM32_DEMFRAC1_DEMFRAC0		MMIO32(LRFDMDM32_BASE + 0x0A8U)
#define LRFDMDM32_DEMFRAC3_DEMFRAC2		MMIO32(LRFDMDM32_BASE + 0x0ACU)

/* --- LRFDMDM field definitions ------------------------------------------- */

#define LRFDMDM_ENABLE_ADCDIG			BIT5
#define LRFDMDM_ENABLE_TXRXFIFO			BIT1
#define LRFDMDM_ENABLE_TOPSM			BIT0

#define LRFDMDM_INIT_ADCDIG			BIT5
#define LRFDMDM_INIT_TXRXFIFO			BIT1
#define LRFDMDM_INIT_TOPSM			BIT0
#define LRFDMDM_INIT_ALL			0x0000FFFFU

#define LRFDMDM_PDREQ_TOPSMPDREQ		BIT0

#define LRFDMDM_RFECMDIN_RX_RUNNING		BIT3

#define LRFDMDM_ADCDIGCONF_QBRANCHEN		BIT1
#define LRFDMDM_ADCDIGCONF_IBRANCHEN		BIT0

#define LRFDMDM_SYSTIMEVTMUX0_SEL0_SHIFT	0U
#define LRFDMDM_SYSTIMEVTMUX0_SEL0_MASK		0x0000003FU
#define LRFDMDM_SYSTIMEVTMUX0_SYNCFOUND		(21U << \
						 LRFDMDM_SYSTIMEVTMUX0_SEL0_SHIFT)

#define LRFDMDM_BAUDPRE_EXTRATEWORD_SHIFT	8U
#define LRFDMDM_BAUDPRE_EXTRATEWORD_MASK	0x00001F00U
#define LRFDMDM_BAUDPRE_PRESCALER_MASK		0x000000FFU

#define LRFDMDM_DEMMISC0_CMIXN_MASK		0x000003FFU

#define LRFDMDM_DEMMISC3_BDE1FILTMODE		BIT12
#define LRFDMDM_DEMMISC3_BDE1NUMSTAGES_SHIFT	7U
#define LRFDMDM_DEMMISC3_BDE1NUMSTAGES_MASK	BIT7
#define LRFDMDM_DEMMISC3_PDIFDECIM_SHIFT	5U
#define LRFDMDM_DEMMISC3_PDIFDECIM_MASK		0x00000060U
#define LRFDMDM_DEMMISC3_BDE2DECRATIO_SHIFT	0U
#define LRFDMDM_DEMMISC3_BDE2DECRATIO_MASK	0x0000001FU

#define LRFDMDM_MODCTRL_TONEINSERT		BIT1

/* --- LRFDRFE / LRFDRFE32 registers (RF Engine) --------------------------- */

#define LRFDRFE_ENABLE				MMIO32(LRFDRFE_BASE + 0x000U)
#define LRFDRFE_INIT				MMIO32(LRFDRFE_BASE + 0x008U)
#define LRFDRFE_PDREQ				MMIO32(LRFDRFE_BASE + 0x00CU)
#define LRFDRFE_MSGBOX				MMIO32(LRFDRFE_BASE + 0x054U)
#define LRFDRFE_RSSIOFFSET			MMIO32(LRFDRFE_BASE + 0x088U)
#define LRFDRFE_SPARE0				MMIO32(LRFDRFE_BASE + 0x098U)
#define LRFDRFE_SPARE1				MMIO32(LRFDRFE_BASE + 0x09CU)
#define LRFDRFE_SPARE5				MMIO32(LRFDRFE_BASE + 0x0ACU)
#define LRFDRFE_LNA				MMIO32(LRFDRFE_BASE + 0x0B0U)
#define LRFDRFE_IFAMPRFLDO			MMIO32(LRFDRFE_BASE + 0x0B4U)
#define LRFDRFE_PA0				MMIO32(LRFDRFE_BASE + 0x0B8U)
#define LRFDRFE_IFADC0				MMIO32(LRFDRFE_BASE + 0x0C4U)
#define LRFDRFE_IFADC1				MMIO32(LRFDRFE_BASE + 0x0C8U)
#define LRFDRFE_IFADCLF				MMIO32(LRFDRFE_BASE + 0x0CCU)
#define LRFDRFE_IFADCQUANT			MMIO32(LRFDRFE_BASE + 0x0D0U)
#define LRFDRFE_IFADCALDO			MMIO32(LRFDRFE_BASE + 0x0D4U)
#define LRFDRFE_IFADCDLDO			MMIO32(LRFDRFE_BASE + 0x0D8U)
#define LRFDRFE_ATSTREFL			MMIO32(LRFDRFE_BASE + 0x0E0U)
#define LRFDRFE_ATSTREFH			MMIO32(LRFDRFE_BASE + 0x0E4U)
#define LRFDRFE_DCO				MMIO32(LRFDRFE_BASE + 0x0E8U)
#define LRFDRFE_TDCLDO				MMIO32(LRFDRFE_BASE + 0x0F4U)
#define LRFDRFE_DCOLDO0				MMIO32(LRFDRFE_BASE + 0x0F8U)
#define LRFDRFE_DCOLDO1				MMIO32(LRFDRFE_BASE + 0x0FCU)
#define LRFDRFE_MOD0				MMIO32(LRFDRFE_BASE + 0x140U)
#define LRFDRFE_MOD1				MMIO32(LRFDRFE_BASE + 0x144U)
#define LRFDRFE_DIVCTL				MMIO32(LRFDRFE_BASE + 0x20CU)
#define LRFDRFE_RSSI				MMIO32(LRFDRFE_BASE + 0x21CU)
#define LRFDRFE_RSSIMAX				MMIO32(LRFDRFE_BASE + 0x220U)
#define LRFDRFE_DIVSTA				MMIO32(LRFDRFE_BASE + 0x22CU)

#define LRFDRFE32_ATSTREF			MMIO32(LRFDRFE32_BASE + 0x070U)
#define LRFDRFE32_PRE1_PRE0			MMIO32(LRFDRFE32_BASE + 0x080U)
#define LRFDRFE32_PRE3_PRE2			MMIO32(LRFDRFE32_BASE + 0x084U)
#define LRFDRFE32_DTX(n)			MMIO32(LRFDRFE32_BASE + \
						       0x0A4U + ((n) * 4U))
#define LRFDRFE32_PLLM0				MMIO32(LRFDRFE32_BASE + 0x0BCU)
#define LRFDRFE32_PLLM1				MMIO32(LRFDRFE32_BASE + 0x0C0U)
#define LRFDRFE32_CALMMID_CALMCRS		MMIO32(LRFDRFE32_BASE + 0x0C4U)
#define LRFDRFE32_DIVIDEND			MMIO32(LRFDRFE32_BASE + 0x118U)
#define LRFDRFE32_DIVISOR			MMIO32(LRFDRFE32_BASE + 0x11CU)
#define LRFDRFE32_QUOTIENT			MMIO32(LRFDRFE32_BASE + 0x120U)

/* --- LRFDRFE / LRFDRFE32 field definitions ------------------------------- */

#define LRFDRFE_ENABLE_ACC1			BIT3
#define LRFDRFE_ENABLE_ACC0			BIT2
#define LRFDRFE_ENABLE_LOCTIM			BIT1
#define LRFDRFE_ENABLE_TOPSM			BIT0

#define LRFDRFE_INIT_ACC1			BIT3
#define LRFDRFE_INIT_ACC0			BIT2
#define LRFDRFE_INIT_LOCTIM			BIT1
#define LRFDRFE_INIT_TOPSM			BIT0

#define LRFDRFE_PDREQ_TOPSMPDREQ		BIT0

#define LRFDRFE_MSGBOX_BOOT_DONE		4U

#define LRFDRFE_LNA_EN				BIT0

#define LRFDRFE_DIVCTL_RXPH90DIV		BIT3
#define LRFDRFE_DIVCTL_RXPH0DIV			BIT2

#define LRFDRFE_IFAMPRFLDO_TRIM_SHIFT		9U
#define LRFDRFE_IFAMPRFLDO_TRIM_MASK		0x0000FE00U
#define LRFDRFE_IFAMPRFLDO_AAFCAP_SHIFT		4U
#define LRFDRFE_IFAMPRFLDO_AAFCAP_MASK		0x000000F0U

#define LRFDRFE_PA0_IB_SHIFT			5U
#define LRFDRFE_PA0_IB_MASK			0x000007E0U
#define LRFDRFE_PA0_IB_MAX			63U
#define LRFDRFE_PA0_TRIM_MASK			0x0000001FU

#define LRFDRFE_IFADCQUANT_QUANTTHR_MASK	0x00000007U
#define LRFDRFE_IFADC0_DITHERTRIM_MASK		0x00007000U
#define LRFDRFE_IFADC0_DITHEREN_MASK		0x00000C00U
#define LRFDRFE_IFADC0_INT2ADJ_MASK		0x000000F0U
#define LRFDRFE_IFADC0_AAFCAP_MASK		0x0000000CU
#define LRFDRFE_IFADC1_NRZ			BIT15
#define LRFDRFE_IFADC1_TRIM_MASK		0x00007E00U

#define LRFDRFE_DCO_TAILRESTRIM_SHIFT		3U
#define LRFDRFE_DCO_TAILRESTRIM_MASK		0x00000078U
#define LRFDRFE_DIVLDO_VOUTTRIM_SHIFT		8U
#define LRFDRFE_DIVLDO_VOUTTRIM_MASK		0x00007F00U
#define LRFDRFE_TDCLDO_VOUTTRIM_SHIFT		8U
#define LRFDRFE_TDCLDO_VOUTTRIM_MASK		0x00007F00U
#define LRFDRFE_DCOLDO0_SECONDTRIM_SHIFT	8U
#define LRFDRFE_DCOLDO0_SECONDTRIM_MASK		0x00003F00U
#define LRFDRFE_DCOLDO0_FIRSTTRIM_SHIFT		4U
#define LRFDRFE_DCOLDO0_FIRSTTRIM_MASK		0x000000F0U

#define LRFDRFE_MOD0_SHPGAIN_SHIFT		4U
#define LRFDRFE_MOD0_SHPGAIN_MASK		0x00000030U
#define LRFDRFE_MOD1_FOFF_MASK			0x00000FFFU

#define LRFDRFE_RSSI_VAL_MASK			0x000000FFU
#define LRFDRFE_RSSIMAX_VAL_MASK		0x000000FFU
#define LRFDRFE_DIVSTA_STAT_BUSY		BIT0

#define LRFDRFE32_ATSTREF_BIAS			BIT25
#define LRFDRFE32_PRE1_PRE0_PLLDIV1_SHIFT	8U
#define LRFDRFE32_PRE1_PRE0_PLLDIV1_MASK	0x00003F00U
#define LRFDRFE32_PRE1_PRE0_PLLDIV0_SHIFT	0U
#define LRFDRFE32_PRE1_PRE0_PLLDIV0_MASK	0x0000003FU
#define LRFDRFE32_PRE3_PRE2_MIDCALDIV_SHIFT	12U
#define LRFDRFE32_PRE3_PRE2_MIDCALDIV_MASK	0x001FF000U
#define LRFDRFE32_PRE3_PRE2_CRSCALDIV_SHIFT	6U
#define LRFDRFE32_PRE3_PRE2_CRSCALDIV_MASK	0x00000FC0U
#define LRFDRFE32_PLLM0_VAL_SHIFT		2U
#define LRFDRFE32_PLLM1_VAL_SHIFT		2U
#define LRFDRFE32_CALMMID_SHIFT			16U
#define LRFDRFE32_CALMCRS_SHIFT			0U

/* --- LRFDTRC & LRFDS2R registers ----------------------------------------- */

#define LRFDTRC_CFG				MMIO32(LRFDTRC_BASE + 0x000U)
#define LRFDS2R_CFG				MMIO32(LRFDS2R_BASE + 0x000U)
#define LRFDS2R_START				MMIO32(LRFDS2R_BASE + 0x004U)
#define LRFDS2R_STOP				MMIO32(LRFDS2R_BASE + 0x008U)
#define LRFDS2R_STAT				MMIO32(LRFDS2R_BASE + 0x00CU)
#define LRFDS2R_TRIG				MMIO32(LRFDS2R_BASE + 0x010U)

#define LRFDS2R_CFG_TRIGMODE_ONESHOT		0x00000000U
#define LRFDS2R_CFG_TRIGMODE_PERIODIC		BIT3
#define LRFDS2R_CFG_SEL_SYNTH			0x00000000U
#define LRFDS2R_CFG_SEL_ADCDIG			0x00000002U
#define LRFDS2R_CFG_SEL_FRONTEND		0x00000004U
#define LRFDS2R_CFG_SEL_DECSTAGE		0x00000006U
#define LRFDS2R_CFG_CTL_EN			BIT0
#define LRFDS2R_STAT_RUNNING			BIT0
#define LRFDS2R_TRIG_ARM			BIT0

/* --- PBE / RFE Common RAM registers -------------------------------------- */

#define LRFD_PBE_RAM_CMDPAR0			MMIO16(LRFD_BUFRAM_BASE + \
						       0x000U)
#define LRFD_PBE_RAM_CMDPAR1			MMIO16(LRFD_BUFRAM_BASE + \
						       0x002U)
#define LRFD_PBE_RAM_MSGBOX			MMIO16(LRFD_BUFRAM_BASE + \
						       0x004U)
#define LRFD_PBE_RAM_ENDCAUSE			MMIO16(LRFD_BUFRAM_BASE + \
						       0x006U)
#define LRFD_PBE_RAM_FIFOCMDADD			MMIO16(LRFD_BUFRAM_BASE + \
						       0x008U)

/** @defgroup lrfd_pbe_endcause PBE common RAM ENDCAUSE status codes
 * @{*/
#define LRFD_PBE_ENDCAUSE_MASK			0x00FFU
#define LRFD_PBE_ENDCAUSE_ENDOK			0x00U
#define LRFD_PBE_ENDCAUSE_RXTIMEOUT		0x01U
#define LRFD_PBE_ENDCAUSE_NOSYNC		0x02U
#define LRFD_PBE_ENDCAUSE_RXERR			0x03U
#define LRFD_PBE_ENDCAUSE_CONNECT		0x04U
#define LRFD_PBE_ENDCAUSE_MAXNAK		0x06U
#define LRFD_PBE_ENDCAUSE_SCANRSP		0x06U
#define LRFD_PBE_ENDCAUSE_EOPSTOP		0x07U
#define LRFD_PBE_ENDCAUSE_ERR_RXF		0xF9U
#define LRFD_PBE_ENDCAUSE_ERR_TXF		0xFAU
#define LRFD_PBE_ENDCAUSE_ERR_SYNTH		0xFBU
#define LRFD_PBE_ENDCAUSE_ERR_STOP		0xFCU
#define LRFD_PBE_ENDCAUSE_ERR_PAR		0xFDU
#define LRFD_PBE_ENDCAUSE_ERR_BADOP		0xFEU
#define LRFD_PBE_ENDCAUSE_ERR_INTERNAL		0xFFU
/**@}*/

/* --- BLE5 PBE RAM registers (LRFD_BUFRAM_BASE) --------------------------- */

#define LRFD_PBE_BLE5_PHY			MMIO16(LRFD_BUFRAM_BASE + \
						       0x020U)
#define LRFD_PBE_BLE5_PRETXIFS			MMIO16(LRFD_BUFRAM_BASE + \
						       0x024U)
#define LRFD_PBE_BLE5_PRERXIFS			MMIO16(LRFD_BUFRAM_BASE + \
						       0x026U)
#define LRFD_PBE_BLE5_RXTIMEOUT			MMIO16(LRFD_BUFRAM_BASE + \
						       0x028U)
#define LRFD_PBE_BLE5_SYNTHCALTIMEOUT		MMIO16(LRFD_BUFRAM_BASE + \
						       0x02AU)
#define LRFD_PBE_BLE5_RECALTIMEOUT		MMIO16(LRFD_BUFRAM_BASE + \
						       0x02CU)
#define LRFD_PBE_BLE5_ADRMODE			MMIO16(LRFD_BUFRAM_BASE + \
						       0x02EU)
#define LRFD_PBE_BLE5_RPACONNECT		MMIO16(LRFD_BUFRAM_BASE + \
						       0x030U)
#define LRFD_PBE_BLE5_FIFOCFG			MMIO16(LRFD_BUFRAM_BASE + \
						       0x032U)
#define LRFD_PBE_BLE5_STATUSBYTE		MMIO16(LRFD_BUFRAM_BASE + \
						       0x034U)
#define LRFD_PBE_BLE5_NAKHUB			MMIO16(LRFD_BUFRAM_BASE + \
						       0x036U)
#define LRFD_PBE_BLE5_WHITEINIT			MMIO16(LRFD_BUFRAM_BASE + \
						       0x038U)
#define LRFD_PBE_BLE5_EXTRABYTES		MMIO16(LRFD_BUFRAM_BASE + \
						       0x03AU)
#define LRFD_PBE_BLE5_COEXT1			MMIO16(LRFD_BUFRAM_BASE + \
						       0x03CU)
#define LRFD_PBE_BLE5_COEXCFG			MMIO16(LRFD_BUFRAM_BASE + \
						       0x03EU)
#define LRFD_PBE_BLE5_FLAGS2			MMIO16(LRFD_BUFRAM_BASE + \
						       0x040U)
#define LRFD_PBE_BLE5_CRCINITL			MMIO16(LRFD_BUFRAM_BASE + \
						       0x044U)
#define LRFD_PBE_BLE5_CRCINITH			MMIO16(LRFD_BUFRAM_BASE + \
						       0x046U)
#define LRFD_PBE_BLE5_CRCINIT32			MMIO32(LRFD_BUFRAM_BASE + \
						       0x044U)
#define LRFD_PBE_BLE5_SEQSTAT			MMIO16(LRFD_BUFRAM_BASE + \
						       0x048U)
#define LRFD_PBE_BLE5_AECFG			MMIO16(LRFD_BUFRAM_BASE + \
						       0x04EU)
#define LRFD_PBE_BLE5_MAXLEN			MMIO16(LRFD_BUFRAM_BASE + \
						       0x058U)
#define LRFD_PBE_BLE5_FILTPOLICY		MMIO16(LRFD_BUFRAM_BASE + \
						       0x05AU)
#define LRFD_PBE_BLE5_OWNADRTYPE		MMIO16(LRFD_BUFRAM_BASE + \
						       0x05CU)
#define LRFD_PBE_BLE5_PEERADRTYPE		MMIO16(LRFD_BUFRAM_BASE + \
						       0x060U)
#define LRFD_PBE_BLE5_OWNADRL			MMIO16(LRFD_BUFRAM_BASE + \
						       0x062U)
#define LRFD_PBE_BLE5_OWNADRM			MMIO16(LRFD_BUFRAM_BASE + \
						       0x064U)
#define LRFD_PBE_BLE5_OWNADRH			MMIO16(LRFD_BUFRAM_BASE + \
						       0x066U)
#define LRFD_PBE_BLE5_PEERADRL			MMIO16(LRFD_BUFRAM_BASE + \
						       0x074U)
#define LRFD_PBE_BLE5_PEERADRM			MMIO16(LRFD_BUFRAM_BASE + \
						       0x076U)
#define LRFD_PBE_BLE5_PEERADRH			MMIO16(LRFD_BUFRAM_BASE + \
						       0x078U)
#define LRFD_PBE_BLE5_NTXDONE			MMIO16(LRFD_BUFRAM_BASE + \
						       0x07AU)
#define LRFD_PBE_BLE5_NTXACK			MMIO16(LRFD_BUFRAM_BASE + \
						       0x07CU)
#define LRFD_PBE_BLE5_NTXCTLACK			MMIO16(LRFD_BUFRAM_BASE + \
						       0x07EU)
#define LRFD_PBE_BLE5_NTXCTL			MMIO16(LRFD_BUFRAM_BASE + \
						       0x080U)
#define LRFD_PBE_BLE5_NTXRETRANS		MMIO16(LRFD_BUFRAM_BASE + \
						       0x082U)
#define LRFD_PBE_BLE5_NRXNOK			MMIO16(LRFD_BUFRAM_BASE + \
						       0x084U)
#define LRFD_PBE_BLE5_NRXIGNORED		MMIO16(LRFD_BUFRAM_BASE + \
						       0x086U)
#define LRFD_PBE_BLE5_NRXEMPTY			MMIO16(LRFD_BUFRAM_BASE + \
						       0x088U)
#define LRFD_PBE_BLE5_NRXFIFOFULL		MMIO16(LRFD_BUFRAM_BASE + \
						       0x08AU)
#define LRFD_PBE_BLE5_NRXOK			MMIO16(LRFD_BUFRAM_BASE + \
						       0x08CU)
#define LRFD_PBE_BLE5_NTX			MMIO16(LRFD_BUFRAM_BASE + \
						       0x08EU)
#define LRFD_PBE_BLE5_NRXCTL			MMIO16(LRFD_BUFRAM_BASE + \
						       0x090U)
#define LRFD_PBE_BLE5_NRXCTLACK			MMIO16(LRFD_BUFRAM_BASE + \
						       0x092U)
#define LRFD_PBE_BLE5_LASTRSSI			MMIO16(LRFD_BUFRAM_BASE + \
						       0x094U)
#define LRFD_PBE_BLE5_FIRSTRXTIMEOUT		MMIO16(LRFD_BUFRAM_BASE + \
						       0x096U)
#define LRFD_PBE_BLE5_LASTTIMESTAMPL		MMIO16(LRFD_BUFRAM_BASE + \
						       0x098U)
#define LRFD_PBE_BLE5_LASTTIMESTAMPH		MMIO16(LRFD_BUFRAM_BASE + \
						       0x09AU)
#define LRFD_PBE_BLE5_LASTTS32			MMIO32(LRFD_BUFRAM_BASE + \
						       0x098U)
#define LRFD_PBE_BLE5_MDCFG			MMIO16(LRFD_BUFRAM_BASE + \
						       0x09CU)
#define LRFD_PBE_BLE5_ADVCFG			MMIO16(LRFD_BUFRAM_BASE + \
						       0x09EU)
#define LRFD_PBE_BLE5_FIRSTTIMESTAMPL		MMIO16(LRFD_BUFRAM_BASE + \
						       0x0A4U)
#define LRFD_PBE_BLE5_FIRSTTIMESTAMPH		MMIO16(LRFD_BUFRAM_BASE + \
						       0x0A6U)
#define LRFD_PBE_BLE5_FIRSTTS32			MMIO32(LRFD_BUFRAM_BASE + \
						       0x0A4U)
#define LRFD_PBE_BLE5_FL1RESULT			MMIO16(LRFD_BUFRAM_BASE + \
						       0x0A8U)
#define LRFD_PBE_BLE5_FL1MASK			MMIO16(LRFD_BUFRAM_BASE + \
						       0x0AAU)
#define LRFD_PBE_BLE5_FL2RESULT			MMIO16(LRFD_BUFRAM_BASE + \
						       0x0ACU)
#define LRFD_PBE_BLE5_FL2MASK			MMIO16(LRFD_BUFRAM_BASE + \
						       0x0AEU)
#define LRFD_PBE_BLE5_FLSTAT			MMIO16(LRFD_BUFRAM_BASE + \
						       0x0B0U)
#define LRFD_PBE_BLE5_OPCFG			MMIO16(LRFD_BUFRAM_BASE + \
						       0x0BAU)
#define LRFD_PBE_BLE5_OPDIR			MMIO16(LRFD_BUFRAM_BASE + \
						       0x0BCU)

/** Number of entries per BLE5 PBE hardware filter list (FL1 / FL2) */
#define LRFD_PBE_BLE5_FL_ENTRIES		16U
#define LRFD_PBE_BLE5_FL1INFO(n)		MMIO16(LRFD_BUFRAM_BASE + \
						       0x0C0U + ((n) * 8U))
#define LRFD_PBE_BLE5_FL1ADRL(n)		MMIO16(LRFD_BUFRAM_BASE + \
						       0x0C2U + ((n) * 8U))
#define LRFD_PBE_BLE5_FL1ADRM(n)		MMIO16(LRFD_BUFRAM_BASE + \
						       0x0C4U + ((n) * 8U))
#define LRFD_PBE_BLE5_FL1ADRH(n)		MMIO16(LRFD_BUFRAM_BASE + \
						       0x0C6U + ((n) * 8U))
#define LRFD_PBE_BLE5_FL2INFO(n)		MMIO16(LRFD_BUFRAM_BASE + \
						       0x140U + ((n) * 8U))
#define LRFD_PBE_BLE5_FL2ADRL(n)		MMIO16(LRFD_BUFRAM_BASE + \
						       0x142U + ((n) * 8U))
#define LRFD_PBE_BLE5_FL2ADRM(n)		MMIO16(LRFD_BUFRAM_BASE + \
						       0x144U + ((n) * 8U))
#define LRFD_PBE_BLE5_FL2ADRH(n)		MMIO16(LRFD_BUFRAM_BASE + \
						       0x146U + ((n) * 8U))

/* BLE5 PBE RAM bitfield definitions */
#define LRFD_PBE_BLE5_FIFOCFG_APPENDTS		BIT8
#define LRFD_PBE_BLE5_FIFOCFG_APPENDRSSI	BIT7
#define LRFD_PBE_BLE5_FIFOCFG_APPENDFREQEST	BIT6
#define LRFD_PBE_BLE5_FIFOCFG_APPENDLQI		BIT5
#define LRFD_PBE_BLE5_FIFOCFG_APPENDSTATUS	BIT4
#define LRFD_PBE_BLE5_FIFOCFG_APPENDCRC		BIT3
#define LRFD_PBE_BLE5_FIFOCFG_AUTOFLUSHEMPTY	BIT2
#define LRFD_PBE_BLE5_FIFOCFG_AUTOFLUSHIGN	BIT1
#define LRFD_PBE_BLE5_FIFOCFG_AUTOFLUSHCRC	BIT0

#define LRFD_PBE_BLE5_STATUS_SYNCINFOONLY	BIT5
#define LRFD_PBE_BLE5_STATUS_ADRIGNORED		BIT4
#define LRFD_PBE_BLE5_STATUS_IGNORED		BIT3
#define LRFD_PBE_BLE5_STATUS_CRCERR		BIT2
#define LRFD_PBE_BLE5_STATUS_PHY_MASK		0x0003U
#define LRFD_PBE_BLE5_STATUS_PHY_1M		0x0000U
#define LRFD_PBE_BLE5_STATUS_PHY_2M		0x0001U
#define LRFD_PBE_BLE5_STATUS_PHY_CODED_125K	0x0002U
#define LRFD_PBE_BLE5_STATUS_PHY_CODED_500K	0x0003U

#define LRFD_PBE_BLE5_FLAGS2_FIRSTTIMESTAMP	BIT12

#define LRFD_PBE_BLE5_SEQSTAT_CTLACKPEND	BIT7
#define LRFD_PBE_BLE5_SEQSTAT_CTLACK		BIT6
#define LRFD_PBE_BLE5_SEQSTAT_CTLTX		BIT5
#define LRFD_PBE_BLE5_SEQSTAT_EMPTY		BIT4
#define LRFD_PBE_BLE5_SEQSTAT_FIRSTPKT		BIT3
#define LRFD_PBE_BLE5_SEQSTAT_NEXTTXSN		BIT2
#define LRFD_PBE_BLE5_SEQSTAT_LASTTXSN		BIT1
#define LRFD_PBE_BLE5_SEQSTAT_LASTRXSN		BIT0

#define LRFD_PBE_BLE5_ADVCFG_EXTENDED		BIT3
#define LRFD_PBE_BLE5_ADVCFG_DIRECTED		BIT2
#define LRFD_PBE_BLE5_ADVCFG_SCANNABLE		BIT1
#define LRFD_PBE_BLE5_ADVCFG_CONNECTABLE	BIT0

#define LRFD_PBE_BLE5_OPDIR_RX			0x0000U
#define LRFD_PBE_BLE5_OPDIR_TX			0x0001U

#define LRFD_RFE_RAM_K5				MMIO16(LRFD_RFERAM_BASE + \
						       0x81AU)
#define LRFD_RFE_RAM_RXIF			MMIO16(LRFD_RFERAM_BASE + \
						       0x81CU)
#define LRFD_RFE_RAM_TXIF			MMIO16(LRFD_RFERAM_BASE + \
						       0x81EU)
#define LRFD_RFE_RAM_RTRIMOFF			MMIO16(LRFD_RFERAM_BASE + \
						       0x820U)
#define LRFD_RFE_RAM_RTRIMMIN			MMIO16(LRFD_RFERAM_BASE + \
						       0x822U)
#define LRFD_RFE_RAM_DIVLDOI			MMIO16(LRFD_RFERAM_BASE + \
						       0x828U)
#define LRFD_RFE_RAM_DIVLDOF			MMIO16(LRFD_RFERAM_BASE + \
						       0x82AU)
#define LRFD_RFE_RAM_DIVLDOIOFF			MMIO16(LRFD_RFERAM_BASE + \
						       0x82CU)
#define LRFD_RFE_RAM_IFAMPRFLDOTX		MMIO16(LRFD_RFERAM_BASE + \
						       0x834U)
#define LRFD_RFE_RAM_IFAMPRFLDODEFAULT		MMIO16(LRFD_RFERAM_BASE + \
						       0x836U)
#define LRFD_RFE_RAM_PHYRSSIOFFSET		MMIO16(LRFD_RFERAM_BASE + \
						       0x842U)
#define LRFD_RFE_RAM_SPARE0SHADOW		MMIO16(LRFD_RFERAM_BASE + \
						       0x844U)
#define LRFD_RFE_RAM_SPARE1SHADOW		MMIO16(LRFD_RFERAM_BASE + \
						       0x846U)
#define LRFD_RFE_RAM_AGCINFO			MMIO16(LRFD_RFERAM_BASE + \
						       0x848U)
#define LRFD_RFE_RAM_GRANTPIN			MMIO16(LRFD_RFERAM_BASE + \
						       0x84AU)

#define LRFD_RFE_RAM_DIVLDO_VOUTTRIM_SHIFT	8U
#define LRFD_RFE_RAM_DIVLDO_VOUTTRIM_MASK	0x7F00U
#define LRFD_RFE_RAM_AGCINFO_MODE_GEN		BIT0
#define LRFD_RFE_RAM_GRANTPIN_CFG_MASK		0x000FU
#define LRFD_RFE_RAM_GRANTPIN_CFG_DIS		0x000FU

/* --- Register configuration stream result codes -------------------------- */

enum lrfd_setup_result {
	LRFD_SETUP_OK = 0,
	LRFD_SETUP_ERR_IMAGE_LEN = -1,
	LRFD_SETUP_ERR_CONFIG_LEN = -2,
	LRFD_SETUP_ERR_ELEM_LEN = -3,
	LRFD_SETUP_ERR_ELEM_TYPE = -4,
	LRFD_SETUP_ERR_ADDR_ALIGN = -5,
};

/* --- Synthesizer / frequency configuration types ------------------------- */

/** GFSK TX pulse-shaping filter definition (up to 24 taps) */
struct lrfd_tx_shape {
	/** Scaling factor (17-bit) */
	uint32_t scale;
	/** Number of filter coefficients (<= 24) */
	uint16_t num_coeff;
	/** Pointer to @p num_coeff unsigned 8-bit filter taps */
	const uint8_t *coeff;
};

/** PHY frequency programming parameters */
struct lrfd_freq_config {
	/** Receiver intermediate frequency in Hz */
	int32_t rx_if_hz;
	/** Receiver frequency offset in Hz */
	int32_t rx_freq_offset_hz;
	/** Transmitter frequency offset in Hz */
	int32_t tx_freq_offset_hz;
	/** Transmitter frequency deviation in Hz */
	uint32_t mod_deviation_hz;
	/** Optional TX pulse-shaping filter (NULL leaves DTX regs untouched) */
	const struct lrfd_tx_shape *tx_shape;
};

/* --- BLE5 TOPsm firmware patch images (word 0 = length in 32-bit words) -- */

extern const uint32_t lrfd_pbe_binary_ble5[];
extern const uint32_t lrfd_mce_binary_ble5[];
extern const uint32_t lrfd_rfe_binary_ble5[];

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void lrfd_set_clock_dependency(uint16_t mask, uint8_t dep_set_id);
void lrfd_release_clock_dependency(uint16_t mask, uint8_t dep_set_id);
void lrfd_apply_clock_dependencies(void);
void lrfd_enable_radio_clocks(void);
void lrfd_disable_radio_clocks(void);

void lrfd_enable_interrupts(uint8_t irq_line, uint32_t mask);
void lrfd_disable_interrupts(uint8_t irq_line, uint32_t mask);
void lrfd_set_interrupts(uint8_t irq_line, uint32_t mask);
void lrfd_clear_interrupts(uint8_t irq_line, uint32_t mask);
uint32_t lrfd_get_interrupt_status(uint8_t irq_line, bool masked);

enum lrfd_setup_result lrfd_load_image(const uint32_t *image,
				       uint32_t dest_ram_base,
				       uint32_t max_ram_bytes);
enum lrfd_setup_result lrfd_load_ble5_images(void);
enum lrfd_setup_result lrfd_apply_settings(const uint32_t *config,
					   uint16_t phy_features,
					   bool include_base);
void lrfd_write_hw_sparse(const uint32_t *pairs, uint32_t count);
void lrfd_write_ram_sparse(const uint32_t *pairs, uint32_t count);

void lrfd_enable_topsm(void);
void lrfd_disable_topsm(void);
void lrfd_wait_topsm_ready(void);
void lrfd_pbe_send_cmd(uint32_t op);
void lrfd_pbe_hard_stop(void);
void lrfd_pbe_graceful_stop(void);
uint8_t lrfd_pbe_get_end_cause(void);

bool lrfd_enable_synth_refsys(void);
void lrfd_disable_synth_refsys(void);
void lrfd_program_frequency(uint32_t freq_hz, bool tx,
			    const struct lrfd_freq_config *cfg);
void lrfd_set_tx_power_raw(uint16_t raw_pa_val, uint8_t temp_coeff,
			   int32_t temp_c);
void lrfd_apply_fcfg_trims(uint8_t bw_index, uint8_t bw_index_dither,
			   int32_t temp_c);
void lrfd_update_fcfg_trims(uint8_t bw_index, uint8_t bw_index_dither,
			    int32_t temp_c);
void lrfd_update_temperature_trims(int32_t temp_c);

int8_t lrfd_read_rssi(void);
int8_t lrfd_read_max_rssi(void);
void lrfd_init_max_rssi(int8_t init_rssi);

void lrfd_fifo_cmd(uint32_t fcmd);
uint32_t lrfd_tx_fifo_prepare(void);
uint32_t lrfd_tx_fifo_writable(void);
uintptr_t lrfd_tx_fifo_write_addr(int32_t byte_offset);
void lrfd_tx_fifo_write_words(const uint32_t *data, uint32_t num_words);
void lrfd_tx_fifo_skip_words(uint32_t num_words);
uint32_t lrfd_tx_fifo_peek_word(uint32_t byte_offset);
void lrfd_tx_fifo_retry(void);

uint32_t lrfd_rx_fifo_prepare(void);
uint32_t lrfd_rx_fifo_readable(void);
bool lrfd_rx_fifo_has_word(void);
void lrfd_rx_fifo_read_words(uint32_t *data, uint32_t num_words);
void lrfd_rx_fifo_discard_words(uint32_t num_words);
void lrfd_rx_fifo_set_eff_size(uint32_t max_bytes);
uint32_t lrfd_rx_fifo_peek_word(uint32_t byte_offset);
void lrfd_rx_fifo_peek_words(uint32_t *data, uint32_t num_words,
			     uint32_t start_rp);
uint32_t lrfd_rx_fifo_uncommitted_bytes(uint32_t *current_rp);

void lrfd_setup_sync_found_capture(void);
void lrfd_set_pbe_gpo(uint8_t mask, uint8_t value);
bool lrfd_capture_adc_noise(uint32_t *out_words, uint32_t num_words,
			    const uint32_t *rfe_image,
			    const uint32_t *hw_cfg, uint32_t hw_cfg_len,
			    const uint32_t *ram_cfg, uint32_t ram_cfg_len,
			    int32_t temp_c);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_LRFD_H */
