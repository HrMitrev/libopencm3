/** @defgroup ioc_defines IOC Defines
 *
 * @brief <b>TI CC23xx I/O Controller (IOC) Registers and API</b>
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

/**@{*/

#ifndef LIBOPENCM3_CC23XX_IOC_H
#define LIBOPENCM3_CC23XX_IOC_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/* --- IOC constants ------------------------------------------------------- */

/** Maximum number of DIO pins on CC2340R5 (DIO0..DIO25) */
#define IOC_DIO_COUNT			26U

/* --- IOC registers ------------------------------------------------------- */

/** Module Description Register */
#define IOC_DESC			MMIO32(IOC_BASE + 0x000U)
/** Extended Module Description Register */
#define IOC_DESCEX			MMIO32(IOC_BASE + 0x004U)

/** DIO Pin n Configuration Register (n = 0..25) */
#define IOC_IOC(n)			MMIO32(IOC_BASE + 0x100U + \
					       ((uint32_t)(n) * 4U))

/** Digital Test Bus (DTB) Configuration Register */
#define IOC_DTBCFG			MMIO32(IOC_BASE + 0xC00U)
/** Digital Test Bus Output Enable Register */
#define IOC_DTBOE			MMIO32(IOC_BASE + 0xC04U)
/** AON Event Configuration Register */
#define IOC_EVTCFG			MMIO32(IOC_BASE + 0xC08U)
/** Test (SWDIO on DIO12) Register */
#define IOC_TEST			MMIO32(IOC_BASE + 0xC0CU)
/** Digital Test Bus Status Register */
#define IOC_DTBSTAT			MMIO32(IOC_BASE + 0xC10U)

/* --- IOC_DESCEX fields --------------------------------------------------- */

#define IOC_DESCEX_NUMDTBIO_SHIFT	12U
#define IOC_DESCEX_NUMDTBIO_MASK	0x0000F000U
#define IOC_DESCEX_NUMHDIO_SHIFT	7U
#define IOC_DESCEX_NUMHDIO_MASK		0x00000F80U
#define IOC_DESCEX_HDIO			BIT6
#define IOC_DESCEX_NUMDIO_SHIFT		0U
#define IOC_DESCEX_NUMDIO_MASK		0x0000003FU

/* --- IOC_IOC(n) pin configuration fields --------------------------------- */

/** Input hysteresis enable */
#define IOC_HYSTEN			BIT30
/** Digital input buffer enable */
#define IOC_INPEN			BIT29

/** I/O mode (normal, inverted, open-drain, open-source) */
#define IOC_IOMODE_SHIFT		24U
#define IOC_IOMODE_MASK			0x07000000U
#define IOC_IOMODE_NORMAL		0x00000000U
#define IOC_IOMODE_INVERTED		0x01000000U
#define IOC_IOMODE_OPEND		0x02000000U
#define IOC_IOMODE_OPEND_INV		0x03000000U
#define IOC_IOMODE_OPENS		0x04000000U
#define IOC_IOMODE_OPENS_INV		0x05000000U

/** Shutdown wakeup pad level configuration */
#define IOC_WUCFGSD_SHIFT		20U
#define IOC_WUCFGSD_MASK		0x00300000U
#define IOC_WUCFGSD_DIS			0x00000000U
#define IOC_WUCFGSD_WAKE_LOW		0x00200000U
#define IOC_WUCFGSD_WAKE_HIGH		0x00300000U

/** Standby wakeup enable (requires EDGEDET enabled) */
#define IOC_WUENSB			BIT18

/** Edge detection configuration */
#define IOC_EDGEDET_SHIFT		16U
#define IOC_EDGEDET_MASK		0x00030000U
#define IOC_EDGEDET_DIS			0x00000000U
#define IOC_EDGEDET_NEG			0x00010000U
#define IOC_EDGEDET_POS			0x00020000U
#define IOC_EDGEDET_BOTH		0x00030000U

/** Internal pull resistor control */
#define IOC_PULLCTL_SHIFT		13U
#define IOC_PULLCTL_MASK		0x00006000U
#define IOC_PULLCTL_DIS			0x00000000U
#define IOC_PULLCTL_DOWN		0x00002000U
#define IOC_PULLCTL_UP			0x00004000U

/** Reduced slew rate enable (high-drive pins: DIO12, 16..19, 24) */
#define IOC_SLEWRED			BIT12

/** Output drive current (high-drive pins: DIO12, 16..19, 24) */
#define IOC_IOCURR_SHIFT		10U
#define IOC_IOCURR_MASK			0x00000C00U
#define IOC_IOCURR_2MA			0x00000000U
#define IOC_IOCURR_4MA			0x00000400U
#define IOC_IOCURR_8MA			0x00000800U

