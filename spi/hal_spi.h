/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 tanze.L <2534793694@qq.com>
 *
 * This file is part of hal_mcu, a portable MCU HAL abstraction layer.
 * Licensed under the MIT License. See the LICENSE file in the project root
 * for full license text.
 */

#ifndef __HAL_SPI_H__
#define __HAL_SPI_H__

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#include "hal_types.h"
#include "hal_gpio.h"

/* SPI id defines */
#ifndef SPI_ID_INVALID
#undef  SPI_ID_INVALID
#define SPI_ID_INVALID		0
#endif

#ifndef SPI_ID_MAX
#undef  SPI_ID_MAX
#define SPI_ID_MAX		10
#endif

typedef int8_t SPI_ID; /* spi1 spi2 ... */

/* SPI pin defines — use SPI_PIN_INVALID if not used, equals GPIO_PIN_INVALID */
#ifndef SPI_PIN_INVALID
#undef  SPI_PIN_INVALID
#define SPI_PIN_INVALID	GPIO_PIN_INVALID
#endif

/* SPI role defines */
typedef enum {
	SPI_ROLE_INVALID = -1,
	SPI_ROLE_MASTER = 0,
	SPI_ROLE_SLAVE,
} SPI_ROLE;

/* SPI clock mode defines (CPOL/CPHA combination, Motorola modes 0..3) */
typedef enum {
	SPI_MODE_INVALID = -1,
	SPI_MODE_0 = 0,    /* CPOL=0, CPHA=0: idle low, sample on leading  edge */
	SPI_MODE_1,        /* CPOL=0, CPHA=1: idle low, sample on trailing edge */
	SPI_MODE_2,        /* CPOL=1, CPHA=0: idle high, sample on leading  edge */
	SPI_MODE_3,        /* CPOL=1, CPHA=1: idle high, sample on trailing edge */
} SPI_MODE;

/* SPI clock polarity / phase (alternative per-attribute access) */
typedef enum {
	SPI_CPOL_INVALID = -1,
	SPI_CPOL_LOW = 0,   /* idle low  */
	SPI_CPOL_HIGH,      /* idle high */
} SPI_CPOL;

typedef enum {
	SPI_CPHA_INVALID = -1,
	SPI_CPHA_EDGE1 = 0, /* sample on first  SCK edge */
	SPI_CPHA_EDGE2,     /* sample on second SCK edge */
} SPI_CPHA;

/* SPI bit order defines */
typedef enum {
	SPI_BIT_ORDER_INVALID = -1,
	SPI_BIT_ORDER_LSB = 0,
	SPI_BIT_ORDER_MSB,
} SPI_BIT_ORDER;

/* SPI data frame size — bit count of one SPI transfer word.
 *
 *  - Different MCUs / external ICs require different frame widths; the
 *    supported set is hardware-dependent (e.g. STM32 SPI 4-16, ESP32 1-16
 *    arbitrary, HC32 4/8/16/32, some sensors demand 7/9/11 bits). Using a
 *    raw integer lets the caller request any width the connected chip needs;
 *    the adaptation layer validates against the actual hardware capability
 *    and returns _HAL_ERR_NOT_SUPPORTED when the requested width is not
 *    achievable on this MCU.
 *  - 0 ⇒ invalid; the adaptation layer returns _HAL_ERR_INVALID_ARG.
 *  - Typical values: 1..16, 32. */
typedef uint8_t SPI_DATA_SIZE;

/* SPI io lines defines (single / dual / quad half-duplex) */
typedef enum {
	SPI_LINES_INVALID = -1,
	SPI_LINES_SINGLE = 0, /* MOSI + MISO, full-duplex or 3-wire */
	SPI_LINES_DUAL,       /* IO0/IO1 bidirectional, half-duplex */
	SPI_LINES_QUAD,       /* IO0..IO3 bidirectional, half-duplex */
} SPI_LINES;

/* SPI slave-select (chip-select) management defines */
typedef enum {
	SPI_SS_INVALID = -1,
	SPI_SS_AUTO = 0,        /* hardware-driven CS per transfer */
	SPI_SS_SOFT,            /* software CS via hal_spi_select/deselect */
	SPI_SS_HARD_MULTI,      /* multiple hardware CS, cs_id selects one */
} SPI_SS_MODE;

