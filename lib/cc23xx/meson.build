# This file is part of the libopencm3 project.
#
# Redistribution and use in source and binary forms, with or without
# modification, are permitted provided that the following conditions are met:
#
# 1. Redistributions of source code must retain the above copyright notice, this
#    list of conditions and the following disclaimer.
#
# 2. Redistributions in binary form must reproduce the above copyright notice,
#    this list of conditions and the following disclaimer in the documentation
#    and/or other materials provided with the distribution.
#
# 3. Neither the name of the copyright holder nor the names of its
#    contributors may be used to endorse or promote products derived from
#    this software without specific prior written permission.
#
# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
# AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
# IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
# DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
# FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
# DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
# SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
# CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
# OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
# OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

cc23xx_cm3 = declare_dependency(
	sources: cm3_sources,
	include_directories: cm3_includes,
	dependencies: cc23xx_vector_nvic,
)

libcc23xx_sources = files(
	'adc.c',
	'aes.c',
	'ckmd.c',
	'clkctl.c',
	'dbgss.c',
	'evtsvt.c',
	'evtull.c',
	'flash.c',
	'gpio.c',
	'i2c.c',
	'ioc.c',
	'lgpt.c',
	'lpcmp.c',
	'lrfd.c',
	'pmctl.c',
	'pmud.c',
	'rtc.c',
	'setup.c',
	'spi.c',
	'systim.c',
	'uart.c',
	'udma.c',
	'rf_patches/lrfd_mce_binary_ble5_cc23x0r5.c',
	'rf_patches/lrfd_pbe_binary_ble5_cc23x0r5.c',
	'rf_patches/lrfd_rfe_binary_ble5_cc23x0r5.c',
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
