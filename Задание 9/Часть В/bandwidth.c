#define _POSIX_C_SOURCE 200112L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

__attribute__((noipa))
static uint64_t bench_read_pass(const uint64_t *a, size_t n) {
    uint64_t s0 = 0, s1 = 0, s2 = 0, s3 = 0;
    size_t i = 0;
    for (; i + 3 < n; i += 4) {
        s0 += a[i];
        s1 += a[i + 1];
        s2 += a[i + 2];
        s3 += a[i + 3];
    }
    for (; i < n; i++) s0 += a[i];
    return s0 ^ s1 ^ s2 ^ s3;
}

__attribute__((noipa))
static void bench_write_pass(uint64_t *a, size_t n, uint64_t seed) {
    for (size_t i = 0; i < n; i++) {
        a[i] = i + seed;
    }
}

int main(int argc, char **argv) {
    size_t kb = argc > 1 ? (size_t)strtoull(argv[1], NULL, 10) : 262144;
    size_t bytes = kb * 1024ull;
    size_t n = bytes / sizeof(uint64_t);

    uint64_t *a = NULL;
    if (posix_memalign((void **)&a, 64, bytes) != 0 || !a) {
        fprintf(stderr, "alloc failed for %zu KiB\n", kb);
        return 1;
    }

    bench_write_pass(a, n, 1);
    volatile uint64_t sink = bench_read_pass(a, n);

    double t_probe0 = now();
    sink ^= bench_read_pass(a, n);
    double t_probe = now() - t_probe0;
    if (t_probe < 1e-8) t_probe = 1e-8;

    size_t reps = (size_t)(0.15 / t_probe);
    if (reps < 1) reps = 1;
    if (reps > 500000) reps = 500000;

    double best_r = 1e30;
    for (int r = 0; r < 5; r++) {
        double t0 = now();
        uint64_t acc = 0;
        for (size_t k = 0; k < reps; k++) {
            acc += bench_read_pass(a, n);
            asm volatile("" : : "r"(a) : "memory");
        }
        double dt = now() - t0;
        if (dt < best_r) best_r = dt;
        sink ^= acc;
    }

    double best_w = 1e30;
    for (int r = 0; r < 5; r++) {
        double t0 = now();
        for (size_t k = 0; k < reps; k++) {
            bench_write_pass(a, n, (uint64_t)(r * 1000000 + k));
            asm volatile("" : : "r"(a) : "memory");
        }
        double dt = now() - t0;
        if (dt < best_w) best_w = dt;
        sink ^= a[0];
    }

    double total_bytes = (double)bytes * (double)reps;
    double read_gbs = total_bytes / best_r / 1e9;
    double write_gbs = total_bytes / best_w / 1e9;

    printf("%zu %.2f %.2f %zu\n", kb, read_gbs, write_gbs, reps);
    if (sink == 0xdeadbeefcafebabeULL) fprintf(stderr, "magic\n");

    free(a);
    return 0;
}