/* SPI bus speed — SCK frequency in Hz.
 *
 *  - SPI clock is a continuous value; the caller may request any frequency
 *    the application requires (e.g. 7.5 MHz, 25 MHz). The adaptation layer
 *    quantizes to the nearest divider the hardware can produce and returns
 *    the actual achieved frequency via hal_spi_get_speed().
 *  - 0 ⇒ invalid; the adaptation layer returns _HAL_ERR_INVALID_ARG.
 *  - For fine-grained per-transfer timing (cs lead/trail, sample delay,
 *    inter-byte gap), use the SPI_TIMING sub-struct. */
typedef uint32_t SPI_SPEED;

/* SPI transfer mode defines */
typedef enum {
	SPI_XFER_MODE_INVALID = -1,
	SPI_XFER_MODE_POLLING = 0,
	SPI_XFER_MODE_INTERRUPT,
	SPI_XFER_MODE_DMA,
} SPI_XFER_MODE;

/* SPI error flags (bitmask, or-ed together) */
#define SPI_ERR_NONE				0u
#define SPI_ERR_OVERRUN				(1u << 0)  /* rx overrun, data lost */
#define SPI_ERR_UNDERRUN			(1u << 1)  /* tx underrun, slave fed garbage */
#define SPI_ERR_CRC					(1u << 2)  /* crc mismatch */
#define SPI_ERR_MODE_FAULT			(1u << 3)  /* master mode fault: NSS driven low while master */
#define SPI_ERR_TIMEOUT				(1u << 4)
#define SPI_ERR_TX_FIFO_OVF			(1u << 5)
#define SPI_ERR_RX_FIFO_OVF		(1u << 6)
#define SPI_ERR_CS_TIMEOUT			(1u << 7)  /* soft CS assert/deassert timed out */
#define SPI_ERR_DMA					(1u << 8)  /* dma transfer error */
#define SPI_ERR_BUSY				(1u << 9)  /* peripheral busy, request rejected */
#define SPI_ERR_NOT_READY			(1u << 10) /* slave not yet addressed / no data */
typedef uint32_t SPI_ERR;

/* SPI status defines */
typedef enum {
	SPI_STATUS_INVALID = -1,
	SPI_STATUS_IDLE = 0,
	SPI_STATUS_TX_BUSY,
	SPI_STATUS_RX_BUSY,
	SPI_STATUS_BUSY,     /* full-duplex transfer in progress */
	SPI_STATUS_LISTEN,   /* slave waiting for master to assert CS */
	SPI_STATUS_ERROR,
} SPI_STATUS;

/* SPI interrupt event defines */
typedef enum {
	SPI_EVENT_INVALID = -1,
	SPI_EVENT_TX_DONE = 0,        /* tx transfer finished */
	SPI_EVENT_TX_RDY,             /* tx fifo can accept more data */
	SPI_EVENT_TX_FIFO_EMPTY,      /* tx fifo drained */
	SPI_EVENT_RX_RDY,             /* rx data available */
	SPI_EVENT_RX_DONE,            /* rx transfer finished */
	SPI_EVENT_CS_ASSERT,          /* slave: CS asserted by master */
	SPI_EVENT_CS_DEASSERT,        /* slave: CS deasserted, transfer ended */
	SPI_EVENT_MODE_FAULT,
	SPI_EVENT_ERROR,
} SPI_EVENT;

/* SPI callbacks */
typedef void (*SPI_TX_CB)(SPI_ID id, SPI_EVENT event, void *arg);
typedef void (*SPI_RX_CB)(SPI_ID id, SPI_EVENT event, SPI_ERR err, void *arg);
typedef void (*SPI_ERR_CB)(SPI_ID id, SPI_ERR err, void *arg);
/* Slave listen callback: triggered on CS assert/deassert; the application
 * moves data within the session via hal_spi_slave_read / hal_spi_slave_write. */
typedef void (*SPI_SLAVE_CB)(SPI_ID id, SPI_EVENT event, void *arg);

/* SPI pin configuration */
typedef struct {
	GPIO_PIN sck_pin;
	GPIO_PIN mosi_pin;     /* SPI_PIN_INVALID in 3-wire / receive-only configs */
	GPIO_PIN miso_pin;     /* SPI_PIN_INVALID in 3-wire / transmit-only configs */
	GPIO_PIN cs_pin;       /* master: hardware CS; SPI_PIN_INVALID for soft CS */
	bool sck_invert;       /* invert sck polarity */
	bool mosi_invert;      /* invert mosi data polarity */
	bool miso_invert;      /* invert miso data polarity */
	bool swap_miso_mosi;   /* swap miso/mosi pins (some MCUs allow) */
} SPI_PIN_CFG;

