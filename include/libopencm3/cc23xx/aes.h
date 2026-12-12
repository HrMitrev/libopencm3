/** @defgroup aes_defines AES Defines
 *
 * @brief <b>TI CC23xx Lightweight AES-128 (LAES) Registers and API</b>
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

#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- AES constants ------------------------------------------------------- */

#define AES_BLOCK_SIZE			16U
#define AES_KEY_SIZE			16U

/* --- AES registers ------------------------------------------------------- */

#define AES_DESC			MMIO32(AES_BASE + 0x000U)
#define AES_TRG				MMIO32(AES_BASE + 0x010U)
#define AES_ABORT			MMIO32(AES_BASE + 0x014U)
#define AES_CLR				MMIO32(AES_BASE + 0x018U)
#define AES_STA				MMIO32(AES_BASE + 0x01CU)
#define AES_DMA				MMIO32(AES_BASE + 0x020U)
#define AES_DMACHA			MMIO32(AES_BASE + 0x024U)
#define AES_DMACHB			MMIO32(AES_BASE + 0x028U)
#define AES_DMACHA_ADDR			(AES_BASE + 0x024U)
#define AES_DMACHB_ADDR			(AES_BASE + 0x028U)
#define AES_AUTOCFG			MMIO32(AES_BASE + 0x02CU)

#define AES_KEY(n)			MMIO32(AES_BASE + 0x050U + ((n) * 4U))
#define AES_KEY0			MMIO32(AES_BASE + 0x050U)
#define AES_KEY1			MMIO32(AES_BASE + 0x054U)
#define AES_KEY2			MMIO32(AES_BASE + 0x058U)
#define AES_KEY3			MMIO32(AES_BASE + 0x05CU)

#define AES_TXT(n)			MMIO32(AES_BASE + 0x070U + ((n) * 4U))
#define AES_TXT0			MMIO32(AES_BASE + 0x070U)
#define AES_TXT1			MMIO32(AES_BASE + 0x074U)
#define AES_TXT2			MMIO32(AES_BASE + 0x078U)
#define AES_TXT3			MMIO32(AES_BASE + 0x07CU)

#define AES_TXTX(n)			MMIO32(AES_BASE + 0x080U + ((n) * 4U))
#define AES_TXTX0			MMIO32(AES_BASE + 0x080U)
#define AES_TXTX1			MMIO32(AES_BASE + 0x084U)
#define AES_TXTX2			MMIO32(AES_BASE + 0x088U)
#define AES_TXTX3			MMIO32(AES_BASE + 0x08CU)

#define AES_BUF(n)			MMIO32(AES_BASE + 0x090U + ((n) * 4U))
#define AES_BUF0			MMIO32(AES_BASE + 0x090U)
#define AES_BUF1			MMIO32(AES_BASE + 0x094U)
#define AES_BUF2			MMIO32(AES_BASE + 0x098U)
#define AES_BUF3			MMIO32(AES_BASE + 0x09CU)

#define AES_TXTXBUF(n)			MMIO32(AES_BASE + 0x0A0U + ((n) * 4U))
#define AES_TXTXBUF0			MMIO32(AES_BASE + 0x0A0U)
#define AES_TXTXBUF1			MMIO32(AES_BASE + 0x0A4U)
#define AES_TXTXBUF2			MMIO32(AES_BASE + 0x0A8U)
#define AES_TXTXBUF3			MMIO32(AES_BASE + 0x0ACU)

#define AES_IMASK			MMIO32(AES_BASE + 0x104U)
#define AES_RIS				MMIO32(AES_BASE + 0x108U)
#define AES_MIS				MMIO32(AES_BASE + 0x10CU)
#define AES_ISET			MMIO32(AES_BASE + 0x110U)
#define AES_ICLR			MMIO32(AES_BASE + 0x114U)
#define AES_IMSET			MMIO32(AES_BASE + 0x118U)
#define AES_IMCLR			MMIO32(AES_BASE + 0x11CU)

/* --- AES_TRG bits -------------------------------------------------------- */

#define AES_TRG_DMACHA			BIT3
#define AES_TRG_DMACHB			BIT2
#define AES_TRG_AESOP_SHIFT		0U
#define AES_TRG_AESOP_MASK		0x3U
#define AES_TRG_AESOP_TXT		1U
#define AES_TRG_AESOP_BUF		2U
#define AES_TRG_AESOP_TXTXBUF		3U

/* --- AES_ABORT bits ------------------------------------------------------ */

