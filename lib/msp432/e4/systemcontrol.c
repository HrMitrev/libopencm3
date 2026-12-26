/** @defgroup systemcontrol_file System Control
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx System Control
 *
 * @version 1.0.0
 *
 * @date 22 July 2018
 *
 * LGPL License Terms @ref lgpl_license
 */

/*
 * This file is part of the libopencm3 project.
 *
 * Copyright (C) 2012 Alexandru Gagniuc <mr.nuke.me@gmail.com>
 * Copyright (C) 2018 Dmitry Rezvanov <dmitry.rezvanov@yandex.ru>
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

#include <libopencm3/msp432/e4/systemcontrol.h>
#include <stdbool.h>
#include <stddef.h>

#define _SYSCTL_REG(base, i)	MMIO32((base) + ((i) >> 5))
#define _SYSCTL_BIT(i)		(1U << ((i) & 0x1fU))

#define SYSCTL_PIOSC_HZ		16000000U
#define SYSCTL_LFIOSC_HZ	30000U
#define SYSCTL_RTCOSC_HZ	32768U
#define SYSCTL_MOSC_TIMEOUT	524288U
#define SYSCTL_PLL_TIMEOUT	32768U

struct pll_xtal_cfg {
	uint16_t mint;
	uint8_t n;
};

static const uint32_t xtal_freqs[] = {
	5000000U,
	6000000U,
	8000000U,
	10000000U,
	12000000U,
	16000000U,
	18000000U,
	20000000U,
	24000000U,
	25000000U,
};

/*
 * PLL M/N table producing fVCO = 320 MHz (index 0) or 480 MHz (index 1)
 * with fixed PSYSDIV = 1 (divide by 2) and Q computed from target frequency.
 */
static const struct pll_xtal_cfg xtal_to_vco[2][10] = {
	{
		/* VCO = 320 MHz (half-VCO = 160 MHz) */
		{ 64, 1 },  /* 5 MHz */
		{ 160, 3 }, /* 6 MHz */
		{ 40, 1 },  /* 8 MHz */
		{ 32, 1 },  /* 10 MHz */
		{ 80, 3 },  /* 12 MHz */
		{ 20, 1 },  /* 16 MHz */
		{ 160, 9 }, /* 18 MHz */
		{ 16, 1 },  /* 20 MHz */
		{ 40, 3 },  /* 24 MHz */
		{ 64, 5 },  /* 25 MHz */
	},
	{
		/* VCO = 480 MHz (half-VCO = 240 MHz) */
		{ 96, 1 },  /* 5 MHz */
		{ 80, 1 },  /* 6 MHz */
		{ 60, 1 },  /* 8 MHz */
		{ 48, 1 },  /* 10 MHz */
		{ 40, 1 },  /* 12 MHz */
		{ 30, 1 },  /* 16 MHz */
		{ 80, 3 },  /* 18 MHz */
		{ 24, 1 },  /* 20 MHz */
		{ 20, 1 },  /* 24 MHz */
		{ 96, 5 },  /* 25 MHz */
	},
};

static const uint32_t vco_half_freqs[2] = {
	160000000U,
	240000000U,
};

struct memtim_entry {
	uint32_t max_freq_hz;
	uint32_t memtim0;
};

