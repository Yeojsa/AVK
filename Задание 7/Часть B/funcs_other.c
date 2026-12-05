#include <stddef.h>
#include <stdint.h>

int64_t absdiff_ternary(const int32_t *x, const int32_t *y, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++)
        s += (x[i] > y[i]) ? (x[i] - y[i]) : (y[i] - x[i]);
    return s;
}

int64_t relu_ternary(const int32_t *x, const int32_t *y, size_t n) {
    (void)y;
    int64_t s = 0;
    for (size_t i = 0; i < n; i++)
        s += (x[i] >= 0) ? x[i] : 0;
    return s;
}

int64_t max_ternary(const int32_t *x, const int32_t *y, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++)
        s += (x[i] > y[i]) ? x[i] : y[i];
    return s;
}

int64_t absdiff_mask(const int32_t *x, const int32_t *y, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t d = x[i] - y[i];
        int32_t m = d >> 31;
        s += (d ^ m) - m;
    }
    return s;
}

int64_t relu_mask(const int32_t *x, const int32_t *y, size_t n) {
    (void)y;
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t v = x[i];
        s += v & ~(v >> 31);
    }
    return s;
}

int64_t max_mask(const int32_t *x, const int32_t *y, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t d = x[i] - y[i];
        s += x[i] - (d & (d >> 31));
    }
    return s;
}

__attribute__((noinline)) void add_branchy(int *p, int a) {
    if (p != NULL && a > 0) *p += a;
}

__attribute__((noinline)) void add_goto(int *p, int a) {
    if (p == NULL) goto end;
    if (a <= 0) goto end;
    *p += a;
end:;
}

__attribute__((noinline)) void add_branchless(int *p, int a) {
    if (p != NULL) *p += a & ~(a >> 31);
}
