/** @defgroup aes_file AES peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx Lightweight AES-128 Accelerator (LAES)</b>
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
#include <libopencm3/cc23xx/evtsvt.h>
#include <libopencm3/cc23xx/udma.h>

static uint32_t aes_load_le32(const uint8_t *src)
{
	return ((uint32_t)src[0]) |
	       ((uint32_t)src[1] << 8U) |
	       ((uint32_t)src[2] << 16U) |
	       ((uint32_t)src[3] << 24U);
}

static void aes_store_le32(uint8_t *dst, uint32_t word)
{
	dst[0] = (uint8_t)(word & 0xFFU);
	dst[1] = (uint8_t)((word >> 8U) & 0xFFU);
	dst[2] = (uint8_t)((word >> 16U) & 0xFFU);
	dst[3] = (uint8_t)((word >> 24U) & 0xFFU);
}

static void aes_write_block_bytes(uintptr_t reg_base, const uint8_t *src)
{
	uint32_t i;

	for (i = 0U; i < AES_BLOCK_WORDS; i++) {
		MMIO32(reg_base + (i * 4U)) = aes_load_le32(&src[i * 4U]);
	}
}

static void aes_write_block_words(uintptr_t reg_base, const uint32_t *src)
{
	MMIO32(reg_base + 0x0U) = src[0];
	MMIO32(reg_base + 0x4U) = src[1];
	MMIO32(reg_base + 0x8U) = src[2];
	MMIO32(reg_base + 0xCU) = src[3];
}

static void aes_read_block_bytes(uintptr_t reg_base, uint8_t *dst)
{
	uint32_t i;

	for (i = 0U; i < AES_BLOCK_WORDS; i++) {
		aes_store_le32(&dst[i * 4U], MMIO32(reg_base + (i * 4U)));
	}
}

static void aes_read_block_words(uintptr_t reg_base, uint32_t *dst)
{
	dst[0] = MMIO32(reg_base + 0x0U);
	dst[1] = MMIO32(reg_base + 0x4U);
	dst[2] = MMIO32(reg_base + 0x8U);
	dst[3] = MMIO32(reg_base + 0xCU);
}

/** @brief Load a 128-bit key into KEY0..KEY3 from a byte array.
 *
 * Safe for unaligned buffers on Cortex-M0+.
 *
 * @param[in] key 16-byte AES-128 key.
 */
void aes_set_key(const uint8_t key[AES_KEY_SIZE])
{
	aes_write_block_bytes(AES_KEY_BASE, key);
}

/** @brief Load a 128-bit key into KEY0..KEY3 from a word-aligned array.
 *
 * @param[in] key 4-word AES-128 key.
 */
void aes_set_key_words(const uint32_t key[AES_KEY_WORDS])
{
	aes_write_block_words(AES_KEY_BASE, key);
}

/** @brief Zeroize KEY0..KEY3 registers for key hygiene. */
void aes_clear_key(void)
{
	AES_KEY0 = 0U;
	AES_KEY1 = 0U;
	AES_KEY2 = 0U;
	AES_KEY3 = 0U;
}

/** @brief Write a 128-bit block to TXT0..TXT3 from a byte array.
 *
 * Also used to load the IV or intermediate tag state.
 *
 * @param[in] txt 16-byte input block.
 */
void aes_write_txt(const uint8_t txt[AES_BLOCK_SIZE])
{
	aes_write_block_bytes(AES_TXT_BASE, txt);
}

/** @brief Write a 128-bit block to TXT0..TXT3 from a word-aligned array.
 *
 * @param[in] txt 4-word input block.
 */
void aes_write_txt_words(const uint32_t txt[AES_BLOCK_WORDS])
{
	aes_write_block_words(AES_TXT_BASE, txt);
}

/** @brief Read a 128-bit block from TXT0..TXT3 into a byte array.
 *
 * Also used to read back the IV or authentication tag.
 *
 * @param[out] txt 16-byte output buffer.
 */
void aes_read_txt(uint8_t txt[AES_BLOCK_SIZE])
{
	aes_read_block_bytes(AES_TXT_BASE, txt);
}

