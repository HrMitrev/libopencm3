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

/** Module Description Register */
#define PMCTL_DESC			MMIO32(PMCTL_BASE + 0x000U)
/** Extended Description Register */
#define PMCTL_DESCEX			MMIO32(PMCTL_BASE + 0x004U)
/** Shutdown Trigger Register */
#define PMCTL_SHTDWN			MMIO32(PMCTL_BASE + 0x008U)
/** Sleep Control Register (I/O pad sleep latch control) */
#define PMCTL_SLPCTL			MMIO32(PMCTL_BASE + 0x00CU)
/** Wakeup Status Register */
#define PMCTL_WUSTA			MMIO32(PMCTL_BASE + 0x010U)
/** VDDR Voltage Regulator Control Register */
#define PMCTL_VDDRCTL			MMIO32(PMCTL_BASE + 0x014U)
/** Internal System Flags Set Register */
#define PMCTL_SYSFSET			MMIO32(PMCTL_BASE + 0x020U)
/** Internal System Flags Clear Register */
#define PMCTL_SYSFCLR			MMIO32(PMCTL_BASE + 0x024U)
/** Internal System Flags Status Register */
#define PMCTL_SYSFSTA			MMIO32(PMCTL_BASE + 0x028U)
/** Reset Control Register */
#define PMCTL_RSTCTL			MMIO32(PMCTL_BASE + 0x02CU)
/** Reset Status Register */
#define PMCTL_RSTSTA			MMIO32(PMCTL_BASE + 0x030U)
/** Boot Status Register */
#define PMCTL_BOOTSTA			MMIO32(PMCTL_BASE + 0x034U)
/** Always-On Persistent Flag Status Register 1 (18 bits) */
#define PMCTL_AONRSTA1			MMIO32(PMCTL_BASE + 0x03CU)
/** Always-On Persistent Flag Set Register 1 */
#define PMCTL_AONRSET1			MMIO32(PMCTL_BASE + 0x040U)
/** Always-On Persistent Flag Clear Register 1 */
#define PMCTL_AONRCLR1			MMIO32(PMCTL_BASE + 0x044U)
/** Internal ETPP Register */
#define PMCTL_ETPP			MMIO32(PMCTL_BASE + 0x064U)
/** Internal Retention Configuration Register n (n = 0..7) */
#define PMCTL_RETCFG(n)			MMIO32(PMCTL_BASE + 0x07CU + \
					       ((n) * 4U))
#define PMCTL_RETCFG0			MMIO32(PMCTL_BASE + 0x07CU)
#define PMCTL_RETCFG1			MMIO32(PMCTL_BASE + 0x080U)
#define PMCTL_RETCFG2			MMIO32(PMCTL_BASE + 0x084U)
#define PMCTL_RETCFG3			MMIO32(PMCTL_BASE + 0x088U)
#define PMCTL_RETCFG4			MMIO32(PMCTL_BASE + 0x08CU)
#define PMCTL_RETCFG5			MMIO32(PMCTL_BASE + 0x090U)
#define PMCTL_RETCFG6			MMIO32(PMCTL_BASE + 0x094U)
#define PMCTL_RETCFG7			MMIO32(PMCTL_BASE + 0x098U)

/* --- PMCTL_DESC fields --------------------------------------------------- */

#define PMCTL_DESC_MODID_SHIFT		16U
#define PMCTL_DESC_MODID_MASK		0xFFFF0000U
#define PMCTL_DESC_STDIPOFF_SHIFT	12U
#define PMCTL_DESC_STDIPOFF_MASK	0x0000F000U
#define PMCTL_DESC_INSTIDX_SHIFT	8U
#define PMCTL_DESC_INSTIDX_MASK		0x00000F00U
#define PMCTL_DESC_MAJREV_SHIFT		4U
#define PMCTL_DESC_MAJREV_MASK		0x000000F0U
#define PMCTL_DESC_MINREV_SHIFT		0U
#define PMCTL_DESC_MINREV_MASK		0x0000000FU

/* --- PMCTL_DESCEX fields ------------------------------------------------- */

/** System flash size level field */
#define PMCTL_DESCEX_FLASHSZ_SHIFT	30U
#define PMCTL_DESCEX_FLASHSZ_MASK	0xC0000000U
#define PMCTL_DESCEX_FLASHSZ_SZ0	0x00000000U
#define PMCTL_DESCEX_FLASHSZ_SZ1	0x40000000U
#define PMCTL_DESCEX_FLASHSZ_SZ2	0x80000000U
#define PMCTL_DESCEX_FLASHSZ_SZ3	0xC0000000U

