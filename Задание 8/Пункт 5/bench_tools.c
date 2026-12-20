#define _POSIX_C_SOURCE 199309L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100000000
#define RUNS 5

static volatile int64_t sink;

__attribute__((noinline))
int64_t sum_array(const int32_t *a, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; ++i) {
        s += a[i];
    }
    return s;
}

static int cmp_double(const void *p1, const void *p2) {
    double v1 = *(const double *)p1;
    double v2 = *(const double *)p2;
    return (v1 > v2) - (v1 < v2);
}

int main(void) {
    int32_t *a = malloc((size_t)N * sizeof(int32_t));
    if (!a) return 1;
    for (size_t i = 0; i < N; ++i) {
        a[i] = (int32_t)(i & 15);
    }

    double times[RUNS];
    struct timespec t0, t1;

    for (int r = 0; r < RUNS; ++r) {
        clock_gettime(CLOCK_MONOTONIC, &t0);
        int64_t s = sum_array(a, N);
        clock_gettime(CLOCK_MONOTONIC, &t1);

        sink = s;
        times[r] = (double)(t1.tv_sec - t0.tv_sec) * 1e3 +
                   (double)(t1.tv_nsec - t0.tv_nsec) * 1e-6;
    }

    free(a);
    qsort(times, RUNS, sizeof(double), cmp_double);
    printf("%.2f ms\n", times[RUNS / 2]);
    return 0;
}
