/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2026 tanze.L <2534793694@qq.com>
 *
 * This file is part of hal_mcu, a portable MCU HAL abstraction layer.
 * Licensed under the MIT License. See the LICENSE file in the project root
 * for full license text.
 */

#ifndef __HAL_TIMER_H__
#define __HAL_TIMER_H__

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#include "hal_types.h"
#include "hal_gpio.h"

/* Timer id defines */
#ifndef TIMER_ID_INVALID
#undef  TIMER_ID_INVALID
#define TIMER_ID_INVALID	0
#endif

#ifndef TIMER_ID_MAX
#undef  TIMER_ID_MAX
#define TIMER_ID_MAX	16
#endif

typedef int8_t TIMER_ID; /* timer1 timer2 ... */

/* Timer channel index
 *
 * Channel indices are plain 0-based integers of type TIMER_CH_IDX.
 * The adaptation layer maps them to hardware-specific channel identifiers
 * and validates the range, returning _HAL_ERR_NOT_SUPPORTED when the
 * requested channel does not exist on the target MCU.
 *
 *  - Main channels:         0 .. TIMER_CH_MAX-1   (up to 6 on advanced timers)
 *  - Complementary outputs: 0 .. TIMER_CHN_MAX-1  (CH1N/CH2N/CH3N, advanced only)
 *
 * NOTE: not all MCUs have the same number of channels or use the same
 *       indexing scheme — the adaptation layer handles the mapping. */
#ifndef TIMER_CH_MAX
#define TIMER_CH_MAX		6
#endif

#ifndef TIMER_CHN_MAX
#define TIMER_CHN_MAX		3
#endif

typedef int8_t TIMER_CH_IDX;
#define TIMER_CH_INVALID	((TIMER_CH_IDX)-1)
#define TIMER_CHN_INVALID	((TIMER_CH_IDX)-1)

/* Timer pin defines — use TIMER_PIN_INVALID if not used */
#ifndef TIMER_PIN_INVALID
#undef  TIMER_PIN_INVALID
#define TIMER_PIN_INVALID	GPIO_PIN_INVALID
#endif

/* Timer count direction defines */
typedef enum {
	TIMER_DIR_INVALID = -1,
	TIMER_DIR_UP = 0,
	TIMER_DIR_DOWN,
	TIMER_DIR_CENTER_ALIGN1,  /* OCxREF high while counter < CCR (CH1/CH3) */
	TIMER_DIR_CENTER_ALIGN2,  /* OCxREF high while counter < CCR (CH2/CH4) */
	TIMER_DIR_CENTER_ALIGN3,  /* OCxREF high while counter < CCR (all CH)  */
} TIMER_DIR;

/* Timer clock source defines */
typedef enum {
	TIMER_CLK_SRC_INVALID = -1,
	TIMER_CLK_SRC_INTERNAL = 0,   /* internal clock (APB / AFI bus)        */
	TIMER_CLK_SRC_ETR,            /* external trigger input (ETR pin)      */
	TIMER_CLK_SRC_ITR,            /* internal trigger from another timer   */
	TIMER_CLK_SRC_ENCODER,        /* encoder mode (TI1/TI2 quadrature)     */
	TIMER_CLK_SRC_TI1F_ED,        /* TI1 filtered edge, used as external clk */
} TIMER_CLK_SRC;

/* Timer clock division (DTS, used for dead-time / input filter clocking).
 * Plain integer holding the actual division factor (e.g. 1, 2, 4, 8, 16),
 * 0 = invalid. Not all MCUs are limited to power-of-2 divisors, so this is
 * a typedef rather than an enumeration — the adaptation layer validates the
 * requested value against hardware capability and returns
 * _HAL_ERR_NOT_SUPPORTED when it cannot be realized. */
typedef uint16_t TIMER_CLK_DIV;
#define TIMER_CLK_DIV_INVALID	((TIMER_CLK_DIV)0)

