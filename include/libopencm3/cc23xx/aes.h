/** @defgroup aes_defines AES Defines
 *
 * @brief <b>TI CC23xx Lightweight AES-128 Accelerator (LAES)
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

#ifndef LIBOPENCM3_CC23XX_AES_H
#define LIBOPENCM3_CC23XX_AES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- AES constants ------------------------------------------------------- */

/** @defgroup aes_constants AES-128 block and key dimensions
 * @{*/
/** AES block size in bytes (128 bits) */
#define AES_BLOCK_SIZE			16U
/** AES block size in 32-bit words */
#define AES_BLOCK_WORDS			4U
/** AES-128 key size in bytes (128 bits) */
#define AES_KEY_SIZE			16U
/** AES-128 key size in 32-bit words */
#define AES_KEY_WORDS			4U
/** uDMA channel bitmask for AES Channel A (input, uDMA channel 4) */
#define AES_DMA_CH_A			BIT4
/** uDMA channel bitmask for AES Channel B (output, uDMA channel 5) */
#define AES_DMA_CH_B			BIT5
/**@}*/

/* --- AES registers ------------------------------------------------------- */

/** Module Description Register */
#define AES_DESC			MMIO32(AES_BASE + 0x000U)
/** Manual Trigger Register */
#define AES_TRG				MMIO32(AES_BASE + 0x010U)
/** Abort Register (clears TXT, BUF, DMA, and AUTOCFG) */
#define AES_ABORT			MMIO32(AES_BASE + 0x014U)
/** Clear Register (clears TXT and/or BUF when idle) */
#define AES_CLR				MMIO32(AES_BASE + 0x018U)
/** Status Register */
#define AES_STA				MMIO32(AES_BASE + 0x01CU)
/** Direct Memory Access Configuration Register */
#define AES_DMA				MMIO32(AES_BASE + 0x020U)
/** DMA Channel A Data Transfer Register address (for uDMA setup) */
#define AES_DMACHA_ADDR			(AES_BASE + 0x024U)
/** DMA Channel A Data Transfer Register */
#define AES_DMACHA			MMIO32(AES_DMACHA_ADDR)
/** DMA Channel B Data Transfer Register address (for uDMA setup) */
#define AES_DMACHB_ADDR			(AES_BASE + 0x028U)
/** DMA Channel B Data Transfer Register */
#define AES_DMACHB			MMIO32(AES_DMACHB_ADDR)
/** Automatic Configuration Register */
#define AES_AUTOCFG			MMIO32(AES_BASE + 0x02CU)

/** Key Word Register block base address */
#define AES_KEY_BASE			(AES_BASE + 0x050U)
/** Key Word Register n (n = 0..3) */
#define AES_KEY(n)			MMIO32(AES_KEY_BASE + ((n) * 4U))
/** Key Word 0 (KEY[31:0]) */
#define AES_KEY0			MMIO32(AES_BASE + 0x050U)
/** Key Word 1 (KEY[63:32]) */
#define AES_KEY1			MMIO32(AES_BASE + 0x054U)
/** Key Word 2 (KEY[95:64]) */
#define AES_KEY2			MMIO32(AES_BASE + 0x058U)
/** Key Word 3 (KEY[127:96]) */
#define AES_KEY3			MMIO32(AES_BASE + 0x05CU)

/** Text Word Register block base address */
#define AES_TXT_BASE			(AES_BASE + 0x070U)
/** Text Word Register n (n = 0..3) */
#define AES_TXT(n)			MMIO32(AES_TXT_BASE + ((n) * 4U))
/** Text Word 0 (TXT[31:0]) */
#define AES_TXT0			MMIO32(AES_BASE + 0x070U)
/** Text Word 1 (TXT[63:32]) */
#define AES_TXT1			MMIO32(AES_BASE + 0x074U)
/** Text Word 2 (TXT[95:64]) */
#define AES_TXT2			MMIO32(AES_BASE + 0x078U)
/** Text Word 3 (TXT[127:96]) */
#define AES_TXT3			MMIO32(AES_BASE + 0x07CU)

