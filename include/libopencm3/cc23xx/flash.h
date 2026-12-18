/** @defgroup flash_defines FLASH Defines
 *
 * @brief <b>TI CC23xx Flash Controller Registers and ROM HAPI Flash API</b>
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

#ifndef LIBOPENCM3_CC23XX_FLASH_H
#define LIBOPENCM3_CC23XX_FLASH_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/* --- Flash geometry and HAPI status codes -------------------------------- */

/** Main flash sector size in bytes on CC23xx (2 KiB) */
#define FLASH_SECTOR_SIZE			0x00000800U
/** Native flash programming word size in bytes (128-bit) */
#define FLASH_WORD_SIZE				16U

/** @defgroup flash_status Flash HAPI / FSM status codes
 * @{*/
/** Operation completed successfully */
#define FLASH_STATUS_SUCCESS			0x00000000U
/** Flash state machine is busy */
#define FLASH_STATUS_FSM_BUSY			0x00000001U
/** Flash state machine is ready */
#define FLASH_STATUS_FSM_READY			0x00000002U
/** Invalid data buffer length or parameter */
#define FLASH_STATUS_INCORRECT_DATABUFFER_LENGTH 0x00000003U
/** Flash program/erase state machine error */
#define FLASH_STATUS_FSM_ERROR			0x00000004U
/** Address range or alignment error */
#define FLASH_STATUS_ADDRESS_ERROR		0x00000005U
/** Invalid ROM HAPI flash key */
#define FLASH_STATUS_INVALID_KEY		0x00000010U
/**@}*/

/* --- Flash controller registers (FLASH_CTRL_BASE) ------------------------ */

/** Interrupt Mask Register */
#define FLASH_IMASK			MMIO32(FLASH_CTRL_BASE + 0x028U)
/** Raw Interrupt Status Register */
#define FLASH_RIS			MMIO32(FLASH_CTRL_BASE + 0x030U)
/** Masked Interrupt Status Register */
#define FLASH_MIS			MMIO32(FLASH_CTRL_BASE + 0x038U)
/** Interrupt Set Register */
#define FLASH_ISET			MMIO32(FLASH_CTRL_BASE + 0x040U)
/** Interrupt Clear Register */
#define FLASH_ICLR			MMIO32(FLASH_CTRL_BASE + 0x048U)
/** Module Description Register */
#define FLASH_DESC			MMIO32(FLASH_CTRL_BASE + 0x0FCU)

/** Command Execute Register */
#define FLASH_CMDEXEC			MMIO32(FLASH_CTRL_BASE + 0x100U)
/** Command Type Register */
#define FLASH_CMDTYPE			MMIO32(FLASH_CTRL_BASE + 0x104U)
/** Command Control Register */
#define FLASH_CMDCTL			MMIO32(FLASH_CTRL_BASE + 0x108U)
/** Command Address Register */
#define FLASH_CMDADDR			MMIO32(FLASH_CTRL_BASE + 0x120U)
/** Command Byte Enable Register */
#define FLASH_CMDBYTEN			MMIO32(FLASH_CTRL_BASE + 0x124U)
/** Command Data Registers 0..3 (128-bit flash word) */
#define FLASH_CMDDATA0			MMIO32(FLASH_CTRL_BASE + 0x130U)
#define FLASH_CMDDATA1			MMIO32(FLASH_CTRL_BASE + 0x134U)
#define FLASH_CMDDATA2			MMIO32(FLASH_CTRL_BASE + 0x138U)
#define FLASH_CMDDATA3			MMIO32(FLASH_CTRL_BASE + 0x13CU)

/** Command Write/Erase Protection Register A (sectors 0..31, 1 sector/bit) */
#define FLASH_CMDWEPROTA		MMIO32(FLASH_CTRL_BASE + 0x1D0U)
/** Command Write/Erase Protection Register B (sectors 32..255, 8/bit) */
#define FLASH_CMDWEPROTB		MMIO32(FLASH_CTRL_BASE + 0x1D4U)
/** Command Write/Erase Protection Non-Main Region Register */
#define FLASH_CMDWEPROTNM		MMIO32(FLASH_CTRL_BASE + 0x210U)
/** Command Write/Erase Protection Trim Region Register */
#define FLASH_CMDWEPROTTR		MMIO32(FLASH_CTRL_BASE + 0x214U)
/** Command Write/Erase Protection Engineering Region Register */
#define FLASH_CMDWEPROTEN		MMIO32(FLASH_CTRL_BASE + 0x218U)

/** Command Configuration Register (verify wait states) */
#define FLASH_CFGCMD			MMIO32(FLASH_CTRL_BASE + 0x3B0U)
/** Pulse Counter Configuration Register */
#define FLASH_CFGPCNT			MMIO32(FLASH_CTRL_BASE + 0x3B4U)