/* SPI master timing for cs lead/trail, inter-byte gaps, sample delay.
 *
 *  - SCK frequency itself is configured via SPI_CFG.speed_hz (or
 *    hal_spi_set_speed); this struct only carries the secondary timing
 *    parameters that some MCUs expose. */
typedef struct {
	uint32_t cs_lead_ns;          /* CS setup time before first SCK edge */
	uint32_t cs_trail_ns;         /* CS hold time after last SCK edge */
	uint32_t cs_inactive_ns;      /* minimum CS inactive interval between transfers */
	uint32_t inter_byte_ns;       /* delay between consecutive bytes */
	bool enable_sample_delay;     /* sample at half-cycle after the sampling edge */
	uint32_t sample_delay_ns;     /* extra sampling delay, 0 = hw default */
} SPI_TIMING;

/* SPI master/slave transfer descriptor.
 *
 *  - Full-duplex : tx_buf and rx_buf both set, tx_len == rx_len; bytes are
 *                  shifted out on MOSI while bytes are shifted in on MISO.
 *  - Half-duplex tx: rx_buf NULL, rx_len 0; lines may be SPI_LINES_DUAL/QUAD.
 *  - Half-duplex rx: tx_buf NULL, tx_len 0; dummy_byte is sent on MOSI when
 *                    the hardware requires a clock source (master only).
 *  - keep_cs_active == true: do not deassert CS at the end of the transfer,
 *                    allowing the next call to chain onto the same session. */
typedef struct {
	const uint8_t *tx_buf;        /* NULL → transmit dummy_byte */
	uint32_t tx_len;
	uint8_t *rx_buf;              /* NULL → discard received bytes */
	uint32_t rx_len;
	SPI_LINES lines;              /* single / dual / quad for this transfer */
	uint8_t dummy_byte;           /* byte sent when tx_buf is NULL or shorter */
	bool keep_cs_active;          /* keep CS asserted at end (chain support) */
} SPI_MSG;

/* SPI configuration defines */
typedef struct {
	/* role / framing */
	SPI_ROLE role;
	SPI_MODE mode;                /* SPI_MODE_0 .. SPI_MODE_3 */
	SPI_BIT_ORDER bit_order;
	SPI_DATA_SIZE data_size;      /* bit count per SPI word, 0 = invalid      */
	SPI_LINES lines;              /* default line mode for the bus */
	SPI_SS_MODE ss_mode;
	uint8_t ss_id;                /* hardware CS index when ss_mode == SPI_SS_HARD_MULTI */

	/* pins */
	SPI_PIN_CFG pins;

	/* bus speed / timing */
	SPI_SPEED speed_hz;           /* SCK frequency in Hz, 0 = invalid         */
	SPI_TIMING timing;            /* secondary timing (cs lead/trail, ...)  */

	/* transfer behaviour */
	SPI_XFER_MODE tx_mode;
	SPI_XFER_MODE rx_mode;
	bool is_half_duplex;          /* single bidirectional line (3-wire) */
	bool is_three_wire;           /* MOSI used bidirectionally, no MISO */
	bool is_turbo;                /* high-speed drive / fast edges */

	/* crc */
	bool enable_crc;
	uint16_t crc_poly;            /* CRC polynomial, e.g. 0x07 for CRC-8 */
	uint8_t  crc_width;           /* 7 or 8 typically */

	/* dma water-mark */
	uint32_t dma_tx_fifo_threshold;
	uint32_t dma_rx_fifo_threshold;
} SPI_CFG;

/* init / deinit / config */
int8_t hal_spi_init(SPI_ID id, SPI_CFG *config);
int8_t hal_spi_close(SPI_ID id);
int8_t hal_spi_get_config(SPI_ID id, SPI_CFG *config);

