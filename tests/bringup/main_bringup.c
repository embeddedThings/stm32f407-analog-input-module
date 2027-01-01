/*
 * Bring-up test programi (yalnizca "Bringup" derleme ayarinda derlenir).
 *
 *   Yesil LED 1 sn'de bir degisiyor : tum otomatik testler PASS
 *   Kirmizi LED surekli yanik       : en az bir test FAIL
 *   Ayrinti                         : Live Expressions -> g_bringup
 */
#include <stdint.h>
#include "board.h"
#include "drv_clock.h"
#include "drv_systick.h"
#include "test_clock.h"
#include "test_identity.h"
#include "test_result.h"

#include "test_sample_timer.h"

#include "test_adc.h"

#include "test_trigger.h"

#define BLINK_PERIOD_MS   1000U

typedef struct {
    test_result_t   overall;
    test_identity_t identity;   /* BU-04, BU-05 */
    test_clock_t    clock;      /* BU-06 */
} bringup_report_t;

volatile bringup_report_t g_bringup;

volatile test_sample_timer_t g_test_timer;

volatile test_adc_t g_test_adc;

volatile test_trigger_t g_test_trigger;

int main(void)
{
    board_init();

    const drv_clock_status_t clock_status = drv_clock_init();

    /* Bir test kalsa bile digerleri calisir: tek seferde tum tabloyu gorelim */
    test_identity_run(&g_bringup.identity);
    test_clock_run(&g_bringup.clock, clock_status);

    const uint8_t all_pass =
        (g_bringup.identity.dev_result   == TEST_PASS) &&
        (g_bringup.identity.flash_result == TEST_PASS) &&
        (g_bringup.clock.result          == TEST_PASS);
    g_bringup.overall = all_pass ? TEST_PASS : TEST_FAIL;

    if (!all_pass) {
        board_led_set(BOARD_LED_RED, 1U);
        while (1) { }
    }

    drv_systick_init(drv_clock_get_hclk_hz());

    /* Bring-up gecti, sira surucu testlerinde. Ilk FAIL'de dur. */
    test_sample_timer_run(&g_test_timer);
    if (g_test_timer.overall != TEST_PASS) {
        board_led_set(BOARD_LED_RED, 1U);
        while (1) { }
    }

    test_adc_run(&g_test_adc);
    if (g_test_adc.overall != TEST_PASS) {
        board_led_set(BOARD_LED_RED, 1U);
        while (1) { }
    }

    test_trigger_run(&g_test_trigger, 1000U);
    if (g_test_trigger.overall != TEST_PASS) {
        board_led_set(BOARD_LED_RED, 1U);
        while (1) { }
    }

    uint32_t last_toggle = drv_systick_millis();

    while (1) {
        if ((drv_systick_millis() - last_toggle) >= BLINK_PERIOD_MS) {
            last_toggle += BLINK_PERIOD_MS;
            board_led_toggle(BOARD_LED_GREEN);
        }
    }
}
