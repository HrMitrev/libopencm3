/** @defgroup ckmd_defines CKMD Defines
 *
 * @brief <b>TI CC23xx Clock Management Domain (CKMD) and Watchdog Registers</b>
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

#ifndef LIBOPENCM3_CC23XX_CKMD_H
#define LIBOPENCM3_CC23XX_CKMD_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- CKMD registers ------------------------------------------------------ */

#define CKMD_DESC                       MMIO32(CKMD_BASE + 0x000U)
#define CKMD_IMASK                      MMIO32(CKMD_BASE + 0x044U)
#define CKMD_RIS                        MMIO32(CKMD_BASE + 0x048U)
#define CKMD_MIS                        MMIO32(CKMD_BASE + 0x04CU)
#define CKMD_ISET                       MMIO32(CKMD_BASE + 0x050U)
#define CKMD_ICLR                       MMIO32(CKMD_BASE + 0x054U)
#define CKMD_IMSET                      MMIO32(CKMD_BASE + 0x058U)
#define CKMD_IMCLR                      MMIO32(CKMD_BASE + 0x05CU)
#define CKMD_HFOSCCTL                   MMIO32(CKMD_BASE + 0x080U)
#define CKMD_HFXTCTL                    MMIO32(CKMD_BASE + 0x084U)
#define CKMD_LFOSCCTL                   MMIO32(CKMD_BASE + 0x08CU)
#define CKMD_LFXTCTL                    MMIO32(CKMD_BASE + 0x090U)
#define CKMD_LFCLKSEL                   MMIO32(CKMD_BASE + 0x0C0U)
#define CKMD_LFCLKSTAT                  MMIO32(CKMD_BASE + 0x0E0U)
#define CKMD_HFXTSTAT                   MMIO32(CKMD_BASE + 0x0E4U)
#define CKMD_HFXTINIT                   MMIO32(CKMD_BASE + 0x118U)
#define CKMD_HFXTTARG                   MMIO32(CKMD_BASE + 0x11CU)
#define CKMD_HFXTDYN                    MMIO32(CKMD_BASE + 0x120U)
#define CKMD_WDTCNT                     MMIO32(CKMD_BASE + 0x300U)
#define CKMD_WDTTEST                    MMIO32(CKMD_BASE + 0x304U)
#define CKMD_WDTLOCK                    MMIO32(CKMD_BASE + 0x308U)

/* --- CKMD_HFXTINIT field shifts and masks -------------------------------- */

#define CKMD_HFXTINIT_AMPTHR_SHIFT      23U
#define CKMD_HFXTINIT_AMPTHR_MASK       (0x7FU << CKMD_HFXTINIT_AMPTHR_SHIFT)
#define CKMD_HFXTINIT_IDAC_SHIFT        16U
#define CKMD_HFXTINIT_IDAC_MASK         (0x7FU << CKMD_HFXTINIT_IDAC_SHIFT)
#define CKMD_HFXTINIT_IREF_SHIFT        12U
#define CKMD_HFXTINIT_IREF_MASK         (0x0FU << CKMD_HFXTINIT_IREF_SHIFT)
#define CKMD_HFXTINIT_Q2CAP_SHIFT       6U
#define CKMD_HFXTINIT_Q2CAP_MASK        (0x3FU << CKMD_HFXTINIT_Q2CAP_SHIFT)
#define CKMD_HFXTINIT_Q1CAP_SHIFT       0U
#define CKMD_HFXTINIT_Q1CAP_MASK        (0x3FU << CKMD_HFXTINIT_Q1CAP_SHIFT)

/* --- CKMD_HFXTTARG field shifts and masks -------------------------------- */

#define CKMD_HFXTTARG_AMPHYST_SHIFT     30U
#define CKMD_HFXTTARG_AMPHYST_MASK      (0x03U << CKMD_HFXTTARG_AMPHYST_SHIFT)
#define CKMD_HFXTTARG_AMPTHR_SHIFT      23U
#define CKMD_HFXTTARG_AMPTHR_MASK       (0x7FU << CKMD_HFXTTARG_AMPTHR_SHIFT)
#define CKMD_HFXTTARG_IDAC_SHIFT        16U
#define CKMD_HFXTTARG_IDAC_MASK         (0x7FU << CKMD_HFXTTARG_IDAC_SHIFT)
#define CKMD_HFXTTARG_IREF_SHIFT        12U
#define CKMD_HFXTTARG_IREF_MASK         (0x0FU << CKMD_HFXTTARG_IREF_SHIFT)
#define CKMD_HFXTTARG_Q2CAP_SHIFT       6U
#define CKMD_HFXTTARG_Q2CAP_MASK        (0x3FU << CKMD_HFXTTARG_Q2CAP_SHIFT)
#define CKMD_HFXTTARG_Q1CAP_SHIFT       0U
#define CKMD_HFXTTARG_Q1CAP_MASK        (0x3FU << CKMD_HFXTTARG_Q1CAP_SHIFT)

/* --- CKMD Watchdog values ------------------------------------------------ */

#define CKMD_WDTTEST_STALLEN            BIT0
#define CKMD_WDTLOCK_UNLOCK_KEY         0x1ACCE551U

BEGIN_DECLS

void ckmd_wdt_unlock(void);
void ckmd_wdt_lock(void);
uint32_t ckmd_wdt_get_counter(void);
void ckmd_wdt_set_counter(uint32_t ticks);
void ckmd_wdt_set_debug_stall(bool stall_on_halt);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_CKMD_H */
