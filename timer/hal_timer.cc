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

__WEAK int8_t hal_timer_init(TIMER_ID id, TIMER_CFG *config)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_close(TIMER_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_get_config(TIMER_ID id, TIMER_CFG *config)
{
	return _HAL_FAIL;
}

/* per-attribute setters / getters — time base */

__WEAK int8_t hal_timer_set_dir(TIMER_ID id, TIMER_DIR dir)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_get_dir(TIMER_ID id, TIMER_DIR *dir)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_prescaler(TIMER_ID id, uint32_t prescaler)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_get_prescaler(TIMER_ID id, uint32_t *prescaler)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_period(TIMER_ID id, uint32_t period)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_get_period(TIMER_ID id, uint32_t *period)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_clock_src(TIMER_ID id, TIMER_CLK_SRC src)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_get_clock_src(TIMER_ID id, TIMER_CLK_SRC *src)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_clock_div(TIMER_ID id, TIMER_CLK_DIV div)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_get_clock_div(TIMER_ID id, TIMER_CLK_DIV *div)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_clock_hz(TIMER_ID id, uint32_t clock_hz)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_get_clock_hz(TIMER_ID id, uint32_t *clock_hz)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_repetition_counter(TIMER_ID id, uint8_t rc)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_get_repetition_counter(TIMER_ID id, uint8_t *rc)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_auto_reload_preload(TIMER_ID id, TIMER_AR_PRELOAD arpe)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_get_auto_reload_preload(TIMER_ID id, TIMER_AR_PRELOAD *arpe)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_etr(TIMER_ID id, TIMER_ETR_POL pol, TIMER_ETR_PSC psc, uint8_t filter)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_get_etr(TIMER_ID id, TIMER_ETR_POL *pol, TIMER_ETR_PSC *psc, uint8_t *filter)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_one_pulse_mode(TIMER_ID id, TIMER_ONE_PULSE_MODE mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_get_one_pulse_mode(TIMER_ID id, TIMER_ONE_PULSE_MODE *mode)
{
	return _HAL_FAIL;
}

/* ===================== Counter control ===================== */

__WEAK int8_t hal_timer_start(TIMER_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_stop(TIMER_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_pause(TIMER_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_resume(TIMER_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_reset_counter(TIMER_ID id)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_timer_get_counter(TIMER_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_counter(TIMER_ID id, int32_t value)
{
	return _HAL_FAIL;
}

__WEAK uint32_t hal_timer_get_frequency(TIMER_ID id)
{
	return 0;
}

__WEAK uint8_t hal_timer_get_resolution_bits(TIMER_ID id)
{
	return 0;
}

/* ===================== Channel configuration ===================== */

__WEAK int8_t hal_timer_set_channel(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_CFG *cfg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_get_channel(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_CFG *cfg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_enable_channel(TIMER_ID id, TIMER_CH_IDX ch)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_disable_channel(TIMER_ID id, TIMER_CH_IDX ch)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_ch_role(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_ROLE role)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_ch_polarity(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_POL pol)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_ch_polarity_n(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_POL pol)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_ch_idle_state(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IDLE idle)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_ch_idle_state_n(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IDLE idle)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_oc_mode(TIMER_ID id, TIMER_CH_IDX ch, TIMER_OC_MODE mode)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_cc_preload(TIMER_ID id, TIMER_CH_IDX ch, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_fast_mode(TIMER_ID id, TIMER_CH_IDX ch, bool enable)
{
	return _HAL_FAIL;
}

/* ===================== Output compare ===================== */

__WEAK int8_t hal_timer_set_oc_value(TIMER_ID id, TIMER_CH_IDX ch, uint32_t value)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_timer_get_oc_value(TIMER_ID id, TIMER_CH_IDX ch)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_force_oc(TIMER_ID id, TIMER_CH_IDX ch, TIMER_OC_MODE mode)
{
	return _HAL_FAIL;
}

/* ===================== PWM output ===================== */

__WEAK int8_t hal_timer_set_pwm_freq(TIMER_ID id, uint32_t hz)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_timer_get_pwm_freq(TIMER_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_pwm_duty(TIMER_ID id, TIMER_CH_IDX ch, uint16_t permille)
{
	return _HAL_FAIL;
}

__WEAK int16_t hal_timer_get_pwm_duty(TIMER_ID id, TIMER_CH_IDX ch)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_pwm_duty_percent(TIMER_ID id, TIMER_CH_IDX ch, uint8_t percent)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_pwm_pulse_us(TIMER_ID id, TIMER_CH_IDX ch, uint32_t us)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_pwm_pulse_ns(TIMER_ID id, TIMER_CH_IDX ch, uint32_t ns)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_pwm_freq_and_duty(TIMER_ID id, TIMER_CH_IDX ch,
                                              uint32_t hz, uint16_t permille)
{
	return _HAL_FAIL;
}

/* ===================== Input capture ===================== */

__WEAK int8_t hal_timer_start_capture(TIMER_ID id, TIMER_CH_IDX ch)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_stop_capture(TIMER_ID id, TIMER_CH_IDX ch)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_timer_get_capture_value(TIMER_ID id, TIMER_CH_IDX ch)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_timer_read_capture_us(TIMER_ID id, TIMER_CH_IDX ch)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_timer_read_capture_hz(TIMER_ID id, TIMER_CH_IDX ch)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_ic_edge(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IC_EDGE edge)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_ic_psc(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IC_PSC psc)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_ic_filter(TIMER_ID id, TIMER_CH_IDX ch, uint8_t filter)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_ic_sel(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IC_SEL sel)
{
	return _HAL_FAIL;
}

/* ===================== Complementary / dead-time / break ===================== */

__WEAK int8_t hal_timer_set_dead_time(TIMER_ID id, uint16_t ns)
{
	return _HAL_FAIL;
}

__WEAK int16_t hal_timer_get_dead_time(TIMER_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_enable_complementary(TIMER_ID id, TIMER_CH_IDX ch, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_break(TIMER_ID id, bool enable, TIMER_BREAK_POL pol, uint8_t filter)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_break2(TIMER_ID id, bool enable, TIMER_BREAK_POL pol, uint8_t filter)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_bdtr(TIMER_ID id, TIMER_BDTR_CFG *bdtr)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_get_bdtr(TIMER_ID id, TIMER_BDTR_CFG *bdtr)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_force_com_event(TIMER_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_auto_output(TIMER_ID id, bool enable)
{
	return _HAL_FAIL;
}

/* ===================== Encoder interface ===================== */

__WEAK int8_t hal_timer_set_encoder(TIMER_ID id, TIMER_ENCODER_CFG *enc)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_timer_get_encoder_count(TIMER_ID id)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_encoder_count(TIMER_ID id, int32_t count)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_reset_encoder(TIMER_ID id)
{
	return _HAL_FAIL;
}

__WEAK int32_t hal_timer_get_encoder_speed(TIMER_ID id)
{
	return _HAL_FAIL;
}

/* ===================== One-pulse mode ===================== */

__WEAK int8_t hal_timer_one_pulse_start(TIMER_ID id, TIMER_CH_IDX ch)
{
	return _HAL_FAIL;
}

/* ===================== Master / slave / cascade ===================== */

__WEAK int8_t hal_timer_set_master_slave(TIMER_ID id, TIMER_MS_CFG *ms)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_trgo(TIMER_ID id, TIMER_TRGO_SRC src)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_trigger_src(TIMER_ID id, TIMER_TS_SRC src)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_slave_mode(TIMER_ID id, TIMER_SLAVE_MODE mode)
{
	return _HAL_FAIL;
}

/* ===================== Status / error ===================== */

__WEAK TIMER_STATUS hal_timer_get_status(TIMER_ID id)
{
	return TIMER_STATUS_INVALID;
}

__WEAK TIMER_ERR hal_timer_get_error(TIMER_ID id)
{
	return TIMER_ERR_NONE;
}

__WEAK int8_t hal_timer_clear_error(TIMER_ID id)
{
	return _HAL_FAIL;
}

/* ===================== Runtime interrupt enable / disable ===================== */

__WEAK int8_t hal_timer_enable_update_irq(TIMER_ID id, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_enable_cc_irq(TIMER_ID id, TIMER_CH_IDX ch, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_enable_trigger_irq(TIMER_ID id, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_enable_break_irq(TIMER_ID id, bool enable)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_enable_com_irq(TIMER_ID id, bool enable)
{
	return _HAL_FAIL;
}

/* ===================== Interrupt handlers ===================== */

__WEAK int8_t hal_timer_set_update_handler(TIMER_ID id, TIMER_UPDATE_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_cc_handler(TIMER_ID id, TIMER_CC_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_trigger_handler(TIMER_ID id, TIMER_TRIGGER_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_break_handler(TIMER_ID id, TIMER_BREAK_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_com_handler(TIMER_ID id, TIMER_COM_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_err_handler(TIMER_ID id, TIMER_ERR_CB cb, void *arg)
{
	return _HAL_FAIL;
}

__WEAK int8_t hal_timer_set_encoder_handler(TIMER_ID id, TIMER_ENC_CB cb, void *arg)
{
	return _HAL_FAIL;
}