/** Text Word XOR Register block base address */
#define AES_TXTX_BASE			(AES_BASE + 0x080U)
/** Text Word XOR Register n (n = 0..3; write sets TXT[n] ^= val) */
#define AES_TXTX(n)			MMIO32(AES_TXTX_BASE + ((n) * 4U))
/** Text Word 0 XOR (write sets TXT0 ^= val) */
#define AES_TXTX0			MMIO32(AES_BASE + 0x080U)
/** Text Word 1 XOR (write sets TXT1 ^= val) */
#define AES_TXTX1			MMIO32(AES_BASE + 0x084U)
/** Text Word 2 XOR (write sets TXT2 ^= val) */
#define AES_TXTX2			MMIO32(AES_BASE + 0x088U)
/** Text Word 3 XOR (write sets TXT3 ^= val) */
#define AES_TXTX3			MMIO32(AES_BASE + 0x08CU)

/** Buffer Word Register block base address */
#define AES_BUF_BASE			(AES_BASE + 0x090U)
/** Buffer Word Register n (n = 0..3) */
#define AES_BUF(n)			MMIO32(AES_BUF_BASE + ((n) * 4U))
/** Buffer Word 0 (BUF[31:0]) */
#define AES_BUF0			MMIO32(AES_BASE + 0x090U)
/** Buffer Word 1 (BUF[63:32]) */
#define AES_BUF1			MMIO32(AES_BASE + 0x094U)
/** Buffer Word 2 (BUF[95:64]) */
#define AES_BUF2			MMIO32(AES_BASE + 0x098U)
/** Buffer Word 3 (BUF[127:96]) */
#define AES_BUF3			MMIO32(AES_BASE + 0x09CU)

/** Text XOR Buffer Register block base address */
#define AES_TXTXBUF_BASE		(AES_BASE + 0x0A0U)
/** Text XOR Buffer Register n (n = 0..3; read returns TXT[n] ^ BUF[n]) */
#define AES_TXTXBUF(n)			MMIO32(AES_TXTXBUF_BASE + ((n) * 4U))
/** Text Word 0 XOR Buffer Word 0 (read returns TXT0 ^ BUF0) */
#define AES_TXTXBUF0			MMIO32(AES_BASE + 0x0A0U)
/** Text Word 1 XOR Buffer Word 1 (read returns TXT1 ^ BUF1) */
#define AES_TXTXBUF1			MMIO32(AES_BASE + 0x0A4U)
/** Text Word 2 XOR Buffer Word 2 (read returns TXT2 ^ BUF2) */
#define AES_TXTXBUF2			MMIO32(AES_BASE + 0x0A8U)
/** Text Word 3 XOR Buffer Word 3 (read returns TXT3 ^ BUF3) */
#define AES_TXTXBUF3			MMIO32(AES_BASE + 0x0ACU)

/** Interrupt Mask Register */
#define AES_IMASK			MMIO32(AES_BASE + 0x104U)
/** Raw Interrupt Status Register */
#define AES_RIS				MMIO32(AES_BASE + 0x108U)
/** Masked Interrupt Status Register */
#define AES_MIS				MMIO32(AES_BASE + 0x10CU)
/** Interrupt Set Register */
#define AES_ISET			MMIO32(AES_BASE + 0x110U)
/** Interrupt Clear Register */
#define AES_ICLR			MMIO32(AES_BASE + 0x114U)
/** Interrupt Mask Set Register */
#define AES_IMSET			MMIO32(AES_BASE + 0x118U)
/** Interrupt Mask Clear Register */
#define AES_IMCLR			MMIO32(AES_BASE + 0x11CU)

/* --- AES_DESC fields ----------------------------------------------------- */

