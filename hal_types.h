/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 tanze.L <2534793694@qq.com>
 *
 * This file is part of hal_mcu, a portable MCU HAL abstraction layer.
 * Licensed under the MIT License. See the LICENSE file in the project root
 * for full license text.
 */

#ifndef __HAL_TYPES_H__
#define __HAL_TYPES_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

typedef unsigned char               uint8_tUINT8_T,U8,u8;
typedef unsigned short int          UINT16_T,U16,u16;
typedef unsigned int                UINT32_T,U32,u32;
typedef uint64_t                    UINT64_T,U64,u64;

typedef signed char                 s8;
typedef short                       s16;
typedef long                        s32;
typedef long long                   s64;

typedef char                        ascii;
typedef unsigned char               byte;
typedef unsigned short              word;
typedef unsigned long               dword;

#ifndef __WEAK
#define __WEAK __attribute__((weak))
#endif

#ifndef __INLINE
#define __INLINE __attribute__((always_inline))
#endif

#ifndef __ALIGN
#define __ALIGN(x) __attribute__((aligned(x)))
#endif

#ifndef __PACKED
#define __PACKED __attribute__((packed))
#endif

#ifndef __UNUSED
#define __UNUSED __attribute__((unused))
#endif

#ifndef __UNUSED_ARG
#define __UNUSED_ARG(x) __attribute__((unused_arg(x)))
#endif

#ifndef _MAX
#define _MAX(x, y)                ( ((a) > (b)) ? (a) : (b) )
#endif

#ifndef _MIN
#define _MIN(x, y)                ( ((a) < (b)) ? (a) : (b) )
#endif

#ifndef _ABS
#define _ABS(x)                   ( (x<0) ? (-(x)) : (x) )
#endif

#ifndef _FABS
#define _FABS(x)                  ( ((x) >= 0.f) ? (x) : -(x) )
#endif


#define _HAL_OK						0
#define _HAL_FAIL					-1
#define _HAL_ERR_NOT_SUPPORTED		-2
#define _HAL_ERR_NOT_FOUND			-3
#define _HAL_ERR_NOT_ALLOWED		-4
#define _HAL_ERR_NOT_FINISHED		-5
#define _HAL_ERR_NOT_MEM			-6
#define _HAL_ERR_INVALID_ARG		-7
#define _HAL_ERR_INVALID_STATE		-8
#define _HAL_ERR_INVALID_SIZE		-9
#define _HAL_ERR_OVERFLOW			-10
#define _HAL_ERR_TIMEOUT			-11
#define _HAL_ERR_BUSY				-12
#define _HAL_ERR_OP					-13
#define _HAL_ERR_REPEAT_OP			-14


#ifdef __cplusplus
}
#endif
#endif /* __HAL_TYPES_H__ */
