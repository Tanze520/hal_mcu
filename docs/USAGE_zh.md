# hal_mcu 使用帮助文档

> **English version**: [USAGE_en.md](USAGE_en.md)

本文档详细介绍 hal_mcu 各模块中的变量、宏定义、枚举、结构体、回调函数类型以及全部 API 函数接口的功能、参数与返回值说明。

---

## 目录

- [1. 公共类型定义（hal_types.h）](#1-公共类型定义hal_typesh)
- [2. 顶层聚合头文件（hal.h）](#2-顶层聚合头文件halh)
- [3. GPIO 模块（gpio/hal_gpio.h）](#3-gpio-模块gpiohal_gpioh)
- [4. UART 模块（uart/hal_uart.h）](#4-uart-模块uarthal_uarth)
- [5. I2C 模块（i2c/hal_i2c.h）](#5-i2c-模块i2chal_i2ch)
- [6. SPI 模块（spi/hal_spi.h）](#6-spi-模块spihal_spih)
- [7. QSPI 模块（qspi/hal_qspi.h）](#7-qspi-模块qspihal_qspih)
- [8. Timer 模块（timer/hal_timer.h）](#8-timer-模块timerhal_timerh)

---

## 1. 公共类型定义（hal_types.h）

`hal_types.h` 提供跨平台嵌入式开发中常用的类型别名、编译器属性宏、状态码与工具宏。所有宏均由 `#ifndef` 保护，可在目标平台已有等效定义时避免重定义冲突。

### 1.1 固定宽度类型别名

| 类型别名 | 等效类型 | 说明 |
| --- | --- | --- |
| `uint8_tUINT8_T` / `U8` / `u8` | `unsigned char` | 8 位无符号整数 |
| `UINT16_T` / `U16` / `u16` | `unsigned short int` | 16 位无符号整数 |
| `UINT32_T` / `U32` / `u32` | `unsigned int` | 32 位无符号整数 |
| `UINT64_T` / `U64` / `u64` | `uint64_t` | 64 位无符号整数 |
| `s8` | `signed char` | 8 位有符号整数 |
| `s16` | `short` | 16 位有符号整数 |
| `s32` | `long` | 32 位有符号整数 |
| `s64` | `long long` | 64 位有符号整数 |

### 1.2 传统宽度类型别名

| 类型别名 | 等效类型 | 说明 |
| --- | --- | --- |
| `ascii` | `char` | ASCII 字符 |
| `byte` | `unsigned char` | 字节 |
| `word` | `unsigned short` | 字（16 位） |
| `dword` | `unsigned long` | 双字（32 位） |

### 1.3 编译器属性宏

| 宏 | 展开为 | 说明 |
| --- | --- | --- |
| `__WEAK` | `__attribute__((weak))` | 弱符号声明。默认实现以此标注，用户适配层的强符号在链接时覆盖之 |
| `__INLINE` | `__attribute__((always_inline))` | 强制内联 |
| `__ALIGN(x)` | `__attribute__((aligned(x)))` | 按 `x` 字节对齐 |
| `__PACKED` | `__attribute__((packed))` | 取消结构体填充，紧凑布局 |
| `__UNUSED` | `__attribute__((unused))` | 标记变量/函数可能未使用，抑制编译器告警 |
| `__UNUSED_ARG(x)` | `__attribute__((unused_arg(x)))` | 标记函数参数可能未使用 |

> **编译器兼容性说明**：`__WEAK` 等宏展开为 GCC/Clang/armcc 语法。使用 IAR 等非 GCC 系工具链时，需在 `hal_types.h` 中按目标编译器语法重新定义。

### 1.4 工具宏

| 宏 | 定义 | 说明 |
| --- | --- | --- |
| `_MAX(x, y)` | 取两者较大值 | 注意：当前实现体内引用 `(a)`/`(b)`，使用时请以源码为准 |
| `_MIN(x, y)` | 取两者较小值 | 同上 |
| `_ABS(x)` | 取绝对值 | `x < 0` 时取反 |
| `_FABS(x)` | 取浮点绝对值 | `x >= 0.f` 时原值，否则取反 |

### 1.5 状态码

所有 `hal_*` 函数（个别状态查询函数除外）返回 `int8_t` 状态码，定义如下：

| 符号 | 值 | 语义 |
| --- | --- | --- |
| `_HAL_OK` | 0 | 操作成功 |
| `_HAL_FAIL` | -1 | 通用失败（`__WEAK` 桩函数的默认返回值） |
| `_HAL_ERR_NOT_SUPPORTED` | -2 | 当前硬件或实现不支持此操作 |
| `_HAL_ERR_NOT_FOUND` | -3 | 目标资源未找到 |
| `_HAL_ERR_NOT_ALLOWED` | -4 | 当前状态不允许此操作 |
| `_HAL_ERR_NOT_FINISHED` | -5 | 操作未完成（异步传输进行中） |
| `_HAL_ERR_NOT_MEM` | -6 | 内存不足 |
| `_HAL_ERR_INVALID_ARG` | -7 | 参数无效 |
| `_HAL_ERR_INVALID_STATE` | -8 | 状态无效 |
| `_HAL_ERR_INVALID_SIZE` | -9 | 数据尺寸无效 |
| `_HAL_ERR_OVERFLOW` | -10 | 缓冲区或计数器溢出 |
| `_HAL_ERR_TIMEOUT` | -11 | 操作超时 |
| `_HAL_ERR_BUSY` | -12 | 外设忙，无法处理请求 |
| `_HAL_ERR_OP` | -13 | 外设操作失败 |
| `_HAL_ERR_REPEAT_OP` | -14 | 重复操作（相同操作已在进行） |

---

## 2. 顶层聚合头文件（hal.h）

`hal.h` 是用户唯一需要包含的头文件，内部聚合了 `hal_types.h` 与全部六个外设子系统的头文件，并以 `extern "C"` 包裹以支持 C++ 互操作。

**包含的子头文件**：

| 子头文件 | 内容 |
| --- | --- |
| `hal_types.h` | 公共类型、属性宏、状态码 |
| `hal_gpio.h` | GPIO 子系统 API |
| `hal_uart.h` | UART 子系统 API |
| `hal_i2c.h` | I2C 子系统 API |
| `hal_spi.h` | SPI 子系统 API |
| `hal_qspi.h` | QSPI 子系统 API |
| `hal_timer.h` | Timer 子系统 API |

**用法**：

```c
#include "hal.h"
```

---

## 3. GPIO 模块（gpio/hal_gpio.h）

GPIO 子系统提供引脚的输入/输出/模拟/中断/复用功能配置，支持上拉/下拉、推挽/开漏、输出速度、软件去抖、边沿与电平触发中断。

### 3.1 宏定义

| 宏 | 值 | 说明 |
| --- | --- | --- |
| `GPIO_PIN_INVALID` | 0 | 无效引脚 |
| `GPIO_PIN_MAX` | 0xFFFF | 引脚编码上限 |
| `GPIO_PORT_INVALID` | 0 | 无效端口 |
| `GPIO_PORT_MAX` | 0xFF | 端口编码上限 |
| `GPIO_PORT_A` | 1 | 端口 A |
| `GPIO_PORT_B` | 2 | 端口 B |
| `GPIO_PORT_C` | 3 | 端口 C |
| `GPIO_PORT_D` | 4 | 端口 D |
| `GPIO_PORT_E` | 5 | 端口 E |
| `GPIO_PORT_F` | 6 | 端口 F |
| `GPIO_PIN_(port, num)` | `((int16_t)((port << 8) \| (num & 0xFF)))` | 由端口号与引脚号合成引脚编码。高 8 位为端口，低 8 位为引脚号 |
| `GPIO_AF_I2C_SCL` | 1 | I2C SCL 复用参数 |
| `GPIO_AF_I2C_SDA` | 2 | I2C SDA 复用参数 |
| `GPIO_AF_SPI_SCK` | 1 | SPI SCK 复用参数 |
| `GPIO_AF_SPI_MISO` | 2 | SPI MISO 复用参数 |
| `GPIO_AF_SPI_MOSI` | 3 | SPI MOSI 复用参数 |
| `GPIO_AF_SPI_SS` | 4 | SPI SS 复用参数 |
| `GPIO_AF_UART_TX` | 1 | UART TX 复用参数 |
| `GPIO_AF_UART_RX` | 2 | UART RX 复用参数 |
| `GPIO_AF_USB_DM` | 1 | USB DM 复用参数 |
| `GPIO_AF_USB_DP` | 2 | USB DP 复用参数 |
| `GPIO_AF_SDIO_CLK` | 1 | SDIO CLK 复用参数 |
| `GPIO_AF_SDIO_CMD` | 2 | SDIO CMD 复用参数 |
| `GPIO_AF_SDIO_D0` ~ `GPIO_AF_SDIO_D3` | 3 ~ 6 | SDIO D0~D3 复用参数 |
| `GPIO_AF_CAN_RX` | 1 | CAN RX 复用参数 |
| `GPIO_AF_CAN_TX` | 2 | CAN TX 复用参数 |
| `GPIO_DEBOUNCE_INVALID` | -1 | 无效去抖值 |

### 3.2 类型定义

| 类型 | 基类型 | 说明 |
| --- | --- | --- |
| `GPIO_PIN` | `int16_t` | 引脚编码，由 `GPIO_PIN_()` 宏生成 |
| `GPIO_AF_ID` | `int8_t` | 复用功能实例编号（如 uart1、i2c2、spi1 等） |
| `GPIO_AF_ARG` | `int8_t` | 复用功能参数（如 `GPIO_AF_I2C_SCL`、`GPIO_AF_SPI_MOSI`） |
| `GPIO_DEBOUNCE` | `int8_t` | 去抖配置值 |

### 3.3 枚举

#### GPIO_VALUE — 引脚电平

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `GPIO_VAL_LOW` | 0 | 低电平 |
| `GPIO_VAL_HIGH` | 1 | 高电平 |

#### GPIO_MODE — 引脚模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `GPIO_MODE_INVALID` | -1 | 无效 |
| `GPIO_MODE_INPUT` | 0 | 输入 |
| `GPIO_MODE_OUTPUT` | 1 | 输出 |
| `GPIO_MODE_ANALOG` | 2 | 模拟 |
| `GPIO_MODE_INT` | 3 | 中断输入 |
| `GPIO_MODE_AF` | 4 | 复用功能 |

#### GPIO_AF — 复用功能类别

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `GPIO_AF_INVALID` | 0 | 无复用 |
| `GPIO_AF_UART` | 1 | UART |
| `GPIO_AF_I2C` | 2 | I2C |
| `GPIO_AF_SPI` | 3 | SPI |
| `GPIO_AF_QSPI` | 4 | QSPI |
| `GPIO_AF_TIMER` | 5 | Timer |
| `GPIO_AF_PWM` | 6 | PWM |
| `GPIO_AF_ADC` | 7 | ADC |
| `GPIO_AF_DAC` | 8 | DAC |
| `GPIO_AF_CAN` | 9 | CAN |
| `GPIO_AF_ETH` | 10 | 以太网 |
| `GPIO_AF_USB` | 11 | USB |
| `GPIO_AF_SDIO` | 12 | SDIO |
| `GPIO_AF_LCD` | 13 | LCD |
| `GPIO_AF_CAMERA` | 14 | 摄像头 |

#### GPIO_PP_OD — 输出类型

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `GPIO_PP_OD_INVALID` | -1 | 无效 |
| `GPIO_PUSHPULL` | 0 | 推挽 |
| `GPIO_OPENDRAIN` | 1 | 开漏 |

#### GPIO_PULL — 上下拉

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `GPIO_PULL_INVALID` | -1 | 无效 |
| `GPIO_PULL_UP` | 0 | 上拉 |
| `GPIO_PULL_DOWN` | 1 | 下拉 |

#### GPIO_SPEED — 输出速度

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `GPIO_SPEED_INVALID` | -1 | 无效 |
| `GPIO_SPEED_LOW` | 0 | 低速 |
| `GPIO_SPEED_MID` | 1 | 中速 |
| `GPIO_SPEED_HIGH` | 2 | 高速 |

#### GPIO_INTR_TRIG — 中断触发方式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `GPIO_INTR_TRIG_INVALID` | -1 | 无效 |
| `GPIO_INTR_TRIG_RISING` | 0 | 上升沿触发 |
| `GPIO_INTR_TRIG_FALLING` | 1 | 下降沿触发 |
| `GPIO_INTR_TRIG_BOTH` | 2 | 双沿触发 |
| `GPIO_INTR_TRIG_LOW` | 3 | 低电平触发 |
| `GPIO_INTR_TRIG_HIGH` | 4 | 高电平触发 |

### 3.4 结构体

#### GPIO_CFG — GPIO 配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `mode` | `GPIO_MODE` | 引脚模式 |
| `pull` | `GPIO_PULL` | 上下拉 |
| `pp_od` | `GPIO_PP_OD` | 推挽/开漏 |
| `speed` | `GPIO_SPEED` | 输出速度 |
| `trig` | `GPIO_INTR_TRIG` | 中断触发方式 |
| `af` | `GPIO_AF` | 复用功能类别 |
| `debounce` | `GPIO_DEBOUNCE` | 去抖配置 |

### 3.5 回调函数类型

| 类型 | 签名 | 说明 |
| --- | --- | --- |
| `GPIO_INTR_CB` | `void (*)(void *arg)` | GPIO 中断回调。`arg` 为用户注册时传入的上下文参数 |

### 3.6 API 函数

#### hal_gpio_init

```c
int8_t hal_gpio_init(GPIO_PIN pin, GPIO_CFG *config);
```
- **功能**：按 `config` 初始化指定引脚
- **参数**：
  - `pin`：引脚编码，由 `GPIO_PIN_()` 生成
  - `config`：指向 `GPIO_CFG` 配置结构体
- **返回值**：`_HAL_OK` 成功；`_HAL_FAIL` 或其他 `_HAL_ERR_*` 失败

#### hal_gpio_get_config

```c
int8_t hal_gpio_get_config(GPIO_PIN pin, GPIO_CFG *config);
```
- **功能**：读取指定引脚的当前配置
- **参数**：
  - `pin`：引脚编码
  - `config`：输出，用于回填当前配置
- **返回值**：`_HAL_OK` 成功；负值失败

#### hal_gpio_set_mode / hal_gpio_get_mode

```c
int8_t hal_gpio_set_mode(GPIO_PIN pin, GPIO_MODE mode);
int8_t hal_gpio_get_mode(GPIO_PIN pin, GPIO_MODE *mode);
```
- **功能**：设置/读取引脚模式
- **参数**：`mode` 为待设/回填的模式枚举
- **返回值**：`_HAL_OK` 成功；负值失败

#### hal_gpio_set_pull / hal_gpio_get_pull

```c
int8_t hal_gpio_set_pull(GPIO_PIN pin, GPIO_PULL pull);
int8_t hal_gpio_get_pull(GPIO_PIN pin, GPIO_PULL *pull);
```
- **功能**：设置/读取上下拉配置
- **返回值**：`_HAL_OK` 成功；负值失败

#### hal_gpio_set_pp_od / hal_gpio_get_pp_od

```c
int8_t hal_gpio_set_pp_od(GPIO_PIN pin, GPIO_PP_OD pp_od);
int8_t hal_gpio_get_pp_od(GPIO_PIN pin, GPIO_PP_OD *pp_od);
```
- **功能**：设置/读取推挽/开漏模式
- **返回值**：`_HAL_OK` 成功；负值失败

#### hal_gpio_set_speed / hal_gpio_get_speed

```c
int8_t hal_gpio_set_speed(GPIO_PIN pin, GPIO_SPEED speed);
int8_t hal_gpio_get_speed(GPIO_PIN pin, GPIO_SPEED *speed);
```
- **功能**：设置/读取输出速度
- **返回值**：`_HAL_OK` 成功；负值失败

#### hal_gpio_set_af / hal_gpio_get_af

```c
int8_t hal_gpio_set_af(GPIO_PIN pin, GPIO_AF af, GPIO_AF_ID af_id, GPIO_AF_ARG af_arg);
int8_t hal_gpio_get_af(GPIO_PIN pin, GPIO_AF *af, GPIO_AF_ID *af_id, GPIO_AF_ARG *af_arg);
```
- **功能**：设置/读取复用功能。`af` 为外设类别，`af_id` 为外设实例编号（如 UART1 = 1），`af_arg` 为引脚角色（如 `GPIO_AF_UART_TX`）
- **返回值**：`_HAL_OK` 成功；负值失败

#### hal_gpio_set_debounce / hal_gpio_get_debounce

```c
int8_t hal_gpio_set_debounce(GPIO_PIN pin, GPIO_DEBOUNCE debounce);
int8_t hal_gpio_get_debounce(GPIO_PIN pin, GPIO_DEBOUNCE *debounce);
```
- **功能**：设置/读取去抖配置
- **返回值**：`_HAL_OK` 成功；负值失败

#### hal_gpio_write

```c
int8_t hal_gpio_write(GPIO_PIN pin, GPIO_VALUE value);
```
- **功能**：向输出引脚写入电平
- **参数**：`value` — `GPIO_VAL_HIGH` 或 `GPIO_VAL_LOW`
- **返回值**：`_HAL_OK` 成功；负值失败

#### hal_gpio_read

```c
int8_t hal_gpio_read(GPIO_PIN pin);
```
- **功能**：读取引脚电平（注意：返回值为状态码，电平值需通过其他方式获取——参见头文件设计说明）
- **返回值**：`_HAL_OK` 成功；负值失败

#### hal_gpio_toggle

```c
int8_t hal_gpio_toggle(GPIO_PIN pin);
```
- **功能**：翻转引脚输出电平
- **返回值**：`_HAL_OK` 成功；负值失败

#### hal_gpio_set_interrupt_trigger / hal_gpio_get_interrupt_trigger

```c
int8_t hal_gpio_set_interrupt_trigger(GPIO_PIN pin, GPIO_INTR_TRIG trig);
int8_t hal_gpio_get_interrupt_trigger(GPIO_PIN pin, GPIO_INTR_TRIG *trig);
```
- **功能**：设置/读取中断触发方式
- **返回值**：`_HAL_OK` 成功；负值失败

#### hal_gpio_set_interrupt_handler

```c
int8_t hal_gpio_set_interrupt_handler(GPIO_PIN pin, GPIO_INTR_CB cb, void *arg);
```
- **功能**：注册引脚中断回调函数
- **参数**：
  - `cb`：回调函数指针，中断触发时调用
  - `arg`：传递给回调的用户上下文参数
- **返回值**：`_HAL_OK` 成功；负值失败

---

## 4. UART 模块（uart/hal_uart.h）

UART 子系统提供波特率/数据位/停止位/校验配置，硬件流控（RTS/CTS）、调制解调器控制线、RS-485 DE、轮询/中断/DMA 传输、9 位地址模式等功能。

### 4.1 宏定义

| 宏 | 值 | 说明 |
| --- | --- | --- |
| `UART_ID_INVALID` | 0 | 无效 UART 编号 |
| `UART_ID_MAX` | 10 | UART 编号上限 |
| `UART_PIN_INVALID` | 0 | 无效引脚（可选调制解调器引脚不使用时填此值） |

### 4.2 类型定义

| 类型 | 基类型 | 说明 |
| --- | --- | --- |
| `UART_ID` | `int8_t` | UART 实例编号（1 = UART1, 2 = UART2, ...） |
| `UART_ERR` | `uint32_t` | UART 错误标志位掩码 |

### 4.3 枚举

#### UART_PARITY — 校验方式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `UART_PARITY_INVALID` | -1 | 无效 |
| `UART_PARITY_NONE` | 0 | 无校验 |
| `UART_PARITY_ODD` | 1 | 奇校验 |
| `UART_PARITY_EVEN` | 2 | 偶校验 |
| `UART_PARITY_MARK` | 3 | 标记校验（校验位恒为 1） |
| `UART_PARITY_SPACE` | 4 | 空格校验（校验位恒为 0） |

#### UART_STOP_BITS — 停止位

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `UART_STOP_BITS_INVALID` | -1 | 无效 |
| `UART_STOP_BITS_1` | 0 | 1 停止位 |
| `UART_STOP_BITS_0P5` | 1 | 0.5 停止位 |
| `UART_STOP_BITS_1P5` | 2 | 1.5 停止位 |
| `UART_STOP_BITS_2` | 3 | 2 停止位 |

#### UART_DATA_BITS — 数据位

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `UART_DATA_BITS_INVALID` | -1 | 无效 |
| `UART_DATA_BITS_5` | 5 | 5 数据位 |
| `UART_DATA_BITS_6` | 6 | 6 数据位 |
| `UART_DATA_BITS_7` | 7 | 7 数据位 |
| `UART_DATA_BITS_8` | 8 | 8 数据位 |
| `UART_DATA_BITS_9` | 9 | 9 数据位 |

#### UART_FLOW_CTRL — 硬件流控

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `UART_FLOW_CTRL_INVALID` | -1 | 无效 |
| `UART_FLOW_CTRL_NONE` | 0 | 无流控 |
| `UART_FLOW_CTRL_RTS` | 1 | 仅 RTS |
| `UART_FLOW_CTRL_CTS` | 2 | 仅 CTS |
| `UART_FLOW_CTRL_RTS_CTS` | 3 | RTS + CTS |

#### UART_WORD_ORDER — 位序

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `UART_WORD_ORDER_INVALID` | -1 | 无效 |
| `UART_WORD_ORDER_LSB` | 0 | 低位先发 |
| `UART_WORD_ORDER_MSB` | 1 | 高位先发 |

#### UART_OVERSAMPLING — 过采样

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `UART_OVERSAMPLING_INVALID` | -1 | 无效 |
| `UART_OVERSAMPLING_16` | 0 | 16 倍过采样 |
| `UART_OVERSAMPLING_8` | 1 | 8 倍过采样 |

#### UART_MODE — 传输模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `UART_MODE_INVALID` | -1 | 无效 |
| `UART_MODE_POLLING` | 0 | 轮询 |
| `UART_MODE_INTERRUPT` | 1 | 中断 |
| `UART_MODE_DMA` | 2 | DMA |

#### UART_ADDR_MODE — 9 位地址模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `UART_ADDR_MODE_INVALID` | -1 | 无效 |
| `UART_ADDR_MODE_DISABLE` | 0 | 禁用，普通数据传输 |
| `UART_ADDR_MODE_ADDR_MATCH` | 1 | 9 位模式，仅接收地址匹配的帧 |
| `UART_ADDR_MODE_ADDR_MASK` | 2 | 地址掩码唤醒 |

#### UART_STATUS — 运行状态

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `UART_STATUS_INVALID` | -1 | 无效 |
| `UART_STATUS_IDLE` | 0 | 空闲 |
| `UART_STATUS_TX_BUSY` | 1 | 发送中 |
| `UART_STATUS_RX_BUSY` | 2 | 接收中 |
| `UART_STATUS_ERROR` | 3 | 错误 |

#### UART_EVENT — 中断事件

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `UART_EVENT_INVALID` | -1 | 无效 |
| `UART_EVENT_TX_DONE` | 0 | 一次发送完成 |
| `UART_EVENT_TX_RDY` | 1 | TX FIFO 可接受更多数据 |
| `UART_EVENT_TX_FIFO_EMPTY` | 2 | TX FIFO 已清空 |
| `UART_EVENT_RX_RDY` | 3 | 有接收数据可读 |
| `UART_EVENT_RX_TIMEOUT` | 4 | 接收线路空闲超时 |
| `UART_EVENT_ERROR` | 5 | 发生错误 |

### 4.4 错误标志宏（位掩码，可按位或）

| 宏 | 位 | 说明 |
| --- | --- | --- |
| `UART_ERR_NONE` | 0 | 无错误 |
| `UART_ERR_OVERRUN` | bit 0 | 溢出 |
| `UART_ERR_PARITY` | bit 1 | 校验错误 |
| `UART_ERR_FRAME` | bit 2 | 帧错误 |
| `UART_ERR_NOISE` | bit 3 | 噪声错误 |
| `UART_ERR_BREAK` | bit 4 | 检测到断帧 |
| `UART_ERR_TX_TIMEOUT` | bit 5 | 发送超时 |
| `UART_ERR_RX_TIMEOUT` | bit 6 | 接收超时 |
| `UART_ERR_TX_FIFO_OVF` | bit 7 | TX FIFO 溢出 |
| `UART_ERR_RX_FIFO_OVF` | bit 8 | RX FIFO 溢出 |

### 4.5 结构体

#### UART_CFG — UART 配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `txd_pin` / `rxd_pin` | `GPIO_PIN` | 发送/接收引脚 |
| `cts_pin` / `rts_pin` | `GPIO_PIN` | CTS / RTS 流控引脚 |
| `dcd_pin` / `dtr_pin` / `dsr_pin` / `ri_pin` | `GPIO_PIN` | 调制解调器控制引脚，不用则填 `UART_PIN_INVALID` |
| `rs485_de_pin` | `GPIO_PIN` | RS-485 方向使能引脚，不用填 `UART_PIN_INVALID` |
| `baudrate` | `uint32_t` | 波特率 |
| `data_bits` | `UART_DATA_BITS` | 数据位 |
| `stop_bits` | `UART_STOP_BITS` | 停止位 |
| `parity` | `UART_PARITY` | 校验方式 |
| `flow_ctrl` | `UART_FLOW_CTRL` | 硬件流控 |
| `word_order` | `UART_WORD_ORDER` | 位序 |
| `oversampling` | `UART_OVERSAMPLING` | 过采样率 |
| `tx_mode` / `rx_mode` | `UART_MODE` | 发送/接收传输模式 |
| `is_half_duplex` | `bool` | 半双工 |
| `swap_tx_rx` | `bool` | 交换 TX/RX 引脚（如 ESP32 备用引脚） |
| `tx_invert` / `rx_invert` | `bool` | 翻转 TX/RX 极性 |
| `tx_rts_invert` / `rx_cts_invert` | `bool` | 翻转 RTS/CTS 极性 |
| `rs485_de_invert` | `bool` | 翻转 RS-485 DE 极性 |
| `addr_mode` | `UART_ADDR_MODE` | 9 位地址模式 |
| `addr_value` | `uint8_t` | 地址匹配值（`addr_mode != DISABLE` 时有效） |
| `addr_mask` | `uint8_t` | 地址掩码（`ADDR_MASK` 模式时使用） |

### 4.6 回调函数类型

| 类型 | 签名 | 说明 |
| --- | --- | --- |
| `UART_TX_CB` | `void (*)(UART_ID id, UART_EVENT event, void *arg)` | 发送事件回调 |
| `UART_RX_CB` | `void (*)(UART_ID id, UART_EVENT event, UART_ERR err, void *arg)` | 接收事件回调，含错误码 |
| `UART_ERR_CB` | `void (*)(UART_ID id, UART_ERR err, void *arg)` | 错误回调 |

### 4.7 API 函数

#### 初始化/关闭/配置

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_uart_init` | `int8_t hal_uart_init(UART_ID id, UART_CFG *config)` | 按 `config` 初始化指定 UART 实例 |
| `hal_uart_close` | `int8_t hal_uart_close(UART_ID id)` | 关闭指定 UART 实例 |
| `hal_uart_get_config` | `int8_t hal_uart_get_config(UART_ID id, UART_CFG *config)` | 读取当前配置 |

- **参数**：`id` — UART 实例编号；`config` — 配置结构体指针（`get_config` 为输出）
- **返回值**：`_HAL_OK` 成功；负值失败

#### 属性设置/读取

| 函数 | 参数 | 返回值 |
| --- | --- | --- |
| `hal_uart_set_baudrate(id, baudrate)` / `hal_uart_get_baudrate(id, &baudrate)` | `baudrate`: `uint32_t` | `_HAL_OK`/负值 |
| `hal_uart_set_data_bits(id, data_bits)` / `hal_uart_get_data_bits(id, &data_bits)` | `data_bits`: `UART_DATA_BITS` | 同上 |
| `hal_uart_set_stop_bits(id, stop_bits)` / `hal_uart_get_stop_bits(id, &stop_bits)` | `stop_bits`: `UART_STOP_BITS` | 同上 |
| `hal_uart_set_parity(id, parity)` / `hal_uart_get_parity(id, &parity)` | `parity`: `UART_PARITY` | 同上 |
| `hal_uart_set_flow_ctrl(id, flow_ctrl)` / `hal_uart_get_flow_ctrl(id, &flow_ctrl)` | `flow_ctrl`: `UART_FLOW_CTRL` | 同上 |
| `hal_uart_set_word_order(id, word_order)` / `hal_uart_get_word_order(id, &word_order)` | `word_order`: `UART_WORD_ORDER` | 同上 |
| `hal_uart_set_oversampling(id, oversampling)` / `hal_uart_get_oversampling(id, &oversampling)` | `oversampling`: `UART_OVERSAMPLING` | 同上 |
| `hal_uart_set_mode(id, tx_mode, rx_mode)` / `hal_uart_get_mode(id, &tx_mode, &rx_mode)` | `tx_mode`/`rx_mode`: `UART_MODE` | 同上 |
| `hal_uart_set_addr_mode(id, addr_mode, addr_value, addr_mask)` / `hal_uart_get_addr_mode(id, &addr_mode, &addr_value, &addr_mask)` | `addr_mode`: `UART_ADDR_MODE`；`addr_value`/`addr_mask`: `uint8_t` | 同上 |

#### 引脚重映射

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_uart_set_pins` | `int8_t hal_uart_set_pins(UART_ID id, GPIO_PIN txd_pin, GPIO_PIN rxd_pin)` | 设置 TXD/RXD 引脚 |
| `hal_uart_set_flow_pins` | `int8_t hal_uart_set_flow_pins(UART_ID id, GPIO_PIN cts_pin, GPIO_PIN rts_pin)` | 设置 CTS/RTS 引脚 |
| `hal_uart_set_modem_pins` | `int8_t hal_uart_set_modem_pins(UART_ID id, GPIO_PIN dcd, GPIO_PIN dtr, GPIO_PIN dsr, GPIO_PIN ri)` | 设置调制解调器引脚 |
| `hal_uart_set_rs485_de_pin` | `int8_t hal_uart_set_rs485_de_pin(UART_ID id, GPIO_PIN de_pin, bool de_invert)` | 设置 RS-485 DE 引脚及极性 |

#### 极性/交换

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_uart_set_swap_tx_rx` | `int8_t hal_uart_set_swap_tx_rx(UART_ID id, bool swap)` | 交换 TX/RX 引脚 |
| `hal_uart_set_tx_invert` | `int8_t hal_uart_set_tx_invert(UART_ID id, bool invert)` | 翻转 TX 极性 |
| `hal_uart_set_rx_invert` | `int8_t hal_uart_set_rx_invert(UART_ID id, bool invert)` | 翻转 RX 极性 |
| `hal_uart_set_tx_rts_invert` | `int8_t hal_uart_set_tx_rts_invert(UART_ID id, bool invert)` | 翻转 RTS 输出极性 |
| `hal_uart_set_rx_cts_invert` | `int8_t hal_uart_set_rx_cts_invert(UART_ID id, bool invert)` | 翻转 CTS 输入极性 |

- **返回值**：均为 `_HAL_OK` 成功；负值失败

#### 暂停/恢复

| 函数 | 签名 | 返回值 |
| --- | --- | --- |
| `hal_uart_rx_pause` | `int8_t hal_uart_rx_pause(UART_ID id)` | `_HAL_OK`/负值 |
| `hal_uart_rx_resume` | `int8_t hal_uart_rx_resume(UART_ID id)` | 同上 |
| `hal_uart_rx_is_paused` | `bool hal_uart_rx_is_paused(UART_ID id)` | `true` 已暂停 |
| `hal_uart_tx_pause` | `int8_t hal_uart_tx_pause(UART_ID id)` | `_HAL_OK`/负值 |
| `hal_uart_tx_resume` | `int8_t hal_uart_tx_resume(UART_ID id)` | 同上 |
| `hal_uart_tx_is_paused` | `bool hal_uart_tx_is_paused(UART_ID id)` | `true` 已暂停 |

#### 状态/错误

| 函数 | 签名 | 返回值 |
| --- | --- | --- |
| `hal_uart_tx_status` | `UART_STATUS hal_uart_tx_status(UART_ID id)` | 发送状态枚举 |
| `hal_uart_rx_status` | `UART_STATUS hal_uart_rx_status(UART_ID id)` | 接收状态枚举 |
| `hal_uart_get_error` | `UART_ERR hal_uart_get_error(UART_ID id)` | 错误标志位掩码 |
| `hal_uart_clear_error` | `int8_t hal_uart_clear_error(UART_ID id)` | `_HAL_OK`/负值 |

#### 刷新 FIFO

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_uart_tx_flush` | `int8_t hal_uart_tx_flush(UART_ID id)` | 刷新发送 FIFO |
| `hal_uart_rx_flush` | `int8_t hal_uart_rx_flush(UART_ID id)` | 刷新接收 FIFO |

#### 阻塞式发送/接收

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_uart_send_byte` | `int8_t hal_uart_send_byte(UART_ID id, uint8_t byte)` | 阻塞发送单字节 |
| `hal_uart_send_buffer` | `int8_t hal_uart_send_buffer(UART_ID id, uint8_t *buffer, uint32_t len)` | 阻塞发送缓冲区 |
| `hal_uart_send_buffer_to` | `int8_t hal_uart_send_buffer_to(UART_ID id, uint8_t *buffer, uint32_t len, uint32_t timeout_ms)` | 带超时的阻塞发送 |
| `hal_uart_recv_byte` | `int8_t hal_uart_recv_byte(UART_ID id, uint8_t *byte)` | 阻塞接收单字节 |
| `hal_uart_recv_byte_to` | `int8_t hal_uart_recv_byte_to(UART_ID id, uint8_t *byte, uint32_t timeout_ms)` | 带超时的阻塞接收单字节 |
| `hal_uart_recv_buffer` | `int8_t hal_uart_recv_buffer(UART_ID id, uint8_t *buffer, uint32_t len)` | 阻塞接收缓冲区 |
| `hal_uart_recv_buffer_to` | `int8_t hal_uart_recv_buffer_to(UART_ID id, uint8_t *buffer, uint32_t len, uint32_t timeout_ms)` | 带超时的阻塞接收 |

- **返回值**：`_HAL_OK` 成功；`_HAL_ERR_TIMEOUT` 超时；其他负值失败

#### 异步发送/接收

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_uart_send_async` | `int8_t hal_uart_send_async(UART_ID id, uint8_t *buffer, uint32_t len)` | 异步发送（中断/DMA），完成通过 `UART_TX_CB` 回调 |
| `hal_uart_recv_async` | `int8_t hal_uart_recv_async(UART_ID id, uint8_t *buffer, uint32_t len)` | 异步接收，完成通过 `UART_RX_CB` 回调 |
| `hal_uart_abort_send` | `int8_t hal_uart_abort_send(UART_ID id)` | 中止异步发送 |
| `hal_uart_abort_recv` | `int8_t hal_uart_abort_recv(UART_ID id)` | 中止异步接收 |

#### 待处理计数（FIFO 级别）

| 函数 | 签名 | 返回值 |
| --- | --- | --- |
| `hal_uart_tx_pending` | `int32_t hal_uart_tx_pending(UART_ID id)` | 待发送字节数；负值表示错误 |
| `hal_uart_rx_pending` | `int32_t hal_uart_rx_pending(UART_ID id)` | 可读字节数；负值表示错误 |

#### 中断处理函数注册

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_uart_set_tx_handler` | `int8_t hal_uart_set_tx_handler(UART_ID id, UART_TX_CB cb, void *arg)` | 注册发送回调 |
| `hal_uart_set_rx_handler` | `int8_t hal_uart_set_rx_handler(UART_ID id, UART_RX_CB cb, void *arg)` | 注册接收回调 |
| `hal_uart_set_err_handler` | `int8_t hal_uart_set_err_handler(UART_ID id, UART_ERR_CB cb, void *arg)` | 注册错误回调 |

## 5. I2C 模块（i2c/hal_i2c.h）

I2C 子系统提供主机/从机模式、任意地址宽度（uint8_t 位数：7/10 为标准，其他值为非标 IC）、SCL 频率以 Hz 给出（连续值，非固定档位）、SMBus（PEC、快速命令、块传输）、总线恢复等功能。

### 5.1 宏定义

| 宏 | 值 | 说明 |
| --- | --- | --- |
| `I2C_ID_INVALID` | 0 | 无效 I2C 编号 |
| `I2C_ID_MAX` | 10 | I2C 编号上限 |
| `I2C_PIN_INVALID` | `GPIO_PIN_INVALID` | 无效引脚 |

### 5.2 类型定义

| 类型 | 基类型 | 说明 |
| --- | --- | --- |
| `I2C_ID` | `int8_t` | I2C 实例编号 |
| `I2C_ERR` | `uint32_t` | 错误标志位掩码 |

### 5.3 枚举

#### I2C_ROLE — 主从角色

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `I2C_ROLE_INVALID` | -1 | 无效 |
| `I2C_ROLE_MASTER` | 0 | 主机 |
| `I2C_ROLE_SLAVE` | 1 | 从机 |

#### I2C_ADDR_MODE — 地址位宽（typedef uint8_t）

原始整型，指定从机地址的位宽。非枚举类型——不同 IC 可能要求非标准位宽。

| 值 | 说明 |
| --- | --- |
| 0 | 无效；适配层返回 `_HAL_ERR_INVALID_ARG` |
| 7 | 标准 7 位寻址（地址字节 = `(addr << 1) \| R/W`） |
| 10 | 标准 10 位寻址（前缀 `0b11110xx` + R/W，再发第二字节） |
| 其他 | 非标准位宽（8、16 等），适配层自行解释帧格式 |

#### I2C_SPEED — SCL 频率（Hz）（typedef uint32_t）

原始整型，指定 SCL 频率（单位 Hz）。非枚举类型——调用方可请求任意频率，适配层量化到硬件最近分频器，通过 `hal_i2c_get_speed()` 返回实际频率。

| 值 | 说明 |
| --- | --- |
| 0 | 无效；适配层返回 `_HAL_ERR_INVALID_ARG` |
| 100000 | 标准模式（100 kHz）——参考值 |
| 400000 | 快速模式（400 kHz）——参考值 |
| 1000000 | 快速+ 模式（1 MHz）——参考值 |
| 3400000 | 高速模式（3.4 MHz）——参考值 |
| 5000000 | 超高速模式（5 MHz，单主机只写）——参考值 |
| 其他 | 应用所需的任意频率，硬件量化到最近分频器 |

> 如需精细时序（上升/下降时间、SCL 占空比、时钟拉伸），请使用 `I2C_TIMING` 子结构。

#### I2C_START — 起始序列类型

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `I2C_START_INVALID` | -1 | 无效 |
| `I2C_START_WRITE` | 0 | 起始 + 地址 + R/W=0 |
| `I2C_START_READ` | 1 | 起始 + 地址 + R/W=1 |
| `I2C_START_NO_ADDR` | 2 | 重启但不发新地址（SMBus 块传输等） |

#### I2C_MODE — 传输模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `I2C_MODE_INVALID` | -1 | 无效 |
| `I2C_MODE_POLLING` | 0 | 轮询 |
| `I2C_MODE_INTERRUPT` | 1 | 中断 |
| `I2C_MODE_DMA` | 2 | DMA |

#### I2C_STATUS — 运行状态

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `I2C_STATUS_INVALID` | -1 | 无效 |
| `I2C_STATUS_IDLE` | 0 | 空闲 |
| `I2C_STATUS_TX_BUSY` | 1 | 发送中 |
| `I2C_STATUS_RX_BUSY` | 2 | 接收中 |
| `I2C_STATUS_LISTEN` | 3 | 从机监听中 |
| `I2C_STATUS_ERROR` | 4 | 错误 |

#### I2C_EVENT — 中断事件

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `I2C_EVENT_INVALID` | -1 | 无效 |
| `I2C_EVENT_TX_DONE` | 0 | 发送完成 |
| `I2C_EVENT_TX_RDY` | 1 | TX FIFO 可接受更多数据 |
| `I2C_EVENT_TX_FIFO_EMPTY` | 2 | TX FIFO 已清空 |
| `I2C_EVENT_RX_RDY` | 3 | 有接收数据可读 |
| `I2C_EVENT_RX_DONE` | 4 | 接收完成 |
| `I2C_EVENT_LISTEN_ADDR` | 5 | 从机：地址匹配，即将被寻址 |
| `I2C_EVENT_LISTEN_RX_RDY` | 6 | 从机：收到主机数据 |
| `I2C_EVENT_LISTEN_TX_RDY` | 7 | 从机：主机请求数据（主机读） |
| `I2C_EVENT_LISTEN_STOP` | 8 | 从机：检测到停止条件，当前会话结束 |
| `I2C_EVENT_ADDR_NACK` | 9 | 主机：地址被 NACK |
| `I2C_EVENT_ARBITRATION_LOST` | 10 | 仲裁丢失 |
| `I2C_EVENT_BUS_ERROR` | 11 | 总线错误 |
| `I2C_EVENT_ERROR` | 12 | 错误 |

### 5.4 错误标志宏（位掩码）

| 宏 | 位 | 说明 |
| --- | --- | --- |
| `I2C_ERR_NONE` | 0 | 无错误 |
| `I2C_ERR_ACK_FAILURE` | bit 0 | 被寻址设备无 ACK |
| `I2C_ERR_ARBITRATION_LOST` | bit 1 | 仲裁丢失 |
| `I2C_ERR_OVERRUN` | bit 2 | 溢出 |
| `I2C_ERR_PEC_ERROR` | bit 3 | SMBus PEC 校验失败 |
| `I2C_ERR_TIMEOUT` | bit 4 | 超时 |
| `I2C_ERR_BUS_ERROR` | bit 5 | 总线错误（misplaced start/stop） |
| `I2C_ERR_BUS_LOCKED` | bit 6 | 总线锁定（SDA 拉低，需恢复） |
| `I2C_ERR_WRONG_START` | bit 7 | 错误的起始条件 |
| `I2C_ERR_TX_FIFO_OVF` | bit 8 | TX FIFO 溢出 |
| `I2C_ERR_RX_FIFO_OVF` | bit 9 | RX FIFO 溢出 |
| `I2C_ERR_NACK_AFTER_ADDR` | bit 10 | 地址后 NACK |
| `I2C_ERR_NACK_AFTER_DATA` | bit 11 | 数据后 NACK |

### 5.5 结构体

#### I2C_PIN_CFG — I2C 引脚配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `sda_pin` / `scl_pin` | `GPIO_PIN` | SDA / SCL 引脚 |
| `smba_pin` | `GPIO_PIN` | SMBus 告警引脚，不用填 `I2C_PIN_INVALID` |
| `sda_invert` / `scl_invert` | `bool` | 翻转 SDA/SCL 极性 |
| `swap_sda_scl` | `bool` | 交换 SDA/SCL 引脚 |

#### I2C_TIMING — 主机时序参数

> SCL 频率本身通过 `I2C_CFG.speed_hz`（或 `hal_i2c_set_speed`）配置；此结构体仅承载部分 MCU 提供的次要时序参数。

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `rise_time_ns` | `uint32_t` | SCL 上升时间 |
| `fall_time_ns` | `uint32_t` | SCL 下降时间 |
| `scl_low_period_ns` | `uint32_t` | 覆盖低电平周期（0 = 由速度档推导） |
| `scl_high_period_ns` | `uint32_t` | 覆盖高电平周期（0 = 由速度档推导） |
| `sda_hold_time_ns` | `uint32_t` | SDA 保持时间 |
| `data_setup_time_ns` | `uint32_t` | SCL 上升前 SDA 建立时间 |
| `enable_clock_stretching` | `bool` | 允许从机拉低 SCL 延时 |
| `max_clock_stretch_us` | `uint32_t` | 最大拉伸时间（0 = 无限） |

#### I2C_MSG — 主机传输描述符

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `addr` | `uint16_t` | 从机地址（右对齐），位宽由 `addr_bits` 指定 |
| `addr_bits` | `uint8_t` | 地址位宽：7/10 为标准，其他值为非标 |
| `start` | `I2C_START` | 起始条件类型 |
| `write_buf` | `const uint8_t *` | 读前写入的字节缓冲 |
| `write_len` | `uint32_t` | 写入长度 |
| `read_buf` | `uint8_t *` | 接收缓冲 |
| `read_len` | `uint32_t` | 读取长度 |
| `transfer_without_stop` | `bool` | 不发停止条件，允许通过重复起始链接下一次传输 |

> **使用说明**：纯写 — `write_buf` 设、`read_len` 为 0；纯读 — `write_len` 为 0、`read_buf` 设；复合寄存器读 — `write_buf` 指向寄存器子地址字节，重复起始后读 `read_len` 字节。

#### I2C_CFG — I2C 配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `role` | `I2C_ROLE` | 主/从角色 |
| `addr_mode` | `I2C_ADDR_MODE` | 地址模式 |
| `own_addr` | `uint16_t` | 从机自身地址（7 或 10 位，右对齐） |
| `own_addr2` | `uint16_t` | 第二自身地址（双地址 MCU），0 = 不用 |
| `own_addr_mask` | `uint16_t` | 自身地址掩码（掩码地址唤醒） |
| `enable_general_call` | `bool` | 响应通用呼叫地址 0x00 |
| `enable_pec` | `bool` | SMBus 包错误校验 |
| `enable_smbus` | `bool` | 启用 SMBus 时序/告警功能 |
| `enable_wakeup` | `bool` | 地址匹配时从低功耗唤醒 MCU |
| `pins` | `I2C_PIN_CFG` | 引脚配置 |
| `speed_hz` | `I2C_SPEED` | SCL 频率（Hz），0 = 无效 |
| `timing` | `I2C_TIMING` | 详细时序（上升/下降/拉伸） |
| `enable_analog_noise_filter` | `bool` | 模拟噪声滤波 |
| `enable_digital_noise_filter` | `bool` | 数字噪声滤波 |
| `digital_filter_dnf_ns` | `uint8_t` | 数字滤波时长（0..15 倍时钟周期） |
| `tx_mode` / `rx_mode` | `I2C_MODE` | 发送/接收传输模式 |
| `is_no_stretch` | `bool` | 主机：不允许时钟拉伸 |
| `is_bidir_same_line` | `bool` | 超高速/单主机只写模式 |
| `dma_tx_fifo_threshold` / `dma_rx_fifo_threshold` | `uint32_t` | DMA FIFO 水位 |

### 5.6 回调函数类型

| 类型 | 签名 | 说明 |
| --- | --- | --- |
| `I2C_TX_CB` | `void (*)(I2C_ID id, I2C_EVENT event, void *arg)` | 发送事件回调 |
| `I2C_RX_CB` | `void (*)(I2C_ID id, I2C_EVENT event, I2C_ERR err, void *arg)` | 接收事件回调 |
| `I2C_ERR_CB` | `void (*)(I2C_ID id, I2C_ERR err, void *arg)` | 错误回调 |
| `I2C_LISTEN_CB` | `void (*)(I2C_ID id, I2C_EVENT event, void *arg)` | 从机监听回调，地址匹配时触发；当前会话的数据收发由 `hal_i2c_slave_read/write` 完成 |

### 5.7 API 函数

#### 初始化/关闭/配置

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_i2c_init` | `int8_t hal_i2c_init(I2C_ID id, I2C_CFG *config)` | 初始化 I2C 实例 |
| `hal_i2c_close` | `int8_t hal_i2c_close(I2C_ID id)` | 关闭 I2C 实例 |
| `hal_i2c_get_config` | `int8_t hal_i2c_get_config(I2C_ID id, I2C_CFG *config)` | 读取当前配置 |

#### 属性设置/读取

| 函数 | 关键参数 | 返回值 |
| --- | --- | --- |
| `hal_i2c_set_role` / `hal_i2c_get_role` | `role`: `I2C_ROLE` | `_HAL_OK`/负值 |
| `hal_i2c_set_addr_mode` / `hal_i2c_get_addr_mode` | `addr_mode`: `I2C_ADDR_MODE` | 同上 |
| `hal_i2c_set_speed` / `hal_i2c_get_speed` | `speed_hz`: `I2C_SPEED` | 同上 |
| `hal_i2c_set_timing` / `hal_i2c_get_timing` | `timing`: `I2C_TIMING *` | 同上 |
| `hal_i2c_set_own_addr` / `hal_i2c_get_own_addr` | `own_addr`, `own_addr2`, `own_addr_mask`: `uint16_t` | 同上 |
| `hal_i2c_set_general_call` / `hal_i2c_get_general_call` | `enable`: `bool` | 同上 |
| `hal_i2c_set_pec` / `hal_i2c_get_pec` | `enable`: `bool` | 同上 |
| `hal_i2c_set_smbus` / `hal_i2c_get_smbus` | `enable`: `bool` | 同上 |
| `hal_i2c_set_wakeup` / `hal_i2c_get_wakeup` | `enable`: `bool` | 同上 |
| `hal_i2c_set_noise_filter` / `hal_i2c_get_noise_filter` | `analog`, `digital`: `bool`；`digital_dnf_ns`: `uint8_t` | 同上 |
| `hal_i2c_set_mode` / `hal_i2c_get_mode` | `tx_mode`, `rx_mode`: `I2C_MODE` | 同上 |
| `hal_i2c_set_clock_stretch` / `hal_i2c_get_clock_stretch` | `enable`: `bool`；`max_stretch_us`: `uint32_t` | 同上 |
| `hal_i2c_set_dma_threshold` / `hal_i2c_get_dma_threshold` | `tx_threshold`, `rx_threshold`: `uint32_t` | 同上 |

#### 引脚重映射/极性

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_i2c_set_pins` | `int8_t hal_i2c_set_pins(I2C_ID id, GPIO_PIN sda_pin, GPIO_PIN scl_pin)` | 设置 SDA/SCL 引脚 |
| `hal_i2c_set_smba_pin` | `int8_t hal_i2c_set_smba_pin(I2C_ID id, GPIO_PIN smba_pin)` | 设置 SMBus 告警引脚 |
| `hal_i2c_set_sda_invert` | `int8_t hal_i2c_set_sda_invert(I2C_ID id, bool invert)` | 翻转 SDA 极性 |
| `hal_i2c_set_scl_invert` | `int8_t hal_i2c_set_scl_invert(I2C_ID id, bool invert)` | 翻转 SCL 极性 |
| `hal_i2c_set_swap_sda_scl` | `int8_t hal_i2c_set_swap_sda_scl(I2C_ID id, bool swap)` | 交换 SDA/SCL |

#### 主机阻塞式传输

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_i2c_master_write` | `int8_t hal_i2c_master_write(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t *write_buf, uint32_t write_len, bool send_stop, uint32_t timeout_ms)` | 向 `addr` 写入 `write_len` 字节后发停止 |
| `hal_i2c_master_read` | `int8_t hal_i2c_master_read(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t *read_buf, uint32_t read_len, bool send_stop, uint32_t timeout_ms)` | 从 `addr` 读取 `read_len` 字节后发停止 |
| `hal_i2c_master_transfer` | `int8_t hal_i2c_master_transfer(I2C_ID id, I2C_MSG *msg, uint32_t timeout_ms)` | 通用写后读事务；`write_len==0` 纯读，`read_len==0` 纯写，否则重复起始复合传输；`send_stop==false` 不发停止 |

- **参数**：`addr` — 从机地址；`addr_bits` — 地址位宽（7/10 为标准，其他为非标）；`send_stop` — 是否发停止条件；`timeout_ms` — 超时
- **返回值**：`_HAL_OK` 成功；`_HAL_ERR_TIMEOUT` 超时；其他负值失败

#### 主机探测

```c
int8_t hal_i2c_master_probe(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint32_t timeout_ms);
```
- **功能**：发送地址字节探测设备是否存在。ACK 返回 `_HAL_OK`，NACK 或总线错误返回 `_HAL_ERR_*`

#### 主机异步传输

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_i2c_master_write_async` | `int8_t hal_i2c_master_write_async(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t *write_buf, uint32_t write_len, bool send_stop)` | 异步写，完成通过 `I2C_TX_CB` |
| `hal_i2c_master_read_async` | `int8_t hal_i2c_master_read_async(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t *read_buf, uint32_t read_len, bool send_stop)` | 异步读，完成通过 `I2C_RX_CB` |
| `hal_i2c_master_transfer_async` | `int8_t hal_i2c_master_transfer_async(I2C_ID id, I2C_MSG *msg)` | 异步通用传输 |
| `hal_i2c_master_abort` | `int8_t hal_i2c_master_abort(I2C_ID id)` | 中止异步传输 |

#### 主机 SMBus 寄存器辅助函数

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_i2c_master_write_reg` | `int8_t hal_i2c_master_write_reg(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t reg, uint8_t *buf, uint32_t len, uint32_t timeout_ms)` | 写 1 字节寄存器索引后写数据，PEC 启用时计算/校验 |
| `hal_i2c_master_read_reg` | `int8_t hal_i2c_master_read_reg(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t reg, uint8_t *buf, uint32_t len, uint32_t timeout_ms)` | 写 1 字节寄存器索引后读数据 |
| `hal_i2c_master_read_reg16` | `int8_t hal_i2c_master_read_reg16(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint16_t reg, uint8_t *buf, uint32_t len, uint32_t timeout_ms)` | 写 2 字节寄存器索引后读数据 |

#### SMBus 快速命令/字节/块传输

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_i2c_master_smbus_quick` | `int8_t hal_i2c_master_smbus_quick(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint32_t timeout_ms)` | SMBus 快速命令 |
| `hal_i2c_master_smbus_byte` | `int8_t hal_i2c_master_smbus_byte(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t code, uint32_t timeout_ms)` | SMBus 字节传输 |
| `hal_i2c_master_smbus_block_write` | `int8_t hal_i2c_master_smbus_block_write(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t cmd, uint8_t *buf, uint32_t len, uint32_t timeout_ms)` | SMBus 块写 |
| `hal_i2c_master_smbus_block_read` | `int8_t hal_i2c_master_smbus_block_read(I2C_ID id, uint16_t addr, uint8_t addr_bits, uint8_t cmd, uint8_t *buf, uint32_t max_len, uint32_t *out_len, uint32_t timeout_ms)` | SMBus 块读，`out_len` 输出实际读取长度 |

> 无 SMBus 硬件时返回 `_HAL_ERR_NOT_SUPPORTED`。

#### 从机监听/收发

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_i2c_slave_listen` | `int8_t hal_i2c_slave_listen(I2C_ID id, I2C_LISTEN_CB cb, void *arg)` | 启用从机监听，通过回调报告事件 |
| `hal_i2c_slave_stop_listen` | `int8_t hal_i2c_slave_stop_listen(I2C_ID id)` | 停止监听 |
| `hal_i2c_slave_read` | `int32_t hal_i2c_slave_read(I2C_ID id, uint8_t *rx_buf, uint32_t max_len, uint32_t timeout_ms)` | 从机阻塞读，返回实际接收字节数 |
| `hal_i2c_slave_write` | `int32_t hal_i2c_slave_write(I2C_ID id, uint8_t *tx_buf, uint32_t len, uint32_t timeout_ms)` | 从机阻塞写，返回实际发送字节数 |
| `hal_i2c_slave_set_rx_buffer` | `int8_t hal_i2c_slave_set_rx_buffer(I2C_ID id, uint8_t *buf, uint32_t len)` | 从机异步接收缓冲 |
| `hal_i2c_slave_set_tx_buffer` | `int8_t hal_i2c_slave_set_tx_buffer(I2C_ID id, uint8_t *buf, uint32_t len)` | 从机异步发送缓冲 |

#### 状态/错误/刷新/总线

| 函数 | 签名 | 返回值 |
| --- | --- | --- |
| `hal_i2c_get_status` | `I2C_STATUS hal_i2c_get_status(I2C_ID id)` | 状态枚举 |
| `hal_i2c_get_error` | `I2C_ERR hal_i2c_get_error(I2C_ID id)` | 错误位掩码 |
| `hal_i2c_clear_error` | `int8_t hal_i2c_clear_error(I2C_ID id)` | `_HAL_OK`/负值 |
| `hal_i2c_flush` | `int8_t hal_i2c_flush(I2C_ID id)` | 刷新 FIFO |
| `hal_i2c_bus_state` | `int8_t hal_i2c_bus_state(I2C_ID id)` | 0=空闲, 1=忙, 2=SDA 拉低锁定 |
| `hal_i2c_bus_recover` | `int8_t hal_i2c_bus_recover(I2C_ID id, uint32_t timeout_ms)` | 发最多 9 个 SCL 时钟释放卡死的 SDA |

#### 中断处理函数注册

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_i2c_set_tx_handler` | `int8_t hal_i2c_set_tx_handler(I2C_ID id, I2C_TX_CB cb, void *arg)` | 注册发送回调 |
| `hal_i2c_set_rx_handler` | `int8_t hal_i2c_set_rx_handler(I2C_ID id, I2C_RX_CB cb, void *arg)` | 注册接收回调 |
| `hal_i2c_set_err_handler` | `int8_t hal_i2c_set_err_handler(I2C_ID id, I2C_ERR_CB cb, void *arg)` | 注册错误回调 |

---

## 6. SPI 模块（spi/hal_spi.h）

SPI 子系统提供主机/从机、SPI 模式 0~3（CPOL/CPHA）、任意数据帧宽度（uint8_t 位数，由硬件校验）、LSB/MSB、SCK 频率以 Hz 给出（连续值，非固定档位）、单/双/四线半双工、3 线双向、软/硬件/多 CS 片选、CRC、轮询/中断/DMA、FIFO 水位、异步收发、CS 链式传输。

### 6.1 宏定义

| 宏 | 值 | 说明 |
| --- | --- | --- |
| `SPI_ID_INVALID` | 0 | 无效 SPI 编号 |
| `SPI_ID_MAX` | 10 | SPI 编号上限 |
| `SPI_PIN_INVALID` | `GPIO_PIN_INVALID` | 无效引脚 |

### 6.2 类型定义

| 类型 | 基类型 | 说明 |
| --- | --- | --- |
| `SPI_ID` | `int8_t` | SPI 实例编号 |
| `SPI_ERR` | `uint32_t` | 错误标志位掩码 |

### 6.3 枚举

#### SPI_ROLE — 主从角色

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `SPI_ROLE_INVALID` | -1 | 无效 |
| `SPI_ROLE_MASTER` | 0 | 主机 |
| `SPI_ROLE_SLAVE` | 1 | 从机 |

#### SPI_MODE — 时钟模式（CPOL/CPHA 组合）

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `SPI_MODE_INVALID` | -1 | 无效 |
| `SPI_MODE_0` | 0 | CPOL=0, CPHA=0：空闲低，前沿采样 |
| `SPI_MODE_1` | 1 | CPOL=0, CPHA=1：空闲低，后沿采样 |
| `SPI_MODE_2` | 2 | CPOL=1, CPHA=0：空闲高，前沿采样 |
| `SPI_MODE_3` | 3 | CPOL=1, CPHA=1：空闲高，后沿采样 |

#### SPI_CPOL — 时钟极性

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `SPI_CPOL_INVALID` | -1 | 无效 |
| `SPI_CPOL_LOW` | 0 | 空闲低 |
| `SPI_CPOL_HIGH` | 1 | 空闲高 |

#### SPI_CPHA — 时钟相位

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `SPI_CPHA_INVALID` | -1 | 无效 |
| `SPI_CPHA_EDGE1` | 0 | 第一边沿采样 |
| `SPI_CPHA_EDGE2` | 1 | 第二边沿采样 |

#### SPI_BIT_ORDER — 位序

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `SPI_BIT_ORDER_INVALID` | -1 | 无效 |
| `SPI_BIT_ORDER_LSB` | 0 | 低位先发 |
| `SPI_BIT_ORDER_MSB` | 1 | 高位先发 |

#### SPI_DATA_SIZE — 数据帧宽度（typedef uint8_t）

原始整型，指定一次 SPI 传输字的位数。非枚举类型——不同 MCU / 外设 IC 要求不同帧宽（如 STM32 4-16、ESP32 1-16 任意、HC32 4/8/16/32、部分传感器要求 7/9/11 位）。适配层根据硬件能力校验，不支持时返回 `_HAL_ERR_NOT_SUPPORTED`。

| 值 | 说明 |
| --- | --- |
| 0 | 无效；适配层返回 `_HAL_ERR_INVALID_ARG` |
| 1..16 | 典型数据帧宽度 |
| 32 | 32 位数据帧（支持的 MCU） |
| 其他 | 外设 IC 所需的任意宽度，由硬件校验 |

#### SPI_LINES — IO 线数

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `SPI_LINES_INVALID` | -1 | 无效 |
| `SPI_LINES_SINGLE` | 0 | MOSI+MISO，全双工或 3 线 |
| `SPI_LINES_DUAL` | 1 | IO0/IO1 双向，半双工 |
| `SPI_LINES_QUAD` | 2 | IO0~IO3 双向，半双工 |

#### SPI_SS_MODE — 片选管理

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `SPI_SS_INVALID` | -1 | 无效 |
| `SPI_SS_AUTO` | 0 | 硬件每次传输自动驱动 CS |
| `SPI_SS_SOFT` | 1 | 软件 CS，通过 `hal_spi_select/deselect` |
| `SPI_SS_HARD_MULTI` | 2 | 多硬件 CS，`cs_id` 选择其一 |

#### SPI_SPEED — SCK 频率（Hz）（typedef uint32_t）

原始整型，指定 SCK 频率（单位 Hz）。非枚举类型——调用方可请求任意频率（如 7.5 MHz、25 MHz），适配层量化到硬件最近分频器，通过 `hal_spi_get_speed()` 返回实际频率。

| 值 | 说明 |
| --- | --- |
| 0 | 无效；适配层返回 `_HAL_ERR_INVALID_ARG` |
| 100000 | 100 kHz ——参考值 |
| 400000 | 400 kHz ——参考值 |
| 1000000 | 1 MHz ——参考值 |
| 5000000 | 5 MHz ——参考值 |
| 50000000 | 50 MHz ——参考值 |
| 其他 | 应用所需的任意频率，硬件量化到最近分频器 |

> 如需精细每次传输时序（CS 建立/保持、采样延迟、字节间隔），请使用 `SPI_TIMING` 子结构。

#### SPI_XFER_MODE — 传输模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `SPI_XFER_MODE_INVALID` | -1 | 无效 |
| `SPI_XFER_MODE_POLLING` | 0 | 轮询 |
| `SPI_XFER_MODE_INTERRUPT` | 1 | 中断 |
| `SPI_XFER_MODE_DMA` | 2 | DMA |

#### SPI_STATUS — 运行状态

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `SPI_STATUS_INVALID` | -1 | 无效 |
| `SPI_STATUS_IDLE` | 0 | 空闲 |
| `SPI_STATUS_TX_BUSY` | 1 | 发送中 |
| `SPI_STATUS_RX_BUSY` | 2 | 接收中 |
| `SPI_STATUS_BUSY` | 3 | 全双工传输中 |
| `SPI_STATUS_LISTEN` | 4 | 从机等待主机拉低 CS |
| `SPI_STATUS_ERROR` | 5 | 错误 |

#### SPI_EVENT — 中断事件

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `SPI_EVENT_INVALID` | -1 | 无效 |
| `SPI_EVENT_TX_DONE` | 0 | 发送完成 |
| `SPI_EVENT_TX_RDY` | 1 | TX FIFO 可接受更多数据 |
| `SPI_EVENT_TX_FIFO_EMPTY` | 2 | TX FIFO 已清空 |
| `SPI_EVENT_RX_RDY` | 3 | 有接收数据 |
| `SPI_EVENT_RX_DONE` | 4 | 接收完成 |
| `SPI_EVENT_CS_ASSERT` | 5 | 从机：CS 被主机拉低 |
| `SPI_EVENT_CS_DEASSERT` | 6 | 从机：CS 被主机拉高，传输结束 |
| `SPI_EVENT_MODE_FAULT` | 7 | 模式错误 |
| `SPI_EVENT_ERROR` | 8 | 错误 |

### 6.4 错误标志宏（位掩码）

| 宏 | 位 | 说明 |
| --- | --- | --- |
| `SPI_ERR_NONE` | 0 | 无错误 |
| `SPI_ERR_OVERRUN` | bit 0 | 接收溢出，数据丢失 |
| `SPI_ERR_UNDERRUN` | bit 1 | 发送下溢，从机发出无效数据 |
| `SPI_ERR_CRC` | bit 2 | CRC 不匹配 |
| `SPI_ERR_MODE_FAULT` | bit 3 | 主模式错误：主机模式下 NSS 被拉低 |
| `SPI_ERR_TIMEOUT` | bit 4 | 超时 |
| `SPI_ERR_TX_FIFO_OVF` | bit 5 | TX FIFO 溢出 |
| `SPI_ERR_RX_FIFO_OVF` | bit 6 | RX FIFO 溢出 |
| `SPI_ERR_CS_TIMEOUT` | bit 7 | 软件 CS 拉低/拉高超时 |
| `SPI_ERR_DMA` | bit 8 | DMA 传输错误 |
| `SPI_ERR_BUSY` | bit 9 | 外设忙，请求被拒 |
| `SPI_ERR_NOT_READY` | bit 10 | 从机未寻址或无数据 |

### 6.5 结构体

#### SPI_PIN_CFG — SPI 引脚配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `sck_pin` | `GPIO_PIN` | SCK 引脚 |
| `mosi_pin` | `GPIO_PIN` | MOSI 引脚（3 线/仅收配置中填 `SPI_PIN_INVALID`） |
| `miso_pin` | `GPIO_PIN` | MISO 引脚（3 线/仅发配置中填 `SPI_PIN_INVALID`） |
| `cs_pin` | `GPIO_PIN` | 主机硬件 CS；软件 CS 填 `SPI_PIN_INVALID` |
| `sck_invert` / `mosi_invert` / `miso_invert` | `bool` | 翻转对应引脚极性 |
| `swap_miso_mosi` | `bool` | 交换 MISO/MOSI 引脚 |

#### SPI_TIMING — 主机时序参数

> SCK 频率本身通过 `SPI_CFG.speed_hz`（或 `hal_spi_set_speed`）配置；此结构体仅承载部分 MCU 提供的次要时序参数。

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `cs_lead_ns` | `uint32_t` | 首个 SCK 前沿前 CS 建立时间 |
| `cs_trail_ns` | `uint32_t` | 末个 SCK 后沿后 CS 保持时间 |
| `cs_inactive_ns` | `uint32_t` | 传输间 CS 非激活最小间隔 |
| `inter_byte_ns` | `uint32_t` | 字节间间隔 |
| `enable_sample_delay` | `bool` | 采样边沿后半周期采样 |
| `sample_delay_ns` | `uint32_t` | 额外采样延迟（0 = 硬件默认） |

#### SPI_MSG — 传输描述符

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `tx_buf` | `const uint8_t *` | 发送缓冲，`NULL` 表示发 `dummy_byte` |
| `tx_len` | `uint32_t` | 发送长度 |
| `rx_buf` | `uint8_t *` | 接收缓冲，`NULL` 表示丢弃接收 |
| `rx_len` | `uint32_t` | 接收长度 |
| `lines` | `SPI_LINES` | 本次传输线数 |
| `dummy_byte` | `uint8_t` | `tx_buf` 为 `NULL` 或较短时填充字节 |
| `keep_cs_active` | `bool` | 传输结束保持 CS 有效（链式支持） |

> **使用说明**：全双工 — `tx_buf`/`rx_buf` 均设且 `tx_len==rx_len`；半双工发 — `rx_buf` 为 `NULL`；半双工收 — `tx_buf` 为 `NULL`，主机需发 `dummy_byte` 提供时钟。

#### SPI_CFG — SPI 配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `role` | `SPI_ROLE` | 主/从角色 |
| `mode` | `SPI_MODE` | SPI 模式 0~3 |
| `bit_order` | `SPI_BIT_ORDER` | 位序 |
| `data_size` | `SPI_DATA_SIZE` | 数据帧宽度（位数，0 = 无效） |
| `lines` | `SPI_LINES` | 默认线数 |
| `ss_mode` | `SPI_SS_MODE` | 片选管理模式 |
| `ss_id` | `uint8_t` | `ss_mode==SPI_SS_HARD_MULTI` 时的硬件 CS 索引 |
| `pins` | `SPI_PIN_CFG` | 引脚配置 |
| `speed_hz` | `SPI_SPEED` | SCK 频率（Hz），0 = 无效 |
| `timing` | `SPI_TIMING` | 次要时序（CS 建立/保持、采样延迟等） |
| `tx_mode` / `rx_mode` | `SPI_XFER_MODE` | 发送/接收传输模式 |
| `is_half_duplex` | `bool` | 单双向线（3 线） |
| `is_three_wire` | `bool` | MOSI 双向使用，无 MISO |
| `is_turbo` | `bool` | 高速驱动/快速边沿 |
| `enable_crc` | `bool` | 启用 CRC |
| `crc_poly` | `uint16_t` | CRC 多项式（如 CRC-8 用 0x07） |
| `crc_width` | `uint8_t` | CRC 宽度（通常 7 或 8） |
| `dma_tx_fifo_threshold` / `dma_rx_fifo_threshold` | `uint32_t` | DMA FIFO 水位 |

### 6.6 回调函数类型

| 类型 | 签名 | 说明 |
| --- | --- | --- |
| `SPI_TX_CB` | `void (*)(SPI_ID id, SPI_EVENT event, void *arg)` | 发送事件回调 |
| `SPI_RX_CB` | `void (*)(SPI_ID id, SPI_EVENT event, SPI_ERR err, void *arg)` | 接收事件回调 |
| `SPI_ERR_CB` | `void (*)(SPI_ID id, SPI_ERR err, void *arg)` | 错误回调 |
| `SPI_SLAVE_CB` | `void (*)(SPI_ID id, SPI_EVENT event, void *arg)` | 从机监听回调，CS 拉低/拉高时触发 |

### 6.7 API 函数

#### 初始化/关闭/配置

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_spi_init` | `int8_t hal_spi_init(SPI_ID id, SPI_CFG *config)` | 初始化 SPI 实例 |
| `hal_spi_close` | `int8_t hal_spi_close(SPI_ID id)` | 关闭 SPI 实例 |
| `hal_spi_get_config` | `int8_t hal_spi_get_config(SPI_ID id, SPI_CFG *config)` | 读取当前配置 |

#### 属性设置/读取

| 函数 | 关键参数 | 返回值 |
| --- | --- | --- |
| `hal_spi_set_role` / `hal_spi_get_role` | `role`: `SPI_ROLE` | `_HAL_OK`/负值 |
| `hal_spi_set_mode` / `hal_spi_get_mode` | `mode`: `SPI_MODE` | 同上 |
| `hal_spi_set_cpol` / `hal_spi_get_cpol` | `cpol`: `SPI_CPOL` | 同上 |
| `hal_spi_set_cpha` / `hal_spi_get_cpha` | `cpha`: `SPI_CPHA` | 同上 |
| `hal_spi_set_bit_order` / `hal_spi_get_bit_order` | `bit_order`: `SPI_BIT_ORDER` | 同上 |
| `hal_spi_set_data_size` / `hal_spi_get_data_size` | `data_size`: `SPI_DATA_SIZE` | 同上 |
| `hal_spi_set_lines` / `hal_spi_get_lines` | `lines`: `SPI_LINES` | 同上 |
| `hal_spi_set_ss_mode` / `hal_spi_get_ss_mode` | `ss_mode`: `SPI_SS_MODE`；`ss_id`: `uint8_t` | 同上 |
| `hal_spi_set_speed` / `hal_spi_get_speed` | `speed_hz`: `SPI_SPEED` | 同上 |
| `hal_spi_set_timing` / `hal_spi_get_timing` | `timing`: `SPI_TIMING *` | 同上 |
| `hal_spi_set_half_duplex` / `hal_spi_get_half_duplex` | `enable`: `bool` | 同上 |
| `hal_spi_set_three_wire` / `hal_spi_get_three_wire` | `enable`: `bool` | 同上 |
| `hal_spi_set_turbo` / `hal_spi_get_turbo` | `enable`: `bool` | 同上 |
| `hal_spi_set_crc` / `hal_spi_get_crc` | `enable`: `bool`；`poly`: `uint16_t`；`width`: `uint8_t` | 同上 |
| `hal_spi_set_xfer_mode` / `hal_spi_get_xfer_mode` | `tx_mode`, `rx_mode`: `SPI_XFER_MODE` | 同上 |
| `hal_spi_set_dma_threshold` / `hal_spi_get_dma_threshold` | `tx_threshold`, `rx_threshold`: `uint32_t` | 同上 |

#### 引脚重映射/极性

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_spi_set_pins` | `int8_t hal_spi_set_pins(SPI_ID id, GPIO_PIN sck_pin, GPIO_PIN mosi_pin, GPIO_PIN miso_pin)` | 设置 SCK/MOSI/MISO |
| `hal_spi_set_cs_pin` | `int8_t hal_spi_set_cs_pin(SPI_ID id, GPIO_PIN cs_pin)` | 设置 CS 引脚 |
| `hal_spi_set_sck_invert` | `int8_t hal_spi_set_sck_invert(SPI_ID id, bool invert)` | 翻转 SCK 极性 |
| `hal_spi_set_mosi_invert` | `int8_t hal_spi_set_mosi_invert(SPI_ID id, bool invert)` | 翻转 MOSI 极性 |
| `hal_spi_set_miso_invert` | `int8_t hal_spi_set_miso_invert(SPI_ID id, bool invert)` | 翻转 MISO 极性 |
| `hal_spi_set_swap_miso_mosi` | `int8_t hal_spi_set_swap_miso_mosi(SPI_ID id, bool swap)` | 交换 MISO/MOSI |

#### 片选控制（软件 CS 模式）

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_spi_select` | `int8_t hal_spi_select(SPI_ID id)` | 拉低 CS（激活），应用 `cs_lead_ns` 时序 |
| `hal_spi_deselect` | `int8_t hal_spi_deselect(SPI_ID id)` | 拉高 CS（非激活），应用 `cs_trail_ns` |
| `hal_spi_cs_set` | `int8_t hal_spi_cs_set(SPI_ID id, uint8_t ss_id)` | `SPI_SS_HARD_MULTI` 模式下选择下次传输的硬件 CS |

#### 主机阻塞式传输

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_spi_master_send` | `int8_t hal_spi_master_send(SPI_ID id, uint8_t *tx_buf, uint32_t tx_len, uint32_t timeout_ms)` | 发送 `tx_len` 字节（MISO 全双工数据丢弃） |
| `hal_spi_master_recv` | `int8_t hal_spi_master_recv(SPI_ID id, uint8_t *rx_buf, uint32_t rx_len, uint8_t dummy_byte, uint32_t timeout_ms)` | 接收 `rx_len` 字节（MOSI 发 `dummy_byte` 提供时钟） |
| `hal_spi_master_transfer` | `int8_t hal_spi_master_transfer(SPI_ID id, SPI_MSG *msg, uint32_t timeout_ms)` | 全双工/半双工通用传输，`tx_len`/`rx_len` 可不等，短侧以 `dummy_byte` 填充 |

#### 主机异步传输

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_spi_master_send_async` | `int8_t hal_spi_master_send_async(SPI_ID id, uint8_t *tx_buf, uint32_t tx_len)` | 异步发送，完成通过 `SPI_TX_CB` |
| `hal_spi_master_recv_async` | `int8_t hal_spi_master_recv_async(SPI_ID id, uint8_t *rx_buf, uint32_t rx_len, uint8_t dummy_byte)` | 异步接收 |
| `hal_spi_master_transfer_async` | `int8_t hal_spi_master_transfer_async(SPI_ID id, SPI_MSG *msg)` | 异步通用传输 |
| `hal_spi_master_abort` | `int8_t hal_spi_master_abort(SPI_ID id)` | 中止异步传输 |

#### 从机监听/收发

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_spi_slave_listen` | `int8_t hal_spi_slave_listen(SPI_ID id, SPI_SLAVE_CB cb, void *arg)` | 启用从机监听，CS 事件通过回调报告 |
| `hal_spi_slave_stop_listen` | `int8_t hal_spi_slave_stop_listen(SPI_ID id)` | 停止监听 |
| `hal_spi_slave_read` | `int32_t hal_spi_slave_read(SPI_ID id, uint8_t *rx_buf, uint32_t max_len, uint32_t timeout_ms)` | 从机阻塞读，返回 CS 拉高前实际接收字节数 |
| `hal_spi_slave_write` | `int32_t hal_spi_slave_write(SPI_ID id, uint8_t *tx_buf, uint32_t len, uint32_t timeout_ms)` | 从机阻塞写，返回实际移出字节数 |
| `hal_spi_slave_set_rx_buffer` | `int8_t hal_spi_slave_set_rx_buffer(SPI_ID id, uint8_t *buf, uint32_t len)` | 从机异步接收缓冲 |
| `hal_spi_slave_set_tx_buffer` | `int8_t hal_spi_slave_set_tx_buffer(SPI_ID id, uint8_t *buf, uint32_t len)` | 从机异步发送缓冲 |

#### 状态/错误/刷新/待处理

| 函数 | 签名 | 返回值 |
| --- | --- | --- |
| `hal_spi_get_status` | `SPI_STATUS hal_spi_get_status(SPI_ID id)` | 状态枚举 |
| `hal_spi_get_error` | `SPI_ERR hal_spi_get_error(SPI_ID id)` | 错误位掩码 |
| `hal_spi_clear_error` | `int8_t hal_spi_clear_error(SPI_ID id)` | `_HAL_OK`/负值 |
| `hal_spi_flush` | `int8_t hal_spi_flush(SPI_ID id)` | 刷新 FIFO |
| `hal_spi_tx_pending` | `int32_t hal_spi_tx_pending(SPI_ID id)` | 待发送字节数；负值错误 |
| `hal_spi_rx_pending` | `int32_t hal_spi_rx_pending(SPI_ID id)` | 可读字节数；负值错误 |

#### 中断处理函数注册

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_spi_set_tx_handler` | `int8_t hal_spi_set_tx_handler(SPI_ID id, SPI_TX_CB cb, void *arg)` | 注册发送回调 |
| `hal_spi_set_rx_handler` | `int8_t hal_spi_set_rx_handler(SPI_ID id, SPI_RX_CB cb, void *arg)` | 注册接收回调 |
| `hal_spi_set_err_handler` | `int8_t hal_spi_set_err_handler(SPI_ID id, SPI_ERR_CB cb, void *arg)` | 注册错误回调 |
| `hal_spi_set_slave_handler` | `int8_t hal_spi_set_slave_handler(SPI_ID id, SPI_SLAVE_CB cb, void *arg)` | 注册从机监听回调 |

## 7. QSPI 模块（qspi/hal_qspi.h）

QSPI 子系统面向 SPI Flash，提供间接/内存映射 XIP/自动轮询三种模式，支持 1/2/4/8 线、SDR/DDR、8/16/24/32 位地址、5 相命令（指令/地址/交替/空周期/数据）、预取/缓存/绕环、轮询匹配（AND/OR/CLR）、DMA 传输。

### 7.1 宏定义

| 宏 | 值 | 说明 |
| --- | --- | --- |
| `QSPI_ID_INVALID` | 0 | 无效 QSPI 编号 |
| `QSPI_ID_MAX` | 4 | QSPI 编号上限 |
| `QSPI_PIN_INVALID` | `GPIO_PIN_INVALID` | 无效引脚 |

### 7.2 类型定义

| 类型 | 基类型 | 说明 |
| --- | --- | --- |
| `QSPI_ID` | `int8_t` | QSPI 实例编号 |
| `QSPI_ERR` | `uint32_t` | 错误标志位掩码 |

### 7.3 枚举

#### QSPI_MODE — 操作模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `QSPI_MODE_INVALID` | -1 | 无效 |
| `QSPI_MODE_INDIRECT` | 0 | 间接模式：每次传输由软件发起 |
| `QSPI_MODE_MEMORY_MAPPED` | 1 | 内存映射 XIP：CPU 直接读映射区域 |
| `QSPI_MODE_STATUS_POLLING` | 2 | 自动轮询状态寄存器直到匹配 |

#### QSPI_LINES — IO 线数

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `QSPI_LINES_INVALID` | -1 | 无效 |
| `QSPI_LINES_1` | 1 | 1 线 |
| `QSPI_LINES_2` | 2 | 2 线 |
| `QSPI_LINES_4` | 4 | 4 线 |
| `QSPI_LINES_8` | 8 | 8 线 |

#### QSPI_CLOCK_MODE — 时钟模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `QSPI_CLOCK_MODE_INVALID` | -1 | 无效 |
| `QSPI_CLOCK_MODE_0` | 0 | CPOL=0, CPHA=0 |
| `QSPI_CLOCK_MODE_1` | 1 | CPOL=0, CPHA=1 |
| `QSPI_CLOCK_MODE_2` | 2 | CPOL=1, CPHA=0 |
| `QSPI_CLOCK_MODE_3` | 3 | CPOL=1, CPHA=1 |

#### QSPI_DDR — 采样模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `QSPI_DDR_INVALID` | -1 | 无效 |
| `QSPI_DDR_SDR` | 0 | 单数据率，单沿采样 |
| `QSPI_DDR_DDR` | 1 | 双数据率，双沿采样 |

#### QSPI_ADDR_WIDTH — 地址宽度

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `QSPI_ADDR_WIDTH_INVALID` | -1 | 无效 |
| `QSPI_ADDR_WIDTH_8BIT` | 8 | 8 位地址 |
| `QSPI_ADDR_WIDTH_16BIT` | 16 | 16 位地址 |
| `QSPI_ADDR_WIDTH_24BIT` | 24 | 24 位地址 |
| `QSPI_ADDR_WIDTH_32BIT` | 32 | 32 位地址 |

#### QSPI_XFER_MODE — 传输模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `QSPI_XFER_MODE_INVALID` | -1 | 无效 |
| `QSPI_XFER_MODE_POLLING` | 0 | 轮询 |
| `QSPI_XFER_MODE_INTERRUPT` | 1 | 中断 |
| `QSPI_XFER_MODE_DMA` | 2 | DMA |

#### QSPI_POLL_MATCH_MODE — 自动轮询匹配模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `QSPI_POLL_MATCH_INVALID` | -1 | 无效 |
| `QSPI_POLL_MATCH_AND` | 0 | `(status & mask) == match` 时匹配 |
| `QSPI_POLL_MATCH_OR` | 1 | `(status & mask) != 0` 时匹配 |
| `QSPI_POLL_MATCH_CLR` | 2 | `(status & mask) == 0` 时匹配 |

#### QSPI_STATUS — 运行状态

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `QSPI_STATUS_INVALID` | -1 | 无效 |
| `QSPI_STATUS_IDLE` | 0 | 空闲 |
| `QSPI_STATUS_BUSY` | 1 | 间接传输中 |
| `QSPI_STATUS_MAPPED` | 2 | 内存映射模式激活 |
| `QSPI_STATUS_POLLING` | 3 | 自动轮询运行中 |
| `QSPI_STATUS_ERROR` | 4 | 错误 |

#### QSPI_EVENT — 中断事件

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `QSPI_EVENT_INVALID` | -1 | 无效 |
| `QSPI_EVENT_CMD_DONE` | 0 | 间接命令完成 |
| `QSPI_EVENT_TX_DONE` | 1 | 发送完成 |
| `QSPI_EVENT_RX_DONE` | 2 | 接收完成 |
| `QSPI_EVENT_FIFO_THRESHOLD` | 3 | FIFO 达到水位 |
| `QSPI_EVENT_POLL_MATCH` | 4 | 自动轮询匹配 |
| `QSPI_EVENT_POLL_TIMEOUT` | 5 | 轮询超时 |
| `QSPI_EVENT_ERROR` | 6 | 错误 |

### 7.4 错误标志宏（位掩码）

| 宏 | 位 | 说明 |
| --- | --- | --- |
| `QSPI_ERR_NONE` | 0 | 无错误 |
| `QSPI_ERR_TIMEOUT` | bit 0 | 超时 |
| `QSPI_ERR_OVERRUN` | bit 1 | 溢出 |
| `QSPI_ERR_UNDERRUN` | bit 2 | 下溢 |
| `QSPI_ERR_FIFO_OVF` | bit 3 | FIFO 溢出 |
| `QSPI_ERR_DMA` | bit 4 | DMA 错误 |
| `QSPI_ERR_ADDR_INVALID` | bit 5 | 地址超出映射区域 |
| `QSPI_ERR_MODE_FAULT` | bit 6 | 非法模式切换 |
| `QSPI_ERR_NOT_READY` | bit 7 | Flash 忙，命令被拒 |
| `QSPI_ERR_CMD_TIMEOUT` | bit 8 | 间接命令超时 |
| `QSPI_ERR_PREFETCH` | bit 9 | 预取错误 |
| `QSPI_ERR_BUSY` | bit 10 | 外设忙 |

### 7.5 结构体

#### QSPI_PIN_CFG — QSPI 引脚配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `sck_pin` | `GPIO_PIN` | SCK 引脚 |
| `cs_pin` | `GPIO_PIN` | CS 引脚 |
| `io0_pin` | `GPIO_PIN` | 1 线模式下为 MOSI |
| `io1_pin` | `GPIO_PIN` | 1 线模式下为 MISO；不用填 `QSPI_PIN_INVALID` |
| `io2_pin` | `GPIO_PIN` | 1/2 线下为 WP；不用填 `QSPI_PIN_INVALID` |
| `io3_pin` | `GPIO_PIN` | 1/2 线下为 HOLD；不用填 `QSPI_PIN_INVALID` |
| `io4_pin` ~ `io7_pin` | `GPIO_PIN` | 仅 8 线模式使用 |
| `dqs_pin` | `GPIO_PIN` | DDR 数据选通；不用填 `QSPI_PIN_INVALID` |
| `sck_invert` | `bool` | 翻转 SCK 极性 |

#### QSPI_TIMING — QSPI 时序参数

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `clock_hz` | `uint32_t` | SDR 实际 SCK 频率 |
| `ddr_clock_hz` | `uint32_t` | DDR 实际 SCK 频率（每沿） |
| `cs_lead_ns` | `uint32_t` | 首个 SCK 前沿前 CS 建立时间 |
| `cs_trail_ns` | `uint32_t` | 末个 SCK 后沿后 CS 保持时间 |
| `cs_inactive_ns` | `uint32_t` | CS 非激活最小间隔 |
| `sample_delay_ns` | `uint32_t` | 额外采样延迟 |
| `enable_sample_delay` | `bool` | 启用采样延迟 |
| `enable_ddr_hold` | `bool` | DDR 模式延长数据保持时间 |

#### QSPI_CMD — 5 相命令描述符

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `instruction` | `uint8_t` | 命令操作码 |
| `inst_lines` | `QSPI_LINES` | 指令相线数 |
| `address` | `uint32_t` | 地址值，0 表示无地址相 |
| `addr_width` | `QSPI_ADDR_WIDTH` | 地址宽度 8/16/24/32 位 |
| `addr_lines` | `QSPI_LINES` | 地址相线数 |
| `alt` | `uint32_t` | 交替/模式字节，右对齐 |
| `alt_len` | `uint8_t` | 交替相长度，0 表示无交替相；1~4 |
| `alt_lines` | `QSPI_LINES` | 交替相线数 |
| `dummy_cycles` | `uint8_t` | 空周期数（SCK 周期数，非字节），0 表示无空周期 |
| `tx_buf` | `const uint8_t *` | 写命令数据缓冲，读命令填 `NULL` |
| `rx_buf` | `uint8_t *` | 读命令数据缓冲，写命令填 `NULL` |
| `data_len` | `uint32_t` | 数据相长度（字节） |
| `data_lines` | `QSPI_LINES` | 数据相线数 |
| `keep_cs_active` | `bool` | 传输结束保持 CS（链式） |

> **说明**：长度为 0 的相位被跳过。`tx_buf` 与 `rx_buf` 只能设其一。

#### QSPI_MEM_MAP — 内存映射（XIP）配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `read_cmd` | `QSPI_CMD` | CPU 读命令模板 |
| `write_cmd` | `QSPI_CMD` | CPU 写命令模板 |
| `mem_base_addr` | `uint32_t` | MCU 地址空间映射基址 |
| `mem_size` | `uint32_t` | 映射窗口大小（字节） |
| `timeout_ms` | `uint32_t` | 内存映射访问超时 |
| `enable_prefetch` | `bool` | 启用预取缓冲 |
| `enable_wrap` | `bool` | 启用绕环 |
| `wrap_size` | `uint8_t` | 绕环大小 8/16/32/64 字节，0 = 不绕环 |

#### QSPI_POLL — 自动轮询配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `poll_cmd` | `QSPI_CMD` | 读取状态寄存器的命令 |
| `interval_us` | `uint32_t` | 轮询间隔，0 = 硬件默认 |
| `timeout_ms` | `uint32_t` | 总轮询超时 |
| `mask` | `uint8_t` | 参与比较的位 |
| `match` | `uint8_t` | 屏蔽后的期望值 |
| `match_mode` | `QSPI_POLL_MATCH_MODE` | 匹配模式 |

#### QSPI_CFG — QSPI 配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `mode` | `QSPI_MODE` | 操作模式 |
| `lines` | `QSPI_LINES` | 默认 IO 宽度 |
| `clock_mode` | `QSPI_CLOCK_MODE` | 时钟模式 |
| `ddr` | `QSPI_DDR` | SDR/DDR |
| `clock_hz` | `uint32_t` | 实际 SCK，0 = 模式硬件默认 |
| `pins` | `QSPI_PIN_CFG` | 引脚配置 |
| `timing` | `QSPI_TIMING` | 时序配置 |
| `xfer_mode` | `QSPI_XFER_MODE` | 间接传输方式 |
| `fifo_threshold` | `uint32_t` | FIFO 水位 |
| `enable_prefetch` | `bool` | 启用预取 |
| `enable_cache` | `bool` | 启用 QSPI 缓存 |
| `wrap_size` | `uint8_t` | 绕环大小，0 = 不绕环；否则 8/16/32/64 |

### 7.6 回调函数类型

| 类型 | 签名 | 说明 |
| --- | --- | --- |
| `QSPI_CB` | `void (*)(QSPI_ID id, QSPI_EVENT event, QSPI_ERR err, void *arg)` | 通用事件回调 |
| `QSPI_POLL_CB` | `void (*)(QSPI_ID id, QSPI_EVENT event, uint8_t status, void *arg)` | 轮询回调，`status` 为匹配时读到的状态值 |

### 7.7 API 函数

#### 初始化/关闭/配置

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_qspi_init` | `int8_t hal_qspi_init(QSPI_ID id, QSPI_CFG *config)` | 初始化 QSPI 实例 |
| `hal_qspi_close` | `int8_t hal_qspi_close(QSPI_ID id)` | 关闭 QSPI 实例 |
| `hal_qspi_get_config` | `int8_t hal_qspi_get_config(QSPI_ID id, QSPI_CFG *config)` | 读取当前配置 |

#### 属性设置/读取

| 函数 | 关键参数 | 返回值 |
| --- | --- | --- |
| `hal_qspi_set_mode` / `hal_qspi_get_mode` | `mode`: `QSPI_MODE` | `_HAL_OK`/负值 |
| `hal_qspi_set_lines` / `hal_qspi_get_lines` | `lines`: `QSPI_LINES` | 同上 |
| `hal_qspi_set_clock_mode` / `hal_qspi_get_clock_mode` | `clock_mode`: `QSPI_CLOCK_MODE` | 同上 |
| `hal_qspi_set_ddr` / `hal_qspi_get_ddr` | `ddr`: `QSPI_DDR` | 同上 |
| `hal_qspi_set_clock_hz` / `hal_qspi_get_clock_hz` | `clock_hz`: `uint32_t` | 同上 |
| `hal_qspi_set_timing` / `hal_qspi_get_timing` | `timing`: `QSPI_TIMING *` | 同上 |
| `hal_qspi_set_xfer_mode` / `hal_qspi_get_xfer_mode` | `xfer_mode`: `QSPI_XFER_MODE` | 同上 |
| `hal_qspi_set_fifo_threshold` / `hal_qspi_get_fifo_threshold` | `threshold`: `uint32_t` | 同上 |
| `hal_qspi_set_prefetch` / `hal_qspi_get_prefetch` | `enable`: `bool` | 同上 |
| `hal_qspi_set_cache` / `hal_qspi_get_cache` | `enable`: `bool` | 同上 |
| `hal_qspi_set_wrap` / `hal_qspi_get_wrap` | `wrap_size`: `uint8_t` | 同上 |

#### 引脚重映射/极性

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_qspi_set_pins` | `int8_t hal_qspi_set_pins(QSPI_ID id, QSPI_PIN_CFG *pins)` | 设置全部引脚 |
| `hal_qspi_set_cs_pin` | `int8_t hal_qspi_set_cs_pin(QSPI_ID id, GPIO_PIN cs_pin)` | 设置 CS 引脚 |
| `hal_qspi_set_sck_invert` | `int8_t hal_qspi_set_sck_invert(QSPI_ID id, bool invert)` | 翻转 SCK 极性 |

#### 间接传输（QSPI_MODE_INDIRECT）

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_qspi_send_cmd` | `int8_t hal_qspi_send_cmd(QSPI_ID id, QSPI_CMD *cmd, uint32_t timeout_ms)` | 发起一条 5 相命令，阻塞至完成或超时 |
| `hal_qspi_send_cmd_async` | `int8_t hal_qspi_send_cmd_async(QSPI_ID id, QSPI_CMD *cmd)` | 异步发起命令，完成通过 `QSPI_CB` |
| `hal_qspi_abort` | `int8_t hal_qspi_abort(QSPI_ID id)` | 中止进行中的间接传输 |
| `hal_qspi_read` | `int8_t hal_qspi_read(QSPI_ID id, uint8_t opcode, QSPI_LINES lines, uint32_t addr, QSPI_ADDR_WIDTH addr_width, uint8_t dummy_cycles, uint8_t *buf, uint32_t len, uint32_t timeout_ms)` | 便捷读包装 |
| `hal_qspi_write` | `int8_t hal_qspi_write(QSPI_ID id, uint8_t opcode, QSPI_LINES lines, uint32_t addr, QSPI_ADDR_WIDTH addr_width, const uint8_t *buf, uint32_t len, uint32_t timeout_ms)` | 便捷写包装 |
| `hal_qspi_read_async` | `int8_t hal_qspi_read_async(QSPI_ID id, uint8_t opcode, QSPI_LINES lines, uint32_t addr, QSPI_ADDR_WIDTH addr_width, uint8_t dummy_cycles, uint8_t *buf, uint32_t len)` | 异步便捷读 |
| `hal_qspi_write_async` | `int8_t hal_qspi_write_async(QSPI_ID id, uint8_t opcode, QSPI_LINES lines, uint32_t addr, QSPI_ADDR_WIDTH addr_width, const uint8_t *buf, uint32_t len)` | 异步便捷写 |

#### 内存映射模式（XIP）

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_qspi_enable_memory_mapped` | `int8_t hal_qspi_enable_memory_mapped(QSPI_ID id, QSPI_MEM_MAP *mem)` | 进入内存映射模式，控制器以 `read_cmd`/`write_cmd` 模板服务 CPU 访问。成功后间接传输被拒绝 |
| `hal_qspi_disable_memory_mapped` | `int8_t hal_qspi_disable_memory_mapped(QSPI_ID id)` | 退出内存映射模式 |
| `hal_qspi_is_memory_mapped` | `bool hal_qspi_is_memory_mapped(QSPI_ID id)` | 查询是否处于内存映射模式 |

#### 自动轮询（状态寄存器）

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_qspi_start_polling` | `int8_t hal_qspi_start_polling(QSPI_ID id, QSPI_POLL *poll, QSPI_POLL_CB cb, void *arg)` | 启动自动轮询，匹配或超时时调用 `QSPI_POLL_CB` |
| `hal_qspi_stop_polling` | `int8_t hal_qspi_stop_polling(QSPI_ID id)` | 停止轮询 |
| `hal_qspi_read_status` | `int8_t hal_qspi_read_status(QSPI_ID id, uint8_t opcode, QSPI_LINES lines, uint8_t *status, uint32_t timeout_ms)` | 一次性阻塞读状态寄存器（无自动轮询硬件时用于忙等待） |

#### 状态/错误/刷新/待处理

| 函数 | 签名 | 返回值 |
| --- | --- | --- |
| `hal_qspi_get_status` | `QSPI_STATUS hal_qspi_get_status(QSPI_ID id)` | 状态枚举 |
| `hal_qspi_get_error` | `QSPI_ERR hal_qspi_get_error(QSPI_ID id)` | 错误位掩码 |
| `hal_qspi_clear_error` | `int8_t hal_qspi_clear_error(QSPI_ID id)` | `_HAL_OK`/负值 |
| `hal_qspi_flush` | `int8_t hal_qspi_flush(QSPI_ID id)` | 刷新 FIFO |
| `hal_qspi_tx_pending` | `int32_t hal_qspi_tx_pending(QSPI_ID id)` | 待发送字节数；负值错误 |
| `hal_qspi_rx_pending` | `int32_t hal_qspi_rx_pending(QSPI_ID id)` | 可读字节数；负值错误 |

#### 中断处理函数注册

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_qspi_set_handler` | `int8_t hal_qspi_set_handler(QSPI_ID id, QSPI_CB cb, void *arg)` | 注册通用事件回调 |
| `hal_qspi_set_poll_handler` | `int8_t hal_qspi_set_poll_handler(QSPI_ID id, QSPI_POLL_CB cb, void *arg)` | 注册轮询回调 |

---

## 8. Timer 模块（timer/hal_timer.h）

Timer 子系统提供时基（上/下/中心对齐 1-3）、预分频/周期/重复计数器、内部/外部 ETR/级联/编码器时钟、最多 6 个捕获比较通道 + 3 路互补输出（CH1N~CH3N）、输出比较（11 种模式）、PWM（频率/千分比占空比/微秒与纳秒脉宽）、输入捕获（边沿/预分频/滤波/直连/交叉/TRC）、死区 + 双断路输入 + BDTR 高级控制、正交编码器接口（x2/x4 + 索引）、单脉冲模式、主从级联 + TRGO/触发选择。

### 8.1 宏定义

| 宏 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_ID_INVALID` | 0 | 无效 Timer 编号 |
| `TIMER_ID_MAX` | 16 | Timer 编号上限 |
| `TIMER_PIN_INVALID` | `GPIO_PIN_INVALID` | 无效引脚 |

#### 通道索引宏

| 宏 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_CH_INVALID` | -1 | 无效通道索引哨兵值 |
| `TIMER_CHN_INVALID` | -1 | 无效互补通道索引哨兵值 |
| `TIMER_CH_MAX` | 6 | 主捕获比较通道最大数量（用于数组定长） |
| `TIMER_CHN_MAX` | 3 | 互补输出通道最大数量（用于数组定长） |

> 通道索引为 `TIMER_CH_IDX`（`int8_t`）类型的 0 起始整型变量。个别通道宏（`TIMER_CH1`~`TIMER_CH6`、`TIMER_CHN1`~`TIMER_CHN3`）已移除——直接传入通道编号即可（如 `0`、`1`、`2`）。并非所有 MCU 都具有相同数量的通道或相同的索引方式；适配层负责将索引映射到硬件特定的通道标识，请求的通道不存在时返回 `_HAL_ERR_NOT_SUPPORTED`。

### 8.2 类型定义

| 类型 | 基类型 | 说明 |
| --- | --- | --- |
| `TIMER_ID` | `int8_t` | Timer 实例编号 |
| `TIMER_CH_IDX` | `int8_t` | 通道索引（0 起始整型）。主通道：0 .. `TIMER_CH_MAX`-1；互补通道：0 .. `TIMER_CHN_MAX`-1。适配层按 MCU 校验范围 |
| `TIMER_ERR` | `uint32_t` | 错误标志位掩码 |
| `TIMER_CLK_DIV` | `uint16_t` | 时钟分频因子（DTS）。整型变量，存放实际分频值（如 1、2、4、8、16）；`TIMER_CLK_DIV_INVALID`（0）= 无效。并非所有 MCU 都限于 2 的幂次分频，因此采用 typedef 而非枚举——适配层会根据硬件能力校验请求值，无法实现时返回 `_HAL_ERR_NOT_SUPPORTED` |
| `TIMER_ETR_PSC` | `uint16_t` | ETR 预分频因子。语义同 `TIMER_CLK_DIV`：整型变量（1、2、4、8、16……）；`TIMER_ETR_PSC_INVALID`（0）= 无效；允许任意值，受硬件能力限制 |
| `TIMER_IC_PSC` | `uint16_t` | 输入捕获预分频因子。语义同 `TIMER_CLK_DIV`：整型变量（1、2、4、8、16……）；`TIMER_IC_PSC_INVALID`（0）= 无效；允许任意值，受硬件能力限制 |

### 8.3 枚举

#### TIMER_DIR — 计数方向

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_DIR_INVALID` | -1 | 无效 |
| `TIMER_DIR_UP` | 0 | 向上计数 |
| `TIMER_DIR_DOWN` | 1 | 向下计数 |
| `TIMER_DIR_CENTER_ALIGN1` | 2 | 中心对齐 1：OCxREF 在计数器 < CCR 时高（CH1/CH3） |
| `TIMER_DIR_CENTER_ALIGN2` | 3 | 中心对齐 2：OCxREF 在计数器 < CCR 时高（CH2/CH4） |
| `TIMER_DIR_CENTER_ALIGN3` | 4 | 中心对齐 3：OCxREF 在计数器 < CCR 时高（所有 CH） |

#### TIMER_CLK_SRC — 时钟源

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_CLK_SRC_INVALID` | -1 | 无效 |
| `TIMER_CLK_SRC_INTERNAL` | 0 | 内部时钟（APB/AHB 总线） |
| `TIMER_CLK_SRC_ETR` | 1 | 外部触发输入（ETR 引脚） |
| `TIMER_CLK_SRC_ITR` | 2 | 来自其他定时器的内部触发 |
| `TIMER_CLK_SRC_ENCODER` | 3 | 编码器模式（TI1/TI2 正交） |
| `TIMER_CLK_SRC_TI1F_ED` | 4 | TI1 滤波边沿，用作外部时钟 |

#### TIMER_ETR_POL — ETR 极性

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_ETR_POL_INVALID` | -1 | 无效 |
| `TIMER_ETR_POL_NON_INVERTED` | 0 | 不反相 |
| `TIMER_ETR_POL_INVERTED` | 1 | 反相 |

#### TIMER_CH_ROLE — 通道角色

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_CH_ROLE_INVALID` | -1 | 无效 |
| `TIMER_CH_ROLE_NONE` | 0 | 通道未用 |
| `TIMER_CH_ROLE_OC` | 1 | 输出比较 |
| `TIMER_CH_ROLE_PWM` | 2 | PWM 输出 |
| `TIMER_CH_ROLE_PWM_COMPLEMENTARY` | 3 | 带互补输出的 PWM |
| `TIMER_CH_ROLE_INPUT_CAPTURE` | 4 | 输入捕获 |
| `TIMER_CH_ROLE_ONE_PULSE` | 5 | 单脉冲模式输出 |
| `TIMER_CH_ROLE_ENCODER_TI` | 6 | 编码器接口使用的 TIx 输入 |

#### TIMER_OC_MODE — 输出比较模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_OC_MODE_INVALID` | -1 | 无效 |
| `TIMER_OC_FROZEN` | 0 | 匹配时 OCxREF 不变 |
| `TIMER_OC_SET_ACTIVE_ON_MATCH` | 1 | 匹配时 OCxREF 置高 |
| `TIMER_OC_SET_INACTIVE_ON_MATCH` | 2 | 匹配时 OCxREF 置低 |
| `TIMER_OC_TOGGLE` | 3 | 匹配时 OCxREF 翻转 |
| `TIMER_OC_FORCE_ACTIVE` | 4 | 强制 OCxREF 置高（手动） |
| `TIMER_OC_FORCE_INACTIVE` | 5 | 强制 OCxREF 置低（手动） |
| `TIMER_OC_PWM1` | 6 | PWM 模式 1：计数器 < CCR 时高 |
| `TIMER_OC_PWM2` | 7 | PWM 模式 2：计数器 < CCR 时低 |
| `TIMER_OC_RETTRIGGERABLE_OCM` | 8 | 可重触发 OC 模式（STM32 G4+） |
| `TIMER_OC_COMBINED_PWM` | 9 | 与配对通道组合 PWM |
| `TIMER_OC_ASYMMETRIC_PWM` | 10 | 非对称 PWM（中心对齐） |

#### TIMER_IC_EDGE — 输入捕获边沿

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_IC_EDGE_INVALID` | -1 | 无效 |
| `TIMER_IC_EDGE_RISING` | 0 | 上升沿 |
| `TIMER_IC_EDGE_FALLING` | 1 | 下降沿 |
| `TIMER_IC_EDGE_BOTH` | 2 | 双沿 |

#### TIMER_IC_SEL — 输入捕获 TI 选择

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_IC_SEL_INVALID` | -1 | 无效 |
| `TIMER_IC_SEL_DIRECT` | 0 | 直连：ICx ← 同通道 TIxFP |
| `TIMER_IC_SEL_INDIRECT` | 1 | 交叉：ICx ← 对通道 TIxFP |
| `TIMER_IC_SEL_TRC` | 2 | ICx ← TRC 内部信号 |

#### TIMER_CH_POL — 通道极性

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_CH_POL_INVALID` | -1 | 无效 |
| `TIMER_CH_POL_HIGH` | 0 | 高电平有效 |
| `TIMER_CH_POL_LOW` | 1 | 低电平有效 |

#### TIMER_IDLE — 通道空闲状态

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_IDLE_INVALID` | -1 | 无效 |
| `TIMER_IDLE_LOW` | 0 | 空闲低 |
| `TIMER_IDLE_HIGH` | 1 | 空闲高 |

#### TIMER_ENCODER_MODE — 编码器模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_ENCODER_INVALID` | -1 | 无效 |
| `TIMER_ENCODER_DISABLE` | 0 | 禁用 |
| `TIMER_ENCODER_X2_TI1` | 1 | x2 计数，TI1 边沿计数，方向来自 TI2 |
| `TIMER_ENCODER_X2_TI2` | 2 | x2 计数，TI2 边沿计数，方向来自 TI1 |
| `TIMER_ENCODER_X4` | 3 | x4 计数，TI1 和 TI2 均计数 |

#### TIMER_ENC_POL — 编码器极性

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_ENC_POL_INVALID` | -1 | 无效 |
| `TIMER_ENC_POL_NON_INVERTED` | 0 | 不反相 |
| `TIMER_ENC_POL_INVERTED` | 1 | 反相 |

#### TIMER_ONE_PULSE_MODE — 单脉冲模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_ONE_PULSE_INVALID` | -1 | 无效 |
| `TIMER_ONE_PULSE_DISABLE` | 0 | 禁用 |
| `TIMER_ONE_PULSE_RETRIGGERABLE` | 1 | 可重触发 |
| `TIMER_ONE_PULSE_NON_RETRIGGERABLE` | 2 | 不可重触发 |

#### TIMER_MS_MODE — 主从模式

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_MS_INVALID` | -1 | 无效 |
| `TIMER_MS_DISABLE` | 0 | 禁用 |
| `TIMER_MS_MASTER` | 1 | 主机 |
| `TIMER_MS_SLAVE` | 2 | 从机 |

#### TIMER_TRGO_SRC — TRGO（主机输出触发）源

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_TRGO_INVALID` | -1 | 无效 |
| `TIMER_TRGO_NONE` | 0 | 无 |
| `TIMER_TRGO_RESET` | 1 | 复位 |
| `TIMER_TRGO_ENABLE` | 2 | 使能 |
| `TIMER_TRGO_UPDATE` | 3 | 更新 |
| `TIMER_TRGO_OC1` ~ `TIMER_TRGO_OC6` | 4 ~ 9 | OC1~OC6 比较事件 |

#### TIMER_TS_SRC — 触发选择（从机输入触发源）

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_TS_INVALID` | -1 | 无效 |
| `TIMER_TS_ITR0` ~ `TIMER_TS_ITR3` | 0 ~ 3 | 内部级联，来自其他定时器 |
| `TIMER_TS_TI1F_ED` | 4 | TI1 滤波，双沿 |
| `TIMER_TS_TI1FP1` | 5 | TI1 滤波，极性感知 |
| `TIMER_TS_TI2FP2` | 6 | TI2 滤波，极性感知 |
| `TIMER_TS_ETRF` | 7 | ETR 滤波 |

#### TIMER_SLAVE_MODE — 从机模式（从机对触发的响应）

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_SLAVE_INVALID` | -1 | 无效 |
| `TIMER_SLAVE_DISABLE` | 0 | 禁用 |
| `TIMER_SLAVE_RESET` | 1 | 触发时复位计数器 |
| `TIMER_SLAVE_GATED` | 2 | 触发高电平时才计数 |
| `TIMER_SLAVE_TRIGGER` | 3 | 触发时启动 |
| `TIMER_SLAVE_EXTERNAL_CLOCK1` | 4 | 外部时钟模式 1 |

#### TIMER_AR_PRELOAD — 自动重装预装载

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_AR_PRELOAD_INVALID` | -1 | 无效 |
| `TIMER_AR_PRELOAD_DISABLE` | 0 | 禁用 |
| `TIMER_AR_PRELOAD_ENABLE` | 1 | 使能 |

#### TIMER_BREAK_POL — 断路器极性

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_BREAK_POL_INVALID` | -1 | 无效 |
| `TIMER_BREAK_POL_LOW` | 0 | 低电平有效 |
| `TIMER_BREAK_POL_HIGH` | 1 | 高电平有效 |

#### TIMER_STATUS — 运行状态

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_STATUS_INVALID` | -1 | 无效 |
| `TIMER_STATUS_IDLE` | 0 | 空闲 |
| `TIMER_STATUS_RUNNING` | 1 | 运行中 |
| `TIMER_STATUS_PAUSED` | 2 | 暂停 |
| `TIMER_STATUS_ERROR` | 3 | 错误 |

#### TIMER_EVENT — 中断事件

| 枚举值 | 值 | 说明 |
| --- | --- | --- |
| `TIMER_EVENT_INVALID` | -1 | 无效 |
| `TIMER_EVENT_UPDATE` | 0 | 计数器溢出/下溢/周期结束 |
| `TIMER_EVENT_CC1` ~ `TIMER_EVENT_CC6` | 1 ~ 6 | CH1~CH6 捕获/比较事件 |
| `TIMER_EVENT_TRIGGER` | 7 | 检测到触发输入 |
| `TIMER_EVENT_BREAK` | 8 | 断路器输入触发 |
| `TIMER_EVENT_BREAK2` | 9 | 第二断路器 |
| `TIMER_EVENT_COM` | 10 | 换相事件（互补切换） |
| `TIMER_EVENT_ENC_INDEX` | 11 | 编码器索引检测 |
| `TIMER_EVENT_ERROR` | 12 | 错误 |

### 8.4 错误标志宏（位掩码）

| 宏 | 位 | 说明 |
| --- | --- | --- |
| `TIMER_ERR_NONE` | 0 | 无错误 |
| `TIMER_ERR_OVERFLOW` | bit 0 | 计数器溢出（上计） |
| `TIMER_ERR_UNDERFLOW` | bit 1 | 计数器下溢（下计） |
| `TIMER_ERR_IC_OVERRUN` | bit 2 | 捕获前未读取导致 overrun |
| `TIMER_ERR_OC_BD_FAIL` | bit 3 | BDTR/输出保护故障 |
| `TIMER_ERR_ENC_INDEX_LOST` | bit 4 | 编码器索引丢失 |
| `TIMER_ERR_CLOCK_FAIL` | bit 5 | 外部时钟/ETR 失败 |
| `TIMER_ERR_DMA` | bit 6 | DMA 错误 |
| `TIMER_ERR_BUSY` | bit 7 | 外设忙 |
| `TIMER_ERR_INVALID_STATE` | bit 8 | 状态无效 |
| `TIMER_ERR_TIMEOUT` | bit 9 | 超时 |

### 8.5 结构体

#### TIMER_CH_CFG — 通道配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `role` | `TIMER_CH_ROLE` | 通道角色 |
| `oc_mode` | `TIMER_OC_MODE` | 输出模式（OC/PWM/单脉冲） |
| `ic_edge` | `TIMER_IC_EDGE` | 输入捕获边沿 |
| `ic_psc` | `TIMER_IC_PSC` | 输入捕获预分频（分频因子，0 = 无效） |
| `ic_sel` | `TIMER_IC_SEL` | 输入捕获 TI 选择 |
| `ic_filter` | `uint8_t` | 滤波长度 0..15，0 = 不滤波 |
| `pol` | `TIMER_CH_POL` | 输出极性 |
| `pol_n` | `TIMER_CH_POL` | 互补输出极性 |
| `idle_state` | `TIMER_IDLE` | 停止时输出空闲电平 |
| `idle_state_n` | `TIMER_IDLE` | 互补输出空闲电平 |
| `enable_cc_preload` | `bool` | CCR 预装载（影子） |
| `enable_fast_mode` | `bool` | 快速输出比较模式 |
| `enable_complementary` | `bool` | 同时驱动 CHxN 引脚 |

#### TIMER_BDTR_CFG — 断路器/死区/高级控制块（BDTR）

> 仅高级定时器适用；基本/通用定时器忽略这些字段，对应 set/get API 返回 `_HAL_ERR_NOT_SUPPORTED`。

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `enable_dead_time` | `bool` | 启用死区 |
| `dead_time_ns` | `uint16_t` | 实际死区时间（ns，非 DTG 原始位） |
| `enable_brk` | `bool` | 启用断路器 1 |
| `brk_pol` | `TIMER_BREAK_POL` | 断路器 1 极性 |
| `brk_filter` | `uint8_t` | 断路器 1 滤波长度 0..15 |
| `enable_brk2` | `bool` | 启用断路器 2 |
| `brk2_pol` | `TIMER_BREAK_POL` | 断路器 2 极性 |
| `brk2_filter` | `uint8_t` | 断路器 2 滤波长度 |
| `automatic_output_enable` | `bool` | AOE：断路器清除后自动重新使能输出 |
| `lock_config` | `bool` | LOCK 位冻结 BDTR |
| `off_state_run` | `TIMER_IDLE` | OSSR：定时器未运行时空闲电平 |
| `off_state_idle` | `TIMER_IDLE` | OSSI：MOE 清除时空闲电平 |

#### TIMER_ENCODER_CFG — 编码器接口配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `mode` | `TIMER_ENCODER_MODE` | 编码器模式 |
| `ti1_pol` / `ti2_pol` | `TIMER_ENC_POL` | TI1/TI2 极性 |
| `ic_filter` | `uint8_t` | 滤波长度 0..15 |
| `enable_index` | `bool` | 启用索引输入（部分 MCU） |
| `index_value` | `int32_t` | 索引期望位置，0 = 不用 |

#### TIMER_MS_CFG — 主从配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `ms_mode` | `TIMER_MS_MODE` | 主从模式 |
| `trgo_src` | `TIMER_TRGO_SRC` | 主机时：触发输出源 |
| `ts_src` | `TIMER_TS_SRC` | 从机时：触发输入源 |
| `slave_mode` | `TIMER_SLAVE_MODE` | 从机时：对触发的响应方式 |

#### TIMER_TIMING_CFG — 时基配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `clock_hz` | `uint32_t` | 实际定时器输入时钟，0 = 硬件默认 |
| `prescaler` | `uint32_t` | PSC，计数时钟 = 输入 / (PSC + 1) |
| `period` | `uint32_t` | ARR（自动重装），计数器在此回绕 |
| `dir` | `TIMER_DIR` | 计数方向 |
| `clk_src` | `TIMER_CLK_SRC` | 时钟源 |
| `clk_div` | `TIMER_CLK_DIV` | DTS 分频因子，用于死区与滤波时钟（0 = 无效） |
| `repetition_counter` | `uint8_t` | RC 寄存器，0 = 每周期更新 |
| `auto_reload_preload` | `bool` | ARPE：ARR 预装载（影子寄存器） |
| `etr_pol` | `TIMER_ETR_POL` | ETR 极性（`clk_src==ETR` 时用） |
| `etr_psc` | `TIMER_ETR_PSC` | ETR 预分频因子（0 = 无效） |
| `etr_filter` | `uint8_t` | ETR 滤波 |

#### TIMER_CFG — Timer 总配置

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `timing` | `TIMER_TIMING_CFG` | 时基配置 |
| `etr_pin` / `brk_pin` / `brk2_pin` | `GPIO_PIN` | ETR/断路器引脚，不用填 `TIMER_PIN_INVALID` |
| `ch_pins[TIMER_CH_MAX]` | `GPIO_PIN[]` | CH1~CH6 主输出引脚 |
| `chn_pins[TIMER_CHN_MAX]` | `GPIO_PIN[]` | CH1N~CH3N 互补输出引脚 |
| `channels[TIMER_CH_MAX]` | `TIMER_CH_CFG[]` | 各通道配置 |
| `bdtr` | `TIMER_BDTR_CFG` | 断路器/死区/高级控制（仅高级定时器） |
| `encoder` | `TIMER_ENCODER_CFG` | 编码器接口配置 |
| `master_slave` | `TIMER_MS_CFG` | 主从/级联配置 |
| `one_pulse_mode` | `TIMER_ONE_PULSE_MODE` | 单脉冲模式 |
| `enable_update_irq` | `bool` | 初始更新中断使能 |
| `enable_cc_irq` | `bool` | 初始捕获比较中断使能 |
| `enable_trigger_irq` | `bool` | 初始触发中断使能 |
| `enable_break_irq` | `bool` | 初始断路器中断使能 |
| `enable_com_irq` | `bool` | 初始换相中断使能 |

### 8.6 回调函数类型

| 类型 | 签名 | 说明 |
| --- | --- | --- |
| `TIMER_UPDATE_CB` | `void (*)(TIMER_ID id, TIMER_EVENT event, void *arg)` | 更新事件回调 |
| `TIMER_CC_CB` | `void (*)(TIMER_ID id, TIMER_CH_IDX ch, TIMER_EVENT event, uint32_t capture, void *arg)` | 捕获/比较回调，`ch` 为通道索引，`capture` 为捕获值 |
| `TIMER_TRIGGER_CB` | `void (*)(TIMER_ID id, TIMER_EVENT event, void *arg)` | 触发事件回调 |
| `TIMER_BREAK_CB` | `void (*)(TIMER_ID id, TIMER_EVENT event, void *arg)` | 断路器事件回调 |
| `TIMER_COM_CB` | `void (*)(TIMER_ID id, TIMER_EVENT event, void *arg)` | 换相事件回调 |
| `TIMER_ERR_CB` | `void (*)(TIMER_ID id, TIMER_ERR err, void *arg)` | 错误回调 |
| `TIMER_ENC_CB` | `void (*)(TIMER_ID id, int32_t count, int8_t index_state, void *arg)` | 编码器回调，`count` 为当前位置，`index_state` 为索引状态 |

### 8.7 API 函数

#### 初始化/关闭/配置

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_timer_init` | `int8_t hal_timer_init(TIMER_ID id, TIMER_CFG *config)` | 按 `config` 初始化定时器 |
| `hal_timer_close` | `int8_t hal_timer_close(TIMER_ID id)` | 关闭定时器 |
| `hal_timer_get_config` | `int8_t hal_timer_get_config(TIMER_ID id, TIMER_CFG *config)` | 读取当前配置 |

#### 时基属性设置/读取

| 函数 | 关键参数 | 返回值 |
| --- | --- | --- |
| `hal_timer_set_dir` / `hal_timer_get_dir` | `dir`: `TIMER_DIR` | `_HAL_OK`/负值 |
| `hal_timer_set_prescaler` / `hal_timer_get_prescaler` | `prescaler`: `uint32_t` | 同上 |
| `hal_timer_set_period` / `hal_timer_get_period` | `period`: `uint32_t` | 同上 |
| `hal_timer_set_clock_src` / `hal_timer_get_clock_src` | `src`: `TIMER_CLK_SRC` | 同上 |
| `hal_timer_set_clock_div` / `hal_timer_get_clock_div` | `div`: `TIMER_CLK_DIV` | 同上 |
| `hal_timer_set_clock_hz` / `hal_timer_get_clock_hz` | `clock_hz`: `uint32_t` | 同上 |
| `hal_timer_set_repetition_counter` / `hal_timer_get_repetition_counter` | `rc`: `uint8_t` | 同上 |
| `hal_timer_set_auto_reload_preload` / `hal_timer_get_auto_reload_preload` | `arpe`: `TIMER_AR_PRELOAD` | 同上 |
| `hal_timer_set_etr` / `hal_timer_get_etr` | `pol`: `TIMER_ETR_POL`；`psc`: `TIMER_ETR_PSC`；`filter`: `uint8_t` | 同上 |
| `hal_timer_set_one_pulse_mode` / `hal_timer_get_one_pulse_mode` | `mode`: `TIMER_ONE_PULSE_MODE` | 同上 |

#### 计数器控制

| 函数 | 签名 | 返回值 |
| --- | --- | --- |
| `hal_timer_start` | `int8_t hal_timer_start(TIMER_ID id)` | 启动定时器；`_HAL_OK`/负值 |
| `hal_timer_stop` | `int8_t hal_timer_stop(TIMER_ID id)` | 停止定时器；同上 |
| `hal_timer_pause` | `int8_t hal_timer_pause(TIMER_ID id)` | 暂停；同上 |
| `hal_timer_resume` | `int8_t hal_timer_resume(TIMER_ID id)` | 恢复；同上 |
| `hal_timer_reset_counter` | `int8_t hal_timer_reset_counter(TIMER_ID id)` | 复位计数器；同上 |
| `hal_timer_get_counter` | `int32_t hal_timer_get_counter(TIMER_ID id)` | 当前计数值；负值错误 |
| `hal_timer_set_counter` | `int8_t hal_timer_set_counter(TIMER_ID id, int32_t value)` | 设置计数值；`_HAL_OK`/负值 |
| `hal_timer_get_frequency` | `uint32_t hal_timer_get_frequency(TIMER_ID id)` | 实际计数器滴答频率（Hz） |
| `hal_timer_get_resolution_bits` | `uint8_t hal_timer_get_resolution_bits(TIMER_ID id)` | 分辨率位数（16/32/64 等） |

#### 通道配置

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_timer_set_channel` | `int8_t hal_timer_set_channel(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_CFG *cfg)` | 设置指定通道完整配置 |
| `hal_timer_get_channel` | `int8_t hal_timer_get_channel(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_CFG *cfg)` | 读取指定通道配置 |
| `hal_timer_enable_channel` | `int8_t hal_timer_enable_channel(TIMER_ID id, TIMER_CH_IDX ch)` | 使能通道输出 |
| `hal_timer_disable_channel` | `int8_t hal_timer_disable_channel(TIMER_ID id, TIMER_CH_IDX ch)` | 禁用通道输出 |
| `hal_timer_set_ch_role` | `int8_t hal_timer_set_ch_role(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_ROLE role)` | 设置通道角色 |
| `hal_timer_set_ch_polarity` | `int8_t hal_timer_set_ch_polarity(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_POL pol)` | 设置输出极性 |
| `hal_timer_set_ch_polarity_n` | `int8_t hal_timer_set_ch_polarity_n(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_POL pol)` | 设置互补输出极性 |
| `hal_timer_set_ch_idle_state` | `int8_t hal_timer_set_ch_idle_state(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IDLE idle)` | 设置输出空闲电平 |
| `hal_timer_set_ch_idle_state_n` | `int8_t hal_timer_set_ch_idle_state_n(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IDLE idle)` | 设置互补输出空闲电平 |
| `hal_timer_set_oc_mode` | `int8_t hal_timer_set_oc_mode(TIMER_ID id, TIMER_CH_IDX ch, TIMER_OC_MODE mode)` | 设置输出比较模式 |
| `hal_timer_set_cc_preload` | `int8_t hal_timer_set_cc_preload(TIMER_ID id, TIMER_CH_IDX ch, bool enable)` | CCR 预装载使能 |
| `hal_timer_set_fast_mode` | `int8_t hal_timer_set_fast_mode(TIMER_ID id, TIMER_CH_IDX ch, bool enable)` | 快速模式使能 |

- **参数**：`ch` — 通道索引（`TIMER_CH_IDX`，0 起始）；`cfg` — 通道配置结构体指针
- **返回值**：均为 `_HAL_OK` 成功；负值失败

#### 输出比较

| 函数 | 签名 | 返回值 |
| --- | --- | --- |
| `hal_timer_set_oc_value` | `int8_t hal_timer_set_oc_value(TIMER_ID id, TIMER_CH_IDX ch, uint32_t value)` | 设置比较值；`_HAL_OK`/负值 |
| `hal_timer_get_oc_value` | `int32_t hal_timer_get_oc_value(TIMER_ID id, TIMER_CH_IDX ch)` | 读取比较值；负值错误 |
| `hal_timer_force_oc` | `int8_t hal_timer_force_oc(TIMER_ID id, TIMER_CH_IDX ch, TIMER_OC_MODE mode)` | 强制输出模式（`FORCE_ACTIVE`/`FORCE_INACTIVE`）；`_HAL_OK`/负值 |

#### PWM 输出

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_timer_set_pwm_freq` | `int8_t hal_timer_set_pwm_freq(TIMER_ID id, uint32_t hz)` | 设置 PWM 频率（Hz） |
| `hal_timer_get_pwm_freq` | `int32_t hal_timer_get_pwm_freq(TIMER_ID id)` | 读取 PWM 频率；负值错误 |
| `hal_timer_set_pwm_duty` | `int8_t hal_timer_set_pwm_duty(TIMER_ID id, TIMER_CH_IDX ch, uint16_t permille)` | 设置占空比，0..1000（千分比） |
| `hal_timer_get_pwm_duty` | `int16_t hal_timer_get_pwm_duty(TIMER_ID id, TIMER_CH_IDX ch)` | 读取占空比（千分比）；负值错误 |
| `hal_timer_set_pwm_duty_percent` | `int8_t hal_timer_set_pwm_duty_percent(TIMER_ID id, TIMER_CH_IDX ch, uint8_t percent)` | 设置占空比百分比，0..100 |
| `hal_timer_set_pwm_pulse_us` | `int8_t hal_timer_set_pwm_pulse_us(TIMER_ID id, TIMER_CH_IDX ch, uint32_t us)` | 设置脉宽（微秒） |
| `hal_timer_set_pwm_pulse_ns` | `int8_t hal_timer_set_pwm_pulse_ns(TIMER_ID id, TIMER_CH_IDX ch, uint32_t ns)` | 设置脉宽（纳秒） |
| `hal_timer_set_pwm_freq_and_duty` | `int8_t hal_timer_set_pwm_freq_and_duty(TIMER_ID id, TIMER_CH_IDX ch, uint32_t hz, uint16_t permille)` | 同时设置频率与占空比 |

#### 输入捕获

| 函数 | 签名 | 返回值 |
| --- | --- | --- |
| `hal_timer_start_capture` | `int8_t hal_timer_start_capture(TIMER_ID id, TIMER_CH_IDX ch)` | 启动捕获；`_HAL_OK`/负值 |
| `hal_timer_stop_capture` | `int8_t hal_timer_stop_capture(TIMER_ID id, TIMER_CH_IDX ch)` | 停止捕获；同上 |
| `hal_timer_get_capture_value` | `int32_t hal_timer_get_capture_value(TIMER_ID id, TIMER_CH_IDX ch)` | 原始捕获计数值（滴答数）；负值错误 |
| `hal_timer_read_capture_us` | `int32_t hal_timer_read_capture_us(TIMER_ID id, TIMER_CH_IDX ch)` | 捕获时间（微秒）；负值错误 |
| `hal_timer_read_capture_hz` | `int32_t hal_timer_read_capture_hz(TIMER_ID id, TIMER_CH_IDX ch)` | 信号频率（Hz）；负值错误 |
| `hal_timer_set_ic_edge` | `int8_t hal_timer_set_ic_edge(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IC_EDGE edge)` | 设置捕获边沿；`_HAL_OK`/负值 |
| `hal_timer_set_ic_psc` | `int8_t hal_timer_set_ic_psc(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IC_PSC psc)` | 设置捕获预分频；同上 |
| `hal_timer_set_ic_filter` | `int8_t hal_timer_set_ic_filter(TIMER_ID id, TIMER_CH_IDX ch, uint8_t filter)` | 设置滤波长度；同上 |
| `hal_timer_set_ic_sel` | `int8_t hal_timer_set_ic_sel(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IC_SEL sel)` | 设置 TI 选择；同上 |

#### 互补输出/死区/断路器

| 函数 | 签名 | 返回值 |
| --- | --- | --- |
| `hal_timer_set_dead_time` | `int8_t hal_timer_set_dead_time(TIMER_ID id, uint16_t ns)` | 设置死区时间（ns）；`_HAL_OK`/负值 |
| `hal_timer_get_dead_time` | `int16_t hal_timer_get_dead_time(TIMER_ID id)` | 读取死区时间（ns）；负值错误 |
| `hal_timer_enable_complementary` | `int8_t hal_timer_enable_complementary(TIMER_ID id, TIMER_CH_IDX ch, bool enable)` | 使能/禁用互补输出；`_HAL_OK`/负值 |
| `hal_timer_set_break` | `int8_t hal_timer_set_break(TIMER_ID id, bool enable, TIMER_BREAK_POL pol, uint8_t filter)` | 配置断路器 1；同上 |
| `hal_timer_set_break2` | `int8_t hal_timer_set_break2(TIMER_ID id, bool enable, TIMER_BREAK_POL pol, uint8_t filter)` | 配置断路器 2；同上 |
| `hal_timer_set_bdtr` | `int8_t hal_timer_set_bdtr(TIMER_ID id, TIMER_BDTR_CFG *bdtr)` | 设置完整 BDTR 配置；同上 |
| `hal_timer_get_bdtr` | `int8_t hal_timer_get_bdtr(TIMER_ID id, TIMER_BDTR_CFG *bdtr)` | 读取 BDTR 配置；同上 |
| `hal_timer_force_com_event` | `int8_t hal_timer_force_com_event(TIMER_ID id)` | 强制换相事件；同上 |
| `hal_timer_set_auto_output` | `int8_t hal_timer_set_auto_output(TIMER_ID id, bool enable)` | 运行时设置 AOE；同上 |

#### 编码器接口

| 函数 | 签名 | 返回值 |
| --- | --- | --- |
| `hal_timer_set_encoder` | `int8_t hal_timer_set_encoder(TIMER_ID id, TIMER_ENCODER_CFG *enc)` | 设置编码器配置；`_HAL_OK`/负值 |
| `hal_timer_get_encoder_count` | `int32_t hal_timer_get_encoder_count(TIMER_ID id)` | 读取编码器当前位置；负值错误 |
| `hal_timer_set_encoder_count` | `int8_t hal_timer_set_encoder_count(TIMER_ID id, int32_t count)` | 设置编码器位置；`_HAL_OK`/负值 |
| `hal_timer_reset_encoder` | `int8_t hal_timer_reset_encoder(TIMER_ID id)` | 复位编码器；同上 |
| `hal_timer_get_encoder_speed` | `int32_t hal_timer_get_encoder_speed(TIMER_ID id)` | 编码器速度（计数/秒）；负值错误 |

#### 单脉冲模式

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_timer_one_pulse_start` | `int8_t hal_timer_one_pulse_start(TIMER_ID id, TIMER_CH_IDX ch)` | 在指定通道启动单脉冲输出。返回 `_HAL_OK`/负值 |

#### 主从/级联

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_timer_set_master_slave` | `int8_t hal_timer_set_master_slave(TIMER_ID id, TIMER_MS_CFG *ms)` | 设置完整主从配置 |
| `hal_timer_set_trgo` | `int8_t hal_timer_set_trgo(TIMER_ID id, TIMER_TRGO_SRC src)` | 设置 TRGO 输出触发源 |
| `hal_timer_set_trigger_src` | `int8_t hal_timer_set_trigger_src(TIMER_ID id, TIMER_TS_SRC src)` | 设置从机触发输入源 |
| `hal_timer_set_slave_mode` | `int8_t hal_timer_set_slave_mode(TIMER_ID id, TIMER_SLAVE_MODE mode)` | 设置从机响应模式 |

- **返回值**：均为 `_HAL_OK` 成功；负值失败

#### 状态/错误

| 函数 | 签名 | 返回值 |
| --- | --- | --- |
| `hal_timer_get_status` | `TIMER_STATUS hal_timer_get_status(TIMER_ID id)` | 状态枚举 |
| `hal_timer_get_error` | `TIMER_ERR hal_timer_get_error(TIMER_ID id)` | 错误位掩码 |
| `hal_timer_clear_error` | `int8_t hal_timer_clear_error(TIMER_ID id)` | `_HAL_OK`/负值 |

#### 运行时中断使能/禁能

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_timer_enable_update_irq` | `int8_t hal_timer_enable_update_irq(TIMER_ID id, bool enable)` | 使能/禁能更新中断 |
| `hal_timer_enable_cc_irq` | `int8_t hal_timer_enable_cc_irq(TIMER_ID id, TIMER_CH_IDX ch, bool enable)` | 使能/禁能指定通道捕获比较中断 |
| `hal_timer_enable_trigger_irq` | `int8_t hal_timer_enable_trigger_irq(TIMER_ID id, bool enable)` | 使能/禁能触发中断 |
| `hal_timer_enable_break_irq` | `int8_t hal_timer_enable_break_irq(TIMER_ID id, bool enable)` | 使能/禁能断路器中断 |
| `hal_timer_enable_com_irq` | `int8_t hal_timer_enable_com_irq(TIMER_ID id, bool enable)` | 使能/禁能换相中断 |

- **返回值**：均为 `_HAL_OK` 成功；负值失败

#### 中断处理函数注册

| 函数 | 签名 | 说明 |
| --- | --- | --- |
| `hal_timer_set_update_handler` | `int8_t hal_timer_set_update_handler(TIMER_ID id, TIMER_UPDATE_CB cb, void *arg)` | 注册更新事件回调 |
| `hal_timer_set_cc_handler` | `int8_t hal_timer_set_cc_handler(TIMER_ID id, TIMER_CC_CB cb, void *arg)` | 注册捕获/比较回调 |
| `hal_timer_set_trigger_handler` | `int8_t hal_timer_set_trigger_handler(TIMER_ID id, TIMER_TRIGGER_CB cb, void *arg)` | 注册触发事件回调 |
| `hal_timer_set_break_handler` | `int8_t hal_timer_set_break_handler(TIMER_ID id, TIMER_BREAK_CB cb, void *arg)` | 注册断路器事件回调 |
| `hal_timer_set_com_handler` | `int8_t hal_timer_set_com_handler(TIMER_ID id, TIMER_COM_CB cb, void *arg)` | 注册换相事件回调 |
| `hal_timer_set_err_handler` | `int8_t hal_timer_set_err_handler(TIMER_ID id, TIMER_ERR_CB cb, void *arg)` | 注册错误回调 |
| `hal_timer_set_encoder_handler` | `int8_t hal_timer_set_encoder_handler(TIMER_ID id, TIMER_ENC_CB cb, void *arg)` | 注册编码器回调 |

- **参数**：`cb` — 回调函数指针；`arg` — 用户上下文参数
- **返回值**：均为 `_HAL_OK` 成功；负值失败

---

> **文档版本**：对应 hal_mcu 仓库当前版本（2026）
>
> **许可证**：MIT — 详见 [LICENSE](../LICENSE)

