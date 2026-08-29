/*
 * Copyright 2016-2026 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file    RGB LED Blinking.c
 * @brief   Application entry point.
 */
#include <stdio.h>
#include "board.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"

/* TODO: insert other include files here. */
#include "fsl_gpio.h"
#include "fsl_port.h"
#include "fsl_clock.h"
#include "delay.h"
/* TODO: insert other definitions and declarations here. */
#define DELAY 2000
/*
 * @brief   Application entry point.
 */
int main(void) {

    /* Init board hardware. */
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
    Delay_Init();
#ifndef BOARD_INIT_DEBUG_CONSOLE_PERIPHERAL
    /* Init FSL debug console. */
    BOARD_InitDebugConsole();
#endif

    PRINTF("Hello World\r\n");

    GPIO_PinWrite(BOARD_LED_BLUE_GPIO, BOARD_LED_BLUE_GPIO_PIN | BOARD_LED_GREEN_GPIO_PIN | BOARD_LED_RED_GPIO_PIN , LOGIC_LED_OFF);
    Delay_ms(1000);
    /* Force the counter to be placed into memory. */

    /* Enter an infinite loop, just incrementing a counter. */
//    Turn_On_Red_LED();
    while(1) {
    	GPIO_TogglePin(BOARD_LED_BLUE_GPIO, BOARD_LED_BLUE_GPIO_PIN);
        Delay_ms(DELAY);
        GPIO_TogglePin(BOARD_LED_GREEN_GPIO, BOARD_LED_GREEN_GPIO_PIN);
        Delay_ms(DELAY);
        GPIO_TogglePin(BOARD_LED_RED_GPIO, BOARD_LED_RED_GPIO_PIN);
        Delay_ms(DELAY);

    }
    return 0 ;
}
