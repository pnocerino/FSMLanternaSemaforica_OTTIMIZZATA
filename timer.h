#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>
#include "lptim.h" // Includi la libreria corretta generata da CubeMX

#define TIMER_OK  (0)
#define TIMER_ERR (-1)

typedef struct timer_s {
    LPTIM_HandleTypeDef* hlptim; // Cambiato da TIM_HandleTypeDef
    uint8_t running;
    uint8_t elapsed;
    uint32_t in_frequency;
    uint32_t prescaler_div;      // Il divisore effettivo (es. 1, 2, 4... 128)
    uint32_t current_period;     // Memorizza il valore ARR da passare allo start
} timer_t;

// Prototipi aggiornati
int8_t timer_init(timer_t* timer, LPTIM_HandleTypeDef* handler, uint32_t frequency, uint32_t prescaler_div);
int8_t timer_start(timer_t* timer);
int8_t timer_stop(timer_t* timer);
int8_t timer_reset(timer_t* timer);
int8_t timer_is_running(timer_t* timer);
int8_t timer_is_elapsed(timer_t* timer);
int8_t timer_is_myhandler(timer_t* timer, LPTIM_HandleTypeDef* handler);
int8_t timer_set_period(timer_t* timer, uint16_t period);
int8_t timer_period_elapsed(timer_t* timer, LPTIM_HandleTypeDef* handler);

#endif /* TIMER_H */