/** Module Identifier (bits [31:16]) */
#define AES_DESC_MODID_SHIFT		16U
#define AES_DESC_MODID_MASK		0xFFFF0000U
/** Standard IP MMR block offset (bits [15:12]) */
#define AES_DESC_STDIPOFF_SHIFT		12U
#define AES_DESC_STDIPOFF_MASK		0x0000F000U
/** IP Instance ID number (bits [11:8]) */
#define AES_DESC_INSTIDX_SHIFT		8U
#define AES_DESC_INSTIDX_MASK		0x00000F00U
/** Major revision of IP (bits [7:4]) */
#define AES_DESC_MAJREV_SHIFT		4U
#define AES_DESC_MAJREV_MASK		0x000000F0U
/** Minor revision of IP (bits [3:0]) */
#define AES_DESC_MINREV_SHIFT		0U
#define AES_DESC_MINREV_MASK		0x0000000FU

/* --- AES_TRG fields ------------------------------------------------------ */

/** @defgroup aes_trg AES manual trigger flags
 * @{*/
/** Manually trigger DMA channel A request */
#define AES_TRG_DMACHA			BIT3
/** Manually trigger DMA channel B request */
#define AES_TRG_DMACHB			BIT2
/** Manual AES operation source field mask */
#define AES_TRG_AESOP_SHIFT		0U
#define AES_TRG_AESOP_MASK		0x00000003U
/** Compute TXT = AES(KEY, TXT) */
#define AES_TRG_AESOP_TXT		0x00000001U
/** Compute TXT = AES(KEY, BUF) */
#define AES_TRG_AESOP_BUF		0x00000002U
/** Compute TXT = AES(KEY, TXT XOR BUF) */
#define AES_TRG_AESOP_TXTXBUF		0x00000003U
/**@}*/

/* --- AES_ABORT fields ---------------------------------------------------- */

/** Abort ongoing AES operation and clear TXT, BUF, DMA, AUTOCFG */
#define AES_ABORT_ABORTAES		BIT0

/* --- AES_CLR fields ------------------------------------------------------ */

/** Clear TXT0..TXT3 (effective only when STA.STATE == IDLE) */
#define AES_CLR_TXT			BIT1
/** Clear BUF0..BUF3 (effective only when STA.STATE == IDLE) */
#define AES_CLR_BUF			BIT0

/* --- AES_STA fields ------------------------------------------------------ */

/** @defgroup aes_sta AES status flags
 * @{*/
/** BUF status when AUTOCFG.TRGAES == WRBUF3 (1 = FULL, 0 = EMPTY) */
#define AES_STA_BUFSTA			BIT1
/** AES engine state (1 = BUSY, 0 = IDLE) */
#define AES_STA_STATE			BIT0
/**@}*/

/* --- AES_DMA fields ------------------------------------------------------ */

/** @defgroup aes_dma AES DMA configuration fields
 * @{*/
/** DMA done side-effect mask (OR-combinable; GATE_TRGAES_ON_CHA and
 * GATE_TRGAES_ON_CHA_DEL are mutually exclusive)
 */
#define AES_DMA_DONEACT_SHIFT		16U
#define AES_DMA_DONEACT_MASK		0x000F0000U
/** No DMA done side effect */
#define AES_DMA_DONEACT_DIS		0x00000000U
/** Gate AUTOCFG.TRGAES triggers immediately when RIS.CHADONE is set */
#define AES_DMA_DONEACT_GATE_TRGAES_ON_CHA	BIT16
/** Gate AUTOCFG.TRGAES triggers after final Channel A write is consumed */
#define AES_DMA_DONEACT_GATE_TRGAES_ON_CHA_DEL	BIT17
/** Clear TXT0..TXT3 on Channel A done when STA.STATE == IDLE */
#define AES_DMA_DONEACT_CLR_TXT_ON_CHA	BIT18
/** Clear TXT0..TXT3 on Channel B done when STA.STATE == IDLE */
#define AES_DMA_DONEACT_CLR_TXT_ON_CHB	BIT19

/** Channel B start register address */
#define AES_DMA_ADRCHB_SHIFT		12U
#define AES_DMA_ADRCHB_MASK		0x00003000U
#define AES_DMA_ADRCHB_TXT0		(0U << AES_DMA_ADRCHB_SHIFT)
#define AES_DMA_ADRCHB_TXTX0		(1U << AES_DMA_ADRCHB_SHIFT)
#define AES_DMA_ADRCHB_BUF0		(2U << AES_DMA_ADRCHB_SHIFT)
#define AES_DMA_ADRCHB_TXTXBUF0		(3U << AES_DMA_ADRCHB_SHIFT)

