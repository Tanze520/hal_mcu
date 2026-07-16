# hal_mcu

A **cross-MCU Hardware Abstraction Layer (HAL)** that encapsulates chip-specific differences behind a unified C interface, enabling driver code, protocol stacks, and application logic to migrate across heterogeneous MCU platforms without source-level modifications.

> **中文文档**：[README_zh.md](README_zh.md)

- **Language**: C (`.cc` source files wrapped with `extern "C"` for C++ interoperability)
- **License**: [MIT](LICENSE)
- **Repositories**:
  - Gitee: <https://gitee.com/TanzeLin/hal_mcu>
  - GitHub: <https://github.com/Tanze520/hal_mcu>

---

## Design Rationale

This layer employs a **weak-symbol overlay** mechanism to decouple interface specification from hardware implementation:

```
┌──────────────────────────────────┐
│  Application / Driver / Stack    │   #include "hal.h"
├──────────────────────────────────┤
│  hal_mcu Public API (this repo)  │   __WEAK defaults return _HAL_FAIL
├──────────────────────────────────┤
│  Chip Adaptation Layer           │   Strong symbols override __WEAK
│  (user-implemented per target)   │
├──────────────────────────────────┤
│  Vendor HAL / Register Layer     │
│  (STM32 HAL, HC32, GD32, etc.)   │
└──────────────────────────────────┘
```

The sole responsibility of this repository is to **define the canonical API signatures and data structures**, along with `__WEAK`-annotated default implementations that uniformly return `_HAL_FAIL` or equivalent error codes. The user provides strong-symbol redefinitions of the same function names in a chip adaptation layer; the linker selects the strong definitions over the weak defaults at link time. No modifications to this repository are required at any stage.

This design yields the following properties:

- **Interface stability**: Upper-layer code depends solely on the `hal_*` namespace and remains agnostic to the underlying chip
- **Zero-intrusion porting**: Swapping target MCUs requires replacing only the adaptation layer; upper-layer code is entirely unaffected
- **Incremental adoption**: Only the peripheral functions actually used need to be implemented; unimplemented functions return explicit error codes rather than causing link failures, supporting progressive development

---

## Directory Structure

```
hal_mcu/
├── hal.h              # Top-level aggregate header — users include only this
├── hal_types.h        # Common type definitions, compiler attribute macros, status codes
├── gpio/
│   ├── hal_gpio.h     # GPIO subsystem API declarations
│   └── hal_gpio.cc    # __WEAK default implementations
├── uart/
│   ├── hal_uart.h     # UART subsystem API declarations
│   └── hal_uart.cc
├── i2c/
│   ├── hal_i2c.h      # I2C subsystem API (master, slave, and SMBus)
│   └── hal_i2c.cc
└── LICENSE
```

---

## Implemented Peripheral Subsystems

| Peripheral | Header                                   | Capability Coverage                                                                                                                              |
| ---------- | ---------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------ |
| GPIO       | [`gpio/hal_gpio.h`](gpio/hal_gpio.h)     | Input / output / analog / interrupt / alternate function; pull-up / pull-down; push-pull / open-drain; output speed; software debounce; edge- and level-triggered interrupts |
| UART       | [`uart/hal_uart.h`](uart/hal_uart.h)     | Baud rate / data bits / stop bits / parity; hardware flow control (RTS/CTS); modem control lines; RS-485 DE; polling / interrupt / DMA transfers; 9-bit address mode |
| I2C        | [`i2c/hal_i2c.h`](i2c/hal_i2c.h)         | Master / slave; 7-bit / 10-bit addressing; Standard / Fast / Fast-Plus / High-Speed / Ultra-Fast modes; SMBus (PEC, quick command, block transfer); bus recovery |

Each peripheral subsystem exposes three categories of API functions under a uniform layering convention:

1. **Configuration** `hal_xxx_init` / `set_*` / `get_*` — initialization and per-attribute runtime configuration
2. **Transfer** `hal_xxx_send` / `recv` / `transfer` — blocking variants and `_async`-suffixed asynchronous variants (interrupt- or DMA-driven)
3. **Status** `hal_xxx_status` / `get_error` / `clear_error` — runtime status query and error diagnostics

---

## Getting Started

### 1. Project Integration

Incorporate `hal_mcu/` into your project as a Git submodule or via source copy, then add the following include paths to your compiler flags:

```
-I path/to/hal_mcu
-I path/to/hal_mcu/gpio
-I path/to/hal_mcu/uart
-I path/to/hal_mcu/i2c
```