/* Timer ETR polarity */
typedef enum {
	TIMER_ETR_POL_INVALID = -1,
	TIMER_ETR_POL_NON_INVERTED = 0,
	TIMER_ETR_POL_INVERTED,
} TIMER_ETR_POL;

/* Timer ETR prescaler.
 * Plain integer holding the actual division factor (e.g. 1, 2, 4, 8, 16),
 * 0 = invalid. Not all MCUs are limited to power-of-2 divisors, so this is
 * a typedef rather than an enumeration — the adaptation layer validates the
 * requested value against hardware capability and returns
 * _HAL_ERR_NOT_SUPPORTED when it cannot be realized. */
typedef uint16_t TIMER_ETR_PSC;
#define TIMER_ETR_PSC_INVALID	((TIMER_ETR_PSC)0)

/* Timer channel role defines — configures each capture/compare channel */
typedef enum {
	TIMER_CH_ROLE_INVALID = -1,
	TIMER_CH_ROLE_NONE = 0,        /* channel unused                        */
	TIMER_CH_ROLE_OC,              /* output compare                        */
	TIMER_CH_ROLE_PWM,             /* PWM output                            */
	TIMER_CH_ROLE_PWM_COMPLEMENTARY, /* PWM with complementary output       */
	TIMER_CH_ROLE_INPUT_CAPTURE,   /* input capture                         */
	TIMER_CH_ROLE_ONE_PULSE,       /* one-pulse mode output                 */
	TIMER_CH_ROLE_ENCODER_TI,      /* TIx input used by encoder interface   */
} TIMER_CH_ROLE;

/* Timer output compare mode defines */
typedef enum {
	TIMER_OC_MODE_INVALID = -1,
	TIMER_OC_FROZEN = 0,                /* OCxREF unchanged on match            */
	TIMER_OC_SET_ACTIVE_ON_MATCH,       /* OCxREF high on match                 */
	TIMER_OC_SET_INACTIVE_ON_MATCH,     /* OCxREF low  on match                 */
	TIMER_OC_TOGGLE,                    /* OCxREF toggles on match              */
	TIMER_OC_FORCE_ACTIVE,              /* force OCxREF high (manual)           */
	TIMER_OC_FORCE_INACTIVE,            /* force OCxREF low  (manual)           */
	TIMER_OC_PWM1,                      /* PWM mode 1: high while counter < CCR */
	TIMER_OC_PWM2,                      /* PWM mode 2: low  while counter < CCR */
	TIMER_OC_RETTRIGGERABLE_OCM,        /* retriggerable OC mode (STM32 G4+)    */
	TIMER_OC_COMBINED_PWM,              /* combined PWM with paired channel     */
	TIMER_OC_ASYMMETRIC_PWM,            /* asymmetric PWM (center-aligned)      */
} TIMER_OC_MODE;

/* Timer input capture edge defines */
typedef enum {
	TIMER_IC_EDGE_INVALID = -1,
	TIMER_IC_EDGE_RISING = 0,
	TIMER_IC_EDGE_FALLING,
	TIMER_IC_EDGE_BOTH,
} TIMER_IC_EDGE;

/* Timer input capture prescaler.
 * Plain integer holding the actual division factor (e.g. 1, 2, 4, 8, 16),
 * 0 = invalid. Not all MCUs are limited to power-of-2 divisors, so this is
 * a typedef rather than an enumeration — the adaptation layer validates the
 * requested value against hardware capability and returns
 * _HAL_ERR_NOT_SUPPORTED when it cannot be realized. */
typedef uint16_t TIMER_IC_PSC;
#define TIMER_IC_PSC_INVALID	((TIMER_IC_PSC)0)

/* Timer input capture TI selection (which TIx is routed to the channel) */
typedef enum {
	TIMER_IC_SEL_INVALID = -1,
	TIMER_IC_SEL_DIRECT = 0,    /* ICx ← TIxFP of same channel */
	TIMER_IC_SEL_INDIRECT,      /* ICx ← TIxFP of opposite channel */
	TIMER_IC_SEL_TRC,           /* ICx ← TRC internal signal */
} TIMER_IC_SEL;

