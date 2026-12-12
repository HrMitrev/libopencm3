/** @defgroup udma_file uDMA peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 TI CC23xx ARM PL230 Micro-DMA (uDMA) Controller</b>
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

#include <libopencm3/cc23xx/udma.h>

/** @brief Enable the uDMA controller (CFG.MASTERENABLE = 1). */
void udma_enable(void)
{
	DMA_CFG = DMA_CFG_MASTERENABLE;
}

/** @brief Disable the uDMA controller (CFG.MASTERENABLE = 0). */
void udma_disable(void)
{
	DMA_CFG = 0U;
}

/** @brief Read the uDMA controller status register (STATUS).
 *
 * @return Raw DMA_STATUS register value.
 */
uint32_t udma_get_status(void)
{
	return DMA_STATUS;
}

/** @brief Read the uDMA bus error status (ERROR).
 *
 * @return Non-zero (DMA_ERROR_STATUS) if a bus error is pending.
 */
uint32_t udma_get_error_status(void)
{
	return DMA_ERROR & DMA_ERROR_STATUS;
}

/** @brief Clear a pending uDMA bus error status flag. */
void udma_clear_error_status(void)
{
	DMA_ERROR = DMA_ERROR_STATUS;
}

/** @brief Set the base address of the uDMA channel control table.
 *
 * @param[in] table Pointer to 256-byte aligned control table in SRAM
 *                  (16 entries: 8 primary followed by 8 alternate).
 */
void udma_set_control_base(struct udma_control_entry *table)
{
	DMA_CTRL = (uint32_t)(uintptr_t)table & DMA_CTRL_BASEPTR_MASK;
}

/** @brief Get the base address of the primary uDMA channel control table.
 *
 * @return Pointer to the primary control table.
 */
struct udma_control_entry *udma_get_control_base(void)
{
	return (struct udma_control_entry *)(uintptr_t)DMA_CTRL;
}

/** @brief Get the base address of the alternate uDMA channel control table.
 *
 * @return Pointer to the alternate control table.
 */
struct udma_control_entry *udma_get_alt_control_base(void)
{
	return (struct udma_control_entry *)(uintptr_t)DMA_ALTCTRL;
}

/** @brief Enable one or more uDMA channels.
 *
 * @param[in] channel_mask Bitmask of channels (@ref udma_channels).
 */
void udma_enable_channel(uint32_t channel_mask)
{
	DMA_SETCHANNELEN = channel_mask & UDMA_CH_ALL;
}

/** @brief Disable one or more uDMA channels.
 *
 * @param[in] channel_mask Bitmask of channels (@ref udma_channels).
 */
void udma_disable_channel(uint32_t channel_mask)
{
	DMA_CLEARCHANNELEN = channel_mask & UDMA_CH_ALL;
}

/** @brief Check whether any channel in @p channel_mask is currently enabled.
 *
 * @param[in] channel_mask Bitmask of channels (@ref udma_channels).
 * @return True if at least one selected channel is enabled.
 */
bool udma_is_channel_enabled(uint32_t channel_mask)
{
	return (DMA_SETCHANNELEN & channel_mask & UDMA_CH_ALL) != 0U;
}

/** @brief Issue a software DMA transfer request on one or more channels.
 *
 * @param[in] channel_mask Bitmask of channels (@ref udma_channels).
 */
void udma_request_channel(uint32_t channel_mask)
{
	DMA_SOFTREQ = channel_mask & UDMA_CH_ALL;
}

/** @brief Read the channel wait-on-request status register (WAITONREQ).
 *
 * @return Bitmask of channels waiting on a peripheral request.
 */
uint32_t udma_get_wait_on_req(void)
{
	return DMA_WAITONREQ & UDMA_CH_ALL;
}

/** @brief Enable attributes for one or more uDMA channels.
 *
 * @param[in] channel_mask Bitmask of channels (@ref udma_channels).
 * @param[in] attr Bitwise OR of @ref udma_attr flags.
 */
void udma_enable_channel_attr(uint32_t channel_mask, uint32_t attr)
{
	uint32_t mask = channel_mask & UDMA_CH_ALL;

	if ((attr & UDMA_ATTR_USEBURST) != 0U) {
		DMA_SETBURST = mask;
	}
	if ((attr & UDMA_ATTR_REQMASK) != 0U) {
		DMA_SETREQMASK = mask;
	}
	if ((attr & UDMA_ATTR_ALTSELECT) != 0U) {
		DMA_SETCHNLPRIALT = mask;
	}
	if ((attr & UDMA_ATTR_HIGH_PRIORITY) != 0U) {
		DMA_SETCHNLPRIORITY = mask;
	}
}

/** @brief Disable attributes for one or more uDMA channels.
 *
 * @param[in] channel_mask Bitmask of channels (@ref udma_channels).
 * @param[in] attr Bitwise OR of @ref udma_attr flags.
 */
