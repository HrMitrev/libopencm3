/** @defgroup usb_defines USB Controller (MUSB HS/ULPI) Defines
 *
 * @ingroup MSP432E4xx_defines
 *
 * @brief Defined Constants and Types for the MSP432E4xx USB Controller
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

#ifndef LIBOPENCM3_MSP432_E4_USB_H
#define LIBOPENCM3_MSP432_E4_USB_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/msp432/e4/memorymap.h>
#include <stdbool.h>
#include <stdint.h>

#define USB0				USB_BASE

/* --- USB Registers ------------------------------------------------------- */

#define USB_FADDR			MMIO8(USB_BASE + 0x000U)
#define USB_POWER			MMIO8(USB_BASE + 0x001U)
#define USB_TXIS			MMIO16(USB_BASE + 0x002U)
#define USB_RXIS			MMIO16(USB_BASE + 0x004U)
#define USB_TXIE			MMIO16(USB_BASE + 0x006U)
#define USB_RXIE			MMIO16(USB_BASE + 0x008U)
#define USB_IS				MMIO8(USB_BASE + 0x00AU)
#define USB_IE				MMIO8(USB_BASE + 0x00BU)
#define USB_FRAME			MMIO16(USB_BASE + 0x00CU)
#define USB_EPIDX			MMIO8(USB_BASE + 0x00EU)
#define USB_TEST			MMIO8(USB_BASE + 0x00FU)

#define USB_FIFO8(ep)			MMIO8(USB_BASE + 0x020U + ((ep) * 4U))
#define USB_FIFO16(ep)			MMIO16(USB_BASE + 0x020U + ((ep) * 4U))
#define USB_FIFO32(ep)			MMIO32(USB_BASE + 0x020U + ((ep) * 4U))

#define USB_DEVCTL			MMIO8(USB_BASE + 0x060U)
#define USB_CCONF			MMIO8(USB_BASE + 0x061U)
#define USB_TXFIFOSZ			MMIO8(USB_BASE + 0x062U)
#define USB_RXFIFOSZ			MMIO8(USB_BASE + 0x063U)
#define USB_TXFIFOADD			MMIO16(USB_BASE + 0x064U)
#define USB_RXFIFOADD			MMIO16(USB_BASE + 0x066U)
#define USB_ULPIVBUSCTL			MMIO8(USB_BASE + 0x070U)
#define USB_ULPIREGDATA			MMIO8(USB_BASE + 0x074U)
#define USB_ULPIREGADDR			MMIO8(USB_BASE + 0x075U)
#define USB_ULPIREGCTL			MMIO8(USB_BASE + 0x076U)
#define USB_CONTIM			MMIO8(USB_BASE + 0x07AU)

/* Endpoint 0 Control / Status / Count */
#define USB_CSRL0			MMIO8(USB_BASE + 0x102U)
#define USB_CSRH0			MMIO8(USB_BASE + 0x103U)
#define USB_COUNT0			MMIO8(USB_BASE + 0x108U)

/* Endpoints 1..7 Control / Status / Count */
#define USB_TXMAXP(ep)			MMIO16(USB_BASE + 0x100U + ((ep) * 0x10U))
#define USB_TXCSRL(ep)			MMIO8(USB_BASE + 0x102U + ((ep) * 0x10U))
#define USB_TXCSRH(ep)			MMIO8(USB_BASE + 0x103U + ((ep) * 0x10U))
#define USB_RXMAXP(ep)			MMIO16(USB_BASE + 0x104U + ((ep) * 0x10U))
#define USB_RXCSRL(ep)			MMIO8(USB_BASE + 0x106U + ((ep) * 0x10U))
#define USB_RXCSRH(ep)			MMIO8(USB_BASE + 0x107U + ((ep) * 0x10U))
#define USB_RXCOUNT(ep)			MMIO16(USB_BASE + 0x108U + ((ep) * 0x10U))

#define USB_RXDPKTBUFDIS		MMIO16(USB_BASE + 0x340U)
#define USB_TXDPKTBUFDIS		MMIO16(USB_BASE + 0x342U)

#define USB_DRRIS			MMIO32(USB_BASE + 0x410U)
#define USB_DRIM			MMIO32(USB_BASE + 0x414U)
#define USB_DRISC			MMIO32(USB_BASE + 0x418U)
#define USB_GPCS			MMIO32(USB_BASE + 0x41CU)
#define USB_DMASEL			MMIO32(USB_BASE + 0x450U)