/* Timer channel polarity */
typedef enum {
	TIMER_CH_POL_INVALID = -1,
	TIMER_CH_POL_HIGH = 0,    /* active high */
	TIMER_CH_POL_LOW,         /* active low  */
} TIMER_CH_POL;

/* Timer channel idle state (output level when timer stopped / break active) */
typedef enum {
	TIMER_IDLE_INVALID = -1,
	TIMER_IDLE_LOW = 0,
	TIMER_IDLE_HIGH,
} TIMER_IDLE;

/* Timer encoder mode defines */
typedef enum {
	TIMER_ENCODER_INVALID = -1,
	TIMER_ENCODER_DISABLE = 0,
	TIMER_ENCODER_X2_TI1,    /* x2 counting on TI1 edges, direction from TI2 */
	TIMER_ENCODER_X2_TI2,    /* x2 counting on TI2 edges, direction from TI1 */
	TIMER_ENCODER_X4,        /* x4 counting on both TI1 and TI2              */
} TIMER_ENCODER_MODE;

/* Timer encoder polarity */
typedef enum {
	TIMER_ENC_POL_INVALID = -1,
	TIMER_ENC_POL_NON_INVERTED = 0,
	TIMER_ENC_POL_INVERTED,
} TIMER_ENC_POL;

/* Timer one-pulse mode defines */
typedef enum {
	TIMER_ONE_PULSE_INVALID = -1,
	TIMER_ONE_PULSE_DISABLE = 0,
	TIMER_ONE_PULSE_RETRIGGERABLE,
	TIMER_ONE_PULSE_NON_RETRIGGERABLE,
} TIMER_ONE_PULSE_MODE;

/* Timer master/slave mode defines */
typedef enum {
	TIMER_MS_INVALID = -1,
	TIMER_MS_DISABLE = 0,
	TIMER_MS_MASTER,
	TIMER_MS_SLAVE,
} TIMER_MS_MODE;

/* Timer TRGO (master output trigger) source defines */
typedef enum {
	TIMER_TRGO_INVALID = -1,
	TIMER_TRGO_NONE = 0,
	TIMER_TRGO_RESET,
	TIMER_TRGO_ENABLE,
	TIMER_TRGO_UPDATE,
	TIMER_TRGO_OC1,
	TIMER_TRGO_OC2,
	TIMER_TRGO_OC3,
	TIMER_TRGO_OC4,
	TIMER_TRGO_OC5,
	TIMER_TRGO_OC6,
} TIMER_TRGO_SRC;

/* Timer trigger selection (slave input trigger source) defines */
typedef enum {
	TIMER_TS_INVALID = -1,
	TIMER_TS_ITR0 = 0,    /* internal: cascaded from another timer */
	TIMER_TS_ITR1,
	TIMER_TS_ITR2,
	TIMER_TS_ITR3,
	TIMER_TS_TI1F_ED,     /* TI1 filtered, both edges                */
	TIMER_TS_TI1FP1,      /* TI1 filtered, polarity-aware            */
	TIMER_TS_TI2FP2,      /* TI2 filtered, polarity-aware            */
	TIMER_TS_ETRF,        /* ETR filtered                            */
} TIMER_TS_SRC;

/* Timer slave mode (how slave reacts to trigger) defines */
typedef enum {
	TIMER_SLAVE_INVALID = -1,
	TIMER_SLAVE_DISABLE = 0,
	TIMER_SLAVE_RESET,             /* reset counter on trigger       */
	TIMER_SLAVE_GATED,             /* count only while trigger high  */
	TIMER_SLAVE_TRIGGER,           /* start on trigger                */
	TIMER_SLAVE_EXTERNAL_CLOCK1,   /* external clock mode 1           */
} TIMER_SLAVE_MODE;

