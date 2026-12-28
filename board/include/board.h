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

/* CAN1: PD0 = CAN1_RX <- MCP2551 RXD, PD1 = CAN1_TX -> MCP2551 TXD (AF9) */
void board_can_pins_init(void);

#endif /* INCLUDE_BOARD_H_ */
