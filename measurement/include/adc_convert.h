/*
 * adc_convert.h
 *      Author: ozan
 */

#ifndef INCLUDE_ADC_CONVERT_H_
#define INCLUDE_ADC_CONVERT_H_

#include <stdint.h>

#define ADC_CONVERT_FULL_SCALE   4095U   /* 12 bit: 2^12 - 1 */

uint32_t adc_convert_raw_to_mv(uint16_t raw, uint32_t vdda_mv);



#define ADC_CONVERT_VREF_CAL_MV   3300U   /* kalibrasyon bu beslemede yapildi */

uint32_t adc_convert_vdda_mv(uint16_t vref_raw, uint16_t vref_cal);

#endif /* INCLUDE_ADC_CONVERT_H_ */
