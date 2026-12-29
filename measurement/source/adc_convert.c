/*
 * adc_convert.c
 *      Author: ozan
 */

#include "adc_convert.h"

uint32_t adc_convert_raw_to_mv(uint16_t raw, uint32_t vdda_mv)
{
    /* Once carp, sonra bol. Yarim bolen eklemek en yakin sayiya yuvarlar. */
    return (((uint32_t)raw * vdda_mv) + (ADC_CONVERT_FULL_SCALE / 2U))
           / ADC_CONVERT_FULL_SCALE;
}

uint32_t adc_convert_vdda_mv(uint16_t vref_raw, uint16_t vref_cal)
{
    if (vref_raw == 0U) {
        return 0U;              /* sifira bolme olmasin; 0 = gecersiz */
    }
    return ((ADC_CONVERT_VREF_CAL_MV * vref_cal) + (vref_raw / 2U)) / vref_raw;
}
