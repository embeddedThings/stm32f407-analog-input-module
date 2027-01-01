#include "test_trigger.h"
#include "drv_adc.h"
#include "drv_systick.h"
#include "drv_sample_timer.h"

#define TEST_WINDOW_MS     1000U    /* olcum suresi */
#define STRESS_BLOCK_MS    20U      /* stimulus: CPU'yu bu kadar tut */
#define COUNT_TOLERANCE    2U       /* acceptance: +/- 2 olcum */

static void block_cpu(uint32_t ms)
{
    const uint32_t start = drv_systick_millis();
    while ((drv_systick_millis() - start) < ms) { }
}

static uint8_t is_close(uint32_t a, uint32_t b)
{
    const uint32_t diff = (a > b) ? (a - b) : (b - a);
    return (diff <= COUNT_TOLERANCE) ? 1U : 0U;
}

static void measure(volatile test_trigger_case_t *c, uint32_t rate_hz, uint32_t block_ms)
{
    uint16_t raw = 0U;
    uint32_t received = 0U;

    /* Hazirla: rafta kalan eski sonucu bosalt, sayaclarin basini not et */
    (void)drv_adc_get_sample(&raw);
    const uint32_t missed_start = drv_adc_get_missed_count();
    const uint32_t start        = drv_systick_millis();

    /* Uygula ve say */
    while ((drv_systick_millis() - start) < TEST_WINDOW_MS) {
        if (drv_adc_get_sample(&raw)) {
            received++;
        }
        block_cpu(block_ms);        /* 0 ise hic beklemez */
    }

    /* Beklenen, gercekte gecen sureden hesaplanir */
    const uint32_t elapsed_ms = drv_systick_millis() - start;
    c->expected = (elapsed_ms * rate_hz) / 1000U;
    c->received = received;
    c->missed   = drv_adc_get_missed_count() - missed_start;
}

/* Zinciri kur: once dinleyen (ADC), sonra vuran (timer) */
static uint8_t setup(uint32_t rate_hz)
{
    if (drv_adc_init(ADC1) != DRV_ADC_OK) { return 0U; }
    drv_adc_enable_vrefint();
    (void)drv_adc_set_sample_time(ADC1, DRV_ADC_CHANNEL_VREFINT,
                                  DRV_ADC_SAMPLE_480_CYCLES);

    if (drv_adc_start_triggered(ADC1, DRV_ADC_CHANNEL_VREFINT) != DRV_ADC_OK) { return 0U; }
    if (drv_sample_timer_init(rate_hz) != DRV_SAMPLE_TIMER_OK) { return 0U; }
    drv_sample_timer_start();
    return 1U;
}

/* Ters sirayla kapat: once vuran, sonra dinleyen */
static void teardown(uint32_t rate_hz)
{
    (void)drv_sample_timer_init(rate_hz);   /* init, timer'i durdurur */
    (void)drv_adc_init(ADC1);               /* timer dinlemeyi kapatir */
}

void test_trigger_run(volatile test_trigger_t *t, uint32_t rate_hz)
{
    t->overall = TEST_FAIL;                 /* aksi kanitlanana kadar FAIL */

    if (!setup(rate_hz)) {
        return;
    }

    /* TRG-01, TRG-02 */
    measure(&t->normal, rate_hz, 0U);
    t->normal.result = ((t->normal.missed == 0U) &&
                        is_close(t->normal.received, t->normal.expected))
                     ? TEST_PASS : TEST_FAIL;

    /* TRG-03 */
    measure(&t->stress, rate_hz, STRESS_BLOCK_MS);
    t->stress.result = ((t->stress.missed > 0U) &&
                        is_close(t->stress.received + t->stress.missed, t->stress.expected))
                     ? TEST_PASS : TEST_FAIL;

    teardown(rate_hz);

    if ((t->normal.result == TEST_PASS) && (t->stress.result == TEST_PASS)) {
        t->overall = TEST_PASS;
    }
}