void udma_disable_channel_attr(uint32_t channel_mask, uint32_t attr)
{
	uint32_t mask = channel_mask & UDMA_CH_ALL;

	if ((attr & UDMA_ATTR_USEBURST) != 0U) {
		DMA_CLEARBURST = mask;
	}
	if ((attr & UDMA_ATTR_REQMASK) != 0U) {
		DMA_CLEARREQMASK = mask;
	}
	if ((attr & UDMA_ATTR_ALTSELECT) != 0U) {
		DMA_CLEARCHNLPRIALT = mask;
	}
	if ((attr & UDMA_ATTR_HIGH_PRIORITY) != 0U) {
		DMA_CLEARCHNLPRIORITY = mask;
	}
}

/** @brief Read the currently enabled attributes for a uDMA channel.
 *
 * @param[in] channel_mask Single-channel bitmask (@ref udma_channels).
 * @return Bitwise OR of enabled @ref udma_attr flags.
 */
uint32_t udma_get_channel_attr(uint32_t channel_mask)
{
	uint32_t mask = channel_mask & UDMA_CH_ALL;
	uint32_t attr = 0U;

	if ((DMA_SETBURST & mask) != 0U) {
		attr |= UDMA_ATTR_USEBURST;
	}
	if ((DMA_SETCHNLPRIALT & mask) != 0U) {
		attr |= UDMA_ATTR_ALTSELECT;
	}
	if ((DMA_SETCHNLPRIORITY & mask) != 0U) {
		attr |= UDMA_ATTR_HIGH_PRIORITY;
	}
	if ((DMA_SETREQMASK & mask) != 0U) {
		attr |= UDMA_ATTR_REQMASK;
	}

	return attr;
}

/** @brief Set high priority for one or more uDMA channels.
 *
 * @param[in] channel_mask Bitmask of channels (@ref udma_channels).
 */
void udma_set_channel_priority(uint32_t channel_mask)
{
	DMA_SETCHNLPRIORITY = channel_mask & UDMA_CH_ALL;
}

/** @brief Reset one or more uDMA channels to default (low) priority.
 *
 * @param[in] channel_mask Bitmask of channels (@ref udma_channels).
 */
void udma_clear_channel_priority(uint32_t channel_mask)
{
	DMA_CLEARCHNLPRIORITY = channel_mask & UDMA_CH_ALL;
}

/** @brief Check whether a channel is configured for high priority.
 *
 * @param[in] channel_mask Bitmask of channels (@ref udma_channels).
 * @return True if any selected channel is set to high priority.
 */
bool udma_get_channel_priority(uint32_t channel_mask)
{
	return (DMA_SETCHNLPRIORITY & channel_mask & UDMA_CH_ALL) != 0U;
}

/** @brief Configure data size, address increments, and arbitration for an entry.
 *
 * Preserves the transfer count and mode fields in @p entry->control.
 *
 * @param[in,out] entry Pointer to primary or alternate control table entry.
 * @param[in] control Bitwise OR of UDMA_DST_INC_*, UDMA_SRC_INC_*,
 *                    UDMA_SIZE_*, UDMA_ARB_*, and optional UDMA_NEXT_USEBURST.
 */
void udma_set_channel_control(struct udma_control_entry *entry,
			      uint32_t control)
{
	uint32_t cfg_mask = UDMA_DST_INC_MASK | UDMA_SRC_INC_MASK |
			    UDMA_SIZE_MASK | UDMA_ARB_MASK |
			    UDMA_NEXT_USEBURST;
	uint32_t cur = MMIO32((uintptr_t)&entry->control);

	MMIO32((uintptr_t)&entry->control) = (cur & ~cfg_mask) |
					     (control & cfg_mask);
}

/** @brief Configure source/destination end pointers, count, and mode.
 *
 * Call @ref udma_set_channel_control() before this function so the increment
 * fields are already populated in @p entry->control.
 *
 * @param[in,out] entry Pointer to primary or alternate control table entry.
 * @param[in] mode Transfer mode (UDMA_MODE_*).
 * @param[in] src_addr Starting source address.
 * @param[in] dst_addr Starting destination address.
 * @param[in] transfer_size Number of data items to transfer (1..1024).
 */
