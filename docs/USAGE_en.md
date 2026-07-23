# hal_mcu Usage & API Reference

> **中文版本**: [USAGE_zh.md](USAGE_zh.md)

This document provides a detailed description of every variable, macro definition, enumeration, structure, callback type, and API function interface across all hal_mcu modules — including function behavior, parameters, and return values.

---

## Table of Contents

- [1. Common Type Definitions (hal_types.h)](#1-common-type-definitions-hal_typesh)
- [2. Top-Level Aggregate Header (hal.h)](#2-top-level-aggregate-header-halh)
- [3. GPIO Module (gpio/hal_gpio.h)](#3-gpio-module-gpiohal_gpioh)
- [4. UART Module (uart/hal_uart.h)](#4-uart-module-uarthal_uarth)
- [5. I2C Module (i2c/hal_i2c.h)](#5-i2c-module-i2chal_i2ch)
- [6. SPI Module (spi/hal_spi.h)](#6-spi-module-spihal_spih)
- [7. QSPI Module (qspi/hal_qspi.h)](#7-qspi-module-qspihal_qspih)
- [8. Timer Module (timer/hal_timer.h)](#8-timer-module-timerhal_timerh)

---

## 1. Common Type Definitions (hal_types.h)

`hal_types.h` provides the common type aliases, compiler-attribute macros, status codes, and utility macros frequently required in cross-platform embedded development. Every macro is guarded by `#ifndef` to prevent redefinition conflicts when the target platform already provides equivalent definitions.

### 1.1 Fixed-Width Type Aliases

| Alias | Equivalent | Description |
| --- | --- | --- |
| `uint8_tUINT8_T` / `U8` / `u8` | `unsigned char` | 8-bit unsigned integer |
| `UINT16_T` / `U16` / `u16` | `unsigned short int` | 16-bit unsigned integer |
| `UINT32_T` / `U32` / `u32` | `unsigned int` | 32-bit unsigned integer |
| `UINT64_T` / `U64` / `u64` | `uint64_t` | 64-bit unsigned integer |
| `s8` | `signed char` | 8-bit signed integer |
| `s16` | `short` | 16-bit signed integer |
| `s32` | `long` | 32-bit signed integer |
| `s64` | `long long` | 64-bit signed integer |

### 1.2 Traditional Width Aliases

| Alias | Equivalent | Description |
| --- | --- | --- |
| `ascii` | `char` | ASCII character |
| `byte` | `unsigned char` | byte |
| `word` | `unsigned short` | word (16-bit) |
| `dword` | `unsigned long` | double word (32-bit) |

### 1.3 Compiler Attribute Macros

| Macro | Expands To | Description |
| --- | --- | --- |
| `__WEAK` | `__attribute__((weak))` | Weak symbol. Default stubs are annotated with this; the strong symbol in the user adaptation layer overrides it at link time |
| `__INLINE` | `__attribute__((always_inline))` | Force inline |
| `__ALIGN(x)` | `__attribute__((aligned(x)))` | Align to `x` bytes |
| `__PACKED` | `__attribute__((packed))` | Remove struct padding, packed layout |
| `__UNUSED` | `__attribute__((unused))` | Suppress compiler warning for possibly-unused variables/functions |
| `__UNUSED_ARG(x)` | `__attribute__((unused_arg(x)))` | Mark a function argument as possibly unused |

> **Compiler compatibility**: The macros above expand to GCC/Clang/armcc syntax. When using IAR or other non-GCC-derived toolchains, redefine these macros in `hal_types.h` according to the target compiler's syntax.

### 1.4 Utility Macros

| Macro | Definition | Description |
| --- | --- | --- |
| `_MAX(x, y)` | Larger of the two | Note: the current implementation body references `(a)`/`(b)`; verify against source when using |
| `_MIN(x, y)` | Smaller of the two | Same note applies |
| `_ABS(x)` | Absolute value | Negates when `x < 0` |
| `_FABS(x)` | Floating-point absolute value | Original value when `x >= 0.f`, otherwise negated |

### 1.5 Status Codes

All `hal_*` functions (with the exception of certain status-query functions) return an `int8_t` status code defined as follows:

| Symbol | Value | Semantics |
| --- | --- | --- |
| `_HAL_OK` | 0 | Operation succeeded |
| `_HAL_FAIL` | -1 | Generic failure (default return value of `__WEAK` stubs) |
| `_HAL_ERR_NOT_SUPPORTED` | -2 | Operation not supported by this hardware or implementation |
| `_HAL_ERR_NOT_FOUND` | -3 | Target resource not found |
| `_HAL_ERR_NOT_ALLOWED` | -4 | Operation not permitted in the current state |
| `_HAL_ERR_NOT_FINISHED` | -5 | Operation incomplete (asynchronous transfer in progress) |
| `_HAL_ERR_NOT_MEM` | -6 | Insufficient memory |
| `_HAL_ERR_INVALID_ARG` | -7 | Invalid argument |
| `_HAL_ERR_INVALID_STATE` | -8 | Invalid state |
| `_HAL_ERR_INVALID_SIZE` | -9 | Invalid data size |
| `_HAL_ERR_OVERFLOW` | -10 | Buffer or counter overflow |
| `_HAL_ERR_TIMEOUT` | -11 | Operation timed out |
| `_HAL_ERR_BUSY` | -12 | Peripheral busy; request rejected |
| `_HAL_ERR_OP` | -13 | Peripheral operation failed |
| `_HAL_ERR_REPEAT_OP` | -14 | Duplicate operation (same operation already in progress) |

---

## 2. Top-Level Aggregate Header (hal.h)

`hal.h` is the only header users need to include. It aggregates `hal_types.h` and the headers of all six peripheral subsystems, wrapped in `extern "C"` for C++ interoperability.

**Included sub-headers**:

| Sub-header | Contents |
| --- | --- |
| `hal_types.h` | Common types, attribute macros, status codes |
| `hal_gpio.h` | GPIO subsystem API |
| `hal_uart.h` | UART subsystem API |
| `hal_i2c.h` | I2C subsystem API |
| `hal_spi.h` | SPI subsystem API |
| `hal_qspi.h` | QSPI subsystem API |
| `hal_timer.h` | Timer subsystem API |

**Usage**:

```c
#include "hal.h"
```

---

## 3. GPIO Module (gpio/hal_gpio.h)

The GPIO subsystem provides pin configuration for input / output / analog / interrupt / alternate-function modes, supporting pull-up / pull-down, push-pull / open-drain, output speed, software debounce, and edge- and level-triggered interrupts.

### 3.1 Macro Definitions

| Macro | Value | Description |
| --- | --- | --- |
| `GPIO_PIN_INVALID` | 0 | Invalid pin |
| `GPIO_PIN_MAX` | 0xFFFF | Upper bound of pin encoding |
| `GPIO_PORT_INVALID` | 0 | Invalid port |
| `GPIO_PORT_MAX` | 0xFF | Upper bound of port encoding |
| `GPIO_PORT_A` | 1 | Port A |
| `GPIO_PORT_B` | 2 | Port B |
| `GPIO_PORT_C` | 3 | Port C |
| `GPIO_PORT_D` | 4 | Port D |
| `GPIO_PORT_E` | 5 | Port E |
| `GPIO_PORT_F` | 6 | Port F |
| `GPIO_PIN_(port, num)` | `((int16_t)((port << 8) \| (num & 0xFF)))` | Compose pin encoding from port number and pin number. High 8 bits = port, low 8 bits = pin number |
| `GPIO_AF_I2C_SCL` | 1 | I2C SCL alternate-function argument |
| `GPIO_AF_I2C_SDA` | 2 | I2C SDA alternate-function argument |
| `GPIO_AF_SPI_SCK` | 1 | SPI SCK alternate-function argument |
| `GPIO_AF_SPI_MISO` | 2 | SPI MISO alternate-function argument |
| `GPIO_AF_SPI_MOSI` | 3 | SPI MOSI alternate-function argument |
| `GPIO_AF_SPI_SS` | 4 | SPI SS alternate-function argument |
| `GPIO_AF_UART_TX` | 1 | UART TX alternate-function argument |
| `GPIO_AF_UART_RX` | 2 | UART RX alternate-function argument |
| `GPIO_AF_USB_DM` | 1 | USB DM alternate-function argument |
| `GPIO_AF_USB_DP` | 2 | USB DP alternate-function argument |
| `GPIO_AF_SDIO_CLK` | 1 | SDIO CLK alternate-function argument |
| `GPIO_AF_SDIO_CMD` | 2 | SDIO CMD alternate-function argument |
| `GPIO_AF_SDIO_D0` ~ `GPIO_AF_SDIO_D3` | 3 ~ 6 | SDIO D0–D3 alternate-function arguments |
| `GPIO_AF_CAN_RX` | 1 | CAN RX alternate-function argument |
| `GPIO_AF_CAN_TX` | 2 | CAN TX alternate-function argument |
| `GPIO_DEBOUNCE_INVALID` | -1 | Invalid debounce value |

### 3.2 Type Definitions

| Type | Base | Description |
| --- | --- | --- |
| `GPIO_PIN` | `int16_t` | Pin encoding, produced by `GPIO_PIN_()` |
| `GPIO_AF_ID` | `int8_t` | Alternate-function instance index (e.g., uart1, i2c2, spi1) |
| `GPIO_AF_ARG` | `int8_t` | Alternate-function argument (e.g., `GPIO_AF_I2C_SCL`, `GPIO_AF_SPI_MOSI`) |
| `GPIO_DEBOUNCE` | `int8_t` | Debounce configuration value |

### 3.3 Enumerations

#### GPIO_VALUE — Pin Level

| Enumerator | Value | Description |
| --- | --- | --- |
| `GPIO_VAL_LOW` | 0 | Low level |
| `GPIO_VAL_HIGH` | 1 | High level |

#### GPIO_MODE — Pin Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `GPIO_MODE_INVALID` | -1 | Invalid |
| `GPIO_MODE_INPUT` | 0 | Input |
| `GPIO_MODE_OUTPUT` | 1 | Output |
| `GPIO_MODE_ANALOG` | 2 | Analog |
| `GPIO_MODE_INT` | 3 | Interrupt input |
| `GPIO_MODE_AF` | 4 | Alternate function |

#### GPIO_AF — Alternate-Function Category

| Enumerator | Value | Description |
| --- | --- | --- |
| `GPIO_AF_INVALID` | 0 | None |
| `GPIO_AF_UART` | 1 | UART |
| `GPIO_AF_I2C` | 2 | I2C |
| `GPIO_AF_SPI` | 3 | SPI |
| `GPIO_AF_QSPI` | 4 | QSPI |
| `GPIO_AF_TIMER` | 5 | Timer |
| `GPIO_AF_PWM` | 6 | PWM |
| `GPIO_AF_ADC` | 7 | ADC |
| `GPIO_AF_DAC` | 8 | DAC |
| `GPIO_AF_CAN` | 9 | CAN |
| `GPIO_AF_ETH` | 10 | Ethernet |
| `GPIO_AF_USB` | 11 | USB |
| `GPIO_AF_SDIO` | 12 | SDIO |
| `GPIO_AF_LCD` | 13 | LCD |
| `GPIO_AF_CAMERA` | 14 | Camera |

#### GPIO_PP_OD — Output Type

| Enumerator | Value | Description |
| --- | --- | --- |
| `GPIO_PP_OD_INVALID` | -1 | Invalid |
| `GPIO_PUSHPULL` | 0 | Push-pull |
| `GPIO_OPENDRAIN` | 1 | Open-drain |

#### GPIO_PULL — Pull Configuration

| Enumerator | Value | Description |
| --- | --- | --- |
| `GPIO_PULL_INVALID` | -1 | Invalid |
| `GPIO_PULL_UP` | 0 | Pull-up |
| `GPIO_PULL_DOWN` | 1 | Pull-down |

#### GPIO_SPEED — Output Speed

| Enumerator | Value | Description |
| --- | --- | --- |
| `GPIO_SPEED_INVALID` | -1 | Invalid |
| `GPIO_SPEED_LOW` | 0 | Low speed |
| `GPIO_SPEED_MID` | 1 | Medium speed |
| `GPIO_SPEED_HIGH` | 2 | High speed |

#### GPIO_INTR_TRIG — Interrupt Trigger

| Enumerator | Value | Description |
| --- | --- | --- |
| `GPIO_INTR_TRIG_INVALID` | -1 | Invalid |
| `GPIO_INTR_TRIG_RISING` | 0 | Rising edge |
| `GPIO_INTR_TRIG_FALLING` | 1 | Falling edge |
| `GPIO_INTR_TRIG_BOTH` | 2 | Both edges |
| `GPIO_INTR_TRIG_LOW` | 3 | Low level |
| `GPIO_INTR_TRIG_HIGH` | 4 | High level |

### 3.4 Structures

#### GPIO_CFG — GPIO Configuration

| Field | Type | Description |
| --- | --- | --- |
| `mode` | `GPIO_MODE` | Pin mode |
| `pull` | `GPIO_PULL` | Pull configuration |
| `pp_od` | `GPIO_PP_OD` | Push-pull / open-drain |
| `speed` | `GPIO_SPEED` | Output speed |
| `trig` | `GPIO_INTR_TRIG` | Interrupt trigger |
| `af` | `GPIO_AF` | Alternate-function category |
| `debounce` | `GPIO_DEBOUNCE` | Debounce configuration |

### 3.5 Callback Types

| Type | Signature | Description |
| --- | --- | --- |
| `GPIO_INTR_CB` | `void (*)(void *arg)` | GPIO interrupt callback. `arg` is the user-supplied context passed at registration |

### 3.6 API Functions

#### hal_gpio_init

```c
int8_t hal_gpio_init(GPIO_PIN pin, GPIO_CFG *config);
```
- **Purpose**: Initialize the specified pin according to `config`
- **Parameters**:
  - `pin`: Pin encoding, produced by `GPIO_PIN_()`
  - `config`: Pointer to a `GPIO_CFG` configuration structure
- **Return**: `_HAL_OK` on success; `_HAL_FAIL` or other `_HAL_ERR_*` on failure

#### hal_gpio_get_config

```c
int8_t hal_gpio_get_config(GPIO_PIN pin, GPIO_CFG *config);
```
- **Purpose**: Retrieve the current configuration of the specified pin
- **Parameters**:
  - `pin`: Pin encoding
  - `config`: Output, filled with the current configuration
- **Return**: `_HAL_OK` on success; negative on failure

#### hal_gpio_set_mode / hal_gpio_get_mode

```c
int8_t hal_gpio_set_mode(GPIO_PIN pin, GPIO_MODE mode);
int8_t hal_gpio_get_mode(GPIO_PIN pin, GPIO_MODE *mode);
```
- **Purpose**: Set / get the pin mode
- **Parameters**: `mode` — the mode to set / output
- **Return**: `_HAL_OK` on success; negative on failure

#### hal_gpio_set_pull / hal_gpio_get_pull

```c
int8_t hal_gpio_set_pull(GPIO_PIN pin, GPIO_PULL pull);
int8_t hal_gpio_get_pull(GPIO_PIN pin, GPIO_PULL *pull);
```
- **Purpose**: Set / get the pull configuration
- **Return**: `_HAL_OK` on success; negative on failure

#### hal_gpio_set_pp_od / hal_gpio_get_pp_od

```c
int8_t hal_gpio_set_pp_od(GPIO_PIN pin, GPIO_PP_OD pp_od);
int8_t hal_gpio_get_pp_od(GPIO_PIN pin, GPIO_PP_OD *pp_od);
```
- **Purpose**: Set / get push-pull / open-drain mode
- **Return**: `_HAL_OK` on success; negative on failure

#### hal_gpio_set_speed / hal_gpio_get_speed

```c
int8_t hal_gpio_set_speed(GPIO_PIN pin, GPIO_SPEED speed);
int8_t hal_gpio_get_speed(GPIO_PIN pin, GPIO_SPEED *speed);
```
- **Purpose**: Set / get the output speed
- **Return**: `_HAL_OK` on success; negative on failure

#### hal_gpio_set_af / hal_gpio_get_af

```c
int8_t hal_gpio_set_af(GPIO_PIN pin, GPIO_AF af, GPIO_AF_ID af_id, GPIO_AF_ARG af_arg);
int8_t hal_gpio_get_af(GPIO_PIN pin, GPIO_AF *af, GPIO_AF_ID *af_id, GPIO_AF_ARG *af_arg);
```
- **Purpose**: Set / get the alternate function. `af` is the peripheral category, `af_id` is the instance index (e.g., UART1 = 1), `af_arg` is the pin role (e.g., `GPIO_AF_UART_TX`)
- **Return**: `_HAL_OK` on success; negative on failure

#### hal_gpio_set_debounce / hal_gpio_get_debounce

```c
int8_t hal_gpio_set_debounce(GPIO_PIN pin, GPIO_DEBOUNCE debounce);
int8_t hal_gpio_get_debounce(GPIO_PIN pin, GPIO_DEBOUNCE *debounce);
```
- **Purpose**: Set / get the debounce configuration
- **Return**: `_HAL_OK` on success; negative on failure

#### hal_gpio_write

```c
int8_t hal_gpio_write(GPIO_PIN pin, GPIO_VALUE value);
```
- **Purpose**: Write a level to an output pin
- **Parameters**: `value` — `GPIO_VAL_HIGH` or `GPIO_VAL_LOW`
- **Return**: `_HAL_OK` on success; negative on failure

#### hal_gpio_read

```c
int8_t hal_gpio_read(GPIO_PIN pin);
```
- **Purpose**: Read the pin level (note: the return value is a status code; see the header design note for how the level is obtained)
- **Return**: `_HAL_OK` on success; negative on failure

#### hal_gpio_toggle

```c
int8_t hal_gpio_toggle(GPIO_PIN pin);
```
- **Purpose**: Toggle the pin output level
- **Return**: `_HAL_OK` on success; negative on failure

#### hal_gpio_set_interrupt_trigger / hal_gpio_get_interrupt_trigger

```c
int8_t hal_gpio_set_interrupt_trigger(GPIO_PIN pin, GPIO_INTR_TRIG trig);
int8_t hal_gpio_get_interrupt_trigger(GPIO_PIN pin, GPIO_INTR_TRIG *trig);
```
- **Purpose**: Set / get the interrupt trigger mode
- **Return**: `_HAL_OK` on success; negative on failure

#### hal_gpio_set_interrupt_handler

```c
int8_t hal_gpio_set_interrupt_handler(GPIO_PIN pin, GPIO_INTR_CB cb, void *arg);
```
- **Purpose**: Register a pin interrupt callback
- **Parameters**:
  - `cb`: Callback function pointer, invoked when the interrupt triggers
  - `arg`: User context passed to the callback
- **Return**: `_HAL_OK` on success; negative on failure

---

## 4. UART Module (uart/hal_uart.h)

The UART subsystem provides baud-rate / data-bit / stop-bit / parity configuration, hardware flow control (RTS/CTS), modem control lines, RS-485 DE, polling / interrupt / DMA transfers, and 9-bit address mode.

### 4.1 Macro Definitions

| Macro | Value | Description |
| --- | --- | --- |
| `UART_ID_INVALID` | 0 | Invalid UART index |
| `UART_ID_MAX` | 10 | Upper bound of UART index |
| `UART_PIN_INVALID` | 0 | Invalid pin (use for unused optional modem pins) |

### 4.2 Type Definitions

| Type | Base | Description |
| --- | --- | --- |
| `UART_ID` | `int8_t` | UART instance index (1 = UART1, 2 = UART2, ...) |
| `UART_ERR` | `uint32_t` | UART error flag bitmask |

### 4.3 Enumerations

#### UART_PARITY — Parity

| Enumerator | Value | Description |
| --- | --- | --- |
| `UART_PARITY_INVALID` | -1 | Invalid |
| `UART_PARITY_NONE` | 0 | No parity |
| `UART_PARITY_ODD` | 1 | Odd parity |
| `UART_PARITY_EVEN` | 2 | Even parity |
| `UART_PARITY_MARK` | 3 | Mark parity (parity bit always 1) |
| `UART_PARITY_SPACE` | 4 | Space parity (parity bit always 0) |

#### UART_STOP_BITS — Stop Bits

| Enumerator | Value | Description |
| --- | --- | --- |
| `UART_STOP_BITS_INVALID` | -1 | Invalid |
| `UART_STOP_BITS_1` | 0 | 1 stop bit |
| `UART_STOP_BITS_0P5` | 1 | 0.5 stop bits |
| `UART_STOP_BITS_1P5` | 2 | 1.5 stop bits |
| `UART_STOP_BITS_2` | 3 | 2 stop bits |

#### UART_DATA_BITS — Data Bits

| Enumerator | Value | Description |
| --- | --- | --- |
| `UART_DATA_BITS_INVALID` | -1 | Invalid |
| `UART_DATA_BITS_5` | 5 | 5 data bits |
| `UART_DATA_BITS_6` | 6 | 6 data bits |
| `UART_DATA_BITS_7` | 7 | 7 data bits |
| `UART_DATA_BITS_8` | 8 | 8 data bits |
| `UART_DATA_BITS_9` | 9 | 9 data bits |

#### UART_FLOW_CTRL — Hardware Flow Control

| Enumerator | Value | Description |
| --- | --- | --- |
| `UART_FLOW_CTRL_INVALID` | -1 | Invalid |
| `UART_FLOW_CTRL_NONE` | 0 | No flow control |
| `UART_FLOW_CTRL_RTS` | 1 | RTS only |
| `UART_FLOW_CTRL_CTS` | 2 | CTS only |
| `UART_FLOW_CTRL_RTS_CTS` | 3 | RTS + CTS |

#### UART_WORD_ORDER — Bit Order

| Enumerator | Value | Description |
| --- | --- | --- |
| `UART_WORD_ORDER_INVALID` | -1 | Invalid |
| `UART_WORD_ORDER_LSB` | 0 | LSB first |
| `UART_WORD_ORDER_MSB` | 1 | MSB first |

#### UART_OVERSAMPLING — Oversampling

| Enumerator | Value | Description |
| --- | --- | --- |
| `UART_OVERSAMPLING_INVALID` | -1 | Invalid |
| `UART_OVERSAMPLING_16` | 0 | 16× oversampling |
| `UART_OVERSAMPLING_8` | 1 | 8× oversampling |

#### UART_MODE — Transfer Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `UART_MODE_INVALID` | -1 | Invalid |
| `UART_MODE_POLLING` | 0 | Polling |
| `UART_MODE_INTERRUPT` | 1 | Interrupt |
| `UART_MODE_DMA` | 2 | DMA |

#### UART_ADDR_MODE — 9-bit Address Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `UART_ADDR_MODE_INVALID` | -1 | Invalid |
| `UART_ADDR_MODE_DISABLE` | 0 | Disabled, normal data transfer |
| `UART_ADDR_MODE_ADDR_MATCH` | 1 | 9-bit mode, accept only frames with matching address byte |
| `UART_ADDR_MODE_ADDR_MASK` | 2 | Address-masked wakeup |

#### UART_STATUS — Runtime Status

| Enumerator | Value | Description |
| --- | --- | --- |
| `UART_STATUS_INVALID` | -1 | Invalid |
| `UART_STATUS_IDLE` | 0 | Idle |
| `UART_STATUS_TX_BUSY` | 1 | Transmitting |
| `UART_STATUS_RX_BUSY` | 2 | Receiving |
| `UART_STATUS_ERROR` | 3 | Error |

#### UART_EVENT — Interrupt Event

| Enumerator | Value | Description |
| --- | --- | --- |
| `UART_EVENT_INVALID` | -1 | Invalid |
| `UART_EVENT_TX_DONE` | 0 | A TX transfer finished |
| `UART_EVENT_TX_RDY` | 1 | TX FIFO can accept more data |
| `UART_EVENT_TX_FIFO_EMPTY` | 2 | TX FIFO drained |
| `UART_EVENT_RX_RDY` | 3 | RX data available |
| `UART_EVENT_RX_TIMEOUT` | 4 | RX idle-line timeout |
| `UART_EVENT_ERROR` | 5 | Error occurred |

### 4.4 Error Flag Macros (bitmask, OR-able)

| Macro | Bit | Description |
| --- | --- | --- |
| `UART_ERR_NONE` | 0 | No error |
| `UART_ERR_OVERRUN` | bit 0 | Overrun |
| `UART_ERR_PARITY` | bit 1 | Parity error |
| `UART_ERR_FRAME` | bit 2 | Framing error |
| `UART_ERR_NOISE` | bit 3 | Noise error |
| `UART_ERR_BREAK` | bit 4 | Break detected |
| `UART_ERR_TX_TIMEOUT` | bit 5 | TX timeout |
| `UART_ERR_RX_TIMEOUT` | bit 6 | RX timeout |
| `UART_ERR_TX_FIFO_OVF` | bit 7 | TX FIFO overflow |
| `UART_ERR_RX_FIFO_OVF` | bit 8 | RX FIFO overflow |

### 4.5 Structures

#### UART_CFG — UART Configuration

| Field | Type | Description |
| --- | --- | --- |
| `txd_pin` / `rxd_pin` | `GPIO_PIN` | TX / RX pins |
| `cts_pin` / `rts_pin` | `GPIO_PIN` | CTS / RTS flow-control pins |
| `dcd_pin` / `dtr_pin` / `dsr_pin` / `ri_pin` | `GPIO_PIN` | Modem control pins, `UART_PIN_INVALID` if unused |
| `rs485_de_pin` | `GPIO_PIN` | RS-485 direction-enable pin, `UART_PIN_INVALID` if unused |
| `baudrate` | `uint32_t` | Baud rate |
| `data_bits` | `UART_DATA_BITS` | Data bits |
| `stop_bits` | `UART_STOP_BITS` | Stop bits |
| `parity` | `UART_PARITY` | Parity |
| `flow_ctrl` | `UART_FLOW_CTRL` | Hardware flow control |
| `word_order` | `UART_WORD_ORDER` | Bit order |
| `oversampling` | `UART_OVERSAMPLING` | Oversampling rate |
| `tx_mode` / `rx_mode` | `UART_MODE` | TX / RX transfer mode |
| `is_half_duplex` | `bool` | Half-duplex |
| `swap_tx_rx` | `bool` | Swap TX/RX pins (e.g., ESP32 alternative pins) |
| `tx_invert` / `rx_invert` | `bool` | Invert TX/RX polarity |
| `tx_rts_invert` / `rx_cts_invert` | `bool` | Invert RTS/CTS polarity |
| `rs485_de_invert` | `bool` | Invert RS-485 DE polarity |
| `addr_mode` | `UART_ADDR_MODE` | 9-bit address mode |
| `addr_value` | `uint8_t` | Address match value (effective when `addr_mode != DISABLE`) |
| `addr_mask` | `uint8_t` | Address mask (used in `ADDR_MASK` mode) |

### 4.6 Callback Types

| Type | Signature | Description |
| --- | --- | --- |
| `UART_TX_CB` | `void (*)(UART_ID id, UART_EVENT event, void *arg)` | TX event callback |
| `UART_RX_CB` | `void (*)(UART_ID id, UART_EVENT event, UART_ERR err, void *arg)` | RX event callback, includes error code |
| `UART_ERR_CB` | `void (*)(UART_ID id, UART_ERR err, void *arg)` | Error callback |

### 4.7 API Functions

#### Init / Close / Config

| Function | Signature | Description |
| --- | --- | --- |
| `hal_uart_init` | `int8_t hal_uart_init(UART_ID id, UART_CFG *config)` | Initialize the specified UART instance per `config` |
| `hal_uart_close` | `int8_t hal_uart_close(UART_ID id)` | Close the specified UART instance |
| `hal_uart_get_config` | `int8_t hal_uart_get_config(UART_ID id, UART_CFG *config)` | Retrieve the current configuration |

- **Parameters**: `id` — UART instance index; `config` — configuration struct pointer (output for `get_config`)
- **Return**: `_HAL_OK` on success; negative on failure

#### Per-Attribute Setters / Getters

| Function | Parameter | Return |
| --- | --- | --- |
| `hal_uart_set_baudrate(id, baudrate)` / `hal_uart_get_baudrate(id, &baudrate)` | `baudrate`: `uint32_t` | `_HAL_OK`/negative |
| `hal_uart_set_data_bits(id, data_bits)` / `hal_uart_get_data_bits(id, &data_bits)` | `data_bits`: `UART_DATA_BITS` | same |
| `hal_uart_set_stop_bits(id, stop_bits)` / `hal_uart_get_stop_bits(id, &stop_bits)` | `stop_bits`: `UART_STOP_BITS` | same |
| `hal_uart_set_parity(id, parity)` / `hal_uart_get_parity(id, &parity)` | `parity`: `UART_PARITY` | same |
| `hal_uart_set_flow_ctrl(id, flow_ctrl)` / `hal_uart_get_flow_ctrl(id, &flow_ctrl)` | `flow_ctrl`: `UART_FLOW_CTRL` | same |
| `hal_uart_set_word_order(id, word_order)` / `hal_uart_get_word_order(id, &word_order)` | `word_order`: `UART_WORD_ORDER` | same |
| `hal_uart_set_oversampling(id, oversampling)` / `hal_uart_get_oversampling(id, &oversampling)` | `oversampling`: `UART_OVERSAMPLING` | same |
| `hal_uart_set_mode(id, tx_mode, rx_mode)` / `hal_uart_get_mode(id, &tx_mode, &rx_mode)` | `tx_mode`/`rx_mode`: `UART_MODE` | same |
| `hal_uart_set_addr_mode(id, addr_mode, addr_value, addr_mask)` / `hal_uart_get_addr_mode(id, &addr_mode, &addr_value, &addr_mask)` | `addr_mode`: `UART_ADDR_MODE`; `addr_value`/`addr_mask`: `uint8_t` | same |

#### Pin Remap

| Function | Signature | Description |
| --- | --- | --- |
| `hal_uart_set_pins` | `int8_t hal_uart_set_pins(UART_ID id, GPIO_PIN txd_pin, GPIO_PIN rxd_pin)` | Set TXD/RXD pins |
| `hal_uart_set_flow_pins` | `int8_t hal_uart_set_flow_pins(UART_ID id, GPIO_PIN cts_pin, GPIO_PIN rts_pin)` | Set CTS/RTS pins |
| `hal_uart_set_modem_pins` | `int8_t hal_uart_set_modem_pins(UART_ID id, GPIO_PIN dcd, GPIO_PIN dtr, GPIO_PIN dsr, GPIO_PIN ri)` | Set modem pins |
| `hal_uart_set_rs485_de_pin` | `int8_t hal_uart_set_rs485_de_pin(UART_ID id, GPIO_PIN de_pin, bool de_invert)` | Set RS-485 DE pin and polarity |

#### Polarity / Swap

| Function | Signature | Description |
| --- | --- | --- |
| `hal_uart_set_swap_tx_rx` | `int8_t hal_uart_set_swap_tx_rx(UART_ID id, bool swap)` | Swap TX/RX pins |
| `hal_uart_set_tx_invert` | `int8_t hal_uart_set_tx_invert(UART_ID id, bool invert)` | Invert TX polarity |
| `hal_uart_set_rx_invert` | `int8_t hal_uart_set_rx_invert(UART_ID id, bool invert)` | Invert RX polarity |
| `hal_uart_set_tx_rts_invert` | `int8_t hal_uart_set_tx_rts_invert(UART_ID id, bool invert)` | Invert RTS output polarity |
| `hal_uart_set_rx_cts_invert` | `int8_t hal_uart_set_rx_cts_invert(UART_ID id, bool invert)` | Invert CTS input polarity |

- **Return**: All return `_HAL_OK` on success; negative on failure

#### Pause / Resume

| Function | Signature | Return |
| --- | --- | --- |
| `hal_uart_rx_pause` | `int8_t hal_uart_rx_pause(UART_ID id)` | `_HAL_OK`/negative |
| `hal_uart_rx_resume` | `int8_t hal_uart_rx_resume(UART_ID id)` | same |
| `hal_uart_rx_is_paused` | `bool hal_uart_rx_is_paused(UART_ID id)` | `true` if paused |
| `hal_uart_tx_pause` | `int8_t hal_uart_tx_pause(UART_ID id)` | `_HAL_OK`/negative |
| `hal_uart_tx_resume` | `int8_t hal_uart_tx_resume(UART_ID id)` | same |
| `hal_uart_tx_is_paused` | `bool hal_uart_tx_is_paused(UART_ID id)` | `true` if paused |

#### Status / Error

| Function | Signature | Return |
| --- | --- | --- |
| `hal_uart_tx_status` | `UART_STATUS hal_uart_tx_status(UART_ID id)` | TX status enum |
| `hal_uart_rx_status` | `UART_STATUS hal_uart_rx_status(UART_ID id)` | RX status enum |
| `hal_uart_get_error` | `UART_ERR hal_uart_get_error(UART_ID id)` | Error flag bitmask |
| `hal_uart_clear_error` | `int8_t hal_uart_clear_error(UART_ID id)` | `_HAL_OK`/negative |

#### Flush

| Function | Signature | Description |
| --- | --- | --- |
| `hal_uart_tx_flush` | `int8_t hal_uart_tx_flush(UART_ID id)` | Flush TX FIFO |
| `hal_uart_rx_flush` | `int8_t hal_uart_rx_flush(UART_ID id)` | Flush RX FIFO |

#### Blocking TX / RX

| Function | Signature | Description |
| --- | --- | --- |
| `hal_uart_send_byte` | `int8_t hal_uart_send_byte(UART_ID id, uint8_t byte)` | Blocking send one byte |
| `hal_uart_send_buffer` | `int8_t hal_uart_send_buffer(UART_ID id, uint8_t *buffer, uint32_t len)` | Blocking send buffer |
| `hal_uart_send_buffer_to` | `int8_t hal_uart_send_buffer_to(UART_ID id, uint8_t *buffer, uint32_t len, uint32_t timeout_ms)` | Blocking send with timeout |
| `hal_uart_recv_byte` | `int8_t hal_uart_recv_byte(UART_ID id, uint8_t *byte)` | Blocking receive one byte |
| `hal_uart_recv_byte_to` | `int8_t hal_uart_recv_byte_to(UART_ID id, uint8_t *byte, uint32_t timeout_ms)` | Blocking receive one byte with timeout |
| `hal_uart_recv_buffer` | `int8_t hal_uart_recv_buffer(UART_ID id, uint8_t *buffer, uint32_t len)` | Blocking receive buffer |
| `hal_uart_recv_buffer_to` | `int8_t hal_uart_recv_buffer_to(UART_ID id, uint8_t *buffer, uint32_t len, uint32_t timeout_ms)` | Blocking receive with timeout |

- **Return**: `_HAL_OK` on success; `_HAL_ERR_TIMEOUT` on timeout; other negative on failure

#### Async TX / RX

| Function | Signature | Description |
| --- | --- | --- |
| `hal_uart_send_async` | `int8_t hal_uart_send_async(UART_ID id, uint8_t *buffer, uint32_t len)` | Async send (interrupt/DMA), completion via `UART_TX_CB` |
| `hal_uart_recv_async` | `int8_t hal_uart_recv_async(UART_ID id, uint8_t *buffer, uint32_t len)` | Async receive, completion via `UART_RX_CB` |
| `hal_uart_abort_send` | `int8_t hal_uart_abort_send(UART_ID id)` | Abort async send |
| `hal_uart_abort_recv` | `int8_t hal_uart_abort_recv(UART_ID id)` | Abort async receive |

#### Pending Count (FIFO Level)

| Function | Signature | Return |
| --- | --- | --- |
| `hal_uart_tx_pending` | `int32_t hal_uart_tx_pending(UART_ID id)` | Bytes still to be pushed out; negative on error |
| `hal_uart_rx_pending` | `int32_t hal_uart_rx_pending(UART_ID id)` | Bytes available to read; negative on error |

#### Interrupt Handler Registration

| Function | Signature | Description |
| --- | --- | --- |
| `hal_uart_set_tx_handler` | `int8_t hal_uart_set_tx_handler(UART_ID id, UART_TX_CB cb, void *arg)` | Register TX callback |
| `hal_uart_set_rx_handler` | `int8_t hal_uart_set_rx_handler(UART_ID id, UART_RX_CB cb, void *arg)` | Register RX callback |
| `hal_uart_set_err_handler` | `int8_t hal_uart_set_err_handler(UART_ID id, UART_ERR_CB cb, void *arg)` | Register error callback |

## 5. I2C Module (i2c/hal_i2c.h)

The I2C subsystem provides master / slave modes, arbitrary address width (uint8_t bit count: 7/10 standard, others non-standard for off-spec ICs), SCL frequency in Hz (continuous, not fixed presets), SMBus (PEC, quick command, block transfer), and bus recovery.

### 5.1 Macro Definitions

| Macro | Value | Description |
| --- | --- | --- |
| `I2C_ID_INVALID` | 0 | Invalid I2C index |
| `I2C_ID_MAX` | 10 | Upper bound of I2C index |
| `I2C_PIN_INVALID` | `GPIO_PIN_INVALID` | Invalid pin |

### 5.2 Type Definitions

| Type | Base | Description |
| --- | --- | --- |
| `I2C_ID` | `int8_t` | I2C instance index |
| `I2C_ERR` | `uint32_t` | Error flag bitmask |

### 5.3 Enumerations

#### I2C_ROLE — Master/Slave Role

| Enumerator | Value | Description |
| --- | --- | --- |
| `I2C_ROLE_INVALID` | -1 | Invalid |
| `I2C_ROLE_MASTER` | 0 | Master |
| `I2C_ROLE_SLAVE` | 1 | Slave |

#### I2C_ADDR_MODE — Address Bit Width (typedef uint8_t)

Raw integer specifying the slave-address bit width. Not an enumeration — different ICs may require non-standard widths.

| Value | Description |
| --- | --- |
| 0 | Invalid; adaptation layer returns `_HAL_ERR_INVALID_ARG` |
| 7 | Standard 7-bit addressing (addr byte = `(addr << 1) \| R/W`) |
| 10 | Standard 10-bit addressing (prefix `0b11110xx` + R/W, then 2nd byte) |
| other | Non-standard width (8, 16, ...); adaptation layer interprets framing |

#### I2C_SPEED — SCL Frequency in Hz (typedef uint32_t)

Raw integer specifying the SCL frequency in Hz. Not an enumeration — the caller may request any frequency; the adaptation layer quantizes to the nearest hardware divider and returns the achieved value via `hal_i2c_get_speed()`.

| Value | Description |
| --- | --- |
| 0 | Invalid; adaptation layer returns `_HAL_ERR_INVALID_ARG` |
| 100000 | Standard mode (100 kHz) — reference value |
| 400000 | Fast mode (400 kHz) — reference value |
| 1000000 | Fast-Plus mode (1 MHz) — reference value |
| 3400000 | High-Speed mode (3.4 MHz) — reference value |
| 5000000 | Ultra-Fast mode (5 MHz, single-master write-only) — reference value |
| other | Any frequency the application requires; hardware quantizes to nearest divider |

> For fine-grained timing (rise/fall time, SCL duty, clock stretching), use the `I2C_TIMING` sub-struct.

#### I2C_START — Start Sequence Type

| Enumerator | Value | Description |
| --- | --- | --- |
| `I2C_START_INVALID` | -1 | Invalid |
| `I2C_START_WRITE` | 0 | Start + addr + R/W=0 |
| `I2C_START_READ` | 1 | Start + addr + R/W=1 |
| `I2C_START_NO_ADDR` | 2 | Restart without new address (SMBus block, etc.) |

#### I2C_MODE — Transfer Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `I2C_MODE_INVALID` | -1 | Invalid |
| `I2C_MODE_POLLING` | 0 | Polling |
| `I2C_MODE_INTERRUPT` | 1 | Interrupt |
| `I2C_MODE_DMA` | 2 | DMA |

#### I2C_STATUS — Runtime Status

| Enumerator | Value | Description |
| --- | --- | --- |
| `I2C_STATUS_INVALID` | -1 | Invalid |
| `I2C_STATUS_IDLE` | 0 | Idle |
| `I2C_STATUS_TX_BUSY` | 1 | Transmitting |
| `I2C_STATUS_RX_BUSY` | 2 | Receiving |
| `I2C_STATUS_LISTEN` | 3 | Slave listening |
| `I2C_STATUS_ERROR` | 4 | Error |

#### I2C_EVENT — Interrupt Event

| Enumerator | Value | Description |
| --- | --- | --- |
| `I2C_EVENT_INVALID` | -1 | Invalid |
| `I2C_EVENT_TX_DONE` | 0 | TX transfer finished |
| `I2C_EVENT_TX_RDY` | 1 | TX FIFO can accept more data |
| `I2C_EVENT_TX_FIFO_EMPTY` | 2 | TX FIFO drained |
| `I2C_EVENT_RX_RDY` | 3 | RX data available |
| `I2C_EVENT_RX_DONE` | 4 | RX transfer finished |
| `I2C_EVENT_LISTEN_ADDR` | 5 | Slave: address matched, about to be addressed |
| `I2C_EVENT_LISTEN_RX_RDY` | 6 | Slave: data received from master |
| `I2C_EVENT_LISTEN_TX_RDY` | 7 | Slave: master requests data (master read) |
| `I2C_EVENT_LISTEN_STOP` | 8 | Slave: stop detected, session ends |
| `I2C_EVENT_ADDR_NACK` | 9 | Master: address was NACKed |
| `I2C_EVENT_ARBITRATION_LOST` | 10 | Arbitration lost |
| `I2C_EVENT_BUS_ERROR` | 11 | Bus error |
| `I2C_EVENT_ERROR` | 12 | Error |

### 5.4 Error Flag Macros (bitmask)

| Macro | Bit | Description |
| --- | --- | --- |
| `I2C_ERR_NONE` | 0 | No error |
| `I2C_ERR_ACK_FAILURE` | bit 0 | No ACK from addressed device |
| `I2C_ERR_ARBITRATION_LOST` | bit 1 | Arbitration lost |
| `I2C_ERR_OVERRUN` | bit 2 | Overrun |
| `I2C_ERR_PEC_ERROR` | bit 3 | SMBus PEC mismatch |
| `I2C_ERR_TIMEOUT` | bit 4 | Timeout |
| `I2C_ERR_BUS_ERROR` | bit 5 | Bus error (misplaced start/stop) |
| `I2C_ERR_BUS_LOCKED` | bit 6 | Bus locked (SDA low, needs recovery) |
| `I2C_ERR_WRONG_START` | bit 7 | Wrong start condition |
| `I2C_ERR_TX_FIFO_OVF` | bit 8 | TX FIFO overflow |
| `I2C_ERR_RX_FIFO_OVF` | bit 9 | RX FIFO overflow |
| `I2C_ERR_NACK_AFTER_ADDR` | bit 10 | NACK after address |
| `I2C_ERR_NACK_AFTER_DATA` | bit 11 | NACK after data |

### 5.5 Structures

#### I2C_PIN_CFG — I2C Pin Configuration

| Field | Type | Description |
| --- | --- | --- |
| `sda_pin` / `scl_pin` | `GPIO_PIN` | SDA / SCL pins |
| `smba_pin` | `GPIO_PIN` | SMBus alert pin, `I2C_PIN_INVALID` if unused |
| `sda_invert` / `scl_invert` | `bool` | Invert SDA/SCL polarity |
| `swap_sda_scl` | `bool` | Swap SDA/SCL pins |

#### I2C_TIMING — Master Timing Parameters

> SCL frequency itself is configured via `I2C_CFG.speed_hz` (or `hal_i2c_set_speed`); this struct only carries secondary timing parameters.

| Field | Type | Description |
| --- | --- | --- |
| `rise_time_ns` | `uint32_t` | SCL rise time |
| `fall_time_ns` | `uint32_t` | SCL fall time |
| `scl_low_period_ns` | `uint32_t` | Override low period (0 = derive from speed) |
| `scl_high_period_ns` | `uint32_t` | Override high period (0 = derive from speed) |
| `sda_hold_time_ns` | `uint32_t` | SDA hold time |
| `data_setup_time_ns` | `uint32_t` | SDA setup time before SCL rising |
| `enable_clock_stretching` | `bool` | Allow slave to hold SCL low |
| `max_clock_stretch_us` | `uint32_t` | Maximum stretch duration (0 = unlimited) |

#### I2C_MSG — Master Transfer Descriptor

| Field | Type | Description |
| --- | --- | --- |
| `addr` | `uint16_t` | Slave address (right-aligned), width given by `addr_bits` |
| `addr_bits` | `uint8_t` | Address bit width: 7 / 10 standard, others non-standard |
| `start` | `I2C_START` | Start condition type |
| `write_buf` | `const uint8_t *` | Bytes to write before read |
| `write_len` | `uint32_t` | Write length |
| `read_buf` | `uint8_t *` | Read buffer |
| `read_len` | `uint32_t` | Read length |
| `transfer_without_stop` | `bool` | Do not send stop, allows chaining via repeated start |

> **Usage**: Pure write — `write_buf` set, `read_len` = 0; pure read — `write_len` = 0, `read_buf` set; combined register read — `write_buf` points to register sub-address bytes, repeated start then read `read_len` bytes.

#### I2C_CFG — I2C Configuration

| Field | Type | Description |
| --- | --- | --- |
| `role` | `I2C_ROLE` | Master/slave role |
| `addr_mode` | `I2C_ADDR_MODE` | Address mode |
| `own_addr` | `uint16_t` | Slave own address (7 or 10 bit, right-aligned) |
| `own_addr2` | `uint16_t` | Second own address (dual-address MCUs), 0 = unused |
| `own_addr_mask` | `uint16_t` | Own address mask (masked-address wakeup) |
| `enable_general_call` | `bool` | Respond to general call 0x00 |
| `enable_pec` | `bool` | SMBus packet error check |
| `enable_smbus` | `bool` | Enable SMBus timing/alert features |
| `enable_wakeup` | `bool` | Wake MCU from low-power on address match |
| `pins` | `I2C_PIN_CFG` | Pin configuration |
| `speed_hz` | `I2C_SPEED` | SCL frequency in Hz, 0 = invalid |
| `timing` | `I2C_TIMING` | Detailed timing (rise/fall/stretch) |
| `enable_analog_noise_filter` | `bool` | Analog noise filter |
| `enable_digital_noise_filter` | `bool` | Digital noise filter |
| `digital_filter_dnf_ns` | `uint8_t` | Digital filter duration (0..15 × clock period) |
| `tx_mode` / `rx_mode` | `I2C_MODE` | TX/RX transfer mode |
| `is_no_stretch` | `bool` | Master: disallow clock stretching |
| `is_bidir_same_line` | `bool` | Ultra-fast / single-master write-only mode |
| `dma_tx_fifo_threshold` / `dma_rx_fifo_threshold` | `uint32_t` | DMA FIFO water-mark |

### 5.6 Callback Types

| Type | Signature | Description |
| --- | --- | --- |
| `I2C_TX_CB` | `void (*)(I2C_ID id, I2C_EVENT event, void *arg)` | TX event callback |
| `I2C_RX_CB` | `void (*)(I2C_ID id, I2C_EVENT event, I2C_ERR err, void *arg)` | RX event callback |
| `I2C_ERR_CB` | `void (*)(I2C_ID id, I2C_ERR err, void *arg)` | Error callback |
| `I2C_LISTEN_CB` | `void (*)(I2C_ID id, I2C_EVENT event, void *arg)` | Slave listen callback, triggered on address match; data movement within the session is done via `hal_i2c_slave_read/write` |

### 5.7 API Functions

#### Init / Close / Config

| Function | Signature | Description |
| --- | --- | --- |
| `hal_i2c_init` | `int8_t hal_i2c_init(I2C_ID id, I2C_CFG *config)` | Initialize I2C instance |
| `hal_i2c_close` | `int8_t hal_i2c_close(I2C_ID id)` | Close I2C instance |
| `hal_i2c_get_config` | `int8_t hal_i2c_get_config(I2C_ID id, I2C_CFG *config)` | Retrieve current configuration |

#### Per-Attribute Setters / Getters

| Function | Key Parameters | Return |
| --- | --- | --- |
| `hal_i2c_set_role` / `hal_i2c_get_role` | `role`: `I2C_ROLE` | `_HAL_OK`/negative |
| `hal_i2c_set_addr_mode` / `hal_i2c_get_addr_mode` | `addr_mode`: `I2C_ADDR_MODE` | same |
| `hal_i2c_set_speed` / `hal_i2c_get_speed` | `speed_hz`: `I2C_SPEED` | same |
| `hal_i2c_set_timing` / `hal_i2c_get_timing` | `timing`: `I2C_TIMING *` | same |
| `hal_i2c_set_own_addr` / `hal_i2c_get_own_addr` | `own_addr`, `own_addr2`, `own_addr_mask`: `uint16_t` | same |
| `hal_i2c_set_general_call` / `hal_i2c_get_general_call` | `enable`: `bool` | same |
| `hal_i2c_set_pec` / `hal_i2c_get_pec` | `enable`: `bool` | same |
| `hal_i2c_set_smbus` / `hal_i2c_get_smbus` | `enable`: `bool` | same |
| `hal_i2c_set_wakeup` / `hal_i2c_get_wakeup` | `enable`: `bool` | same |
| `hal_i2c_set_noise_filter` / `hal_i2c_get_noise_filter` | `analog`, `digital`: `bool`; `digital_dnf_ns`: `uint8_t` | same |
| `hal_i2c_set_mode` / `hal_i2c_get_mode` | `tx_mode`, `rx_mode`: `I2C_MODE` | same |
| `hal_i2c_set_clock_stretch` / `hal_i2c_get_clock_stretch` | `enable`: `bool`; `max_stretch_us`: `uint32_t` | same |
| `hal_i2c_set_dma_threshold` / `hal_i2c_get_dma_threshold` | `tx_threshold`, `rx_threshold`: `uint32_t` | same |

#### Pin Remap / Polarity

| Function | Signature | Description |
| --- | --- | --- |
| `hal_i2c_set_pins` | `int8_t hal_i2c_set_pins(I2C_ID id, GPIO_PIN sda_pin, GPIO_PIN scl_pin)` | Set SDA/SCL pins |
| `hal_i2c_set_smba_pin` | `int8_t hal_i2c_set_smba_pin(I2C_ID id, GPIO_PIN smba_pin)` | Set SMBus alert pin |
| `hal_i2c_set_sda_invert` | `int8_t hal_i2c_set_sda_invert(I2C_ID id, bool invert)` | Invert SDA polarity |
| `hal_i2c_set_scl_invert` | `int8_t hal_i2c_set_scl_invert(I2C_ID id, bool invert)` | Invert SCL polarity |
| `hal_i2c_set_swap_sda_scl` | `int8_t hal_i2c_set_swap_sda_scl(I2C_ID id, bool swap)` | Swap SDA/SCL |

#### Master Blocking Transfers

| Function | Signature | Description |
| --- | --- | --- |
| `hal_i2c_master_write` | `int8_t hal_i2c_master_write(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t *write_buf, uint32_t write_len, bool send_stop, uint32_t timeout_ms)` | Write `write_len` bytes to `addr` then STOP |
| `hal_i2c_master_read` | `int8_t hal_i2c_master_read(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t *read_buf, uint32_t read_len, bool send_stop, uint32_t timeout_ms)` | Read `read_len` bytes from `addr` then STOP |
| `hal_i2c_master_transfer` | `int8_t hal_i2c_master_transfer(I2C_ID id, I2C_MSG *msg, uint32_t timeout_ms)` | Generic write-then-read; `write_len==0` pure read, `read_len==0` pure write, otherwise repeated-start combined; `send_stop==false` leaves bus non-asserted |

- **Parameters**: `addr` — slave address; `addr_bits` — address bit width (7/10 standard, others non-standard); `send_stop` — send stop condition; `timeout_ms` — timeout
- **Return**: `_HAL_OK` on success; `_HAL_ERR_TIMEOUT` on timeout; other negative on failure

#### Master Probe

```c
int8_t hal_i2c_master_probe(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint32_t timeout_ms);
```
- **Purpose**: Send address byte to probe device presence. Returns `_HAL_OK` on ACK, `_HAL_ERR_*` on NACK or bus error

#### Master Async Transfers

| Function | Signature | Description |
| --- | --- | --- |
| `hal_i2c_master_write_async` | `int8_t hal_i2c_master_write_async(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t *write_buf, uint32_t write_len, bool send_stop)` | Async write, completion via `I2C_TX_CB` |
| `hal_i2c_master_read_async` | `int8_t hal_i2c_master_read_async(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t *read_buf, uint32_t read_len, bool send_stop)` | Async read, completion via `I2C_RX_CB` |
| `hal_i2c_master_transfer_async` | `int8_t hal_i2c_master_transfer_async(I2C_ID id, I2C_MSG *msg)` | Async generic transfer |
| `hal_i2c_master_abort` | `int8_t hal_i2c_master_abort(I2C_ID id)` | Abort async transfer |

#### Master SMBus Register Helpers

| Function | Signature | Description |
| --- | --- | --- |
| `hal_i2c_master_write_reg` | `int8_t hal_i2c_master_write_reg(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t reg, uint8_t *buf, uint32_t len, uint32_t timeout_ms)` | Write 1-byte register index then data; compute/verify PEC when enabled |
| `hal_i2c_master_read_reg` | `int8_t hal_i2c_master_read_reg(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t reg, uint8_t *buf, uint32_t len, uint32_t timeout_ms)` | Write 1-byte register index then read data |
| `hal_i2c_master_read_reg16` | `int8_t hal_i2c_master_read_reg16(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint16_t reg, uint8_t *buf, uint32_t len, uint32_t timeout_ms)` | Write 2-byte register index then read data |

#### SMBus Quick Command / Byte / Block Transfer

| Function | Signature | Description |
| --- | --- | --- |
| `hal_i2c_master_smbus_quick` | `int8_t hal_i2c_master_smbus_quick(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint32_t timeout_ms)` | SMBus quick command |
| `hal_i2c_master_smbus_byte` | `int8_t hal_i2c_master_smbus_byte(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t code, uint32_t timeout_ms)` | SMBus byte transfer |
| `hal_i2c_master_smbus_block_write` | `int8_t hal_i2c_master_smbus_block_write(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t cmd, uint8_t *buf, uint32_t len, uint32_t timeout_ms)` | SMBus block write |
| `hal_i2c_master_smbus_block_read` | `int8_t hal_i2c_master_smbus_block_read(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t cmd, uint8_t *buf, uint32_t max_len, uint32_t *out_len, uint32_t timeout_ms)` | SMBus block read, `out_len` outputs actual length |

> Returns `_HAL_ERR_NOT_SUPPORTED` when the MCU has no SMBus hardware.

#### Slave Listen / Transfer

| Function | Signature | Description |
| --- | --- | --- |
| `hal_i2c_slave_listen` | `int8_t hal_i2c_slave_listen(I2C_ID id, I2C_LISTEN_CB cb, void *arg)` | Enable slave listening, events reported via callback |
| `hal_i2c_slave_stop_listen` | `int8_t hal_i2c_slave_stop_listen(I2C_ID id)` | Stop listening |
| `hal_i2c_slave_read` | `int32_t hal_i2c_slave_read(I2C_ID id, uint8_t *rx_buf, uint32_t max_len, uint32_t timeout_ms)` | Slave blocking read, returns actual byte count |
| `hal_i2c_slave_write` | `int32_t hal_i2c_slave_write(I2C_ID id, uint8_t *tx_buf, uint32_t len, uint32_t timeout_ms)` | Slave blocking write, returns actual byte count |
| `hal_i2c_slave_set_rx_buffer` | `int8_t hal_i2c_slave_set_rx_buffer(I2C_ID id, uint8_t *buf, uint32_t len)` | Slave async RX buffer |
| `hal_i2c_slave_set_tx_buffer` | `int8_t hal_i2c_slave_set_tx_buffer(I2C_ID id, uint8_t *buf, uint32_t len)` | Slave async TX buffer |

#### Status / Error / Flush / Bus

| Function | Signature | Return |
| --- | --- | --- |
| `hal_i2c_get_status` | `I2C_STATUS hal_i2c_get_status(I2C_ID id)` | Status enum |
| `hal_i2c_get_error` | `I2C_ERR hal_i2c_get_error(I2C_ID id)` | Error bitmask |
| `hal_i2c_clear_error` | `int8_t hal_i2c_clear_error(I2C_ID id)` | `_HAL_OK`/negative |
| `hal_i2c_flush` | `int8_t hal_i2c_flush(I2C_ID id)` | Flush FIFO |
| `hal_i2c_bus_state` | `int8_t hal_i2c_bus_state(I2C_ID id)` | 0=idle, 1=busy, 2=SDA low locked |
| `hal_i2c_bus_recover` | `int8_t hal_i2c_bus_recover(I2C_ID id, uint32_t timeout_ms)` | Send up to 9 SCL clocks to release stuck SDA |

#### Interrupt Handler Registration

| Function | Signature | Description |
| --- | --- | --- |
| `hal_i2c_set_tx_handler` | `int8_t hal_i2c_set_tx_handler(I2C_ID id, I2C_TX_CB cb, void *arg)` | Register TX callback |
| `hal_i2c_set_rx_handler` | `int8_t hal_i2c_set_rx_handler(I2C_ID id, I2C_RX_CB cb, void *arg)` | Register RX callback |
| `hal_i2c_set_err_handler` | `int8_t hal_i2c_set_err_handler(I2C_ID id, I2C_ERR_CB cb, void *arg)` | Register error callback |

---

## 6. SPI Module (spi/hal_spi.h)

The SPI subsystem provides master / slave, SPI modes 0–3 (CPOL/CPHA), arbitrary data-frame width (uint8_t bit count, hardware-validated), LSB/MSB, SCK frequency in Hz (continuous, not fixed presets), single / dual / quad half-duplex, 3-wire bidirectional, soft / hard / multi-CS chip-select, CRC, polling / interrupt / DMA, FIFO water-mark, async TX/RX, and CS chaining.

### 6.1 Macro Definitions

| Macro | Value | Description |
| --- | --- | --- |
| `SPI_ID_INVALID` | 0 | Invalid SPI index |
| `SPI_ID_MAX` | 10 | Upper bound of SPI index |
| `SPI_PIN_INVALID` | `GPIO_PIN_INVALID` | Invalid pin |

### 6.2 Type Definitions

| Type | Base | Description |
| --- | --- | --- |
| `SPI_ID` | `int8_t` | SPI instance index |
| `SPI_ERR` | `uint32_t` | Error flag bitmask |

### 6.3 Enumerations

#### SPI_ROLE — Master/Slave Role

| Enumerator | Value | Description |
| --- | --- | --- |
| `SPI_ROLE_INVALID` | -1 | Invalid |
| `SPI_ROLE_MASTER` | 0 | Master |
| `SPI_ROLE_SLAVE` | 1 | Slave |

#### SPI_MODE — Clock Mode (CPOL/CPHA)

| Enumerator | Value | Description |
| --- | --- | --- |
| `SPI_MODE_INVALID` | -1 | Invalid |
| `SPI_MODE_0` | 0 | CPOL=0, CPHA=0: idle low, sample on leading edge |
| `SPI_MODE_1` | 1 | CPOL=0, CPHA=1: idle low, sample on trailing edge |
| `SPI_MODE_2` | 2 | CPOL=1, CPHA=0: idle high, sample on leading edge |
| `SPI_MODE_3` | 3 | CPOL=1, CPHA=1: idle high, sample on trailing edge |

#### SPI_CPOL — Clock Polarity

| Enumerator | Value | Description |
| --- | --- | --- |
| `SPI_CPOL_INVALID` | -1 | Invalid |
| `SPI_CPOL_LOW` | 0 | Idle low |
| `SPI_CPOL_HIGH` | 1 | Idle high |

#### SPI_CPHA — Clock Phase

| Enumerator | Value | Description |
| --- | --- | --- |
| `SPI_CPHA_INVALID` | -1 | Invalid |
| `SPI_CPHA_EDGE1` | 0 | Sample on first SCK edge |
| `SPI_CPHA_EDGE2` | 1 | Sample on second SCK edge |

#### SPI_BIT_ORDER — Bit Order

| Enumerator | Value | Description |
| --- | --- | --- |
| `SPI_BIT_ORDER_INVALID` | -1 | Invalid |
| `SPI_BIT_ORDER_LSB` | 0 | LSB first |
| `SPI_BIT_ORDER_MSB` | 1 | MSB first |

#### SPI_DATA_SIZE — Data Frame Size (typedef uint8_t)

Raw integer specifying the bit count of one SPI transfer word. Not an enumeration — different MCUs / external ICs require different frame widths (e.g. STM32 4-16, ESP32 1-16 arbitrary, HC32 4/8/16/32, some sensors demand 7/9/11 bits). The adaptation layer validates against hardware capability and returns `_HAL_ERR_NOT_SUPPORTED` when the requested width is not achievable.

| Value | Description |
| --- | --- |
| 0 | Invalid; adaptation layer returns `_HAL_ERR_INVALID_ARG` |
| 1..16 | Typical data frame widths |
| 32 | 32-bit data frame (MCUs that support it) |
| other | Any width the connected chip requires; hardware-validated |

#### SPI_LINES — IO Lines

| Enumerator | Value | Description |
| --- | --- | --- |
| `SPI_LINES_INVALID` | -1 | Invalid |
| `SPI_LINES_SINGLE` | 0 | MOSI+MISO, full-duplex or 3-wire |
| `SPI_LINES_DUAL` | 1 | IO0/IO1 bidirectional, half-duplex |
| `SPI_LINES_QUAD` | 2 | IO0–IO3 bidirectional, half-duplex |

#### SPI_SS_MODE — Chip-Select Management

| Enumerator | Value | Description |
| --- | --- | --- |
| `SPI_SS_INVALID` | -1 | Invalid |
| `SPI_SS_AUTO` | 0 | Hardware-driven CS per transfer |
| `SPI_SS_SOFT` | 1 | Software CS via `hal_spi_select/deselect` |
| `SPI_SS_HARD_MULTI` | 2 | Multiple hardware CS, `cs_id` selects one |

#### SPI_SPEED — SCK Frequency in Hz (typedef uint32_t)

Raw integer specifying the SCK frequency in Hz. Not an enumeration — the caller may request any frequency (e.g. 7.5 MHz, 25 MHz); the adaptation layer quantizes to the nearest hardware divider and returns the achieved value via `hal_spi_get_speed()`.

| Value | Description |
| --- | --- |
| 0 | Invalid; adaptation layer returns `_HAL_ERR_INVALID_ARG` |
| 100000 | 100 kHz — reference value |
| 400000 | 400 kHz — reference value |
| 1000000 | 1 MHz — reference value |
| 5000000 | 5 MHz — reference value |
| 50000000 | 50 MHz — reference value |
| other | Any frequency the application requires; hardware quantizes to nearest divider |

> For fine-grained per-transfer timing (cs lead/trail, sample delay, inter-byte gap), use the `SPI_TIMING` sub-struct.

#### SPI_XFER_MODE — Transfer Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `SPI_XFER_MODE_INVALID` | -1 | Invalid |
| `SPI_XFER_MODE_POLLING` | 0 | Polling |
| `SPI_XFER_MODE_INTERRUPT` | 1 | Interrupt |
| `SPI_XFER_MODE_DMA` | 2 | DMA |

#### SPI_STATUS — Runtime Status

| Enumerator | Value | Description |
| --- | --- | --- |
| `SPI_STATUS_INVALID` | -1 | Invalid |
| `SPI_STATUS_IDLE` | 0 | Idle |
| `SPI_STATUS_TX_BUSY` | 1 | Transmitting |
| `SPI_STATUS_RX_BUSY` | 2 | Receiving |
| `SPI_STATUS_BUSY` | 3 | Full-duplex transfer in progress |
| `SPI_STATUS_LISTEN` | 4 | Slave waiting for master to assert CS |
| `SPI_STATUS_ERROR` | 5 | Error |

#### SPI_EVENT — Interrupt Event

| Enumerator | Value | Description |
| --- | --- | --- |
| `SPI_EVENT_INVALID` | -1 | Invalid |
| `SPI_EVENT_TX_DONE` | 0 | TX transfer finished |
| `SPI_EVENT_TX_RDY` | 1 | TX FIFO can accept more data |
| `SPI_EVENT_TX_FIFO_EMPTY` | 2 | TX FIFO drained |
| `SPI_EVENT_RX_RDY` | 3 | RX data available |
| `SPI_EVENT_RX_DONE` | 4 | RX transfer finished |
| `SPI_EVENT_CS_ASSERT` | 5 | Slave: CS asserted by master |
| `SPI_EVENT_CS_DEASSERT` | 6 | Slave: CS deasserted, transfer ended |
| `SPI_EVENT_MODE_FAULT` | 7 | Mode fault |
| `SPI_EVENT_ERROR` | 8 | Error |

### 6.4 Error Flag Macros (bitmask)

| Macro | Bit | Description |
| --- | --- | --- |
| `SPI_ERR_NONE` | 0 | No error |
| `SPI_ERR_OVERRUN` | bit 0 | RX overrun, data lost |
| `SPI_ERR_UNDERRUN` | bit 1 | TX underrun, slave fed garbage |
| `SPI_ERR_CRC` | bit 2 | CRC mismatch |
| `SPI_ERR_MODE_FAULT` | bit 3 | Master mode fault: NSS driven low while master |
| `SPI_ERR_TIMEOUT` | bit 4 | Timeout |
| `SPI_ERR_TX_FIFO_OVF` | bit 5 | TX FIFO overflow |
| `SPI_ERR_RX_FIFO_OVF` | bit 6 | RX FIFO overflow |
| `SPI_ERR_CS_TIMEOUT` | bit 7 | Soft CS assert/deassert timed out |
| `SPI_ERR_DMA` | bit 8 | DMA transfer error |
| `SPI_ERR_BUSY` | bit 9 | Peripheral busy, request rejected |
| `SPI_ERR_NOT_READY` | bit 10 | Slave not yet addressed / no data |

### 6.5 Structures

#### SPI_PIN_CFG — SPI Pin Configuration

| Field | Type | Description |
| --- | --- | --- |
| `sck_pin` | `GPIO_PIN` | SCK pin |
| `mosi_pin` | `GPIO_PIN` | MOSI pin (`SPI_PIN_INVALID` in 3-wire / receive-only) |
| `miso_pin` | `GPIO_PIN` | MISO pin (`SPI_PIN_INVALID` in 3-wire / transmit-only) |
| `cs_pin` | `GPIO_PIN` | Master hardware CS; `SPI_PIN_INVALID` for soft CS |
| `sck_invert` / `mosi_invert` / `miso_invert` | `bool` | Invert corresponding pin polarity |
| `swap_miso_mosi` | `bool` | Swap MISO/MOSI pins |

#### SPI_TIMING — Master Timing Parameters

> SCK frequency itself is configured via `SPI_CFG.speed_hz` (or `hal_spi_set_speed`); this struct only carries secondary timing parameters.

| Field | Type | Description |
| --- | --- | --- |
| `cs_lead_ns` | `uint32_t` | CS setup time before first SCK edge |
| `cs_trail_ns` | `uint32_t` | CS hold time after last SCK edge |
| `cs_inactive_ns` | `uint32_t` | Minimum CS inactive interval between transfers |
| `inter_byte_ns` | `uint32_t` | Delay between consecutive bytes |
| `enable_sample_delay` | `bool` | Sample at half-cycle after the sampling edge |
| `sample_delay_ns` | `uint32_t` | Extra sampling delay (0 = hw default) |

#### SPI_MSG — Transfer Descriptor

| Field | Type | Description |
| --- | --- | --- |
| `tx_buf` | `const uint8_t *` | TX buffer, `NULL` to transmit `dummy_byte` |
| `tx_len` | `uint32_t` | TX length |
| `rx_buf` | `uint8_t *` | RX buffer, `NULL` to discard received bytes |
| `rx_len` | `uint32_t` | RX length |
| `lines` | `SPI_LINES` | IO lines for this transfer |
| `dummy_byte` | `uint8_t` | Byte sent when `tx_buf` is `NULL` or shorter |
| `keep_cs_active` | `bool` | Keep CS asserted at end (chain support) |

> **Usage**: Full-duplex — both `tx_buf`/`rx_buf` set and `tx_len==rx_len`; half-duplex TX — `rx_buf` `NULL`; half-duplex RX — `tx_buf` `NULL`, master transmits `dummy_byte` to clock reads.

#### SPI_CFG — SPI Configuration

| Field | Type | Description |
| --- | --- | --- |
| `role` | `SPI_ROLE` | Master/slave role |
| `mode` | `SPI_MODE` | SPI mode 0–3 |
| `bit_order` | `SPI_BIT_ORDER` | Bit order |
| `data_size` | `SPI_DATA_SIZE` | Data frame size (bit count, 0 = invalid) |
| `lines` | `SPI_LINES` | Default line mode |
| `ss_mode` | `SPI_SS_MODE` | Chip-select management mode |
| `ss_id` | `uint8_t` | Hardware CS index when `ss_mode==SPI_SS_HARD_MULTI` |
| `pins` | `SPI_PIN_CFG` | Pin configuration |
| `speed_hz` | `SPI_SPEED` | SCK frequency in Hz, 0 = invalid |
| `timing` | `SPI_TIMING` | Secondary timing (cs lead/trail, sample delay, ...) |
| `tx_mode` / `rx_mode` | `SPI_XFER_MODE` | TX/RX transfer mode |
| `is_half_duplex` | `bool` | Single bidirectional line (3-wire) |
| `is_three_wire` | `bool` | MOSI used bidirectionally, no MISO |
| `is_turbo` | `bool` | High-speed drive / fast edges |
| `enable_crc` | `bool` | Enable CRC |
| `crc_poly` | `uint16_t` | CRC polynomial (e.g., 0x07 for CRC-8) |
| `crc_width` | `uint8_t` | CRC width (typically 7 or 8) |
| `dma_tx_fifo_threshold` / `dma_rx_fifo_threshold` | `uint32_t` | DMA FIFO water-mark |

### 6.6 Callback Types

| Type | Signature | Description |
| --- | --- | --- |
| `SPI_TX_CB` | `void (*)(SPI_ID id, SPI_EVENT event, void *arg)` | TX event callback |
| `SPI_RX_CB` | `void (*)(SPI_ID id, SPI_EVENT event, SPI_ERR err, void *arg)` | RX event callback |
| `SPI_ERR_CB` | `void (*)(SPI_ID id, SPI_ERR err, void *arg)` | Error callback |
| `SPI_SLAVE_CB` | `void (*)(SPI_ID id, SPI_EVENT event, void *arg)` | Slave listen callback, triggered on CS assert/deassert |

### 6.7 API Functions

#### Init / Close / Config

| Function | Signature | Description |
| --- | --- | --- |
| `hal_spi_init` | `int8_t hal_spi_init(SPI_ID id, SPI_CFG *config)` | Initialize SPI instance |
| `hal_spi_close` | `int8_t hal_spi_close(SPI_ID id)` | Close SPI instance |
| `hal_spi_get_config` | `int8_t hal_spi_get_config(SPI_ID id, SPI_CFG *config)` | Retrieve current configuration |

#### Per-Attribute Setters / Getters

| Function | Key Parameters | Return |
| --- | --- | --- |
| `hal_spi_set_role` / `hal_spi_get_role` | `role`: `SPI_ROLE` | `_HAL_OK`/negative |
| `hal_spi_set_mode` / `hal_spi_get_mode` | `mode`: `SPI_MODE` | same |
| `hal_spi_set_cpol` / `hal_spi_get_cpol` | `cpol`: `SPI_CPOL` | same |
| `hal_spi_set_cpha` / `hal_spi_get_cpha` | `cpha`: `SPI_CPHA` | same |
| `hal_spi_set_bit_order` / `hal_spi_get_bit_order` | `bit_order`: `SPI_BIT_ORDER` | same |
| `hal_spi_set_data_size` / `hal_spi_get_data_size` | `data_size`: `SPI_DATA_SIZE` | same |
| `hal_spi_set_lines` / `hal_spi_get_lines` | `lines`: `SPI_LINES` | same |
| `hal_spi_set_ss_mode` / `hal_spi_get_ss_mode` | `ss_mode`: `SPI_SS_MODE`; `ss_id`: `uint8_t` | same |
| `hal_spi_set_speed` / `hal_spi_get_speed` | `speed_hz`: `SPI_SPEED` | same |
| `hal_spi_set_timing` / `hal_spi_get_timing` | `timing`: `SPI_TIMING *` | same |
| `hal_spi_set_half_duplex` / `hal_spi_get_half_duplex` | `enable`: `bool` | same |
| `hal_spi_set_three_wire` / `hal_spi_get_three_wire` | `enable`: `bool` | same |
| `hal_spi_set_turbo` / `hal_spi_get_turbo` | `enable`: `bool` | same |
| `hal_spi_set_crc` / `hal_spi_get_crc` | `enable`: `bool`; `poly`: `uint16_t`; `width`: `uint8_t` | same |
| `hal_spi_set_xfer_mode` / `hal_spi_get_xfer_mode` | `tx_mode`, `rx_mode`: `SPI_XFER_MODE` | same |
| `hal_spi_set_dma_threshold` / `hal_spi_get_dma_threshold` | `tx_threshold`, `rx_threshold`: `uint32_t` | same |

#### Pin Remap / Polarity

| Function | Signature | Description |
| --- | --- | --- |
| `hal_spi_set_pins` | `int8_t hal_spi_set_pins(SPI_ID id, GPIO_PIN sck_pin, GPIO_PIN mosi_pin, GPIO_PIN miso_pin)` | Set SCK/MOSI/MISO |
| `hal_spi_set_cs_pin` | `int8_t hal_spi_set_cs_pin(SPI_ID id, GPIO_PIN cs_pin)` | Set CS pin |
| `hal_spi_set_sck_invert` | `int8_t hal_spi_set_sck_invert(SPI_ID id, bool invert)` | Invert SCK polarity |
| `hal_spi_set_mosi_invert` | `int8_t hal_spi_set_mosi_invert(SPI_ID id, bool invert)` | Invert MOSI polarity |
| `hal_spi_set_miso_invert` | `int8_t hal_spi_set_miso_invert(SPI_ID id, bool invert)` | Invert MISO polarity |
| `hal_spi_set_swap_miso_mosi` | `int8_t hal_spi_set_swap_miso_mosi(SPI_ID id, bool swap)` | Swap MISO/MOSI |

#### Chip-Select Control (software CS mode)

| Function | Signature | Description |
| --- | --- | --- |
| `hal_spi_select` | `int8_t hal_spi_select(SPI_ID id)` | Drive CS low (active), applying `cs_lead_ns` timing |
| `hal_spi_deselect` | `int8_t hal_spi_deselect(SPI_ID id)` | Drive CS high (inactive), applying `cs_trail_ns` |
| `hal_spi_cs_set` | `int8_t hal_spi_cs_set(SPI_ID id, uint8_t ss_id)` | In `SPI_SS_HARD_MULTI` mode, select hardware CS for next transfer |

#### Master Blocking Transfers

| Function | Signature | Description |
| --- | --- | --- |
| `hal_spi_master_send` | `int8_t hal_spi_master_send(SPI_ID id, uint8_t *tx_buf, uint32_t tx_len, uint32_t timeout_ms)` | Send `tx_len` bytes (full-duplex data on MISO discarded) |
| `hal_spi_master_recv` | `int8_t hal_spi_master_recv(SPI_ID id, uint8_t *rx_buf, uint32_t rx_len, uint8_t dummy_byte, uint32_t timeout_ms)` | Receive `rx_len` bytes (transmits `dummy_byte` on MOSI to clock reads) |
| `hal_spi_master_transfer` | `int8_t hal_spi_master_transfer(SPI_ID id, SPI_MSG *msg, uint32_t timeout_ms)` | Full-duplex / half-duplex generic transfer; `tx_len`/`rx_len` may differ, shorter side padded with `dummy_byte` |

#### Master Async Transfers

| Function | Signature | Description |
| --- | --- | --- |
| `hal_spi_master_send_async` | `int8_t hal_spi_master_send_async(SPI_ID id, uint8_t *tx_buf, uint32_t tx_len)` | Async send, completion via `SPI_TX_CB` |
| `hal_spi_master_recv_async` | `int8_t hal_spi_master_recv_async(SPI_ID id, uint8_t *rx_buf, uint32_t rx_len, uint8_t dummy_byte)` | Async receive |
| `hal_spi_master_transfer_async` | `int8_t hal_spi_master_transfer_async(SPI_ID id, SPI_MSG *msg)` | Async generic transfer |
| `hal_spi_master_abort` | `int8_t hal_spi_master_abort(SPI_ID id)` | Abort async transfer |

#### Slave Listen / Transfer

| Function | Signature | Description |
| --- | --- | --- |
| `hal_spi_slave_listen` | `int8_t hal_spi_slave_listen(SPI_ID id, SPI_SLAVE_CB cb, void *arg)` | Enable slave listening, CS events reported via callback |
| `hal_spi_slave_stop_listen` | `int8_t hal_spi_slave_stop_listen(SPI_ID id)` | Stop listening |
| `hal_spi_slave_read` | `int32_t hal_spi_slave_read(SPI_ID id, uint8_t *rx_buf, uint32_t max_len, uint32_t timeout_ms)` | Slave blocking read, returns actual count received before CS deassert |
| `hal_spi_slave_write` | `int32_t hal_spi_slave_write(SPI_ID id, uint8_t *tx_buf, uint32_t len, uint32_t timeout_ms)` | Slave blocking write, returns bytes actually shifted out |
| `hal_spi_slave_set_rx_buffer` | `int8_t hal_spi_slave_set_rx_buffer(SPI_ID id, uint8_t *buf, uint32_t len)` | Slave async RX buffer |
| `hal_spi_slave_set_tx_buffer` | `int8_t hal_spi_slave_set_tx_buffer(SPI_ID id, uint8_t *buf, uint32_t len)` | Slave async TX buffer |

#### Status / Error / Flush / Pending

| Function | Signature | Return |
| --- | --- | --- |
| `hal_spi_get_status` | `SPI_STATUS hal_spi_get_status(SPI_ID id)` | Status enum |
| `hal_spi_get_error` | `SPI_ERR hal_spi_get_error(SPI_ID id)` | Error bitmask |
| `hal_spi_clear_error` | `int8_t hal_spi_clear_error(SPI_ID id)` | `_HAL_OK`/negative |
| `hal_spi_flush` | `int8_t hal_spi_flush(SPI_ID id)` | Flush FIFO |
| `hal_spi_tx_pending` | `int32_t hal_spi_tx_pending(SPI_ID id)` | Bytes still to be pushed out; negative on error |
| `hal_spi_rx_pending` | `int32_t hal_spi_rx_pending(SPI_ID id)` | Bytes available to read; negative on error |

#### Interrupt Handler Registration

| Function | Signature | Description |
| --- | --- | --- |
| `hal_spi_set_tx_handler` | `int8_t hal_spi_set_tx_handler(SPI_ID id, SPI_TX_CB cb, void *arg)` | Register TX callback |
| `hal_spi_set_rx_handler` | `int8_t hal_spi_set_rx_handler(SPI_ID id, SPI_RX_CB cb, void *arg)` | Register RX callback |
| `hal_spi_set_err_handler` | `int8_t hal_spi_set_err_handler(SPI_ID id, SPI_ERR_CB cb, void *arg)` | Register error callback |
| `hal_spi_set_slave_handler` | `int8_t hal_spi_set_slave_handler(SPI_ID id, SPI_SLAVE_CB cb, void *arg)` | Register slave listen callback |

## 7. QSPI Module (qspi/hal_qspi.h)

The QSPI subsystem targets SPI Flash, providing indirect / memory-mapped XIP / auto-polling modes, 1/2/4/8 lines, SDR/DDR, 8/16/24/32-bit address, 5-phase command (instruction / address / alternate / dummy / data), prefetch / cache / wrap, poll match (AND/OR/CLR), and DMA transfer.

### 7.1 Macro Definitions

| Macro | Value | Description |
| --- | --- | --- |
| `QSPI_ID_INVALID` | 0 | Invalid QSPI index |
| `QSPI_ID_MAX` | 4 | Upper bound of QSPI index |
| `QSPI_PIN_INVALID` | `GPIO_PIN_INVALID` | Invalid pin |

### 7.2 Type Definitions

| Type | Base | Description |
| --- | --- | --- |
| `QSPI_ID` | `int8_t` | QSPI instance index |
| `QSPI_ERR` | `uint32_t` | Error flag bitmask |

### 7.3 Enumerations

#### QSPI_MODE — Operating Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `QSPI_MODE_INVALID` | -1 | Invalid |
| `QSPI_MODE_INDIRECT` | 0 | Indirect: every transfer issued by software |
| `QSPI_MODE_MEMORY_MAPPED` | 1 | Memory-mapped XIP: CPU reads mapped region directly |
| `QSPI_MODE_STATUS_POLLING` | 2 | Auto-poll status register until match |

#### QSPI_LINES — IO Lines

| Enumerator | Value | Description |
| --- | --- | --- |
| `QSPI_LINES_INVALID` | -1 | Invalid |
| `QSPI_LINES_1` | 1 | 1 line |
| `QSPI_LINES_2` | 2 | 2 lines |
| `QSPI_LINES_4` | 4 | 4 lines |
| `QSPI_LINES_8` | 8 | 8 lines |

#### QSPI_CLOCK_MODE — Clock Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `QSPI_CLOCK_MODE_INVALID` | -1 | Invalid |
| `QSPI_CLOCK_MODE_0` | 0 | CPOL=0, CPHA=0 |
| `QSPI_CLOCK_MODE_1` | 1 | CPOL=0, CPHA=1 |
| `QSPI_CLOCK_MODE_2` | 2 | CPOL=1, CPHA=0 |
| `QSPI_CLOCK_MODE_3` | 3 | CPOL=1, CPHA=1 |

#### QSPI_DDR — Sampling Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `QSPI_DDR_INVALID` | -1 | Invalid |
| `QSPI_DDR_SDR` | 0 | Single data rate, sample on one edge |
| `QSPI_DDR_DDR` | 1 | Double data rate, sample on both edges |

#### QSPI_ADDR_WIDTH — Address Width

| Enumerator | Value | Description |
| --- | --- | --- |
| `QSPI_ADDR_WIDTH_INVALID` | -1 | Invalid |
| `QSPI_ADDR_WIDTH_8BIT` | 8 | 8-bit address |
| `QSPI_ADDR_WIDTH_16BIT` | 16 | 16-bit address |
| `QSPI_ADDR_WIDTH_24BIT` | 24 | 24-bit address |
| `QSPI_ADDR_WIDTH_32BIT` | 32 | 32-bit address |

#### QSPI_XFER_MODE — Transfer Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `QSPI_XFER_MODE_INVALID` | -1 | Invalid |
| `QSPI_XFER_MODE_POLLING` | 0 | Polling |
| `QSPI_XFER_MODE_INTERRUPT` | 1 | Interrupt |
| `QSPI_XFER_MODE_DMA` | 2 | DMA |

#### QSPI_POLL_MATCH_MODE — Auto-Polling Match Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `QSPI_POLL_MATCH_INVALID` | -1 | Invalid |
| `QSPI_POLL_MATCH_AND` | 0 | Match when `(status & mask) == match` |
| `QSPI_POLL_MATCH_OR` | 1 | Match when `(status & mask) != 0` |
| `QSPI_POLL_MATCH_CLR` | 2 | Match when `(status & mask) == 0` |

#### QSPI_STATUS — Runtime Status

| Enumerator | Value | Description |
| --- | --- | --- |
| `QSPI_STATUS_INVALID` | -1 | Invalid |
| `QSPI_STATUS_IDLE` | 0 | Idle |
| `QSPI_STATUS_BUSY` | 1 | Indirect transfer in progress |
| `QSPI_STATUS_MAPPED` | 2 | Memory-mapped mode active |
| `QSPI_STATUS_POLLING` | 3 | Auto-polling running |
| `QSPI_STATUS_ERROR` | 4 | Error |

#### QSPI_EVENT — Interrupt Event

| Enumerator | Value | Description |
| --- | --- | --- |
| `QSPI_EVENT_INVALID` | -1 | Invalid |
| `QSPI_EVENT_CMD_DONE` | 0 | Indirect command finished |
| `QSPI_EVENT_TX_DONE` | 1 | TX finished |
| `QSPI_EVENT_RX_DONE` | 2 | RX finished |
| `QSPI_EVENT_FIFO_THRESHOLD` | 3 | FIFO reached water-mark |
| `QSPI_EVENT_POLL_MATCH` | 4 | Auto-polling match found |
| `QSPI_EVENT_POLL_TIMEOUT` | 5 | Polling timeout |
| `QSPI_EVENT_ERROR` | 6 | Error |

### 7.4 Error Flag Macros (bitmask)

| Macro | Bit | Description |
| --- | --- | --- |
| `QSPI_ERR_NONE` | 0 | No error |
| `QSPI_ERR_TIMEOUT` | bit 0 | Timeout |
| `QSPI_ERR_OVERRUN` | bit 1 | Overrun |
| `QSPI_ERR_UNDERRUN` | bit 2 | Underrun |
| `QSPI_ERR_FIFO_OVF` | bit 3 | FIFO overflow |
| `QSPI_ERR_DMA` | bit 4 | DMA error |
| `QSPI_ERR_ADDR_INVALID` | bit 5 | Address outside mapped region |
| `QSPI_ERR_MODE_FAULT` | bit 6 | Illegal mode transition |
| `QSPI_ERR_NOT_READY` | bit 7 | Flash busy, command rejected |
| `QSPI_ERR_CMD_TIMEOUT` | bit 8 | Indirect command timeout |
| `QSPI_ERR_PREFETCH` | bit 9 | Prefetch error |
| `QSPI_ERR_BUSY` | bit 10 | Peripheral busy |

### 7.5 Structures

#### QSPI_PIN_CFG — QSPI Pin Configuration

| Field | Type | Description |
| --- | --- | --- |
| `sck_pin` | `GPIO_PIN` | SCK pin |
| `cs_pin` | `GPIO_PIN` | CS pin |
| `io0_pin` | `GPIO_PIN` | MOSI in 1-line mode |
| `io1_pin` | `GPIO_PIN` | MISO in 1-line mode; `QSPI_PIN_INVALID` if unused |
| `io2_pin` | `GPIO_PIN` | WP in 1/2-line; `QSPI_PIN_INVALID` if unused |
| `io3_pin` | `GPIO_PIN` | HOLD in 1/2-line; `QSPI_PIN_INVALID` if unused |
| `io4_pin` ~ `io7_pin` | `GPIO_PIN` | 8-line mode only |
| `dqs_pin` | `GPIO_PIN` | Data strobe for DDR; `QSPI_PIN_INVALID` if unused |
| `sck_invert` | `bool` | Invert SCK polarity |

#### QSPI_TIMING — QSPI Timing Parameters

| Field | Type | Description |
| --- | --- | --- |
| `clock_hz` | `uint32_t` | Actual SCK frequency (SDR) |
| `ddr_clock_hz` | `uint32_t` | Actual SCK frequency (DDR, per-edge) |
| `cs_lead_ns` | `uint32_t` | CS setup time before first SCK edge |
| `cs_trail_ns` | `uint32_t` | CS hold time after last SCK edge |
| `cs_inactive_ns` | `uint32_t` | Minimum CS inactive interval |
| `sample_delay_ns` | `uint32_t` | Extra sampling delay |
| `enable_sample_delay` | `bool` | Enable sampling delay |
| `enable_ddr_hold` | `bool` | Extend data hold time for DDR |

#### QSPI_CMD — 5-Phase Command Descriptor

| Field | Type | Description |
| --- | --- | --- |
| `instruction` | `uint8_t` | Command opcode |
| `inst_lines` | `QSPI_LINES` | Lines for instruction phase |
| `address` | `uint32_t` | Address value, 0 = no address phase |
| `addr_width` | `QSPI_ADDR_WIDTH` | Address width 8/16/24/32-bit |
| `addr_lines` | `QSPI_LINES` | Lines for address phase |
| `alt` | `uint32_t` | Alternate / mode bytes, right-aligned |
| `alt_len` | `uint8_t` | Alternate phase length, 0 = none; 1–4 |
| `alt_lines` | `QSPI_LINES` | Lines for alternate phase |
| `dummy_cycles` | `uint8_t` | Dummy cycles (SCK cycles, not bytes), 0 = none |
| `tx_buf` | `const uint8_t *` | Write data buffer, `NULL` for read commands |
| `rx_buf` | `uint8_t *` | Read data buffer, `NULL` for write commands |
| `data_len` | `uint32_t` | Data phase length in bytes |
| `data_lines` | `QSPI_LINES` | Lines for data phase |
| `keep_cs_active` | `bool` | Keep CS asserted at end (chain) |

> **Note**: Phases with zero length are skipped. Only one of `tx_buf` / `rx_buf` may be set.

#### QSPI_MEM_MAP — Memory-Mapped (XIP) Configuration

| Field | Type | Description |
| --- | --- | --- |
| `read_cmd` | `QSPI_CMD` | Template for CPU reads |
| `write_cmd` | `QSPI_CMD` | Template for CPU writes |
| `mem_base_addr` | `uint32_t` | Mapped base in MCU address space |
| `mem_size` | `uint32_t` | Size of mapped region in bytes |
| `timeout_ms` | `uint32_t` | Memory-mapped access timeout |
| `enable_prefetch` | `bool` | Enable prefetch buffer |
| `enable_wrap` | `bool` | Enable wrap |
| `wrap_size` | `uint8_t` | Wrap size 8/16/32/64 bytes, 0 = no wrap |

#### QSPI_POLL — Auto-Polling Configuration

| Field | Type | Description |
| --- | --- | --- |
| `poll_cmd` | `QSPI_CMD` | Command to read the status register |
| `interval_us` | `uint32_t` | Poll interval, 0 = hw default |
| `timeout_ms` | `uint32_t` | Overall polling timeout |
| `mask` | `uint8_t` | Bits to consider |
| `match` | `uint8_t` | Expected value after masking |
| `match_mode` | `QSPI_POLL_MATCH_MODE` | Match mode |

#### QSPI_CFG — QSPI Configuration

| Field | Type | Description |
| --- | --- | --- |
| `mode` | `QSPI_MODE` | Operating mode |
| `lines` | `QSPI_LINES` | Default IO width |
| `clock_mode` | `QSPI_CLOCK_MODE` | Clock mode |
| `ddr` | `QSPI_DDR` | SDR / DDR |
| `clock_hz` | `uint32_t` | Actual SCK, 0 = hw default for mode |
| `pins` | `QSPI_PIN_CFG` | Pin configuration |
| `timing` | `QSPI_TIMING` | Timing configuration |
| `xfer_mode` | `QSPI_XFER_MODE` | How indirect transfers are issued |
| `fifo_threshold` | `uint32_t` | FIFO water-mark for IRQ/DMA |
| `enable_prefetch` | `bool` | Enable prefetch |
| `enable_cache` | `bool` | Enable QSPI cache |
| `wrap_size` | `uint8_t` | Wrap size, 0 = no wrap; else 8/16/32/64 |

### 7.6 Callback Types

| Type | Signature | Description |
| --- | --- | --- |
| `QSPI_CB` | `void (*)(QSPI_ID id, QSPI_EVENT event, QSPI_ERR err, void *arg)` | General event callback |
| `QSPI_POLL_CB` | `void (*)(QSPI_ID id, QSPI_EVENT event, uint8_t status, void *arg)` | Polling callback, `status` is the value read on match |

### 7.7 API Functions

#### Init / Close / Config

| Function | Signature | Description |
| --- | --- | --- |
| `hal_qspi_init` | `int8_t hal_qspi_init(QSPI_ID id, QSPI_CFG *config)` | Initialize QSPI instance |
| `hal_qspi_close` | `int8_t hal_qspi_close(QSPI_ID id)` | Close QSPI instance |
| `hal_qspi_get_config` | `int8_t hal_qspi_get_config(QSPI_ID id, QSPI_CFG *config)` | Retrieve current configuration |

#### Per-Attribute Setters / Getters

| Function | Key Parameters | Return |
| --- | --- | --- |
| `hal_qspi_set_mode` / `hal_qspi_get_mode` | `mode`: `QSPI_MODE` | `_HAL_OK`/negative |
| `hal_qspi_set_lines` / `hal_qspi_get_lines` | `lines`: `QSPI_LINES` | same |
| `hal_qspi_set_clock_mode` / `hal_qspi_get_clock_mode` | `clock_mode`: `QSPI_CLOCK_MODE` | same |
| `hal_qspi_set_ddr` / `hal_qspi_get_ddr` | `ddr`: `QSPI_DDR` | same |
| `hal_qspi_set_clock_hz` / `hal_qspi_get_clock_hz` | `clock_hz`: `uint32_t` | same |
| `hal_qspi_set_timing` / `hal_qspi_get_timing` | `timing`: `QSPI_TIMING *` | same |
| `hal_qspi_set_xfer_mode` / `hal_qspi_get_xfer_mode` | `xfer_mode`: `QSPI_XFER_MODE` | same |
| `hal_qspi_set_fifo_threshold` / `hal_qspi_get_fifo_threshold` | `threshold`: `uint32_t` | same |
| `hal_qspi_set_prefetch` / `hal_qspi_get_prefetch` | `enable`: `bool` | same |
| `hal_qspi_set_cache` / `hal_qspi_get_cache` | `enable`: `bool` | same |
| `hal_qspi_set_wrap` / `hal_qspi_get_wrap` | `wrap_size`: `uint8_t` | same |

#### Pin Remap / Polarity

| Function | Signature | Description |
| --- | --- | --- |
| `hal_qspi_set_pins` | `int8_t hal_qspi_set_pins(QSPI_ID id, QSPI_PIN_CFG *pins)` | Set all pins |
| `hal_qspi_set_cs_pin` | `int8_t hal_qspi_set_cs_pin(QSPI_ID id, GPIO_PIN cs_pin)` | Set CS pin |
| `hal_qspi_set_sck_invert` | `int8_t hal_qspi_set_sck_invert(QSPI_ID id, bool invert)` | Invert SCK polarity |

#### Indirect Transfers (QSPI_MODE_INDIRECT)

| Function | Signature | Description |
| --- | --- | --- |
| `hal_qspi_send_cmd` | `int8_t hal_qspi_send_cmd(QSPI_ID id, QSPI_CMD *cmd, uint32_t timeout_ms)` | Issue a 5-phase command, blocking until completion or timeout |
| `hal_qspi_send_cmd_async` | `int8_t hal_qspi_send_cmd_async(QSPI_ID id, QSPI_CMD *cmd)` | Async command, completion via `QSPI_CB` |
| `hal_qspi_abort` | `int8_t hal_qspi_abort(QSPI_ID id)` | Abort in-progress indirect transfer |
| `hal_qspi_read` | `int8_t hal_qspi_read(QSPI_ID id, uint8_t opcode, QSPI_LINES lines, uint32_t addr, QSPI_ADDR_WIDTH addr_width, uint8_t dummy_cycles, uint8_t *buf, uint32_t len, uint32_t timeout_ms)` | Convenience read wrapper |
| `hal_qspi_write` | `int8_t hal_qspi_write(QSPI_ID id, uint8_t opcode, QSPI_LINES lines, uint32_t addr, QSPI_ADDR_WIDTH addr_width, const uint8_t *buf, uint32_t len, uint32_t timeout_ms)` | Convenience write wrapper |
| `hal_qspi_read_async` | `int8_t hal_qspi_read_async(QSPI_ID id, uint8_t opcode, QSPI_LINES lines, uint32_t addr, QSPI_ADDR_WIDTH addr_width, uint8_t dummy_cycles, uint8_t *buf, uint32_t len)` | Async convenience read |
| `hal_qspi_write_async` | `int8_t hal_qspi_write_async(QSPI_ID id, uint8_t opcode, QSPI_LINES lines, uint32_t addr, QSPI_ADDR_WIDTH addr_width, const uint8_t *buf, uint32_t len)` | Async convenience write |

#### Memory-Mapped Mode (XIP)

| Function | Signature | Description |
| --- | --- | --- |
| `hal_qspi_enable_memory_mapped` | `int8_t hal_qspi_enable_memory_mapped(QSPI_ID id, QSPI_MEM_MAP *mem)` | Enter memory-mapped mode; controller serves CPU accesses using `read_cmd`/`write_cmd` templates. Indirect transfers rejected after this |
| `hal_qspi_disable_memory_mapped` | `int8_t hal_qspi_disable_memory_mapped(QSPI_ID id)` | Exit memory-mapped mode |
| `hal_qspi_is_memory_mapped` | `bool hal_qspi_is_memory_mapped(QSPI_ID id)` | Query whether memory-mapped mode is active |

#### Auto-Polling (status register)

| Function | Signature | Description |
| --- | --- | --- |
| `hal_qspi_start_polling` | `int8_t hal_qspi_start_polling(QSPI_ID id, QSPI_POLL *poll, QSPI_POLL_CB cb, void *arg)` | Start auto-polling; `QSPI_POLL_CB` invoked on match or timeout |
| `hal_qspi_stop_polling` | `int8_t hal_qspi_stop_polling(QSPI_ID id)` | Stop polling |
| `hal_qspi_read_status` | `int8_t hal_qspi_read_status(QSPI_ID id, uint8_t opcode, QSPI_LINES lines, uint8_t *status, uint32_t timeout_ms)` | One-shot blocking status register read (for busy-wait when no hw auto-polling) |

#### Status / Error / Flush / Pending

| Function | Signature | Return |
| --- | --- | --- |
| `hal_qspi_get_status` | `QSPI_STATUS hal_qspi_get_status(QSPI_ID id)` | Status enum |
| `hal_qspi_get_error` | `QSPI_ERR hal_qspi_get_error(QSPI_ID id)` | Error bitmask |
| `hal_qspi_clear_error` | `int8_t hal_qspi_clear_error(QSPI_ID id)` | `_HAL_OK`/negative |
| `hal_qspi_flush` | `int8_t hal_qspi_flush(QSPI_ID id)` | Flush FIFO |
| `hal_qspi_tx_pending` | `int32_t hal_qspi_tx_pending(QSPI_ID id)` | Bytes still to be pushed out; negative on error |
| `hal_qspi_rx_pending` | `int32_t hal_qspi_rx_pending(QSPI_ID id)` | Bytes available to read; negative on error |

#### Interrupt Handler Registration

| Function | Signature | Description |
| --- | --- | --- |
| `hal_qspi_set_handler` | `int8_t hal_qspi_set_handler(QSPI_ID id, QSPI_CB cb, void *arg)` | Register general event callback |
| `hal_qspi_set_poll_handler` | `int8_t hal_qspi_set_poll_handler(QSPI_ID id, QSPI_POLL_CB cb, void *arg)` | Register polling callback |

---

## 8. Timer Module (timer/hal_timer.h)

The Timer subsystem provides time base (up / down / center-aligned 1-3), prescaler / period / repetition counter, internal / external ETR / cascaded / encoder clock, up to 6 capture-compare channels + 3 complementary outputs (CH1N–CH3N), output compare (11 modes), PWM (frequency / permille duty / microsecond & nanosecond pulse), input capture (edge / prescaler / filter / direct / indirect / TRC), dead-time + dual break inputs + BDTR advanced-control, quadrature encoder interface (x2/x4 + index), one-pulse mode, and master/slave cascade + TRGO / trigger selection.

### 8.1 Macro Definitions

| Macro | Value | Description |
| --- | --- | --- |
| `TIMER_ID_INVALID` | 0 | Invalid Timer index |
| `TIMER_ID_MAX` | 16 | Upper bound of Timer index |
| `TIMER_PIN_INVALID` | `GPIO_PIN_INVALID` | Invalid pin |

#### Channel Index Macros

| Macro | Value | Description |
| --- | --- | --- |
| `TIMER_CH_INVALID` | -1 | Invalid channel index sentinel |
| `TIMER_CHN_INVALID` | -1 | Invalid complementary channel index sentinel |
| `TIMER_CH_MAX` | 6 | Maximum number of main capture-compare channels (array sizing) |
| `TIMER_CHN_MAX` | 3 | Maximum number of complementary output channels (array sizing) |

> Channel indices are plain 0-based integers of type `TIMER_CH_IDX` (`int8_t`). Individual channel macros (`TIMER_CH1`–`TIMER_CH6`, `TIMER_CHN1`–`TIMER_CHN3`) have been removed — pass the channel number directly (e.g. `0`, `1`, `2`). Not all MCUs have the same number of channels or use the same indexing scheme; the adaptation layer maps the index to hardware-specific channel identifiers and returns `_HAL_ERR_NOT_SUPPORTED` when the requested channel does not exist.

### 8.2 Type Definitions

| Type | Base | Description |
| --- | --- | --- |
| `TIMER_ID` | `int8_t` | Timer instance index |
| `TIMER_CH_IDX` | `int8_t` | Channel index (0-based integer). Main channels: 0 .. `TIMER_CH_MAX`-1; complementary: 0 .. `TIMER_CHN_MAX`-1. The adaptation layer validates the range per MCU |
| `TIMER_ERR` | `uint32_t` | Error flag bitmask |
| `TIMER_CLK_DIV` | `uint16_t` | Clock division factor (DTS). Plain integer holding the actual division factor (e.g. 1, 2, 4, 8, 16); `TIMER_CLK_DIV_INVALID` (0) = invalid. Not all MCUs are limited to power-of-2 divisors, so this is a typedef rather than an enumeration — the adaptation layer validates the requested value against hardware capability and returns `_HAL_ERR_NOT_SUPPORTED` when it cannot be realized |
| `TIMER_ETR_PSC` | `uint16_t` | ETR prescaler division factor. Same semantics as `TIMER_CLK_DIV`: plain integer (1, 2, 4, 8, 16, ...); `TIMER_ETR_PSC_INVALID` (0) = invalid; any value allowed subject to hardware support |
| `TIMER_IC_PSC` | `uint16_t` | Input capture prescaler division factor. Same semantics as `TIMER_CLK_DIV`: plain integer (1, 2, 4, 8, 16, ...); `TIMER_IC_PSC_INVALID` (0) = invalid; any value allowed subject to hardware support |

### 8.3 Enumerations

#### TIMER_DIR — Count Direction

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_DIR_INVALID` | -1 | Invalid |
| `TIMER_DIR_UP` | 0 | Up-counting |
| `TIMER_DIR_DOWN` | 1 | Down-counting |
| `TIMER_DIR_CENTER_ALIGN1` | 2 | Center-aligned 1: OCxREF high while counter < CCR (CH1/CH3) |
| `TIMER_DIR_CENTER_ALIGN2` | 3 | Center-aligned 2: OCxREF high while counter < CCR (CH2/CH4) |
| `TIMER_DIR_CENTER_ALIGN3` | 4 | Center-aligned 3: OCxREF high while counter < CCR (all CH) |

#### TIMER_CLK_SRC — Clock Source

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_CLK_SRC_INVALID` | -1 | Invalid |
| `TIMER_CLK_SRC_INTERNAL` | 0 | Internal clock (APB/AHB bus) |
| `TIMER_CLK_SRC_ETR` | 1 | External trigger input (ETR pin) |
| `TIMER_CLK_SRC_ITR` | 2 | Internal trigger from another timer |
| `TIMER_CLK_SRC_ENCODER` | 3 | Encoder mode (TI1/TI2 quadrature) |
| `TIMER_CLK_SRC_TI1F_ED` | 4 | TI1 filtered edge, used as external clock |

#### TIMER_ETR_POL — ETR Polarity

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_ETR_POL_INVALID` | -1 | Invalid |
| `TIMER_ETR_POL_NON_INVERTED` | 0 | Non-inverted |
| `TIMER_ETR_POL_INVERTED` | 1 | Inverted |

#### TIMER_CH_ROLE — Channel Role

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_CH_ROLE_INVALID` | -1 | Invalid |
| `TIMER_CH_ROLE_NONE` | 0 | Channel unused |
| `TIMER_CH_ROLE_OC` | 1 | Output compare |
| `TIMER_CH_ROLE_PWM` | 2 | PWM output |
| `TIMER_CH_ROLE_PWM_COMPLEMENTARY` | 3 | PWM with complementary output |
| `TIMER_CH_ROLE_INPUT_CAPTURE` | 4 | Input capture |
| `TIMER_CH_ROLE_ONE_PULSE` | 5 | One-pulse mode output |
| `TIMER_CH_ROLE_ENCODER_TI` | 6 | TIx input used by encoder interface |

#### TIMER_OC_MODE — Output Compare Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_OC_MODE_INVALID` | -1 | Invalid |
| `TIMER_OC_FROZEN` | 0 | OCxREF unchanged on match |
| `TIMER_OC_SET_ACTIVE_ON_MATCH` | 1 | OCxREF high on match |
| `TIMER_OC_SET_INACTIVE_ON_MATCH` | 2 | OCxREF low on match |
| `TIMER_OC_TOGGLE` | 3 | OCxREF toggles on match |
| `TIMER_OC_FORCE_ACTIVE` | 4 | Force OCxREF high (manual) |
| `TIMER_OC_FORCE_INACTIVE` | 5 | Force OCxREF low (manual) |
| `TIMER_OC_PWM1` | 6 | PWM mode 1: high while counter < CCR |
| `TIMER_OC_PWM2` | 7 | PWM mode 2: low while counter < CCR |
| `TIMER_OC_RETTRIGGERABLE_OCM` | 8 | Retriggerable OC mode (STM32 G4+) |
| `TIMER_OC_COMBINED_PWM` | 9 | Combined PWM with paired channel |
| `TIMER_OC_ASYMMETRIC_PWM` | 10 | Asymmetric PWM (center-aligned) |

#### TIMER_IC_EDGE — Input Capture Edge

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_IC_EDGE_INVALID` | -1 | Invalid |
| `TIMER_IC_EDGE_RISING` | 0 | Rising edge |
| `TIMER_IC_EDGE_FALLING` | 1 | Falling edge |
| `TIMER_IC_EDGE_BOTH` | 2 | Both edges |

#### TIMER_IC_SEL — Input Capture TI Selection

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_IC_SEL_INVALID` | -1 | Invalid |
| `TIMER_IC_SEL_DIRECT` | 0 | Direct: ICx ← TIxFP of same channel |
| `TIMER_IC_SEL_INDIRECT` | 1 | Indirect: ICx ← TIxFP of opposite channel |
| `TIMER_IC_SEL_TRC` | 2 | ICx ← TRC internal signal |

#### TIMER_CH_POL — Channel Polarity

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_CH_POL_INVALID` | -1 | Invalid |
| `TIMER_CH_POL_HIGH` | 0 | Active high |
| `TIMER_CH_POL_LOW` | 1 | Active low |

#### TIMER_IDLE — Channel Idle State

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_IDLE_INVALID` | -1 | Invalid |
| `TIMER_IDLE_LOW` | 0 | Idle low |
| `TIMER_IDLE_HIGH` | 1 | Idle high |

#### TIMER_ENCODER_MODE — Encoder Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_ENCODER_INVALID` | -1 | Invalid |
| `TIMER_ENCODER_DISABLE` | 0 | Disabled |
| `TIMER_ENCODER_X2_TI1` | 1 | x2 counting on TI1 edges, direction from TI2 |
| `TIMER_ENCODER_X2_TI2` | 2 | x2 counting on TI2 edges, direction from TI1 |
| `TIMER_ENCODER_X4` | 3 | x4 counting on both TI1 and TI2 |

#### TIMER_ENC_POL — Encoder Polarity

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_ENC_POL_INVALID` | -1 | Invalid |
| `TIMER_ENC_POL_NON_INVERTED` | 0 | Non-inverted |
| `TIMER_ENC_POL_INVERTED` | 1 | Inverted |

#### TIMER_ONE_PULSE_MODE — One-Pulse Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_ONE_PULSE_INVALID` | -1 | Invalid |
| `TIMER_ONE_PULSE_DISABLE` | 0 | Disabled |
| `TIMER_ONE_PULSE_RETRIGGERABLE` | 1 | Retriggerable |
| `TIMER_ONE_PULSE_NON_RETRIGGERABLE` | 2 | Non-retriggerable |

#### TIMER_MS_MODE — Master/Slave Mode

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_MS_INVALID` | -1 | Invalid |
| `TIMER_MS_DISABLE` | 0 | Disabled |
| `TIMER_MS_MASTER` | 1 | Master |
| `TIMER_MS_SLAVE` | 2 | Slave |

#### TIMER_TRGO_SRC — TRGO (Master Output Trigger) Source

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_TRGO_INVALID` | -1 | Invalid |
| `TIMER_TRGO_NONE` | 0 | None |
| `TIMER_TRGO_RESET` | 1 | Reset |
| `TIMER_TRGO_ENABLE` | 2 | Enable |
| `TIMER_TRGO_UPDATE` | 3 | Update |
| `TIMER_TRGO_OC1` ~ `TIMER_TRGO_OC6` | 4 ~ 9 | OC1–OC6 compare events |

#### TIMER_TS_SRC — Trigger Selection (Slave Input Trigger Source)

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_TS_INVALID` | -1 | Invalid |
| `TIMER_TS_ITR0` ~ `TIMER_TS_ITR3` | 0 ~ 3 | Internal cascaded from another timer |
| `TIMER_TS_TI1F_ED` | 4 | TI1 filtered, both edges |
| `TIMER_TS_TI1FP1` | 5 | TI1 filtered, polarity-aware |
| `TIMER_TS_TI2FP2` | 6 | TI2 filtered, polarity-aware |
| `TIMER_TS_ETRF` | 7 | ETR filtered |

#### TIMER_SLAVE_MODE — Slave Mode (reaction to trigger)

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_SLAVE_INVALID` | -1 | Invalid |
| `TIMER_SLAVE_DISABLE` | 0 | Disabled |
| `TIMER_SLAVE_RESET` | 1 | Reset counter on trigger |
| `TIMER_SLAVE_GATED` | 2 | Count only while trigger high |
| `TIMER_SLAVE_TRIGGER` | 3 | Start on trigger |
| `TIMER_SLAVE_EXTERNAL_CLOCK1` | 4 | External clock mode 1 |

#### TIMER_AR_PRELOAD — Auto-Reload Preload

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_AR_PRELOAD_INVALID` | -1 | Invalid |
| `TIMER_AR_PRELOAD_DISABLE` | 0 | Disabled |
| `TIMER_AR_PRELOAD_ENABLE` | 1 | Enabled |

#### TIMER_BREAK_POL — Break Polarity

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_BREAK_POL_INVALID` | -1 | Invalid |
| `TIMER_BREAK_POL_LOW` | 0 | Active low |
| `TIMER_BREAK_POL_HIGH` | 1 | Active high |

#### TIMER_STATUS — Runtime Status

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_STATUS_INVALID` | -1 | Invalid |
| `TIMER_STATUS_IDLE` | 0 | Idle |
| `TIMER_STATUS_RUNNING` | 1 | Running |
| `TIMER_STATUS_PAUSED` | 2 | Paused |
| `TIMER_STATUS_ERROR` | 3 | Error |

#### TIMER_EVENT — Interrupt Event

| Enumerator | Value | Description |
| --- | --- | --- |
| `TIMER_EVENT_INVALID` | -1 | Invalid |
| `TIMER_EVENT_UPDATE` | 0 | Counter overflow / underflow / period end |
| `TIMER_EVENT_CC1` ~ `TIMER_EVENT_CC6` | 1 ~ 6 | CH1–CH6 capture/compare events |
| `TIMER_EVENT_TRIGGER` | 7 | Trigger input detected |
| `TIMER_EVENT_BREAK` | 8 | Break input asserted |
| `TIMER_EVENT_BREAK2` | 9 | Second break |
| `TIMER_EVENT_COM` | 10 | Commutation event (complementary switch) |
| `TIMER_EVENT_ENC_INDEX` | 11 | Encoder index detected |
| `TIMER_EVENT_ERROR` | 12 | Error |

### 8.4 Error Flag Macros (bitmask)

| Macro | Bit | Description |
| --- | --- | --- |
| `TIMER_ERR_NONE` | 0 | No error |
| `TIMER_ERR_OVERFLOW` | bit 0 | Counter overflow (up-count) |
| `TIMER_ERR_UNDERFLOW` | bit 1 | Counter underflow (down-count) |
| `TIMER_ERR_IC_OVERRUN` | bit 2 | Capture overran before read |
| `TIMER_ERR_OC_BD_FAIL` | bit 3 | BDTR / output-protection fault |
| `TIMER_ERR_ENC_INDEX_LOST` | bit 4 | Encoder index missed |
| `TIMER_ERR_CLOCK_FAIL` | bit 5 | External clock / ETR failure |
| `TIMER_ERR_DMA` | bit 6 | DMA error |
| `TIMER_ERR_BUSY` | bit 7 | Peripheral busy |
| `TIMER_ERR_INVALID_STATE` | bit 8 | Invalid state |
| `TIMER_ERR_TIMEOUT` | bit 9 | Timeout |

### 8.5 Structures

#### TIMER_CH_CFG — Channel Configuration

| Field | Type | Description |
| --- | --- | --- |
| `role` | `TIMER_CH_ROLE` | Channel role |
| `oc_mode` | `TIMER_OC_MODE` | Output mode (OC / PWM / one-pulse) |
| `ic_edge` | `TIMER_IC_EDGE` | Input capture edge |
| `ic_psc` | `TIMER_IC_PSC` | Input capture prescaler (division factor, 0 = invalid) |
| `ic_sel` | `TIMER_IC_SEL` | Input capture TI selection |
| `ic_filter` | `uint8_t` | Filter length 0..15, 0 = no filter |
| `pol` | `TIMER_CH_POL` | Output polarity |
| `pol_n` | `TIMER_CH_POL` | Complementary output polarity |
| `idle_state` | `TIMER_IDLE` | Output idle level when stopped |
| `idle_state_n` | `TIMER_IDLE` | Complementary idle level |
| `enable_cc_preload` | `bool` | CCR preload (shadow) |
| `enable_fast_mode` | `bool` | Fast output compare mode |
| `enable_complementary` | `bool` | Also drive the CHxN pin |

#### TIMER_BDTR_CFG — Break / Dead-Time / Advanced-Control Block (BDTR)

> Applies to advanced-control timers only; basic / general timers ignore these fields and the corresponding set/get APIs return `_HAL_ERR_NOT_SUPPORTED`.

| Field | Type | Description |
| --- | --- | --- |
| `enable_dead_time` | `bool` | Enable dead time |
| `dead_time_ns` | `uint16_t` | Actual dead-time in ns (not DTG raw bits) |
| `enable_brk` | `bool` | Enable break 1 |
| `brk_pol` | `TIMER_BREAK_POL` | Break 1 polarity |
| `brk_filter` | `uint8_t` | Break 1 filter length 0..15 |
| `enable_brk2` | `bool` | Enable break 2 |
| `brk2_pol` | `TIMER_BREAK_POL` | Break 2 polarity |
| `brk2_filter` | `uint8_t` | Break 2 filter length |
| `automatic_output_enable` | `bool` | AOE: re-enable outputs after break clears |
| `lock_config` | `bool` | LOCK bits to freeze BDTR |
| `off_state_run` | `TIMER_IDLE` | OSSR: idle level when timer not running |
| `off_state_idle` | `TIMER_IDLE` | OSSI: idle level when MOE cleared |

#### TIMER_ENCODER_CFG — Encoder Interface Configuration

| Field | Type | Description |
| --- | --- | --- |
| `mode` | `TIMER_ENCODER_MODE` | Encoder mode |
| `ti1_pol` / `ti2_pol` | `TIMER_ENC_POL` | TI1/TI2 polarity |
| `ic_filter` | `uint8_t` | Filter length 0..15 |
| `enable_index` | `bool` | Enable index input (some MCUs) |
| `index_value` | `int32_t` | Expected position of index, 0 = unused |

#### TIMER_MS_CFG — Master/Slave Configuration

| Field | Type | Description |
| --- | --- | --- |
| `ms_mode` | `TIMER_MS_MODE` | Master/slave mode |
| `trgo_src` | `TIMER_TRGO_SRC` | When master: trigger output source |
| `ts_src` | `TIMER_TS_SRC` | When slave: trigger input source |
| `slave_mode` | `TIMER_SLAVE_MODE` | When slave: reaction to trigger |

#### TIMER_TIMING_CFG — Time Base Configuration

| Field | Type | Description |
| --- | --- | --- |
| `clock_hz` | `uint32_t` | Actual timer input clock, 0 = hw default |
| `prescaler` | `uint32_t` | PSC, counter clock = input / (PSC + 1) |
| `period` | `uint32_t` | ARR (auto-reload), counter wraps here |
| `dir` | `TIMER_DIR` | Count direction |
| `clk_src` | `TIMER_CLK_SRC` | Clock source |
| `clk_div` | `TIMER_CLK_DIV` | DTS division factor, used for dead-time & filter clocking (0 = invalid) |
| `repetition_counter` | `uint8_t` | RC register, 0 = update every period |
| `auto_reload_preload` | `bool` | ARPE: ARR preload (shadow register) |
| `etr_pol` | `TIMER_ETR_POL` | ETR polarity (when `clk_src==ETR`) |
| `etr_psc` | `TIMER_ETR_PSC` | ETR prescaler division factor (0 = invalid) |
| `etr_filter` | `uint8_t` | ETR filter |

#### TIMER_CFG — Timer Overall Configuration

| Field | Type | Description |
| --- | --- | --- |
| `timing` | `TIMER_TIMING_CFG` | Time base configuration |
| `etr_pin` / `brk_pin` / `brk2_pin` | `GPIO_PIN` | ETR / break pins, `TIMER_PIN_INVALID` if unused |
| `ch_pins[TIMER_CH_MAX]` | `GPIO_PIN[]` | CH1–CH6 main output pins |
| `chn_pins[TIMER_CHN_MAX]` | `GPIO_PIN[]` | CH1N–CH3N complementary output pins |
| `channels[TIMER_CH_MAX]` | `TIMER_CH_CFG[]` | Per-channel configuration |
| `bdtr` | `TIMER_BDTR_CFG` | Break / dead-time / advanced control (advanced timers only) |
| `encoder` | `TIMER_ENCODER_CFG` | Encoder interface configuration |
| `master_slave` | `TIMER_MS_CFG` | Master/slave / cascade configuration |
| `one_pulse_mode` | `TIMER_ONE_PULSE_MODE` | One-pulse mode |
| `enable_update_irq` | `bool` | Initial update interrupt enable |
| `enable_cc_irq` | `bool` | Initial capture-compare interrupt enable |
| `enable_trigger_irq` | `bool` | Initial trigger interrupt enable |
| `enable_break_irq` | `bool` | Initial break interrupt enable |
| `enable_com_irq` | `bool` | Initial commutation interrupt enable |

### 8.6 Callback Types

| Type | Signature | Description |
| --- | --- | --- |
| `TIMER_UPDATE_CB` | `void (*)(TIMER_ID id, TIMER_EVENT event, void *arg)` | Update event callback |
| `TIMER_CC_CB` | `void (*)(TIMER_ID id, TIMER_CH_IDX ch, TIMER_EVENT event, uint32_t capture, void *arg)` | Capture/compare callback, `ch` is channel index, `capture` is the captured value |
| `TIMER_TRIGGER_CB` | `void (*)(TIMER_ID id, TIMER_EVENT event, void *arg)` | Trigger event callback |
| `TIMER_BREAK_CB` | `void (*)(TIMER_ID id, TIMER_EVENT event, void *arg)` | Break event callback |
| `TIMER_COM_CB` | `void (*)(TIMER_ID id, TIMER_EVENT event, void *arg)` | Commutation event callback |
| `TIMER_ERR_CB` | `void (*)(TIMER_ID id, TIMER_ERR err, void *arg)` | Error callback |
| `TIMER_ENC_CB` | `void (*)(TIMER_ID id, int32_t count, int8_t index_state, void *arg)` | Encoder callback, `count` is current position, `index_state` is index status |

### 8.7 API Functions

#### Init / Close / Config

| Function | Signature | Description |
| --- | --- | --- |
| `hal_timer_init` | `int8_t hal_timer_init(TIMER_ID id, TIMER_CFG *config)` | Initialize timer per `config` |
| `hal_timer_close` | `int8_t hal_timer_close(TIMER_ID id)` | Close timer |
| `hal_timer_get_config` | `int8_t hal_timer_get_config(TIMER_ID id, TIMER_CFG *config)` | Retrieve current configuration |

#### Time Base Setters / Getters

| Function | Key Parameters | Return |
| --- | --- | --- |
| `hal_timer_set_dir` / `hal_timer_get_dir` | `dir`: `TIMER_DIR` | `_HAL_OK`/negative |
| `hal_timer_set_prescaler` / `hal_timer_get_prescaler` | `prescaler`: `uint32_t` | same |
| `hal_timer_set_period` / `hal_timer_get_period` | `period`: `uint32_t` | same |
| `hal_timer_set_clock_src` / `hal_timer_get_clock_src` | `src`: `TIMER_CLK_SRC` | same |
| `hal_timer_set_clock_div` / `hal_timer_get_clock_div` | `div`: `TIMER_CLK_DIV` | same |
| `hal_timer_set_clock_hz` / `hal_timer_get_clock_hz` | `clock_hz`: `uint32_t` | same |
| `hal_timer_set_repetition_counter` / `hal_timer_get_repetition_counter` | `rc`: `uint8_t` | same |
| `hal_timer_set_auto_reload_preload` / `hal_timer_get_auto_reload_preload` | `arpe`: `TIMER_AR_PRELOAD` | same |
| `hal_timer_set_etr` / `hal_timer_get_etr` | `pol`: `TIMER_ETR_POL`; `psc`: `TIMER_ETR_PSC`; `filter`: `uint8_t` | same |
| `hal_timer_set_one_pulse_mode` / `hal_timer_get_one_pulse_mode` | `mode`: `TIMER_ONE_PULSE_MODE` | same |

#### Counter Control

| Function | Signature | Return |
| --- | --- | --- |
| `hal_timer_start` | `int8_t hal_timer_start(TIMER_ID id)` | Start timer; `_HAL_OK`/negative |
| `hal_timer_stop` | `int8_t hal_timer_stop(TIMER_ID id)` | Stop timer; same |
| `hal_timer_pause` | `int8_t hal_timer_pause(TIMER_ID id)` | Pause; same |
| `hal_timer_resume` | `int8_t hal_timer_resume(TIMER_ID id)` | Resume; same |
| `hal_timer_reset_counter` | `int8_t hal_timer_reset_counter(TIMER_ID id)` | Reset counter; same |
| `hal_timer_get_counter` | `int32_t hal_timer_get_counter(TIMER_ID id)` | Current count; negative on error |
| `hal_timer_set_counter` | `int8_t hal_timer_set_counter(TIMER_ID id, int32_t value)` | Set count; `_HAL_OK`/negative |
| `hal_timer_get_frequency` | `uint32_t hal_timer_get_frequency(TIMER_ID id)` | Actual counter tick frequency (Hz) |
| `hal_timer_get_resolution_bits` | `uint8_t hal_timer_get_resolution_bits(TIMER_ID id)` | Resolution bits (16/32/64 etc.) |

#### Channel Configuration

| Function | Signature | Description |
| --- | --- | --- |
| `hal_timer_set_channel` | `int8_t hal_timer_set_channel(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_CFG *cfg)` | Set full channel configuration |
| `hal_timer_get_channel` | `int8_t hal_timer_get_channel(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_CFG *cfg)` | Retrieve channel configuration |
| `hal_timer_enable_channel` | `int8_t hal_timer_enable_channel(TIMER_ID id, TIMER_CH_IDX ch)` | Enable channel output |
| `hal_timer_disable_channel` | `int8_t hal_timer_disable_channel(TIMER_ID id, TIMER_CH_IDX ch)` | Disable channel output |
| `hal_timer_set_ch_role` | `int8_t hal_timer_set_ch_role(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_ROLE role)` | Set channel role |
| `hal_timer_set_ch_polarity` | `int8_t hal_timer_set_ch_polarity(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_POL pol)` | Set output polarity |
| `hal_timer_set_ch_polarity_n` | `int8_t hal_timer_set_ch_polarity_n(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_POL pol)` | Set complementary output polarity |
| `hal_timer_set_ch_idle_state` | `int8_t hal_timer_set_ch_idle_state(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IDLE idle)` | Set output idle level |
| `hal_timer_set_ch_idle_state_n` | `int8_t hal_timer_set_ch_idle_state_n(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IDLE idle)` | Set complementary idle level |
| `hal_timer_set_oc_mode` | `int8_t hal_timer_set_oc_mode(TIMER_ID id, TIMER_CH_IDX ch, TIMER_OC_MODE mode)` | Set output compare mode |
| `hal_timer_set_cc_preload` | `int8_t hal_timer_set_cc_preload(TIMER_ID id, TIMER_CH_IDX ch, bool enable)` | Enable CCR preload |
| `hal_timer_set_fast_mode` | `int8_t hal_timer_set_fast_mode(TIMER_ID id, TIMER_CH_IDX ch, bool enable)` | Enable fast mode |

- **Parameters**: `ch` — channel index (`TIMER_CH_IDX`, 0-based); `cfg` — channel config struct pointer
- **Return**: All return `_HAL_OK` on success; negative on failure

#### Output Compare

| Function | Signature | Return |
| --- | --- | --- |
| `hal_timer_set_oc_value` | `int8_t hal_timer_set_oc_value(TIMER_ID id, TIMER_CH_IDX ch, uint32_t value)` | Set compare value; `_HAL_OK`/negative |
| `hal_timer_get_oc_value` | `int32_t hal_timer_get_oc_value(TIMER_ID id, TIMER_CH_IDX ch)` | Read compare value; negative on error |
| `hal_timer_force_oc` | `int8_t hal_timer_force_oc(TIMER_ID id, TIMER_CH_IDX ch, TIMER_OC_MODE mode)` | Force output mode (`FORCE_ACTIVE`/`FORCE_INACTIVE`); `_HAL_OK`/negative |

#### PWM Output

| Function | Signature | Description |
| --- | --- | --- |
| `hal_timer_set_pwm_freq` | `int8_t hal_timer_set_pwm_freq(TIMER_ID id, uint32_t hz)` | Set PWM frequency (Hz) |
| `hal_timer_get_pwm_freq` | `int32_t hal_timer_get_pwm_freq(TIMER_ID id)` | Read PWM frequency; negative on error |
| `hal_timer_set_pwm_duty` | `int8_t hal_timer_set_pwm_duty(TIMER_ID id, TIMER_CH_IDX ch, uint16_t permille)` | Set duty, 0..1000 (permille) |
| `hal_timer_get_pwm_duty` | `int16_t hal_timer_get_pwm_duty(TIMER_ID id, TIMER_CH_IDX ch)` | Read duty (permille); negative on error |
| `hal_timer_set_pwm_duty_percent` | `int8_t hal_timer_set_pwm_duty_percent(TIMER_ID id, TIMER_CH_IDX ch, uint8_t percent)` | Set duty percentage, 0..100 |
| `hal_timer_set_pwm_pulse_us` | `int8_t hal_timer_set_pwm_pulse_us(TIMER_ID id, TIMER_CH_IDX ch, uint32_t us)` | Set pulse width (microseconds) |
| `hal_timer_set_pwm_pulse_ns` | `int8_t hal_timer_set_pwm_pulse_ns(TIMER_ID id, TIMER_CH_IDX ch, uint32_t ns)` | Set pulse width (nanoseconds) |
| `hal_timer_set_pwm_freq_and_duty` | `int8_t hal_timer_set_pwm_freq_and_duty(TIMER_ID id, TIMER_CH_IDX ch, uint32_t hz, uint16_t permille)` | Set frequency and duty together |

#### Input Capture

| Function | Signature | Return |
| --- | --- | --- |
| `hal_timer_start_capture` | `int8_t hal_timer_start_capture(TIMER_ID id, TIMER_CH_IDX ch)` | Start capture; `_HAL_OK`/negative |
| `hal_timer_stop_capture` | `int8_t hal_timer_stop_capture(TIMER_ID id, TIMER_CH_IDX ch)` | Stop capture; same |
| `hal_timer_get_capture_value` | `int32_t hal_timer_get_capture_value(TIMER_ID id, TIMER_CH_IDX ch)` | Raw captured count (ticks); negative on error |
| `hal_timer_read_capture_us` | `int32_t hal_timer_read_capture_us(TIMER_ID id, TIMER_CH_IDX ch)` | Capture time (microseconds); negative on error |
| `hal_timer_read_capture_hz` | `int32_t hal_timer_read_capture_hz(TIMER_ID id, TIMER_CH_IDX ch)` | Signal frequency (Hz); negative on error |
| `hal_timer_set_ic_edge` | `int8_t hal_timer_set_ic_edge(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IC_EDGE edge)` | Set capture edge; `_HAL_OK`/negative |
| `hal_timer_set_ic_psc` | `int8_t hal_timer_set_ic_psc(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IC_PSC psc)` | Set capture prescaler; same |
| `hal_timer_set_ic_filter` | `int8_t hal_timer_set_ic_filter(TIMER_ID id, TIMER_CH_IDX ch, uint8_t filter)` | Set filter length; same |
| `hal_timer_set_ic_sel` | `int8_t hal_timer_set_ic_sel(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IC_SEL sel)` | Set TI selection; same |

#### Complementary Output / Dead-Time / Break

| Function | Signature | Return |
| --- | --- | --- |
| `hal_timer_set_dead_time` | `int8_t hal_timer_set_dead_time(TIMER_ID id, uint16_t ns)` | Set dead time (ns); `_HAL_OK`/negative |
| `hal_timer_get_dead_time` | `int16_t hal_timer_get_dead_time(TIMER_ID id)` | Read dead time (ns); negative on error |
| `hal_timer_enable_complementary` | `int8_t hal_timer_enable_complementary(TIMER_ID id, TIMER_CH_IDX ch, bool enable)` | Enable/disable complementary output; `_HAL_OK`/negative |
| `hal_timer_set_break` | `int8_t hal_timer_set_break(TIMER_ID id, bool enable, TIMER_BREAK_POL pol, uint8_t filter)` | Configure break 1; same |
| `hal_timer_set_break2` | `int8_t hal_timer_set_break2(TIMER_ID id, bool enable, TIMER_BREAK_POL pol, uint8_t filter)` | Configure break 2; same |
| `hal_timer_set_bdtr` | `int8_t hal_timer_set_bdtr(TIMER_ID id, TIMER_BDTR_CFG *bdtr)` | Set full BDTR configuration; same |
| `hal_timer_get_bdtr` | `int8_t hal_timer_get_bdtr(TIMER_ID id, TIMER_BDTR_CFG *bdtr)` | Read BDTR configuration; same |
| `hal_timer_force_com_event` | `int8_t hal_timer_force_com_event(TIMER_ID id)` | Force commutation event; same |
| `hal_timer_set_auto_output` | `int8_t hal_timer_set_auto_output(TIMER_ID id, bool enable)` | Set AOE at runtime; same |

#### Encoder Interface

| Function | Signature | Return |
| --- | --- | --- |
| `hal_timer_set_encoder` | `int8_t hal_timer_set_encoder(TIMER_ID id, TIMER_ENCODER_CFG *enc)` | Set encoder configuration; `_HAL_OK`/negative |
| `hal_timer_get_encoder_count` | `int32_t hal_timer_get_encoder_count(TIMER_ID id)` | Read current encoder position; negative on error |
| `hal_timer_set_encoder_count` | `int8_t hal_timer_set_encoder_count(TIMER_ID id, int32_t count)` | Set encoder position; `_HAL_OK`/negative |
| `hal_timer_reset_encoder` | `int8_t hal_timer_reset_encoder(TIMER_ID id)` | Reset encoder; same |
| `hal_timer_get_encoder_speed` | `int32_t hal_timer_get_encoder_speed(TIMER_ID id)` | Encoder speed (counts/sec); negative on error |

#### One-Pulse Mode

| Function | Signature | Description |
| --- | --- | --- |
| `hal_timer_one_pulse_start` | `int8_t hal_timer_one_pulse_start(TIMER_ID id, TIMER_CH_IDX ch)` | Start one-pulse output on the specified channel. Returns `_HAL_OK`/negative |

#### Master / Slave / Cascade

| Function | Signature | Description |
| --- | --- | --- |
| `hal_timer_set_master_slave` | `int8_t hal_timer_set_master_slave(TIMER_ID id, TIMER_MS_CFG *ms)` | Set full master/slave configuration |
| `hal_timer_set_trgo` | `int8_t hal_timer_set_trgo(TIMER_ID id, TIMER_TRGO_SRC src)` | Set TRGO output trigger source |
| `hal_timer_set_trigger_src` | `int8_t hal_timer_set_trigger_src(TIMER_ID id, TIMER_TS_SRC src)` | Set slave trigger input source |
| `hal_timer_set_slave_mode` | `int8_t hal_timer_set_slave_mode(TIMER_ID id, TIMER_SLAVE_MODE mode)` | Set slave reaction mode |

- **Return**: All return `_HAL_OK` on success; negative on failure

#### Status / Error

| Function | Signature | Return |
| --- | --- | --- |
| `hal_timer_get_status` | `TIMER_STATUS hal_timer_get_status(TIMER_ID id)` | Status enum |
| `hal_timer_get_error` | `TIMER_ERR hal_timer_get_error(TIMER_ID id)` | Error bitmask |
| `hal_timer_clear_error` | `int8_t hal_timer_clear_error(TIMER_ID id)` | `_HAL_OK`/negative |

#### Runtime Interrupt Enable / Disable

| Function | Signature | Description |
| --- | --- | --- |
| `hal_timer_enable_update_irq` | `int8_t hal_timer_enable_update_irq(TIMER_ID id, bool enable)` | Enable/disable update interrupt |
| `hal_timer_enable_cc_irq` | `int8_t hal_timer_enable_cc_irq(TIMER_ID id, TIMER_CH_IDX ch, bool enable)` | Enable/disable capture-compare interrupt for a channel |
| `hal_timer_enable_trigger_irq` | `int8_t hal_timer_enable_trigger_irq(TIMER_ID id, bool enable)` | Enable/disable trigger interrupt |
| `hal_timer_enable_break_irq` | `int8_t hal_timer_enable_break_irq(TIMER_ID id, bool enable)` | Enable/disable break interrupt |
| `hal_timer_enable_com_irq` | `int8_t hal_timer_enable_com_irq(TIMER_ID id, bool enable)` | Enable/disable commutation interrupt |

- **Return**: All return `_HAL_OK` on success; negative on failure

#### Interrupt Handler Registration

| Function | Signature | Description |
| --- | --- | --- |
| `hal_timer_set_update_handler` | `int8_t hal_timer_set_update_handler(TIMER_ID id, TIMER_UPDATE_CB cb, void *arg)` | Register update event callback |
| `hal_timer_set_cc_handler` | `int8_t hal_timer_set_cc_handler(TIMER_ID id, TIMER_CC_CB cb, void *arg)` | Register capture/compare callback |
| `hal_timer_set_trigger_handler` | `int8_t hal_timer_set_trigger_handler(TIMER_ID id, TIMER_TRIGGER_CB cb, void *arg)` | Register trigger event callback |
| `hal_timer_set_break_handler` | `int8_t hal_timer_set_break_handler(TIMER_ID id, TIMER_BREAK_CB cb, void *arg)` | Register break event callback |
| `hal_timer_set_com_handler` | `int8_t hal_timer_set_com_handler(TIMER_ID id, TIMER_COM_CB cb, void *arg)` | Register commutation event callback |
| `hal_timer_set_err_handler` | `int8_t hal_timer_set_err_handler(TIMER_ID id, TIMER_ERR_CB cb, void *arg)` | Register error callback |
| `hal_timer_set_encoder_handler` | `int8_t hal_timer_set_encoder_handler(TIMER_ID id, TIMER_ENC_CB cb, void *arg)` | Register encoder callback |

- **Parameters**: `cb` — callback function pointer; `arg` — user context
- **Return**: All return `_HAL_OK` on success; negative on failure

---

> **Document version**: corresponds to the current hal_mcu repository (2026)
>
> **License**: MIT — see [LICENSE](../LICENSE) for full text
