#ifndef DRV_CLOCK_H_
#define DRV_CLOCK_H_

#include <stdint.h>

typedef enum {
    DRV_CLOCK_OK = 0,
    DRV_CLOCK_ERR_HSE,      /* kristal hazir olmadi */
    DRV_CLOCK_ERR_PLL,      /* PLL kilitlenmedi */
    DRV_CLOCK_ERR_SWITCH    /* PLL'e gecis yapilamadi */
} drv_clock_status_t;

drv_clock_status_t drv_clock_init(void);
uint32_t           drv_clock_get_sysclk_hz(void);

//reset sonrası standart duruma return icin.
void drv_clock_deinit(void);

uint32_t drv_clock_get_hclk_hz(void);
uint32_t drv_clock_get_pclk1_hz(void);
uint32_t drv_clock_get_pclk2_hz(void);
uint32_t drv_clock_get_tim_apb1_hz(void);   /* APB1 timer'larının (TIM2-7, 12-14) saati */

#endif /* DRV_CLOCK_H_ */
