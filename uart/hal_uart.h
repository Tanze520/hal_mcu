/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 tanze.L <2534793694@qq.com>
 *
 * This file is part of hal_mcu, a portable MCU HAL abstraction layer.
 * Licensed under the MIT License. See the LICENSE file in the project root
 * for full license text.
 */

#ifndef __HAL_UART_H__
#define __HAL_UART_H__

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#include "hal_types.h"
#include "hal_gpio.h"

/* UART id defines */
#ifndef UART_ID_INVALID
#undef  UART_ID_INVALID
#define UART_ID_INVALID	0
#endif

#ifndef UART_ID_MAX
#undef  UART_ID_MAX
#define UART_ID_MAX		10
#endif

typedef int8_t UART_ID; /* uart1 uart2 ... */

/* UART pin defines — optional modems pins, use UART_PIN_INVALID if not used */
#ifndef UART_PIN_INVALID
#undef  UART_PIN_INVALID
#define UART_PIN_INVALID	0
#endif

/* UART parity defines */
typedef enum {
	UART_PARITY_INVALID = -1,
	UART_PARITY_NONE = 0,
	UART_PARITY_ODD,
	UART_PARITY_EVEN,
	UART_PARITY_MARK,
	UART_PARITY_SPACE,
} UART_PARITY;

/* UART stop bits defines */
typedef enum {
	UART_STOP_BITS_INVALID = -1,
	UART_STOP_BITS_1 = 0,
	UART_STOP_BITS_0P5,
	UART_STOP_BITS_1P5,
	UART_STOP_BITS_2,
} UART_STOP_BITS;

/* UART data bits defines */
typedef enum {
	UART_DATA_BITS_INVALID = -1,
	UART_DATA_BITS_5 = 5,
	UART_DATA_BITS_6 = 6,
	UART_DATA_BITS_7 = 7,
	UART_DATA_BITS_8 = 8,
	UART_DATA_BITS_9 = 9,
} UART_DATA_BITS;

/* UART flow control defines */
typedef enum {
	UART_FLOW_CTRL_INVALID = -1,
	UART_FLOW_CTRL_NONE = 0,
	UART_FLOW_CTRL_RTS,
	UART_FLOW_CTRL_CTS,
	UART_FLOW_CTRL_RTS_CTS,
} UART_FLOW_CTRL;

/* UART word order (bit order) defines */
typedef enum {
	UART_WORD_ORDER_INVALID = -1,
	UART_WORD_ORDER_LSB = 0,
	UART_WORD_ORDER_MSB,
} UART_WORD_ORDER;

/* UART oversampling defines */
typedef enum {
	UART_OVERSAMPLING_INVALID = -1,
	UART_OVERSAMPLING_16 = 0,
	UART_OVERSAMPLING_8,
} UART_OVERSAMPLING;

/* UART transfer mode defines */
typedef enum {
	UART_MODE_INVALID = -1,
	UART_MODE_POLLING = 0,
	UART_MODE_INTERRUPT,
	UART_MODE_DMA,
} UART_MODE;

/* UART address / 9-bit mode defines */
typedef enum {
	UART_ADDR_MODE_INVALID = -1,
	UART_ADDR_MODE_DISABLE = 0, /* normal data transfer */
	UART_ADDR_MODE_ADDR_MATCH,  /* 9-bit, only accept frames with matched address byte */
	UART_ADDR_MODE_ADDR_MASK,   /* address masked wakeup */
} UART_ADDR_MODE;

/* UART error flags (bitmask, or-ed together) */
#define UART_ERR_NONE			0u
#define UART_ERR_OVERRUN		(1u << 0)
#define UART_ERR_PARITY			(1u << 1)
#define UART_ERR_FRAME			(1u << 2)
#define UART_ERR_NOISE			(1u << 3)
#define UART_ERR_BREAK			(1u << 4)
#define UART_ERR_TX_TIMEOUT		(1u << 5)
#define UART_ERR_RX_TIMEOUT		(1u << 6)
#define UART_ERR_TX_FIFO_OVF	(1u << 7)
#define UART_ERR_RX_FIFO_OVF	(1u << 8)
typedef uint32_t UART_ERR;

/* UART status defines */
typedef enum {
	UART_STATUS_INVALID = -1,
	UART_STATUS_IDLE = 0,
	UART_STATUS_TX_BUSY,
	UART_STATUS_RX_BUSY,
	UART_STATUS_ERROR,
} UART_STATUS;

