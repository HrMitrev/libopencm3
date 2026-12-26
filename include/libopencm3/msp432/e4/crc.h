/** @defgroup crc_defines Cyclic Redundancy Check (CRC) Defines
 *
 * @ingroup MSP432E4xx_defines
 *
 * @brief Defined Constants and Types for the MSP432E4xx Hardware CRC Engine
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

/**@{*/

#ifndef LIBOPENCM3_MSP432_E4_CRC_H
#define LIBOPENCM3_MSP432_E4_CRC_H

#include <libopencm3/cm3/common.h>
#include <libopencm3/msp432/e4/memorymap.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define CRC_CTRL		MMIO32(CRC_BASE + 0x400U)
#define CRC_SEED		MMIO32(CRC_BASE + 0x410U)
#define CRC_DIN			MMIO32(CRC_BASE + 0x414U)
#define CRC_RSLTPP		MMIO32(CRC_BASE + 0x418U)

/* --- CRC_CTRL Values ----------------------------------------------------- */

#define CRC_CTRL_INIT_SEED	(0x0U << 13U)
#define CRC_CTRL_INIT_0		(0x2U << 13U)
#define CRC_CTRL_INIT_1		(0x3U << 13U)
#define CRC_CTRL_SIZE_32	(0x0U << 12U)
#define CRC_CTRL_SIZE_8		(0x1U << 12U)
#define CRC_CTRL_OBR		(1U << 9U)
#define CRC_CTRL_RESINV		(1U << 8U)
#define CRC_CTRL_IBR		(1U << 7U)
#define CRC_CTRL_ENDIAN_SBHW	(0x0U << 4U)
#define CRC_CTRL_ENDIAN_SHW	(0x1U << 4U)
#define CRC_CTRL_ENDIAN_SHWB	(0x2U << 4U)
#define CRC_CTRL_ENDIAN_SB	(0x3U << 4U)
#define CRC_CTRL_TYPE_P8005	0x0U
#define CRC_CTRL_TYPE_P1021	0x1U
#define CRC_CTRL_TYPE_P4C11DB7	0x2U
#define CRC_CTRL_TYPE_P1EDC6F41	0x3U
#define CRC_CTRL_TYPE_TCPCHKSUM	0x8U

BEGIN_DECLS

void crc_config(uint32_t ctrl_flags);
void crc_set_seed(uint32_t seed);
void crc_write_data(uint32_t data);
uint32_t crc_read_result(bool post_processed);
uint32_t crc_calculate_bytes(const uint8_t *data, size_t len,
			     bool post_processed);
uint32_t crc_calculate_words(const uint32_t *data, size_t word_count,
			     bool post_processed);

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_MSP432_E4_CRC_H */
