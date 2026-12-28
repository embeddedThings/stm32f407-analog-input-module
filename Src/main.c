/*
 * Asama 0: iskelet ve saat testi. ADC henuz kullanilmiyor.
 *   Yesil LED : her 1 saniyede bir durum degistirir (1 sn yanik, 1 sn sonuk)
 *   Kirmizi LED: saat ayari basarisiz
 */
#include <stdint.h>
#include "board.h"
#include "drv_clock.h"
#include "drv_systick.h"
#include "drv_adc.h"

#include "adc_convert.h"
#include "app_config.h"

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

/* Live Expressions'ta izlemek icin */
volatile clock_test_t g_clock_test;
uint16_t flash_size;
uint32_t chip_id;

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
                                               DRV_ADC_SAMPLE_84_CYCLES);
    }

    drv_systick_init(g_clock_test.hclk_hz);

    uint32_t last_toggle = drv_systick_millis();
    uint32_t last_sample = drv_systick_millis();

    while (1) {
        if ((drv_systick_millis() - last_sample) >= 100U) {
            last_sample += 100U;
            uint16_t raw = 0U;
            g_adc_status = drv_adc_read(BOARD_AIN_ADC, BOARD_AIN_POT_CHANNEL, &raw);
            if (g_adc_status == DRV_ADC_OK) {
                g_adc_raw = raw;
                g_adc_mv  = adc_convert_raw_to_mv(raw, APP_VDDA_MV);
            }
        }
        if ((drv_systick_millis() - last_toggle) >= BLINK_PERIOD_MS) {
            last_toggle += BLINK_PERIOD_MS;   /* gecikme birikmez */
            board_led_toggle(BOARD_LED_GREEN);
            g_clock_test.toggle_count++;
        }
    }
}
