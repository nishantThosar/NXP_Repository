/*
 * Copyright 2016-2026 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file    LP UART1 Project.c
 * @brief   Application entry point.
 */
#include <stdio.h>
#include "board.h"
#include "delay.h"
#include "peripherals.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
/* TODO: insert other include files here. */

/* TODO: insert other definitions and declarations here. */

/*
 * @brief   Application entry point.
 */
int main(void) {

    /* Init board hardware. */
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitBootPeripherals();
#ifndef BOARD_INIT_DEBUG_CONSOLE_PERIPHERAL
    /* Init FSL debug console. */
    BOARD_InitDebugConsole();
#endif

    /* 1. Define our transmit buffer and receive variable */
        uint8_t txBuffer[] = "LPUART1 is initialized! Type a character to echo:\r\n";
//        uint8_t rxChar;
        LPUART_WriteBlocking(LPUART1, txBuffer, sizeof(txBuffer) - 1);

    /* Enter an infinite loop, just incrementing a counter. */
    while(1) {

        LPUART_WriteBlocking(LPUART1, txBuffer, sizeof(txBuffer) - 1);

        Delay_ms(1000);
    	/* Halt CPU execution here until exactly 1 byte is received on the RX pin */
//    	LPUART_ReadBlocking(LPUART1, &rxChar, 1);

    	/* Immediately transmit that exact byte back out on the TX pin */
//    	LPUART_WriteBlocking(LPUART1, &rxChar, 1);

    }
    return 0 ;
}
