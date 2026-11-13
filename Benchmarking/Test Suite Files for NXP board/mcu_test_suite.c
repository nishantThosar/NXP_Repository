#include "mcu_test_suite.h"
#include "fsl_debug_console.h"
#include <string.h>

/* DWT Cycle Counter Registers */
#define DWT_CTRL       (*((volatile uint32_t *)0xE0001000))
#define DWT_CYCCNT     (*((volatile uint32_t *)0xE0001004))
#define DEMCR          (*((volatile uint32_t *)0xE000EDFC))
#define DEMCR_TRCENA   (1 << 24)
#define DWT_CTRL_CYCCNTENA (1 << 0)

#define BUFFER_SIZE_BYTES 4096
uint8_t src_buf[BUFFER_SIZE_BYTES];
uint8_t dst_buf[BUFFER_SIZE_BYTES];

void TestSuite_Init(void)
{
    DEMCR |= DEMCR_TRCENA;
    DWT_CYCCNT = 0;
    DWT_CTRL |= DWT_CTRL_CYCCNTENA;
}

void TestSuite_RunALUBenchmark(uint32_t core_clock_hz)
{
    uint32_t start, end, cycles;
    volatile uint32_t mac_accumulator = 0;

    PRINTF("\r\n--- ALU Math Benchmark ---\r\n");

    start = DWT_CYCCNT;
    /* Heavy Multiply-Accumulate Loop */
    for(uint32_t i = 0; i < 50000; i++) {
        mac_accumulator += (i * 3) ^ (i >> 2);
    }
    end = DWT_CYCCNT;

    cycles = end - start;
    uint32_t time_us = (uint32_t)(((uint64_t)cycles * 1000000ULL) / core_clock_hz);

    PRINTF("Result: 0x%08X\r\n", mac_accumulator);
    PRINTF("Cycles: %u\r\n", cycles);
    PRINTF("Time:   %u us\r\n", time_us);
}

void TestSuite_RunMemoryBenchmark(uint32_t core_clock_hz)
{
    uint32_t start, end, cycles;

    PRINTF("\r\n--- Memory Bus Benchmark ---\r\n");

    /* Prime the buffer */
    for(int i = 0; i < BUFFER_SIZE_BYTES; i++) {
        src_buf[i] = (uint8_t)(i & 0xFF);
    }

    start = DWT_CYCCNT;
    memcpy(dst_buf, src_buf, BUFFER_SIZE_BYTES);
    end = DWT_CYCCNT;

    cycles = end - start;
    uint32_t time_us = (uint32_t)(((uint64_t)cycles * 1000000ULL) / core_clock_hz);
    uint32_t bytes_per_sec = (uint32_t)(((uint64_t)BUFFER_SIZE_BYTES * core_clock_hz) / cycles);

    uint32_t mb_whole = bytes_per_sec / 1048576;
    uint32_t mb_frac  = ((bytes_per_sec % 1048576) * 100) / 1048576;

    PRINTF("Block:  %u Bytes\r\n", BUFFER_SIZE_BYTES);
    PRINTF("Cycles: %u\r\n", cycles);
    PRINTF("Time:   %u us\r\n", time_us);
    PRINTF("Speed:  %u.%02u MB/s\r\n", mb_whole, mb_frac);
}