/** @brief Read a 128-bit block from TXT0..TXT3 into a word-aligned array.
 *
 * @param[out] txt 4-word output buffer.
 */
void aes_read_txt_words(uint32_t txt[AES_BLOCK_WORDS])
{
	aes_read_block_words(AES_TXT_BASE, txt);
}

/** @brief XOR a 128-bit byte array into TXT0..TXT3 via TXTX0..TXTX3.
 *
 * @param[in] txtx 16-byte block to XOR into TXT.
 */
void aes_write_txtx(const uint8_t txtx[AES_BLOCK_SIZE])
{
	aes_write_block_bytes(AES_TXTX_BASE, txtx);
}

/** @brief XOR a 128-bit word-aligned array into TXT0..TXT3 via TXTX0..TXTX3.
 *
 * @param[in] txtx 4-word block to XOR into TXT.
 */
void aes_write_txtx_words(const uint32_t txtx[AES_BLOCK_WORDS])
{
	aes_write_block_words(AES_TXTX_BASE, txtx);
}

/** @brief Write a 128-bit block to BUF0..BUF3 from a byte array.
 *
 * @param[in] buf 16-byte input block (or CTR counter block).
 */
void aes_write_buf(const uint8_t buf[AES_BLOCK_SIZE])
{
	aes_write_block_bytes(AES_BUF_BASE, buf);
}

/** @brief Write a 128-bit block to BUF0..BUF3 from a word-aligned array.
 *
 * @param[in] buf 4-word input block (or CTR counter block).
 */
void aes_write_buf_words(const uint32_t buf[AES_BLOCK_WORDS])
{
	aes_write_block_words(AES_BUF_BASE, buf);
}

/** @brief Read a 128-bit block from BUF0..BUF3 into a byte array.
 *
 * @param[out] buf 16-byte output buffer (e.g., updated CTR counter).
 */
void aes_read_buf(uint8_t buf[AES_BLOCK_SIZE])
{
	aes_read_block_bytes(AES_BUF_BASE, buf);
}

/** @brief Read a 128-bit block from BUF0..BUF3 into a word-aligned array.
 *
 * @param[out] buf 4-word output buffer.
 */
void aes_read_buf_words(uint32_t buf[AES_BLOCK_WORDS])
{
	aes_read_block_words(AES_BUF_BASE, buf);
}

/** @brief Read TXT XOR BUF from TXTXBUF0..TXTXBUF3 into a byte array.
 *
 * @param[out] txtxbuf 16-byte output buffer receiving TXT ^ BUF.
 */
void aes_read_txtxbuf(uint8_t txtxbuf[AES_BLOCK_SIZE])
{
	aes_read_block_bytes(AES_TXTXBUF_BASE, txtxbuf);
}

/** @brief Read TXT XOR BUF from TXTXBUF0..TXTXBUF3 into a word-aligned array.
 *
 * @param[out] txtxbuf 4-word output buffer receiving TXT ^ BUF.
 */
void aes_read_txtxbuf_words(uint32_t txtxbuf[AES_BLOCK_WORDS])
{
	aes_read_block_words(AES_TXTXBUF_BASE, txtxbuf);
}

/** @brief Write the AES automatic configuration register (AUTOCFG).
 *
 * @param[in] autocfg Bitwise OR of @ref aes_autocfg fields.
 */
void aes_set_autocfg(uint32_t autocfg)
{
	AES_AUTOCFG = autocfg;
}

/** @brief Read the AES automatic configuration register (AUTOCFG).
 *
 * @returns Current AES_AUTOCFG register value.
 */
uint32_t aes_get_autocfg(void)
{
	return AES_AUTOCFG;
}

/** @brief Clear the indirect AES trigger bits (AUTOCFG.TRGAES).
 *
 * Call before reading TXT3 of the final block in pipelined ECB/CBC/CTR modes
 * to prevent triggering a spurious encryption or counter increment.
 */
void aes_clear_autocfg_trigger(void)
{
	AES_AUTOCFG &= ~AES_AUTOCFG_TRGAES_MASK;
}