/** Channel B trigger source */
#define AES_DMA_TRGCHB_SHIFT		8U
#define AES_DMA_TRGCHB_MASK		0x00000700U
#define AES_DMA_TRGCHB_DIS		(0U << AES_DMA_TRGCHB_SHIFT)
#define AES_DMA_TRGCHB_AESSTART		(1U << AES_DMA_TRGCHB_SHIFT)
#define AES_DMA_TRGCHB_AESDONE		(2U << AES_DMA_TRGCHB_SHIFT)
#define AES_DMA_TRGCHB_WRTXT3		(3U << AES_DMA_TRGCHB_SHIFT)
#define AES_DMA_TRGCHB_RDTXT3		(4U << AES_DMA_TRGCHB_SHIFT)

/** Channel A start register address */
#define AES_DMA_ADRCHA_SHIFT		4U
#define AES_DMA_ADRCHA_MASK		0x00000030U
#define AES_DMA_ADRCHA_TXT0		(0U << AES_DMA_ADRCHA_SHIFT)
#define AES_DMA_ADRCHA_TXTX0		(1U << AES_DMA_ADRCHA_SHIFT)
#define AES_DMA_ADRCHA_BUF0		(2U << AES_DMA_ADRCHA_SHIFT)
#define AES_DMA_ADRCHA_TXTXBUF0		(3U << AES_DMA_ADRCHA_SHIFT)

/** Channel A trigger source */
#define AES_DMA_TRGCHA_SHIFT		0U
#define AES_DMA_TRGCHA_MASK		0x00000007U
#define AES_DMA_TRGCHA_DIS		0U
#define AES_DMA_TRGCHA_AESSTART		1U
#define AES_DMA_TRGCHA_AESDONE		2U
#define AES_DMA_TRGCHA_WRTXT3		3U
#define AES_DMA_TRGCHA_RDTXT3		4U
/**@}*/

/* --- AES_AUTOCFG fields -------------------------------------------------- */

/** @defgroup aes_autocfg AES automatic configuration fields
 * @{*/
/** Auto-clear RIS.CHBDONE on access to TXT3/BUF3/TXTX3/TXTXBUF3 */
#define AES_AUTOCFG_CHBDNCLR		BIT28
/** Auto-clear RIS.CHADONE on access to TXT3/BUF3/TXTX3/TXTXBUF3 */
#define AES_AUTOCFG_CHADNCLR		BIT27
/** Auto-clear RIS.AESSTART on access to TXT3/BUF3/TXTX3/TXTXBUF3 */
#define AES_AUTOCFG_CLRAESST		BIT26
/** Auto-clear RIS.AESDONE on access to TXT3/BUF3/TXTX3/TXTXBUF3 */
#define AES_AUTOCFG_CLRAESDN		BIT25
/** Stall AHB bus on KEY/TXT/BUF/TXTX/TXTXBUF access while engine is busy */
#define AES_AUTOCFG_BUSHALT		BIT24

/** Hardware CTR mode counter width */
#define AES_AUTOCFG_CTRSIZE_SHIFT	19U
#define AES_AUTOCFG_CTRSIZE_MASK	0x00380000U
#define AES_AUTOCFG_CTRSIZE_DIS		(0U << AES_AUTOCFG_CTRSIZE_SHIFT)
#define AES_AUTOCFG_CTRSIZE_CTR8	(1U << AES_AUTOCFG_CTRSIZE_SHIFT)
#define AES_AUTOCFG_CTRSIZE_CTR16	(2U << AES_AUTOCFG_CTRSIZE_SHIFT)
#define AES_AUTOCFG_CTRSIZE_CTR32	(3U << AES_AUTOCFG_CTRSIZE_SHIFT)
#define AES_AUTOCFG_CTRSIZE_CTR64	(4U << AES_AUTOCFG_CTRSIZE_SHIFT)
#define AES_AUTOCFG_CTRSIZE_CTR128	(5U << AES_AUTOCFG_CTRSIZE_SHIFT)

