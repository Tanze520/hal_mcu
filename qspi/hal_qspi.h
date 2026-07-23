/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 tanze.L <2534793694@qq.com>
 *
 * This file is part of hal_mcu, a portable MCU HAL abstraction layer.
 * Licensed under the MIT License. See the LICENSE file in the project root
 * for full license text.
 */

#ifndef __HAL_QSPI_H__
#define __HAL_QSPI_H__

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#include "hal_types.h"
#include "hal_gpio.h"

/* QSPI id defines */
#ifndef QSPI_ID_INVALID
#undef  QSPI_ID_INVALID
#define QSPI_ID_INVALID	0
#endif

#ifndef QSPI_ID_MAX
#undef  QSPI_ID_MAX
#define QSPI_ID_MAX		4
#endif

typedef int8_t QSPI_ID; /* qspi1 qspi2 ... */

/* QSPI pin defines — use QSPI_PIN_INVALID if not used, equals GPIO_PIN_INVALID */
#ifndef QSPI_PIN_INVALID
#undef  QSPI_PIN_INVALID
#define QSPI_PIN_INVALID	GPIO_PIN_INVALID
#endif

/* QSPI operating mode defines */
typedef enum {
	QSPI_MODE_INVALID = -1,
	QSPI_MODE_INDIRECT = 0,       /* indirect: every transfer issued by SW */
	QSPI_MODE_MEMORY_MAPPED,      /* memory-mapped XIP, CPU reads mapped region */
	QSPI_MODE_STATUS_POLLING,     /* auto-poll status register until match */
} QSPI_MODE;

/* QSPI io lines defines (1/2/4/8) */
typedef enum {
	QSPI_LINES_INVALID = -1,
	QSPI_LINES_1 = 1,
	QSPI_LINES_2 = 2,
	QSPI_LINES_4 = 4,
	QSPI_LINES_8 = 8,
} QSPI_LINES;

/* QSPI clock mode defines (CPOL/CPHA combination) */
typedef enum {
	QSPI_CLOCK_MODE_INVALID = -1,
	QSPI_CLOCK_MODE_0 = 0,    /* CPOL=0, CPHA=0 */
	QSPI_CLOCK_MODE_1,        /* CPOL=0, CPHA=1 */
	QSPI_CLOCK_MODE_2,        /* CPOL=1, CPHA=0 */
	QSPI_CLOCK_MODE_3,        /* CPOL=1, CPHA=1 */
} QSPI_CLOCK_MODE;

/* QSPI sampling mode defines (SDR vs DDR) */
typedef enum {
	QSPI_DDR_INVALID = -1,
	QSPI_DDR_SDR = 0,         /* single data rate, sample on one edge */
	QSPI_DDR_DDR,             /* double data rate, sample on both edges  */
} QSPI_DDR;

/* QSPI address width defines */
typedef enum {
	QSPI_ADDR_WIDTH_INVALID = -1,
	QSPI_ADDR_WIDTH_8BIT = 8,
	QSPI_ADDR_WIDTH_16BIT = 16,
	QSPI_ADDR_WIDTH_24BIT = 24,
	QSPI_ADDR_WIDTH_32BIT = 32,
} QSPI_ADDR_WIDTH;

/* QSPI transfer mode defines (how the CPU offloads indirect transfers) */
typedef enum {
	QSPI_XFER_MODE_INVALID = -1,
	QSPI_XFER_MODE_POLLING = 0,
	QSPI_XFER_MODE_INTERRUPT,
	QSPI_XFER_MODE_DMA,
} QSPI_XFER_MODE;

/* QSPI auto-polling match mode defines */
typedef enum {
	QSPI_POLL_MATCH_INVALID = -1,
	QSPI_POLL_MATCH_AND = 0,    /* match when (status & mask) == match */
	QSPI_POLL_MATCH_OR,         /* match when (status & mask) != 0      */
	QSPI_POLL_MATCH_CLR,        /* match when (status & mask) == 0      */
} QSPI_POLL_MATCH_MODE;