/** @brief Enable AHB bus-halt on busy data register accesses (AUTOCFG.BUSHALT).
 */
void aes_enable_bushalt(void)
{
	AES_AUTOCFG |= AES_AUTOCFG_BUSHALT;
}

/** @brief Disable AHB bus-halt (AUTOCFG.BUSHALT).
 *
 * Should be cleared prior to starting uDMA-driven AES operations.
 */
void aes_disable_bushalt(void)
{
	AES_AUTOCFG &= ~AES_AUTOCFG_BUSHALT;
}

/** @brief Manually trigger an AES-128 operation (TRG.AESOP).
 *
 * @param[in] src Input operand selector (@ref aes_src).
 */
void aes_trigger(enum aes_src src)
{
	AES_TRG = (uint32_t)src & AES_TRG_AESOP_MASK;
}

/** @brief Manually trigger AES DMA channel A and/or channel B requests.
 *
 * @param[in] trg_mask Bitwise OR of @ref AES_TRG_DMACHA and
 *                     @ref AES_TRG_DMACHB.
 */
void aes_trigger_dma(uint32_t trg_mask)
{
	AES_TRG = trg_mask & (AES_TRG_DMACHA | AES_TRG_DMACHB);
}

/** @brief Abort any ongoing AES operation (ABORT.ABORTAES).
 *
 * Clears TXT, BUF, DMA, and AUTOCFG registers. When using DMA, disable the
 * uDMA channels before calling this function.
 */
void aes_abort(void)
{
	AES_ABORT = AES_ABORT_ABORTAES;
}

/** @brief Clear TXT0..TXT3 (effective only when STA.STATE == IDLE). */
void aes_clear_txt(void)
{
	AES_CLR = AES_CLR_TXT;
}

/** @brief Clear BUF0..BUF3 (effective only when STA.STATE == IDLE). */
void aes_clear_buf(void)
{
	AES_CLR = AES_CLR_BUF;
}

/** @brief Clear both TXT0..TXT3 and BUF0..BUF3 (when STA.STATE == IDLE). */
void aes_clear_txt_and_buf(void)
{
	AES_CLR = AES_CLR_TXT | AES_CLR_BUF;
}

/** @brief Read the AES status register (STA).
 *
 * @returns Raw AES_STA register value (@ref aes_sta).
 */
uint32_t aes_get_status(void)
{
	return AES_STA;
}

/** @brief Check whether the AES engine is currently executing an operation.
 *
 * @returns True if STA.STATE is BUSY.
 */
bool aes_is_busy(void)
{
	return (AES_STA & AES_STA_STATE) != 0U;
}

/** @brief Check whether BUF holds unconsumed data (STA.BUFSTA).
 *
 * Meaningful when AUTOCFG.TRGAES == WRBUF3 (CBC-MAC / CMAC mode).
 *
 * @returns True if STA.BUFSTA is FULL.
 */
bool aes_is_buf_full(void)
{
	return (AES_STA & AES_STA_BUFSTA) != 0U;
}

/** @brief Spin until the AES engine is idle and any queued BUF block finishes.
 */
void aes_wait_idle(void)
{
	while ((AES_STA & (AES_STA_STATE | AES_STA_BUFSTA)) != 0U) {
		/* Busy wait for AES completion */
	}
}

/** @brief Enable one or more AES interrupt sources (IMSET).
 *
 * @param[in] mask Bitmask of @ref aes_int flags.
 */
void aes_enable_interrupts(uint32_t mask)
{
	AES_IMSET = mask & AES_INT_ALL;
}

/** @brief Disable one or more AES interrupt sources (IMCLR).
 *
 * @param[in] mask Bitmask of @ref aes_int flags.
 */
void aes_disable_interrupts(uint32_t mask)
{
	AES_IMCLR = mask & AES_INT_ALL;
}

/** @brief Force one or more AES interrupt flags in software (ISET).
 *
 * @param[in] mask Bitmask of @ref aes_int flags.
 */
void aes_set_interrupts(uint32_t mask)
{
	AES_ISET = mask & AES_INT_ALL;
}

