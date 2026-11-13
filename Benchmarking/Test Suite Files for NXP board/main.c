/*
 * Copyright (c) 2013 - 2015, Freescale Semiconductor, Inc.
 * Copyright 2016-2017, 2024 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_device_registers.h"
#include "fsl_debug_console.h"
#include "board.h"
#include "app.h"

#include "mcu_test_suite.h"
#include "mcu_heater.h"
#include "benchmark.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/
/* DWT Cycle Counter Registers for Cortex-M33 */
#define DWT_CTRL       (*((volatile uint32_t *)0xE0001000))
#define DWT_CYCCNT     (*((volatile uint32_t *)0xE0001004))
#define DEMCR          (*((volatile uint32_t *)0xE000EDFC))
#define DEMCR_TRCENA   (1 << 24)
#define DWT_CTRL_CYCCNTENA (1 << 0)

#define MCXN236_CORE_CLOCK 150000000 /* 150 MHz */
/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Code
 ******************************************************************************/

/*!
 * @brief Main function
 */
int main(void)
{
	char command;

	    BOARD_InitHardware();

	    TestSuite_Init();

	    PRINTF("\r\n=================================\r\n");
	    PRINTF("    NXP MCXN236 TEST SUITE       \r\n");
	    PRINTF("=================================\r\n");

	    while (1)
	    {
	    	PRINTF("\r\nSelect a test to run:\r\n");
	    	        PRINTF(" [1] ALU Math Benchmark (Integer)\r\n");
	    	        PRINTF(" [2] SRAM Memory Benchmark (Sequential)\r\n");
	    	        PRINTF(" [3] Crypto ARX Permutation Test\r\n");
	    	        PRINTF(" [4] FPU Math Benchmark (Float)\r\n");
	    	        PRINTF(" [5] Random Memory Access Benchmark\r\n");
	    	        PRINTF(" > ");

	    	        command = GETCHAR();
	    	        PUTCHAR(command); /* Echo the character */
	    	        PRINTF("\r\n");

	    	        switch (command)
	    	        {
	    	            case '1':
	    	                TestSuite_RunALUBenchmark(MCXN236_CORE_CLOCK);
	    	                break;
	    	            case '2':
	    	                TestSuite_RunMemoryBenchmark(MCXN236_CORE_CLOCK);
	    	                break;
	    	            case '3':
	    	                TestSuite_RunCryptoBenchmark(MCXN236_CORE_CLOCK);
	    	                break;
	    	            case '4':
	    	                TestSuite_RunFPUBenchmark(MCXN236_CORE_CLOCK);
	    	                break;
	    	            case '5':
	    	                TestSuite_RunRandomMemoryBenchmark(MCXN236_CORE_CLOCK);
	    	                break;
	    	            default:
	    	                PRINTF("Invalid selection.\r\n");
	    	                break;
	    	        }
	    }
}
