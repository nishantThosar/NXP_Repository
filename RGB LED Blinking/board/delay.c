/*
 * delay.c
 *
 *  Created on: 29-Aug-2026
 *      Author: Nishant
 */

#include "delay.h"
#include "fsl_common.h" // Required for SystemCoreClock and SysTick_Config

/* Static volatile counter restricted to this file */
static volatile uint32_t g_systickCounter = 0;

void Delay_Init(void) {
    /* Configure SysTick to trigger an interrupt every 1 millisecond */
    SysTick_Config(SystemCoreClock / 1000U);
}

/*
 * The SysTick IRQ Handler.
 * Overrides the weak default definition in the startup code.
 */
void SysTick_Handler(void) {
    if (g_systickCounter != 0U) {
        g_systickCounter--;
    }
}

void Delay_ms(uint32_t ms) {
    g_systickCounter = ms;
    while (g_systickCounter != 0U) {
        /* Wait for the SysTick_Handler to decrement the counter */
    }
}