/** System SRAM size level field */
#define PMCTL_DESCEX_SRAMSZ_SHIFT	28U
#define PMCTL_DESCEX_SRAMSZ_MASK	0x30000000U
#define PMCTL_DESCEX_SRAMSZ_SZ0		0x00000000U
#define PMCTL_DESCEX_SRAMSZ_SZ1		0x10000000U
#define PMCTL_DESCEX_SRAMSZ_SZ2		0x20000000U
#define PMCTL_DESCEX_SRAMSZ_SZ3		0x30000000U

/** Thermal shutdown (TSD) IP availability */
#define PMCTL_DESCEX_TSD		BIT27
/** Low-power comparator (LPCMP) IP availability */
#define PMCTL_DESCEX_LPCMP		BIT26

/* --- PMCTL_SHTDWN fields ------------------------------------------------- */

/** Shutdown key field */
#define PMCTL_SHTDWN_KEY_SHIFT		0U
#define PMCTL_SHTDWN_KEY_MASK		0x0000FFFFU
/** Valid key value that triggers SHUTDOWN mode */
#define PMCTL_SHTDWN_KEY_VALID		0x0000A5A5U

/* --- PMCTL_SLPCTL fields ------------------------------------------------- */

/** I/O pad sleep mode control (1 = disabled/released, 0 = latched/enabled) */
#define PMCTL_SLPCTL_SLPN		BIT0
#define PMCTL_SLPCTL_SLPN_EN		0x00000000U
#define PMCTL_SLPCTL_SLPN_DIS		BIT0

/* --- PMCTL_WUSTA fields -------------------------------------------------- */

/** Device wakeup source field */
#define PMCTL_WUSTA_SRC_SHIFT		0U
#define PMCTL_WUSTA_SRC_MASK		0x00000003U
/** Wakeup from system reset or SHUTDOWN mode */
#define PMCTL_WUSTA_SRC_RST_SHTDWN	0x00000001U
/** Wakeup from STANDBY mode */
#define PMCTL_WUSTA_SRC_STBY		0x00000002U

/* --- PMCTL_VDDRCTL fields ------------------------------------------------ */

/** VDDR regulation mode in STANDBY (0 = duty-cycled, 1 = continuous/pseudo) */
#define PMCTL_VDDRCTL_STBY		BIT1
#define PMCTL_VDDRCTL_STBY_NORMAL	0x00000000U
#define PMCTL_VDDRCTL_STBY_PSEUDO	BIT1

/** VDDR regulator selection (0 = GLDO, 1 = DCDC) */
#define PMCTL_VDDRCTL_SELECT		BIT0
#define PMCTL_VDDRCTL_SELECT_GLDO	0x00000000U
#define PMCTL_VDDRCTL_SELECT_DCDC	BIT0

/** @defgroup pmctl_vddr_reg PMCTL VDDR voltage regulator options
 * @{*/
/** GLDO voltage regulator */
#define PMCTL_VOLTAGE_REGULATOR_GLDO	PMCTL_VDDRCTL_SELECT_GLDO
/** DCDC voltage regulator */
#define PMCTL_VOLTAGE_REGULATOR_DCDC	PMCTL_VDDRCTL_SELECT_DCDC
/**@}*/

/* --- PMCTL_SYSFSET / SYSFCLR / SYSFSTA fields ---------------------------- */

#define PMCTL_SYSF_FLAG2		BIT2
#define PMCTL_SYSF_FLAG1		BIT1
#define PMCTL_SYSF_FLAG0		BIT0
#define PMCTL_SYSF_MASK			0x00000007U

/* --- PMCTL_RSTCTL fields ------------------------------------------------- */

/** Arm LF clock loss system reset */
#define PMCTL_RSTCTL_LFLOSS		BIT2
/** Enable thermal shutdown (TSD) comparator reset */
#define PMCTL_RSTCTL_TSDEN		BIT1
/** Trigger immediate software system reset */
#define PMCTL_RSTCTL_SYSRST		BIT0

/* --- PMCTL_RSTSTA fields ------------------------------------------------- */

/** Wakeup from SHUTDOWN flag (cleared when SLPCTL.SLPN is set) */
#define PMCTL_RSTSTA_SDDET		BIT17
/** Wakeup from SHUTDOWN triggered by I/O event (cleared with SLPCTL.SLPN) */
#define PMCTL_RSTSTA_IOWUSD		BIT16