#define USB_PP				MMIO32(USB_BASE + 0xFC0U)
#define USB_PC				MMIO32(USB_BASE + 0xFC4U)
#define USB_CC				MMIO32(USB_BASE + 0xFC8U)

/* --- USB_POWER Values ---------------------------------------------------- */

#define USB_POWER_ISOUP			(1U << 7U)
#define USB_POWER_SOFTCONN		(1U << 6U)
#define USB_POWER_HSENAB		(1U << 5U)
#define USB_POWER_HSMODE		(1U << 4U)
#define USB_POWER_RESET			(1U << 3U)
#define USB_POWER_RESUME		(1U << 2U)
#define USB_POWER_SUSPEND		(1U << 1U)
#define USB_POWER_PWRDNPHY		(1U << 0U)

/* --- USB_IS / USB_IE General Interrupt Bits ------------------------------ */

#define USB_INT_DISCON			(1U << 5U)
#define USB_INT_SOF			(1U << 3U)
#define USB_INT_RESET			(1U << 2U)
#define USB_INT_RESUME			(1U << 1U)
#define USB_INT_SUSPEND			(1U << 0U)

/* --- Endpoint Bitmasks (USB_TXIS/RXIS/TXIE/RXIE) ------------------------- */

#define USB_EP_BIT(ep)			(1U << (ep))

/* --- USB_TXFIFOSZ / USB_RXFIFOSZ Values ---------------------------------- */

#define USB_FIFOSZ_DPB			(1U << 4U)
#define USB_FIFOSZ_8			0x00U
#define USB_FIFOSZ_16			0x01U
#define USB_FIFOSZ_32			0x02U
#define USB_FIFOSZ_64			0x03U
#define USB_FIFOSZ_128			0x04U
#define USB_FIFOSZ_256			0x05U
#define USB_FIFOSZ_512			0x06U
#define USB_FIFOSZ_1024			0x07U
#define USB_FIFOSZ_2048			0x08U

/* --- USB_ULPIREGCTL Values ----------------------------------------------- */

#define USB_ULPIREGCTL_RDWR		(1U << 2U)
#define USB_ULPIREGCTL_REGCMPLT		(1U << 1U)
#define USB_ULPIREGCTL_REGACC		(1U << 0U)

/* --- USB_CSRL0 / USB_CSRH0 Values ---------------------------------------- */

#define USB_CSRL0_SETENDC		(1U << 7U)
#define USB_CSRL0_RXRDYC		(1U << 6U)
#define USB_CSRL0_STALL			(1U << 5U)
#define USB_CSRL0_SETEND		(1U << 4U)
#define USB_CSRL0_DATAEND		(1U << 3U)
#define USB_CSRL0_STALLED		(1U << 2U)
#define USB_CSRL0_TXRDY			(1U << 1U)
#define USB_CSRL0_RXRDY			(1U << 0U)
#define USB_CSRH0_FLUSH			(1U << 0U)

/* --- USB_TXCSRL / USB_TXCSRH Values -------------------------------------- */

#define USB_TXCSRL_CLRDT		(1U << 6U)
#define USB_TXCSRL_STALLED		(1U << 5U)
#define USB_TXCSRL_STALL		(1U << 4U)
#define USB_TXCSRL_FLUSH		(1U << 3U)
#define USB_TXCSRL_UNDRN		(1U << 2U)
#define USB_TXCSRL_FIFONE		(1U << 1U)
#define USB_TXCSRL_TXRDY		(1U << 0U)

#define USB_TXCSRH_AUTOSET		(1U << 7U)
#define USB_TXCSRH_ISO			(1U << 6U)
#define USB_TXCSRH_MODE			(1U << 5U)
#define USB_TXCSRH_DMAEN		(1U << 4U)
#define USB_TXCSRH_FDT			(1U << 3U)
#define USB_TXCSRH_DMAMOD		(1U << 2U)

/* --- USB_RXCSRL / USB_RXCSRH Values -------------------------------------- */

