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
#define HAPI_TABLE_ADDR			(ROM_BASE + 0x004CU)

/** Magic key required by ROM HAPI flash erase/program entry points */
#define HAPI_FLASH_API_KEY		(0xB7E3A08FU)

/** ROM HAPI SHA-256 hash type and status codes */
#define HAPI_SHA2_HASH_TYPE_256		0U
#define HAPI_SHA2_STATUS_SUCCESS	((int32_t)0)
#define HAPI_SHA2_STATUS_ERROR		((int32_t)-100)
#define HAPI_SHA2_STATUS_UNSUPPORTED	((int32_t)-102)
#define HAPI_SHA2_STATUS_LEN_TOO_BIG	((int32_t)-103)
#define HAPI_SHA2_STATUS_NULL_INPUT	((int32_t)-104)

/** ROM SHA-256 working state (binary layout mandated by CC23xx ROM) */
struct hapi_sha256_ctx {
	uint32_t bits_processed;
	int8_t offset_wb;
	uint8_t reserved[3];
	uint32_t digest[8];
	uint32_t ws[16];
};

/** CC23xx ROM HAPI dispatch table at 0x0F00004C */
struct hapi_table {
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
	int32_t (*sha256_hash_data)(struct hapi_sha256_ctx *ctx,
				    uint32_t hash_type, const void *data,
				    size_t len, uint32_t digest[8]);
	/* 11: Initialize multi-part SHA-256 state */
	int32_t (*sha256_start)(struct hapi_sha256_ctx *ctx,
				uint32_t hash_type);
	/* 12: Feed data into multi-part SHA-256 */
	int32_t (*sha256_add_data)(struct hapi_sha256_ctx *ctx,
				   const void *data, size_t len);
	/* 13: Finalize multi-part SHA-256 into 32-bit-aligned digest */
	int32_t (*sha256_finalize)(struct hapi_sha256_ctx *ctx,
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

#define HAPI_TABLE \
	((const struct hapi_table *)(uintptr_t)HAPI_TABLE_ADDR)

BEGIN_DECLS

/** @brief Enter standby via ROM HapiEnterStandby(). */
static inline void hapi_enter_standby(const uint32_t *copy_list)
{
	HAPI_TABLE->enter_standby(copy_list);
}

/** @brief Compute IEEE CRC-32 over @p nbytes of @p data via ROM HAPI. */
static inline uint32_t hapi_crc32(const uint8_t *data, uint32_t nbytes)
{
	return HAPI_TABLE->crc32(data, nbytes);
}

/** @brief Apply a register/RAM copy list via ROM HAPI. */
static inline void hapi_apply_copy_list(const uint32_t *list)
{
	HAPI_TABLE->apply_copy_list(list);
}

/** @brief Erase one flash sector at @p sector_addr via ROM HAPI. */
static inline uint32_t hapi_flash_sector_erase(uint32_t key,
					       uint32_t sector_addr)
{
	return HAPI_TABLE->flash_sector_erase(key, sector_addr);
}

/** @brief Erase the unprotected main flash bank via ROM HAPI. */
static inline uint32_t hapi_flash_bank_erase(uint32_t key)
{
	return HAPI_TABLE->flash_bank_erase(key);
}

/** @brief Program @p nbytes from @p data to flash @p addr via ROM HAPI. */
static inline uint32_t hapi_flash_program(uint32_t key, const uint8_t *data,
					  uint32_t addr, uint32_t nbytes)
{
	return HAPI_TABLE->flash_program(key, data, addr, nbytes);
}

/** @brief Return population count of set bits in @p word via ROM HAPI. */
static inline uint32_t hapi_count_bits(uint32_t word)
{
	return HAPI_TABLE->count_bits(word);
}

/** @brief Lock bootloader protections and enter application via ROM HAPI. */
static inline void hapi_enter_application(void)
{
	HAPI_TABLE->enter_application();
}

/** @brief Compute a single-shot SHA-256 digest via ROM HAPI. */
static inline int32_t hapi_sha256_hash_data(struct hapi_sha256_ctx *ctx,
					    const void *data, size_t len,
					    uint32_t digest[8])
{
	return HAPI_TABLE->sha256_hash_data(ctx, HAPI_SHA2_HASH_TYPE_256, data,
					    len, digest);
}

/** @brief Initialize a multi-part SHA-256 context via ROM HAPI. */
static inline int32_t hapi_sha256_start(struct hapi_sha256_ctx *ctx)
{
	return HAPI_TABLE->sha256_start(ctx, HAPI_SHA2_HASH_TYPE_256);
}

/** @brief Feed @p len bytes of @p data into a SHA-256 context via ROM HAPI. */
static inline int32_t hapi_sha256_add_data(struct hapi_sha256_ctx *ctx,
					   const void *data, size_t len)
{
	return HAPI_TABLE->sha256_add_data(ctx, data, len);
}

/** @brief Finalize a multi-part SHA-256 context into @p digest via ROM HAPI. */
static inline int32_t hapi_sha256_finalize(struct hapi_sha256_ctx *ctx,
					   uint32_t digest[8])
{
	return HAPI_TABLE->sha256_finalize(ctx, digest);
}

/** @brief Perform a full device reset via ROM HAPI (does not return). */
static inline void hapi_reset_device(void)
{
	HAPI_TABLE->reset_device();
}

/** @brief Busy-wait for @p us microseconds via ROM HAPI. */
static inline void hapi_wait_us(uint32_t us)
{
	HAPI_TABLE->wait_us(us);
}

/** @brief Count leading zeros in @p x via ROM HAPI. */
static inline uint32_t hapi_clz(uint32_t x)
{
	return HAPI_TABLE->clz(x);
}

END_DECLS

/**@}*/

#endif /* LIBOPENCM3_CC23XX_HAPI_H */
