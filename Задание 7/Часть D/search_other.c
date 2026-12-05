#include <stddef.h>
#include <stdint.h>

size_t lb_branchless(const int32_t *a, size_t n, int32_t key) {
    if (n == 0) return 0;
    size_t base = 0, len = n;
    while (len > 1) {
        size_t half = len >> 1;
        base += (a[base + half] < key) ? half : 0;
        len -= half;
    }
    return base + (a[base] < key);
}

size_t lb_prefetch(const int32_t *a, size_t n, int32_t key) {
    if (n == 0) return 0;
    size_t base = 0, len = n;
    while (len > 1) {
        size_t half = len >> 1;
        size_t next = (len - half) >> 1;
        size_t p1 = base + next;
        size_t p2 = base + half + next;
        if (p1 < n) __builtin_prefetch(&a[p1], 0, 1);
        if (p2 < n) __builtin_prefetch(&a[p2], 0, 1);
        base += (a[base + half] < key) ? half : 0;
        len -= half;
    }
    return base + (a[base] < key);
}
