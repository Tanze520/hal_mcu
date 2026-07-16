#include "hal.h"

__WEAK int8_t hal_gpio_init(GPIO_PIN pin, GPIO_CFG *config)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_get_config(GPIO_PIN pin, GPIO_CFG *config)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_set_mode(GPIO_PIN pin, GPIO_MODE mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_get_mode(GPIO_PIN pin, GPIO_MODE *mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_set_pull(GPIO_PIN pin, GPIO_PULL pull)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_get_pull(GPIO_PIN pin, GPIO_PULL *pull)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_set_pp_od(GPIO_PIN pin, GPIO_PP_OD pp_od)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_get_pp_od(GPIO_PIN pin, GPIO_PP_OD *pp_od)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_set_speed(GPIO_PIN pin, GPIO_SPEED speed)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_get_speed(GPIO_PIN pin, GPIO_SPEED *speed)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_set_af(GPIO_PIN pin, GPIO_AF af, GPIO_AF_ID af_id, GPIO_AF_ARG af_arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_get_af(GPIO_PIN pin, GPIO_AF *af, GPIO_AF_ID *af_id, GPIO_AF_ARG *af_arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_set_debounce(GPIO_PIN pin, GPIO_DEBOUNCE debounce)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_get_debounce(GPIO_PIN pin, GPIO_DEBOUNCE *debounce)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_write(GPIO_PIN pin, GPIO_VALUE value)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_read(GPIO_PIN pin)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_toggle(GPIO_PIN pin)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_set_interrupt_trigger(GPIO_PIN pin, GPIO_INTR_TRIG trig)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_get_interrupt_trigger(GPIO_PIN pin, GPIO_INTR_TRIG *trig)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_gpio_set_interrupt_handler(GPIO_PIN pin, GPIO_INTR_CB cb, void *arg)
{
	return _HAL_FAIL;
}
