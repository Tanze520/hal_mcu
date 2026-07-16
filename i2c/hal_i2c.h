/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 tanze.L <2534793694@qq.com>
 *
 * This file is part of hal_mcu, a portable MCU HAL abstraction layer.
 * Licensed under the MIT License. See the LICENSE file in the project root
 * for full license text.
 */

#ifndef __HAL_I2C_H__
#define __HAL_I2C_H__

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#include "hal_types.h"
#include "hal_gpio.h"

/* I2C id defines */
#ifndef I2C_ID_NONE
#undef  I2C_ID_NONE
#define I2C_ID_NONE	0
#endif

#ifndef I2C_ID_MAX
#undef  I2C_ID_MAX
#define I2C_ID_MAX	10
#endif

typedef int8_t I2C_ID; /* i2c1 i2c2 ... */

/* I2C pin defines — use I2C_PIN_NONE if not used, equals GPIO_PIN_NONE */
#ifndef I2C_PIN_NONE
#undef  I2C_PIN_NONE
#define I2C_PIN_NONE	GPIO_PIN_NONE
#endif

/* I2C role defines */
typedef enum {
	I2C_ROLE_INVALID = -1,
	I2C_ROLE_MASTER = 0,
	I2C_ROLE_SLAVE,
} I2C_ROLE;

/* I2C address mode defines */
typedef enum {
	I2C_ADDR_MODE_INVALID = -1,
	I2C_ADDR_MODE_7BIT = 0,
	I2C_ADDR_MODE_10BIT,
} I2C_ADDR_MODE;

/* I2C speed mode defines */
typedef enum {
	I2C_SPEED_INVALID = -1,
	I2C_SPEED_STANDARD = 0,    /* 100 kHz */
	I2C_SPEED_FAST,           /* 400 kHz */
	I2C_SPEED_FAST_PLUS,      /* 1 MHz */
	I2C_SPEED_HIGH_SPEED,     /* 3.4 MHz */
	I2C_SPEED_ULTRA_FAST,     /* 5 MHz, single master write-only */
} I2C_SPEED;

/* I2C addressing format (start sequence) */
typedef enum {
	I2C_START_INVALID = -1,
	I2C_START_WRITE = 0,  /* start + addr + R/W=0 */
	I2C_START_READ,        /* start + addr + R/W=1 */
	I2C_START_NO_ADDR,     /* restart without new addr (for SMBus block / some hw) */
} I2C_START;

/* I2C transfer mode defines */
typedef enum {
	I2C_MODE_INVALID = -1,
	I2C_MODE_POLLING = 0,
	I2C_MODE_INTERRUPT,
	I2C_MODE_DMA,
} I2C_MODE;

/* I2C error flags (bitmask, or-ed together) */
#define I2C_ERR_NONE				0u
#define I2C_ERR_ACK_FAILURE			(1u << 0)  /* no ack from addressed device */
#define I2C_ERR_ARBITRATION_LOST	(1u << 1)
#define I2C_ERR_OVERRUN				(1u << 2)
#define I2C_ERR_PEC_ERROR			(1u << 3)  /* SMBus PEC mismatch */
#define I2C_ERR_TIMEOUT				(1u << 4)
#define I2C_ERR_BUS_ERROR			(1u << 5)  /* misplaced start/stop */
#define I2C_ERR_BUS_LOCKED			(1u << 6)  /* SDA low, needs recovery */
#define I2C_ERR_WRONG_START			(1u << 7)
#define I2C_ERR_TX_FIFO_OVF			(1u << 8)
#define I2C_ERR_RX_FIFO_OVF			(1u << 9)
#define I2C_ERR_NACK_AFTER_ADDR		(1u << 10)
#define I2C_ERR_NACK_AFTER_DATA		(1u << 11)
typedef uint32_t I2C_ERR;

