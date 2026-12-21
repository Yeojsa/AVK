#define _POSIX_C_SOURCE 200112L
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

__attribute__((noipa))
static void matmul_ijk(float * restrict C, const float * restrict A, const float * restrict B, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            float sum = C[(size_t)i * n + j];
            for (int k = 0; k < n; k++) {
                sum += A[(size_t)i * n + k] * B[(size_t)k * n + j];
            }
            C[(size_t)i * n + j] = sum;
        }
    }
}

__attribute__((noipa))
static void matmul_ikj(float * restrict C, const float * restrict A, const float * restrict B, int n) {
    for (int i = 0; i < n; i++) {
        float * restrict Ci = C + (size_t)i * n;
        for (int k = 0; k < n; k++) {
            float a = A[(size_t)i * n + k];
            const float * restrict Bk = B + (size_t)k * n;
            for (int j = 0; j < n; j++) {
                Ci[j] += a * Bk[j];
            }
        }
    }
}

__attribute__((noipa))
static void matmul_tiled(float * restrict C, const float * restrict A, const float * restrict B, int n, int b) {
    for (int ii = 0; ii < n; ii += b) {
        int i_max = ii + b < n ? ii + b : n;
        for (int kk = 0; kk < n; kk += b) {
            int k_max = kk + b < n ? kk + b : n;
            for (int jj = 0; jj < n; jj += b) {
                int j_max = jj + b < n ? jj + b : n;
                for (int i = ii; i < i_max; i++) {
                    float * restrict Ci = C + (size_t)i * n;
                    for (int k = kk; k < k_max; k++) {
                        float a = A[(size_t)i * n + k];
                        const float * restrict Bk = B + (size_t)k * n;
                        for (int j = jj; j < j_max; j++) {
                            Ci[j] += a * Bk[j];
                        }
                    }
                }
            }
        }
    }
}

static float max_diff(const float *X, const float *Y, size_t elems) {
    float md = 0.0f;
    for (size_t i = 0; i < elems; i++) {
        float d = fabsf(X[i] - Y[i]);
        if (d > md) md = d;
    }
    return md;
}

static void run_bench(int n, int reps, FILE *csv) {
    size_t elems = (size_t)n * n;
    size_t bytes = elems * sizeof(float);
    float *A = NULL, *B = NULL, *C_ijk = NULL, *C_ikj = NULL, *C_tile = NULL;
    if (posix_memalign((void **)&A, 64, bytes) != 0 ||
        posix_memalign((void **)&B, 64, bytes) != 0 ||
        posix_memalign((void **)&C_ijk, 64, bytes) != 0 ||
        posix_memalign((void **)&C_ikj, 64, bytes) != 0 ||
        posix_memalign((void **)&C_tile, 64, bytes) != 0) {
        exit(1);
    }

    for (size_t i = 0; i < elems; i++) {
        A[i] = (float)((i % 17) * 0.05f - 0.3f);
        B[i] = (float)((i % 13) * 0.04f - 0.2f);
    }

    double best_ijk = 1e30, best_ikj = 1e30, best_tile = 1e30;
    for (int r = 0; r < reps; r++) {
        memset(C_ijk, 0, bytes);
        double t0 = now();
        matmul_ijk(C_ijk, A, B, n);
        double dt = now() - t0;
        if (dt < best_ijk) best_ijk = dt;
    }
    for (int r = 0; r < reps; r++) {
        memset(C_ikj, 0, bytes);
        double t0 = now();
        matmul_ikj(C_ikj, A, B, n);
        double dt = now() - t0;
        if (dt < best_ikj) best_ikj = dt;
    }
    for (int r = 0; r < reps; r++) {
        memset(C_tile, 0, bytes);
        double t0 = now();
        matmul_tiled(C_tile, A, B, n, 64);
        double dt = now() - t0;
        if (dt < best_tile) best_tile = dt;
    }

    double flops = 2.0 * (double)n * n * n;
    float d1 = max_diff(C_ijk, C_ikj, elems);
    float d2 = max_diff(C_ijk, C_tile, elems);

    printf("N=%d ijk=%.3fms (%.2f GFLOP/s) ikj=%.3fms (%.2f GFLOP/s, %.1fx) tile64=%.3fms (%.2f GFLOP/s, %.1fx) max_diff=%.2e/%.2e\n",
           n,
           best_ijk * 1e3, flops / best_ijk / 1e9,
           best_ikj * 1e3, flops / best_ikj / 1e9, best_ijk / best_ikj,
           best_tile * 1e3, flops / best_tile / 1e9, best_ijk / best_tile,
           d1, d2);
    fprintf(csv, "%d %.3f %.2f %.3f %.2f %.3f %.2f\n",
            n,
            best_ijk * 1e3, flops / best_ijk / 1e9,
            best_ikj * 1e3, flops / best_ikj / 1e9,
            best_tile * 1e3, flops / best_tile / 1e9);

    free(A); free(B); free(C_ijk); free(C_ikj); free(C_tile);
}

int main(int argc, char **argv) {
    if (argc >= 4 && strcmp(argv[1], "single") == 0) {
        int n = atoi(argv[3]);
        size_t elems = (size_t)n * n;
        size_t bytes = elems * sizeof(float);
        float *A = NULL, *B = NULL, *C = NULL;
        if (posix_memalign((void **)&A, 64, bytes) != 0 ||
            posix_memalign((void **)&B, 64, bytes) != 0 ||
            posix_memalign((void **)&C, 64, bytes) != 0) {
            return 1;
        }
        for (size_t i = 0; i < elems; i++) {
            A[i] = (float)(i & 15u);
            B[i] = (float)((i + 3u) & 15u);
            C[i] = 0.0f;
        }
        if (strcmp(argv[2], "ijk") == 0) matmul_ijk(C, A, B, n);
        else if (strcmp(argv[2], "ikj") == 0) matmul_ikj(C, A, B, n);
        else if (strcmp(argv[2], "tile64") == 0) matmul_tiled(C, A, B, n, 64);
        volatile float sink = C[elems - 1];
        (void)sink;
        free(A); free(B); free(C);
        return 0;
    }

    FILE *csv = fopen("matmul.csv", "w");
    fprintf(csv, "# n ijk_ms ijk_gflops ikj_ms ikj_gflops tile_ms tile_gflops\n");
    run_bench(512, 3, csv);
    run_bench(1024, 3, csv);
    fclose(csv);
    return 0;
}
