#define _POSIX_C_SOURCE 200112L
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <time.h>

#define BYTES (1024ull * 1024ull * 1024ull)
#define HP_SIZE (2ull * 1024ull * 1024ull)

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

static long read_smaps_thp_kb(void) {
    FILE *f = fopen("/proc/self/smaps_rollup", "r");
    if (!f) return -1;
    char line[256];
    long thp_kb = -1;
    while (fgets(line, sizeof(line), f)) {
        if (sscanf(line, "AnonHugePages: %ld kB", &thp_kb) == 1) break;
    }
    fclose(f);
    return thp_kb;
}

static void *alloc_aligned_mmap(size_t bytes, size_t align) {
    size_t span = bytes + align;
    uint8_t *raw = mmap(NULL, span, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (raw == MAP_FAILED) return NULL;
    uintptr_t addr = (uintptr_t)raw;
    uintptr_t aligned = (addr + align - 1) & ~(uintptr_t)(align - 1);
    size_t lead = (size_t)(aligned - addr);
    if (lead > 0) munmap(raw, lead);
    size_t tail = span - lead - bytes;
    if (tail > 0) munmap((uint8_t *)(aligned + bytes), tail);
    return (void *)aligned;
}

__attribute__((noipa))
static double run_chase(const size_t *p, size_t n, long steps) {
    volatile size_t sink = 0;
    size_t idx = 0;
    for (long k = 0; k < 200000; k++) idx = p[idx];
    sink ^= idx;

    double best = 1e30;
    for (int r = 0; r < 3; r++) {
        idx = 0;
        double t0 = now();
        for (long k = 0; k < steps; k++) idx = p[idx];
        double dt = now() - t0;
        if (dt < best) best = dt;
        sink ^= idx;
    }
    return best * 1e9 / (double)steps;
}

static void test_mode(const char *label, int use_huge, const size_t *perm, size_t n) {
    size_t *p = alloc_aligned_mmap(BYTES, HP_SIZE);
    if (!p) {
        fprintf(stderr, "mmap failed for %s\n", label);
        return;
    }

    if (madvise(p, BYTES, use_huge ? MADV_HUGEPAGE : MADV_NOHUGEPAGE) != 0) {
        perror("madvise");
    }

    for (size_t i = 0; i < n; i++) p[i] = perm[i];
    volatile size_t sink = 0;
    size_t s = 0;
    for (size_t i = 0; i < n; i += 64) s += p[i];
    sink ^= s;

    long thp_kb = read_smaps_thp_kb();
    double ns = run_chase(p, n, 8000000L);
    printf("%s thp_kb=%ld ns=%.3f\n", label, thp_kb, ns);

    munmap(p, BYTES);
}

int main(void) {
    size_t n = BYTES / sizeof(size_t);
    size_t *perm = malloc(n * sizeof(size_t));
    if (!perm) return 1;

    for (size_t i = 0; i < n; i++) perm[i] = i;
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = (size_t)(rng() % i);
        size_t tmp = perm[i]; perm[i] = perm[j]; perm[j] = tmp;
    }

    test_mode("4KB", 0, perm, n);
    test_mode("2MB", 1, perm, n);

    free(perm);
    return 0;
}
