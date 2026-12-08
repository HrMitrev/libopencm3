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

#include <libopencm3/cm3/cortex.h>
#include <libopencm3/cc23xx/pmctl.h>

uint32_t pmctl_get_reset_reason(void)
{
	return PMCTL_RSTSTA;
}

void pmctl_reset_system(void)
{
	cm_disable_interrupts();
	PMCTL_RSTCTL |= PMCTL_RSTCTL_SYSRST;
	while (true) {
	}
}

uint32_t pmctl_get_boot_status(void)
{
	return PMCTL_BOOTSTA & PMCTL_BOOTSTA_FLAG_MASK;
}

void pmctl_set_vddr_regulator(uint32_t regulator)
{
	uint32_t tmp = PMCTL_VDDRCTL & ~PMCTL_VDDRCTL_SELECT;
	PMCTL_VDDRCTL = tmp | (regulator & PMCTL_VDDRCTL_SELECT);
}

uint32_t pmctl_get_vddr_regulator(void)
{
	return PMCTL_VDDRCTL & PMCTL_VDDRCTL_SELECT;
}