void udma_set_channel_transfer(struct udma_control_entry *entry,
			       uint32_t mode, const void *src_addr,
			       void *dst_addr, uint32_t transfer_size)
{
	uint32_t table_base;
	uint32_t entry_idx;
	uint32_t control;
	uint32_t src_inc;
	uint32_t dst_inc;
	uint32_t src_end;
	uint32_t dst_end;

	if ((transfer_size == 0U) || (transfer_size > UDMA_XFER_SIZE_MAX)) {
		return;
	}

	table_base = DMA_CTRL;
	entry_idx = ((uint32_t)(uintptr_t)entry - table_base) >> 4U;

	control = MMIO32((uintptr_t)&entry->control) &
		  ~(UDMA_XFER_SIZE_MASK | UDMA_MODE_MASK);

	if (((entry_idx & UDMA_ALT_SELECT) != 0U) &&
	    ((mode == UDMA_MODE_MEM_SCATTER_GATHER) ||
	     (mode == UDMA_MODE_PER_SCATTER_GATHER))) {
		mode |= UDMA_MODE_ALT_SELECT;
	}

	control |= (mode & UDMA_MODE_MASK) |
		   ((transfer_size - 1U) << UDMA_XFER_SIZE_SHIFT);

	src_end = (uint32_t)(uintptr_t)src_addr;
	src_inc = control & UDMA_SRC_INC_MASK;
	if (src_inc != UDMA_SRC_INC_NONE) {
		uint32_t shift = src_inc >> UDMA_SRC_INC_SHIFT;

		src_end += (transfer_size - 1U) << shift;
	}
	MMIO32((uintptr_t)&entry->src_end_addr) = src_end;

	dst_end = (uint32_t)(uintptr_t)dst_addr;
	dst_inc = control & UDMA_DST_INC_MASK;
	if (dst_inc != UDMA_DST_INC_NONE) {
		if (((entry_idx & UDMA_ALT_SELECT) == 0U) &&
		    ((mode == UDMA_MODE_MEM_SCATTER_GATHER) ||
		     (mode == UDMA_MODE_PER_SCATTER_GATHER))) {
			dst_end = (uint32_t)(uintptr_t)
				  &entry[UDMA_ALT_SELECT].spare;
		} else {
			uint32_t shift = dst_inc >> UDMA_DST_INC_SHIFT;

			dst_end += (transfer_size - 1U) << shift;
		}
	}
	MMIO32((uintptr_t)&entry->dst_end_addr) = dst_end;

	/* Write control word last so it cannot start an incomplete entry. */
	MMIO32((uintptr_t)&entry->control) = control;
}

/** @brief Get the number of remaining items in a uDMA transfer.
 *
 * @param[in] entry Pointer to primary or alternate control table entry.
 * @return Remaining item count (0 if transfer is complete/stopped).
 */
uint32_t udma_get_channel_size(const struct udma_control_entry *entry)
{
	uint32_t ctrl = MMIO32((uintptr_t)&entry->control) &
			(UDMA_XFER_SIZE_MASK | UDMA_MODE_MASK);

	if (ctrl == 0U) {
		return 0U;
	}

	return (ctrl >> UDMA_XFER_SIZE_SHIFT) + 1U;
}

/** @brief Get the current transfer mode of a uDMA channel control entry.
 *
 * @param[in] entry Pointer to primary or alternate control table entry.
 * @return Transfer mode (UDMA_MODE_*), with alternate scatter-gather bit
 *         normalized to UDMA_MODE_MEM_SCATTER_GATHER or
 *         UDMA_MODE_PER_SCATTER_GATHER.
 */
uint32_t udma_get_channel_mode(const struct udma_control_entry *entry)
{
	uint32_t mode = MMIO32((uintptr_t)&entry->control) & UDMA_MODE_MASK;

	if (((mode & ~UDMA_MODE_ALT_SELECT) == UDMA_MODE_MEM_SCATTER_GATHER) ||
	    ((mode & ~UDMA_MODE_ALT_SELECT) == UDMA_MODE_PER_SCATTER_GATHER)) {
		mode &= ~UDMA_MODE_ALT_SELECT;
	}

	return mode;
}

/** @brief Read the uDMA channel request-done status (REQDONE).
 *
 * @return Bitmask of channels with pending completion status.
 */
uint32_t udma_get_int_status(void)
{
	return DMA_REQDONE & UDMA_CH_ALL;
}

/** @brief Clear channel request-done status flags (REQDONE).
 *
 * @param[in] channel_mask Bitmask of channels to clear (@ref udma_channels).
 */
void udma_clear_int_status(uint32_t channel_mask)
{
	DMA_REQDONE = channel_mask & UDMA_CH_ALL;
}

/** @brief Mask done-signal propagation to peripherals (enable SW done IRQ).
 *
 * @param[in] channel_mask Bitmask of channels (@ref udma_channels).
 */
void udma_enable_done_mask(uint32_t channel_mask)
{
	DMA_DONEMASK |= channel_mask & UDMA_CH_ALL;
}

/** @brief Unmask done-signal propagation to peripherals.
 *
 * @param[in] channel_mask Bitmask of channels (@ref udma_channels).
 */
void udma_disable_done_mask(uint32_t channel_mask)
{
	DMA_DONEMASK &= ~(channel_mask & UDMA_CH_ALL);
}

/** @brief Read the channel done-mask register (DONEMASK).
 *
 * @return Bitmask of channels with done propagation masked.
 */
uint32_t udma_get_done_mask(void)
{
	return DMA_DONEMASK & UDMA_CH_ALL;
}

/**@}*/
