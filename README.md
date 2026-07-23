# hal_mcu

A **cross-MCU Hardware Abstraction Layer (HAL)** that encapsulates chip-specific differences behind a unified C interface, enabling driver code, protocol stacks, and application logic to migrate across heterogeneous MCU platforms without source-level modifications.

> **中文文档**：[README_zh.md](README_zh.md)

- **Language**: C (`.cc` source files wrapped with `extern "C"` for C++ interoperability)
- **License**: [MIT](LICENSE)
- **Repositories**:
  - Gitee: <https://gitee.com/TanzeLin/hal_mcu>
  - GitHub: <https://github.com/Tanze520/hal_mcu>

> **Usage & API Reference**: [docs/USAGE_en.md](docs/USAGE_en.md) — detailed descriptions of every macro, type, structure, callback, and API function (parameters & return values) across all modules. 中文版：[docs/USAGE_zh.md](docs/USAGE_zh.md)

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
├── spi/
│   ├── hal_spi.h      # SPI subsystem API (master/slave, single/dual/quad, 3-wire, soft/hard CS, CRC)
│   └── hal_spi.cc
├── qspi/
│   ├── hal_qspi.h     # QSPI subsystem API (SPI Flash: 5-phase command, XIP memory-mapped, auto-polling)
│   └── hal_qspi.cc
├── timer/
│   ├── hal_timer.h    # Timer subsystem API (time base, PWM, output compare, input capture, complementary + dead-time + break, encoder, one-pulse, master/slave cascade)
│   └── hal_timer.cc
├── docs/
│   ├── USAGE_en.md    # Detailed usage & API reference (English)
│   └── USAGE_zh.md    # 详细使用与 API 参考（中文）
└── LICENSE
```

---

## Implemented Peripheral Subsystems

| Peripheral | Header                                   | Capability Coverage                                                                                                                              |
| ---------- | ---------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------ |
| GPIO       | [`gpio/hal_gpio.h`](gpio/hal_gpio.h)     | Input / output / analog / interrupt / alternate function; pull-up / pull-down; push-pull / open-drain; output speed; software debounce; edge- and level-triggered interrupts |
| UART       | [`uart/hal_uart.h`](uart/hal_uart.h)     | Baud rate / data bits / stop bits / parity; hardware flow control (RTS/CTS); modem control lines; RS-485 DE; polling / interrupt / DMA transfers; 9-bit address mode |
| I2C        | [`i2c/hal_i2c.h`](i2c/hal_i2c.h)         | Master / slave; arbitrary address width (uint8_t bit count: 7/10 standard, others non-standard for off-spec ICs); SCL frequency in Hz (continuous, not fixed presets); SMBus (PEC, quick command, block transfer); bus recovery |
| SPI        | [`spi/hal_spi.h`](spi/hal_spi.h)         | Master / slave; SPI modes 0–3 (CPOL/CPHA); arbitrary data-frame width (uint8_t bit count, hardware-validated); LSB/MSB; SCK frequency in Hz (continuous, not fixed presets); single / dual / quad half-duplex; 3-wire bidirectional; soft / hard / multi CS chip-select; CRC; polling / interrupt / DMA; FIFO water-mark; async TX/RX; CS chaining |
| QSPI       | [`qspi/hal_qspi.h`](qspi/hal_qspi.h)     | Indirect / memory-mapped XIP / auto-polling modes; 1 / 2 / 4 / 8 lines; SDR / DDR; 8 / 16 / 24 / 32-bit address; 5-phase command (instruction / address / alternate / dummy / data); prefetch / cache / wrap; poll match (AND/OR/CLR); DMA transfer |
| Timer      | [`timer/hal_timer.h`](timer/hal_timer.h) | Time base (up / down / center-aligned 1-3); prescaler / period / repetition counter; internal / external ETR / cascaded / encoder clock; up to 6 capture-compare channels + 3 complementary outputs (CH1N-CH3N); output compare (11 modes); PWM (frequency / permille duty / microsecond & nanosecond pulse); input capture (edge / prescaler / filter / direct / indirect / TRC); dead-time + dual break inputs + BDTR advanced-control; quadrature encoder interface (x2/x4 + index); one-pulse mode; master/slave cascade + TRGO / trigger selection |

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
-I path/to/hal_mcu/spi
-I path/to/hal_mcu/qspi
-I path/to/hal_mcu/timer
```

Compile `gpio/hal_gpio.cc`, `uart/hal_uart.cc`, `i2c/hal_i2c.cc`, `spi/hal_spi.cc`, `qspi/hal_qspi.cc`, and `timer/hal_timer.cc`. Every function in these source files carries the `__WEAK` attribute and will be overridden by the strong-symbol versions defined in your adaptation layer at link time.

CMake integration example:

