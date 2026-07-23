/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 tanze.L <2534793694@qq.com>
 *
 * This file is part of hal_mcu, a portable MCU HAL abstraction layer.
 * Licensed under the MIT License. See the LICENSE file in the project root
 * for full license text.
 */

#ifndef __HAL_GPIO_H__
#define __HAL_GPIO_H__

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#include "hal_types.h"

/* GPIO pin defines */
#ifndef GPIO_PIN_INVALID
#undef  GPIO_PIN_INVALID
#define GPIO_PIN_INVALID			0
#endif

#ifndef GPIO_PIN_MAX
#undef  GPIO_PIN_MAX
#define GPIO_PIN_MAX			0xFFFF
#endif

#ifndef GPIO_PORT_INVALID
#undef  GPIO_PORT_INVALID
#define GPIO_PORT_INVALID			0
#endif

#ifndef GPIO_PORT_MAX
#undef  GPIO_PORT_MAX
#define GPIO_PORT_MAX			0xFF
#endif

#ifndef GPIO_PORT_A
#undef  GPIO_PORT_A
#define GPIO_PORT_A				1
#endif
#ifndef GPIO_PORT_B
#undef  GPIO_PORT_B
#define GPIO_PORT_B				2
#endif
#ifndef GPIO_PORT_C
#undef  GPIO_PORT_C
#define GPIO_PORT_C				3
#endif
#ifndef GPIO_PORT_D
#undef  GPIO_PORT_D
#define GPIO_PORT_D				4
#endif
#ifndef GPIO_PORT_E
#undef  GPIO_PORT_E
#define GPIO_PORT_E				5
#endif
#ifndef GPIO_PORT_F
#undef  GPIO_PORT_F
#define GPIO_PORT_F				6
#endif

#ifndef GPIO_PIN_(port, num)
#undef  GPIO_PIN_(port, num)
#define GPIO_PIN_(port, num)		((int16_t)((port << 8) | (num & 0xFF)))
#endif

typedef int16_t GPIO_PIN;

/* GPIO value defines */
typedef enum {
	GPIO_VAL_LOW = 0,
	GPIO_VAL_HIGH = 1,
} GPIO_VALUE;

/* GPIO mode defines */
typedef enum {
	GPIO_MODE_INVALID = -1,
	GPIO_MODE_INPUT = 0,
	GPIO_MODE_OUTPUT,
	GPIO_MODE_ANALOG,
	GPIO_MODE_INT,
	GPIO_MODE_AF,
} GPIO_MODE;

/* GPIO alternate function defines */
typedef enum {
	GPIO_AF_INVALID = 0,
	GPIO_AF_UART,
	GPIO_AF_I2C,
	GPIO_AF_SPI,
	GPIO_AF_QSPI,
	GPIO_AF_TIMER,
	GPIO_AF_PWM,
	GPIO_AF_ADC,
	GPIO_AF_DAC,
	GPIO_AF_CAN,
	GPIO_AF_ETH,
	GPIO_AF_USB,
	GPIO_AF_SDIO,
	GPIO_AF_LCD,
	GPIO_AF_CAMERA,
} GPIO_AF;

#define GPIO_AF_I2C_SCL 1
#define GPIO_AF_I2C_SDA 2
#define GPIO_AF_SPI_SCK 1
#define GPIO_AF_SPI_MISO 2
#define GPIO_AF_SPI_MOSI 3
#define GPIO_AF_SPI_SS 4
#define GPIO_AF_UART_TX 1
#define GPIO_AF_UART_RX 2
#define GPIO_AF_USB_DM 1
#define GPIO_AF_USB_DP 2
#define GPIO_AF_SDIO_CLK 1
#define GPIO_AF_SDIO_CMD 2
#define GPIO_AF_SDIO_D0 3
#define GPIO_AF_SDIO_D1 4
#define GPIO_AF_SDIO_D2 5
#define GPIO_AF_SDIO_D3 6
#define GPIO_AF_CAN_RX 1
#define GPIO_AF_CAN_TX 2

