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

__WEAK int8_t hal_i2c_init(I2C_ID id, I2C_CFG *config)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_close(I2C_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_config(I2C_ID id, I2C_CFG *config)
{
	return _HAL_FAIL;
}

/* per-attribute setters / getters */

__WEAK int8_t hal_i2c_set_role(I2C_ID id, I2C_ROLE role)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_role(I2C_ID id, I2C_ROLE *role)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_addr_mode(I2C_ID id, I2C_ADDR_MODE addr_mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_addr_mode(I2C_ID id, I2C_ADDR_MODE *addr_mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_speed(I2C_ID id, I2C_SPEED speed_hz)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_speed(I2C_ID id, I2C_SPEED *speed_hz)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_timing(I2C_ID id, I2C_TIMING *timing)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_timing(I2C_ID id, I2C_TIMING *timing)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_own_addr(I2C_ID id, uint16_t own_addr, uint16_t own_addr2, uint16_t own_addr_mask)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_own_addr(I2C_ID id, uint16_t *own_addr, uint16_t *own_addr2, uint16_t *own_addr_mask)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_general_call(I2C_ID id, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_general_call(I2C_ID id, bool *enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_pec(I2C_ID id, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_pec(I2C_ID id, bool *enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_smbus(I2C_ID id, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_smbus(I2C_ID id, bool *enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_wakeup(I2C_ID id, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_wakeup(I2C_ID id, bool *enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_noise_filter(I2C_ID id, bool analog, bool digital, uint8_t digital_dnf_ns)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_noise_filter(I2C_ID id, bool *analog, bool *digital, uint8_t *digital_dnf_ns)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_mode(I2C_ID id, I2C_MODE tx_mode, I2C_MODE rx_mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_mode(I2C_ID id, I2C_MODE *tx_mode, I2C_MODE *rx_mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_clock_stretch(I2C_ID id, bool enable, uint32_t max_stretch_us)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_clock_stretch(I2C_ID id, bool *enable, uint32_t *max_stretch_us)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_dma_threshold(I2C_ID id, uint32_t tx_threshold, uint32_t rx_threshold)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_get_dma_threshold(I2C_ID id, uint32_t *tx_threshold, uint32_t *rx_threshold)
{
	return _HAL_FAIL;
}

/* pin remap / polarity */

__WEAK int8_t hal_i2c_set_pins(I2C_ID id, GPIO_PIN sda_pin, GPIO_PIN scl_pin)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_smba_pin(I2C_ID id, GPIO_PIN smba_pin)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_sda_invert(I2C_ID id, bool invert)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_scl_invert(I2C_ID id, bool invert)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_swap_sda_scl(I2C_ID id, bool swap)
{
	return _HAL_FAIL;
}

/* ===================== Master transfers ===================== */

__WEAK int8_t hal_i2c_master_write(I2C_ID id, uint16_t addr, uint8_t addr_bits,
                                   uint8_t *write_buf, uint32_t write_len,
                                   bool send_stop, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_read(I2C_ID id, uint16_t addr, uint8_t addr_bits,
                                  uint8_t *read_buf, uint32_t read_len,
                                  bool send_stop, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_transfer(I2C_ID id, I2C_MSG *msg, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_probe(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_write_async(I2C_ID id, uint16_t addr, uint8_t addr_bits,
                                         uint8_t *write_buf, uint32_t write_len, bool send_stop)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_read_async(I2C_ID id, uint16_t addr, uint8_t addr_bits,
                                        uint8_t *read_buf, uint32_t read_len, bool send_stop)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_transfer_async(I2C_ID id, I2C_MSG *msg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_abort(I2C_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_write_reg(I2C_ID id, uint16_t addr, uint8_t addr_bits,
                                       uint8_t reg, uint8_t *buf, uint32_t len,
                                       uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_read_reg(I2C_ID id, uint16_t addr, uint8_t addr_bits,
                                      uint8_t reg, uint8_t *buf, uint32_t len,
                                      uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_read_reg16(I2C_ID id, uint16_t addr, uint8_t addr_bits,
                                        uint16_t reg, uint8_t *buf, uint32_t len,
                                        uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_smbus_quick(I2C_ID id, uint16_t addr, uint8_t addr_bits,
                                         uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_smbus_byte(I2C_ID id, uint16_t addr, uint8_t addr_bits,
                                        uint8_t code, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_smbus_block_write(I2C_ID id, uint16_t addr, uint8_t addr_bits,
                                               uint8_t cmd, uint8_t *buf, uint32_t len,
                                               uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_master_smbus_block_read(I2C_ID id, uint16_t addr, uint8_t addr_bits,
                                              uint8_t cmd, uint8_t *buf, uint32_t max_len,
                                              uint32_t *out_len, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

/* ===================== Slave transfers ===================== */

__WEAK int8_t hal_i2c_slave_listen(I2C_ID id, I2C_LISTEN_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_slave_stop_listen(I2C_ID id)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_i2c_slave_read(I2C_ID id, uint8_t *rx_buf, uint32_t max_len, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_i2c_slave_write(I2C_ID id, uint8_t *tx_buf, uint32_t len, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_slave_set_rx_buffer(I2C_ID id, uint8_t *buf, uint32_t len)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_slave_set_tx_buffer(I2C_ID id, uint8_t *buf, uint32_t len)
{
	return _HAL_FAIL;
}

/* ===================== Status / error / flush ===================== */

__WEAK I2C_STATUS hal_i2c_get_status(I2C_ID id)
{
	return I2C_STATUS_INVALID;
}

__WEAK I2C_ERR hal_i2c_get_error(I2C_ID id)
{
	return I2C_ERR_NONE;
}

__WEAK int8_t hal_i2c_clear_error(I2C_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_flush(I2C_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_bus_state(I2C_ID id)
{
	return _HAL_ERR_NOT_SUPPORTED;
}

__WEAK int8_t hal_i2c_bus_recover(I2C_ID id, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

/* ===================== Interrupt handlers ===================== */

__WEAK int8_t hal_i2c_set_tx_handler(I2C_ID id, I2C_TX_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_rx_handler(I2C_ID id, I2C_RX_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_i2c_set_err_handler(I2C_ID id, I2C_ERR_CB cb, void *arg)
{
	return _HAL_FAIL;
}