```cmake
add_library(hal_mcu STATIC
    gpio/hal_gpio.cc
    uart/hal_uart.cc
    i2c/hal_i2c.cc
    spi/hal_spi.cc
    qspi/hal_qspi.cc
    timer/hal_timer.cc
)
target_include_directories(hal_mcu PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/gpio
    ${CMAKE_CURRENT_SOURCE_DIR}/uart
    ${CMAKE_CURRENT_SOURCE_DIR}/i2c
    ${CMAKE_CURRENT_SOURCE_DIR}/spi
    ${CMAKE_CURRENT_SOURCE_DIR}/qspi
    ${CMAKE_CURRENT_SOURCE_DIR}/timer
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
        .af    = GPIO_AF_INVALID,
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
        .addr_mode = 7,               /* 7-bit standard addressing */
        .speed_hz  = 400000,          /* 400 kHz Fast mode */
        .pins      = {
            .sda_pin = GPIO_PIN_(GPIO_PORT_B, 7),
            .scl_pin = GPIO_PIN_(GPIO_PORT_B, 6),
        },
    };
    hal_i2c_init(1, &i2c_cfg);
    uint8_t val;
    hal_i2c_master_read_reg(1, 0x50, 7, 0x00, &val, 1, 100);

    /* ---- SPI1: master, SPI mode 0, 8-bit frame, 5 MHz, soft CS, full-duplex transfer ---- */
    SPI_CFG spi_cfg = {
        .role      = SPI_ROLE_MASTER,
        .mode      = SPI_MODE_0,
        .bit_order = SPI_BIT_ORDER_MSB,
        .data_size = 8,            /* 8-bit frame */
        .lines     = SPI_LINES_SINGLE,
        .ss_mode   = SPI_SS_SOFT,
        .speed_hz  = 5000000,      /* 5 MHz */
        .tx_mode   = SPI_XFER_MODE_POLLING,
        .rx_mode   = SPI_XFER_MODE_POLLING,
        .pins      = {
            .sck_pin  = GPIO_PIN_(GPIO_PORT_A, 5),
            .mosi_pin = GPIO_PIN_(GPIO_PORT_A, 7),
            .miso_pin = GPIO_PIN_(GPIO_PORT_A, 6),
            .cs_pin   = GPIO_PIN_(GPIO_PORT_A, 4),
        },
    };
    hal_spi_init(1, &spi_cfg);
    uint8_t spi_tx[3] = {0x9F, 0x00, 0x00};   /* hypothetical read-ID command */
    uint8_t spi_rx[3] = {0};
    hal_spi_select(1);
    SPI_MSG spi_msg = {
        .tx_buf = spi_tx, .tx_len = 3,
        .rx_buf = spi_rx, .rx_len = 3,
        .lines  = SPI_LINES_SINGLE,
        .dummy_byte = 0xFF,
        .keep_cs_active = false,
    };
    hal_spi_master_transfer(1, &spi_msg, 100);
    hal_spi_deselect(1);

    /* ---- QSPI1: indirect mode, 4-line, read SPI Flash JEDEC ID (opcode 0x9F) ---- */
    QSPI_CFG qspi_cfg = {
        .mode        = QSPI_MODE_INDIRECT,
        .lines       = QSPI_LINES_4,
        .clock_mode  = QSPI_CLOCK_MODE_0,
        .ddr         = QSPI_DDR_SDR,
        .clock_hz    = 50000000,
        .xfer_mode   = QSPI_XFER_MODE_POLLING,
        .pins        = {
            .sck_pin = GPIO_PIN_(GPIO_PORT_B, 2),
            .cs_pin  = GPIO_PIN_(GPIO_PORT_B, 6),
            .io0_pin = GPIO_PIN_(GPIO_PORT_B, 1),
            .io1_pin = GPIO_PIN_(GPIO_PORT_B, 0),
            .io2_pin = GPIO_PIN_(GPIO_PORT_A, 7),
            .io3_pin = GPIO_PIN_(GPIO_PORT_A, 6),
        },
    };
    hal_qspi_init(1, &qspi_cfg);
    uint8_t jedec_id[3] = {0};
    QSPI_CMD id_cmd = {
        .instruction  = 0x9F,
        .inst_lines   = QSPI_LINES_1,
        .addr_width   = QSPI_ADDR_WIDTH_INVALID,
        .alt_len      = 0,
        .dummy_cycles = 0,
        .rx_buf       = jedec_id,
        .data_len     = sizeof(jedec_id),
        .data_lines   = QSPI_LINES_1,
        .keep_cs_active = false,
    };
    hal_qspi_send_cmd(1, &id_cmd, 100);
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
- [x] SPI
- [x] QSPI
- [x] Timer

Planned:

- [ ] PWM (split out from Timer, optional standalone for MCUs with dedicated PWM)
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
