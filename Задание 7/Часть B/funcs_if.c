#include <stddef.h>
#include <stdint.h>

int64_t absdiff_if(const int32_t *x, const int32_t *y, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        if (x[i] > y[i]) s += x[i] - y[i];
        else s += y[i] - x[i];
    }
    return s;
}

int64_t relu_if(const int32_t *x, const int32_t *y, size_t n) {
    (void)y;
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        if (x[i] >= 0) s += x[i];
    }
    return s;
}

int64_t max_if(const int32_t *x, const int32_t *y, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        if (x[i] > y[i]) s += x[i];
        else s += y[i];
    }
    return s;
}
