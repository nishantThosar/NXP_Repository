#ifndef MCU_TEST_SUITE_H
#define MCU_TEST_SUITE_H

#include <stdint.h>

/* Initializes the ARM Cortex-M DWT Cycle Counter */
void TestSuite_Init(void);

/* Runs a CPU integer arithmetic speed test */
void TestSuite_RunALUBenchmark(uint32_t core_clock_hz);

/* Runs the sequential SRAM-to-SRAM memory throughput test */
void TestSuite_RunMemoryBenchmark(uint32_t core_clock_hz);

/* Runs a lightweight crypto ARX block permutation test */
void TestSuite_RunCryptoBenchmark(uint32_t core_clock_hz);

/* NEW: Runs a hardware floating-point math test */
void TestSuite_RunFPUBenchmark(uint32_t core_clock_hz);

/* NEW: Runs a random-access memory latency test */
void TestSuite_RunRandomMemoryBenchmark(uint32_t core_clock_hz);

#endif /* MCU_TEST_SUITE_H */