#define USB_RXCSRL_CLRDT		(1U << 7U)
#define USB_RXCSRL_STALLED		(1U << 6U)
#define USB_RXCSRL_STALL		(1U << 5U)
#define USB_RXCSRL_FLUSH		(1U << 4U)
#define USB_RXCSRL_DATAERR		(1U << 3U)
#define USB_RXCSRL_OVER			(1U << 2U)
#define USB_RXCSRL_FULL			(1U << 1U)
#define USB_RXCSRL_RXRDY		(1U << 0U)

#define USB_RXCSRH_AUTOCL		(1U << 7U)
#define USB_RXCSRH_ISO			(1U << 6U)
#define USB_RXCSRH_DMAEN		(1U << 5U)
#define USB_RXCSRH_PIDERR		(1U << 4U)
#define USB_RXCSRH_DMAMOD		(1U << 3U)

/* --- USB_GPCS / USB_PC / USB_CC Values ----------------------------------- */

#define USB_GPCS_DEVMOD_OTG		0x00U
#define USB_GPCS_DEVMOD_HOST		0x02U
#define USB_GPCS_DEVMOD_DEV		0x03U
#define USB_GPCS_DEVMOD_DEVVBUS		0x05U

#define USB_PC_ULPIEN			(1U << 16U)

#define USB_CC_CLKEN			(1U << 9U)
#define USB_CC_CSD			(1U << 8U)
#define USB_CC_CLKDIV_MASK		0x0000000FU

/* --- Configuration Enums ------------------------------------------------- */

enum usb_clock_source {
	USB_CLOCK_INTERNAL = USB_CC_CLKEN,
	USB_CLOCK_EXTERNAL = USB_CC_CLKEN | USB_CC_CSD,
};

enum usb_ep_dir {
	USB_EP_DIR_OUT = 0,
	USB_EP_DIR_IN  = 1,
};

enum usb_ep_type {
	USB_EP_TYPE_BULK = 0,
	USB_EP_TYPE_INT  = 1,
	USB_EP_TYPE_ISO  = 2,
};

BEGIN_DECLS

void usb_clock_enable(uint8_t div, enum usb_clock_source src);
void usb_clock_disable(void);
void usb_ulpi_enable(void);
void usb_ulpi_disable(void);
uint8_t usb_ulpi_reg_read(uint8_t reg);
void usb_ulpi_reg_write(uint8_t reg, uint8_t data);

void usb_set_high_speed(bool enable);
bool usb_is_high_speed(void);
void usb_set_device_mode(void);
void usb_dev_connect(void);
void usb_dev_disconnect(void);
void usb_dev_set_address(uint8_t addr);

void usb_enable_control_interrupts(uint8_t ints);
void usb_disable_control_interrupts(uint8_t ints);
uint8_t usb_get_control_interrupt_status(void);

void usb_enable_endpoint_interrupts(uint16_t tx_ep_mask, uint16_t rx_ep_mask);
void usb_disable_endpoint_interrupts(uint16_t tx_ep_mask, uint16_t rx_ep_mask);
uint16_t usb_get_tx_interrupt_status(void);
uint16_t usb_get_rx_interrupt_status(void);

void usb_dev_ep_config(uint8_t ep, enum usb_ep_dir dir, enum usb_ep_type type,
		       uint16_t max_packet_size);
void usb_fifo_config(uint8_t ep, enum usb_ep_dir dir, uint16_t fifo_addr,
		     uint8_t fifo_size_code, bool double_buffered);

uint8_t usb_ep0_get_status(void);
void usb_ep0_clear_status(uint8_t flags);
void usb_ep0_ack(bool data_end);
void usb_ep0_send(bool data_end);
void usb_ep0_stall(void);

uint16_t usb_ep_rx_avail(uint8_t ep);
uint32_t usb_ep_fifo_read(uint8_t ep, uint8_t *dst, uint32_t max_len);
void usb_ep_rx_ack(uint8_t ep);
void usb_ep_fifo_write(uint8_t ep, const uint8_t *src, uint32_t len);
void usb_ep_tx_send(uint8_t ep);

void usb_dev_ep_stall(uint8_t ep, enum usb_ep_dir dir);
void usb_dev_ep_stall_clear(uint8_t ep, enum usb_ep_dir dir);
void usb_ep_clear_data_toggle(uint8_t ep, enum usb_ep_dir dir);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_MSP432_E4_USB_H */