/* I2C status defines */
typedef enum {
	I2C_STATUS_INVALID = -1,
	I2C_STATUS_IDLE = 0,
	I2C_STATUS_TX_BUSY,
	I2C_STATUS_RX_BUSY,
	I2C_STATUS_LISTEN,    /* slave listening for incoming addressing */
	I2C_STATUS_ERROR,
} I2C_STATUS;

/* I2C interrupt event defines */
typedef enum {
	I2C_EVENT_INVALID = -1,
	I2C_EVENT_TX_DONE = 0,        /* a master or slave tx transfer finished */
	I2C_EVENT_TX_RDY,             /* tx fifo can accept more data */
	I2C_EVENT_TX_FIFO_EMPTY,      /* tx fifo drained */
	I2C_EVENT_RX_RDY,             /* rx data available */
	I2C_EVENT_RX_DONE,            /* a master or slave rx transfer finished */
	I2C_EVENT_LISTEN_ADDR,        /* slave: address matched, about to be addressed */
	I2C_EVENT_LISTEN_RX_RDY,      /* slave: data received from master */
	I2C_EVENT_LISTEN_TX_RDY,      /* slave: master requests data (master read) */
	I2C_EVENT_LISTEN_STOP,        /* slave: stop detected, ends current session */
	I2C_EVENT_ADDR_NACK,          /* master: addr was nacked */
	I2C_EVENT_ARBITRATION_LOST,
	I2C_EVENT_BUS_ERROR,
	I2C_EVENT_ERROR,
} I2C_EVENT;

/* I2C callbacks */
typedef void (*I2C_TX_CB)(I2C_ID id, I2C_EVENT event, void *arg);
typedef void (*I2C_RX_CB)(I2C_ID id, I2C_EVENT event, I2C_ERR err, void *arg);
typedef void (*I2C_ERR_CB)(I2C_ID id, I2C_ERR err, void *arg);
/* slave listen callback: triggered on address-match; transfer state for the
 * current session is owned by the driver, use hal_i2c_slave_read/write to
 * move data. */
typedef void (*I2C_LISTEN_CB)(I2C_ID id, I2C_EVENT event, void *arg);

/* I2C pin configuration */
typedef struct {
	GPIO_PIN sda_pin;
	GPIO_PIN scl_pin;
	GPIO_PIN smba_pin;       /* SMBus alert pin, I2C_PIN_NONE if unused */
	bool sda_invert;         /* invert sda polarity */
	bool scl_invert;         /* invert scl polarity */
	bool swap_sda_scl;       /* swap sda/scl pin (some MCUs allow) */
} I2C_PIN_CFG;

/* I2C master timing for clock-stretching / duty tuning */
typedef struct {
	uint32_t clock_hz;              /* actual bus clock, overrides I2C_SPEED when non-zero */
	uint32_t rise_time_ns;          /* SCL rise time, used for timing computation */
	uint32_t fall_time_ns;          /* SCL fall time */
	uint32_t scl_low_period_ns;     /* override low period (0 = from speed) */
	uint32_t scl_high_period_ns;    /* override high period (0 = from speed) */
	uint32_t sda_hold_time_ns;      /* SDA hold time required by some slaves */
	uint32_t data_setup_time_ns;   /* SDA setup time before SCL rising */
	bool enable_clock_stretching;   /* allow slave to hold SCL low */
	uint32_t max_clock_stretch_us;  /* 0 = unlimited */
} I2C_TIMING;

/* I2C master transfer descriptor.
 *
 *  - A pure write:  write_addr/* set, read_addr left NULL, read_len 0.
 *  - A pure read:   write_addr NULL, write_len 0, read_addr set.
 *  - A combined register read: write_addr points to the register/sub-address
 *    bytes, followed by a repeated start and a read of read_len bytes.
 *  - For MCUs that only support simple read or write, the driver will split
 *    a combined transfer into write-then-read internally (with stop in
 *    between) when transfer_without_stop is unsupported. */