static const struct memtim_entry memtim_table[] = {
	{
		16000000U,
		(SYSCTL_MEMTIM0_FBCHT_0_POINT_5 << SYSCTL_MEMTIM0_FBCHT_SHIFT) |
		SYSCTL_MEMTIM0_FBCE |
		(0U << SYSCTL_MEMTIM0_FWS_SHIFT) |
		(SYSCTL_MEMTIM0_EBCHT_0_POINT_5 << SYSCTL_MEMTIM0_EBCHT_SHIFT) |
		SYSCTL_MEMTIM0_EBCE |
		(0U << SYSCTL_MEMTIM0_EWS_SHIFT) |
		SYSCTL_MEMTIM0_MB1,
	},
	{
		40000000U,
		(SYSCTL_MEMTIM0_FBCHT_1_POINT_5 << SYSCTL_MEMTIM0_FBCHT_SHIFT) |
		(SYSCTL_MEMTIM0_FWS_1 << SYSCTL_MEMTIM0_FWS_SHIFT) |
		(SYSCTL_MEMTIM0_EBCHT_1_POINT_5 << SYSCTL_MEMTIM0_EBCHT_SHIFT) |
		(SYSCTL_MEMTIM0_EWS_1 << SYSCTL_MEMTIM0_EWS_SHIFT) |
		SYSCTL_MEMTIM0_MB1,
	},
	{
		60000000U,
		(SYSCTL_MEMTIM0_FBCHT_2 << SYSCTL_MEMTIM0_FBCHT_SHIFT) |
		(SYSCTL_MEMTIM0_FWS_2 << SYSCTL_MEMTIM0_FWS_SHIFT) |
		(SYSCTL_MEMTIM0_EBCHT_2 << SYSCTL_MEMTIM0_EBCHT_SHIFT) |
		(SYSCTL_MEMTIM0_EWS_2 << SYSCTL_MEMTIM0_EWS_SHIFT) |
		SYSCTL_MEMTIM0_MB1,
	},
	{
		80000000U,
		(SYSCTL_MEMTIM0_FBCHT_2_POINT_5 << SYSCTL_MEMTIM0_FBCHT_SHIFT) |
		(SYSCTL_MEMTIM0_FWS_3 << SYSCTL_MEMTIM0_FWS_SHIFT) |
		(SYSCTL_MEMTIM0_EBCHT_2_POINT_5 << SYSCTL_MEMTIM0_EBCHT_SHIFT) |
		(SYSCTL_MEMTIM0_EWS_3 << SYSCTL_MEMTIM0_EWS_SHIFT) |
		SYSCTL_MEMTIM0_MB1,
	},
	{
		100000000U,
		(SYSCTL_MEMTIM0_FBCHT_3 << SYSCTL_MEMTIM0_FBCHT_SHIFT) |
		(SYSCTL_MEMTIM0_FWS_4 << SYSCTL_MEMTIM0_FWS_SHIFT) |
		(SYSCTL_MEMTIM0_EBCHT_3 << SYSCTL_MEMTIM0_EBCHT_SHIFT) |
		(SYSCTL_MEMTIM0_EWS_4 << SYSCTL_MEMTIM0_EWS_SHIFT) |
		SYSCTL_MEMTIM0_MB1,
	},
	{
		120000000U,
		(SYSCTL_MEMTIM0_FBCHT_3_POINT_5 << SYSCTL_MEMTIM0_FBCHT_SHIFT) |
		(SYSCTL_MEMTIM0_FWS_5 << SYSCTL_MEMTIM0_FWS_SHIFT) |
		(SYSCTL_MEMTIM0_EBCHT_3_POINT_5 << SYSCTL_MEMTIM0_EBCHT_SHIFT) |
		(SYSCTL_MEMTIM0_EWS_5 << SYSCTL_MEMTIM0_EWS_SHIFT) |
		SYSCTL_MEMTIM0_MB1,
	},
};

static uint32_t current_sysclk_hz = SYSCTL_PIOSC_HZ;

static uint32_t sysctl_memtim_for_freq(uint32_t freq_hz)
{
	size_t i;

	for (i = 0; i < (sizeof(memtim_table) / sizeof(memtim_table[0])); i++) {
		if (freq_hz <= memtim_table[i].max_freq_hz) {
			return memtim_table[i].memtim0;
		}
	}

	return memtim_table[(sizeof(memtim_table) / sizeof(memtim_table[0])) - 1U].memtim0;
}

static uint32_t sysctl_calc_pll_freq(uint32_t ref_hz)
{
	uint32_t pllfreq0 = SYSCTL_PLLFREQ0;
	uint32_t pllfreq1 = SYSCTL_PLLFREQ1;
	uint32_t mint = pllfreq0 & SYSCTL_PLLFREQ0_MINT_MASK;
	uint32_t mfrac = (pllfreq0 >> SYSCTL_PLLFREQ0_MFRAC_SHIFT) &
		SYSCTL_PLLFREQ0_MFRAC_MASK;
	uint32_t q = ((pllfreq1 >> SYSCTL_PLLFREQ1_Q_SHIFT) &
		SYSCTL_PLLFREQ1_Q_MASK) + 1U;
	uint32_t n = ((pllfreq1 >> SYSCTL_PLLFREQ1_N_SHIFT) &
		SYSCTL_PLLFREQ1_N_MASK) + 1U;
	uint32_t f1 = mfrac / 32U;
	uint32_t f2 = mfrac - (f1 * 32U);
	uint32_t scaled_ref = ref_hz / n;
	uint32_t result = (scaled_ref * mint) +
		((scaled_ref * f1) / 32U) +
		((scaled_ref * f2) / 1024U);

	return result / q;
}

