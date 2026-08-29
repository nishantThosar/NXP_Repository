/*
 * delay.h
 *
 *  Created on: 29-Aug-2026
 *      Author: Nishant
 */

#ifndef DELAY_H_
#define DELAY_H_

#include <stdint.h>

/* Initializes the SysTick timer for 1 millisecond interrupts */
void Delay_Init(void);

/* Blocking delay in milliseconds */
void Delay_ms(uint32_t ms);

#define GPIO_TogglePin(base, pin) GPIO_PortToggle((base), 1U << (pin))

#endif /* DELAY_H_ */