/* Timer auto-reload preload */
typedef enum {
	TIMER_AR_PRELOAD_INVALID = -1,
	TIMER_AR_PRELOAD_DISABLE = 0,
	TIMER_AR_PRELOAD_ENABLE,
} TIMER_AR_PRELOAD;

/* Timer break polarity */
typedef enum {
	TIMER_BREAK_POL_INVALID = -1,
	TIMER_BREAK_POL_LOW = 0,
	TIMER_BREAK_POL_HIGH,
} TIMER_BREAK_POL;

/* Timer error flags (bitmask, or-ed together) */
#define TIMER_ERR_NONE			0u
#define TIMER_ERR_OVERFLOW		(1u << 0)   /* counter overflow (up-count)         */
#define TIMER_ERR_UNDERFLOW		(1u << 1)   /* counter underflow (down-count)      */
#define TIMER_ERR_IC_OVERRUN		(1u << 2)   /* capture overran before read         */
#define TIMER_ERR_OC_BD_FAIL		(1u << 3)   /* BDTR / output-protection fault      */
#define TIMER_ERR_ENC_INDEX_LOST	(1u << 4)   /* encoder index missed                */
#define TIMER_ERR_CLOCK_FAIL		(1u << 5)   /* external clock / ETR failure        */
#define TIMER_ERR_DMA			(1u << 6)
#define TIMER_ERR_BUSY			(1u << 7)
#define TIMER_ERR_INVALID_STATE		(1u << 8)
#define TIMER_ERR_TIMEOUT		(1u << 9)
typedef uint32_t TIMER_ERR;

/* Timer status defines */
typedef enum {
	TIMER_STATUS_INVALID = -1,
	TIMER_STATUS_IDLE = 0,
	TIMER_STATUS_RUNNING,
	TIMER_STATUS_PAUSED,
	TIMER_STATUS_ERROR,
} TIMER_STATUS;

/* Timer interrupt event defines */
typedef enum {
	TIMER_EVENT_INVALID = -1,
	TIMER_EVENT_UPDATE = 0,    /* counter overflow / underflow / period end  */
	TIMER_EVENT_CC1,           /* capture/compare event on CH1                */
	TIMER_EVENT_CC2,
	TIMER_EVENT_CC3,
	TIMER_EVENT_CC4,
	TIMER_EVENT_CC5,
	TIMER_EVENT_CC6,
	TIMER_EVENT_TRIGGER,       /* trigger input detected                       */
	TIMER_EVENT_BREAK,         /* break input asserted                         */
	TIMER_EVENT_BREAK2,
	TIMER_EVENT_COM,           /* commutation event (complementary switch)     */
	TIMER_EVENT_ENC_INDEX,     /* encoder index detected                       */
	TIMER_EVENT_ERROR,
} TIMER_EVENT;

/* Timer callbacks */
typedef void (*TIMER_UPDATE_CB)(TIMER_ID id, TIMER_EVENT event, void *arg);
typedef void (*TIMER_CC_CB)(TIMER_ID id, TIMER_CH_IDX ch, TIMER_EVENT event,
                            uint32_t capture, void *arg);
typedef void (*TIMER_TRIGGER_CB)(TIMER_ID id, TIMER_EVENT event, void *arg);
typedef void (*TIMER_BREAK_CB)(TIMER_ID id, TIMER_EVENT event, void *arg);
typedef void (*TIMER_COM_CB)(TIMER_ID id, TIMER_EVENT event, void *arg);
typedef void (*TIMER_ERR_CB)(TIMER_ID id, TIMER_ERR err, void *arg);
typedef void (*TIMER_ENC_CB)(TIMER_ID id, int32_t count, int8_t index_state, void *arg);