/** @brief Clear one or more AES interrupt flags (ICLR).
 *
 * @param[in] mask Bitmask of @ref aes_int flags.
 */
void aes_clear_interrupts(uint32_t mask)
{
	AES_ICLR = mask & AES_INT_ALL;
}

/** @brief Read AES interrupt status (MIS or RIS).
 *
 * @param[in] masked True for masked status (MIS), false for raw status (RIS).
 * @returns Active interrupt flags (@ref aes_int).
 */
uint32_t aes_get_interrupt_status(bool masked)
{
	if (masked) {
		return AES_MIS & AES_INT_ALL;
	}
	return AES_RIS & AES_INT_ALL;
}

/** @brief Configure the AES DMA trigger/address/done-action register (DMA).
 *
 * @param[in] dma_cfg Bitwise OR of @ref aes_dma fields.
 */
void aes_setup_dma(uint32_t dma_cfg)
{
	AES_DMA = dma_cfg;
}

/** @brief Disable AES DMA triggers and done side effects. */
void aes_disable_dma(void)
{
	AES_DMA = AES_DMA_DONEACT_DIS | AES_DMA_TRGCHB_DIS |
		  AES_DMA_TRGCHA_DIS;
}

/** @brief Route EVTSVT uDMA channels 4 and 5 to LAES triggers A and B.
 *
 * Channels 4 and 5 are the dedicated CC23xx uDMA channels that propagate the
 * DMA done signal to the LAES peripheral.
 */
void aes_dma_route_channels(void)
{
	evtsvt_configure_dma(EVTSVT_DMA_CH4, EVTSVT_DMA_TRIG_LAESTRGA);
	evtsvt_configure_dma(EVTSVT_DMA_CH5, EVTSVT_DMA_TRIG_LAESTRGB);
}

/** @brief Check whether a byte length fits in a single PL230 uDMA transfer.
 *
 * Maximum length depends on the lowest pointer alignment: 4096 bytes for
 * word-aligned buffers, 2048 bytes for halfword-aligned, and 1024 bytes for
 * byte-aligned. Length must also be a non-zero multiple of @ref AES_BLOCK_SIZE.
 *
 * @param[in] input Pointer to input buffer (or NULL if unused).
 * @param[in] output Pointer to output buffer (or NULL if unused).
 * @param[in] len Transfer length in bytes.
 * @returns True if @p len is valid for a single uDMA basic cycle.
 */
bool aes_dma_is_length_valid(const void *input, const void *output, size_t len)
{
	uintptr_t align = (uintptr_t)input | (uintptr_t)output;
	size_t max_len = UDMA_XFER_SIZE_MAX * 4U;

	if ((len == 0U) || ((len & (AES_BLOCK_SIZE - 1U)) != 0U)) {
		return false;
	}

	if ((align & 1U) != 0U) {
		max_len = UDMA_XFER_SIZE_MAX;
	} else if ((align & 2U) != 0U) {
		max_len = UDMA_XFER_SIZE_MAX * 2U;
	}

	return len <= max_len;
}

/** @brief Configure and enable uDMA Channel 4 (AES Channel A) for input.
 *
 * Selects 32-bit, 16-bit, or 8-bit transfers with 16-byte burst arbitration
 * according to @p input alignment.
 *
 * @param[in,out] ch_a_entry Primary uDMA control table entry for channel 4.
 * @param[in] input Source data buffer.
 * @param[in] len Number of bytes to transfer (non-zero multiple of 16).
 * @returns True if configured and enabled, false if parameters are invalid.
 */