/* QSPI error flags (bitmask, or-ed together) */
#define QSPI_ERR_NONE				0u
#define QSPI_ERR_TIMEOUT			(1u << 0)
#define QSPI_ERR_OVERRUN			(1u << 1)
#define QSPI_ERR_UNDERRUN			(1u << 2)
#define QSPI_ERR_FIFO_OVF			(1u << 3)
#define QSPI_ERR_DMA				(1u << 4)
#define QSPI_ERR_ADDR_INVALID		(1u << 5)   /* address outside mapped region */
#define QSPI_ERR_MODE_FAULT			(1u << 6)   /* illegal mode transition      */
#define QSPI_ERR_NOT_READY			(1u << 7)   /* flash busy, command rejected */
#define QSPI_ERR_CMD_TIMEOUT		(1u << 8)   /* indirect command timeout     */
#define QSPI_ERR_PREFETCH			(1u << 9)
#define QSPI_ERR_BUSY				(1u << 10)
typedef uint32_t QSPI_ERR;

/* QSPI status defines */
typedef enum {
	QSPI_STATUS_INVALID = -1,
	QSPI_STATUS_IDLE = 0,
	QSPI_STATUS_BUSY,          /* indirect transfer in progress      */
	QSPI_STATUS_MAPPED,        /* memory-mapped mode active          */
	QSPI_STATUS_POLLING,       /* auto-polling running               */
	QSPI_STATUS_ERROR,
} QSPI_STATUS;

/* QSPI interrupt event defines */
typedef enum {
	QSPI_EVENT_INVALID = -1,
	QSPI_EVENT_CMD_DONE = 0,        /* indirect command finished */
	QSPI_EVENT_TX_DONE,
	QSPI_EVENT_RX_DONE,
	QSPI_EVENT_FIFO_THRESHOLD,      /* fifo reached water-mark    */
	QSPI_EVENT_POLL_MATCH,          /* auto-polling match found   */
	QSPI_EVENT_POLL_TIMEOUT,
	QSPI_EVENT_ERROR,
} QSPI_EVENT;

/* QSPI callbacks */
typedef void (*QSPI_CB)(QSPI_ID id, QSPI_EVENT event, QSPI_ERR err, void *arg);
typedef void (*QSPI_POLL_CB)(QSPI_ID id, QSPI_EVENT event, uint8_t status, void *arg);

/* QSPI pin configuration
 *
 *  - 1-line : only sck, cs, io0 used.
 *  - 2-line : sck, cs, io0, io1 used; io2/io3 unused (also serve as WP/HOLD).
 *  - 4-line : sck, cs, io0..io3 used.
 *  - 8-line : sck, cs, io0..io7 used; dqs optional for DDR strobe. */
typedef struct {
	GPIO_PIN sck_pin;
	GPIO_PIN cs_pin;
	GPIO_PIN io0_pin;       /* MOSI in 1-line */
	GPIO_PIN io1_pin;       /* MISO in 1-line; QSPI_PIN_INVALID if unused */
	GPIO_PIN io2_pin;       /* WP   in 1/2-line; QSPI_PIN_INVALID if unused */
	GPIO_PIN io3_pin;       /* HOLD in 1/2-line; QSPI_PIN_INVALID if unused */
	GPIO_PIN io4_pin;       /* 8-line only */
	GPIO_PIN io5_pin;
	GPIO_PIN io6_pin;
	GPIO_PIN io7_pin;
	GPIO_PIN dqs_pin;       /* data strobe for DDR, QSPI_PIN_INVALID if unused */
	bool sck_invert;
} QSPI_PIN_CFG;

