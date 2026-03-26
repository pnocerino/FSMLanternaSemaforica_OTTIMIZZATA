#include <stdint.h>
#include "lptim.h"
#include "timer.h"

int8_t timer_init(timer_t *timer, LPTIM_HandleTypeDef *handler,
		uint32_t frequency, uint32_t prescaler_div) {
	int8_t res = TIMER_ERR;
	if (timer && handler) {
		timer->hlptim = handler;
		timer->running = 0;
		timer->elapsed = 0;
		timer->in_frequency = frequency;
		timer->prescaler_div = prescaler_div;
		timer->current_period = 0xFFFF;
		res = TIMER_OK;
	}
	return res;
}

int8_t timer_start(timer_t *timer) {
	int8_t res = TIMER_ERR;
	if (timer) {
		timer->running = 1;
		timer->elapsed = 0;
		if (HAL_LPTIM_Counter_Start_IT(timer->hlptim, timer->current_period)
				== HAL_OK) {
			res = TIMER_OK;
		}
	}
	return res;
}

int8_t timer_stop(timer_t *timer) {
	int8_t res = TIMER_ERR;
	if (timer) {
		timer->running = 0;
		timer->elapsed = 0;
		HAL_LPTIM_Counter_Stop_IT(timer->hlptim);
		res = TIMER_OK;
	}
	return res;
}

int8_t timer_reset(timer_t *timer) {
	int8_t res = TIMER_ERR;
	if (timer) {
		timer->running = 0;
		timer->elapsed = 0;
		HAL_LPTIM_Counter_Stop_IT(timer->hlptim);
		res = TIMER_OK;
	}
	return res;
}

int8_t timer_is_running(timer_t *timer) {
	int8_t res = 0;
	if (timer) {
		res = timer->running;
	}
	return res;
}

int8_t timer_is_elapsed(timer_t *timer) {
	int8_t res = 0;
	if (timer) {
		res = timer->elapsed;
	}
	return res;
}

int8_t timer_is_myhandler(timer_t *timer, LPTIM_HandleTypeDef *handler) {
	int8_t res = TIMER_ERR;
	if (timer && handler) {
		if (handler->Instance == timer->hlptim->Instance) {
			res = TIMER_OK;
		}
	}
	return res;
}

int8_t timer_set_period(timer_t *timer, uint16_t period) {
	int8_t res = TIMER_ERR;

	if (timer) {
		timer->current_period = ((period * timer->in_frequency)
				/ timer->prescaler_div) - 1;

		if (timer->current_period > 0xFFFF) {
			timer->current_period = 0xFFFF;
		}
		res = TIMER_OK;
	}
	return res;
}

int8_t timer_period_elapsed(timer_t *timer, LPTIM_HandleTypeDef *handler) {
	int8_t res = TIMER_ERR;

	if (timer_is_myhandler(timer, handler) == TIMER_OK) {
		timer->running = 0;
		timer->elapsed = 1;

		timer_stop(timer);

		res = TIMER_OK;
	}

	return res;
}
