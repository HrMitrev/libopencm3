/** @defgroup aes_file AES peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Lightweight AES-128 (LAES)</b>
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

#include <libopencm3/cc23xx/aes.h>

static uint32_t load_le32(const uint8_t *p)
{
	return ((uint32_t)p[0]) |
	       ((uint32_t)p[1] << 8U) |
	       ((uint32_t)p[2] << 16U) |
	       ((uint32_t)p[3] << 24U);
}

static void store_le32(uint8_t *p, uint32_t val)
{
	p[0] = (uint8_t)(val & 0xFFU);
	p[1] = (uint8_t)((val >> 8U) & 0xFFU);
	p[2] = (uint8_t)((val >> 16U) & 0xFFU);
	p[3] = (uint8_t)((val >> 24U) & 0xFFU);
}

static void write_buf(const uint8_t in[AES_BLOCK_SIZE])
{
	AES_BUF0 = load_le32(&in[0]);
	AES_BUF1 = load_le32(&in[4]);
	AES_BUF2 = load_le32(&in[8]);
	AES_BUF3 = load_le32(&in[12]);
}

/** @brief Abort any ongoing AES operation and clear TXT, BUF, DMA, AUTOCFG.
 *
 * Note that hardware abort does not clear the KEY0..KEY3 registers; call
 * @ref aes_clear_key separately to erase key material.
 */
void aes_abort(void)
{
	AES_ABORT = AES_ABORT_ABORTAES;
}

/** @brief Erase the 128-bit key registers (KEY0..KEY3). */
void aes_clear_key(void)
{
	AES_KEY0 = 0U;
	AES_KEY1 = 0U;
	AES_KEY2 = 0U;
	AES_KEY3 = 0U;
}

/** @brief Clear the TXT0..TXT3 registers when the engine is idle. */
void aes_clear_txt(void)
{
	AES_CLR = AES_CLR_TXT;
}

/** @brief Clear the BUF0..BUF3 registers when the engine is idle. */
void aes_clear_buf(void)
{
	AES_CLR = AES_CLR_BUF;
}

/** @brief Busy-wait until the AES engine reports idle state. */
void aes_wait_idle(void)
{
	while ((AES_STA & AES_STA_STATE) != 0U);
}

/** @brief Load a 128-bit AES key into KEY0..KEY3.
 *
 * Bytes are mapped linearly into little-endian words (key[0] in KEY0[7:0],
 * key[15] in KEY3[31:24]).
 *
 * @param[in] key 16-byte AES-128 key (arbitrary alignment).
 */
void aes_set_key(const uint8_t key[AES_KEY_SIZE])
{
	AES_KEY0 = load_le32(&key[0]);
	AES_KEY1 = load_le32(&key[4]);
	AES_KEY2 = load_le32(&key[8]);
	AES_KEY3 = load_le32(&key[12]);
}

/** @brief Load a 128-bit initial value into TXT0..TXT3.
 *
 * @param[in] iv 16-byte initial value (arbitrary alignment).
 */
void aes_set_iv(const uint8_t iv[AES_BLOCK_SIZE])
{
	AES_TXT0 = load_le32(&iv[0]);
	AES_TXT1 = load_le32(&iv[4]);
	AES_TXT2 = load_le32(&iv[8]);
	AES_TXT3 = load_le32(&iv[12]);
}

/** @brief Read the 128-bit result from TXT0..TXT3.
 *
 * @param[out] out 16-byte destination buffer (arbitrary alignment).
 */
void aes_read_txt(uint8_t out[AES_BLOCK_SIZE])
{
	store_le32(&out[0], AES_TXT0);
	store_le32(&out[4], AES_TXT1);
	store_le32(&out[8], AES_TXT2);
	store_le32(&out[12], AES_TXT3);
}

/** @brief Manually trigger an AES-128 encryption operation.
 *
 * @param[in] src Input operand selector (@ref aes_src).
 */
void aes_trigger(enum aes_src src)
{
	AES_TRG = (uint32_t)src & AES_TRG_AESOP_MASK;
}

