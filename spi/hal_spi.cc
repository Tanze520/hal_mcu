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

__WEAK int8_t hal_spi_init(SPI_ID id, SPI_CFG *config)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_close(SPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_config(SPI_ID id, SPI_CFG *config)
{
	return _HAL_FAIL;
}

/* per-attribute setters / getters */

__WEAK int8_t hal_spi_set_role(SPI_ID id, SPI_ROLE role)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_role(SPI_ID id, SPI_ROLE *role)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_mode(SPI_ID id, SPI_MODE mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_mode(SPI_ID id, SPI_MODE *mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_cpol(SPI_ID id, SPI_CPOL cpol)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_cpol(SPI_ID id, SPI_CPOL *cpol)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_cpha(SPI_ID id, SPI_CPHA cpha)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_cpha(SPI_ID id, SPI_CPHA *cpha)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_bit_order(SPI_ID id, SPI_BIT_ORDER bit_order)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_bit_order(SPI_ID id, SPI_BIT_ORDER *bit_order)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_data_size(SPI_ID id, SPI_DATA_SIZE data_size)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_data_size(SPI_ID id, SPI_DATA_SIZE *data_size)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_lines(SPI_ID id, SPI_LINES lines)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_lines(SPI_ID id, SPI_LINES *lines)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_ss_mode(SPI_ID id, SPI_SS_MODE ss_mode, uint8_t ss_id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_ss_mode(SPI_ID id, SPI_SS_MODE *ss_mode, uint8_t *ss_id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_speed(SPI_ID id, SPI_SPEED speed_hz)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_speed(SPI_ID id, SPI_SPEED *speed_hz)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_timing(SPI_ID id, SPI_TIMING *timing)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_timing(SPI_ID id, SPI_TIMING *timing)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_half_duplex(SPI_ID id, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_half_duplex(SPI_ID id, bool *enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_three_wire(SPI_ID id, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_three_wire(SPI_ID id, bool *enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_turbo(SPI_ID id, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_turbo(SPI_ID id, bool *enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_crc(SPI_ID id, bool enable, uint16_t poly, uint8_t width)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_crc(SPI_ID id, bool *enable, uint16_t *poly, uint8_t *width)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_xfer_mode(SPI_ID id, SPI_XFER_MODE tx_mode, SPI_XFER_MODE rx_mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_xfer_mode(SPI_ID id, SPI_XFER_MODE *tx_mode, SPI_XFER_MODE *rx_mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_dma_threshold(SPI_ID id, uint32_t tx_threshold, uint32_t rx_threshold)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_get_dma_threshold(SPI_ID id, uint32_t *tx_threshold, uint32_t *rx_threshold)
{
	return _HAL_FAIL;
}

/* pin remap / polarity */

__WEAK int8_t hal_spi_set_pins(SPI_ID id, GPIO_PIN sck_pin, GPIO_PIN mosi_pin, GPIO_PIN miso_pin)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_cs_pin(SPI_ID id, GPIO_PIN cs_pin)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_sck_invert(SPI_ID id, bool invert)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_mosi_invert(SPI_ID id, bool invert)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_miso_invert(SPI_ID id, bool invert)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_swap_miso_mosi(SPI_ID id, bool swap)
{
	return _HAL_FAIL;
}

/* ===================== Chip-select control ===================== */

__WEAK int8_t hal_spi_select(SPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_deselect(SPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_cs_set(SPI_ID id, uint8_t ss_id)
{
	return _HAL_FAIL;
}

/* ===================== Master transfers ===================== */

__WEAK int8_t hal_spi_master_send(SPI_ID id, uint8_t *tx_buf, uint32_t tx_len,
                                  uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_master_recv(SPI_ID id, uint8_t *rx_buf, uint32_t rx_len,
                                  uint8_t dummy_byte, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_master_transfer(SPI_ID id, SPI_MSG *msg, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_master_send_async(SPI_ID id, uint8_t *tx_buf, uint32_t tx_len)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_master_recv_async(SPI_ID id, uint8_t *rx_buf, uint32_t rx_len,
                                        uint8_t dummy_byte)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_master_transfer_async(SPI_ID id, SPI_MSG *msg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_master_abort(SPI_ID id)
{
	return _HAL_FAIL;
}

/* ===================== Slave transfers ===================== */

__WEAK int8_t hal_spi_slave_listen(SPI_ID id, SPI_SLAVE_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_slave_stop_listen(SPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_spi_slave_read(SPI_ID id, uint8_t *rx_buf, uint32_t max_len,
                                  uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_spi_slave_write(SPI_ID id, uint8_t *tx_buf, uint32_t len,
                                   uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_slave_set_rx_buffer(SPI_ID id, uint8_t *buf, uint32_t len)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_slave_set_tx_buffer(SPI_ID id, uint8_t *buf, uint32_t len)
{
	return _HAL_FAIL;
}

/* ===================== Status / error / flush ===================== */

__WEAK SPI_STATUS hal_spi_get_status(SPI_ID id)
{
	return SPI_STATUS_INVALID;
}

__WEAK SPI_ERR hal_spi_get_error(SPI_ID id)
{
	return SPI_ERR_NONE;
}

__WEAK int8_t hal_spi_clear_error(SPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_flush(SPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_spi_tx_pending(SPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_spi_rx_pending(SPI_ID id)
{
	return _HAL_FAIL;
}

/* ===================== Interrupt handlers ===================== */

__WEAK int8_t hal_spi_set_tx_handler(SPI_ID id, SPI_TX_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_rx_handler(SPI_ID id, SPI_RX_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_err_handler(SPI_ID id, SPI_ERR_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_spi_set_slave_handler(SPI_ID id, SPI_SLAVE_CB cb, void *arg)
{
	return _HAL_FAIL;
}
