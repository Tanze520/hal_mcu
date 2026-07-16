#ifndef __HAL_UART_H__
#define __HAL_UART_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "hal_types.h"
#include "hal_gpio.h"

typedef enum {
	UART_PARITY_NONE = 0,
	UART_PARITY_ODD,
	UART_PARITY_EVEN,
} UART_PARITY;

typedef enum {
	UART_STOP_BITS_1 = 0,
	UART_STIP_BIT_0P5,
	UART_STOP_BIT_1P5,
	UART_STOP_BITS_2,
} UART_STOP_BITS;

typedef struct {
	GPIO_PIN txd_pin;
	GPIO_PIN rxd_pin;
	GPIO_PIN dcd_pin;
	GPIO_PIN dtr_pin;
	GPIO_PIN dsr_pin;
	GPIO_PIN rts_pin;
	GPIO_PIN cts_pin;
	uint32_t baudrate;
	uint8_t data_bits;
	UART_STOP_BITS stop_bits;
	UART_PARITY parity;
	bool is_half_duplex;
} UART_CFG;

typedef int8_t UART_ID; /* uart1 uart2 ... */

typedef struct {
	UART_ID id;

} UART_CTRL;

#ifndef UART_ID_NONE
#undef  UART_ID_NONE
#define UART_ID_NONE	0
#endif

#ifndef UART_ID_MAX
#undef  UART_ID_MAX
#define UART_ID_MAX		10
#endif

typedef (*UART_TX_INTR_CB) (void *arg);
typedef (*UART_RX_INTR_CB) (void *arg);
typedef (*UART_ERR_CB) (void *arg);

int8_t hal_uart_init(UART_ID id, UART_CFG *config);
int8_t hal_uart_get_config(UART_ID id, UART_CFG *config);

int8_t hal_uart_rx_pause(UART_ID id);
int8_t hal_uart_rx_resume(UART_ID id);
bool hal_uart_rx_is_paused(UART_ID id);

int8_t hal_uart_tx_pause(UART_ID id);
int8_t hal_uart_tx_resume(UART_ID id);
bool hal_uart_tx_is_paused(UART_ID id);

int8_t hal_uart_send_byte(UART_ID id, uint8_t byte);
int8_t hal_uart_send_buffer(UART_ID id, uint8_t *buffer, uint32_t len);

int8_t hal_uart_close(UART_ID id);

#ifdef __cplusplus
}
#endif
#endif /* __HAL_UART_H__ */