static bool sysctl_enable_mosc(enum sysctl_xtal xtal)
{
	uint32_t moscctl = SYSCTL_MOSCCTL &
		~(SYSCTL_MOSCCTL_OSCRNG | SYSCTL_MOSCCTL_PWRDN |
		  SYSCTL_MOSCCTL_NOXTAL);
	uint32_t timeout = SYSCTL_MOSC_TIMEOUT;

	if (xtal >= SYSCTL_XTAL_10MHZ) {
		moscctl |= SYSCTL_MOSCCTL_OSCRNG;
	}
	SYSCTL_MOSCCTL = moscctl;

	while ((SYSCTL_RIS & SYSCTL_RIS_MOSCPUPRIS) == 0U) {
		if (--timeout == 0U) {
			return false;
		}
	}

	return true;
}

/*----------------------------------------------------------------------------*/
/** @brief System Control Enable Peripheral Clock
 *
 * @param[in] clock_mode ::msp432_clock_mode Clock mode
 * @param[in] periph ::msp432_periph Peripheral block
 */
void sysctl_periph_clock_enable(enum msp432_clock_mode clock_mode,
	enum msp432_periph periph)
{
	_SYSCTL_REG(SYSCTL_BASE + clock_mode, periph) |= _SYSCTL_BIT(periph);
}

/*----------------------------------------------------------------------------*/
/** @brief System Control Disable Peripheral Clock
 *
 * @param[in] clock_mode ::msp432_clock_mode Clock mode
 * @param[in] periph ::msp432_periph Peripheral block
 */
void sysctl_periph_clock_disable(enum msp432_clock_mode clock_mode,
	enum msp432_periph periph)
{
	_SYSCTL_REG(SYSCTL_BASE + clock_mode, periph) &= ~_SYSCTL_BIT(periph);
}

/*----------------------------------------------------------------------------*/
/** @brief System Control Peripheral Software Reset
 *
 * @param[in] periph ::msp432_periph Peripheral block
 */
void sysctl_periph_reset(enum msp432_periph periph)
{
	_SYSCTL_REG((uint32_t) &SYSCTL_SRWD, periph) |= _SYSCTL_BIT(periph);
}

/*----------------------------------------------------------------------------*/
/** @brief System Control Peripheral Clear Software Reset
 *
 * @param[in] periph ::msp432_periph Peripheral block
 */
void sysctl_periph_clear_reset(enum msp432_periph periph)
{
	_SYSCTL_REG((uint32_t) &SYSCTL_SRWD, periph) &= ~_SYSCTL_BIT(periph);
}

/*----------------------------------------------------------------------------*/
/** @brief System Control Peripheral Software Reset Pulse
 *
 * Asserts the peripheral reset bit briefly and releases it.
 *
 * @param[in] periph ::msp432_periph Peripheral block
 */
void sysctl_periph_reset_pulse(enum msp432_periph periph)
{
	volatile uint32_t delay;

	sysctl_periph_reset(periph);
	for (delay = 0; delay < 16U; delay++) {
	}
	sysctl_periph_clear_reset(periph);
}

/*----------------------------------------------------------------------------*/
/** @brief System Control Peripheral Is Present
 *
 * @param[in] periph ::msp432_periph Peripheral block
 */
bool sysctl_periph_is_present(enum msp432_periph periph)
{
	uint32_t reg32 = _SYSCTL_REG((uint32_t) &SYSCTL_PPWD, periph);
	uint32_t mask = _SYSCTL_BIT(periph);

	return ((reg32 & mask) != 0U);
}

/*----------------------------------------------------------------------------*/
/** @brief System Control Peripheral Is Ready
 *
 * @param[in] periph ::msp432_periph Peripheral block
 */
bool sysctl_periph_is_ready(enum msp432_periph periph)
{
	uint32_t reg32 = _SYSCTL_REG((uint32_t) &SYSCTL_PRWD, periph);
	uint32_t mask = _SYSCTL_BIT(periph);

	return ((reg32 & mask) != 0U);
}

/*----------------------------------------------------------------------------*/
/** @brief System Control Enable Peripheral Clock and Wait Until Ready
 *
 * @param[in] periph ::msp432_periph Peripheral block
 */
