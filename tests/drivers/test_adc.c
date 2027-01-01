#include "test_adc.h"
#include "adc_convert.h"
#include "drv_adc.h"
#include <stddef.h>

#define READ_COUNT         16U
#define VDDA_MIN_MV        2850U
#define VDDA_MAX_MV        3150U
#define INVALID_CHANNEL    19U      /* gecerli kanallar 0-18 */

static test_result_t to_result(uint8_t ok)
{
    return ok ? TEST_PASS : TEST_FAIL;
}

void test_adc_run(volatile test_adc_t *t)
{
    uint16_t raw    = 0U;
    uint32_t sum    = 0U;
    uint32_t errors = 0U;

    /* Uyar: ADC'yi kur, VREFINT'i hazirla */
    const drv_adc_status_t init_status = drv_adc_init(ADC1);
    drv_adc_enable_vrefint();
    (void)drv_adc_set_sample_time(ADC1, DRV_ADC_CHANNEL_VREFINT,
                                  DRV_ADC_SAMPLE_480_CYCLES);

    /* Olc */
    for (uint32_t i = 0U; i < READ_COUNT; i++) {
        if (drv_adc_read(ADC1, DRV_ADC_CHANNEL_VREFINT, &raw) == DRV_ADC_OK) {
            sum += raw;
        } else {
            errors++;
        }
    }

    /* DADC-01 */
    t->read_errors = errors;
    t->read_result = to_result((init_status == DRV_ADC_OK) && (errors == 0U));

    /* DADC-02 */
    t->vref_raw     = sum / READ_COUNT;
    t->vdda_mv      = adc_convert_vdda_mv((uint16_t)t->vref_raw, drv_adc_get_vrefint_cal());
    t->value_result = to_result((t->vdda_mv >= VDDA_MIN_MV) && (t->vdda_mv <= VDDA_MAX_MV));

    /* DADC-03 */
    t->param_result = to_result(
        (drv_adc_init(ADC2)                                == DRV_ADC_ERR_PARAM) &&
        (drv_adc_read(ADC1, INVALID_CHANNEL, &raw)         == DRV_ADC_ERR_PARAM) &&
        (drv_adc_read(ADC1, DRV_ADC_CHANNEL_VREFINT, NULL) == DRV_ADC_ERR_PARAM));

    /* DADC-04: timer moduna al, elle okumayi dene */
    (void)drv_adc_start_triggered(ADC1, DRV_ADC_CHANNEL_VREFINT);
    t->busy_result = to_result(
        drv_adc_read(ADC1, DRV_ADC_CHANNEL_VREFINT, &raw) == DRV_ADC_ERR_BUSY);

    /* Temizle: ADC'yi baslangic durumuna dondur */
    (void)drv_adc_init(ADC1);

    t->overall = to_result((t->read_result  == TEST_PASS) &&
                           (t->value_result == TEST_PASS) &&
                           (t->param_result == TEST_PASS) &&
                           (t->busy_result  == TEST_PASS));
}