/* Timer channel configuration */
typedef struct {
	TIMER_CH_ROLE role;
	TIMER_OC_MODE oc_mode;        /* output mode (OC / PWM / one-pulse)        */
	TIMER_IC_EDGE ic_edge;        /* input capture edge                         */
	TIMER_IC_PSC  ic_psc;         /* input capture prescaler (division factor)  */
	TIMER_IC_SEL  ic_sel;         /* input capture TI selection                 */
	uint8_t       ic_filter;      /* 0..15 filter length, 0 = no filter         */
	TIMER_CH_POL  pol;            /* output polarity                            */
	TIMER_CH_POL  pol_n;          /* complementary output polarity              */
	TIMER_IDLE    idle_state;     /* output idle level when stopped             */
	TIMER_IDLE    idle_state_n;   /* complementary idle level                   */
	bool enable_cc_preload;       /* CCR preload (shadow)                       */
	bool enable_fast_mode;        /* fast output compare mode                    */
	bool enable_complementary;    /* drive the CHxN pin as well                 */
} TIMER_CH_CFG;

/* Timer break / dead-time / advanced-control block (BDTR).
 *
 * Applies to advanced-control timers only; basic / general timers ignore
 * these fields and the corresponding set/get APIs return _HAL_ERR_NOT_SUPPORTED. */
typedef struct {
	bool enable_dead_time;
	uint16_t dead_time_ns;        /* actual dead-time in ns (not DTG raw bits)  */
	bool enable_brk;
	TIMER_BREAK_POL brk_pol;
	uint8_t brk_filter;           /* 0..15 filter length, 0 = no filter         */
	bool enable_brk2;
	TIMER_BREAK_POL brk2_pol;
	uint8_t brk2_filter;
	bool automatic_output_enable; /* AOE: re-enable outputs after break clears  */
	bool lock_config;             /* LOCK bits to freeze BDTR                   */
	TIMER_IDLE off_state_run;     /* OSSR: idle level when timer not running    */
	TIMER_IDLE off_state_idle;    /* OSSI: idle level when MOE cleared          */
} TIMER_BDTR_CFG;

/* Timer encoder interface configuration */
typedef struct {
	TIMER_ENCODER_MODE mode;
	TIMER_ENC_POL ti1_pol;
	TIMER_ENC_POL ti2_pol;
	uint8_t ic_filter;            /* 0..15 filter length                         */
	bool enable_index;            /* enable index input (some MCUs only)        */
	int32_t index_value;          /* expected position of index, 0 = unused     */
} TIMER_ENCODER_CFG;

/* Timer master/slave configuration */
typedef struct {
	TIMER_MS_MODE ms_mode;
	TIMER_TRGO_SRC trgo_src;      /* when master: trigger output source         */
	TIMER_TS_SRC   ts_src;        /* when slave: trigger input source           */
	TIMER_SLAVE_MODE slave_mode;  /* when slave: how to react to trigger        */
} TIMER_MS_CFG;

/* Timer time base configuration */
typedef struct {
	uint32_t clock_hz;            /* actual timer input clock, 0 = hw-default   */
	uint32_t prescaler;           /* PSC, counter clock = input / (PSC + 1)     */
	uint32_t period;              /* ARR (auto-reload), counter wraps here      */
	TIMER_DIR dir;
	TIMER_CLK_SRC clk_src;
	TIMER_CLK_DIV clk_div;        /* DTS, used for dead-time & filter clocking  */
	uint8_t  repetition_counter;  /* RC register, 0 = update every period       */
	bool auto_reload_preload;     /* ARPE: ARR preload (shadow register)        */
	/* ETR specific, used when clk_src == TIMER_CLK_SRC_ETR */
	TIMER_ETR_POL etr_pol;
	TIMER_ETR_PSC etr_psc;
	uint8_t etr_filter;
} TIMER_TIMING_CFG;

