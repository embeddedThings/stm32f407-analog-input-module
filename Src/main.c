#include <stdint.h>
#include "board.h"
#include "drv_clock.h"
#include "drv_systick.h"
#include "drv_adc.h"

#include "adc_convert.h"
#include "app_config.h"

#include "drv_sample_timer.h"

#define BLINK_PERIOD_MS   1000U

typedef struct {
    drv_clock_status_t status;
    uint32_t sysclk_hz;
    uint32_t hclk_hz;
    uint32_t pclk1_hz;
    uint32_t pclk2_hz;
    uint32_t toggle_count;
} clock_test_t;

volatile drv_adc_status_t g_adc_status;
volatile uint16_t g_adc_raw;
volatile uint32_t g_adc_mv;
volatile uint16_t g_vref_raw;

volatile uint16_t g_vref_cal;
volatile uint32_t g_vdda_mv = APP_VDDA_MV;   /* ilk olcume kadar baslangic degeri */

volatile uint32_t g_sample_rate;   /* 1 saniyede sayilan vurus */

volatile uint32_t g_missed_rate;   /* saniyede kaybolan sonuc */

/* Live Expressions'ta izlemek icin */
volatile clock_test_t g_clock_test;

int main(void)
{
    board_init();
    board_analog_pins_init();

    g_clock_test.status    = drv_clock_init();
    g_clock_test.sysclk_hz = drv_clock_get_sysclk_hz();
    g_clock_test.hclk_hz   = drv_clock_get_hclk_hz();
    g_clock_test.pclk1_hz  = drv_clock_get_pclk1_hz();
    g_clock_test.pclk2_hz  = drv_clock_get_pclk2_hz();

    if (g_clock_test.status != DRV_CLOCK_OK) {
        board_led_set(BOARD_LED_RED, 1U);
        while (1) { }
    }

    g_adc_status = drv_adc_init(BOARD_AIN_ADC);

    if (g_adc_status == DRV_ADC_OK) {
        g_adc_status = drv_adc_set_sample_time(BOARD_AIN_ADC, BOARD_AIN_POT_CHANNEL,
                                               DRV_ADC_SAMPLE_480_CYCLES);
    }

    if (g_adc_status == DRV_ADC_OK) {
        drv_adc_enable_vrefint();
        g_vref_cal = drv_adc_get_vrefint_cal();		//kalibrasyon değeri -> 1494
        g_adc_status = drv_adc_set_sample_time(BOARD_AIN_ADC, DRV_ADC_CHANNEL_VREFINT,
                                               DRV_ADC_SAMPLE_480_CYCLES);
    }

    drv_systick_init(g_clock_test.hclk_hz);

    /* Cetveli acilista bir kez olc (timer baslamadan once) */
    uint16_t raw = 0U;
    if (drv_adc_read(BOARD_AIN_ADC, DRV_ADC_CHANNEL_VREFINT, &raw) == DRV_ADC_OK) {
        g_vref_raw = raw;
        const uint32_t vdda = adc_convert_vdda_mv(raw, g_vref_cal);
        if (vdda != 0U) {
            g_vdda_mv = vdda;
        }
    }

    /* Once ADC dinlemeye gecsin, sonra timer vurmaya baslasin */
    if (g_adc_status == DRV_ADC_OK) {
        g_adc_status = drv_adc_start_triggered(BOARD_AIN_ADC, BOARD_AIN_POT_CHANNEL);
    }

    if (drv_sample_timer_init(APP_SAMPLE_RATE_HZ) == DRV_SAMPLE_TIMER_OK) {
        drv_sample_timer_start();
    }

    uint32_t last_missed = 0U;
    uint32_t sample_count = 0U;


    uint32_t last_rate    = drv_systick_millis();
    uint32_t last_toggle  = drv_systick_millis();

    while (1) {
//    	for (volatile uint32_t i = 0U; i < 200000U; i++) { }

        if (drv_adc_get_sample(&raw)) {
            g_adc_raw = raw;
            g_adc_mv  = adc_convert_raw_to_mv(raw, g_vdda_mv);
            sample_count++;
        }

        if ((drv_systick_millis() - last_rate) >= 1000U) {
            last_rate += 1000U;
            g_sample_rate = sample_count;
            sample_count = 0U;

            const uint32_t missed = drv_adc_get_missed_count();
            g_missed_rate = missed - last_missed;   /* bu saniye kaybolan */
            last_missed   = missed;
        }

        if ((drv_systick_millis() - last_toggle) >= BLINK_PERIOD_MS) {
            last_toggle += BLINK_PERIOD_MS;
            board_led_toggle(BOARD_LED_GREEN);
        }
    }
}
