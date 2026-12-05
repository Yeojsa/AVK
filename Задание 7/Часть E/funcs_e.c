#include <stddef.h>
#include <stdint.h>

typedef uint32_t (*op_fn)(uint32_t);

__attribute__((noinline)) static uint32_t op0(uint32_t x) { return x * 3u + 1u; }
__attribute__((noinline)) static uint32_t op1(uint32_t x) { return x ^ 0x5a5a5a5au; }
__attribute__((noinline)) static uint32_t op2(uint32_t x) { return (x << 2) - 7u; }
__attribute__((noinline)) static uint32_t op3(uint32_t x) { return x + 13u; }
__attribute__((noinline)) static uint32_t op4(uint32_t x) { return (x >> 1) ^ x; }
__attribute__((noinline)) static uint32_t op5(uint32_t x) { return x * 5u - 3u; }
__attribute__((noinline)) static uint32_t op6(uint32_t x) { return ~(x + 11u); }
__attribute__((noinline)) static uint32_t op7(uint32_t x) { return (x * 7u) ^ 19u; }

static inline uint32_t op0_inline(uint32_t x) { return x * 3u + 1u; }

static op_fn const fn_table[8] = { op0, op1, op2, op3, op4, op5, op6, op7 };

__attribute__((cold, noinline))
uint32_t rare_error_handler(uint32_t x) {
    return x ^ 0xDEADBEEFu;
}

uint32_t run_switch(const uint8_t *seq, size_t n) {
    uint32_t acc = 1;
    for (size_t i = 0; i < n; i++) {
        switch (seq[i]) {
            case 0: acc = acc * 3u + 1u; break;
            case 1: acc = acc ^ 0x5a5a5a5au; break;
            case 2: acc = (acc << 2) - 7u; break;
            case 3: acc = acc + 13u; break;
            case 4: acc = (acc >> 1) ^ acc; break;
            case 5: acc = acc * 5u - 3u; break;
            case 6: acc = ~(acc + 11u); break;
            case 7: acc = (acc * 7u) ^ 19u; break;
            default: acc = rare_error_handler(acc); break;
        }
    }
    return acc;
}

uint32_t run_fptr(const uint8_t *seq, size_t n) {
    uint32_t acc = 1;
    for (size_t i = 0; i < n; i++) {
        acc = fn_table[seq[i]](acc);
    }
    return acc;
}

uint32_t run_direct_noinline(const uint8_t *seq, size_t n) {
    (void)seq;
    uint32_t acc = 1;
    for (size_t i = 0; i < n; i++) {
        acc = op0(acc);
    }
    return acc;
}

uint32_t run_direct_inline(const uint8_t *seq, size_t n) {
    (void)seq;
    uint32_t acc = 1;
    for (size_t i = 0; i < n; i++) {
        acc = op0_inline(acc);
    }
    return acc;
}
