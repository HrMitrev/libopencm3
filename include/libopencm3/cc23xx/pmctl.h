/** @defgroup pmctl_defines PMCTL Defines
 *
 * @brief <b>TI CC23xx Power Management Controller (PMCTL) Registers and API</b>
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

#ifndef LIBOPENCM3_CC23XX_PMCTL_H
#define LIBOPENCM3_CC23XX_PMCTL_H

#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- PMCTL registers ----------------------------------------------------- */

#define PMCTL_DESC                      MMIO32(PMCTL_BASE + 0x000U)
#define PMCTL_DESCEX                    MMIO32(PMCTL_BASE + 0x004U)
#define PMCTL_SHTDWN                    MMIO32(PMCTL_BASE + 0x008U)
#define PMCTL_SLPCTL                    MMIO32(PMCTL_BASE + 0x00CU)
#define PMCTL_WUSTA                     MMIO32(PMCTL_BASE + 0x010U)
#define PMCTL_VDDRCTL                   MMIO32(PMCTL_BASE + 0x014U)
#define PMCTL_SYSFSET                   MMIO32(PMCTL_BASE + 0x020U)
#define PMCTL_SYSFCLR                   MMIO32(PMCTL_BASE + 0x024U)
#define PMCTL_SYSFSTA                   MMIO32(PMCTL_BASE + 0x028U)
#define PMCTL_RSTCTL                    MMIO32(PMCTL_BASE + 0x02CU)
#define PMCTL_RSTSTA                    MMIO32(PMCTL_BASE + 0x030U)
#define PMCTL_BOOTSTA                   MMIO32(PMCTL_BASE + 0x034U)
#define PMCTL_AONRSTA1                  MMIO32(PMCTL_BASE + 0x03CU)
#define PMCTL_AONRSET1                  MMIO32(PMCTL_BASE + 0x040U)
#define PMCTL_AONRCLR1                  MMIO32(PMCTL_BASE + 0x044U)

/* --- PMCTL_VDDRCTL values ------------------------------------------------ */

#define PMCTL_VDDRCTL_STBY              BIT1
#define PMCTL_VDDRCTL_SELECT            BIT0
#define PMCTL_VDDRCTL_SELECT_GLDO       0x00000000U
#define PMCTL_VDDRCTL_SELECT_DCDC       BIT0

/* --- PMCTL_RSTCTL values ------------------------------------------------- */

#define PMCTL_RSTCTL_LFLOSS             BIT2
#define PMCTL_RSTCTL_TSDEN              BIT1
#define PMCTL_RSTCTL_SYSRST             BIT0

/* --- PMCTL_RSTSTA values ------------------------------------------------- */

#define PMCTL_RSTSTA_SDDET              BIT17
#define PMCTL_RSTSTA_IOWUSD             BIT16
#define PMCTL_RSTSTA_SYSSRC_SHIFT       4U
#define PMCTL_RSTSTA_SYSSRC_MASK        (0x0FU << PMCTL_RSTSTA_SYSSRC_SHIFT)
#define PMCTL_RSTSTA_SYSSRC_LFLOSSEV    (0x00U << PMCTL_RSTSTA_SYSSRC_SHIFT)
#define PMCTL_RSTSTA_SYSSRC_CPURSTEV    (0x01U << PMCTL_RSTSTA_SYSSRC_SHIFT)
#define PMCTL_RSTSTA_SYSSRC_LOCKUPEV    (0x02U << PMCTL_RSTSTA_SYSSRC_SHIFT)
#define PMCTL_RSTSTA_SYSSRC_WDTEV       (0x03U << PMCTL_RSTSTA_SYSSRC_SHIFT)
#define PMCTL_RSTSTA_SYSSRC_SYSRSTEV    (0x04U << PMCTL_RSTSTA_SYSSRC_SHIFT)
#define PMCTL_RSTSTA_SYSSRC_SWDRSTEV    (0x05U << PMCTL_RSTSTA_SYSSRC_SHIFT)
#define PMCTL_RSTSTA_SYSSRC_AFSMEV      (0x06U << PMCTL_RSTSTA_SYSSRC_SHIFT)
#define PMCTL_RSTSTA_SYSSRC_AERREV      (0x0EU << PMCTL_RSTSTA_SYSSRC_SHIFT)
#define PMCTL_RSTSTA_SYSSRC_DERREV      (0x0FU << PMCTL_RSTSTA_SYSSRC_SHIFT)
#define PMCTL_RSTSTA_TSDEV              BIT3
#define PMCTL_RSTSTA_RESETSRC_MASK      0x00000007U
#define PMCTL_RSTSTA_RESETSRC_PWRON     0x00000000U
#define PMCTL_RSTSTA_RESETSRC_PINRESET  0x00000001U
#define PMCTL_RSTSTA_RESETSRC_VDDSLOSS  0x00000002U
#define PMCTL_RSTSTA_RESETSRC_VDDRLOSS  0x00000004U
#define PMCTL_RSTSTA_RESETSRC_SYSRESET  0x00000006U

/* --- PMCTL_BOOTSTA values ------------------------------------------------ */

#define PMCTL_BOOTSTA_FLAG_MASK         0x000000FFU
#define PMCTL_BOOTSTA_MODE_BLDR         0x00000080U
#define PMCTL_BOOTSTA_MODE_APP          0x000000C0U

/* --- PMCTL_AONR* values -------------------------------------------------- */

#define PMCTL_AONR1_FLAG_MASK           0x0003FFFFU

BEGIN_DECLS

uint32_t pmctl_get_reset_reason(void);
void pmctl_reset_system(void) __attribute__((noreturn));
uint32_t pmctl_get_boot_status(void);
void pmctl_set_vddr_regulator(uint32_t regulator);
uint32_t pmctl_get_vddr_regulator(void);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_PMCTL_H */
