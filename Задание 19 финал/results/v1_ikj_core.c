#include "core.h"

#include <string.h>

void sgemm(size_t n, const float * restrict a, const float * restrict b, float * restrict c) {
    memset(c, 0, n * n * sizeof(float));

    for (size_t i = 0; i < n; ++i) {
        float * restrict ci = c + i * n;
        const float * restrict ai = a + i * n;
        for (size_t k = 0; k < n; ++k) {
            float aik = ai[k];
            const float * restrict bk = b + k * n;
            for (size_t j = 0; j < n; ++j) {
                ci[j] += aik * bk[j];
            }
        }
    }
}