Compile `gpio/hal_gpio.cc`, `uart/hal_uart.cc`, and `i2c/hal_i2c.cc`. Every function in these source files carries the `__WEAK` attribute and will be overridden by the strong-symbol versions defined in your adaptation layer at link time.

CMake integration example:

```cmake
add_library(hal_mcu STATIC
    gpio/hal_gpio.cc
    uart/hal_uart.cc
    i2c/hal_i2c.cc
)
target_include_directories(hal_mcu PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/gpio
    ${CMAKE_CURRENT_SOURCE_DIR}/uart
    ${CMAKE_CURRENT_SOURCE_DIR}/i2c
)
```

> **Compiler compatibility note** — `__WEAK` expands to `__attribute__((weak))`, which is natively supported by GCC, Clang, and armcc (Arm Compiler 5/6). When using IAR Embedded Workbench or other non-GCC-derived toolchains, redefine the `__WEAK` macro in [`hal_types.h`](hal_types.h) according to the target compiler's syntax.

### 2. Implementing the Chip Adaptation Layer

The following example demonstrates a GPIO output implementation for the STM32F4 platform, placed in an adaptation-layer source file `port_stm32_gpio.c`:

```c
#include "hal.h"
#include "stm32f4xx_hal.h"

int8_t hal_gpio_write(GPIO_PIN pin, GPIO_VALUE value)
{
    GPIO_TypeDef *port = /* map pin >> 8 to GPIOA / GPIOB / … */;
    uint16_t      mask = 1u << (pin & 0xFF);
    HAL_GPIO_WritePin(port, mask, value ? GPIO_PIN_SET : GPIO_PIN_RESET);
    return _HAL_OK;
}
```

The linker automatically selects this strong definition over the corresponding `__WEAK` version in hal_mcu. Unimplemented API functions continue to return `_HAL_FAIL` and may be incrementally filled in as needed.

> **Design note** — The `hal_gpio_read` function signature returns `int8_t` (status code); the pin level is returned through an additional output parameter. Refer to [`gpio/hal_gpio.h`](gpio/hal_gpio.h) for the exact declaration. This convention is being evaluated for uniformity across all read-style functions in a future revision.

### 3. Application-Layer Usage

```c
#include "hal.h"

int main(void)
{
    /* ---- GPIO: PA5 push-pull output, driving an LED ---- */
    GPIO_CFG led_cfg = {
        .mode  = GPIO_MODE_OUTPUT,
        .pull  = GPIO_PULL_UP,
        .pp_od = GPIO_PUSHPULL,
        .speed = GPIO_SPEED_HIGH,
        .af    = GPIO_AF_NONE,
    };
    GPIO_PIN led = GPIO_PIN_(GPIO_PORT_A, 5);
    hal_gpio_init(led, &led_cfg);
    hal_gpio_write(led, GPIO_VAL_HIGH);

    /* ---- UART1: 115200-8-N-1, blocking transmit ---- */
    UART_CFG uart_cfg = {
        .txd_pin      = GPIO_PIN_(GPIO_PORT_A, 9),
        .rxd_pin      = GPIO_PIN_(GPIO_PORT_A, 10),
        .baudrate     = 115200,
        .data_bits    = UART_DATA_BITS_8,
        .stop_bits    = UART_STOP_BITS_1,
        .parity       = UART_PARITY_NONE,
        .flow_ctrl    = UART_FLOW_CTRL_NONE,
        .tx_mode      = UART_MODE_POLLING,
        .rx_mode      = UART_MODE_INTERRUPT,
    };
    hal_uart_init(1, &uart_cfg);
    hal_uart_send_buffer(1, (uint8_t *)"hello\r\n", 7);

    /* ---- I2C1: master mode, 7-bit address 0x50, read 1-byte register 0x00 ---- */
    I2C_CFG i2c_cfg = {
        .role      = I2C_ROLE_MASTER,
        .addr_mode = I2C_ADDR_MODE_7BIT,
        .speed     = I2C_SPEED_FAST,
        .pins      = {
            .sda_pin = GPIO_PIN_(GPIO_PORT_B, 7),
            .scl_pin = GPIO_PIN_(GPIO_PORT_B, 6),
        },
    };
    hal_i2c_init(1, &i2c_cfg);
    uint8_t val;
    hal_i2c_master_read_reg(1, 0x50, false, 0x00, &val, 1, 100);
}
```

---

## Status Code Conventions

