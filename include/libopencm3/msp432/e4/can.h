/** @defgroup can_defines Controller Area Network (CAN) Defines
 *
 * @ingroup MSP432E4xx_defines
 *
 * @brief Defined Constants and Types for the MSP432E4xx CAN Controller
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

#ifndef LIBOPENCM3_MSP432_E4_CAN_H
#define LIBOPENCM3_MSP432_E4_CAN_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/msp432/e4/memorymap.h>
#include <stdbool.h>
#include <stdint.h>

#define CAN0			CAN0_BASE
#define CAN1			CAN1_BASE

/* --- CAN Registers ------------------------------------------------------- */

#define CAN_CTL(can)		MMIO32((can) + 0x000U)
#define CAN_STS(can)		MMIO32((can) + 0x004U)
#define CAN_ERR(can)		MMIO32((can) + 0x008U)
#define CAN_BIT(can)		MMIO32((can) + 0x00CU)
#define CAN_INT(can)		MMIO32((can) + 0x010U)
#define CAN_TST(can)		MMIO32((can) + 0x014U)
#define CAN_BRPE(can)		MMIO32((can) + 0x018U)

#define CAN_IF1CRQ(can)		MMIO32((can) + 0x020U)
#define CAN_IF1CMSK(can)	MMIO32((can) + 0x024U)
#define CAN_IF1MSK1(can)	MMIO32((can) + 0x028U)
#define CAN_IF1MSK2(can)	MMIO32((can) + 0x02CU)
#define CAN_IF1ARB1(can)	MMIO32((can) + 0x030U)
#define CAN_IF1ARB2(can)	MMIO32((can) + 0x034U)
#define CAN_IF1MCTL(can)	MMIO32((can) + 0x038U)
#define CAN_IF1DA1(can)		MMIO32((can) + 0x03CU)
#define CAN_IF1DA2(can)		MMIO32((can) + 0x040U)
#define CAN_IF1DB1(can)		MMIO32((can) + 0x044U)
#define CAN_IF1DB2(can)		MMIO32((can) + 0x048U)

#define CAN_IF2CRQ(can)		MMIO32((can) + 0x080U)
#define CAN_IF2CMSK(can)	MMIO32((can) + 0x084U)
#define CAN_IF2MSK1(can)	MMIO32((can) + 0x088U)
#define CAN_IF2MSK2(can)	MMIO32((can) + 0x08CU)
#define CAN_IF2ARB1(can)	MMIO32((can) + 0x090U)
#define CAN_IF2ARB2(can)	MMIO32((can) + 0x094U)
#define CAN_IF2MCTL(can)	MMIO32((can) + 0x098U)
#define CAN_IF2DA1(can)		MMIO32((can) + 0x09CU)
#define CAN_IF2DA2(can)		MMIO32((can) + 0x0A0U)
#define CAN_IF2DB1(can)		MMIO32((can) + 0x0A4U)
#define CAN_IF2DB2(can)		MMIO32((can) + 0x0A8U)

#define CAN_TXRQ1(can)		MMIO32((can) + 0x100U)
#define CAN_TXRQ2(can)		MMIO32((can) + 0x104U)
#define CAN_NWDA1(can)		MMIO32((can) + 0x120U)
#define CAN_NWDA2(can)		MMIO32((can) + 0x124U)
#define CAN_MSG1INT(can)	MMIO32((can) + 0x140U)
#define CAN_MSG2INT(can)	MMIO32((can) + 0x144U)

/* --- CAN_CTL Values ------------------------------------------------------ */

#define CAN_CTL_TEST		(1U << 7U)
#define CAN_CTL_CCE		(1U << 6U)
#define CAN_CTL_DAR		(1U << 5U)
#define CAN_CTL_EIE		(1U << 3U)
#define CAN_CTL_SIE		(1U << 2U)
#define CAN_CTL_IE		(1U << 1U)
#define CAN_CTL_INIT		(1U << 0U)

/* --- CAN_IFnCRQ / CAN_IFnCMSK Values ------------------------------------- */

#define CAN_IFCRQ_BUSY		(1U << 15U)

#define CAN_IFCMSK_WRNRD	(1U << 7U)
#define CAN_IFCMSK_MASK		(1U << 6U)
#define CAN_IFCMSK_ARB		(1U << 5U)
#define CAN_IFCMSK_CONTROL	(1U << 4U)
#define CAN_IFCMSK_CLRINTPND	(1U << 3U)
#define CAN_IFCMSK_TXRQST	(1U << 2U)
#define CAN_IFCMSK_DATAA	(1U << 1U)
#define CAN_IFCMSK_DATAB	(1U << 0U)

struct can_bit_timing {
	uint16_t prescaler; /* 1..1024 */
	uint8_t sjw;        /* 1..4 */
	uint8_t tseg1;      /* 1..16 */
	uint8_t tseg2;      /* 1..8 */
};

BEGIN_DECLS

void can_init(uint32_t can);
void can_enable(uint32_t can);
void can_disable(uint32_t can);
void can_set_bit_timing(uint32_t can, const struct can_bit_timing *timing);
void can_enable_interrupts(uint32_t can, uint32_t flags);
void can_disable_interrupts(uint32_t can, uint32_t flags);
uint32_t can_get_status(uint32_t can);
uint16_t can_get_int_id(uint32_t can);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_MSP432_E4_CAN_H */