/* QSPI timing for clock / cs / sample delay */
typedef struct {
	uint32_t clock_hz;            /* actual SCK frequency (SDR)         */
	uint32_t ddr_clock_hz;        /* actual SCK frequency (DDR, per-edge) */
	uint32_t cs_lead_ns;          /* CS setup time before first SCK edge  */
	uint32_t cs_trail_ns;         /* CS hold time after last SCK edge     */
	uint32_t cs_inactive_ns;      /* minimum CS inactive interval         */
	uint32_t sample_delay_ns;     /* extra sampling delay                 */
	bool enable_sample_delay;
	bool enable_ddr_hold;         /* extend data hold time for DDR        */
} QSPI_TIMING;

/* QSPI command descriptor — describes one 5-phase transaction:
 *
 *   ┌─────────────┬─────────┬──────────┬───────┬──────┐
 *   │ Instruction │ Address │ Alternate│ Dummy │ Data │
 *   └─────────────┴─────────┴──────────┴───────┴──────┘
 *
 *  - Phases with zero length are skipped.
 *  - inst_lines / addr_lines / alt_lines / data_lines configure per-phase
 *    io width (1/2/4/8).
 *  - dummy_cycles is the number of SCK cycles (not bytes) of wait state.
 *  - Either tx_buf (write) or rx_buf (read) is set, not both.
 *  - keep_cs_active keeps CS asserted to chain the next command. */
typedef struct {
	uint8_t  instruction;          /* command opcode                        */
	QSPI_LINES inst_lines;         /* lines for instruction phase           */

	uint32_t address;              /* 0 ⇒ no address phase                  */
	QSPI_ADDR_WIDTH addr_width;    /* 8/16/24/32-bit                        */
	QSPI_LINES addr_lines;         /* lines for address phase               */

	uint32_t alt;                  /* alternate / mode bytes, right-aligned */
	uint8_t  alt_len;              /* 0 ⇒ no alt phase; 1..4 otherwise      */
	QSPI_LINES alt_lines;          /* lines for alt phase                   */

	uint8_t  dummy_cycles;         /* 0 ⇒ no dummy phase                    */

	const uint8_t *tx_buf;         /* NULL for read commands                */
	uint8_t *rx_buf;               /* NULL for write commands               */
	uint32_t data_len;             /* data phase length in bytes            */
	QSPI_LINES data_lines;         /* lines for data phase                  */

	bool keep_cs_active;           /* keep CS asserted at end (chain) */
} QSPI_CMD;

/* QSPI memory-mapped (XIP) configuration
 *
 *  - read_cmd / write_cmd describe the command template the controller uses
 *    on every CPU access to the mapped region; their data_lines/addr_width
 *    /dummy_cycles must match the flash chip's fast-read opcode requirements.
 *  - mem_base_addr is the CPU-visible base; mem_size the mapped window. */
typedef struct {
	QSPI_CMD read_cmd;             /* template for CPU reads  */
	QSPI_CMD write_cmd;            /* template for CPU writes */
	uint32_t mem_base_addr;        /* mapped base in MCU address space */
	uint32_t mem_size;             /* size of mapped region in bytes   */
	uint32_t timeout_ms;           /* memory-mapped access timeout     */
	bool enable_prefetch;          /* enable prefetch buffer            */
	bool enable_wrap;
	uint8_t wrap_size;             /* 8/16/32/64 byte wrap, 0 = no wrap */
} QSPI_MEM_MAP;

/* QSPI auto-polling configuration
 *
 *  - The controller issues poll_cmd repeatedly (every interval_us) and
 *    compares (status & mask) against match using match_mode. The session
 *    ends on match or timeout. */
typedef struct {
	QSPI_CMD poll_cmd;             /* command to read the status register */
	uint32_t interval_us;          /* poll interval, 0 = hw-default       */
	uint32_t timeout_ms;           /* overall polling timeout             */
	uint8_t mask;                  /* bits to consider                    */
	uint8_t match;                 /* expected value after masking        */
	QSPI_POLL_MATCH_MODE match_mode;
} QSPI_POLL;