void sysctl_periph_enable_and_wait(enum msp432_periph periph)
{
	sysctl_periph_clock_enable(CLOCK_RUN, periph);
	while (!sysctl_periph_is_ready(periph)) {
	}
}

/*----------------------------------------------------------------------------*/
/** @brief System Control Peripheral Set Power State
 *
 * @param[in] power_mode ::msp432_power_mode Power mode
 * @param[in] periph ::msp432_periph Peripheral block
 *
 * @note If the module is in run, sleep or deep-sleep mode - the module
 * is powered and receives a clock regardless of the value of power mode.
 */
void sysctl_periph_set_power_state(enum msp432_power_mode power_mode,
	enum msp432_periph periph)
{
	if (power_mode == POWER_ENABLE) {
		_SYSCTL_REG((uint32_t) &SYSCTL_PCWD, periph) |= _SYSCTL_BIT(periph);
	} else {
		_SYSCTL_REG((uint32_t) &SYSCTL_PCWD, periph) &= ~_SYSCTL_BIT(periph);
	}
}

/*----------------------------------------------------------------------------*/
/** @brief Configure System Clock Using the Main PLL
 *
 * Configures MOSC or PIOSC as the PLL reference, sets flash/EEPROM memory
 * timings, locks the PLL to the requested VCO and system clock frequency, and
 * switches SYSCLK onto the PLL output.
 *
 * @param[in] osc       Reference oscillator (@ref SYSCTL_OSC_PIOSC or
 *                      @ref SYSCTL_OSC_MOSC).
 * @param[in] xtal      Crystal frequency (used when @p osc is
 *                      @ref SYSCTL_OSC_MOSC).
 * @param[in] vco       Target PLL VCO frequency (320 MHz or 480 MHz).
 * @param[in] target_hz Desired system clock frequency in Hz (up to 120 MHz).
 * @returns Actual configured system clock in Hz, or 0 on error / lock timeout.
 */
uint32_t sysctl_clock_setup_pll(enum sysctl_osc_src osc,
	enum sysctl_xtal xtal, enum sysctl_vco vco, uint32_t target_hz)
{
	uint32_t osc_hz;
	uint32_t osc_select;
	uint32_t rsclkcfg;
	uint32_t sysdiv;
	uint32_t actual_hz;
	uint32_t timeout;
	uint32_t xtal_idx;
	uint32_t vco_idx = (uint32_t)vco;

	if ((target_hz == 0U) || (vco_idx > 1U)) {
		return 0U;
	}

	if (osc == SYSCTL_OSC_PIOSC) {
		osc_hz = SYSCTL_PIOSC_HZ;
		xtal_idx = (uint32_t)SYSCTL_XTAL_16MHZ;
		osc_select =
			(SYSCTL_RSCLKCFG_OSCSRC_PIOSC << SYSCTL_RSCLKCFG_OSCSRC_SHIFT) |
			(SYSCTL_RSCLKCFG_PLLSRC_PIOSC << SYSCTL_RSCLKCFG_PLLSRC_SHIFT);
	} else if (osc == SYSCTL_OSC_MOSC) {
		if ((uint32_t)xtal >= (sizeof(xtal_freqs) / sizeof(xtal_freqs[0]))) {
			return 0U;
		}
		xtal_idx = (uint32_t)xtal;
		osc_hz = xtal_freqs[xtal_idx];
		osc_select =
			(SYSCTL_RSCLKCFG_OSCSRC_MOSC << SYSCTL_RSCLKCFG_OSCSRC_SHIFT) |
			(SYSCTL_RSCLKCFG_PLLSRC_MOSC << SYSCTL_RSCLKCFG_PLLSRC_SHIFT);
		if (!sysctl_enable_mosc(xtal)) {
			return 0U;
		}
	} else {
		return 0U;
	}

	/* Temporarily switch off PLL with safe memory timings for <= 25 MHz */
	SYSCTL_MEMTIM0 = sysctl_memtim_for_freq(25000000U);
	rsclkcfg = SYSCTL_RSCLKCFG &
		~((SYSCTL_RSCLKCFG_PSYSDIV_MASK << SYSCTL_RSCLKCFG_PSYSDIV_SHIFT) |
		  (SYSCTL_RSCLKCFG_OSCSRC_MASK << SYSCTL_RSCLKCFG_OSCSRC_SHIFT) |
		  (SYSCTL_RSCLKCFG_PLLSRC_MASK << SYSCTL_RSCLKCFG_PLLSRC_SHIFT) |
		  SYSCTL_RSCLKCFG_USEPLL);
	SYSCTL_RSCLKCFG = rsclkcfg | SYSCTL_RSCLKCFG_MEMTIMU;

