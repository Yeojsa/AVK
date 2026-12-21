#define _POSIX_C_SOURCE 200112L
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
void transpose_naive(float *dst, const float *src, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dst[(size_t)j * n + i] = src[(size_t)i * n + j];
        }
    }
}

__attribute__((noipa))
void transpose_block(float *dst, const float *src, int n, int b) {
    if (b <= 0) b = 1;
    for (int ii = 0; ii < n; ii += b) {
        int i_max = ii + b < n ? ii + b : n;
        for (int jj = 0; jj < n; jj += b) {
            int j_max = jj + b < n ? jj + b : n;
            for (int i = ii; i < i_max; i++) {
                for (int j = jj; j < j_max; j++) {
                    dst[(size_t)j * n + i] = src[(size_t)i * n + j];
                }
            }
        }
    }
}

static void transpose_rec_impl(float *dst, const float *src, int n,
                               int r0, int r1, int c0, int c1) {
    int dr = r1 - r0;
    int dc = c1 - c0;
    if (dr <= 32 && dc <= 32) {
        for (int i = r0; i < r1; i++) {
            for (int j = c0; j < c1; j++) {
                dst[(size_t)j * n + i] = src[(size_t)i * n + j];
            }
        }
        return;
    }
    if (dr >= dc) {
        int rm = r0 + dr / 2;
        transpose_rec_impl(dst, src, n, r0, rm, c0, c1);
        transpose_rec_impl(dst, src, n, rm, r1, c0, c1);
    } else {
        int cm = c0 + dc / 2;
        transpose_rec_impl(dst, src, n, r0, r1, c0, cm);
        transpose_rec_impl(dst, src, n, r0, r1, cm, c1);
    }
}

__attribute__((noipa))
void transpose_rec(float *dst, const float *src, int n) {
    transpose_rec_impl(dst, src, n, 0, n, 0, n);
}

static int verify(const float *ref, const float *dst, size_t elems) {
    for (size_t i = 0; i < elems; i++) {
        if (ref[i] != dst[i]) return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    const int n = 4096;
    const size_t elems = (size_t)n * n;
    const size_t bytes = elems * sizeof(float);

    float *src = NULL, *dst = NULL;
    if (posix_memalign((void **)&src, 64, bytes) != 0 ||
        posix_memalign((void **)&dst, 64, bytes) != 0) {
        return 1;
    }

    for (size_t i = 0; i < elems; i++) {
        src[i] = (float)(i & 1023u);
    }

    if (argc >= 3 && strcmp(argv[1], "single") == 0) {
        if (strcmp(argv[2], "naive") == 0) {
            transpose_naive(dst, src, n);
        } else if (strcmp(argv[2], "rec") == 0) {
            transpose_rec(dst, src, n);
        } else if (strcmp(argv[2], "block") == 0 && argc >= 4) {
            transpose_block(dst, src, n, atoi(argv[3]));
        }
        volatile float sink = dst[elems - 1];
        (void)sink;
        free(src); free(dst);
        return 0;
    }

    float *ref = NULL;
    if (posix_memalign((void **)&ref, 64, bytes) != 0) return 1;
    memset(dst, 0, bytes);
    memset(ref, 0, bytes);
    transpose_naive(ref, src, n);

    const int reps = 5;
    volatile float sink = 0.0f;
    FILE *csv = fopen("transpose.csv", "w");
    fprintf(csv, "# variant b ms gbs ok\n");

    double best = 1e30;
    for (int r = 0; r < reps; r++) {
        double t0 = now();
        transpose_naive(dst, src, n);
        double dt = now() - t0;
        if (dt < best) best = dt;
        sink += dst[r];
    }
    int ok = verify(ref, dst, elems);
    printf("naive 0 %.3f %.2f %d\n", best * 1e3, (2.0 * bytes) / best / 1e9, ok);
    fprintf(csv, "naive 0 %.3f %.2f %d\n", best * 1e3, (2.0 * bytes) / best / 1e9, ok);

    memset(dst, 0, bytes);
    best = 1e30;
    for (int r = 0; r < reps; r++) {
        double t0 = now();
        transpose_rec(dst, src, n);
        double dt = now() - t0;
        if (dt < best) best = dt;
        sink += dst[r];
    }
    ok = verify(ref, dst, elems);
    printf("rec 0 %.3f %.2f %d\n", best * 1e3, (2.0 * bytes) / best / 1e9, ok);
    fprintf(csv, "rec 0 %.3f %.2f %d\n", best * 1e3, (2.0 * bytes) / best / 1e9, ok);

    const int bs[] = {1, 7, 8, 16, 32, 48, 64, 100, 128, 256, 512, 1024};
    const int nbs = (int)(sizeof(bs) / sizeof(bs[0]));
    for (int k = 0; k < nbs; k++) {
        int b = bs[k];
        memset(dst, 0, bytes);
        best = 1e30;
        for (int r = 0; r < reps; r++) {
            double t0 = now();
            transpose_block(dst, src, n, b);
            double dt = now() - t0;
            if (dt < best) best = dt;
            sink += dst[r];
        }
        ok = verify(ref, dst, elems);
        printf("block %d %.3f %.2f %d\n", b, best * 1e3, (2.0 * bytes) / best / 1e9, ok);
        fprintf(csv, "block %d %.3f %.2f %d\n", b, best * 1e3, (2.0 * bytes) / best / 1e9, ok);
    }

    fclose(csv);
    (void)sink;
    free(src); free(dst); free(ref);
    return 0;
}