/** Drive strength mode (high-drive pins: DIO12, 16..19, 24) */
#define IOC_IOSTR_SHIFT			8U
#define IOC_IOSTR_MASK			0x00000300U
#define IOC_IOSTR_AUTO			0x00000000U
#define IOC_IOSTR_MIN			0x00000100U
#define IOC_IOSTR_MEDIUM		0x00000200U
#define IOC_IOSTR_MAX			0x00000300U

/** Pin peripheral mux selection */
#define IOC_PORTCFG_SHIFT		0U
#define IOC_PORTCFG_MASK		0x00000007U
/** Base (GPIO) function */
#define IOC_PORTCFG_BASE		0x00000000U
/** Peripheral function 1 */
#define IOC_PORTCFG_PFUNC1		0x00000001U
/** Peripheral function 2 */
#define IOC_PORTCFG_PFUNC2		0x00000002U
/** Peripheral function 3 */
#define IOC_PORTCFG_PFUNC3		0x00000003U
/** Peripheral function 4 */
#define IOC_PORTCFG_PFUNC4		0x00000004U
/** Peripheral function 5 */
#define IOC_PORTCFG_PFUNC5		0x00000005U
/** Analog function */
#define IOC_PORTCFG_ANA			0x00000006U
/** Digital Test Bus function */
#define IOC_PORTCFG_DTB			0x00000007U

/** Bitmask of all IOC pin configuration bits (excluding PORTCFG mux) */
#define IOC_CONFIG_ALL_MASK		(IOC_HYSTEN | IOC_INPEN | \
					 IOC_IOMODE_MASK | IOC_WUCFGSD_MASK | \
					 IOC_WUENSB | IOC_EDGEDET_MASK | \
					 IOC_PULLCTL_MASK | IOC_SLEWRED | \
					 IOC_IOCURR_MASK | IOC_IOSTR_MASK)

/* --- IOC_DTBCFG / IOC_EVTCFG / IOC_TEST / IOC_DTBSTAT fields ------------- */

#define IOC_DTBCFG_DTB0DIV		BIT23
#define IOC_DTBCFG_PADSEL_SHIFT		16U
#define IOC_DTBCFG_PADSEL_MASK		0x00070000U
#define IOC_DTBCFG_ULLSEL_SHIFT		8U
#define IOC_DTBCFG_ULLSEL_MASK		0x00001F00U
#define IOC_DTBCFG_SVTSEL_SHIFT		0U
#define IOC_DTBCFG_SVTSEL_MASK		0x0000001FU

/** AON edge-detect event flag (cleared by writing 0) */
#define IOC_EVTCFG_EVTIFG		BIT8
/** Enable publishing IOC edge event on AON event fabric */
#define IOC_EVTCFG_EVTEN		BIT7
/** DIO pin index selected for AON event generation */
#define IOC_EVTCFG_DIOSEL_SHIFT		0U
#define IOC_EVTCFG_DIOSEL_MASK		0x0000003FU

/** Route DBGSS SWDIO onto DIO12 */
#define IOC_TEST_SEL			BIT0

#define IOC_DTBSTAT_VAL_SHIFT		0U
#define IOC_DTBSTAT_VAL_MASK		0x0000FFFFU

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

uint32_t ioc_get_dio_count(void);

void ioc_configure_pin(uint8_t dio, uint32_t config, uint32_t portcfg);
void ioc_reset_pin(uint8_t dio);
void ioc_set_pin_config(uint8_t dio, uint32_t config);
uint32_t ioc_get_pin_config(uint8_t dio);
void ioc_set_pin_mux(uint8_t dio, uint32_t portcfg);
uint32_t ioc_get_pin_mux(uint8_t dio);

void ioc_set_pin_pull(uint8_t dio, uint32_t pull);
void ioc_set_pin_edge_detect(uint8_t dio, uint32_t edge);
void ioc_set_pin_input_enable(uint8_t dio, bool enable);
void ioc_set_pin_hysteresis(uint8_t dio, bool enable);
void ioc_set_pin_standby_wakeup(uint8_t dio, bool enable);
void ioc_set_pin_shutdown_wakeup(uint8_t dio, uint32_t wucfg);

void ioc_configure_aon_event(uint8_t dio, bool enable);
bool ioc_get_aon_event_flag(void);
void ioc_clear_aon_event_flag(void);

END_DECLS

#endif

/**@}*/