typedef int8_t GPIO_AF_ID; /* uart1 uart2 ..., i2c1 i2c2 ..., spi1 spi2 ..., ... */
typedef int8_t GPIO_AF_ARG; /* for example: GPIO_AF_I2C_SCL GPIO_AF_I2C_SDA ... */

/* GPIO push-pull or open drain defines */
typedef enum {
	GPIO_PP_OD_INVALID = -1,
	GPIO_PUSHPULL,
	GPIO_OPENDRAIN,
} GPIO_PP_OD;

/* GPIO pull defines */
typedef enum {
	GPIO_PULL_INVALID = -1,
	GPIO_PULL_UP = 0,
	GPIO_PULL_DOWN,
} GPIO_PULL;

/* GPIO speed defines */
typedef enum {
	GPIO_SPEED_INVALID = -1,
	GPIO_SPEED_LOW = 0,
	GPIO_SPEED_MID,
	GPIO_SPEED_HIGH,
	/* more gpio speed */
} GPIO_SPEED;

/* GPIO interrupt defines */
typedef enum {
	GPIO_INTR_TRIG_INVALID = -1,
	GPIO_INTR_TRIG_RISING = 0,
	GPIO_INTR_TRIG_FALLING,
	GPIO_INTR_TRIG_BOTH,
	GPIO_INTR_TRIG_LOW,
	GPIO_INTR_TRIG_HIGH,
} GPIO_INTR_TRIG;

/* GPIO debounce defines */
#define	GPIO_DEBOUNCE_INVALID -1
typedef int8_t GPIO_DEBOUNCE;

/* GPIO configuration defines */
typedef struct {
	GPIO_MODE mode;
	GPIO_PULL pull;
	GPIO_PP_OD pp_od;
	GPIO_SPEED speed;
	GPIO_INTR_TRIG trig;
	GPIO_AF af;
	GPIO_DEBOUNCE debounce;
} GPIO_CFG;

typedef void (*GPIO_INTR_CB)(void *arg);

int8_t hal_gpio_init(GPIO_PIN pin, GPIO_CFG *config);
int8_t hal_gpio_get_config(GPIO_PIN pin, GPIO_CFG *config);

int8_t hal_gpio_set_mode(GPIO_PIN pin, GPIO_MODE mode);
int8_t hal_gpio_get_mode(GPIO_PIN pin, GPIO_MODE *mode);

int8_t hal_gpio_set_pull(GPIO_PIN pin, GPIO_PULL pull);
int8_t hal_gpio_get_pull(GPIO_PIN pin, GPIO_PULL *pull);

int8_t hal_gpio_set_pp_od(GPIO_PIN pin, GPIO_PP_OD pp_od);
int8_t hal_gpio_get_pp_od(GPIO_PIN pin, GPIO_PP_OD *pp_od);

int8_t hal_gpio_set_speed(GPIO_PIN pin, GPIO_SPEED speed);
int8_t hal_gpio_get_speed(GPIO_PIN pin, GPIO_SPEED *speed);

int8_t hal_gpio_set_af(GPIO_PIN pin, GPIO_AF af, GPIO_AF_ID af_id, GPIO_AF_ARG af_arg);
int8_t hal_gpio_get_af(GPIO_PIN pin, GPIO_AF *af, GPIO_AF_ID *af_id, GPIO_AF_ARG *af_arg);

int8_t hal_gpio_set_debounce(GPIO_PIN pin, GPIO_DEBOUNCE debounce);
int8_t hal_gpio_get_debounce(GPIO_PIN pin, GPIO_DEBOUNCE *debounce);

int8_t hal_gpio_write(GPIO_PIN pin, GPIO_VALUE value);
int8_t hal_gpio_read(GPIO_PIN pin);
int8_t hal_gpio_toggle(GPIO_PIN pin);

int8_t hal_gpio_set_interrupt_trigger(GPIO_PIN pin, GPIO_INTR_TRIG trig);
int8_t hal_gpio_get_interrupt_trigger(GPIO_PIN pin, GPIO_INTR_TRIG *trig);
int8_t hal_gpio_set_interrupt_handler(GPIO_PIN pin, GPIO_INTR_CB cb, void *arg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */
#endif /* __HAL_GPIO_H__ */