#ifndef INCLUDE_BOARD_H_
#define INCLUDE_BOARD_H_

#include <stdint.h>

#include "stm32f4xx.h"

typedef enum {
    BOARD_LED_GREEN = 0,
    BOARD_LED_ORANGE,
    BOARD_LED_RED,
    BOARD_LED_BLUE,
    BOARD_LED_COUNT
} board_led_t;

void    board_init(void);
void    board_led_set(board_led_t led, uint8_t on);
void    board_led_toggle(board_led_t led);
uint8_t board_button_is_pressed(void);

/* Analog giris: potansiyometre orta ucu PA1 = ADC1_IN1 */
#define BOARD_AIN_ADC           ADC1
#define BOARD_AIN_POT_CHANNEL   1U
void board_analog_pins_init(void);

#define BOARD_AIN_GND_CHANNEL   2U   /* PA2 = ADC1_IN2 */

#endif /* INCLUDE_BOARD_H_ */