/* per-attribute setters / getters */
int8_t hal_spi_set_role(SPI_ID id, SPI_ROLE role);
int8_t hal_spi_get_role(SPI_ID id, SPI_ROLE *role);
int8_t hal_spi_set_mode(SPI_ID id, SPI_MODE mode);
int8_t hal_spi_get_mode(SPI_ID id, SPI_MODE *mode);
int8_t hal_spi_set_cpol(SPI_ID id, SPI_CPOL cpol);
int8_t hal_spi_get_cpol(SPI_ID id, SPI_CPOL *cpol);
int8_t hal_spi_set_cpha(SPI_ID id, SPI_CPHA cpha);
int8_t hal_spi_get_cpha(SPI_ID id, SPI_CPHA *cpha);
int8_t hal_spi_set_bit_order(SPI_ID id, SPI_BIT_ORDER bit_order);
int8_t hal_spi_get_bit_order(SPI_ID id, SPI_BIT_ORDER *bit_order);
int8_t hal_spi_set_data_size(SPI_ID id, SPI_DATA_SIZE data_size);
int8_t hal_spi_get_data_size(SPI_ID id, SPI_DATA_SIZE *data_size);
int8_t hal_spi_set_lines(SPI_ID id, SPI_LINES lines);
int8_t hal_spi_get_lines(SPI_ID id, SPI_LINES *lines);
int8_t hal_spi_set_ss_mode(SPI_ID id, SPI_SS_MODE ss_mode, uint8_t ss_id);
int8_t hal_spi_get_ss_mode(SPI_ID id, SPI_SS_MODE *ss_mode, uint8_t *ss_id);
int8_t hal_spi_set_speed(SPI_ID id, SPI_SPEED speed_hz);
int8_t hal_spi_get_speed(SPI_ID id, SPI_SPEED *speed_hz);
int8_t hal_spi_set_timing(SPI_ID id, SPI_TIMING *timing);
int8_t hal_spi_get_timing(SPI_ID id, SPI_TIMING *timing);
int8_t hal_spi_set_half_duplex(SPI_ID id, bool enable);
int8_t hal_spi_get_half_duplex(SPI_ID id, bool *enable);
int8_t hal_spi_set_three_wire(SPI_ID id, bool enable);
int8_t hal_spi_get_three_wire(SPI_ID id, bool *enable);
int8_t hal_spi_set_turbo(SPI_ID id, bool enable);
int8_t hal_spi_get_turbo(SPI_ID id, bool *enable);
int8_t hal_spi_set_crc(SPI_ID id, bool enable, uint16_t poly, uint8_t width);
int8_t hal_spi_get_crc(SPI_ID id, bool *enable, uint16_t *poly, uint8_t *width);
int8_t hal_spi_set_xfer_mode(SPI_ID id, SPI_XFER_MODE tx_mode, SPI_XFER_MODE rx_mode);
int8_t hal_spi_get_xfer_mode(SPI_ID id, SPI_XFER_MODE *tx_mode, SPI_XFER_MODE *rx_mode);
int8_t hal_spi_set_dma_threshold(SPI_ID id, uint32_t tx_threshold, uint32_t rx_threshold);
int8_t hal_spi_get_dma_threshold(SPI_ID id, uint32_t *tx_threshold, uint32_t *rx_threshold);

/* pin remap / polarity */
int8_t hal_spi_set_pins(SPI_ID id, GPIO_PIN sck_pin, GPIO_PIN mosi_pin, GPIO_PIN miso_pin);
int8_t hal_spi_set_cs_pin(SPI_ID id, GPIO_PIN cs_pin);
int8_t hal_spi_set_sck_invert(SPI_ID id, bool invert);
int8_t hal_spi_set_mosi_invert(SPI_ID id, bool invert);
int8_t hal_spi_set_miso_invert(SPI_ID id, bool invert);
int8_t hal_spi_set_swap_miso_mosi(SPI_ID id, bool swap);

/* =========================================================================
 * Chip-select control (software CS mode)
 * ========================================================================= */

/* Assert / deassert the chip-select line used by this SPI instance.
 *
 *  - hal_spi_select    : drive CS low (active) for the configured cs_pin,
 *                        applying cs_lead_ns timing when supported.
 *  - hal_spi_deselect  : drive CS high (inactive), applying cs_trail_ns.
 *  - hal_spi_cs_set    : in SPI_SS_HARD_MULTI mode, pick which hardware CS
 *                        line will be asserted by the next transfer. */