#define AES_ABORT_ABORTAES		BIT0

/* --- AES_CLR bits -------------------------------------------------------- */

#define AES_CLR_TXT			BIT1
#define AES_CLR_BUF			BIT0

/* --- AES_STA bits -------------------------------------------------------- */

#define AES_STA_BUFSTA			BIT1
#define AES_STA_STATE			BIT0

/* --- AES_DMA bits -------------------------------------------------------- */

#define AES_DMA_DONEACT_SHIFT		16U
#define AES_DMA_DONEACT_MASK		(0xFU << AES_DMA_DONEACT_SHIFT)
#define AES_DMA_DONEACT_DIS		(0U << AES_DMA_DONEACT_SHIFT)
#define AES_DMA_DONEACT_GATE_TRGAES_ON_CHA	BIT16
#define AES_DMA_DONEACT_GATE_TRGAES_ON_CHA_DEL	BIT17
#define AES_DMA_DONEACT_CLR_TXT_ON_CHA	BIT18
#define AES_DMA_DONEACT_CLR_TXT_ON_CHB	BIT19

#define AES_DMA_ADRCHB_SHIFT		12U
#define AES_DMA_ADRCHB_MASK		(0x3U << AES_DMA_ADRCHB_SHIFT)
#define AES_DMA_ADRCHB_TXT0		(0U << AES_DMA_ADRCHB_SHIFT)
#define AES_DMA_ADRCHB_TXTX0		(1U << AES_DMA_ADRCHB_SHIFT)
#define AES_DMA_ADRCHB_BUF0		(2U << AES_DMA_ADRCHB_SHIFT)
#define AES_DMA_ADRCHB_TXTXBUF0		(3U << AES_DMA_ADRCHB_SHIFT)

#define AES_DMA_TRGCHB_SHIFT		8U
#define AES_DMA_TRGCHB_MASK		(0x7U << AES_DMA_TRGCHB_SHIFT)
#define AES_DMA_TRGCHB_DIS		(0U << AES_DMA_TRGCHB_SHIFT)
#define AES_DMA_TRGCHB_AESSTART		(1U << AES_DMA_TRGCHB_SHIFT)
#define AES_DMA_TRGCHB_AESDONE		(2U << AES_DMA_TRGCHB_SHIFT)
#define AES_DMA_TRGCHB_WRTXT3		(3U << AES_DMA_TRGCHB_SHIFT)
#define AES_DMA_TRGCHB_RDTXT3		(4U << AES_DMA_TRGCHB_SHIFT)

#define AES_DMA_ADRCHA_SHIFT		4U
#define AES_DMA_ADRCHA_MASK		(0x3U << AES_DMA_ADRCHA_SHIFT)
#define AES_DMA_ADRCHA_TXT0		(0U << AES_DMA_ADRCHA_SHIFT)
#define AES_DMA_ADRCHA_TXTX0		(1U << AES_DMA_ADRCHA_SHIFT)
#define AES_DMA_ADRCHA_BUF0		(2U << AES_DMA_ADRCHA_SHIFT)
#define AES_DMA_ADRCHA_TXTXBUF0		(3U << AES_DMA_ADRCHA_SHIFT)

#define AES_DMA_TRGCHA_SHIFT		0U
#define AES_DMA_TRGCHA_MASK		(0x7U << AES_DMA_TRGCHA_SHIFT)
#define AES_DMA_TRGCHA_DIS		(0U << AES_DMA_TRGCHA_SHIFT)
#define AES_DMA_TRGCHA_AESSTART		(1U << AES_DMA_TRGCHA_SHIFT)
#define AES_DMA_TRGCHA_AESDONE		(2U << AES_DMA_TRGCHA_SHIFT)
#define AES_DMA_TRGCHA_WRTXT3		(3U << AES_DMA_TRGCHA_SHIFT)
#define AES_DMA_TRGCHA_RDTXT3		(4U << AES_DMA_TRGCHA_SHIFT)

/* --- AES_AUTOCFG bits ---------------------------------------------------- */

#define AES_AUTOCFG_CHBDNCLR		BIT28
#define AES_AUTOCFG_CHADNCLR		BIT27
#define AES_AUTOCFG_CLRAESST		BIT26
#define AES_AUTOCFG_CLRAESDN		BIT25
#define AES_AUTOCFG_BUSHALT		BIT24

