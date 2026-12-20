#include <stdint.h>
#include <stdio.h>

static inline uint64_t tsc_vol(void) {
    uint32_t lo, hi;
    asm volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

static inline uint64_t tsc_novol(void) {
    uint32_t lo, hi;
    asm("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

__attribute__((noinline))
uint64_t diff_volatile(void) {
    uint64_t t0 = tsc_vol();
    uint64_t t1 = tsc_vol();
    return t1 - t0;
}

__attribute__((noinline))
uint64_t diff_novolatile(void) {
    uint64_t t0 = tsc_novol();
    uint64_t t1 = tsc_novol();
    return t1 - t0;
}

__attribute__((noinline))
int test_no_mem_clobber(int *p) {
    *p = 42;
    uint32_t lo, hi;
    asm volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return *p + (int)lo;
}

__attribute__((noinline))
int test_mem_clobber(int *p) {
    *p = 42;
    uint32_t lo, hi;
    asm volatile("rdtsc" : "=a"(lo), "=d"(hi) :: "memory");
    return *p + (int)lo;
}

int main(void) {
    int x = 0;
    printf("diff_volatile   = %lu\n", diff_volatile());
    printf("diff_novolatile = %lu\n", diff_novolatile());
    printf("no_mem=%d, mem=%d\n", test_no_mem_clobber(&x), test_mem_clobber(&x));
    return 0;
}