bool aes_dma_config_input(struct udma_control_entry *ch_a_entry,
			  const void *input, size_t len)
{
	uint32_t control;
	uint32_t num_transfers;

	if ((ch_a_entry == NULL) || (input == NULL) ||
	    (len == 0U) || ((len & (AES_BLOCK_SIZE - 1U)) != 0U)) {
		return false;
	}

	if (((uintptr_t)input & 1U) != 0U) {
		control = UDMA_DST_INC_NONE | UDMA_SIZE_8 |
			  UDMA_SRC_INC_8 | UDMA_ARB_16;
		num_transfers = (uint32_t)len;
	} else if (((uintptr_t)input & 2U) != 0U) {
		control = UDMA_DST_INC_NONE | UDMA_SIZE_16 |
			  UDMA_SRC_INC_16 | UDMA_ARB_8;
		num_transfers = (uint32_t)(len >> 1U);
	} else {
		control = UDMA_DST_INC_NONE | UDMA_SIZE_32 |
			  UDMA_SRC_INC_32 | UDMA_ARB_4;
		num_transfers = (uint32_t)(len >> 2U);
	}

	if (num_transfers > UDMA_XFER_SIZE_MAX) {
		return false;
	}

	udma_set_channel_control(ch_a_entry, control);
	udma_set_channel_transfer(ch_a_entry, UDMA_MODE_BASIC, input,
				  (void *)(uintptr_t)AES_DMACHA_ADDR,
				  num_transfers);
	udma_enable_channel(AES_DMA_CH_A);

	return true;
}

/** @brief Configure and enable uDMA Channel 5 (AES Channel B) for output.
 *
 * Selects 32-bit, 16-bit, or 8-bit transfers with 16-byte burst arbitration
 * according to @p output alignment.
 *
 * @param[in,out] ch_b_entry Primary uDMA control table entry for channel 5.
 * @param[out] output Destination data buffer.
 * @param[in] len Number of bytes to transfer (non-zero multiple of 16).
 * @returns True if configured and enabled, false if parameters are invalid.
 */
bool aes_dma_config_output(struct udma_control_entry *ch_b_entry,
			   void *output, size_t len)
{
	uint32_t control;
	uint32_t num_transfers;

	if ((ch_b_entry == NULL) || (output == NULL) ||
	    (len == 0U) || ((len & (AES_BLOCK_SIZE - 1U)) != 0U)) {
		return false;
	}

	if (((uintptr_t)output & 1U) != 0U) {
		control = UDMA_SRC_INC_NONE | UDMA_SIZE_8 |
			  UDMA_DST_INC_8 | UDMA_ARB_16;
		num_transfers = (uint32_t)len;
	} else if (((uintptr_t)output & 2U) != 0U) {
		control = UDMA_SRC_INC_NONE | UDMA_SIZE_16 |
			  UDMA_DST_INC_16 | UDMA_ARB_8;
		num_transfers = (uint32_t)(len >> 1U);
	} else {
		control = UDMA_SRC_INC_NONE | UDMA_SIZE_32 |
			  UDMA_DST_INC_32 | UDMA_ARB_4;
		num_transfers = (uint32_t)(len >> 2U);
	}

	if (num_transfers > UDMA_XFER_SIZE_MAX) {
		return false;
	}

	udma_set_channel_control(ch_b_entry, control);
	udma_set_channel_transfer(ch_b_entry, UDMA_MODE_BASIC,
				  (const void *)(uintptr_t)AES_DMACHB_ADDR,
				  output, num_transfers);
	udma_enable_channel(AES_DMA_CH_B);

	return true;
}

/** @brief Cancel active AES DMA transfers and abort the AES engine.
 *
 * Follows the LAES shutdown order: mask AES interrupts, disable AES DMA
 * requests, disable and stop uDMA channels, abort AES, and clear pending
 * interrupt flags.
 *
 * @param[in,out] ch_a_entry Channel 4 control entry to stop (or NULL).
 * @param[in,out] ch_b_entry Channel 5 control entry to stop (or NULL).
 */
void aes_dma_cancel(struct udma_control_entry *ch_a_entry,
		    struct udma_control_entry *ch_b_entry)
{
	uint32_t ch_mask = AES_DMA_CH_A;

	if (ch_b_entry != NULL) {
		ch_mask |= AES_DMA_CH_B;
	}

	aes_disable_interrupts(AES_INT_ALL);
	aes_disable_dma();
	udma_disable_channel(ch_mask);

	if (ch_a_entry != NULL) {
		MMIO32((uintptr_t)&ch_a_entry->control) = UDMA_MODE_STOP;
	}
	if (ch_b_entry != NULL) {
		MMIO32((uintptr_t)&ch_b_entry->control) = UDMA_MODE_STOP;
	}

