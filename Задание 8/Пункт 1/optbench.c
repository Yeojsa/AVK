#define _POSIX_C_SOURCE 199309L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000000
#define RUNS 5

static int32_t a[N], b[N], c[N];
static volatile int32_t sink;

__attribute__((noinline))
void add_arrays(int32_t *x, const int32_t *y, const int32_t *z, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        x[i] = y[i] + z[i];
    }
}

static int cmp_double(const void *p1, const void *p2) {
    double v1 = *(const double *)p1;
    double v2 = *(const double *)p2;
    return (v1 > v2) - (v1 < v2);
}

int main(void) {
    for (size_t i = 0; i < N; ++i) {
        b[i] = (int32_t)(i & 1023);
        c[i] = (int32_t)((i * 3) & 1023);
    }

    double times[RUNS];
    struct timespec t0, t1;

    for (int r = 0; r < RUNS; ++r) {
        clock_gettime(CLOCK_MONOTONIC, &t0);
        add_arrays(a, b, c, N);
        clock_gettime(CLOCK_MONOTONIC, &t1);

        sink = a[N - 1];
        double ns = (double)(t1.tv_sec - t0.tv_sec) * 1e9 +
                    (double)(t1.tv_nsec - t0.tv_nsec);
        times[r] = ns / (double)N;
    }

    qsort(times, RUNS, sizeof(double), cmp_double);
    printf("%.3f ns/elem\n", times[RUNS / 2]);
    return 0;
}
