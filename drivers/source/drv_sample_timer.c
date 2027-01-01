/*
 * drv_sample_timer.c
 *      Author: ozan
 */

#include "drv_sample_timer.h"
#include "drv_clock.h"
#include "stm32f4xx.h"

#define TIMER_COUNT_HZ   1000000UL   /* 1 sayim = 1 us */
#define RATE_MIN_HZ      16U         /* altinda ARR 16 bite sigmaz */
#define RATE_MAX_HZ      10000U

drv_sample_timer_status_t drv_sample_timer_init(uint32_t rate_hz)
{
    if ((rate_hz < RATE_MIN_HZ) || (rate_hz > RATE_MAX_HZ)) {
        return DRV_SAMPLE_TIMER_ERR_PARAM;
    }

    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    (void)RCC->APB1ENR;

    TIM3->CR1 = 0U;                                              /* durdur */
    TIM3->PSC = (drv_clock_get_tim_apb1_hz() / TIMER_COUNT_HZ - 1U) ;
    TIM3->ARR = (TIMER_COUNT_HZ / rate_hz) - 1U;
    TIM3->CR2 = TIM_CR2_MMS_1;    /* her dolusta disariya vurus (TRGO) ver */
    TIM3->EGR = TIM_EGR_UG;       /* PSC degerini hemen yukle */
    TIM3->SR  = 0U;               /* UG'nin olusturdugu bayragi sil */

    return DRV_SAMPLE_TIMER_OK;
}

void drv_sample_timer_start(void)
{
    TIM3->CR1 |= TIM_CR1_CEN;
}

uint8_t drv_sample_timer_elapsed(void)
{
    if ((TIM3->SR & TIM_SR_UIF) == 0U) {
        return 0U;
    }
    TIM3->SR = ~TIM_SR_UIF;       /* 0 yazilan bit silinir, EOC'deki gibi */
    return 1U;
}
