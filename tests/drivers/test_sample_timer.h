#ifndef TEST_SAMPLE_TIMER_H_
#define TEST_SAMPLE_TIMER_H_

#include <stdint.h>
#include "test_result.h"

typedef struct {
    uint32_t      ticks_1000;
    uint32_t      ticks_500;
    test_result_t rate_result;      /* TIM-01 */
    test_result_t scale_result;     /* TIM-02 */
    test_result_t limit_result;     /* TIM-03 */
    test_result_t overall;
} test_sample_timer_t;

void test_sample_timer_run(volatile test_sample_timer_t *t);

#endif /* TEST_SAMPLE_TIMER_H_ */
