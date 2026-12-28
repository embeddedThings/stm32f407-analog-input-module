#include "test_identity.h"
#include "stm32f4xx.h"

#define EXPECTED_DEV_ID      0x413U
#define EXPECTED_FLASH_KB    1024U

void test_identity_run(volatile test_identity_t *t)
{
    const uint32_t idcode = DBGMCU->IDCODE;     /* 32 bit okuma */
    const volatile uint32_t *uid = (const volatile uint32_t *)UID_BASE;

    t->dev_id   = (idcode & DBGMCU_IDCODE_DEV_ID) >> DBGMCU_IDCODE_DEV_ID_Pos;
    t->rev_id   = (idcode & DBGMCU_IDCODE_REV_ID) >> DBGMCU_IDCODE_REV_ID_Pos;
    t->flash_kb = *(const volatile uint16_t *)FLASHSIZE_BASE;
    for (uint32_t i = 0U; i < 3U; i++) {
        t->uid[i] = uid[i];
    }

    t->dev_result   = (t->dev_id == EXPECTED_DEV_ID)     ? TEST_PASS : TEST_FAIL;
    t->flash_result = (t->flash_kb == EXPECTED_FLASH_KB) ? TEST_PASS : TEST_FAIL;
}