int8_t hal_spi_select(SPI_ID id);
int8_t hal_spi_deselect(SPI_ID id);
int8_t hal_spi_cs_set(SPI_ID id, uint8_t ss_id);

/* =========================================================================
 * Master transfers
 * ========================================================================= */

/* Master blocking API.
 *
 *  - hal_spi_master_send     : transmit tx_len bytes (full-duplex data on
 *                              MISO is discarded). Returns _HAL_OK on success.
 *  - hal_spi_master_recv     : receive rx_len bytes (transmits dummy_byte on
 *                              MOSI to clock the master reads).
 *  - hal_spi_master_transfer : full-duplex or half-duplex generic transfer
 *                              described by SPI_MSG. tx_len/rx_len may differ;
 *                              the shorter side is padded with dummy_byte. */
int8_t hal_spi_master_send(SPI_ID id, uint8_t *tx_buf, uint32_t tx_len,
                           uint32_t timeout_ms);
int8_t hal_spi_master_recv(SPI_ID id, uint8_t *rx_buf, uint32_t rx_len,
                           uint8_t dummy_byte, uint32_t timeout_ms);
int8_t hal_spi_master_transfer(SPI_ID id, SPI_MSG *msg, uint32_t timeout_ms);

/* Master async API (interrupt / dma). Completion via SPI_TX_CB / SPI_RX_CB. */
int8_t hal_spi_master_send_async(SPI_ID id, uint8_t *tx_buf, uint32_t tx_len);
int8_t hal_spi_master_recv_async(SPI_ID id, uint8_t *rx_buf, uint32_t rx_len,
                                 uint8_t dummy_byte);
int8_t hal_spi_master_transfer_async(SPI_ID id, SPI_MSG *msg);
int8_t hal_spi_master_abort(SPI_ID id);

/* =========================================================================
 * Slave transfers
 * ========================================================================= */

/* Slave listen: enable listening on the configured CS line; CS assert /
 * deassert events are reported via SPI_SLAVE_CB. Within a listen session the
 * application moves data via hal_spi_slave_read / hal_spi_slave_write. */
int8_t hal_spi_slave_listen(SPI_ID id, SPI_SLAVE_CB cb, void *arg);
int8_t hal_spi_slave_stop_listen(SPI_ID id);

/* Slave blocking helpers; usually called from inside SPI_SLAVE_CB after the
 * matching CS_ASSERT event.
 *
 * Master-write-to-slave : driver stores received bytes into rx_buf, returns
 *                         the actual count received before CS deassert.
 * Master-read-from-slave: application supplies tx_buf; returns bytes actually
 *                         shifted out before master deasserted CS. */
int32_t hal_spi_slave_read(SPI_ID id, uint8_t *rx_buf, uint32_t max_len,
                           uint32_t timeout_ms);
int32_t hal_spi_slave_write(SPI_ID id, uint8_t *tx_buf, uint32_t len,
                            uint32_t timeout_ms);

/* Slave async helpers driven by the listen callback (driver pulls/pushes). */
int8_t hal_spi_slave_set_rx_buffer(SPI_ID id, uint8_t *buf, uint32_t len);
int8_t hal_spi_slave_set_tx_buffer(SPI_ID id, uint8_t *buf, uint32_t len);

/* =========================================================================
 * Status / error / flush
 * ========================================================================= */
SPI_STATUS hal_spi_get_status(SPI_ID id);
SPI_ERR hal_spi_get_error(SPI_ID id);
int8_t hal_spi_clear_error(SPI_ID id);
int8_t hal_spi_flush(SPI_ID id);

/* Pending count (fifo level). Negative values indicate error. */
int32_t hal_spi_tx_pending(SPI_ID id); /* bytes still to be pushed out */
int32_t hal_spi_rx_pending(SPI_ID id); /* bytes available to be read */

/* =========================================================================
 * Interrupt handlers
 * ========================================================================= */
int8_t hal_spi_set_tx_handler(SPI_ID id, SPI_TX_CB cb, void *arg);
int8_t hal_spi_set_rx_handler(SPI_ID id, SPI_RX_CB cb, void *arg);
int8_t hal_spi_set_err_handler(SPI_ID id, SPI_ERR_CB cb, void *arg);
int8_t hal_spi_set_slave_handler(SPI_ID id, SPI_SLAVE_CB cb, void *arg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */
#endif /* __HAL_SPI_H__ */