/** Counter alignment within BUF (ignored for 128-bit counter) */
#define AES_AUTOCFG_CTRALIGN		BIT18
/** Left-aligned counter (octets 0..7) */
#define AES_AUTOCFG_CTRALIGN_LEFT	0x00000000U
/** Right-aligned counter (octets 8..15) */
#define AES_AUTOCFG_CTRALIGN_RIGHT	BIT18

/** Counter endianness */
#define AES_AUTOCFG_CTRENDN		BIT17
/** Little-endian counter (carry flows from octet n to n+1) */
#define AES_AUTOCFG_CTRENDN_LE		0x00000000U
/** Big-endian counter (carry flows from octet n to n-1) */
#define AES_AUTOCFG_CTRENDN_BE		BIT17

/** Automatic hardware XOR of BUF into TXT trigger */
#define AES_AUTOCFG_TRGTXT_SHIFT	8U
#define AES_AUTOCFG_TRGTXT_MASK		0x00000300U
#define AES_AUTOCFG_TRGTXT_DIS		(0U << AES_AUTOCFG_TRGTXT_SHIFT)
#define AES_AUTOCFG_TRGTXT_RDTXT3	(1U << AES_AUTOCFG_TRGTXT_SHIFT)
#define AES_AUTOCFG_TRGTXT_RDTXTXBUF3	(2U << AES_AUTOCFG_TRGTXT_SHIFT)

/** Data source for hardware-triggered AES operations */
#define AES_AUTOCFG_AESSRC_SHIFT	4U
#define AES_AUTOCFG_AESSRC_MASK		0x00000030U
/** TXT = AES(KEY, TXT) */
#define AES_AUTOCFG_AESSRC_TXT		(1U << AES_AUTOCFG_AESSRC_SHIFT)
/** TXT = AES(KEY, BUF) */
#define AES_AUTOCFG_AESSRC_BUF		(2U << AES_AUTOCFG_AESSRC_SHIFT)
/** TXT = AES(KEY, TXT XOR BUF) */
#define AES_AUTOCFG_AESSRC_TXTXBUF	(3U << AES_AUTOCFG_AESSRC_SHIFT)

/** Indirect hardware triggers for AES operations (OR-combinable) */
#define AES_AUTOCFG_TRGAES_SHIFT	0U
#define AES_AUTOCFG_TRGAES_MASK		0x0000000FU
#define AES_AUTOCFG_TRGAES_DIS		0x00000000U
/** Writes to TXT3 or TXTX3 trigger AES when idle */
#define AES_AUTOCFG_TRGAES_WRTXT3	BIT0
/** Reads of TXT3 or TXTXBUF3 trigger AES when idle */
#define AES_AUTOCFG_TRGAES_RDTXT3	BIT1
/** All writes to BUF3 schedule AES (when CTRSIZE == DIS) */
#define AES_AUTOCFG_TRGAES_WRBUF3	BIT2
/** Next single write to BUF3 schedules AES once */
#define AES_AUTOCFG_TRGAES_WRBUF3S	BIT3
/**@}*/

/* --- Interrupt flags (IMASK / RIS / MIS / ISET / ICLR / IMSET / IMCLR) --- */

/** @defgroup aes_int AES interrupt flags
 * @{*/
/** DMA Channel B done interrupt */
#define AES_INT_CHBDONE			BIT3
/** DMA Channel A done interrupt */
#define AES_INT_CHADONE			BIT2
/** AES operation started interrupt */
#define AES_INT_AESSTART		BIT1
/** AES operation completed interrupt */
#define AES_INT_AESDONE			BIT0
/** All AES interrupt flags */
#define AES_INT_ALL			0x0000000FU
/**@}*/

/* --- Mode configuration presets ------------------------------------------ */

/** @defgroup aes_presets Standard AES AUTOCFG and DMA presets
 * @{*/
