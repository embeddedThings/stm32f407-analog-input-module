#ifndef TEST_CLOCK_H_
#define TEST_CLOCK_H_

#include <stdint.h>
#include "drv_clock.h"
#include "test_result.h"

typedef struct {
    drv_clock_status_t init_status;
    uint32_t           sysclk_hz;
    uint32_t           pclk1_hz;
    uint32_t           pclk2_hz;
    uint32_t           rcc_pllcfgr;
    uint32_t           rcc_cfgr;
    uint32_t           flash_acr;
    test_result_t      result;      /* BU-06 */
} test_clock_t;

/* drv_clock_init() sonrasinda, onun donus degeriyle cagrilir */
void test_clock_run(volatile test_clock_t *t, drv_clock_status_t init_status);

#endif /* TEST_CLOCK_H_ */