All `hal_*` functions (with the exception of certain status-query functions) return an `int8_t` status code, defined in [`hal_types.h`](hal_types.h):

| Symbol                        | Value | Semantics                                                   |
| ----------------------------- | ----- | ----------------------------------------------------------- |
| `_HAL_OK`                     |   0   | Operation completed successfully                            |
| `_HAL_FAIL`                   |  -1   | Generic failure (default return value of `__WEAK` stubs)    |
| `_HAL_ERR_NOT_SUPPORTED`      |  -2   | Operation not supported by this hardware or implementation  |
| `_HAL_ERR_NOT_FOUND`          |  -3   | Target resource not found                                   |
| `_HAL_ERR_NOT_ALLOWED`        |  -4   | Operation not permitted in the current state                |
| `_HAL_ERR_NOT_FINISHED`       |  -5   | Operation incomplete (asynchronous transfer in progress)    |
| `_HAL_ERR_NOT_MEM`            |  -6   | Insufficient memory                                         |
| `_HAL_ERR_INVALID_ARG`        |  -7   | Invalid argument                                            |
| `_HAL_ERR_INVALID_STATE`      |  -8   | Invalid state                                               |
| `_HAL_ERR_INVALID_SIZE`       |  -9   | Invalid data size                                           |
| `_HAL_ERR_OVERFLOW`           | -10   | Buffer or counter overflow                                  |
| `_HAL_ERR_TIMEOUT`            | -11   | Operation timed out                                         |
| `_HAL_ERR_BUSY`               | -12   | Peripheral busy; cannot service the request                 |
| `_HAL_ERR_OP`                 | -13   | Peripheral operation failed                                 |
| `_HAL_ERR_REPEAT_OP`          | -14   | Duplicate operation (the same operation is already in progress) |

Peripheral-level fine-grained errors (e.g., UART framing errors, parity errors, I2C ACK/NACK failures) are reported as bitmask values composed from the `XXX_ERR_*` constants defined in each peripheral header and retrieved via `hal_xxx_get_error()`.

---

## Type Definitions and Compiler Abstractions

[`hal_types.h`](hal_types.h) provides common definitions frequently required in cross-platform embedded development:

| Category                  | Contents                                                                                   |
| ------------------------- | ------------------------------------------------------------------------------------------ |
| Fixed-width aliases       | `u8` / `s8` / `u16` / `s16` / `u32` / `s32` / `u64` / `s64`, plus uppercase and `_T`-suffixed equivalents |
| Traditional width aliases | `byte` / `word` / `dword` / `ascii`                                                        |
| Compiler attribute macros | `__WEAK` / `__INLINE` / `__ALIGN(x)` / `__PACKED` / `__UNUSED` / `__UNUSED_ARG(x)`         |
| Utility macros            | `_MAX` / `_MIN` / `_ABS` / `_FABS`                                                        |

All macros are guarded by `#ifndef` to prevent redefinition conflicts when the target platform already provides equivalent definitions.

---

## Roadmap

Implemented (API declarations + `__WEAK` default stubs):

- [x] GPIO
- [x] UART
- [x] I2C

Planned:

- [ ] SPI / QSPI
- [ ] Timer / PWM
- [ ] ADC / DAC
- [ ] Flash / EEPROM
- [ ] RTC
- [ ] CAN
- [ ] USB
- [ ] SDIO / SDMMC
- [ ] Ethernet MAC

---

## Contribution Guidelines

Issues and pull requests are welcome. When adding a new peripheral subsystem, please adhere to the following conventions established by the existing modules:

1. Each peripheral occupies a dedicated subdirectory (e.g., `spi/`, `timer/`)
2. Header file organization order: `XXX_ID` type and range macros → enumeration definitions (mode, speed, event, etc.) → bitmask error codes → callback function pointer typedefs → `XXX_CFG` configuration structure → API function declarations
3. Provide the standard triplet: `hal_xxx_init` / `hal_xxx_close` / `hal_xxx_get_config`
4. Each independently configurable attribute must have a `set_*` / `get_*` accessor pair
5. Blocking and asynchronous variants share a common base name; the asynchronous variant appends the `_async` suffix
6. All functions in `.cc` source files are annotated with `__WEAK` and return `_HAL_FAIL`
7. Every source file begins with an SPDX-License-Identifier declaration and a Copyright header block

---

## License

This project is distributed under the MIT License. See [LICENSE](LICENSE) for the full text.

Copyright (c) 2026 tanze.L &lt;2534793694@qq.com&gt;
