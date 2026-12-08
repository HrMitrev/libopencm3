# This file is part of the libopencm3 project.
#
# This library is free software: you can redistribute it and/or modify
# it under the terms of the GNU Lesser General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This library is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU Lesser General Public License for more details.
#
# You should have received a copy of the GNU Lesser General Public License
# along with this library.  If not, see <http://www.gnu.org/licenses/>.

cc23xx_nvic_header = custom_target(
	'nvic.h',
	command: [irq2nvic, '@INPUT@'],
	input: 'irq.json',
	# This script writes:
	# - include/libopencm3/cc23xx/nvic.h
	# - lib/cc23xx/vector_nvic.c
	# - include/libopencmsis/cc23xx/irqhandlers.h
	output: 'nvic.h',
	install: false,
)

cc23xx_vector_nvic = declare_dependency(
	sources: cc23xx_nvic_header,
)
