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
static double bench_assoc(size_t k, size_t stride_bytes) {
    size_t step = stride_bytes / sizeof(size_t);
    size_t total_elems = (k + 1) * step;
    size_t *p = NULL;
    if (posix_memalign((void **)&p, 4096, total_elems * sizeof(size_t)) != 0 || !p) {
        return -1.0;
    }

    for (size_t i = 0; i < k; i++) {
        size_t cur = i * step;
        size_t nxt = ((i + 1) % k) * step;
        p[cur] = nxt;
    }


    volatile size_t sink = 0;
    size_t idx = 0;
    for (size_t i = 0; i < k * 1000; i++) idx = p[idx];
    sink ^= idx;

    const long steps = 40000000L;
    double best = 1e30;
    for (int r = 0; r < 3; r++) {
        idx = 0;
        double t0 = now();
        for (long i = 0; i < steps; i++) idx = p[idx];
        double dt = now() - t0;
        if (dt < best) best = dt;
        sink ^= idx;
    }

    free(p);
    return best * 1e9 / (double)steps;
}

int main(void) {
    for (size_t k = 1; k <= 24; k++) {
        double ns_4096 = bench_assoc(k, 4096);
        double ns_4160 = bench_assoc(k, 4096 + 64);
        printf("%zu %.3f %.3f\n", k, ns_4096, ns_4160);
        fflush(stdout);
    }
    return 0;
}