/** System reset sub-source field (valid when RESETSRC == SYSRESET) */
#define PMCTL_RSTSTA_SYSSRC_SHIFT	4U
#define PMCTL_RSTSTA_SYSSRC_MASK	0x000000F0U
#define PMCTL_RSTSTA_SYSSRC_LFLOSSEV	0x00000000U
#define PMCTL_RSTSTA_SYSSRC_CPURSTEV	0x00000010U
#define PMCTL_RSTSTA_SYSSRC_LOCKUPEV	0x00000020U
#define PMCTL_RSTSTA_SYSSRC_WDTEV	0x00000030U
#define PMCTL_RSTSTA_SYSSRC_SYSRSTEV	0x00000040U
#define PMCTL_RSTSTA_SYSSRC_SWDRSTEV	0x00000050U
#define PMCTL_RSTSTA_SYSSRC_AFSMEV	0x00000060U
#define PMCTL_RSTSTA_SYSSRC_AERREV	0x000000E0U
#define PMCTL_RSTSTA_SYSSRC_DERREV	0x000000F0U

/** Thermal shutdown event flag (valid when RESETSRC == PINRESET) */
#define PMCTL_RSTSTA_TSDEV		BIT3

/** Root cause of last system reset */
#define PMCTL_RSTSTA_RESETSRC_SHIFT	0U
#define PMCTL_RSTSTA_RESETSRC_MASK	0x00000007U
#define PMCTL_RSTSTA_RESETSRC_PWRON	0x00000000U
#define PMCTL_RSTSTA_RESETSRC_PINRESET	0x00000001U
#define PMCTL_RSTSTA_RESETSRC_VDDSLOSS	0x00000002U
#define PMCTL_RSTSTA_RESETSRC_VDDRLOSS	0x00000004U
#define PMCTL_RSTSTA_RESETSRC_SYSRESET	0x00000006U

/** @defgroup pmctl_reset_reasons PMCTL decoded reset reason values
 * @{*/
/** Wakeup from SHUTDOWN due to an I/O event */
#define PMCTL_RESET_SHUTDOWN_IO		(PMCTL_RSTSTA_SDDET | \
					 PMCTL_RSTSTA_IOWUSD)
/** Wakeup from SHUTDOWN due to an SWD event */
#define PMCTL_RESET_SHUTDOWN_SWD	PMCTL_RSTSTA_SDDET
/** Watchdog timeout reset */
#define PMCTL_RESET_WATCHDOG		(PMCTL_RSTSTA_SYSSRC_WDTEV | \
					 PMCTL_RSTSTA_RESETSRC_SYSRESET)
/** Software system reset (PMCTL_RSTCTL.SYSRST) */
#define PMCTL_RESET_SYSTEM		(PMCTL_RSTSTA_SYSSRC_SYSRSTEV | \
					 PMCTL_RSTSTA_RESETSRC_SYSRESET)
/** CPU reset event */
#define PMCTL_RESET_CPU			(PMCTL_RSTSTA_SYSSRC_CPURSTEV | \
					 PMCTL_RSTSTA_RESETSRC_SYSRESET)
/** CPU lockup reset */
#define PMCTL_RESET_LOCKUP		(PMCTL_RSTSTA_SYSSRC_LOCKUPEV | \
					 PMCTL_RSTSTA_RESETSRC_SYSRESET)
/** Analog FSM timeout reset */
#define PMCTL_RESET_ANALOG_FSM_TIMEOUT	(PMCTL_RSTSTA_SYSSRC_AFSMEV | \
					 PMCTL_RSTSTA_RESETSRC_SYSRESET)
/** Analog error reset */
#define PMCTL_RESET_ANALOG_ERROR	(PMCTL_RSTSTA_SYSSRC_AERREV | \
					 PMCTL_RSTSTA_RESETSRC_SYSRESET)
/** Digital error reset */
#define PMCTL_RESET_DIGITAL_ERROR	(PMCTL_RSTSTA_SYSSRC_DERREV | \
					 PMCTL_RSTSTA_RESETSRC_SYSRESET)
/** Serial Wire Debug reset */
#define PMCTL_RESET_SWD			(PMCTL_RSTSTA_SYSSRC_SWDRSTEV | \
					 PMCTL_RSTSTA_RESETSRC_SYSRESET)
/** LF clock loss reset */
#define PMCTL_RESET_LFXT		(PMCTL_RSTSTA_SYSSRC_LFLOSSEV | \
					 PMCTL_RSTSTA_RESETSRC_SYSRESET)
/** Thermal shutdown reset */
#define PMCTL_RESET_TSD			(PMCTL_RSTSTA_TSDEV | \
					 PMCTL_RSTSTA_RESETSRC_PINRESET)