/** @brief Configure automatic AES triggering and counter behavior.
 *
 * @param[in] autocfg Bitwise OR of AES_AUTOCFG_* flags.
 */
void aes_set_autocfg(uint32_t autocfg)
{
	AES_AUTOCFG = autocfg;
}

/** @brief Configure LAES DMA channels A and B triggers, ports, and done actions.
 *
 * @param[in] dma_cfg Bitwise OR of AES_DMA_* flags.
 */
void aes_setup_dma(uint32_t dma_cfg)
{
	AES_DMA = dma_cfg;
}

/** @brief Disable LAES DMA triggers and done actions. */
void aes_disable_dma(void)
{
	AES_DMA = AES_DMA_DONEACT_DIS | AES_DMA_TRGCHB_DIS |
		  AES_DMA_TRGCHA_DIS;
}

/** @brief Manually trigger LAES DMA channel A and/or channel B requests.
 *
 * @param[in] trg_mask Bitwise OR of @ref AES_TRG_DMACHA and @ref AES_TRG_DMACHB.
 */
void aes_trigger_dma(uint32_t trg_mask)
{
	AES_TRG = trg_mask & (AES_TRG_DMACHA | AES_TRG_DMACHB);
}

/** @brief Enable one or more LAES interrupts.
 *
 * @param[in] irq_mask Bitwise OR of AES_INT_* flags.
 */
void aes_enable_irq(uint32_t irq_mask)
{
	AES_IMSET = irq_mask & AES_INT_ALL;
}

/** @brief Disable one or more LAES interrupts.
 *
 * @param[in] irq_mask Bitwise OR of AES_INT_* flags.
 */
void aes_disable_irq(uint32_t irq_mask)
{
	AES_IMCLR = irq_mask & AES_INT_ALL;
}

/** @brief Return the masked LAES interrupt status (AES_MIS). */
uint32_t aes_get_irq_status(void)
{
	return AES_MIS;
}

/** @brief Return the raw LAES interrupt status (AES_RIS). */
uint32_t aes_get_raw_irq_status(void)
{
	return AES_RIS;
}

/** @brief Clear one or more LAES interrupt flags.
 *
 * @param[in] irq_mask Bitwise OR of AES_INT_* flags.
 */
void aes_clear_irq(uint32_t irq_mask)
{
	AES_ICLR = irq_mask & AES_INT_ALL;
}

/** @brief Encrypt a single 16-byte block in ECB mode using the loaded key.
 *
 * Uses manual triggering (AUTOCFG cleared) so @p in and @p out may alias and
 * no spurious auto-triggers occur when reading TXT3.
 *
 * @param[in]  in  16-byte plaintext block (arbitrary alignment).
 * @param[out] out 16-byte ciphertext block (arbitrary alignment).
 */
void aes_ecb_encrypt_block(const uint8_t in[AES_BLOCK_SIZE],
			   uint8_t out[AES_BLOCK_SIZE])
{
	AES_AUTOCFG = 0U;
	write_buf(in);
	aes_trigger(AES_SRC_BUF);
	aes_wait_idle();
	aes_read_txt(out);
}

/** @brief Update a CBC-MAC tag in TXT0..TXT3 over @p num_blocks full blocks.
 *
 * Caller must load the key via @ref aes_set_key and initialize TXT (e.g.
 * @ref aes_clear_txt for zero IV or @ref aes_set_iv) beforehand, then read
 * the resulting 16-byte MAC via @ref aes_read_txt.
 *
 * @param[in] data       Input buffer of @p num_blocks * 16 bytes.
 * @param[in] num_blocks Number of 16-byte blocks to process.
 */
void aes_cbcmac_update(const uint8_t *data, uint32_t num_blocks)
{
	uint32_t i;

	AES_AUTOCFG = 0U;
	for (i = 0U; i < num_blocks; i++) {
		write_buf(&data[i * AES_BLOCK_SIZE]);
		aes_trigger(AES_SRC_TXTXBUF);
		aes_wait_idle();
	}
}

/**@}*/