/* Timer configuration defines */
typedef struct {
	/* time base */
	TIMER_TIMING_CFG timing;

	/* pins — set unused entries to TIMER_PIN_INVALID */
	GPIO_PIN etr_pin;
	GPIO_PIN brk_pin;
	GPIO_PIN brk2_pin;
	GPIO_PIN ch_pins[TIMER_CH_MAX];     /* CH1..CH6 main outputs          */
	GPIO_PIN chn_pins[TIMER_CHN_MAX];   /* CH1N..CH3N complementary       */

	/* channels */
	TIMER_CH_CFG channels[TIMER_CH_MAX];

	/* break / dead-time / advanced-control (advanced timers only) */
	TIMER_BDTR_CFG bdtr;

	/* encoder interface */
	TIMER_ENCODER_CFG encoder;

	/* master/slave / cascade */
	TIMER_MS_CFG master_slave;

	/* one-pulse mode */
	TIMER_ONE_PULSE_MODE one_pulse_mode;

	/* initial interrupt enables */
	bool enable_update_irq;
	bool enable_cc_irq;
	bool enable_trigger_irq;
	bool enable_break_irq;
	bool enable_com_irq;
} TIMER_CFG;

/* init / deinit / config */
int8_t hal_timer_init(TIMER_ID id, TIMER_CFG *config);
int8_t hal_timer_close(TIMER_ID id);
int8_t hal_timer_get_config(TIMER_ID id, TIMER_CFG *config);

/* per-attribute setters / getters — time base */
int8_t hal_timer_set_dir(TIMER_ID id, TIMER_DIR dir);
int8_t hal_timer_get_dir(TIMER_ID id, TIMER_DIR *dir);
int8_t hal_timer_set_prescaler(TIMER_ID id, uint32_t prescaler);
int8_t hal_timer_get_prescaler(TIMER_ID id, uint32_t *prescaler);
int8_t hal_timer_set_period(TIMER_ID id, uint32_t period);
int8_t hal_timer_get_period(TIMER_ID id, uint32_t *period);
int8_t hal_timer_set_clock_src(TIMER_ID id, TIMER_CLK_SRC src);
int8_t hal_timer_get_clock_src(TIMER_ID id, TIMER_CLK_SRC *src);
int8_t hal_timer_set_clock_div(TIMER_ID id, TIMER_CLK_DIV div);
int8_t hal_timer_get_clock_div(TIMER_ID id, TIMER_CLK_DIV *div);
int8_t hal_timer_set_clock_hz(TIMER_ID id, uint32_t clock_hz);
int8_t hal_timer_get_clock_hz(TIMER_ID id, uint32_t *clock_hz);
int8_t hal_timer_set_repetition_counter(TIMER_ID id, uint8_t rc);
int8_t hal_timer_get_repetition_counter(TIMER_ID id, uint8_t *rc);
int8_t hal_timer_set_auto_reload_preload(TIMER_ID id, TIMER_AR_PRELOAD arpe);
int8_t hal_timer_get_auto_reload_preload(TIMER_ID id, TIMER_AR_PRELOAD *arpe);
int8_t hal_timer_set_etr(TIMER_ID id, TIMER_ETR_POL pol, TIMER_ETR_PSC psc, uint8_t filter);
int8_t hal_timer_get_etr(TIMER_ID id, TIMER_ETR_POL *pol, TIMER_ETR_PSC *psc, uint8_t *filter);
int8_t hal_timer_set_one_pulse_mode(TIMER_ID id, TIMER_ONE_PULSE_MODE mode);
int8_t hal_timer_get_one_pulse_mode(TIMER_ID id, TIMER_ONE_PULSE_MODE *mode);

/* =========================================================================
 * Counter control
 * ========================================================================= */
int8_t hal_timer_start(TIMER_ID id);
int8_t hal_timer_stop(TIMER_ID id);
int8_t hal_timer_pause(TIMER_ID id);
int8_t hal_timer_resume(TIMER_ID id);
int8_t hal_timer_reset_counter(TIMER_ID id);
int32_t hal_timer_get_counter(TIMER_ID id);
int8_t  hal_timer_set_counter(TIMER_ID id, int32_t value);
uint32_t hal_timer_get_frequency(TIMER_ID id);   /* actual counter tick freq */
uint8_t hal_timer_get_resolution_bits(TIMER_ID id); /* 16 / 32 / 64 etc */

