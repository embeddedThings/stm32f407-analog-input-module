/*
 * board.c
 *
 *      Author: ozan
 */

//this sheet has been organized according to STM32F407vgt discovery board

#include "board.h"
#include "drv_gpio.h"

#define BOARD_CAN_PORT     GPIOD
#define BOARD_CAN_RX_PIN   0U
#define BOARD_CAN_TX_PIN   1U
#define BOARD_CAN_AF       9U   /* RM0090 / DS8626 AF tablosu: PD0/PD1 AF9 = CAN1 */

typedef struct {
    GPIO_TypeDef *port;
    uint8_t       pin;
} board_pin_t;

static const board_pin_t s_leds[BOARD_LED_COUNT] = {
    [BOARD_LED_GREEN]  = { GPIOD, 12U },
    [BOARD_LED_ORANGE] = { GPIOD, 13U },
    [BOARD_LED_RED]    = { GPIOD, 14U },
    [BOARD_LED_BLUE]   = { GPIOD, 15U },
};

static const board_pin_t s_button = { GPIOA, 0U };

void board_init(void)
{
    for (uint32_t i = 0; i < BOARD_LED_COUNT; i++) {
        drv_gpio_config(s_leds[i].port, s_leds[i].pin,
                        DRV_GPIO_MODE_OUTPUT, DRV_GPIO_PULL_NONE);
        drv_gpio_write(s_leds[i].port, s_leds[i].pin, 0U);
    }
    drv_gpio_config(s_button.port, s_button.pin,
                    DRV_GPIO_MODE_INPUT, DRV_GPIO_PULL_NONE);
}

void board_led_set(board_led_t led, uint8_t on)
{
    if (led >= BOARD_LED_COUNT) { return; }
    drv_gpio_write(s_leds[led].port, s_leds[led].pin, on);
}

void board_led_toggle(board_led_t led)
{
    if (led >= BOARD_LED_COUNT) { return; }
    drv_gpio_toggle(s_leds[led].port, s_leds[led].pin);
}

uint8_t board_button_is_pressed(void)
{
    return drv_gpio_read(s_button.port, s_button.pin);
}


void board_can_pins_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    (void)RCC->AHB1ENR;          /* Saat aktif olsun diye geri okuma */

    /* Önce AF numarası, SONRA mod. Tersi olursa pin bir an yanlış
       fonksiyonda kalır; TX'te bus'a sahte bir dominant darbe gidebilir. */
    drv_gpio_set_af(BOARD_CAN_PORT, BOARD_CAN_TX_PIN, BOARD_CAN_AF);
    drv_gpio_set_af(BOARD_CAN_PORT, BOARD_CAN_RX_PIN, BOARD_CAN_AF);

    /* 500 kbit/s için yüksek hız gerekmez; yavaş kenar = daha az EMI */
    drv_gpio_set_speed(BOARD_CAN_PORT, BOARD_CAN_TX_PIN, DRV_GPIO_SPEED_MEDIUM);

    drv_gpio_config(BOARD_CAN_PORT, BOARD_CAN_TX_PIN, DRV_GPIO_MODE_AF, DRV_GPIO_PULL_NONE);

    /* RX'te dahili pull-up YOK: MCP2551 5V ile çalışıyor ve RXD çıkışı ~5V.
       FT pinin VDD'nin üstünde gerilime dayanabilmesi için dahili
       pull-up/pull-down kapalı olmalı (DS8626, FT pin notu). */
    drv_gpio_config(BOARD_CAN_PORT, BOARD_CAN_RX_PIN, DRV_GPIO_MODE_AF, DRV_GPIO_PULL_NONE);
}



