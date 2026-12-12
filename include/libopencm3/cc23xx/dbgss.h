/** @defgroup dbgss_defines DBGSS Defines
 *
 * @brief <b>TI CC23xx Debug Subsystem (DBGSS) Registers and API</b>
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

#ifndef LIBOPENCM3_CC23XX_DBGSS_H
#define LIBOPENCM3_CC23XX_DBGSS_H

#include <stdbool.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/* --- DBGSS registers ----------------------------------------------------- */

/** Module Description Register */
#define DBGSS_DESC			MMIO32(DBGSS_BASE + 0x000U)
/** Interrupt Mask Register */
#define DBGSS_IMASK			MMIO32(DBGSS_BASE + 0x044U)
/** Raw Interrupt Status Register */
#define DBGSS_RIS			MMIO32(DBGSS_BASE + 0x04CU)
/** Masked Interrupt Status Register */
#define DBGSS_MIS			MMIO32(DBGSS_BASE + 0x054U)
/** Interrupt Set Register */
#define DBGSS_ISET			MMIO32(DBGSS_BASE + 0x05CU)
/** Interrupt Clear Register */
#define DBGSS_ICLR			MMIO32(DBGSS_BASE + 0x064U)
/** Interrupt Mask Set Register */
#define DBGSS_IMSET			MMIO32(DBGSS_BASE + 0x06CU)
/** Interrupt Mask Clear Register */
#define DBGSS_IMCLR			MMIO32(DBGSS_BASE + 0x074U)

/** SACI Transmit Data Register (host-to-device word; read clears TXDSTA) */
#define DBGSS_TXD			MMIO32(DBGSS_BASE + 0x100U)
/** SACI Transmit Control Register */
#define DBGSS_TXCTL			MMIO32(DBGSS_BASE + 0x104U)
/** SACI Receive Data Register (device-to-host word; write sets RXDSTA) */
#define DBGSS_RXD			MMIO32(DBGSS_BASE + 0x108U)
/** SACI Receive Control Register */
#define DBGSS_RXCTL			MMIO32(DBGSS_BASE + 0x10CU)
/** SACI Transmit Data Peek Register (read does not clear TXDSTA) */
#define DBGSS_TXDPEEK			MMIO32(DBGSS_BASE + 0x110U)
/** SACI Receive Data Peek Register (read does not clear RXDSTA) */
#define DBGSS_RXDPEEK			MMIO32(DBGSS_BASE + 0x114U)

/** Special Enable Authorization Register */
#define DBGSS_SPECIAL_AUTH		MMIO32(DBGSS_BASE + 0x200U)
/** Special Enable Authorization Set Register (keyed with 0xA5) */
#define DBGSS_SPECIAL_AUTH_SET		MMIO32(DBGSS_BASE + 0x204U)
/** Special Enable Authorization Clear Register (keyed with 0x22) */
#define DBGSS_SPECIAL_AUTH_CLR		MMIO32(DBGSS_BASE + 0x208U)
/** Application Authorization Register */
#define DBGSS_APP_AUTH			MMIO32(DBGSS_BASE + 0x210U)
/** Application Authorization Set Register (keyed with 0x39) */
#define DBGSS_APP_AUTH_SET		MMIO32(DBGSS_BASE + 0x214U)
/** Application Authorization Clear Register (keyed with 0x7D) */
#define DBGSS_APP_AUTH_CLR		MMIO32(DBGSS_BASE + 0x218U)
/** Debug Control Register */
#define DBGSS_DBGCTL			MMIO32(DBGSS_BASE + 0x21CU)

/* --- Interrupt flags (IMASK / RIS / MIS / ISET / ICLR / IMSET / IMCLR) --- */

/** @defgroup dbgss_int DBGSS interrupt flags
 * @{*/
/** Debug power-down interrupt */
#define DBGSS_INT_PWRDWN		BIT3
/** Debug power-up interrupt */
#define DBGSS_INT_PWRUP			BIT2
/** SACI RXD read by host interrupt */
#define DBGSS_INT_RX			BIT1
/** SACI TXD written by host interrupt */
#define DBGSS_INT_TX			BIT0
/** All DBGSS interrupt flags */
#define DBGSS_INT_ALL			0x0000000FU
/**@}*/

/* --- DBGSS_TXCTL / DBGSS_RXCTL fields ------------------------------------ */

/** Software-defined SACI protocol flags (bits [7:1]) */
#define DBGSS_TXCTL_FLAGS_SHIFT		1U
#define DBGSS_TXCTL_FLAGS_MASK		0x000000FEU
/** Host-to-device TXD word available (1 = full, 0 = empty) */
#define DBGSS_TXCTL_TXDSTA		BIT0

