#ifndef TEST_TRIGGER_H_
#define TEST_TRIGGER_H_

#include <stdint.h>
#include "test_result.h"

typedef struct {
    uint32_t      expected;     /* uretilmesi gereken */
    uint32_t      received;     /* teslim alinan */
    uint32_t      missed;       /* kaybolan */
    test_result_t result;
} test_trigger_case_t;

typedef struct {
    test_trigger_case_t normal;     /* TRG-01, TRG-02 */
    test_trigger_case_t stress;     /* TRG-03 */
    test_result_t       overall;
} test_trigger_t;

/* Precondition: timer tetiklemeli ADC ve SysTick calisiyor olmali */
void test_trigger_run(volatile test_trigger_t *t, uint32_t rate_hz);

#endif /* TEST_TRIGGER_H_ */