/* QSPI configuration defines */
typedef struct {
	/* operating mode */
	QSPI_MODE mode;                /* indirect / memory-mapped / polling  */
	QSPI_LINES lines;              /* default io width                    */
	QSPI_CLOCK_MODE clock_mode;
	QSPI_DDR ddr;                  /* SDR / DDR                           */
	uint32_t clock_hz;             /* actual SCK, 0 = hw-default for mode */

	/* pins / timing */
	QSPI_PIN_CFG pins;
	QSPI_TIMING timing;

	/* transfer behaviour */
	QSPI_XFER_MODE xfer_mode;      /* how indirect transfers are issued   */
	uint32_t fifo_threshold;       /* fifo water-mark for IRQ/DMA         */

	/* prefetch / cache */
	bool enable_prefetch;
	bool enable_cache;             /* some MCUs expose a QSPI cache       */
	uint8_t wrap_size;             /* 0 = no wrap; else 8/16/32/64        */
} QSPI_CFG;

/* init / deinit / config */
int8_t hal_qspi_init(QSPI_ID id, QSPI_CFG *config);
int8_t hal_qspi_close(QSPI_ID id);
int8_t hal_qspi_get_config(QSPI_ID id, QSPI_CFG *config);

/* per-attribute setters / getters */
int8_t hal_qspi_set_mode(QSPI_ID id, QSPI_MODE mode);
int8_t hal_qspi_get_mode(QSPI_ID id, QSPI_MODE *mode);
int8_t hal_qspi_set_lines(QSPI_ID id, QSPI_LINES lines);
int8_t hal_qspi_get_lines(QSPI_ID id, QSPI_LINES *lines);
int8_t hal_qspi_set_clock_mode(QSPI_ID id, QSPI_CLOCK_MODE clock_mode);
int8_t hal_qspi_get_clock_mode(QSPI_ID id, QSPI_CLOCK_MODE *clock_mode);
int8_t hal_qspi_set_ddr(QSPI_ID id, QSPI_DDR ddr);
int8_t hal_qspi_get_ddr(QSPI_ID id, QSPI_DDR *ddr);
int8_t hal_qspi_set_clock_hz(QSPI_ID id, uint32_t clock_hz);
int8_t hal_qspi_get_clock_hz(QSPI_ID id, uint32_t *clock_hz);
int8_t hal_qspi_set_timing(QSPI_ID id, QSPI_TIMING *timing);
int8_t hal_qspi_get_timing(QSPI_ID id, QSPI_TIMING *timing);
int8_t hal_qspi_set_xfer_mode(QSPI_ID id, QSPI_XFER_MODE xfer_mode);
int8_t hal_qspi_get_xfer_mode(QSPI_ID id, QSPI_XFER_MODE *xfer_mode);
int8_t hal_qspi_set_fifo_threshold(QSPI_ID id, uint32_t threshold);
int8_t hal_qspi_get_fifo_threshold(QSPI_ID id, uint32_t *threshold);
int8_t hal_qspi_set_prefetch(QSPI_ID id, bool enable);
int8_t hal_qspi_get_prefetch(QSPI_ID id, bool *enable);
int8_t hal_qspi_set_cache(QSPI_ID id, bool enable);
int8_t hal_qspi_get_cache(QSPI_ID id, bool *enable);
int8_t hal_qspi_set_wrap(QSPI_ID id, uint8_t wrap_size);
int8_t hal_qspi_get_wrap(QSPI_ID id, uint8_t *wrap_size);

/* pin remap / polarity */
int8_t hal_qspi_set_pins(QSPI_ID id, QSPI_PIN_CFG *pins);
int8_t hal_qspi_set_cs_pin(QSPI_ID id, GPIO_PIN cs_pin);
int8_t hal_qspi_set_sck_invert(QSPI_ID id, bool invert);

/* =========================================================================
 * Indirect transfers (QSPI_MODE_INDIRECT)
 * ========================================================================= */

/* Issue one 5-phase command (see QSPI_CMD). Blocking until completion or
 * timeout. The command may be a register read, status read, page program,
 * sector erase, etc. — anything the flash chip understands. */
