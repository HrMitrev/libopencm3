/** @defgroup evtull_defines EVTULL Defines
 *
 * @brief <b>TI CC23xx Ultra-Low-Leakage Event Fabric (EVTULL)
 * Registers and API</b>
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

#ifndef LIBOPENCM3_CC23XX_EVTULL_H
#define LIBOPENCM3_CC23XX_EVTULL_H

#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- EVTULL registers ---------------------------------------------------- */

/** Module Description Register */
#define EVTULL_DESC			MMIO32(EVTULL_BASE + 0x000U)
/** Extended Description Register */
#define EVTULL_DESCEX			MMIO32(EVTULL_BASE + 0x004U)
/** Digital Test Bus Control Register */
#define EVTULL_DTB			MMIO32(EVTULL_BASE + 0x064U)
/** Output Selection Register for CPU NMI Exception */
#define EVTULL_NMISEL			MMIO32(EVTULL_BASE + 0x400U)
/** Output Selection Register for RTC Capture (RTCCPT) */
#define EVTULL_RTCCPTSEL		MMIO32(EVTULL_BASE + 0x404U)
/** Standby Wakeup Mask Register */
#define EVTULL_WKUPMASK			MMIO32(EVTULL_BASE + 0x800U)

/* --- EVTULL_NMISEL / EVTULL_RTCCPTSEL fields ----------------------------- */

/** Publisher ID field mask (6-bit PUBID) */
#define EVTULL_PUBID_MASK		0x0000003FU

/** @defgroup evtull_publishers EVTULL AON event publisher IDs (PUBID)
 * @{*/
/** Always inactive (no event) */
#define EVTULL_PUB_NONE			0x00U
/** PMU combined interrupt (BATMON) */
#define EVTULL_PUB_AON_PMU_COMB		0x02U
/** CKMD combined interrupt */
#define EVTULL_PUB_AON_CKM_COMB		0x03U
/** AON RTC combined event */
#define EVTULL_PUB_AON_RTC_COMB		0x04U
/** DebugSS combined interrupt */
#define EVTULL_PUB_AON_DBG_COMB		0x05U
/** AON low-power comparator interrupt */
#define EVTULL_PUB_AON_LPMCMP_IRQ	0x06U
/** IOC synchronous combined event */
#define EVTULL_PUB_AON_IOC_COMB		0x07U
/**@}*/

/* --- EVTULL_WKUPMASK fields ---------------------------------------------- */

/** @defgroup evtull_wkupmask EVTULL standby wakeup mask flags
 * @{*/
/** Wakeup enable for PMU combined interrupt (BATMON) */
#define EVTULL_WKUPMASK_AON_PMU_COMB	BIT2
/** Wakeup enable for CKMD combined interrupt */
#define EVTULL_WKUPMASK_AON_CKM_COMB	BIT3
/** Wakeup enable for AON RTC combined event */
#define EVTULL_WKUPMASK_AON_RTC_COMB	BIT4
/** Wakeup enable for DebugSS combined interrupt */
#define EVTULL_WKUPMASK_AON_DBG_COMB	BIT5
/** Wakeup enable for AON low-power comparator interrupt */
#define EVTULL_WKUPMASK_AON_LPMCMP_IRQ	BIT6
/** Wakeup enable for IOC synchronous combined event */
#define EVTULL_WKUPMASK_AON_IOC_COMB	BIT7
/** All valid EVTULL wakeup mask bits */
#define EVTULL_WKUPMASK_ALL		0x000000FCU
/**@}*/

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void evtull_set_nmi_source(uint32_t pub_id);
uint32_t evtull_get_nmi_source(void);
void evtull_set_rtc_capture_source(uint32_t pub_id);
uint32_t evtull_get_rtc_capture_source(void);
void evtull_set_wakeup_mask(uint32_t mask);
void evtull_enable_wakeup(uint32_t mask);
void evtull_disable_wakeup(uint32_t mask);
uint32_t evtull_get_wakeup_mask(void);
void evtull_sync(void);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_EVTULL_H */