typedef struct {
	uint16_t addr;               /* 7-bit (right-aligned) or 10-bit slave address */
	bool is_10bit_addr;          /* true: addr is 10-bit */
	I2C_START start;             /* start condition type (usually WRITE for pure write,
	                                * READ handled internally — set I2C_START_NO_ADDR
	                                * for repeated start without addr byte) */
	const uint8_t *write_buf;     /* bytes to write before read */
	uint32_t write_len;
	uint8_t *read_buf;           /* buffer to receive read bytes */
	uint32_t read_len;
	bool transfer_without_stop;  /* do not send stop at the end → allow chaining
	                                * further transfer via repeated start */
} I2C_MSG;

/* I2C configuration defines */
typedef struct {
	/* role/addressing */
	I2C_ROLE role;
	I2C_ADDR_MODE addr_mode;
	uint16_t own_addr;          /* slave own address (7 or 10 bit, right aligned) */
	uint16_t own_addr2;        /* second own address (dual-address MCUs), 0 = unused */
	uint16_t own_addr_mask;    /* mask applied to own_addr (masked-address wakeup) */
	bool enable_general_call;  /* respond to general call 0x00 */
	bool enable_pec;           /* SMBus packet error check */
	bool enable_smbus;         /* enable SMBus timing/alert features */
	bool enable_wakeup;        /* wake MCU from low-power on address match */

	/* pins */
	I2C_PIN_CFG pins;

	/* bus speed */
	I2C_SPEED speed;
	I2C_TIMING timing;          /* optional detailed timing, clock_hz==0 => use speed */

	/* digital noise filter */
	bool enable_analog_noise_filter;
	bool enable_digital_noise_filter;
	uint8_t digital_filter_dnf_ns; /* 0..15 * clock period on most MCUs */

	/* transfer behaviour */
	I2C_MODE tx_mode;
	I2C_MODE rx_mode;
	bool is_no_stretch;         /* master: do not allow clock stretching */
	bool is_bidir_same_line;     /* ultra-fast / single-master write only mode */

	/* clock-stretch / dma */
	uint32_t dma_tx_fifo_threshold; /* water-mark for tx dma */
	uint32_t dma_rx_fifo_threshold;
} I2C_CFG;

/* init / deinit / config */
int8_t hal_i2c_init(I2C_ID id, I2C_CFG *config);
int8_t hal_i2c_close(I2C_ID id);
int8_t hal_i2c_get_config(I2C_ID id, I2C_CFG *config);

/* per-attribute setters / getters */
int8_t hal_i2c_set_role(I2C_ID id, I2C_ROLE role);
int8_t hal_i2c_get_role(I2C_ID id, I2C_ROLE *role);
int8_t hal_i2c_set_addr_mode(I2C_ID id, I2C_ADDR_MODE addr_mode);
int8_t hal_i2c_get_addr_mode(I2C_ID id, I2C_ADDR_MODE *addr_mode);
int8_t hal_i2c_set_speed(I2C_ID id, I2C_SPEED speed);
int8_t hal_i2c_get_speed(I2C_ID id, I2C_SPEED *speed);
int8_t hal_i2c_set_timing(I2C_ID id, I2C_TIMING *timing);
int8_t hal_i2c_get_timing(I2C_ID id, I2C_TIMING *timing);
int8_t hal_i2c_set_own_addr(I2C_ID id, uint16_t own_addr, uint16_t own_addr2, uint16_t own_addr_mask);
int8_t hal_i2c_get_own_addr(I2C_ID id, uint16_t *own_addr, uint16_t *own_addr2, uint16_t *own_addr_mask);
int8_t hal_i2c_set_general_call(I2C_ID id, bool enable);
int8_t hal_i2c_get_general_call(I2C_ID id, bool *enable);
int8_t hal_i2c_set_pec(I2C_ID id, bool enable);
int8_t hal_i2c_get_pec(I2C_ID id, bool *enable);
int8_t hal_i2c_set_smbus(I2C_ID id, bool enable);
int8_t hal_i2c_get_smbus(I2C_ID id, bool *enable);
int8_t hal_i2c_set_wakeup(I2C_ID id, bool enable);
int8_t hal_i2c_get_wakeup(I2C_ID id, bool *enable);
int8_t hal_i2c_set_noise_filter(I2C_ID id, bool analog, bool digital, uint8_t digital_dnf_ns);
int8_t hal_i2c_get_noise_filter(I2C_ID id, bool *analog, bool *digital, uint8_t *digital_dnf_ns);
int8_t hal_i2c_set_mode(I2C_ID id, I2C_MODE tx_mode, I2C_MODE rx_mode);
int8_t hal_i2c_get_mode(I2C_ID id, I2C_MODE *tx_mode, I2C_MODE *rx_mode);
int8_t hal_i2c_set_clock_stretch(I2C_ID id, bool enable, uint32_t max_stretch_us);
int8_t hal_i2c_get_clock_stretch(I2C_ID id, bool *enable, uint32_t *max_stretch_us);
int8_t hal_i2c_set_dma_threshold(I2C_ID id, uint32_t tx_threshold, uint32_t rx_threshold);
int8_t hal_i2c_get_dma_threshold(I2C_ID id, uint32_t *tx_threshold, uint32_t *rx_threshold);