/* UART interrupt event defines */
typedef enum {
	UART_EVENT_INVALID = -1,
	UART_EVENT_TX_DONE = 0,   /* a tx transfer has finished */
	UART_EVENT_TX_RDY,        /* tx fifo can accept more data */
	UART_EVENT_TX_FIFO_EMPTY, /* tx fifo drained */
	UART_EVENT_RX_RDY,        /* rx data available */
	UART_EVENT_RX_TIMEOUT,    /* rx idle line timeout */
	UART_EVENT_ERROR,         /* error occurred */
} UART_EVENT;

/* UART callbacks */
typedef void (*UART_TX_CB)(UART_ID id, UART_EVENT event, void *arg);
typedef void (*UART_RX_CB)(UART_ID id, UART_EVENT event, UART_ERR err, void *arg);
typedef void (*UART_ERR_CB)(UART_ID id, UART_ERR err, void *arg);

/* UART configuration defines */
typedef struct {
	/* pins, use UART_PIN_INVALID if not used */
	GPIO_PIN txd_pin;
	GPIO_PIN rxd_pin;
	GPIO_PIN cts_pin;
	GPIO_PIN rts_pin;
	GPIO_PIN dcd_pin;
	GPIO_PIN dtr_pin;
	GPIO_PIN dsr_pin;
	GPIO_PIN ri_pin;
	GPIO_PIN rs485_de_pin; /* RS485 direction enable, UART_PIN_INVALID if unused */

	/* line parameters */
	uint32_t baudrate;
	UART_DATA_BITS data_bits;
	UART_STOP_BITS stop_bits;
	UART_PARITY parity;
	UART_FLOW_CTRL flow_ctrl;
	UART_WORD_ORDER word_order;
	UART_OVERSAMPLING oversampling;

	/* transfer behaviour */
	UART_MODE tx_mode;
	UART_MODE rx_mode;
	bool is_half_duplex;
	bool swap_tx_rx;       /* swap tx/rx pin (ESP32 alternative pins etc.) */
	bool tx_invert;        /* invert tx idle/data polarity */
	bool rx_invert;        /* invert rx idle/data polarity */
	bool tx_rts_invert;    /* invert rts output polarity */
	bool rx_cts_invert;    /* invert cts input polarity */
	bool rs485_de_invert;  /* invert rs485 de polarity */

	/* 9-bit / address mode */
	UART_ADDR_MODE addr_mode;
	uint8_t addr_value;     /* address byte to match when addr_mode != DISABLE */
	uint8_t addr_mask;      /* mask applied to addr_value for ADDR_MASK */
} UART_CFG;

/* init / deinit / config */
int8_t hal_uart_init(UART_ID id, UART_CFG *config);
int8_t hal_uart_close(UART_ID id);
int8_t hal_uart_get_config(UART_ID id, UART_CFG *config);

/* per-attribute setters / getters */
int8_t hal_uart_set_baudrate(UART_ID id, uint32_t baudrate);
int8_t hal_uart_get_baudrate(UART_ID id, uint32_t *baudrate);
int8_t hal_uart_set_data_bits(UART_ID id, UART_DATA_BITS data_bits);
int8_t hal_uart_get_data_bits(UART_ID id, UART_DATA_BITS *data_bits);
int8_t hal_uart_set_stop_bits(UART_ID id, UART_STOP_BITS stop_bits);
int8_t hal_uart_get_stop_bits(UART_ID id, UART_STOP_BITS *stop_bits);
int8_t hal_uart_set_parity(UART_ID id, UART_PARITY parity);
int8_t hal_uart_get_parity(UART_ID id, UART_PARITY *parity);
int8_t hal_uart_set_flow_ctrl(UART_ID id, UART_FLOW_CTRL flow_ctrl);
int8_t hal_uart_get_flow_ctrl(UART_ID id, UART_FLOW_CTRL *flow_ctrl);
int8_t hal_uart_set_word_order(UART_ID id, UART_WORD_ORDER word_order);
int8_t hal_uart_get_word_order(UART_ID id, UART_WORD_ORDER *word_order);
int8_t hal_uart_set_oversampling(UART_ID id, UART_OVERSAMPLING oversampling);
int8_t hal_uart_get_oversampling(UART_ID id, UART_OVERSAMPLING *oversampling);
int8_t hal_uart_set_mode(UART_ID id, UART_MODE tx_mode, UART_MODE rx_mode);
int8_t hal_uart_get_mode(UART_ID id, UART_MODE *tx_mode, UART_MODE *rx_mode);
int8_t hal_uart_set_addr_mode(UART_ID id, UART_ADDR_MODE addr_mode, uint8_t addr_value, uint8_t addr_mask);
int8_t hal_uart_get_addr_mode(UART_ID id, UART_ADDR_MODE *addr_mode, uint8_t *addr_value, uint8_t *addr_mask);

