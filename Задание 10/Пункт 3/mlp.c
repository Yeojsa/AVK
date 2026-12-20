#define _POSIX_C_SOURCE 199309L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BYTES (1024ull * 1024ull * 1024ull)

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

#define STEP(idx) idx = p[idx]

__attribute__((noipa))
static size_t run_chains(const size_t *p, size_t n, int m, long iters) {
    size_t idx[32];
    for (int k = 0; k < m; k++) {
        idx[k] = (size_t)(((__uint128_t)k * n) / (size_t)m);
    }

    for (int r = 0; r < 64; r++) {
        for (int k = 0; k < m; k++) idx[k] = p[idx[k]];
    }

    for (long t = 0; t < iters; t++) {
        switch (m) {
            case 1:
                STEP(idx[0]);
                break;
            case 2:
                STEP(idx[0]); STEP(idx[1]);
                break;
            case 4:
                STEP(idx[0]); STEP(idx[1]); STEP(idx[2]); STEP(idx[3]);
                break;
            case 6:
                STEP(idx[0]); STEP(idx[1]); STEP(idx[2]); STEP(idx[3]);
                STEP(idx[4]); STEP(idx[5]);
                break;
            case 8:
                STEP(idx[0]); STEP(idx[1]); STEP(idx[2]); STEP(idx[3]);
                STEP(idx[4]); STEP(idx[5]); STEP(idx[6]); STEP(idx[7]);
                break;
            case 12:
                for (int k = 0; k < 12; k++) idx[k] = p[idx[k]];
                break;
            case 16:
                for (int k = 0; k < 16; k++) idx[k] = p[idx[k]];
                break;
            case 24:
                for (int k = 0; k < 24; k++) idx[k] = p[idx[k]];
                break;
            case 32:
            default:
                for (int k = 0; k < 32; k++) idx[k] = p[idx[k]];
                break;
        }
        asm volatile("" : "+r"(idx[0]) : "r"(p) : "memory");
    }

    size_t acc = 0;
    for (int k = 0; k < m; k++) acc ^= idx[k];
    return acc;
}

int main(void) {
    size_t n = BYTES / sizeof(size_t);
    size_t *p = malloc(n * sizeof(size_t));
    if (!p) {
        fprintf(stderr, "malloc 1GiB failed\n");
        return 1;
    }

    for (size_t i = 0; i < n; i++) p[i] = i;
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = (size_t)(rng() % i);
        size_t tmp = p[i]; p[i] = p[j]; p[j] = tmp;
    }

    volatile size_t sink = 0;
    size_t sum = 0;
    for (size_t i = 0; i < n; i += 512) sum += p[i];
    sink ^= sum;

    const int ms[] = {1, 2, 4, 6, 8, 12, 16, 24, 32};
    const int nm = (int)(sizeof(ms) / sizeof(ms[0]));
    double base_mops = 0.0;

    FILE *csv = fopen("mlp.csv", "w");
    fprintf(csv, "# m mops gbs speedup\n");

    for (int i = 0; i < nm; i++) {
        int m = ms[i];
        long iters = 24000000L / m;
        if (iters < 250000L) iters = 250000L;

        double best = 1e30;
        for (int r = 0; r < 3; r++) {
            double t0 = now();
            size_t res = run_chains(p, n, m, iters);
            double dt = now() - t0;
            if (dt < best) best = dt;
            sink ^= res;
        }

        double total_accesses = (double)iters * (double)m;
        double mops = total_accesses / best / 1e6;
        double gbs = (total_accesses * 64.0) / best / 1e9;
        if (i == 0) base_mops = mops;
        double speedup = mops / base_mops;

        printf("%d %.2f %.2f %.2f\n", m, mops, gbs, speedup);
        fprintf(csv, "%d %.2f %.2f %.2f\n", m, mops, gbs, speedup);
        fflush(stdout);
    }

    fclose(csv);
    free(p);
    return 0;
}