/* pin remap / polarity */
int8_t hal_i2c_set_pins(I2C_ID id, GPIO_PIN sda_pin, GPIO_PIN scl_pin);
int8_t hal_i2c_set_smba_pin(I2C_ID id, GPIO_PIN smba_pin);
int8_t hal_i2c_set_sda_invert(I2C_ID id, bool invert);
int8_t hal_i2c_set_scl_invert(I2C_ID id, bool invert);
int8_t hal_i2c_set_swap_sda_scl(I2C_ID id, bool swap);

/* =========================================================================
 * Master transfers
 * ========================================================================= */

/* Master blocking API.
 *
 *  - hal_i2c_master_write  : write_buf bytes to addr, then STOP.
 *  - hal_i2c_master_read   : read read_len bytes from addr, then STOP.
 *  - hal_i2c_master_transfer : generic write-then-read transaction; if
 *                              write_len == 0 → pure read; if read_len == 0 →
 *                              pure write; otherwise a repeated-start combined
 *                              transfer; send_stop == false leaves the bus
 *                              non-asserted for the next call. */
int8_t hal_i2c_master_write(I2C_ID id, uint16_t addr, bool is_10bit,
                            uint8_t *write_buf, uint32_t write_len,
                            bool send_stop, uint32_t timeout_ms);
int8_t hal_i2c_master_read(I2C_ID id, uint16_t addr, bool is_10bit,
                           uint8_t *read_buf, uint32_t read_len,
                           bool send_stop, uint32_t timeout_ms);
int8_t hal_i2c_master_transfer(I2C_ID id, I2C_MSG *msg, uint32_t timeout_ms);

/* Master poll for device presence: send addr byte, return _HAL_OK on ACK,
 * _HAL_ERR_* on NACK or bus error. */
int8_t hal_i2c_master_probe(I2C_ID id, uint16_t addr, bool is_10bit, uint32_t timeout_ms);

/* Master async API (interrupt / dma). Completion via I2C_TX_CB / I2C_RX_CB. */
int8_t hal_i2c_master_write_async(I2C_ID id, uint16_t addr, bool is_10bit,
                                  uint8_t *write_buf, uint32_t write_len, bool send_stop);
int8_t hal_i2c_master_read_async(I2C_ID id, uint16_t addr, bool is_10bit,
                                 uint8_t *read_buf, uint32_t read_len, bool send_stop);
int8_t hal_i2c_master_transfer_async(I2C_ID id, I2C_MSG *msg);
int8_t hal_i2c_master_abort(I2C_ID id);

/* Master SMBus helper: read/write a 1-byte register index then data,
 * compute/verify PEC when pec is enabled. */
int8_t hal_i2c_master_write_reg(I2C_ID id, uint16_t addr, bool is_10bit,
                                uint8_t reg, uint8_t *buf, uint32_t len,
                                uint32_t timeout_ms);