/** Software-defined SACI protocol flags (bits [7:1]) */
#define DBGSS_RXCTL_FLAGS_SHIFT		1U
#define DBGSS_RXCTL_FLAGS_MASK		0x000000FEU
/** Device-to-host RXD word pending (1 = full, 0 = empty) */
#define DBGSS_RXCTL_RXDSTA		BIT0

/* --- DBGSS_SPECIAL_AUTH* fields ------------------------------------------ */

/** @defgroup dbgss_special_auth DBGSS special authorization flags
 * @{*/
/** Disable debugging capability */
#define DBGSS_SPECIAL_AUTH_DBGDIS	BIT6
/** Enable AHB-AP */
#define DBGSS_SPECIAL_AUTH_AHBAPEN	BIT5
/** Enable CFG-AP */
#define DBGSS_SPECIAL_AUTH_CFGAPEN	BIT4
/** Enable DFT-TAP */
#define DBGSS_SPECIAL_AUTH_DFTAPEN	BIT2
/** Enable SEC-AP */
#define DBGSS_SPECIAL_AUTH_SECAPEN	BIT0
/** Mask of all valid SPECIAL_AUTH bits */
#define DBGSS_SPECIAL_AUTH_MASK		(DBGSS_SPECIAL_AUTH_DBGDIS | \
					 DBGSS_SPECIAL_AUTH_AHBAPEN | \
					 DBGSS_SPECIAL_AUTH_CFGAPEN | \
					 DBGSS_SPECIAL_AUTH_DFTAPEN | \
					 DBGSS_SPECIAL_AUTH_SECAPEN)
/**@}*/

#define DBGSS_SPECIAL_AUTH_SET_KEY	0xA5000000U
#define DBGSS_SPECIAL_AUTH_CLR_KEY	0x22000000U

/* --- DBGSS_APP_AUTH* fields ---------------------------------------------- */

/** @defgroup dbgss_app_auth DBGSS application authorization flags
 * @{*/
/** Non-invasive debug enable */
#define DBGSS_APP_AUTH_NIDEN		BIT1
/** Invasive debug enable */
#define DBGSS_APP_AUTH_DBGEN		BIT0
/** Mask of all valid APP_AUTH bits */
#define DBGSS_APP_AUTH_MASK		(DBGSS_APP_AUTH_NIDEN | \
					 DBGSS_APP_AUTH_DBGEN)
/**@}*/

#define DBGSS_APP_AUTH_SET_KEY		0x39000000U
#define DBGSS_APP_AUTH_CLR_KEY		0x7D000000U

/* --- DBGSS_DBGCTL fields ------------------------------------------------- */

/** @defgroup dbgss_dbgctl DBGSS debug control flags
 * @{*/
/** Connect SWD pads to IceMelter wakeup circuit */
#define DBGSS_DBGCTL_SWDCEN		BIT5
/** Debug power-up request acknowledged by PMCTL (read-only) */
#define DBGSS_DBGCTL_DBGPWRUPACK	BIT4
/** System power-up request acknowledged by PMCTL (read-only) */
#define DBGSS_DBGCTL_SYSPWRUPACK	BIT3
/** JTAG TEST TAP mode active (read-only) */
#define DBGSS_DBGCTL_JTAGSEL		BIT2
/** SWD debug connection active (read-only) */
#define DBGSS_DBGCTL_SWDSEL		BIT1
/** Force SWD pad connection bypassing IceMelter */
#define DBGSS_DBGCTL_SWDOVR		BIT0
/**@}*/

/* --- Function prototypes ------------------------------------------------- */

BEGIN_DECLS

void dbgss_enable_interrupts(uint32_t mask);
void dbgss_disable_interrupts(uint32_t mask);
void dbgss_clear_interrupts(uint32_t mask);
uint32_t dbgss_get_interrupt_status(bool masked);

bool dbgss_host_tx_ready(void);
uint32_t dbgss_read_txd(void);
uint32_t dbgss_peek_txd(void);
uint8_t dbgss_get_tx_flags(void);

bool dbgss_host_rx_busy(void);
void dbgss_write_rxd(uint32_t word);
uint32_t dbgss_peek_rxd(void);
void dbgss_set_rx_flags(uint8_t flags);
uint8_t dbgss_get_rx_flags(void);

uint32_t dbgss_get_special_auth(void);
void dbgss_set_special_auth(uint32_t flags);
void dbgss_clear_special_auth(uint32_t flags);

uint32_t dbgss_get_app_auth(void);
void dbgss_set_app_auth(uint32_t flags);
void dbgss_clear_app_auth(uint32_t flags);

uint32_t dbgss_get_dbgctl(void);
bool dbgss_is_swd_connected(void);
void dbgss_set_swd_override(bool enable);
void dbgss_set_swd_connect_enable(bool enable);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_DBGSS_H */
