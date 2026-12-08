/** @defgroup hapi_defines ROM HAPI Defines
 *
 * @brief <b>TI CC23xx ROM Hard-API (HAPI) Table and Wrappers</b>
 *
 * @ingroup CC23xx_defines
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

#ifndef LIBOPENCM3_CC23XX_HAPI_H
#define LIBOPENCM3_CC23XX_HAPI_H

#include <stddef.h>
#include <stdint.h>

#include <libopencm3/cm3/common.h>
#include <libopencm3/cc23xx/memorymap.h>

/**@{*/

/** Address of the HAPI function pointer table in CC23xx ROM */
#define CC23XX_HAPI_TABLE_ADDR          (ROM_BASE + 0x004CU)

/** Magic key required by ROM HAPI flash erase/program entry points */
#define CC23XX_FLASH_API_KEY            (0xB7E3A08FU)

/** ROM HAPI SHA-256 hash type and status codes */
#define CC23XX_SHA2_HASH_TYPE_256       0U
#define CC23XX_SHA2_STATUS_SUCCESS      ((int_fast16_t)0)
#define CC23XX_SHA2_STATUS_ERROR        ((int_fast16_t)-100)
#define CC23XX_SHA2_STATUS_UNSUPPORTED  ((int_fast16_t)-102)
#define CC23XX_SHA2_STATUS_LEN_TOO_BIG  ((int_fast16_t)-103)
#define CC23XX_SHA2_STATUS_NULL_INPUT   ((int_fast16_t)-104)

/** ROM SHA-256 working state (binary layout mandated by CC23xx ROM) */
struct cc23xx_sha256_ctx {
	uint32_t bits_processed;
	int8_t offset_wb;
	uint8_t reserved[3];
	uint32_t digest[8];
	uint32_t ws[16];
};

/** CC23xx ROM HAPI dispatch table at 0x0F00004C */
struct cc23xx_hapi_table {
	/*  0: Enter standby power state */
	void (*enter_standby)(const uint32_t *copy_list);
	/*  1: Calculate CRC-32 over nbytes at data */
	uint32_t (*crc32)(const uint8_t *data, uint32_t nbytes);
	/*  2: Execute a hardware register copy list */
	void (*apply_copy_list)(const uint32_t *list);
	/*  3: Erase a single main or CCFG flash sector */
	uint32_t (*flash_sector_erase)(uint32_t key, uint32_t sector_addr);
	/*  4: Erase all unprotected sectors in main flash bank */
	uint32_t (*flash_bank_erase)(uint32_t key);
	/*  5: Program bytes into flash (source must not reside in flash) */
	uint32_t (*flash_program)(uint32_t key, const uint8_t *data,
				  uint32_t addr, uint32_t nbytes);
	/*  6: Population count (Hamming weight) */
	uint32_t (*count_bits)(uint32_t word);
	/*  7: SECDED (72,64) encode */
	void (*secded_encode)(uint8_t *parity, const uint64_t *data,
			      uint32_t nwords64);
	/*  8: SECDED (72,64) decode */
	int32_t (*secded_decode)(uint64_t *data, const uint8_t *parity,
				 uint32_t nwords64);
	/*  9: Drop bootloader privileges and jump to CCFG pAppVtor */
	void (*enter_application)(void);
	/* 10: One-shot SHA-256 hash */
	int_fast16_t (*sha256_hash_data)(struct cc23xx_sha256_ctx *ctx,
					 uint32_t hash_type, const void *data,
					 size_t len, uint32_t digest[8]);
	/* 11: Initialize multi-part SHA-256 state */
	int_fast16_t (*sha256_start)(struct cc23xx_sha256_ctx *ctx,
				     uint32_t hash_type);
	/* 12: Feed data into multi-part SHA-256 */
	int_fast16_t (*sha256_add_data)(struct cc23xx_sha256_ctx *ctx,
					const void *data, size_t len);
	/* 13: Finalize multi-part SHA-256 into 32-bit-aligned digest */
	int_fast16_t (*sha256_finalize)(struct cc23xx_sha256_ctx *ctx,
					uint32_t digest[8]);
	/* 14: Perform a full device reset (does not return) */
	void (*reset_device)(void);
	/* 15: Process single SHA-256 message block */
	void (*sha256_process_block)(uint32_t digest[8], uint32_t ws[16]);
	/* 16: Pointer to SHA-256 K256 round constants in ROM */
	const uint32_t (*sha256_k256)[64];
	/* 17: Pointer to SHA-256 initial hash values in ROM */
	const uint32_t (*sha256_init_digest)[8];
	/* 18: Busy-wait delay in microseconds */
	void (*wait_us)(uint32_t us);
	/* 19: Count leading zeros */
	uint32_t (*clz)(uint32_t x);
};

