/*
 * drv_adc.h
 *      Author: ozan
 */

#ifndef INCLUDE_DRV_ADC_H_
#define INCLUDE_DRV_ADC_H_

#include <stdint.h>
#include "stm32f4xx.h"

/* Dahili ~1,21 V referans: yalnizca ADC1, kanal 17 */
#define DRV_ADC_CHANNEL_VREFINT   17U

typedef enum {
    DRV_ADC_OK = 0,
    DRV_ADC_ERR_PARAM,      /* gecersiz parametre */
    DRV_ADC_ERR_CLOCK,       /* uygun bolucu bulunamadi */
	DRV_ADC_ERR_TIMEOUT,     /* olcum beklenen surede bitmedi */
	DRV_ADC_ERR_BUSY        /* ADC su an timer tarafindan kullaniliyor */
} drv_adc_status_t;

/* Sayilar, SMPR register'ina yazilan 3 bitlik kodlardir */
typedef enum {
    DRV_ADC_SAMPLE_3_CYCLES   = 0,
    DRV_ADC_SAMPLE_15_CYCLES  = 1,
    DRV_ADC_SAMPLE_28_CYCLES  = 2,
    DRV_ADC_SAMPLE_56_CYCLES  = 3,
    DRV_ADC_SAMPLE_84_CYCLES  = 4,
    DRV_ADC_SAMPLE_112_CYCLES = 5,
    DRV_ADC_SAMPLE_144_CYCLES = 6,
    DRV_ADC_SAMPLE_480_CYCLES = 7
} drv_adc_sample_time_t;

/* drv_clock_init() SONRASINDA cagrilmalidir */
drv_adc_status_t drv_adc_init(ADC_TypeDef *adc);

drv_adc_status_t drv_adc_set_sample_time(ADC_TypeDef *adc, uint8_t channel,
                                         drv_adc_sample_time_t sample_time);

drv_adc_status_t drv_adc_read(ADC_TypeDef *adc, uint8_t channel, uint16_t *raw);

void drv_adc_enable_vrefint(void);

uint16_t drv_adc_get_vrefint_cal(void);

/* Her TIM3 vurusunda bu kanali olcer */
drv_adc_status_t drv_adc_start_triggered(ADC_TypeDef *adc, uint8_t channel);

/* Yeni sonuc varsa *raw'a yazar ve 1 doner */
uint8_t drv_adc_get_sample(uint16_t *raw);

uint32_t drv_adc_get_missed_count(void);


#endif /* INCLUDE_DRV_ADC_H_ */