#define AES_AUTOCFG_CTRSIZE_SHIFT	19U
#define AES_AUTOCFG_CTRSIZE_MASK	0x7U
#define AES_AUTOCFG_CTRSIZE_DIS		(0U << AES_AUTOCFG_CTRSIZE_SHIFT)
#define AES_AUTOCFG_CTRSIZE_CTR8	(1U << AES_AUTOCFG_CTRSIZE_SHIFT)
#define AES_AUTOCFG_CTRSIZE_CTR16	(2U << AES_AUTOCFG_CTRSIZE_SHIFT)
#define AES_AUTOCFG_CTRSIZE_CTR32	(3U << AES_AUTOCFG_CTRSIZE_SHIFT)
#define AES_AUTOCFG_CTRSIZE_CTR64	(4U << AES_AUTOCFG_CTRSIZE_SHIFT)
#define AES_AUTOCFG_CTRSIZE_CTR128	(5U << AES_AUTOCFG_CTRSIZE_SHIFT)

#define AES_AUTOCFG_CTRALIGN		BIT18
#define AES_AUTOCFG_CTRENDN		BIT17

#define AES_AUTOCFG_TRGTXT_SHIFT	8U
#define AES_AUTOCFG_TRGTXT_MASK		0x3U
#define AES_AUTOCFG_TRGTXT_DIS		(0U << AES_AUTOCFG_TRGTXT_SHIFT)
#define AES_AUTOCFG_TRGTXT_RDTXT3	(1U << AES_AUTOCFG_TRGTXT_SHIFT)
#define AES_AUTOCFG_TRGTXT_RDTXTXBUF3	(2U << AES_AUTOCFG_TRGTXT_SHIFT)

#define AES_AUTOCFG_AESSRC_SHIFT	4U
#define AES_AUTOCFG_AESSRC_MASK		0x3U
#define AES_AUTOCFG_AESSRC_TXT		(1U << AES_AUTOCFG_AESSRC_SHIFT)
#define AES_AUTOCFG_AESSRC_BUF		(2U << AES_AUTOCFG_AESSRC_SHIFT)
#define AES_AUTOCFG_AESSRC_TXTXBUF	(3U << AES_AUTOCFG_AESSRC_SHIFT)

#define AES_AUTOCFG_TRGAES_SHIFT	0U
#define AES_AUTOCFG_TRGAES_MASK		0xFU
#define AES_AUTOCFG_TRGAES_WRTXT3	BIT0
#define AES_AUTOCFG_TRGAES_RDTXT3	BIT1
#define AES_AUTOCFG_TRGAES_WRBUF3	BIT2
#define AES_AUTOCFG_TRGAES_WRBUF3S	BIT3

/* --- AES interrupt bits (IMASK / RIS / MIS / ISET / ICLR / IMSET / IMCLR) */

#define AES_INT_CHBDONE			BIT3
#define AES_INT_CHADONE			BIT2
#define AES_INT_AESSTART		BIT1
#define AES_INT_AESDONE			BIT0
#define AES_INT_ALL			0xFU

/** AES manual/auto trigger input source selector. */
enum aes_src {
	AES_SRC_TXT = AES_TRG_AESOP_TXT,
	AES_SRC_BUF = AES_TRG_AESOP_BUF,
	AES_SRC_TXTXBUF = AES_TRG_AESOP_TXTXBUF,
};

BEGIN_DECLS

void aes_abort(void);
void aes_clear_key(void);
void aes_clear_txt(void);
void aes_clear_buf(void);
void aes_wait_idle(void);
void aes_set_key(const uint8_t key[AES_KEY_SIZE]);
void aes_set_iv(const uint8_t iv[AES_BLOCK_SIZE]);
void aes_read_txt(uint8_t out[AES_BLOCK_SIZE]);
void aes_trigger(enum aes_src src);
void aes_set_autocfg(uint32_t autocfg);
void aes_setup_dma(uint32_t dma_cfg);
void aes_disable_dma(void);
void aes_trigger_dma(uint32_t trg_mask);
void aes_enable_irq(uint32_t irq_mask);
void aes_disable_irq(uint32_t irq_mask);
uint32_t aes_get_irq_status(void);
uint32_t aes_get_raw_irq_status(void);
void aes_clear_irq(uint32_t irq_mask);
void aes_ecb_encrypt_block(const uint8_t in[AES_BLOCK_SIZE],
			   uint8_t out[AES_BLOCK_SIZE]);
void aes_cbcmac_update(const uint8_t *data, uint32_t num_blocks);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_AES_H */
