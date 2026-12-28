#include "test_clock.h"
#include "stm32f4xx.h"

/*
 * Beklenen degerler BILEREK drv_clock.c'den alinmaz, burada ayrica yazilir.
 * Ayni sabitleri paylassalardi, surucudeki yanlis bir sabit testten gecerdi.
 */
#define EXPECTED_SYSCLK_HZ   168000000UL
#define EXPECTED_PCLK1_HZ     42000000UL
#define EXPECTED_PCLK2_HZ     84000000UL

/* Yalnizca anlamli alanlar karsilastirilir, ayrilmis (reserved) bitler degil */
#define PLL_MASK   (RCC_PLLCFGR_PLLM | RCC_PLLCFGR_PLLN | RCC_PLLCFGR_PLLP | \
                    RCC_PLLCFGR_PLLSRC | RCC_PLLCFGR_PLLQ)
#define PLL_EXPECTED   0x07405408UL     /* HSE, M=8, N=336, P=2, Q=7 */

#define CFGR_MASK  (RCC_CFGR_SW | RCC_CFGR_SWS | RCC_CFGR_HPRE | \
                    RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2)
#define CFGR_EXPECTED  0x0000940AUL     /* PLL secili ve aktif, APB1 /4, APB2 /2 */

#define FLASH_EXPECTED_WS  5UL

void test_clock_run(volatile test_clock_t *t, drv_clock_status_t init_status)
{
    t->init_status = init_status;
    t->sysclk_hz   = drv_clock_get_sysclk_hz();
    t->pclk1_hz    = drv_clock_get_pclk1_hz();
    t->pclk2_hz    = drv_clock_get_pclk2_hz();
    t->rcc_pllcfgr = RCC->PLLCFGR;
    t->rcc_cfgr    = RCC->CFGR;
    t->flash_acr   = FLASH->ACR;

    const uint8_t ok =
        (init_status == DRV_CLOCK_OK) &&
        (t->sysclk_hz == EXPECTED_SYSCLK_HZ) &&
        (t->pclk1_hz  == EXPECTED_PCLK1_HZ) &&
        (t->pclk2_hz  == EXPECTED_PCLK2_HZ) &&
        ((t->rcc_pllcfgr & PLL_MASK)  == PLL_EXPECTED) &&
        ((t->rcc_cfgr    & CFGR_MASK) == CFGR_EXPECTED) &&
        ((t->flash_acr & FLASH_ACR_LATENCY) == FLASH_EXPECTED_WS);

    t->result = ok ? TEST_PASS : TEST_FAIL;
}
