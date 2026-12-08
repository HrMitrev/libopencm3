/** @defgroup ioc_defines IOC Defines
 *
 * @brief <b>TI CC23xx I/O Controller (IOC) Registers and Pin Configuration</b>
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

#ifndef LIBOPENCM3_CC23XX_IOC_H
#define LIBOPENCM3_CC23XX_IOC_H

#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/** Number of DIO pins on CC2340R5 (DIO0..DIO25) */
#define IOC_PIN_COUNT                   26U

/* --- IOC registers ------------------------------------------------------- */

#define IOC_DESC                        MMIO32(IOC_BASE + 0x000U)
#define IOC_DESCEX                      MMIO32(IOC_BASE + 0x004U)
#define IOC_IOC(pin)                    MMIO32(IOC_BASE + 0x100U + ((pin) * 4U))
#define IOC_DTBCFG                      MMIO32(IOC_BASE + 0xC00U)
#define IOC_DTBOE                       MMIO32(IOC_BASE + 0xC04U)
#define IOC_EVTCFG                      MMIO32(IOC_BASE + 0xC08U)
#define IOC_DTBSTAT                     MMIO32(IOC_BASE + 0xC10U)

/* --- IOC_IOC(pin) fields ------------------------------------------------- */

/** Enable input hysteresis */
#define IOC_HYSTEN                      BIT30
/** Enable digital input buffer */
#define IOC_INPEN                       BIT29

/** @defgroup ioc_iomode IOC I/O Mode
 * @{*/
#define IOC_IOMODE_SHIFT                24U
#define IOC_IOMODE_MASK                 0x07U
#define IOC_IOMODE_NORMAL               (0U << IOC_IOMODE_SHIFT)
#define IOC_IOMODE_INVERTED             (1U << IOC_IOMODE_SHIFT)
#define IOC_IOMODE_OPEND                (2U << IOC_IOMODE_SHIFT)
#define IOC_IOMODE_OPEND_INV            (3U << IOC_IOMODE_SHIFT)
#define IOC_IOMODE_OPENS                (4U << IOC_IOMODE_SHIFT)
#define IOC_IOMODE_OPENS_INV            (5U << IOC_IOMODE_SHIFT)
/**@}*/

/** @defgroup ioc_wucfgsd IOC Shutdown Wakeup Configuration
 * @{*/
#define IOC_WUCFGSD_SHIFT               20U
#define IOC_WUCFGSD_MASK                0x03U
#define IOC_WUCFGSD_DIS                 (0U << IOC_WUCFGSD_SHIFT)
#define IOC_WUCFGSD_WAKE_LOW            (2U << IOC_WUCFGSD_SHIFT)
#define IOC_WUCFGSD_WAKE_HIGH           (3U << IOC_WUCFGSD_SHIFT)
/**@}*/

/** Enable wakeup from standby (effective only if EDGEDET is enabled) */
#define IOC_WUENSB                      BIT18

/** @defgroup ioc_edgedet IOC Edge Detection Configuration
 * @{*/
#define IOC_EDGEDET_SHIFT               16U
#define IOC_EDGEDET_MASK                0x03U
#define IOC_EDGEDET_DIS                 (0U << IOC_EDGEDET_SHIFT)
#define IOC_EDGEDET_NEG                 (1U << IOC_EDGEDET_SHIFT)
#define IOC_EDGEDET_POS                 (2U << IOC_EDGEDET_SHIFT)
#define IOC_EDGEDET_BOTH                (3U << IOC_EDGEDET_SHIFT)
/**@}*/

/** @defgroup ioc_pullctl IOC Pull Control
 * @{*/
#define IOC_PULLCTL_SHIFT               13U
#define IOC_PULLCTL_MASK                0x03U
#define IOC_PULLCTL_DIS                 (0U << IOC_PULLCTL_SHIFT)
#define IOC_PULLCTL_DOWN                (1U << IOC_PULLCTL_SHIFT)
#define IOC_PULLCTL_UP                  (2U << IOC_PULLCTL_SHIFT)
/**@}*/

/** @defgroup ioc_portcfg IOC Port Multiplexer Function
 * @{*/
#define IOC_PORTCFG_SHIFT               0U
#define IOC_PORTCFG_MASK                0x07U
#define IOC_PORTCFG_BASE                0U
#define IOC_PORTCFG_PFUNC1              1U
#define IOC_PORTCFG_PFUNC2              2U
#define IOC_PORTCFG_PFUNC3              3U
#define IOC_PORTCFG_PFUNC4              4U
#define IOC_PORTCFG_PFUNC5              5U
#define IOC_PORTCFG_ANA                 6U
#define IOC_PORTCFG_DTB                 7U
/**@}*/

BEGIN_DECLS

void ioc_set_config(uint32_t pin, uint32_t config, uint32_t portcfg);
uint32_t ioc_get_config(uint32_t pin);
void ioc_set_mux(uint32_t pin, uint32_t portcfg);
void ioc_reset_pin(uint32_t pin);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_IOC_H */