	udma_clear_int_status(ch_mask);
	aes_abort();
	aes_clear_interrupts(AES_INT_ALL);
}

/** @brief Encrypt a single 16-byte block in AES-128 ECB mode (blocking).
 *
 * Safe for unaligned or overlapping @p in and @p out buffers.
 *
 * @param[in] key 16-byte AES-128 key.
 * @param[in] in 16-byte plaintext block.
 * @param[out] out 16-byte ciphertext block.
 */
void aes_ecb_encrypt_block(const uint8_t key[AES_KEY_SIZE],
			   const uint8_t in[AES_BLOCK_SIZE],
			   uint8_t out[AES_BLOCK_SIZE])
{
	AES_AUTOCFG = 0U;
	aes_set_key(key);
	aes_write_txt(in);
	aes_trigger(AES_SRC_TXT);
	aes_wait_idle();
	aes_read_txt(out);
}

/** @brief Encrypt one or more 16-byte blocks in AES-128 ECB mode (blocking).
 *
 * Expects the 128-bit key to be loaded via @ref aes_set_key() beforehand.
 * Uses hardware pipelining (BUF preload + BUSHALT) and supports unaligned or
 * in-place (@p in == @p out) buffers.
 *
 * @param[in] in Input plaintext buffer (@p num_blocks * 16 bytes).
 * @param[out] out Output ciphertext buffer (@p num_blocks * 16 bytes).
 * @param[in] num_blocks Number of 16-byte blocks to encrypt.
 */
void aes_ecb_encrypt_blocks(const uint8_t *in, uint8_t *out,
			    uint32_t num_blocks)
{
	uint32_t b;

	if (num_blocks == 0U) {
		return;
	}

	AES_AUTOCFG = (num_blocks == 1U) ? AES_AUTOCFG_ECB_SINGLE :
					   AES_AUTOCFG_ECB;

	aes_write_buf(in);

	for (b = 1U; b < num_blocks; b++) {
		aes_write_buf(&in[b * AES_BLOCK_SIZE]);
		aes_read_txt(&out[(b - 1U) * AES_BLOCK_SIZE]);
	}

	aes_clear_autocfg_trigger();
	aes_read_txt(&out[(num_blocks - 1U) * AES_BLOCK_SIZE]);
	AES_AUTOCFG = 0U;
}

/** @brief Encrypt one or more 16-byte blocks in AES-128 CBC mode (blocking).
 *
 * Expects the 128-bit key to be loaded via @ref aes_set_key() beforehand.
 * Loads @p iv into TXT, pipelines TXTXBUF encryption across all blocks, and
 * writes the final ciphertext block back into @p iv for chaining.
 * Supports unaligned and in-place (@p in == @p out) buffers.
 *
 * @param[in] in Input plaintext buffer (@p num_blocks * 16 bytes).
 * @param[out] out Output ciphertext buffer (@p num_blocks * 16 bytes).
 * @param[in] num_blocks Number of 16-byte blocks to encrypt.
 * @param[in,out] iv 16-byte initialization vector (updated with last block).
 */
void aes_cbc_encrypt_blocks(const uint8_t *in, uint8_t *out,
			    uint32_t num_blocks, uint8_t iv[AES_BLOCK_SIZE])
{
	uint32_t b;

	if (num_blocks == 0U) {
		return;
	}

	AES_AUTOCFG = (num_blocks == 1U) ? AES_AUTOCFG_CBC_SINGLE :
					   AES_AUTOCFG_CBC;

	aes_write_txt(iv);
	aes_write_buf(in);

	for (b = 1U; b < num_blocks; b++) {
		aes_write_buf(&in[b * AES_BLOCK_SIZE]);
		aes_read_txt(&out[(b - 1U) * AES_BLOCK_SIZE]);
	}

	aes_clear_autocfg_trigger();
	aes_read_txt(&out[(num_blocks - 1U) * AES_BLOCK_SIZE]);
	aes_read_txt(iv);
	AES_AUTOCFG = 0U;
}