/** Single-block ECB AUTOCFG (BUSHALT enabled) */
#define AES_AUTOCFG_ECB_SINGLE		(AES_AUTOCFG_AESSRC_BUF | \
					 AES_AUTOCFG_TRGAES_WRBUF3S | \
					 AES_AUTOCFG_BUSHALT)
/** Pipelined multi-block ECB AUTOCFG (BUSHALT enabled) */
#define AES_AUTOCFG_ECB			(AES_AUTOCFG_AESSRC_BUF | \
					 AES_AUTOCFG_TRGAES_WRBUF3S | \
					 AES_AUTOCFG_TRGAES_RDTXT3 | \
					 AES_AUTOCFG_BUSHALT)
/** Single-block CBC encryption AUTOCFG (BUSHALT enabled) */
#define AES_AUTOCFG_CBC_SINGLE		(AES_AUTOCFG_AESSRC_TXTXBUF | \
					 AES_AUTOCFG_TRGAES_WRBUF3S | \
					 AES_AUTOCFG_BUSHALT)
/** Pipelined multi-block CBC encryption AUTOCFG (BUSHALT enabled) */
#define AES_AUTOCFG_CBC			(AES_AUTOCFG_AESSRC_TXTXBUF | \
					 AES_AUTOCFG_TRGAES_WRBUF3S | \
					 AES_AUTOCFG_TRGAES_RDTXT3 | \
					 AES_AUTOCFG_BUSHALT)
/** Pipelined 128-bit big-endian CTR AUTOCFG (BUSHALT enabled) */
#define AES_AUTOCFG_CTR_128BE		(AES_AUTOCFG_AESSRC_BUF | \
					 AES_AUTOCFG_TRGAES_WRBUF3S | \
					 AES_AUTOCFG_TRGAES_RDTXT3 | \
					 AES_AUTOCFG_CTRSIZE_CTR128 | \
					 AES_AUTOCFG_CTRENDN_BE | \
					 AES_AUTOCFG_BUSHALT)
/** Final-block 128-bit big-endian CTR AUTOCFG (no extra trigger on RDTXT3) */
#define AES_AUTOCFG_CTR_128BE_LAST	(AES_AUTOCFG_AESSRC_BUF | \
					 AES_AUTOCFG_TRGAES_WRBUF3S | \
					 AES_AUTOCFG_CTRSIZE_CTR128 | \
					 AES_AUTOCFG_CTRENDN_BE | \
					 AES_AUTOCFG_BUSHALT)
/** Pipelined CBC-MAC / CMAC AUTOCFG (BUSHALT enabled) */
#define AES_AUTOCFG_CBCMAC		(AES_AUTOCFG_AESSRC_TXTXBUF | \
					 AES_AUTOCFG_TRGAES_WRBUF3 | \
					 AES_AUTOCFG_BUSHALT)

/** ECB/CBC multi-block DMA configuration (ChA -> BUF0, ChB <- TXT0) */
#define AES_DMA_CFG_ECB			(AES_DMA_ADRCHA_BUF0 | \
					 AES_DMA_TRGCHA_AESSTART | \
					 AES_DMA_ADRCHB_TXT0 | \
					 AES_DMA_TRGCHB_AESDONE | \
					 AES_DMA_DONEACT_GATE_TRGAES_ON_CHA_DEL)
/** CBC multi-block DMA configuration (identical routing to ECB) */
#define AES_DMA_CFG_CBC			AES_DMA_CFG_ECB
/** CTR DMA configuration (ChA -> TXTX0 on AESDONE, ChB <- TXT0 on WRTXT3) */
#define AES_DMA_CFG_CTR			(AES_DMA_ADRCHA_TXTX0 | \
					 AES_DMA_TRGCHA_AESDONE | \
					 AES_DMA_ADRCHB_TXT0 | \
					 AES_DMA_TRGCHB_WRTXT3)
/** CTR DMA configuration for exact block-multiple transfers (gates TRGAES) */
#define AES_DMA_CFG_CTR_GATE_CHA	(AES_DMA_CFG_CTR | \
					 AES_DMA_DONEACT_GATE_TRGAES_ON_CHA)