/* =========================================================================
 * Channel configuration
 * ========================================================================= */
int8_t hal_timer_set_channel(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_CFG *cfg);
int8_t hal_timer_get_channel(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_CFG *cfg);
int8_t hal_timer_enable_channel(TIMER_ID id, TIMER_CH_IDX ch);
int8_t hal_timer_disable_channel(TIMER_ID id, TIMER_CH_IDX ch);
int8_t hal_timer_set_ch_role(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_ROLE role);
int8_t hal_timer_set_ch_polarity(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_POL pol);
int8_t hal_timer_set_ch_polarity_n(TIMER_ID id, TIMER_CH_IDX ch, TIMER_CH_POL pol);
int8_t hal_timer_set_ch_idle_state(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IDLE idle);
int8_t hal_timer_set_ch_idle_state_n(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IDLE idle);
int8_t hal_timer_set_oc_mode(TIMER_ID id, TIMER_CH_IDX ch, TIMER_OC_MODE mode);
int8_t hal_timer_set_cc_preload(TIMER_ID id, TIMER_CH_IDX ch, bool enable);
int8_t hal_timer_set_fast_mode(TIMER_ID id, TIMER_CH_IDX ch, bool enable);

/* =========================================================================
 * Output compare
 * ========================================================================= */
int8_t  hal_timer_set_oc_value(TIMER_ID id, TIMER_CH_IDX ch, uint32_t value);
int32_t hal_timer_get_oc_value(TIMER_ID id, TIMER_CH_IDX ch);
int8_t  hal_timer_force_oc(TIMER_ID id, TIMER_CH_IDX ch, TIMER_OC_MODE mode);

/* =========================================================================
 * PWM output
 * ========================================================================= */
int8_t  hal_timer_set_pwm_freq(TIMER_ID id, uint32_t hz);
int32_t hal_timer_get_pwm_freq(TIMER_ID id);
int8_t  hal_timer_set_pwm_duty(TIMER_ID id, TIMER_CH_IDX ch, uint16_t permille); /* 0..1000 */
int16_t hal_timer_get_pwm_duty(TIMER_ID id, TIMER_CH_IDX ch);
int8_t  hal_timer_set_pwm_duty_percent(TIMER_ID id, TIMER_CH_IDX ch, uint8_t percent); /* 0..100 */
int8_t  hal_timer_set_pwm_pulse_us(TIMER_ID id, TIMER_CH_IDX ch, uint32_t us);
int8_t  hal_timer_set_pwm_pulse_ns(TIMER_ID id, TIMER_CH_IDX ch, uint32_t ns);
int8_t  hal_timer_set_pwm_freq_and_duty(TIMER_ID id, TIMER_CH_IDX ch,
                                        uint32_t hz, uint16_t permille);

/* =========================================================================
 * Input capture
 * ========================================================================= */
int8_t  hal_timer_start_capture(TIMER_ID id, TIMER_CH_IDX ch);
int8_t  hal_timer_stop_capture(TIMER_ID id, TIMER_CH_IDX ch);
int32_t hal_timer_get_capture_value(TIMER_ID id, TIMER_CH_IDX ch);    /* raw counter ticks */
int32_t hal_timer_read_capture_us(TIMER_ID id, TIMER_CH_IDX ch);      /* time in us       */
int32_t hal_timer_read_capture_hz(TIMER_ID id, TIMER_CH_IDX ch);      /* signal frequency */
int8_t  hal_timer_set_ic_edge(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IC_EDGE edge);
int8_t  hal_timer_set_ic_psc(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IC_PSC psc);
int8_t  hal_timer_set_ic_filter(TIMER_ID id, TIMER_CH_IDX ch, uint8_t filter);
int8_t  hal_timer_set_ic_sel(TIMER_ID id, TIMER_CH_IDX ch, TIMER_IC_SEL sel);

/* =========================================================================
 * Complementary output / dead-time / break
 * ========================================================================= */