/** @brief Encrypt or decrypt arbitrary-length data in AES-128 CTR mode.
 *
 * Expects the 128-bit key to be loaded via @ref aes_set_key() beforehand.
 * Uses hardware counter increment in BUF and updates @p counter with the next
 * counter block upon completion. Supports arbitrary byte lengths (including
 * trailing partial blocks), unaligned pointers, and in-place operation.
 *
 * @param[in] in Input data buffer (@p len bytes).
 * @param[out] out Output data buffer (@p len bytes).
 * @param[in] len Number of bytes to process.
 * @param[in,out] counter 16-byte initial counter block (updated on return).
 * @param[in] ctr_cfg Counter format bits from @ref aes_autocfg
 *                    (AES_AUTOCFG_CTRSIZE_* | AES_AUTOCFG_CTRALIGN_* |
 *                    AES_AUTOCFG_CTRENDN_*). If CTRSIZE is 0, defaults to
 *                    128-bit big-endian.
 */
void aes_ctr_crypt(const uint8_t *in, uint8_t *out, size_t len,
		   uint8_t counter[AES_BLOCK_SIZE], uint32_t ctr_cfg)
{
	uint32_t ctr_mask = AES_AUTOCFG_CTRSIZE_MASK |
			    AES_AUTOCFG_CTRALIGN | AES_AUTOCFG_CTRENDN;
	uint32_t ctr_bits = ctr_cfg & ctr_mask;
	size_t full_blocks;
	size_t rem;
	size_t b;

	if (len == 0U) {
		return;
	}

	if ((ctr_bits & AES_AUTOCFG_CTRSIZE_MASK) == AES_AUTOCFG_CTRSIZE_DIS) {
		ctr_bits = AES_AUTOCFG_CTRSIZE_CTR128 | AES_AUTOCFG_CTRENDN_BE;
	}

	full_blocks = len / AES_BLOCK_SIZE;
	rem = len % AES_BLOCK_SIZE;

	AES_AUTOCFG = AES_AUTOCFG_AESSRC_BUF | AES_AUTOCFG_TRGAES_WRBUF3S |
		      AES_AUTOCFG_TRGAES_RDTXT3 | ctr_bits |
		      AES_AUTOCFG_BUSHALT;

	aes_write_buf(counter);

	for (b = 0U; b < full_blocks; b++) {
		if ((b == (full_blocks - 1U)) && (rem == 0U)) {
			aes_clear_autocfg_trigger();
		}
		aes_write_txtx(&in[b * AES_BLOCK_SIZE]);
		aes_read_txt(&out[b * AES_BLOCK_SIZE]);
	}

	if (rem > 0U) {
		uint8_t keystream[AES_BLOCK_SIZE];
		size_t off = full_blocks * AES_BLOCK_SIZE;
		size_t i;

		aes_clear_autocfg_trigger();
		aes_read_txt(keystream);
		for (i = 0U; i < rem; i++) {
			out[off + i] = in[off + i] ^ keystream[i];
		}
	}

	aes_read_buf(counter);
	AES_AUTOCFG = 0U;
}

/** @brief Feed one or more 16-byte blocks into CBC-MAC / CMAC (blocking).
 *
 * Expects the 128-bit key and initial TXT state (zeroed via
 * @ref aes_clear_txt() for a fresh MAC, or preloaded with an intermediate
 * tag / B0 block) to be set beforehand. Upon return the engine is idle and
 * the updated MAC state resides in TXT0..TXT3 (read via @ref aes_read_txt()).
 *
 * @param[in] in Input message blocks (@p num_blocks * 16 bytes).
 * @param[in] num_blocks Number of 16-byte blocks to process.
 */
void aes_cbcmac_blocks(const uint8_t *in, uint32_t num_blocks)
{
	uint32_t b;

	if (num_blocks == 0U) {
		return;
	}

	AES_AUTOCFG = AES_AUTOCFG_CBCMAC;

	for (b = 0U; b < num_blocks; b++) {
		aes_write_buf(&in[b * AES_BLOCK_SIZE]);
	}

	aes_wait_idle();
	AES_AUTOCFG = 0U;
}

/**@}*/
