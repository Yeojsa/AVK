#define _POSIX_C_SOURCE 200809L

#include "core.h"

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

static float *alloc_matrix(size_t n) {
    size_t elems = n * n;
    size_t raw_bytes = elems * sizeof(float);
    size_t aligned_bytes = ((raw_bytes + 63u) / 64u) * 64u;
    if (aligned_bytes == 0) {
        aligned_bytes = 64u;
    }
    float *ptr = (float *)aligned_alloc(64u, aligned_bytes);
    if (ptr != NULL) {
        memset(ptr, 0, aligned_bytes);
    }
    return ptr;
}

static int parse_size(const char *s, size_t *out) {
    if (s == NULL || s[0] == '\0' || s[0] == '-') {
        return -1;
    }
    errno = 0;
    char *end = NULL;
    unsigned long long val = strtoull(s, &end, 10);
    if (errno != 0 || end == s || *end != '\0' || val == 0) {
        return -1;
    }
    *out = (size_t)val;
    return 0;
}

static int read_matrix(const char *path, float *buf, size_t n) {
    FILE *f = fopen(path, "rb");
    if (f == NULL) {
        fprintf(stderr, "Ошибка не удалось открыть входной файл '%s': %s\n", path, strerror(errno));
        return -1;
    }
    size_t elems = n * n;
    size_t got = fread(buf, sizeof(float), elems, f);
    if (got != elems) {
        fprintf(stderr, "Ошибка в файле '%s' ожидалось %zu чисел float32, прочитано %zu\n", path, elems, got);
        fclose(f);
        return -1;
    }
    if (fgetc(f) != EOF) {
        fprintf(stderr, "Ошибка размер файла '%s' превышает ожидаемые %zu чисел float32\n", path, elems);
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

static int write_matrix(const char *path, const float *buf, size_t n) {
    FILE *f = fopen(path, "wb");
    if (f == NULL) {
        fprintf(stderr, "Ошибка не удалось открыть выходной файл '%s' для записи: %s\n", path, strerror(errno));
        return -1;
    }
    size_t elems = n * n;
    size_t written = fwrite(buf, sizeof(float), elems, f);
    if (written != elems) {
        fprintf(stderr, "Ошибка не удалось записать %zu чисел float32 в файл '%s'\n", elems, path);
        fclose(f);
        return -1;
    }
    if (fclose(f) != 0) {
        fprintf(stderr, "Ошибка не удалось закрыть файл '%s': %s\n", path, strerror(errno));
        return -1;
    }
    return 0;
}

static void fill_matrix(float *buf, size_t n, uint64_t seed) {
    uint64_t s = seed;
    size_t elems = n * n;
    for (size_t i = 0; i < elems; ++i) {
        s = s * 6364136223846793005ULL + 1442695040888963407ULL;
        uint32_t v = (uint32_t)(s >> 32);
        buf[i] = ((float)(v & 0xFFFFu) / 32768.0f) - 1.0f;
    }
}

static int run_bench(int argc, char **argv) {
    if (argc < 3 || argc > 4) {
        fprintf(stderr, "Использование %s --bench N [число_повторов]\n", argv[0]);
        return 1;
    }
    size_t n = 0;
    size_t repeats = 1;
    if (parse_size(argv[2], &n) != 0) {
        fprintf(stderr, "Ошибка некорректный размер матрицы N='%s'\n", argv[2]);
        return 1;
    }
    if (argc == 4 && parse_size(argv[3], &repeats) != 0) {
        fprintf(stderr, "Ошибка некорректное число повторов '%s'\n", argv[3]);
        return 1;
    }

    float *a = alloc_matrix(n);
    float *b = alloc_matrix(n);
    float *c = alloc_matrix(n);
    if (a == NULL || b == NULL || c == NULL) {
        fprintf(stderr, "Ошибка не хватило памяти для матриц размера N=%zu\n", n);
        free(a);
        free(b);
        free(c);
        return 1;
    }

    fill_matrix(a, n, 12345ULL);
    fill_matrix(b, n, 67890ULL);

    double flops = 2.0 * (double)n * (double)n * (double)n;
    double sink = 0.0;

    for (size_t r = 0; r < repeats; ++r) {
        double t0 = now_sec();
        sgemm(n, a, b, c);
        double t1 = now_sec();
        double dt = t1 - t0;
        double gflops = flops / (dt * 1e9);
        sink += (double)c[(r * 131u) % (n * n)];
        printf("n=%zu run=%zu time_sec=%.6f gflops=%.3f\n", n, r + 1, dt, gflops);
    }

    if (sink == 1e300) {
        fprintf(stderr, "sink=%f\n", sink);
    }

    free(a);
    free(b);
    free(c);
    return 0;
}

int main(int argc, char **argv) {
    if (argc >= 2 && strcmp(argv[1], "--bench") == 0) {
        return run_bench(argc, argv);
    }
    if (argc != 5) {
        fprintf(stderr, "Использование:\n");
        fprintf(stderr, "  %s N A.bin B.bin C.bin\n", argv[0]);
        fprintf(stderr, "  %s --bench N [число_повторов]\n", argv[0]);
        return 1;
    }

    size_t n = 0;
    if (parse_size(argv[1], &n) != 0) {
        fprintf(stderr, "Ошибка некорректный размер матрицы N='%s'\n", argv[1]);
        return 1;
    }

    float *a = alloc_matrix(n);
    float *b = alloc_matrix(n);
    float *c = alloc_matrix(n);
    if (a == NULL || b == NULL || c == NULL) {
        fprintf(stderr, "Ошибка не хватило памяти для матриц размера N=%zu\n", n);
        free(a);
        free(b);
        free(c);
        return 1;
    }

    if (read_matrix(argv[2], a, n) != 0 || read_matrix(argv[3], b, n) != 0) {
        free(a);
        free(b);
        free(c);
        return 1;
    }

    double t0 = now_sec();
    sgemm(n, a, b, c);
    double t1 = now_sec();

    if (write_matrix(argv[4], c, n) != 0) {
        free(a);
        free(b);
        free(c);
        return 1;
    }

    double dt = t1 - t0;
    double gflops = (2.0 * (double)n * (double)n * (double)n) / (dt * 1e9);
    printf("n=%zu time_sec=%.6f gflops=%.3f\n", n, dt, gflops);

    free(a);
    free(b);
    free(c);
    return 0;
}
