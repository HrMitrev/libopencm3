/** @defgroup udma_file Micro Direct Memory Access (uDMA)
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx uDMA Controller Driver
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

#include <libopencm3/msp432/e4/udma.h>

void udma_enable(void)
{
	UDMA_CFG = UDMA_CFG_MASTEN;
}

void udma_disable(void)
{
	UDMA_CFG = 0U;
}

void udma_set_control_base(void *control_table)
{
	UDMA_CTLBASE = (uint32_t)control_table;
}

void *udma_get_control_base(void)
{
	return (void *)UDMA_CTLBASE;
}

void udma_channel_assign(uint32_t mapping)
{
	uint32_t ch = mapping & 0x1FU;
	uint32_t enc = (mapping >> 16U) & 0x0FU;
	uint32_t reg_idx = ch / 8U;
	uint32_t shift = (ch % 8U) * 4U;

	UDMA_CHMAP(reg_idx) = (UDMA_CHMAP(reg_idx) & ~(0x0FU << shift)) |
		(enc << shift);
}

void udma_channel_enable(uint32_t channel)
{
	UDMA_ENASET = 1U << (channel & 0x1FU);
}

void udma_channel_disable(uint32_t channel)
{
	UDMA_ENACLR = 1U << (channel & 0x1FU);
}

bool udma_channel_is_enabled(uint32_t channel)
{
	return (UDMA_ENASET & (1U << (channel & 0x1FU))) != 0U;
}

void udma_channel_request(uint32_t channel)
{
	UDMA_SWREQ = 1U << (channel & 0x1FU);
}

void udma_channel_attr_enable(uint32_t channel, uint32_t attr)
{
	uint32_t bit = 1U << (channel & 0x1FU);

	if ((attr & UDMA_ATTR_USEBURST) != 0U) {
		UDMA_USEBURSTSET = bit;
	}
	if ((attr & UDMA_ATTR_ALTSELECT) != 0U) {
		UDMA_ALTSET = bit;
	}
	if ((attr & UDMA_ATTR_HIGH_PRIORITY) != 0U) {
		UDMA_PRIOSET = bit;
	}
	if ((attr & UDMA_ATTR_REQMASK) != 0U) {
		UDMA_REQMASKSET = bit;
	}
}

void udma_channel_attr_disable(uint32_t channel, uint32_t attr)
{
	uint32_t bit = 1U << (channel & 0x1FU);

	if ((attr & UDMA_ATTR_USEBURST) != 0U) {
		UDMA_USEBURSTCLR = bit;
	}
	if ((attr & UDMA_ATTR_ALTSELECT) != 0U) {
		UDMA_ALTCLR = bit;
	}
	if ((attr & UDMA_ATTR_HIGH_PRIORITY) != 0U) {
		UDMA_PRIOCLR = bit;
	}
	if ((attr & UDMA_ATTR_REQMASK) != 0U) {
		UDMA_REQMASKCLR = bit;
	}
}

uint32_t udma_channel_attr_get(uint32_t channel)
{
	uint32_t bit = 1U << (channel & 0x1FU);
	uint32_t attr = 0U;

	if ((UDMA_USEBURSTSET & bit) != 0U) {
		attr |= UDMA_ATTR_USEBURST;
	}
	if ((UDMA_ALTSET & bit) != 0U) {
		attr |= UDMA_ATTR_ALTSELECT;
	}
	if ((UDMA_PRIOSET & bit) != 0U) {
		attr |= UDMA_ATTR_HIGH_PRIORITY;
	}
	if ((UDMA_REQMASKSET & bit) != 0U) {
		attr |= UDMA_ATTR_REQMASK;
	}

	return attr;
}

void udma_channel_control_set(uint32_t channel_struct_idx, uint32_t control)
{
	struct udma_control_entry *table =
		(struct udma_control_entry *)UDMA_CTLBASE;
	uint32_t idx = channel_struct_idx & 0x3FU;

	table[idx].control = (table[idx].control & 0x00003FF7U) | control;
}

void udma_channel_transfer_set(uint32_t channel_struct_idx, uint32_t mode,
			       void *src_addr, void *dst_addr,
			       uint32_t transfer_size)
{
	struct udma_control_entry *table =
		(struct udma_control_entry *)UDMA_CTLBASE;
	uint32_t idx = channel_struct_idx & 0x3FU;
	uint32_t control;
	uint32_t inc;

	if ((transfer_size == 0U) || (transfer_size > 1024U)) {
		return;
	}

	control = table[idx].control &
		~(UDMA_CHCTL_XFERSIZE_MASK | UDMA_CHCTL_XFERMODE_MASK);

	if (((idx & UDMA_ALT_SELECT) != 0U) &&
	    ((mode == UDMA_MODE_MEM_SCATTER_GATHER) ||
	     (mode == UDMA_MODE_PER_SCATTER_GATHER))) {
		mode |= UDMA_MODE_ALT_SELECT;
	}

	control |= (mode & UDMA_CHCTL_XFERMODE_MASK) |
		((transfer_size - 1U) << UDMA_CHCTL_XFERSIZE_SHIFT);

	inc = control & UDMA_SRC_INC_MASK;
	if (inc != UDMA_SRC_INC_NONE) {
		uint32_t shift = inc >> 26U;
		uint32_t bytes = transfer_size << shift;

		src_addr = (void *)((uint32_t)src_addr + bytes - 1U);
	}
	table[idx].src_end_addr = src_addr;

	inc = control & UDMA_DST_INC_MASK;
	if (inc != UDMA_DST_INC_NONE) {
		if ((mode == UDMA_MODE_MEM_SCATTER_GATHER) ||
		    (mode == UDMA_MODE_PER_SCATTER_GATHER)) {
			dst_addr = (void *)&table[idx | UDMA_ALT_SELECT].spare;
		} else {
			uint32_t shift = inc >> 30U;
			uint32_t bytes = transfer_size << shift;

			dst_addr = (void *)((uint32_t)dst_addr + bytes - 1U);
		}
	}
	table[idx].dst_end_addr = dst_addr;

	/* Write control word last so transfer starts atomically */
	table[idx].control = control;
}

uint32_t udma_channel_mode_get(uint32_t channel_struct_idx)
{
	struct udma_control_entry *table =
		(struct udma_control_entry *)UDMA_CTLBASE;
	uint32_t idx = channel_struct_idx & 0x3FU;

	return table[idx].control & UDMA_CHCTL_XFERMODE_MASK;
}

uint32_t udma_channel_size_get(uint32_t channel_struct_idx)
{
	struct udma_control_entry *table =
		(struct udma_control_entry *)UDMA_CTLBASE;
	uint32_t idx = channel_struct_idx & 0x3FU;
	uint32_t ctrl = table[idx].control;

	if ((ctrl & UDMA_CHCTL_XFERMODE_MASK) == UDMA_MODE_STOP) {
		return 0U;
	}

	return ((ctrl & UDMA_CHCTL_XFERSIZE_MASK) >>
		UDMA_CHCTL_XFERSIZE_SHIFT) + 1U;
}

uint32_t udma_get_error_status(void)
{
	return UDMA_ERRCLR;
}

void udma_clear_error_status(void)
{
	UDMA_ERRCLR = 1U;
}

uint32_t udma_get_int_status(void)
{
	return UDMA_CHIS;
}

void udma_clear_int_status(uint32_t channel_mask)
{
	UDMA_CHIS = channel_mask;
}
