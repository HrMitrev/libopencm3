/** @defgroup usb_file USB Controller (MUSB HS/ULPI)
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx USB Controller Driver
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

#include <libopencm3/msp432/e4/usb.h>
#include <string.h>

void usb_clock_enable(uint8_t div, enum usb_clock_source src)
{
	uint32_t div_field = (div > 0U) ? ((uint32_t)(div - 1U) & USB_CC_CLKDIV_MASK) : 0U;

	USB_CC = div_field | (uint32_t)src;
}

void usb_clock_disable(void)
{
	USB_CC &= ~USB_CC_CLKEN;
}

void usb_ulpi_enable(void)
{
	USB_PC |= USB_PC_ULPIEN;
}

void usb_ulpi_disable(void)
{
	USB_PC &= ~USB_PC_ULPIEN;
}

uint8_t usb_ulpi_reg_read(uint8_t reg)
{
	USB_ULPIREGADDR = reg;
	USB_ULPIREGCTL = USB_ULPIREGCTL_RDWR | USB_ULPIREGCTL_REGACC;

	while ((USB_ULPIREGCTL & USB_ULPIREGCTL_REGCMPLT) == 0U) {
	}

	USB_ULPIREGCTL = 0U;
	return USB_ULPIREGDATA;
}

void usb_ulpi_reg_write(uint8_t reg, uint8_t data)
{
	USB_ULPIREGADDR = reg;
	USB_ULPIREGDATA = data;
	USB_ULPIREGCTL = USB_ULPIREGCTL_REGACC;

	while ((USB_ULPIREGCTL & USB_ULPIREGCTL_REGCMPLT) == 0U) {
	}

	USB_ULPIREGCTL = 0U;
}

void usb_set_high_speed(bool enable)
{
	if (enable) {
		USB_POWER |= USB_POWER_HSENAB;
	} else {
		USB_POWER &= ~USB_POWER_HSENAB;
	}
}

bool usb_is_high_speed(void)
{
	return (USB_POWER & USB_POWER_HSMODE) != 0U;
}

void usb_set_device_mode(void)
{
	USB_GPCS = USB_GPCS_DEVMOD_DEV;
}

void usb_dev_connect(void)
{
	USB_POWER |= USB_POWER_SOFTCONN;
}

void usb_dev_disconnect(void)
{
	USB_POWER &= ~USB_POWER_SOFTCONN;
}

void usb_dev_set_address(uint8_t addr)
{
	USB_FADDR = addr & 0x7FU;
}

void usb_enable_control_interrupts(uint8_t ints)
{
	USB_IE |= ints;
}

void usb_disable_control_interrupts(uint8_t ints)
{
	USB_IE &= ~ints;
}

uint8_t usb_get_control_interrupt_status(void)
{
	return USB_IS;
}

void usb_enable_endpoint_interrupts(uint16_t tx_ep_mask, uint16_t rx_ep_mask)
{
	USB_TXIE |= tx_ep_mask;
	USB_RXIE |= rx_ep_mask;
}

void usb_disable_endpoint_interrupts(uint16_t tx_ep_mask, uint16_t rx_ep_mask)
{
	USB_TXIE &= ~tx_ep_mask;
	USB_RXIE &= ~rx_ep_mask;
}

uint16_t usb_get_tx_interrupt_status(void)
{
	return USB_TXIS;
}

uint16_t usb_get_rx_interrupt_status(void)
{
	return USB_RXIS;
}

void usb_dev_ep_config(uint8_t ep, enum usb_ep_dir dir, enum usb_ep_type type,
		       uint16_t max_packet_size)
{
	if ((ep == 0U) || (ep > 7U)) {
		return;
	}

	if (dir == USB_EP_DIR_IN) {
		USB_TXMAXP(ep) = max_packet_size;
		USB_TXCSRH(ep) = (type == USB_EP_TYPE_ISO) ? USB_TXCSRH_ISO : 0U;
		USB_TXCSRL(ep) = USB_TXCSRL_CLRDT | USB_TXCSRL_FLUSH;
	} else {
		USB_RXMAXP(ep) = max_packet_size;
		USB_RXCSRH(ep) = (type == USB_EP_TYPE_ISO) ? USB_RXCSRH_ISO : 0U;
		USB_RXCSRL(ep) = USB_RXCSRL_CLRDT | USB_RXCSRL_FLUSH;
	}
}

void usb_fifo_config(uint8_t ep, enum usb_ep_dir dir, uint16_t fifo_addr,
		     uint8_t fifo_size_code, bool double_buffered)
{
	uint8_t sz = fifo_size_code & 0x0FU;
	uint8_t saved_idx;

	if ((ep == 0U) || (ep > 7U)) {
		return;
	}

	if (double_buffered) {
		sz |= USB_FIFOSZ_DPB;
	}

	saved_idx = USB_EPIDX;
	USB_EPIDX = ep;

	if (dir == USB_EP_DIR_IN) {
		USB_TXFIFOSZ = sz;
		USB_TXFIFOADD = (uint16_t)(fifo_addr >> 3U);
	} else {
		USB_RXFIFOSZ = sz;
		USB_RXFIFOADD = (uint16_t)(fifo_addr >> 3U);
	}

	USB_EPIDX = saved_idx;
}

uint8_t usb_ep0_get_status(void)
{
	return USB_CSRL0;
}

void usb_ep0_clear_status(uint8_t flags)
{
	uint8_t reg = 0U;

	if ((flags & USB_CSRL0_SETEND) != 0U) {
		reg |= USB_CSRL0_SETENDC;
	}
	if ((flags & USB_CSRL0_RXRDY) != 0U) {
		reg |= USB_CSRL0_RXRDYC;
	}
	if (reg != 0U) {
		USB_CSRL0 = reg;
	}
	if ((flags & USB_CSRL0_STALLED) != 0U) {
		USB_CSRL0 &= ~USB_CSRL0_STALLED;
	}
}

void usb_ep0_ack(bool data_end)
{
	USB_CSRL0 = USB_CSRL0_RXRDYC | (data_end ? USB_CSRL0_DATAEND : 0U);
}

void usb_ep0_send(bool data_end)
{
	USB_CSRL0 = USB_CSRL0_TXRDY | (data_end ? USB_CSRL0_DATAEND : 0U);
}

void usb_ep0_stall(void)
{
	USB_CSRL0 |= USB_CSRL0_STALL | USB_CSRL0_RXRDYC;
}

uint16_t usb_ep_rx_avail(uint8_t ep)
{
	if (ep == 0U) {
		if ((USB_CSRL0 & USB_CSRL0_RXRDY) == 0U) {
			return 0U;
		}
		return USB_COUNT0;
	}

	if (ep > 7U) {
		return 0U;
	}

	if ((USB_RXCSRL(ep) & USB_RXCSRL_RXRDY) == 0U) {
		return 0U;
	}

	return USB_RXCOUNT(ep);
}

uint32_t usb_ep_fifo_read(uint8_t ep, uint8_t *dst, uint32_t max_len)
{
	uint32_t avail = usb_ep_rx_avail(ep);
	uint32_t count = (avail < max_len) ? avail : max_len;
	uint32_t i = 0U;

	while ((count - i) >= 4U) {
		uint32_t word = USB_FIFO32(ep);

		memcpy(&dst[i], &word, sizeof(word));
		i += 4U;
	}

	while (i < count) {
		dst[i++] = USB_FIFO8(ep);
	}

	return count;
}

void usb_ep_rx_ack(uint8_t ep)
{
	if ((ep == 0U) || (ep > 7U)) {
		return;
	}

	USB_RXCSRL(ep) &= ~USB_RXCSRL_RXRDY;
}

void usb_ep_fifo_write(uint8_t ep, const uint8_t *src, uint32_t len)
{
	uint32_t i = 0U;

	if (ep > 7U) {
		return;
	}

	while ((len - i) >= 4U) {
		uint32_t word;

		memcpy(&word, &src[i], sizeof(word));
		USB_FIFO32(ep) = word;
		i += 4U;
	}

	while (i < len) {
		USB_FIFO8(ep) = src[i++];
	}
}

void usb_ep_tx_send(uint8_t ep)
{
	if ((ep == 0U) || (ep > 7U)) {
		return;
	}

	USB_TXCSRL(ep) |= USB_TXCSRL_TXRDY;
}

void usb_dev_ep_stall(uint8_t ep, enum usb_ep_dir dir)
{
	if (ep == 0U) {
		usb_ep0_stall();
	} else if (ep <= 7U) {
		if (dir == USB_EP_DIR_IN) {
			USB_TXCSRL(ep) |= USB_TXCSRL_STALL;
		} else {
			USB_RXCSRL(ep) |= USB_RXCSRL_STALL;
		}
	}
}

void usb_dev_ep_stall_clear(uint8_t ep, enum usb_ep_dir dir)
{
	if (ep == 0U) {
		USB_CSRL0 &= ~USB_CSRL0_STALLED;
	} else if (ep <= 7U) {
		if (dir == USB_EP_DIR_IN) {
			USB_TXCSRL(ep) &= ~(USB_TXCSRL_STALL | USB_TXCSRL_STALLED);
			USB_TXCSRL(ep) |= USB_TXCSRL_CLRDT;
		} else {
			USB_RXCSRL(ep) &= ~(USB_RXCSRL_STALL | USB_RXCSRL_STALLED);
			USB_RXCSRL(ep) |= USB_RXCSRL_CLRDT;
		}
	}
}

void usb_ep_clear_data_toggle(uint8_t ep, enum usb_ep_dir dir)
{
	if ((ep == 0U) || (ep > 7U)) {
		return;
	}

	if (dir == USB_EP_DIR_IN) {
		USB_TXCSRL(ep) |= USB_TXCSRL_CLRDT;
	} else {
		USB_RXCSRL(ep) |= USB_RXCSRL_CLRDT;
	}
}