	sysdiv = (vco_half_freqs[vco_idx] + target_hz - 1U) / target_hz;
	if (sysdiv == 0U) {
		sysdiv = 1U;
	}
	if (sysdiv > 32U) {
		sysdiv = 32U;
	}

	SYSCTL_RSCLKCFG |= osc_select;

	SYSCTL_PLLFREQ1 =
		(((uint32_t)xtal_to_vco[vco_idx][xtal_idx].n - 1U) <<
		 SYSCTL_PLLFREQ1_N_SHIFT) |
		((sysdiv - 1U) << SYSCTL_PLLFREQ1_Q_SHIFT);
	SYSCTL_PLLFREQ0 =
		((uint32_t)xtal_to_vco[vco_idx][xtal_idx].mint <<
		 SYSCTL_PLLFREQ0_MINT_SHIFT) |
		(SYSCTL_PLLFREQ0 & SYSCTL_PLLFREQ0_PLLPWR);

	/* Actual SYSCLK with fixed PSYSDIV = 1 (divide by 2) */
	actual_hz = sysctl_calc_pll_freq(osc_hz) / 2U;
	SYSCTL_MEMTIM0 = sysctl_memtim_for_freq(actual_hz);

	if ((SYSCTL_PLLFREQ0 & SYSCTL_PLLFREQ0_PLLPWR) != 0U) {
		SYSCTL_RSCLKCFG |= SYSCTL_RSCLKCFG_NEWFREQ;
	} else {
		SYSCTL_PLLFREQ0 |= SYSCTL_PLLFREQ0_PLLPWR;
	}

	for (timeout = SYSCTL_PLL_TIMEOUT; timeout > 0U; timeout--) {
		if ((SYSCTL_PLLSTAT & SYSCTL_PLLSTAT_LOCK) != 0U) {
			break;
		}
	}

	if (timeout == 0U) {
		return 0U;
	}

	rsclkcfg = SYSCTL_RSCLKCFG;
	rsclkcfg |= (1U << SYSCTL_RSCLKCFG_PSYSDIV_SHIFT) | osc_select |
		SYSCTL_RSCLKCFG_USEPLL | SYSCTL_RSCLKCFG_MEMTIMU;
	SYSCTL_RSCLKCFG = rsclkcfg;

	current_sysclk_hz = actual_hz;
	return actual_hz;
}

/*----------------------------------------------------------------------------*/
/** @brief Configure System Clock Directly From an Oscillator (No PLL)
 *
 * @param[in] osc       Oscillator source.
 * @param[in] xtal      Crystal frequency (used when @p osc is
 *                      @ref SYSCTL_OSC_MOSC).
 * @param[in] target_hz Desired system clock frequency in Hz (0 for div-by-1).
 * @returns Actual configured system clock in Hz, or 0 on error.
 */
uint32_t sysctl_clock_setup_osc(enum sysctl_osc_src osc,
	enum sysctl_xtal xtal, uint32_t target_hz)
{
	uint32_t osc_hz;
	uint32_t osc_select;
	uint32_t rsclkcfg;
	uint32_t osysdiv;
	uint32_t actual_hz;

	switch (osc) {
	case SYSCTL_OSC_PIOSC:
		osc_hz = SYSCTL_PIOSC_HZ;
		osc_select = SYSCTL_RSCLKCFG_OSCSRC_PIOSC << SYSCTL_RSCLKCFG_OSCSRC_SHIFT;
		break;
	case SYSCTL_OSC_LFIOSC:
		osc_hz = SYSCTL_LFIOSC_HZ;
		osc_select = SYSCTL_RSCLKCFG_OSCSRC_LFIOSC << SYSCTL_RSCLKCFG_OSCSRC_SHIFT;
		break;
	case SYSCTL_OSC_RTCOSC:
		osc_hz = SYSCTL_RTCOSC_HZ;
		osc_select = SYSCTL_RSCLKCFG_OSCSRC_RTCOSC << SYSCTL_RSCLKCFG_OSCSRC_SHIFT;
		break;
	case SYSCTL_OSC_MOSC:
		if ((uint32_t)xtal >= (sizeof(xtal_freqs) / sizeof(xtal_freqs[0]))) {
			return 0U;
		}
		osc_hz = xtal_freqs[xtal];
		osc_select = SYSCTL_RSCLKCFG_OSCSRC_MOSC << SYSCTL_RSCLKCFG_OSCSRC_SHIFT;
		if (!sysctl_enable_mosc(xtal)) {
			return 0U;
		}
		break;
	default:
		return 0U;
	}

