/*
 * drv_sample_timer.h
 *      Author: ozan
 */

#ifndef INCLUDE_DRV_SAMPLE_TIMER_H_
#define INCLUDE_DRV_SAMPLE_TIMER_H_

#include <stdint.h>

typedef enum {
    DRV_SAMPLE_TIMER_OK = 0,
    DRV_SAMPLE_TIMER_ERR_PARAM
} drv_sample_timer_status_t;

drv_sample_timer_status_t drv_sample_timer_init(uint32_t rate_hz);
void    drv_sample_timer_start(void);	  /* ilk vurusu gerceklestirme*/
uint8_t drv_sample_timer_elapsed(void);   /* vurus olduysa 1 doner */

#endif /* INCLUDE_DRV_SAMPLE_TIMER_H_ */
