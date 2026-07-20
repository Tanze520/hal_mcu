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

__WEAK int8_t hal_qspi_init(QSPI_ID id, QSPI_CFG *config)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_close(QSPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_get_config(QSPI_ID id, QSPI_CFG *config)
{
	return _HAL_FAIL;
}

/* per-attribute setters / getters */

__WEAK int8_t hal_qspi_set_mode(QSPI_ID id, QSPI_MODE mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_get_mode(QSPI_ID id, QSPI_MODE *mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_set_lines(QSPI_ID id, QSPI_LINES lines)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_get_lines(QSPI_ID id, QSPI_LINES *lines)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_set_clock_mode(QSPI_ID id, QSPI_CLOCK_MODE clock_mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_get_clock_mode(QSPI_ID id, QSPI_CLOCK_MODE *clock_mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_set_ddr(QSPI_ID id, QSPI_DDR ddr)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_get_ddr(QSPI_ID id, QSPI_DDR *ddr)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_set_clock_hz(QSPI_ID id, uint32_t clock_hz)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_get_clock_hz(QSPI_ID id, uint32_t *clock_hz)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_set_timing(QSPI_ID id, QSPI_TIMING *timing)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_get_timing(QSPI_ID id, QSPI_TIMING *timing)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_set_xfer_mode(QSPI_ID id, QSPI_XFER_MODE xfer_mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_get_xfer_mode(QSPI_ID id, QSPI_XFER_MODE *xfer_mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_set_fifo_threshold(QSPI_ID id, uint32_t threshold)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_get_fifo_threshold(QSPI_ID id, uint32_t *threshold)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_set_prefetch(QSPI_ID id, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_get_prefetch(QSPI_ID id, bool *enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_set_cache(QSPI_ID id, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_get_cache(QSPI_ID id, bool *enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_set_wrap(QSPI_ID id, uint8_t wrap_size)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_get_wrap(QSPI_ID id, uint8_t *wrap_size)
{
	return _HAL_FAIL;
}

/* pin remap / polarity */

__WEAK int8_t hal_qspi_set_pins(QSPI_ID id, QSPI_PIN_CFG *pins)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_set_cs_pin(QSPI_ID id, GPIO_PIN cs_pin)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_set_sck_invert(QSPI_ID id, bool invert)
{
	return _HAL_FAIL;
}

/* ===================== Indirect transfers ===================== */

__WEAK int8_t hal_qspi_send_cmd(QSPI_ID id, QSPI_CMD *cmd, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_send_cmd_async(QSPI_ID id, QSPI_CMD *cmd)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_abort(QSPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_read(QSPI_ID id, uint8_t opcode, QSPI_LINES lines,
                            uint32_t addr, QSPI_ADDR_WIDTH addr_width,
                            uint8_t dummy_cycles, uint8_t *buf, uint32_t len,
                            uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_write(QSPI_ID id, uint8_t opcode, QSPI_LINES lines,
                             uint32_t addr, QSPI_ADDR_WIDTH addr_width,
                             const uint8_t *buf, uint32_t len, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_read_async(QSPI_ID id, uint8_t opcode, QSPI_LINES lines,
                                  uint32_t addr, QSPI_ADDR_WIDTH addr_width,
                                  uint8_t dummy_cycles, uint8_t *buf, uint32_t len)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_write_async(QSPI_ID id, uint8_t opcode, QSPI_LINES lines,
                                   uint32_t addr, QSPI_ADDR_WIDTH addr_width,
                                   const uint8_t *buf, uint32_t len)
{
	return _HAL_FAIL;
}

/* ===================== Memory-mapped mode ===================== */

__WEAK int8_t hal_qspi_enable_memory_mapped(QSPI_ID id, QSPI_MEM_MAP *mem)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_disable_memory_mapped(QSPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK bool hal_qspi_is_memory_mapped(QSPI_ID id)
{
	return false;
}

/* ===================== Auto-polling ===================== */

__WEAK int8_t hal_qspi_start_polling(QSPI_ID id, QSPI_POLL *poll, QSPI_POLL_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_stop_polling(QSPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_read_status(QSPI_ID id, uint8_t opcode, QSPI_LINES lines,
                                   uint8_t *status, uint32_t timeout_ms)
{
	return _HAL_FAIL;
}

/* ===================== Status / error / flush ===================== */

__WEAK QSPI_STATUS hal_qspi_get_status(QSPI_ID id)
{
	return QSPI_STATUS_INVALID;
}

__WEAK QSPI_ERR hal_qspi_get_error(QSPI_ID id)
{
	return QSPI_ERR_NONE;
}

__WEAK int8_t hal_qspi_clear_error(QSPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_flush(QSPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_qspi_tx_pending(QSPI_ID id)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_qspi_rx_pending(QSPI_ID id)
{
	return _HAL_FAIL;
}

/* ===================== Interrupt handlers ===================== */

__WEAK int8_t hal_qspi_set_handler(QSPI_ID id, QSPI_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_qspi_set_poll_handler(QSPI_ID id, QSPI_POLL_CB cb, void *arg)
{
	return _HAL_FAIL;
}