/** VDDR brownout reset */
#define PMCTL_RESET_VDDR		PMCTL_RSTSTA_RESETSRC_VDDRLOSS
/** VDDS brownout reset */
#define PMCTL_RESET_VDDS		PMCTL_RSTSTA_RESETSRC_VDDSLOSS
/** External reset pin */
#define PMCTL_RESET_PIN			PMCTL_RSTSTA_RESETSRC_PINRESET
/** Power-on reset */
#define PMCTL_RESET_POR			PMCTL_RSTSTA_RESETSRC_PWRON
/**@}*/

/* --- PMCTL_BOOTSTA fields ------------------------------------------------ */

#define PMCTL_BOOTSTA_FLAG_SHIFT			0U
#define PMCTL_BOOTSTA_FLAG_MASK				0x000000FFU
#define PMCTL_BOOTSTA_FLAG_BOOT_RESET			0x00U
#define PMCTL_BOOTSTA_FLAG_BOOT_COLD_BOOT		0x01U
#define PMCTL_BOOTSTA_FLAG_BOOT_SRAM_REP_DONE		0x02U
#define PMCTL_BOOTSTA_FLAG_BOOT_GENERAL_TRIMS		0x03U
#define PMCTL_BOOTSTA_FLAG_BOOT_ENTERED_SACI		0x20U
#define PMCTL_BOOTSTA_FLAG_BOOT_WAIT_SWD_DISCONNECT	0x36U
#define PMCTL_BOOTSTA_FLAG_BOOT_EXITED_SACI		0x37U
#define PMCTL_BOOTSTA_FLAG_BOOT_WAITLOOP_DBGPROBE	0x38U
#define PMCTL_BOOTSTA_FLAG_BOOT_FAIL_SRAM_REPAIR	0x3EU
#define PMCTL_BOOTSTA_FLAG_BOOT_FAULT_HANDLER		0x3FU
#define PMCTL_BOOTSTA_FLAG_MODE_BLDR			0x80U
#define PMCTL_BOOTSTA_FLAG_BLDR_WAITLOOP_DBGPROBE	0x81U
#define PMCTL_BOOTSTA_FLAG_BLDR_STARTED			0xBAU
#define PMCTL_BOOTSTA_FLAG_BLDR_CMD_IDLE		0xBBU
#define PMCTL_BOOTSTA_FLAG_BLDR_CMD_PROCESSING		0xBCU
#define PMCTL_BOOTSTA_FLAG_BLDR_FAIL_EXECUTION_CONTEXT	0xBDU
#define PMCTL_BOOTSTA_FLAG_BLDR_FAIL_APPTRANSFER	0xBEU
#define PMCTL_BOOTSTA_FLAG_BLDR_FAULT_HANDLER		0xBFU
#define PMCTL_BOOTSTA_FLAG_MODE_APP			0xC0U
#define PMCTL_BOOTSTA_FLAG_APP_WAITLOOP_DBGPROBE	0xC1U
#define PMCTL_BOOTSTA_FLAG_APP_FAIL_NOAPP		0xFDU
#define PMCTL_BOOTSTA_FLAG_APP_FAIL_APPTRANSFER		0xFEU
#define PMCTL_BOOTSTA_FLAG_APP_FAULT_HANDLER		0xFFU

/* --- PMCTL_AONRSTA1 / AONRSET1 / AONRCLR1 fields ------------------------- */

/** Persistent 18-bit AON flag field */
#define PMCTL_AONR1_FLAG_SHIFT		0U
#define PMCTL_AONR1_FLAG_MASK		0x0003FFFFU

/* --- PMCTL_RETCFG0..2 fields --------------------------------------------- */

#define PMCTL_RETCFG0_VAL		BIT0
#define PMCTL_RETCFG1_VAL		BIT0
#define PMCTL_RETCFG2_VAL_SHIFT		0U
#define PMCTL_RETCFG2_VAL_MASK		0x00000007U

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

uint32_t pmctl_get_reset_reason(void);
void pmctl_reset_system(void) __attribute__((noreturn));
void pmctl_enable_lf_clock_loss_reset(void);
void pmctl_disable_lf_clock_loss_reset(void);
void pmctl_enable_thermal_shutdown(void);

void pmctl_enter_standby(void);
void pmctl_enter_standby_copylist(const uint32_t *copy_list);
void pmctl_enter_shutdown(void);
void pmctl_release_io_latches(void);
uint32_t pmctl_get_wakeup_source(void);

void pmctl_set_voltage_regulator(uint32_t regulator);
uint32_t pmctl_get_voltage_regulator(void);
void pmctl_set_standby_vddr_mode(uint32_t mode);

uint8_t pmctl_get_boot_status(void);
uint32_t pmctl_get_aon_flags(void);
void pmctl_set_aon_flags(uint32_t flags);
void pmctl_clear_aon_flags(uint32_t flags);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_PMCTL_H */
