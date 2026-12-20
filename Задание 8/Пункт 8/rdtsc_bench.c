#define _POSIX_C_SOURCE 199309L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <x86intrin.h>

#define EMPTY_ITERS 10000000
#define MEM_SIZE    (1 << 20)
#define MEM_STEPS   1000000

static inline uint64_t rdtsc_raw(void) {
    uint32_t lo, hi;
    asm volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

static inline uint64_t rdtsc_fenced(void) {
    uint32_t lo, hi;
    asm volatile("lfence\n\trdtsc\n\tlfence" : "=a"(lo), "=d"(hi) :: "memory");
    return ((uint64_t)hi << 32) | lo;
}

static double elapsed_ns(struct timespec a, struct timespec b) {
    return (double)(b.tv_sec - a.tv_sec) * 1e9 + (double)(b.tv_nsec - a.tv_nsec);
}

static volatile uint32_t sink;

int main(void) {
    struct timespec ts0, ts1;
    uint64_t c0, c1, i0, i1;

    // 1. Пустой цикл
    clock_gettime(CLOCK_MONOTONIC, &ts0);
    i0 = __rdtsc();
    c0 = rdtsc_fenced();
    for (int i = 0; i < EMPTY_ITERS; ++i) {
        asm volatile("");
    }
    c1 = rdtsc_fenced();
    i1 = __rdtsc();
    clock_gettime(CLOCK_MONOTONIC, &ts1);

    double ns_empty = elapsed_ns(ts0, ts1);
    printf("Empty loop (%d iters):\n", EMPTY_ITERS);
    printf("  clock_gettime: %.2f ms (%.2f ns/iter)\n", ns_empty * 1e-6, ns_empty / EMPTY_ITERS);
    printf("  rdtsc_fenced:  %lu ticks (%.2f ticks/iter)\n", c1 - c0, (double)(c1 - c0) / EMPTY_ITERS);
    printf("  __rdtsc():     %lu ticks (%.2f ticks/iter)\n", i1 - i0, (double)(i1 - i0) / EMPTY_ITERS);

    // 2. Зависимые обращения к памяти (pointer chasing)
    uint32_t *next = malloc(MEM_SIZE * sizeof(uint32_t));
    if (!next) return 1;
    // Циклический сдвиг на простое число (выход за пределы L1/L2)
    for (uint32_t i = 0; i < MEM_SIZE; ++i) {
        next[i] = (i + 7919) & (MEM_SIZE - 1);
    }

    uint32_t idx = 0;
    clock_gettime(CLOCK_MONOTONIC, &ts0);
    i0 = __rdtsc();
    c0 = rdtsc_fenced();
    for (int i = 0; i < MEM_STEPS; ++i) {
        idx = next[idx];
    }
    c1 = rdtsc_fenced();
    i1 = __rdtsc();
    clock_gettime(CLOCK_MONOTONIC, &ts1);
    sink = idx;

    double ns_mem = elapsed_ns(ts0, ts1);
    printf("\nMemory-dependent loop (%d steps, %u MB array):\n", MEM_STEPS, (unsigned)(MEM_SIZE * 4 / (1024 * 1024)));
    printf("  clock_gettime: %.2f ms (%.2f ns/step)\n", ns_mem * 1e-6, ns_mem / MEM_STEPS);
    printf("  rdtsc_fenced:  %lu ticks (%.2f ticks/step)\n", c1 - c0, (double)(c1 - c0) / MEM_STEPS);
    printf("  __rdtsc():     %lu ticks (%.2f ticks/step)\n", i1 - i0, (double)(i1 - i0) / MEM_STEPS);

    // Оценка базовой частоты TSC
    printf("\nEstimated TSC freq: %.3f GHz (raw rdtsc check: %lu)\n",
           (double)(c1 - c0) / ns_mem, rdtsc_raw() - c1);

    free(next);
    return 0;
}