/* pin remap */
int8_t hal_uart_set_pins(UART_ID id, GPIO_PIN txd_pin, GPIO_PIN rxd_pin);
int8_t hal_uart_set_flow_pins(UART_ID id, GPIO_PIN cts_pin, GPIO_PIN rts_pin);
int8_t hal_uart_set_modem_pins(UART_ID id, GPIO_PIN dcd_pin, GPIO_PIN dtr_pin, GPIO_PIN dsr_pin, GPIO_PIN ri_pin);
int8_t hal_uart_set_rs485_de_pin(UART_ID id, GPIO_PIN de_pin, bool de_invert);

/* polarity / swap */
int8_t hal_uart_set_swap_tx_rx(UART_ID id, bool swap);
int8_t hal_uart_set_tx_invert(UART_ID id, bool invert);
int8_t hal_uart_set_rx_invert(UART_ID id, bool invert);
int8_t hal_uart_set_tx_rts_invert(UART_ID id, bool invert);
int8_t hal_uart_set_rx_cts_invert(UART_ID id, bool invert);

/* pause / resume */
int8_t hal_uart_rx_pause(UART_ID id);
int8_t hal_uart_rx_resume(UART_ID id);
bool hal_uart_rx_is_paused(UART_ID id);
int8_t hal_uart_tx_pause(UART_ID id);
int8_t hal_uart_tx_resume(UART_ID id);
bool hal_uart_tx_is_paused(UART_ID id);

/* status / error */
UART_STATUS hal_uart_tx_status(UART_ID id);
UART_STATUS hal_uart_rx_status(UART_ID id);
UART_ERR hal_uart_get_error(UART_ID id);
int8_t hal_uart_clear_error(UART_ID id);

/* flush */
int8_t hal_uart_tx_flush(UART_ID id);
int8_t hal_uart_rx_flush(UART_ID id);

/* blocking tx / rx */
int8_t hal_uart_send_byte(UART_ID id, uint8_t byte);
int8_t hal_uart_send_buffer(UART_ID id, uint8_t *buffer, uint32_t len);
int8_t hal_uart_send_buffer_to(UART_ID id, uint8_t *buffer, uint32_t len, uint32_t timeout_ms);
int8_t hal_uart_recv_byte(UART_ID id, uint8_t *byte);
int8_t hal_uart_recv_byte_to(UART_ID id, uint8_t *byte, uint32_t timeout_ms);
int8_t hal_uart_recv_buffer(UART_ID id, uint8_t *buffer, uint32_t len);
int8_t hal_uart_recv_buffer_to(UART_ID id, uint8_t *buffer, uint32_t len, uint32_t timeout_ms);

/* async tx / rx (interrupt / dma) */
int8_t hal_uart_send_async(UART_ID id, uint8_t *buffer, uint32_t len);
int8_t hal_uart_recv_async(UART_ID id, uint8_t *buffer, uint32_t len);
int8_t hal_uart_abort_send(UART_ID id);
int8_t hal_uart_abort_recv(UART_ID id);

/* pending count (fifo level) */
int32_t hal_uart_tx_pending(UART_ID id); /* bytes still to be pushed out */
int32_t hal_uart_rx_pending(UART_ID id); /* bytes available to be read */

/* interrupt handlers */
int8_t hal_uart_set_tx_handler(UART_ID id, UART_TX_CB cb, void *arg);
int8_t hal_uart_set_rx_handler(UART_ID id, UART_RX_CB cb, void *arg);
int8_t hal_uart_set_err_handler(UART_ID id, UART_ERR_CB cb, void *arg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */
#endif /* __HAL_UART_H__ */