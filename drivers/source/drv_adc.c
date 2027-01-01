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

/* Datasheet, "Embedded reference voltage": tSTART maks. 10 us */
#define ADC_VREFINT_START_US   10U

/* Fabrika kalibrasyonu: VDDA = 3,3 V ve 30 C'de okunmus ham deger */
#define ADC_VREFINT_CAL_ADDR   0x1FFF7A2AUL

#define ADC_EXTSEL_TIM3_TRGO   8U    /* ADC_CR2 EXTSEL: 1000 = TIM3 TRGO */
#define ADC_IRQ_PRIORITY       5U

static volatile uint16_t s_sample;
static volatile uint8_t  s_sample_ready;
static volatile uint32_t s_missed_count;   /* alinmadan ustune yazilan sonuc */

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

static void adc_wait_us(uint32_t us)
{
    /* Gercek bekleme istenenden uzundur; alt sinir garantidir */
    volatile uint32_t n = (drv_clock_get_hclk_hz() / 1000000U) * us;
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
    adc_wait_us(ADC_STAB_TIME_US);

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

    /* Timer olcum yaparken araya girip kanali degistirme */
    if ((adc->CR2 & ADC_CR2_EXTEN) != 0U) {
        return DRV_ADC_ERR_BUSY;
    }

    adc->SQR3 = channel;            /*  ilk sıraya bu kanalı yaz */
    adc->SR   = ~ADC_SR_EOC;        /*     eski "bitti" bayragini sil */
    adc->CR2 |= ADC_CR2_SWSTART;    /* ADC ölçümü baslatılır */

    uint32_t n = ADC_EOC_WAIT_LIMIT;    /* bitmesini bekle */
    while (((adc->SR & ADC_SR_EOC) == 0U) && (n > 0U)) {
        n--;
    }
    if ((adc->SR & ADC_SR_EOC) == 0U) {
        return DRV_ADC_ERR_TIMEOUT;
    }

    *raw = (uint16_t)adc->DR;       /*ADC ölçümü okunur; EOC kendiliginden silinir */
    return DRV_ADC_OK;
}

void drv_adc_enable_vrefint(void)
{
    ADC->CCR |= ADC_CCR_TSVREFE;    /* kanal 17'yi iceride ADC1'e bagla */
    adc_wait_us(ADC_VREFINT_START_US);
}

uint16_t drv_adc_get_vrefint_cal(void)
{
    return *(const volatile uint16_t *)ADC_VREFINT_CAL_ADDR;
}

drv_adc_status_t drv_adc_start_triggered(ADC_TypeDef *adc, uint8_t channel)
{
    if ((adc != ADC1) || (channel > ADC_CHANNEL_MAX)) {
        return DRV_ADC_ERR_PARAM;
    }

    s_sample_ready = 0U;
    adc->SQR3 = channel;
    adc->SR   = ~ADC_SR_EOC;
    adc->CR1 |= ADC_CR1_EOCIE;      /* olcum bitince kesme iste */

    adc->CR2  = (adc->CR2 & ~(ADC_CR2_EXTSEL | ADC_CR2_EXTEN))
              | (ADC_EXTSEL_TIM3_TRGO << ADC_CR2_EXTSEL_Pos)  /* kimi dinle? */
              | ADC_CR2_EXTEN_0;                              /* dinlemeyi ac */

    NVIC_SetPriority(ADC_IRQn, ADC_IRQ_PRIORITY);
    NVIC_EnableIRQ(ADC_IRQn);
    return DRV_ADC_OK;
}

void ADC_IRQHandler(void)
{
    if ((ADC1->SR & ADC_SR_EOC) != 0U) {

        /* 1. Onceki sonuc hala rafta mi? Oyleyse simdi kaybolacak */
        if (s_sample_ready != 0U) {
            s_missed_count++;
        }

        /* 2. Yeni sonucu rafa koy (DR okununca EOC silinir) */
        s_sample = (uint16_t)ADC1->DR;

        /* 3. "Yeni var" bayragini kaldir */
        s_sample_ready = 1U;
    }
}

uint8_t drv_adc_get_sample(uint16_t *raw)
{
    if ((raw == NULL) || (s_sample_ready == 0U)) {  /* ilk kontrol = sonucu koyacağım yer bellekte geçerli bir bölge mi ? ikinci kontrol = yeni veri var mı*/
        return 0U;
    }
    s_sample_ready = 0U;
    *raw = s_sample;
    return 1U;
}

uint32_t drv_adc_get_missed_count(void)
{
    return s_missed_count;
}