/** CBC-MAC / CMAC input-only DMA configuration (ChA -> BUF0 on AESSTART) */
#define AES_DMA_CFG_CBCMAC		(AES_DMA_ADRCHA_BUF0 | \
					 AES_DMA_TRGCHA_AESSTART)
/**@}*/

/** AES manual operation operand selector for @ref aes_trigger(). */
enum aes_src {
	AES_SRC_TXT = AES_TRG_AESOP_TXT,
	AES_SRC_BUF = AES_TRG_AESOP_BUF,
	AES_SRC_TXTXBUF = AES_TRG_AESOP_TXTXBUF,
};

struct udma_control_entry;

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void aes_set_key(const uint8_t key[AES_KEY_SIZE]);
void aes_set_key_words(const uint32_t key[AES_KEY_WORDS]);
void aes_clear_key(void);

void aes_write_txt(const uint8_t txt[AES_BLOCK_SIZE]);
void aes_write_txt_words(const uint32_t txt[AES_BLOCK_WORDS]);
void aes_read_txt(uint8_t txt[AES_BLOCK_SIZE]);
void aes_read_txt_words(uint32_t txt[AES_BLOCK_WORDS]);

void aes_write_txtx(const uint8_t txtx[AES_BLOCK_SIZE]);
void aes_write_txtx_words(const uint32_t txtx[AES_BLOCK_WORDS]);

void aes_write_buf(const uint8_t buf[AES_BLOCK_SIZE]);
void aes_write_buf_words(const uint32_t buf[AES_BLOCK_WORDS]);
void aes_read_buf(uint8_t buf[AES_BLOCK_SIZE]);
void aes_read_buf_words(uint32_t buf[AES_BLOCK_WORDS]);

void aes_read_txtxbuf(uint8_t txtxbuf[AES_BLOCK_SIZE]);
void aes_read_txtxbuf_words(uint32_t txtxbuf[AES_BLOCK_WORDS]);

void aes_set_autocfg(uint32_t autocfg);
uint32_t aes_get_autocfg(void);
void aes_clear_autocfg_trigger(void);
void aes_enable_bushalt(void);
void aes_disable_bushalt(void);

void aes_trigger(enum aes_src src);
void aes_trigger_dma(uint32_t trg_mask);
void aes_abort(void);
void aes_clear_txt(void);
void aes_clear_buf(void);
void aes_clear_txt_and_buf(void);

uint32_t aes_get_status(void);
bool aes_is_busy(void);
bool aes_is_buf_full(void);
void aes_wait_idle(void);

void aes_enable_interrupts(uint32_t mask);
void aes_disable_interrupts(uint32_t mask);
void aes_set_interrupts(uint32_t mask);
void aes_clear_interrupts(uint32_t mask);
uint32_t aes_get_interrupt_status(bool masked);

void aes_setup_dma(uint32_t dma_cfg);
void aes_disable_dma(void);
void aes_dma_route_channels(void);
bool aes_dma_is_length_valid(const void *input, const void *output, size_t len);
bool aes_dma_config_input(struct udma_control_entry *ch_a_entry,
			  const void *input, size_t len);
bool aes_dma_config_output(struct udma_control_entry *ch_b_entry,
			   void *output, size_t len);
void aes_dma_cancel(struct udma_control_entry *ch_a_entry,
		    struct udma_control_entry *ch_b_entry);

void aes_ecb_encrypt_block(const uint8_t key[AES_KEY_SIZE],
			   const uint8_t in[AES_BLOCK_SIZE],
			   uint8_t out[AES_BLOCK_SIZE]);
void aes_ecb_encrypt_blocks(const uint8_t *in, uint8_t *out,
			    uint32_t num_blocks);
void aes_cbc_encrypt_blocks(const uint8_t *in, uint8_t *out,
			    uint32_t num_blocks, uint8_t iv[AES_BLOCK_SIZE]);
void aes_ctr_crypt(const uint8_t *in, uint8_t *out, size_t len,
		   uint8_t counter[AES_BLOCK_SIZE], uint32_t ctr_cfg);
void aes_cbcmac_blocks(const uint8_t *in, uint32_t num_blocks);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_AES_H */
