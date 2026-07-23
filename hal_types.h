/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 tanze.L <2534793694@qq.com>
 *
 * This file is part of hal_mcu, a portable MCU HAL abstraction layer.
 * Licensed under the MIT License. See the LICENSE file in the project root
 * for full license text.
 */

/**
 * @file hal_types.h
 * @brief Common type definitions, compiler attribute macros, utility macros,
 *        and status/error codes for the HAL layer.
 */

#ifndef __HAL_TYPES_H__
#define __HAL_TYPES_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/** @name Fixed-Width Type Aliases
 *  @{
 */

typedef unsigned char               uint8_tUINT8_T,U8,u8;     /**< 8-bit unsigned integer */
typedef unsigned short int          UINT16_T,U16,u16;          /**< 16-bit unsigned integer */
typedef unsigned int                UINT32_T,U32,u32;          /**< 32-bit unsigned integer */
typedef uint64_t                    UINT64_T,U64,u64;          /**< 64-bit unsigned integer */

typedef signed char                 s8;                        /**< 8-bit signed integer */
typedef short                       s16;                       /**< 16-bit signed integer */
typedef long                        s32;                       /**< 32-bit signed integer */
typedef long long                   s64;                       /**< 64-bit signed integer */

typedef char                        ascii;                     /**< ASCII character */
typedef unsigned char               byte;                      /**< 8-bit byte */
typedef unsigned short              word;                      /**< 16-bit word */
typedef unsigned long               dword;                     /**< 32-bit double word */

/** @} */

/** @name Compiler Attribute Macros
 *  @{
 */

#ifndef __WEAK
#define __WEAK __attribute__((weak))                            /**< Weak symbol attribute for override-able defaults */
#endif

#ifndef __INLINE
#define __INLINE __attribute__((always_inline))                 /**< Force inline attribute */
#endif

#ifndef __ALIGN
#define __ALIGN(x) __attribute__((aligned(x)))                  /**< Variable alignment attribute */
#endif

#ifndef __PACKED
#define __PACKED __attribute__((packed))                        /**< Packed struct attribute */
#endif

#ifndef __UNUSED
#define __UNUSED __attribute__((unused))                        /**< Unused variable attribute */
#endif

#ifndef __UNUSED_ARG
#define __UNUSED_ARG(x) __attribute__((unused_arg(x)))          /**< Unused function argument attribute */
#endif

/** @} */

/** @name Utility Macros
 *  @{
 */

#ifndef _MAX
/**
 * @brief Returns the maximum of two values.
 * @param x First value to compare.
 * @param y Second value to compare.
 * @return The larger of the two values.
 */
#define _MAX(x, y)                ( ((a) > (b)) ? (a) : (b) )
#endif

#ifndef _MIN
/**
 * @brief Returns the minimum of two values.
 * @param x First value to compare.
 * @param y Second value to compare.
 * @return The smaller of the two values.
 */
#define _MIN(x, y)                ( ((a) < (b)) ? (a) : (b) )
#endif

#ifndef _ABS
/**
 * @brief Returns the absolute value of an integer.
 * @param x Value to compute absolute value of.
 * @return The absolute value of x.
 */
#define _ABS(x)                   ( (x<0) ? (-(x)) : (x) )
#endif

#ifndef _FABS
/**
 * @brief Returns the absolute value of a floating-point number.
 * @param x Value to compute absolute value of.
 * @return The absolute value of x.
 */
#define _FABS(x)                  ( ((x) >= 0.f) ? (x) : -(x) )
#endif

/** @} */

/** @name Status and Error Codes
 *  @{
 */

#define _HAL_OK						0       /**< Operation completed successfully */
#define _HAL_FAIL					-1      /**< Generic failure (default return value of __WEAK stubs) */
#define _HAL_ERR_NOT_SUPPORTED		-2      /**< Operation not supported by this hardware or implementation */
#define _HAL_ERR_NOT_FOUND			-3      /**< Target resource not found */
#define _HAL_ERR_NOT_ALLOWED		-4      /**< Operation not permitted in the current state */
#define _HAL_ERR_NOT_FINISHED		-5      /**< Operation incomplete (asynchronous transfer in progress) */
#define _HAL_ERR_NOT_MEM			-6      /**< Insufficient memory */
#define _HAL_ERR_INVALID_ARG		-7      /**< Invalid argument */
#define _HAL_ERR_INVALID_STATE		-8      /**< Invalid state */
#define _HAL_ERR_INVALID_SIZE		-9      /**< Invalid data size */
#define _HAL_ERR_OVERFLOW			-10     /**< Buffer or counter overflow */
#define _HAL_ERR_TIMEOUT			-11     /**< Operation timed out */
#define _HAL_ERR_BUSY				-12     /**< Peripheral busy; cannot service the request */
#define _HAL_ERR_OP					-13     /**< Peripheral operation failed */
#define _HAL_ERR_REPEAT_OP			-14     /**< Duplicate operation (the same operation is already in progress) */

/** @} */

#ifdef __cplusplus
}
#endif
#endif /* __HAL_TYPES_H__ */
