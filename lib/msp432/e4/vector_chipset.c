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

#define SCB_FPCCR_ASPEN (1U << 31U)
#define SCB_FPCCR_LSPEN (1U << 30U)

static void pre_main(void)
{
	/* Enable FPU (CP10 & CP11 full access) and lazy context stacking */
	SCB_CPACR |= SCB_CPACR_CP10_FULL | SCB_CPACR_CP11_FULL;
	SCB_FPCCR |= SCB_FPCCR_ASPEN | SCB_FPCCR_LSPEN;
	__asm__ volatile ("dsb\n\tisb\n" : : : "memory");
}