int8_t hal_qspi_send_cmd(QSPI_ID id, QSPI_CMD *cmd, uint32_t timeout_ms);

/* Async variant; completion reported via QSPI_CB. */
int8_t hal_qspi_send_cmd_async(QSPI_ID id, QSPI_CMD *cmd);

/* Abort the in-progress indirect transfer. */
int8_t hal_qspi_abort(QSPI_ID id);

/* Convenience wrappers for the most common cases (still indirect mode). */
int8_t hal_qspi_read(QSPI_ID id, uint8_t opcode, QSPI_LINES lines,
                     uint32_t addr, QSPI_ADDR_WIDTH addr_width,
                     uint8_t dummy_cycles, uint8_t *buf, uint32_t len,
                     uint32_t timeout_ms);
int8_t hal_qspi_write(QSPI_ID id, uint8_t opcode, QSPI_LINES lines,
                      uint32_t addr, QSPI_ADDR_WIDTH addr_width,
                      const uint8_t *buf, uint32_t len, uint32_t timeout_ms);
int8_t hal_qspi_read_async(QSPI_ID id, uint8_t opcode, QSPI_LINES lines,
                           uint32_t addr, QSPI_ADDR_WIDTH addr_width,
                           uint8_t dummy_cycles, uint8_t *buf, uint32_t len);
int8_t hal_qspi_write_async(QSPI_ID id, uint8_t opcode, QSPI_LINES lines,
                            uint32_t addr, QSPI_ADDR_WIDTH addr_width,
                            const uint8_t *buf, uint32_t len);

/* =========================================================================
 * Memory-mapped mode (XIP)
 * ========================================================================= */

/* Enter memory-mapped mode: the controller starts serving CPU reads/writes
 * to [mem->mem_base_addr, +mem->mem_size) using mem->read_cmd/write_cmd as
 * templates. Returns _HAL_OK on success; until hal_qspi_disable_memory_mapped
 * is called, indirect transfers are rejected. */
int8_t hal_qspi_enable_memory_mapped(QSPI_ID id, QSPI_MEM_MAP *mem);
int8_t hal_qspi_disable_memory_mapped(QSPI_ID id);
bool hal_qspi_is_memory_mapped(QSPI_ID id);

/* =========================================================================
 * Auto-polling (status register)
 * ========================================================================= */

/* Start auto-polling the status register described by poll->poll_cmd. The
 * controller compares (status & mask) vs match using poll->match_mode; on
 * match or timeout the QSPI_POLL_CB is invoked. */
int8_t hal_qspi_start_polling(QSPI_ID id, QSPI_POLL *poll, QSPI_POLL_CB cb, void *arg);
int8_t hal_qspi_stop_polling(QSPI_ID id);

/* One-shot status register read (blocking). Useful for flash busy-wait when
 * the MCU does not support hardware auto-polling. */
int8_t hal_qspi_read_status(QSPI_ID id, uint8_t opcode, QSPI_LINES lines,
                            uint8_t *status, uint32_t timeout_ms);

/* =========================================================================
 * Status / error / flush
 * ========================================================================= */
QSPI_STATUS hal_qspi_get_status(QSPI_ID id);
QSPI_ERR hal_qspi_get_error(QSPI_ID id);
int8_t hal_qspi_clear_error(QSPI_ID id);
int8_t hal_qspi_flush(QSPI_ID id);

/* Pending count (fifo level). Negative values indicate error. */
int32_t hal_qspi_tx_pending(QSPI_ID id); /* bytes still to be pushed out */
int32_t hal_qspi_rx_pending(QSPI_ID id); /* bytes available to be read    */

/* =========================================================================
 * Interrupt handlers
 * ========================================================================= */
int8_t hal_qspi_set_handler(QSPI_ID id, QSPI_CB cb, void *arg);
int8_t hal_qspi_set_poll_handler(QSPI_ID id, QSPI_POLL_CB cb, void *arg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */
#endif /* __HAL_QSPI_H__ */