int8_t  hal_timer_set_dead_time(TIMER_ID id, uint16_t ns);
int16_t hal_timer_get_dead_time(TIMER_ID id);
int8_t  hal_timer_enable_complementary(TIMER_ID id, TIMER_CH_IDX ch, bool enable);
int8_t  hal_timer_set_break(TIMER_ID id, bool enable, TIMER_BREAK_POL pol, uint8_t filter);
int8_t  hal_timer_set_break2(TIMER_ID id, bool enable, TIMER_BREAK_POL pol, uint8_t filter);
int8_t  hal_timer_set_bdtr(TIMER_ID id, TIMER_BDTR_CFG *bdtr);
int8_t  hal_timer_get_bdtr(TIMER_ID id, TIMER_BDTR_CFG *bdtr);
int8_t  hal_timer_force_com_event(TIMER_ID id);   /* force commutation event */
int8_t  hal_timer_set_auto_output(TIMER_ID id, bool enable); /* AOE runtime */

/* =========================================================================
 * Encoder interface
 * ========================================================================= */
int8_t  hal_timer_set_encoder(TIMER_ID id, TIMER_ENCODER_CFG *enc);
int32_t hal_timer_get_encoder_count(TIMER_ID id);
int8_t  hal_timer_set_encoder_count(TIMER_ID id, int32_t count);
int8_t  hal_timer_reset_encoder(TIMER_ID id);
int32_t hal_timer_get_encoder_speed(TIMER_ID id); /* counts per second */

/* =========================================================================
 * One-pulse mode
 * ========================================================================= */
int8_t hal_timer_one_pulse_start(TIMER_ID id, TIMER_CH_IDX ch);

/* =========================================================================
 * Master / slave / cascade
 * ========================================================================= */
int8_t hal_timer_set_master_slave(TIMER_ID id, TIMER_MS_CFG *ms);
int8_t hal_timer_set_trgo(TIMER_ID id, TIMER_TRGO_SRC src);
int8_t hal_timer_set_trigger_src(TIMER_ID id, TIMER_TS_SRC src);
int8_t hal_timer_set_slave_mode(TIMER_ID id, TIMER_SLAVE_MODE mode);

/* =========================================================================
 * Status / error
 * ========================================================================= */
TIMER_STATUS hal_timer_get_status(TIMER_ID id);
TIMER_ERR    hal_timer_get_error(TIMER_ID id);
int8_t       hal_timer_clear_error(TIMER_ID id);

/* =========================================================================
 * Runtime interrupt enable / disable
 * ========================================================================= */
int8_t hal_timer_enable_update_irq(TIMER_ID id, bool enable);
int8_t hal_timer_enable_cc_irq(TIMER_ID id, TIMER_CH_IDX ch, bool enable);
int8_t hal_timer_enable_trigger_irq(TIMER_ID id, bool enable);
int8_t hal_timer_enable_break_irq(TIMER_ID id, bool enable);
int8_t hal_timer_enable_com_irq(TIMER_ID id, bool enable);

/* =========================================================================
 * Interrupt handlers
 * ========================================================================= */
int8_t hal_timer_set_update_handler(TIMER_ID id, TIMER_UPDATE_CB cb, void *arg);
int8_t hal_timer_set_cc_handler(TIMER_ID id, TIMER_CC_CB cb, void *arg);
int8_t hal_timer_set_trigger_handler(TIMER_ID id, TIMER_TRIGGER_CB cb, void *arg);
int8_t hal_timer_set_break_handler(TIMER_ID id, TIMER_BREAK_CB cb, void *arg);
int8_t hal_timer_set_com_handler(TIMER_ID id, TIMER_COM_CB cb, void *arg);
int8_t hal_timer_set_err_handler(TIMER_ID id, TIMER_ERR_CB cb, void *arg);
int8_t hal_timer_set_encoder_handler(TIMER_ID id, TIMER_ENC_CB cb, void *arg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */
#endif /* __HAL_TIMER_H__ */