/** Command Status Register */
#define FLASH_STATCMD			MMIO32(FLASH_CTRL_BASE + 0x3D0U)
/** Status Address Register */
#define FLASH_STATADDR			MMIO32(FLASH_CTRL_BASE + 0x3D4U)
/** Status Pulse Count Register */
#define FLASH_STATPCNT			MMIO32(FLASH_CTRL_BASE + 0x3D8U)
/** Mode Status Register */
#define FLASH_STATMODE			MMIO32(FLASH_CTRL_BASE + 0x3DCU)

/** Global Information Registers 0..2 */
#define FLASH_GBLINFO0			MMIO32(FLASH_CTRL_BASE + 0x3F0U)
#define FLASH_GBLINFO1			MMIO32(FLASH_CTRL_BASE + 0x3F4U)
#define FLASH_GBLINFO2			MMIO32(FLASH_CTRL_BASE + 0x3F8U)

/** Bank 0 Information Registers 0..1 */
#define FLASH_BANK0INFO0		MMIO32(FLASH_CTRL_BASE + 0x400U)
#define FLASH_BANK0INFO1		MMIO32(FLASH_CTRL_BASE + 0x404U)

/* --- Interrupt flags (IMASK / RIS / MIS / ISET / ICLR) ------------------- */

/** @defgroup flash_int Flash interrupt flags
 * @{*/
/** Flash wrapper command completed */
#define FLASH_INT_DONE			BIT0
#define FLASH_INT_ALL			FLASH_INT_DONE
/**@}*/

/* --- FLASH_CMDEXEC / FLASH_CMDTYPE / FLASH_CMDCTL fields ----------------- */

#define FLASH_CMDEXEC_VAL		BIT0

#define FLASH_CMDTYPE_SIZE_SHIFT	4U
#define FLASH_CMDTYPE_SIZE_MASK		0x00000070U
#define FLASH_CMDTYPE_SIZE_ONEWORD	0x00000000U
#define FLASH_CMDTYPE_SIZE_TWOWORD	0x00000010U
#define FLASH_CMDTYPE_SIZE_FOURWORD	0x00000020U
#define FLASH_CMDTYPE_SIZE_EIGHTWORD	0x00000030U
#define FLASH_CMDTYPE_SIZE_SECTOR	0x00000040U
#define FLASH_CMDTYPE_SIZE_BANK		0x00000050U

#define FLASH_CMDTYPE_COMMAND_SHIFT	0U
#define FLASH_CMDTYPE_COMMAND_MASK	0x00000007U
#define FLASH_CMDTYPE_COMMAND_NOOP	0x00000000U
#define FLASH_CMDTYPE_COMMAND_PROGRAM	0x00000001U
#define FLASH_CMDTYPE_COMMAND_ERASE	0x00000002U
#define FLASH_CMDTYPE_COMMAND_MODECHANGE 0x00000004U
#define FLASH_CMDTYPE_COMMAND_CLEARSTATUS 0x00000005U
#define FLASH_CMDTYPE_COMMAND_BLANKVERIFY 0x00000006U

#define FLASH_CMDCTL_DATAVEREN		BIT21
#define FLASH_CMDCTL_SSERASEDIS		BIT20
#define FLASH_CMDCTL_ADDRXLATEOVR	BIT16
#define FLASH_CMDCTL_REGIONSEL_SHIFT	9U
#define FLASH_CMDCTL_REGIONSEL_MASK	0x00001E00U
#define FLASH_CMDCTL_REGIONSEL_MAIN	0x00000200U
#define FLASH_CMDCTL_REGIONSEL_NONMAIN	0x00000400U
#define FLASH_CMDCTL_REGIONSEL_TRIM	0x00000800U
#define FLASH_CMDCTL_REGIONSEL_ENGR	0x00001000U
#define FLASH_CMDCTL_MODESEL_SHIFT	0U
#define FLASH_CMDCTL_MODESEL_MASK	0x0000000FU
#define FLASH_CMDCTL_MODESEL_READ	0x00000000U
#define FLASH_CMDCTL_MODESEL_RDMARG0	0x00000002U
#define FLASH_CMDCTL_MODESEL_RDMARG1	0x00000004U
#define FLASH_CMDCTL_MODESEL_RDMARG0B	0x00000006U
#define FLASH_CMDCTL_MODESEL_RDMARG1B	0x00000007U
#define FLASH_CMDCTL_MODESEL_PGMVER	0x00000009U
#define FLASH_CMDCTL_MODESEL_PGMSW	0x0000000AU
#define FLASH_CMDCTL_MODESEL_ERASEVER	0x0000000BU
#define FLASH_CMDCTL_MODESEL_ERASESECT	0x0000000CU
#define FLASH_CMDCTL_MODESEL_PGMMW	0x0000000EU
#define FLASH_CMDCTL_MODESEL_ERASEBNK	0x0000000FU

#define FLASH_CMDBYTEN_VAL_SHIFT	0U
#define FLASH_CMDBYTEN_VAL_MASK		0x0000FFFFU

#define FLASH_CMDWEPROTB_VAL_SHIFT	0U
#define FLASH_CMDWEPROTB_VAL_MASK	0x0FFFFFFFU