	SYSCTL_MEMTIM0 = sysctl_memtim_for_freq(SYSCTL_PIOSC_HZ);
	SYSCTL_PLLFREQ0 &= ~SYSCTL_PLLFREQ0_PLLPWR;

	rsclkcfg = SYSCTL_RSCLKCFG &
		~((SYSCTL_RSCLKCFG_OSYSDIV_MASK << SYSCTL_RSCLKCFG_OSYSDIV_SHIFT) |
		  (SYSCTL_RSCLKCFG_OSCSRC_MASK << SYSCTL_RSCLKCFG_OSCSRC_SHIFT) |
		  SYSCTL_RSCLKCFG_USEPLL);
	SYSCTL_RSCLKCFG = rsclkcfg | SYSCTL_RSCLKCFG_MEMTIMU;

	if ((target_hz == 0U) || (target_hz >= osc_hz)) {
		osysdiv = 0U;
	} else {
		osysdiv = (osc_hz / target_hz) - 1U;
		if (osysdiv > SYSCTL_RSCLKCFG_OSYSDIV_MASK) {
			osysdiv = SYSCTL_RSCLKCFG_OSYSDIV_MASK;
		}
	}

	actual_hz = osc_hz / (osysdiv + 1U);
	SYSCTL_MEMTIM0 = sysctl_memtim_for_freq(actual_hz);
	SYSCTL_RSCLKCFG = rsclkcfg | osc_select |
		(osysdiv << SYSCTL_RSCLKCFG_OSYSDIV_SHIFT) |
		SYSCTL_RSCLKCFG_MEMTIMU;

	current_sysclk_hz = actual_hz;
	return actual_hz;
}

/*----------------------------------------------------------------------------*/
/** @brief Return the Currently Configured System Clock Frequency in Hz */
uint32_t sysctl_get_sysclk_hz(void)
{
	return current_sysclk_hz;
}

/*----------------------------------------------------------------------------*/
/** @brief Busy-Wait Delay Loop (3 CPU Cycles per Iteration)
 *
 * @param[in] count Number of 3-cycle loop iterations.
 */
void __attribute__((naked)) sysctl_delay(uint32_t count)
{
	__asm__ volatile (
		"1:\n"
		"	subs	r0, #1\n"
		"	bne	1b\n"
		"	bx	lr\n"
	);
	(void)count;
}

/*----------------------------------------------------------------------------*/
/** @brief Read Sticky Reset Cause Flags (@ref SYSCTL_RESC) */
uint32_t sysctl_get_reset_cause(void)
{
	return SYSCTL_RESC;
}

/*----------------------------------------------------------------------------*/
/** @brief Clear Sticky Reset Cause Flags (@ref SYSCTL_RESC) */
void sysctl_clear_reset_cause(uint32_t causes)
{
	SYSCTL_RESC &= ~causes;
}

/*----------------------------------------------------------------------------*/
/** @brief Configure Alternate Peripheral Clock Source (@ref SYSCTL_ALTCLKCFG) */
void sysctl_set_altclk_src(uint32_t src)
{
	SYSCTL_ALTCLKCFG = src & SYSCTL_ALTCLKCFG_ALTCLK_MASK;
}

/*----------------------------------------------------------------------------*/
/** @brief Configure Divided Clock Output on DIVSCLK Pin */
void sysctl_config_clock_out(uint32_t src, uint8_t div, bool enable)
{
	uint32_t reg = ((src & SYSCTL_DIVSCLK_SRC_MASK) << SYSCTL_DIVSCLK_SRC_SHIFT) |
		((uint32_t)(div > 0U ? (div - 1U) : 0U) & 0xFFU);

	if (enable) {
		reg |= SYSCTL_DIVSCLK_EN;
	}
	SYSCTL_DIVSCLK = reg;
}

#undef _SYSCTL_REG
#undef _SYSCTL_BIT
