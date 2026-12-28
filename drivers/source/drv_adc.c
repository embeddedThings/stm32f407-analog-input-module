/*
 * drv_adc.c
 *      Author: ozan
 */

#include "drv_adc.h"
#include "drv_clock.h"
#include <stddef.h>

/* Datasheet, "12-bit ADC characteristics": fADC maks. */
#define ADC_CLOCK_MAX_HZ   36000000UL

/* Ayni tablo, tSTAB: ADON'dan sonra oturma suresi maks. 3 us */
#define ADC_STAB_TIME_US   3U

#define ADC_CHANNEL_MAX      18U
#define ADC_EOC_WAIT_LIMIT   20000U   /* normal olcumun cok ustunde */

static drv_adc_status_t adc_set_prescaler(void)
{
    const uint32_t pclk2 = drv_clock_get_pclk2_hz();

    /* ADCPRE kodu 0,1,2,3 -> bolucu 2,4,6,8 */
    for (uint32_t code = 0U; code < 4U; code++) {
        const uint32_t divider = 2U * (code + 1U);
        if ((pclk2 / divider) <= ADC_CLOCK_MAX_HZ) {
            ADC->CCR = (ADC->CCR & ~ADC_CCR_ADCPRE) | (code << ADC_CCR_ADCPRE_Pos);
            return DRV_ADC_OK;
        }
    }
    return DRV_ADC_ERR_CLOCK;
}

static void adc_wait_stabilization(void)
{
    /* 168 MHz'de 1 us = 168 cevrim. Her tur birkac cevrim surdugu icin
     * gercek bekleme 3 us'den uzundur; guvenli taraftayiz. */
    volatile uint32_t n = (drv_clock_get_hclk_hz() / 1000000U) * ADC_STAB_TIME_US;
    while (n > 0U) {
        n--;
    }
}

drv_adc_status_t drv_adc_init(ADC_TypeDef *adc)
{
    if (adc != ADC1) {              /* simdilik yalnizca ADC1 */
        return DRV_ADC_ERR_PARAM;
    }

    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
    (void)RCC->APB2ENR;             /* saatin oturmasi icin geri oku */

    const drv_adc_status_t status = adc_set_prescaler();
    if (status != DRV_ADC_OK) {
        return status;
    }

    /* ADC kapaliyken ayarla */
    adc->CR2  = 0U;     /* kapali, tek olcum, sonuc saga dayali */
    adc->CR1  = 0U;     /* 12 bit, scan kapali, kesme yok */
    adc->SQR1 = 0U;     /* L=0 -> sirada 1 olcum var */

    /* Ac ve oturmasini bekle */
    adc->CR2 |= ADC_CR2_ADON;
    adc_wait_stabilization();

    return DRV_ADC_OK;
}

drv_adc_status_t drv_adc_set_sample_time(ADC_TypeDef *adc, uint8_t channel,
                                         drv_adc_sample_time_t sample_time)
{
    if ((adc != ADC1) || (channel > ADC_CHANNEL_MAX)) {
        return DRV_ADC_ERR_PARAM;
    }

    /* Kanal basina 3 bit. SMPR2: kanal 0-9, SMPR1: kanal 10-18 */
    if (channel <= 9U) {
        const uint32_t shift = (uint32_t)channel * 3U;
        adc->SMPR2 = (adc->SMPR2 & ~(7UL << shift)) | ((uint32_t)sample_time << shift);
    } else {
        const uint32_t shift = ((uint32_t)channel - 10U) * 3U;
        adc->SMPR1 = (adc->SMPR1 & ~(7UL << shift)) | ((uint32_t)sample_time << shift);
    }
    return DRV_ADC_OK;
}

drv_adc_status_t drv_adc_read(ADC_TypeDef *adc, uint8_t channel, uint16_t *raw)
{
    if ((adc != ADC1) || (channel > ADC_CHANNEL_MAX) || (raw == NULL)) {
        return DRV_ADC_ERR_PARAM;
    }

    adc->SQR3 = channel;            /* 8.  hangi kanal? */
    adc->SR   = ~ADC_SR_EOC;        /*     eski "bitti" bayragini sil */
    adc->CR2 |= ADC_CR2_SWSTART;    /* 9.  baslat */

    uint32_t n = ADC_EOC_WAIT_LIMIT;    /* 10. bitmesini bekle */
    while (((adc->SR & ADC_SR_EOC) == 0U) && (n > 0U)) {
        n--;
    }
    if ((adc->SR & ADC_SR_EOC) == 0U) {
        return DRV_ADC_ERR_TIMEOUT;
    }

    *raw = (uint16_t)adc->DR;       /* 11. oku; EOC kendiliginden silinir */
    return DRV_ADC_OK;
}


