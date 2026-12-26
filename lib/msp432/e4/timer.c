/** @defgroup timer_file General-Purpose Timer (GPTM)
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx GPTM Driver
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

#include <libopencm3/msp432/e4/timer.h>

void timer_enable(uint32_t timer, enum timer_sub sub)
{
	uint32_t mask = 0U;

	if ((sub & TIMER_A) != 0U) {
		mask |= TIMER_CTL_TAEN;
	}
	if ((sub & TIMER_B) != 0U) {
		mask |= TIMER_CTL_TBEN;
	}
	TIMER_CTL(timer) |= mask;
}

void timer_disable(uint32_t timer, enum timer_sub sub)
{
	uint32_t mask = 0U;

	if ((sub & TIMER_A) != 0U) {
		mask |= TIMER_CTL_TAEN;
	}
	if ((sub & TIMER_B) != 0U) {
		mask |= TIMER_CTL_TBEN;
	}
	TIMER_CTL(timer) &= ~mask;
}

void timer_config(uint32_t timer, uint32_t cfg, uint32_t mode_a,
		  uint32_t mode_b)
{
	timer_disable(timer, TIMER_BOTH);
	TIMER_CFG(timer) = cfg;
	TIMER_TAMR(timer) = mode_a;
	TIMER_TBMR(timer) = mode_b;
}

void timer_set_load(uint32_t timer, enum timer_sub sub, uint32_t value)
{
	if ((sub & TIMER_A) != 0U) {
		TIMER_TAILR(timer) = value;
	}
	if ((sub & TIMER_B) != 0U) {
		TIMER_TBILR(timer) = value;
	}
}

uint32_t timer_get_load(uint32_t timer, enum timer_sub sub)
{
	return (sub == TIMER_B) ? TIMER_TBILR(timer) : TIMER_TAILR(timer);
}

void timer_set_match(uint32_t timer, enum timer_sub sub, uint32_t value)
{
	if ((sub & TIMER_A) != 0U) {
		TIMER_TAMATCHR(timer) = value;
	}
	if ((sub & TIMER_B) != 0U) {
		TIMER_TBMATCHR(timer) = value;
	}
}

void timer_set_prescale(uint32_t timer, enum timer_sub sub, uint32_t prescale)
{
	if ((sub & TIMER_A) != 0U) {
		TIMER_TAPR(timer) = prescale;
	}
	if ((sub & TIMER_B) != 0U) {
		TIMER_TBPR(timer) = prescale;
	}
}

uint32_t timer_get_value(uint32_t timer, enum timer_sub sub)
{
	return (sub == TIMER_B) ? TIMER_TBV(timer) : TIMER_TAV(timer);
}

void timer_set_value(uint32_t timer, enum timer_sub sub, uint32_t value)
{
	if ((sub & TIMER_A) != 0U) {
		TIMER_TAV(timer) = value;
	}
	if ((sub & TIMER_B) != 0U) {
		TIMER_TBV(timer) = value;
	}
}

void timer_enable_interrupts(uint32_t timer, uint32_t ints)
{
	TIMER_IMR(timer) |= ints;
}

void timer_disable_interrupts(uint32_t timer, uint32_t ints)
{
	TIMER_IMR(timer) &= ~ints;
}

uint32_t timer_get_interrupt_status(uint32_t timer, bool masked)
{
	return masked ? TIMER_MIS(timer) : TIMER_RIS(timer);
}

void timer_clear_interrupt_flags(uint32_t timer, uint32_t ints)
{
	TIMER_ICR(timer) = ints;
}
