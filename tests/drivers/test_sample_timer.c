#include "test_sample_timer.h"
#include "drv_sample_timer.h"
#include "drv_systick.h"

#define TEST_WINDOW_MS     1000U
#define COUNT_TOLERANCE    2U

/* Verilen hizda baslat, 1 saniye boyunca vuruslari say */
static uint32_t count_ticks(uint32_t rate_hz)
{
    uint32_t ticks = 0U;

    if (drv_sample_timer_init(rate_hz) != DRV_SAMPLE_TIMER_OK) {
        return 0U;
    }
    drv_sample_timer_start();

    const uint32_t start = drv_systick_millis();
    while ((drv_systick_millis() - start) < TEST_WINDOW_MS) {
        if (drv_sample_timer_elapsed()) {
            ticks++;
        }
    }
    return ticks;
}

static test_result_t check_count(uint32_t measured, uint32_t expected)
{
    const uint32_t diff = (measured > expected) ? (measured - expected)
                                                : (expected - measured);
    return (diff <= COUNT_TOLERANCE) ? TEST_PASS : TEST_FAIL;
}

void test_sample_timer_run(volatile test_sample_timer_t *t)
{
    /* TIM-01 */
    t->ticks_1000  = count_ticks(1000U);
    t->rate_result = check_count(t->ticks_1000, 1000U);

    /* TIM-02 */
    t->ticks_500    = count_ticks(500U);
    t->scale_result = check_count(t->ticks_500, 500U);

    /* TIM-03 */
    const uint8_t limits_ok =
        (drv_sample_timer_init(15U)    == DRV_SAMPLE_TIMER_ERR_PARAM) &&
        (drv_sample_timer_init(16U)    == DRV_SAMPLE_TIMER_OK) &&
        (drv_sample_timer_init(10000U) == DRV_SAMPLE_TIMER_OK) &&
        (drv_sample_timer_init(10001U) == DRV_SAMPLE_TIMER_ERR_PARAM);
    t->limit_result = limits_ok ? TEST_PASS : TEST_FAIL;

    const uint8_t all_pass = (t->rate_result  == TEST_PASS) &&
                             (t->scale_result == TEST_PASS) &&
                             (t->limit_result == TEST_PASS);
    t->overall = all_pass ? TEST_PASS : TEST_FAIL;
}
