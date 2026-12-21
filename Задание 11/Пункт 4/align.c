#define _GNU_SOURCE
#include <stdalign.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char a;
    double b;
    char c;
    int d;
} BadOrder;

typedef struct {
    double b;
    int d;
    char a;
    char c;
} GoodOrder;

typedef struct __attribute__((packed)) {
    char a;
    double b;
    char c;
    int d;
} PackedBad;

typedef struct {
    float x, y, z;
} PointAoS;

typedef struct {
    alignas(64) float data[4];
} CacheLineAligned;

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

__attribute__((noipa))
static float sum_f32_unaligned(const uint8_t *base, size_t n_floats) {
    float s0 = 0, s1 = 0, s2 = 0, s3 = 0;
    for (size_t i = 0; i + 3 < n_floats; i += 4) {
        float v0, v1, v2, v3;
        memcpy(&v0, base + (i + 0) * 4, 4);
        memcpy(&v1, base + (i + 1) * 4, 4);
        memcpy(&v2, base + (i + 2) * 4, 4);
        memcpy(&v3, base + (i + 3) * 4, 4);
        s0 += v0; s1 += v1; s2 += v2; s3 += v3;
    }
    return (s0 + s1) + (s2 + s3);
}

__attribute__((noipa))
static uint64_t split_line_u64(const uint8_t *base, size_t lines) {
    uint64_t s0 = 0, s1 = 0, s2 = 0, s3 = 0;
    for (size_t i = 0; i + 3 < lines; i += 4) {
        uint64_t v0, v1, v2, v3;
        memcpy(&v0, base + (i + 0) * 64, 8);
        memcpy(&v1, base + (i + 1) * 64, 8);
        memcpy(&v2, base + (i + 2) * 64, 8);
        memcpy(&v3, base + (i + 3) * 64, 8);
        s0 += v0; s1 += v1; s2 += v2; s3 += v3;
    }
    return s0 ^ s1 ^ s2 ^ s3;
}

static double bench_stream(size_t bytes, size_t offset, size_t reps) {
    size_t alloc_bytes = ((bytes + 128 + 63) / 64) * 64;
    uint8_t *raw = aligned_alloc(64, alloc_bytes);
    if (!raw) exit(1);

    uint8_t *p = raw + offset;
    size_t n_floats = bytes / sizeof(float);
    for (size_t i = 0; i < n_floats; i++) {
        float v = (float)(i & 255u) * 0.01f;
        memcpy(p + i * 4, &v, 4);
    }

    volatile float sink = sum_f32_unaligned(p, n_floats);
    double best = 1e30;
    for (int r = 0; r < 5; r++) {
        double t0 = now();
        float acc = 0.0f;
        for (size_t k = 0; k < reps; k++) {
            acc += sum_f32_unaligned(p, n_floats);
            __asm__ volatile("" : : "r"(p) : "memory");
        }
        double dt = now() - t0;
        if (dt < best) best = dt;
        sink += acc;
    }
    (void)sink;
    free(raw);
    return ((double)bytes * (double)reps) / best / 1e9; // ГБ/с
}

static double bench_split(size_t kb, size_t offset, size_t reps) {
    size_t bytes = kb * 1024ull;
    size_t alloc_bytes = ((bytes + 128 + 63) / 64) * 64;
    uint8_t *raw = aligned_alloc(64, alloc_bytes);
    if (!raw) exit(1);
    for (size_t i = 0; i < alloc_bytes; i++) raw[i] = (uint8_t)(i & 255u);

    uint8_t *p = raw + offset;
    size_t lines = bytes / 64;
    volatile uint64_t sink = split_line_u64(p, lines);

    double best = 1e30;
    for (int r = 0; r < 5; r++) {
        double t0 = now();
        uint64_t acc = 0;
        for (size_t k = 0; k < reps; k++) {
            acc ^= split_line_u64(p, lines);
            __asm__ volatile("" : : "r"(p) : "memory");
        }
        double dt = now() - t0;
        if (dt < best) best = dt;
        sink ^= acc;
    }
    (void)sink;
    free(raw);
    return best * 1e9 / ((double)lines * (double)reps); // нс на 1 чтение
}

int main(void) {
    printf("=== 1. sizeof / alignof / offsetof ===\n");
    printf("BadOrder         : sizeof=%2zu alignof=%2zu (a@%zu, b@%zu, c@%zu, d@%zu)\n",
           sizeof(BadOrder), alignof(BadOrder),
           offsetof(BadOrder, a), offsetof(BadOrder, b),
           offsetof(BadOrder, c), offsetof(BadOrder, d));
    printf("GoodOrder        : sizeof=%2zu alignof=%2zu (b@%zu, d@%zu, a@%zu, c@%zu)\n",
           sizeof(GoodOrder), alignof(GoodOrder),
           offsetof(GoodOrder, b), offsetof(GoodOrder, d),
           offsetof(GoodOrder, a), offsetof(GoodOrder, c));
    printf("PackedBad        : sizeof=%2zu alignof=%2zu (a@%zu, b@%zu, c@%zu, d@%zu)\n",
           sizeof(PackedBad), alignof(PackedBad),
           offsetof(PackedBad, a), offsetof(PackedBad, b),
           offsetof(PackedBad, c), offsetof(PackedBad, d));
    printf("PointAoS         : sizeof=%2zu alignof=%2zu\n",
           sizeof(PointAoS), alignof(PointAoS));
    printf("CacheLineAligned : sizeof=%2zu alignof=%2zu\n\n",
           sizeof(CacheLineAligned), alignof(CacheLineAligned));

    FILE *csv = fopen("align.csv", "w");
    fprintf(csv, "# level aligned_0 off_4 off_1\n");

    struct { const char *name; size_t bytes; size_t reps; } cases[] = {
        {"L1d_32KB",   32ull * 1024,         40000},
        {"L2_512KB",   512ull * 1024,         2000},
        {"DRAM_128MB", 128ull * 1024 * 1024,     5},
    };

    printf("=== 2. Потоковое чтение float (aligned_alloc(64) vs смещения +4/+1 Б), ГБ/с ===\n");
    for (int i = 0; i < 3; i++) {
        double g0 = bench_stream(cases[i].bytes, 0, cases[i].reps);
        double g4 = bench_stream(cases[i].bytes, 4, cases[i].reps);
        double g1 = bench_stream(cases[i].bytes, 1, cases[i].reps);
        printf("%-10s: align64=%6.2f GB/s | +4B=%6.2f GB/s (%+.1f%%) | +1B=%6.2f GB/s (%+.1f%%)\n",
               cases[i].name, g0, g4, (g4 / g0 - 1.0) * 100.0, g1, (g1 / g0 - 1.0) * 100.0);
        fprintf(csv, "%s %.2f %.2f %.2f\n", cases[i].name, g0, g4, g1);
    }
    fclose(csv);

    printf("\n=== 3. 100%% cache-line split (u64 с шагом 64 Б в L1d 32 КиБ), нс/чтение ===\n");
    double ns0  = bench_split(32, 0,  200000);
    double ns60 = bench_split(32, 60, 200000);
    printf("L1d split : align64 (off=0) = %.3f нс | split (off=60) = %.3f нс (замедление %.2fx)\n",
           ns0, ns60, ns60 / ns0);

    return 0;
}
