#define _POSIX_C_SOURCE 199309L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static uint64_t rng_state = 88172645463325252ull;

static uint64_t rng(void) {
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 7;
    rng_state ^= rng_state << 17;
    return rng_state;
}

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

static double measure_core_ghz(void) {
    uint64_t x = 0x123456789abcdef0ull;
    uint64_t mask = 0x9e3779b97f4a7c15ull;
    const long iters = 25000000L;
    double t0 = now();
    for (long k = 0; k < iters; k++) {
        asm volatile(
            "xorq %1, %0\n\t"
            "xorq %1, %0\n\t"
            "xorq %1, %0\n\t"
            "xorq %1, %0\n\t"
            "xorq %1, %0\n\t"
            "xorq %1, %0\n\t"
            "xorq %1, %0\n\t"
            "xorq %1, %0\n\t"
            : "+r"(x)
            : "r"(mask)
        );
    }
    double dt = now() - t0;
    if (x == 0) fprintf(stderr, "zero\n");
    return (double)(iters * 8L) / (dt * 1e9);
}

int main(int argc, char **argv) {
    size_t kb = argc > 1 ? (size_t)strtoull(argv[1], NULL, 10) : 1024;
    size_t bytes = kb * 1024ull;
    size_t n = bytes / sizeof(size_t);
    if (n < 2) return 1;

    size_t *p = malloc(n * sizeof *p);
    if (!p) {
        fprintf(stderr, "malloc failed for %zu KiB\n", kb);
        return 1;
    }

    for (size_t i = 0; i < n; i++) p[i] = i;
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = (size_t)(rng() % i);
        size_t t = p[i]; p[i] = p[j]; p[j] = t;
    }

    volatile size_t sink = 0;
    size_t sum = 0;
    for (size_t k = 0; k < n; k++) sum += p[k];
    sink ^= sum;

    size_t i = 0;
    size_t warm = n < 262144 ? n : 262144;
    for (size_t k = 0; k < warm; k++) i = p[i];
    sink ^= i;

    long probe = 200000;
    double tp0 = now();
    for (long k = 0; k < probe; k++) i = p[i];
    double tp = now() - tp0;
    sink ^= i;

    long steps = (long)((0.25 / (tp > 1e-6 ? tp : 1e-6)) * probe);
    if (steps < 2000000) steps = 2000000;
    if (steps > 400000000) steps = 400000000;

    double ghz = measure_core_ghz();

    double best = 1e30;
    for (int r = 0; r < 3; r++) {
        i = 0;
        double t0 = now();
        for (long k = 0; k < steps; k++) i = p[i];
        double dt = now() - t0;
        if (dt < best) best = dt;
        sink ^= i;
    }

    double ns = best * 1e9 / (double)steps;
    double cycles = ns * ghz;
    printf("%zu %.3f %.2f %.2f %.3f %ld\n", kb, ns, cycles, ghz, best, steps);

    free(p);
    return 0;
}
