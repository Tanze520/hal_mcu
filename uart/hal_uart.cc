/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 tanze.L <2534793694@qq.com>
 *
 * This file is part of hal_mcu, a portable MCU HAL abstraction layer.
 * Licensed under the MIT License. See the LICENSE file in the project root
 * for full license text.
 */

#include "hal.h"

/* init / deinit / config */

__WEAK int8_t hal_uart_init(UART_ID id, UART_CFG *config)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_close(UART_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_get_config(UART_ID id, UART_CFG *config)
{
	return _HAL_FAIL;
}

/* per-attribute setters / getters */

__WEAK int8_t hal_uart_set_baudrate(UART_ID id, uint32_t baudrate)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_get_baudrate(UART_ID id, uint32_t *baudrate)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_data_bits(UART_ID id, UART_DATA_BITS data_bits)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_get_data_bits(UART_ID id, UART_DATA_BITS *data_bits)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_stop_bits(UART_ID id, UART_STOP_BITS stop_bits)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_get_stop_bits(UART_ID id, UART_STOP_BITS *stop_bits)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_parity(UART_ID id, UART_PARITY parity)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_get_parity(UART_ID id, UART_PARITY *parity)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_flow_ctrl(UART_ID id, UART_FLOW_CTRL flow_ctrl)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_get_flow_ctrl(UART_ID id, UART_FLOW_CTRL *flow_ctrl)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_word_order(UART_ID id, UART_WORD_ORDER word_order)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_get_word_order(UART_ID id, UART_WORD_ORDER *word_order)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_oversampling(UART_ID id, UART_OVERSAMPLING oversampling)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_get_oversampling(UART_ID id, UART_OVERSAMPLING *oversampling)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_mode(UART_ID id, UART_MODE tx_mode, UART_MODE rx_mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_get_mode(UART_ID id, UART_MODE *tx_mode, UART_MODE *rx_mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_addr_mode(UART_ID id, UART_ADDR_MODE addr_mode, uint8_t addr_value, uint8_t addr_mask)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_get_addr_mode(UART_ID id, UART_ADDR_MODE *addr_mode, uint8_t *addr_value, uint8_t *addr_mask)
{
	return _HAL_FAIL;
}

/* pin remap */

__WEAK int8_t hal_uart_set_pins(UART_ID id, GPIO_PIN txd_pin, GPIO_PIN rxd_pin)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_flow_pins(UART_ID id, GPIO_PIN cts_pin, GPIO_PIN rts_pin)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_modem_pins(UART_ID id, GPIO_PIN dcd_pin, GPIO_PIN dtr_pin, GPIO_PIN dsr_pin, GPIO_PIN ri_pin)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_rs485_de_pin(UART_ID id, GPIO_PIN de_pin, bool de_invert)
{
	return _HAL_FAIL;
}

/* polarity / swap */

__WEAK int8_t hal_uart_set_swap_tx_rx(UART_ID id, bool swap)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_tx_invert(UART_ID id, bool invert)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_rx_invert(UART_ID id, bool invert)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_tx_rts_invert(UART_ID id, bool invert)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_rx_cts_invert(UART_ID id, bool invert)
{
	return _HAL_FAIL;
}

/* pause / resume */

__WEAK int8_t hal_uart_rx_pause(UART_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_rx_resume(UART_ID id)
{
	return _HAL_FAIL;
}

__WEAK bool hal_uart_rx_is_paused(UART_ID id)
{
	return false;
}

__WEAK int8_t hal_uart_tx_pause(UART_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_tx_resume(UART_ID id)
{
	return _HAL_FAIL;
}

__WEAK bool hal_uart_tx_is_paused(UART_ID id)
{
	return false;
}

/* status / error */

__WEAK UART_STATUS hal_uart_tx_status(UART_ID id)
{
	return UART_STATUS_INVALID;
}

__WEAK UART_STATUS hal_uart_rx_status(UART_ID id)
{
	return UART_STATUS_INVALID;
}

__WEAK UART_ERR hal_uart_get_error(UART_ID id)
{
	return UART_ERR_NONE;
}

__WEAK int8_t hal_uart_clear_error(UART_ID id)
{
	return _HAL_FAIL;
}

/* flush */

__WEAK int8_t hal_uart_tx_flush(UART_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_rx_flush(UART_ID id)
{
	return _HAL_FAIL;
}

/* blocking tx / rx */

__WEAK int8_t hal_uart_send_byte(UART_ID id, uint8_t byte)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_send_buffer(UART_ID id, uint8_t *buffer, uint32_t len)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_send_buffer_to(UART_ID id, uint8_t *buffer, uint32_t len, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_recv_byte(UART_ID id, uint8_t *byte)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_recv_byte_to(UART_ID id, uint8_t *byte, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_recv_buffer(UART_ID id, uint8_t *buffer, uint32_t len)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_recv_buffer_to(UART_ID id, uint8_t *buffer, uint32_t len, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

/* async tx / rx (interrupt / dma) */

__WEAK int8_t hal_uart_send_async(UART_ID id, uint8_t *buffer, uint32_t len)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_recv_async(UART_ID id, uint8_t *buffer, uint32_t len)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_abort_send(UART_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_abort_recv(UART_ID id)
{
	return _HAL_FAIL;
}

/* pending count (fifo level) */

__WEAK int32_t hal_uart_tx_pending(UART_ID id)
{
	return _HAL_ERR_NOT_SUPPORTED;
}

__WEAK int32_t hal_uart_rx_pending(UART_ID id)
{
	return _HAL_ERR_NOT_SUPPORTED;
}

/* interrupt handlers */

__WEAK int8_t hal_uart_set_tx_handler(UART_ID id, UART_TX_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_rx_handler(UART_ID id, UART_RX_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_uart_set_err_handler(UART_ID id, UART_ERR_CB cb, void *arg)
{
	return _HAL_FAIL;
}