void TestSuite_RunCryptoBenchmark(uint32_t core_clock_hz)
{
    uint32_t start, end, cycles;
    
    /* Typical 128-bit internal state for a lightweight permutation */
    volatile uint32_t state[4] = {0x01234567, 0x89ABCDEF, 0xDEADBEEF, 0xCAFEBABE};
    const uint32_t PAYLOAD_SIZE = 1024; /* 1 KB */

    PRINTF("\r\n--- Crypto ARX Permutation Benchmark ---\r\n");

    start = DWT_CYCCNT;

    /* Simulate processing 1KB of data in 16-byte blocks (64 iterations) */
    for (int i = 0; i < (PAYLOAD_SIZE / 16); i++)
    {
        /* 12 rounds of an unrolled ARX (Add-Rotate-XOR) mixing function */
        for (int round = 0; round < 12; round++)
        {
            state[0] += state[1];
            state[3] ^= state[0];
            state[3] = (state[3] << 16) | (state[3] >> 16);

            state[2] += state[3];
            state[1] ^= state[2];
            state[1] = (state[1] << 12) | (state[1] >> 20);

            state[0] += state[1];
            state[3] ^= state[0];
            state[3] = (state[3] << 8)  | (state[3] >> 24);

            state[2] += state[3];
            state[1] ^= state[2];
            state[1] = (state[1] << 7)  | (state[1] >> 25);
        }
        /* Mix in simulated ciphertext block */
        state[0] ^= i;
    }

    end = DWT_CYCCNT;
    
    cycles = end - start;
    uint32_t time_us = (uint32_t)(((uint64_t)cycles * 1000000ULL) / core_clock_hz);
    uint32_t cycles_per_byte = cycles / PAYLOAD_SIZE;

    PRINTF("Payload:   %u Bytes\r\n", PAYLOAD_SIZE);
    PRINTF("Cycles:    %u\r\n", cycles);
    PRINTF("Time:      %u us\r\n", time_us);
    PRINTF("Metric:    %u Cycles/Byte (cpb)\r\n", cycles_per_byte);
    PRINTF("Hash Out:  0x%08X\r\n", state[0]);
}


void TestSuite_RunFPUBenchmark(uint32_t core_clock_hz)
{
    uint32_t start, end, cycles;

    /* Using volatile to force the FPU to execute every loop */
    volatile float f_val = 3.14159f;
    const uint32_t ITERATIONS = 50000;

    PRINTF("\r\n--- FPU Hardware Math Benchmark ---\r\n");

    start = DWT_CYCCNT;

    /* Heavy Floating Point Multiply/Divide Loop */
    for(uint32_t i = 0; i < ITERATIONS; i++)
    {
        f_val = (f_val * 1.05f) / 1.02f + 0.01f;
    }

    end = DWT_CYCCNT;

    cycles = end - start;
    uint32_t time_us = (uint32_t)(((uint64_t)cycles * 1000000ULL) / core_clock_hz);

    /* Extracting float to integers for NXP's lightweight PRINTF */
    uint32_t f_whole = (uint32_t)f_val;
    uint32_t f_frac  = (uint32_t)((f_val - (float)f_whole) * 1000.0f);

    PRINTF("Final Value: %u.%03u\r\n", f_whole, f_frac);
    PRINTF("Cycles:      %u\r\n", cycles);
    PRINTF("Time:        %u us\r\n", time_us);
    PRINTF("Speed:       %u cycles/iteration\r\n", cycles / ITERATIONS);
}

void TestSuite_RunRandomMemoryBenchmark(uint32_t core_clock_hz)
{
    uint32_t start, end, cycles;
    volatile uint32_t dummy_accumulator = 0;

    /* Variables for Linear Congruential Generator (LCG) pseudo-random jumps */
    uint32_t index = 0;
    const uint32_t LCG_A = 1664525;
    const uint32_t LCG_C = 1013904223;

    PRINTF("\r\n--- Random Memory Access Benchmark ---\r\n");

    /* Prime the buffer */
    for(int i = 0; i < BUFFER_SIZE_BYTES; i++) {
        src_buf[i] = (uint8_t)(i & 0xFF);
    }

    start = DWT_CYCCNT;

    /*
     * Thrash the cache/memory bus by reading bytes from random
     * non-sequential addresses across the 4KB buffer.
     */
    for (int i = 0; i < BUFFER_SIZE_BYTES; i++)
    {
        index = (index * LCG_A + LCG_C) % BUFFER_SIZE_BYTES;
        dummy_accumulator += src_buf[index];
    }

    end = DWT_CYCCNT;

    cycles = end - start;
    uint32_t time_us = (uint32_t)(((uint64_t)cycles * 1000000ULL) / core_clock_hz);

    PRINTF("Accesses: %u Bytes\r\n", BUFFER_SIZE_BYTES);
    PRINTF("Cycles:   %u\r\n", cycles);
    PRINTF("Time:     %u us\r\n", time_us);
    PRINTF("Latency:  %u cycles/read\r\n", cycles / BUFFER_SIZE_BYTES);
}
