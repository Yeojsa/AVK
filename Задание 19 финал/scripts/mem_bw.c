#define _POSIX_C_SOURCE 200809L

#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

int main(void) {
    const size_t n = 16u * 1024u * 1024u;
    const size_t bytes = n * sizeof(double);
    double *a = (double *)aligned_alloc(64u, bytes);
    double *b = (double *)aligned_alloc(64u, bytes);
    double *c = (double *)aligned_alloc(64u, bytes);
    if (!a || !b || !c) {
        fprintf(stderr, "Ошибка выделения памяти\n");
        return 1;
    }

    #pragma omp parallel for schedule(static)
    for (size_t i = 0; i < n; ++i) {
        a[i] = 0.0;
        b[i] = 1.0;
        c[i] = 2.0;
    }

    const double scalar = 3.0;
    const double moved_bytes = 3.0 * (double)bytes;
    double best_bw = 0.0;

    for (int r = 0; r < 10; ++r) {
        double t0 = now_sec();
        #pragma omp parallel for schedule(static)
        for (size_t i = 0; i < n; ++i) {
            a[i] = b[i] + scalar * c[i];
        }
        double t1 = now_sec();
        double bw = moved_bytes / ((t1 - t0) * 1e9);
        if (bw > best_bw) best_bw = bw;
    }

    printf("threads=%d triad_best_gbs=%.2f check=%.1f\n",
           omp_get_max_threads(), best_bw, a[n / 2]);

    free(a);
    free(b);
    free(c);
    return 0;
}
