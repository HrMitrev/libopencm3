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

msp432e4_cm3 = declare_dependency(
	sources: cm3_sources,
	include_directories: cm3_includes,
	dependencies: msp432e4_vector_nvic,
)

libmsp432e4_sources = files(
	'adc.c',
	'can.c',
	'crc.c',
	'eeprom.c',
	'flash.c',
	'gpio.c',
	'i2c.c',
	'pwm.c',
	'ssi.c',
	'systemcontrol.c',
	'timer.c',
	'uart.c',
	'udma.c',
	'usb.c',
	'watchdog.c',
)

libmsp432e4_compile_args = [
	'-mfloat-abi=hard',
	'-mfpu=fpv4-sp-d16',
	'-mcpu=cortex-m4',
	'-mthumb',
	'-DMSP432E4',
]

libmsp432e4 = static_library(
	'opencm3_msp432e4',
	libmsp432e4_sources,
	c_args: libmsp432e4_compile_args,
	include_directories: common_includes,
	implicit_include_directories: false,
	dependencies: [
		msp432e4_cm3,
	],
	pic: false,
)

opencm3_msp432e4 = declare_dependency(
	compile_args: libmsp432e4_compile_args,
	include_directories: common_includes,
	link_with: libmsp432e4,
	link_args: [
		f'-L@locm3_ld_script_path@',
	],
)

meson.override_dependency('opencm3_msp432e4', opencm3_msp432e4)
