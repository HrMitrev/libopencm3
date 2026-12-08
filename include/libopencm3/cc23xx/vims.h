/** @defgroup vims_defines VIMS Defines
 *
 * @brief <b>TI CC23xx Versatile Instruction Memory System (VIMS) Registers</b>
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

#ifndef LIBOPENCM3_CC23XX_VIMS_H
#define LIBOPENCM3_CC23XX_VIMS_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- VIMS registers ------------------------------------------------------ */

#define VIMS_DESC                       MMIO32(VIMS_BASE + 0x000U)
#define VIMS_DESCEX                     MMIO32(VIMS_BASE + 0x004U)
#define VIMS_FLWS1T                     MMIO32(VIMS_BASE + 0x008U)
#define VIMS_FLWS2T                     MMIO32(VIMS_BASE + 0x00CU)
#define VIMS_FLBLCK                     MMIO32(VIMS_BASE + 0x100U)
#define VIMS_CFG                        MMIO32(VIMS_BASE + 0x3FCU)
#define VIMS_WEPRA                      MMIO32(VIMS_BASE + 0x410U)
#define VIMS_WEPRB                      MMIO32(VIMS_BASE + 0x414U)
#define VIMS_WEPRAUX                    MMIO32(VIMS_BASE + 0x41CU)
#define VIMS_FLBSTAT                    MMIO32(VIMS_BASE + 0x420U)
#define VIMS_CCHCTRL                    MMIO32(VIMS_BASE + 0x424U)

/* --- VIMS_WEPRAUX values ------------------------------------------------- */

/** Engineering sector write/erase allow bit (sticky-0) */
#define VIMS_WEPRAUX_WEPREGR            BIT2
/** Trim/FCFG sector write/erase allow bit (sticky-0) */
#define VIMS_WEPRAUX_WEPRTRM            BIT1
/** Non-main/CCFG sector write/erase allow bit (sticky-0) */
#define VIMS_WEPRAUX_WEPRNMN            BIT0

/* --- VIMS_FLBSTAT values ------------------------------------------------- */

/** Sticky parity error on write/erase or read protection MMRs */
#define VIMS_FLBSTAT_PARERR             BIT3
/** Bank 0 busy */
#define VIMS_FLBSTAT_B0BSY              BIT2
/** Flash ready in 2T mode */
#define VIMS_FLBSTAT_B2TRDY             BIT1
/** Flash ready in 1T mode */
#define VIMS_FLBSTAT_B1TRDY             BIT0

/* --- VIMS_CCHCTRL values ------------------------------------------------- */

/** Micropredictor enable */
#define VIMS_CCHCTRL_CCHMPEN            BIT2
/** Prefetch enable */
#define VIMS_CCHCTRL_CCHPFEN            BIT1
/** Instruction cache enable */
#define VIMS_CCHCTRL_CCHEN              BIT0

/**@}*/

#endif /* LIBOPENCM3_CC23XX_VIMS_H */
