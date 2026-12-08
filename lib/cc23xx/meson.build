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

cc23xx_cm3 = declare_dependency(
	sources: cm3_sources,
	include_directories: cm3_includes,
	dependencies: cc23xx_vector_nvic,
)

libcc23xx_sources = files(
	'ckmd.c',
	'flash.c',
	'pmctl.c',
	'setup.c',
)

libcc23xx_compile_args = [
	'-mcpu=cortex-m0plus',
	'-mthumb',
	'-DCC23XX',
]

libcc23xx = static_library(
	'opencm3_cc23xx',
	libcc23xx_sources,
	c_args: libcc23xx_compile_args,
	include_directories: common_includes,
	implicit_include_directories: false,
	dependencies: [
		cc23xx_cm3,
	],
	pic: false,
)

opencm3_cc23xx = declare_dependency(
	compile_args: libcc23xx_compile_args,
	include_directories: common_includes,
	link_with: libcc23xx,
	link_args: [
		f'-L@locm3_ld_script_path@',
	],
)

meson.override_dependency('opencm3_cc23xx', opencm3_cc23xx)
