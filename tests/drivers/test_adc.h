#ifndef TEST_ADC_H_
#define TEST_ADC_H_

#include <stdint.h>
#include "test_result.h"

typedef struct {
    uint32_t      read_errors;
    uint32_t      vref_raw;         /* 16 okumanin ortalamasi */
    uint32_t      vdda_mv;
    test_result_t read_result;      /* DADC-01 */
    test_result_t value_result;     /* DADC-02 */
    test_result_t param_result;     /* DADC-03 */
    test_result_t busy_result;      /* DADC-04 */
    test_result_t overall;
} test_adc_t;

void test_adc_run(volatile test_adc_t *t);

#endif /* TEST_ADC_H_ */
