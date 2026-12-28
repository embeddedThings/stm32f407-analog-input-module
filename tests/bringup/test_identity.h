#ifndef TEST_IDENTITY_H_
#define TEST_IDENTITY_H_

#include <stdint.h>
#include "test_result.h"

typedef struct {
    uint32_t      dev_id;       /* beklenen 0x413 (STM32F405/407) */
    uint32_t      rev_id;       /* silikon revizyonu, yalnizca kayit icin */
    uint32_t      flash_kb;     /* beklenen 1024 */
    uint32_t      uid[3];       /* 96 bit benzersiz kimlik: kartin izlenebilirligi */
    test_result_t dev_result;   /* BU-04 */
    test_result_t flash_result; /* BU-05 */
} test_identity_t;

void test_identity_run(volatile test_identity_t *t);

#endif /* TEST_IDENTITY_H_ */