/* NOLINTBEGIN(performance-no-int-to-ptr,clang-diagnostic-int-to-pointer-cast) */
#define CC23XX_HAPI ((const struct cc23xx_hapi_table *)(uintptr_t)CC23XX_HAPI_TABLE_ADDR)
/* NOLINTEND(performance-no-int-to-ptr,clang-diagnostic-int-to-pointer-cast) */

BEGIN_DECLS

static inline void cc23xx_hapi_enter_standby(const uint32_t *copy_list)
{
	CC23XX_HAPI->enter_standby(copy_list);
}

static inline uint32_t cc23xx_hapi_crc32(const uint8_t *data, uint32_t nbytes)
{
	return CC23XX_HAPI->crc32(data, nbytes);
}

static inline void cc23xx_hapi_apply_copy_list(const uint32_t *list)
{
	CC23XX_HAPI->apply_copy_list(list);
}

static inline uint32_t cc23xx_hapi_flash_sector_erase(uint32_t key,
						      uint32_t sector_addr)
{
	return CC23XX_HAPI->flash_sector_erase(key, sector_addr);
}

static inline uint32_t cc23xx_hapi_flash_bank_erase(uint32_t key)
{
	return CC23XX_HAPI->flash_bank_erase(key);
}

static inline uint32_t cc23xx_hapi_flash_program(uint32_t key,
						 const uint8_t *data,
						 uint32_t addr, uint32_t nbytes)
{
	return CC23XX_HAPI->flash_program(key, data, addr, nbytes);
}

static inline uint32_t cc23xx_hapi_count_bits(uint32_t word)
{
	return CC23XX_HAPI->count_bits(word);
}

static inline void cc23xx_hapi_enter_application(void)
{
	CC23XX_HAPI->enter_application();
}

static inline int_fast16_t cc23xx_hapi_sha256_hash_data(
	struct cc23xx_sha256_ctx *ctx, const void *data, size_t len,
	uint32_t digest[8])
{
	return CC23XX_HAPI->sha256_hash_data(ctx, CC23XX_SHA2_HASH_TYPE_256,
					     data, len, digest);
}

static inline int_fast16_t cc23xx_hapi_sha256_start(
	struct cc23xx_sha256_ctx *ctx)
{
	return CC23XX_HAPI->sha256_start(ctx, CC23XX_SHA2_HASH_TYPE_256);
}

static inline int_fast16_t cc23xx_hapi_sha256_add_data(
	struct cc23xx_sha256_ctx *ctx, const void *data, size_t len)
{
	return CC23XX_HAPI->sha256_add_data(ctx, data, len);
}

static inline int_fast16_t cc23xx_hapi_sha256_finalize(
	struct cc23xx_sha256_ctx *ctx, uint32_t digest[8])
{
	return CC23XX_HAPI->sha256_finalize(ctx, digest);
}

static inline void cc23xx_hapi_reset_device(void)
{
	CC23XX_HAPI->reset_device();
}

static inline void cc23xx_hapi_wait_us(uint32_t us)
{
	CC23XX_HAPI->wait_us(us);
}

static inline uint32_t cc23xx_hapi_clz(uint32_t x)
{
	return CC23XX_HAPI->clz(x);
}

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_HAPI_H */
