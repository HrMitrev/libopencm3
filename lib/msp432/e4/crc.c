/** @defgroup crc_file Cyclic Redundancy Check (CRC)
 *
 * @ingroup MSP432E4xx
 *
 * @brief libopencm3 MSP432E4xx Hardware CRC Engine Driver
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

#include <libopencm3/msp432/e4/crc.h>
#include <stdbool.h>

void crc_config(uint32_t ctrl_flags)
{
	CRC_CTRL = ctrl_flags;
}

void crc_set_seed(uint32_t seed)
{
	CRC_SEED = seed;
}

void crc_write_data(uint32_t data)
{
	CRC_DIN = data;
}

uint32_t crc_read_result(bool post_processed)
{
	return post_processed ? CRC_RSLTPP : CRC_SEED;
}

uint32_t crc_calculate_bytes(const uint8_t *data, size_t len,
			     bool post_processed)
{
	size_t i;

	for (i = 0U; i < len; i++) {
		CRC_DIN = data[i];
	}
	return crc_read_result(post_processed);
}

uint32_t crc_calculate_words(const uint32_t *data, size_t word_count,
			     bool post_processed)
{
	size_t i;

	for (i = 0U; i < word_count; i++) {
		CRC_DIN = data[i];
	}
	return crc_read_result(post_processed);
}
