/** @defgroup can_file Controller Area Network (CAN)
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx CAN Controller Driver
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

#include <libopencm3/msp432/e4/can.h>

void can_init(uint32_t can)
{
	uint8_t msg;

	CAN_CTL(can) = CAN_CTL_INIT;

	while ((CAN_IF1CRQ(can) & CAN_IFCRQ_BUSY) != 0U) {
	}

	CAN_IF1CMSK(can) = CAN_IFCMSK_WRNRD | CAN_IFCMSK_ARB |
		CAN_IFCMSK_CONTROL;
	CAN_IF1ARB2(can) = 0U;
	CAN_IF1MCTL(can) = 0U;

	for (msg = 1U; msg <= 32U; msg++) {
		while ((CAN_IF1CRQ(can) & CAN_IFCRQ_BUSY) != 0U) {
		}
		CAN_IF1CRQ(can) = msg;
	}

	CAN_IF1CMSK(can) = CAN_IFCMSK_CLRINTPND;
	for (msg = 1U; msg <= 32U; msg++) {
		while ((CAN_IF1CRQ(can) & CAN_IFCRQ_BUSY) != 0U) {
		}
		CAN_IF1CRQ(can) = msg;
	}

	(void)CAN_STS(can);
}

void can_enable(uint32_t can)
{
	CAN_CTL(can) &= ~CAN_CTL_INIT;
}

void can_disable(uint32_t can)
{
	CAN_CTL(can) |= CAN_CTL_INIT;
}

void can_set_bit_timing(uint32_t can, const struct can_bit_timing *timing)
{
	uint32_t saved_ctl = CAN_CTL(can);
	uint32_t brp = (timing->prescaler > 0U) ? (uint32_t)(timing->prescaler - 1U) : 0U;
	uint32_t bit_reg = (brp & 0x3FU) |
		(((uint32_t)(timing->sjw - 1U) & 0x3U) << 6U) |
		(((uint32_t)(timing->tseg1 - 1U) & 0xFU) << 8U) |
		(((uint32_t)(timing->tseg2 - 1U) & 0x7U) << 12U);

	CAN_CTL(can) = saved_ctl | CAN_CTL_INIT | CAN_CTL_CCE;
	CAN_BIT(can) = bit_reg;
	CAN_BRPE(can) = (brp >> 6U) & 0x0FU;
	CAN_CTL(can) = saved_ctl & ~CAN_CTL_CCE;
}

void can_enable_interrupts(uint32_t can, uint32_t flags)
{
	CAN_CTL(can) |= flags & (CAN_CTL_IE | CAN_CTL_SIE | CAN_CTL_EIE);
}

void can_disable_interrupts(uint32_t can, uint32_t flags)
{
	CAN_CTL(can) &= ~(flags & (CAN_CTL_IE | CAN_CTL_SIE | CAN_CTL_EIE));
}

uint32_t can_get_status(uint32_t can)
{
	return CAN_STS(can);
}

uint16_t can_get_int_id(uint32_t can)
{
	return (uint16_t)(CAN_INT(can) & 0xFFFFU);
}