int8_t hal_i2c_master_read_reg(I2C_ID id, uint16_t addr, bool is_10bit,
                               uint8_t reg, uint8_t *buf, uint32_t len,
                               uint32_t timeout_ms);
int8_t hal_i2c_master_read_reg16(I2C_ID id, uint16_t addr, bool is_10bit,
                                 uint16_t reg, uint8_t *buf, uint32_t len,
                                 uint32_t timeout_ms);

/* SMBus quick command / byte / block transfer (optional, return
 * _HAL_ERR_NOT_SUPPORTED if the MCU has no SMBus hw). */
int8_t hal_i2c_master_smbus_quick(I2C_ID id, uint16_t addr, bool is_10bit,
                                  uint32_t timeout_ms);
int8_t hal_i2c_master_smbus_byte(I2C_ID id, uint16_t addr, bool is_10bit,
                                 uint8_t code, uint32_t timeout_ms);
int8_t hal_i2c_master_smbus_block_write(I2C_ID id, uint16_t addr, bool is_10bit,
                                       uint8_t cmd, uint8_t *buf, uint32_t len,
                                       uint32_t timeout_ms);
int8_t hal_i2c_master_smbus_block_read(I2C_ID id, uint16_t addr, bool is_10bit,
                                       uint8_t cmd, uint8_t *buf, uint32_t max_len,
                                       uint32_t *out_len, uint32_t timeout_ms);

/* =========================================================================
 * Slave transfers
 * ========================================================================= */

/* Slave listen: enable listening on own_addr/own_addr2; incoming transactions
 * are reported via the I2C_LISTEN_CB. Within a listen event the application
 * moves data via hal_i2c_slave_write / hal_i2c_slave_read. */
int8_t hal_i2c_slave_listen(I2C_ID id, I2C_LISTEN_CB cb, void *arg);
int8_t hal_i2c_slave_stop_listen(I2C_ID id);

/* Slave blocking helpers; usually called from inside I2C_LISTEN_CB after the
 * matching RX_RDY / TX_RDY event.
 *
 * Master-write-to-slave:  driver stores bytes into rx_buf, returns count.
 * Master-read-from-slave: application supplies tx_buf, returns bytes actually
 * transmitted before master switched to NACK. */
int32_t hal_i2c_slave_read(I2C_ID id, uint8_t *rx_buf, uint32_t max_len, uint32_t timeout_ms);
int32_t hal_i2c_slave_write(I2C_ID id, uint8_t *tx_buf, uint32_t len, uint32_t timeout_ms);

/* Slave async helpers driven by the listen callback (driver pulls/pushes). */
int8_t hal_i2c_slave_set_rx_buffer(I2C_ID id, uint8_t *buf, uint32_t len);
int8_t hal_i2c_slave_set_tx_buffer(I2C_ID id, uint8_t *buf, uint32_t len);

/* =========================================================================
 * Status / error / flush
 * ========================================================================= */
I2C_STATUS hal_i2c_get_status(I2C_ID id);
I2C_ERR hal_i2c_get_error(I2C_ID id);
int8_t hal_i2c_clear_error(I2C_ID id);
int8_t hal_i2c_flush(I2C_ID id);

/* Bus state query (idle/busy/locked). 0=idle, 1=busy, 2=locked SDA low */
int8_t hal_i2c_bus_state(I2C_ID id);

/* Send up to 9 SCL clocks to release a stuck SDA line (software bus recovery). */
int8_t hal_i2c_bus_recover(I2C_ID id, uint32_t timeout_ms);

/* =========================================================================
 * Interrupt handlers
 * ========================================================================= */
int8_t hal_i2c_set_tx_handler(I2C_ID id, I2C_TX_CB cb, void *arg);
int8_t hal_i2c_set_rx_handler(I2C_ID id, I2C_RX_CB cb, void *arg);
int8_t hal_i2c_set_err_handler(I2C_ID id, I2C_ERR_CB cb, void *arg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */
#endif /* __HAL_I2C_H__ */