#define FLASH_CFGCMD_WAITSTATE_SHIFT	0U
#define FLASH_CFGCMD_WAITSTATE_MASK	0x0000000FU

#define FLASH_CFGPCNT_MAXPCNTVAL_SHIFT	4U
#define FLASH_CFGPCNT_MAXPCNTVAL_MASK	0x00000FF0U
#define FLASH_CFGPCNT_MAXPCNTOVR	BIT0

/* --- FLASH_STATCMD / FLASH_STATADDR / FLASH_STATPCNT / FLASH_STATMODE ---- */

/** Command failed due to miscellaneous error */
#define FLASH_STATCMD_FAILMISC		BIT12
/** Program failed due to 0->1 bit transition attempt */
#define FLASH_STATCMD_FAILINVDATA	BIT8
/** Command failed because a bank was not in READ mode */
#define FLASH_STATCMD_FAILMODE		BIT7
/** Command failed due to illegal address */
#define FLASH_STATCMD_FAILILLADDR	BIT6
/** Command failed verify check */
#define FLASH_STATCMD_FAILVERIFY	BIT5
/** Command failed due to write/erase protection violation */
#define FLASH_STATCMD_FAILWEPROT	BIT4
/** Command currently in progress */
#define FLASH_STATCMD_CMDINPROGRESS	BIT2
/** Command succeeded (valid when CMDDONE is set) */
#define FLASH_STATCMD_CMDPASS		BIT1
/** Command completed */
#define FLASH_STATCMD_CMDDONE		BIT0

#define FLASH_STATADDR_BANKID_SHIFT	21U
#define FLASH_STATADDR_BANKID_MASK	0x03E00000U
#define FLASH_STATADDR_REGIONID_SHIFT	16U
#define FLASH_STATADDR_REGIONID_MASK	0x001F0000U
#define FLASH_STATADDR_BANKADDR_SHIFT	0U
#define FLASH_STATADDR_BANKADDR_MASK	0x0000FFFFU

#define FLASH_STATPCNT_PULSECNT_SHIFT	0U
#define FLASH_STATPCNT_PULSECNT_MASK	0x00000FFFU

#define FLASH_STATMODE_BANK1TRDY	BIT17
#define FLASH_STATMODE_BANK2TRDY	BIT16
#define FLASH_STATMODE_BANKMODE_SHIFT	8U
#define FLASH_STATMODE_BANKMODE_MASK	0x00000F00U
#define FLASH_STATMODE_BANKNOTINRD	BIT0

/* --- FLASH_GBLINFO* / FLASH_BANK0INFO* fields ---------------------------- */

#define FLASH_GBLINFO0_NUMBANKS_SHIFT	16U
#define FLASH_GBLINFO0_NUMBANKS_MASK	0x00070000U
#define FLASH_GBLINFO0_SECTORSIZE_SHIFT	0U
#define FLASH_GBLINFO0_SECTORSIZE_MASK	0x0000FFFFU

#define FLASH_GBLINFO1_REDWIDTH_SHIFT	16U
#define FLASH_GBLINFO1_REDWIDTH_MASK	0x00070000U
#define FLASH_GBLINFO1_ECCWIDTH_SHIFT	8U
#define FLASH_GBLINFO1_ECCWIDTH_MASK	0x00001F00U
#define FLASH_GBLINFO1_DATAWIDTH_SHIFT	0U
#define FLASH_GBLINFO1_DATAWIDTH_MASK	0x000000FFU

#define FLASH_GBLINFO2_DATAREGISTERS_SHIFT 0U
#define FLASH_GBLINFO2_DATAREGISTERS_MASK  0x0000000FU

#define FLASH_BANK0INFO0_MAINSIZE_SHIFT	0U
#define FLASH_BANK0INFO0_MAINSIZE_MASK	0x00000FFFU

#define FLASH_BANK0INFO1_ENGRSIZE_SHIFT	16U
#define FLASH_BANK0INFO1_ENGRSIZE_MASK	0x00FF0000U
#define FLASH_BANK0INFO1_TRIMSIZE_SHIFT	8U
#define FLASH_BANK0INFO1_TRIMSIZE_MASK	0x0000FF00U
#define FLASH_BANK0INFO1_NONMAINSIZE_SHIFT 0U
#define FLASH_BANK0INFO1_NONMAINSIZE_MASK  0x000000FFU

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

uint32_t flash_get_sector_size(void);
uint32_t flash_get_size(void);

bool flash_fsm_is_ready(void);
bool flash_fsm_passed(void);
uint32_t flash_get_status(void);

uint32_t flash_erase_sector(uint32_t sector_addr);
uint32_t flash_erase_bank(void);
uint32_t flash_program(uint32_t address, const uint8_t *data, uint32_t len);

void flash_enable_interrupts(uint32_t mask);
void flash_disable_interrupts(uint32_t mask);
void flash_clear_interrupts(uint32_t mask);
uint32_t flash_get_raw_interrupt_status(void);
uint32_t flash_get_masked_interrupt_status(void);

END_DECLS

#endif

/**@}*/
