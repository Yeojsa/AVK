#include "core.h"

#include <immintrin.h>
#include <omp.h>
#include <stdalign.h>
#include <stdlib.h>
#include <string.h>

#define MR 6u
#define NR 16u
#define MC 24u
#define NC 128u
#define KC 256u
#define OMP_MIN_N 512u

static inline size_t min_sz(size_t x, size_t y) {
    return (x < y) ? x : y;
}

static inline void pack_a_micro(size_t mr, size_t kc,
                                const float * restrict a, size_t lda,
                                float * restrict dst) {
    if (mr == MR) {
        const float *a0 = a + 0 * lda;
        const float *a1 = a + 1 * lda;
        const float *a2 = a + 2 * lda;
        const float *a3 = a + 3 * lda;
        const float *a4 = a + 4 * lda;
        const float *a5 = a + 5 * lda;
        for (size_t p = 0; p < kc; ++p) {
            dst[0] = a0[p];
            dst[1] = a1[p];
            dst[2] = a2[p];
            dst[3] = a3[p];
            dst[4] = a4[p];
            dst[5] = a5[p];
            dst += MR;
        }
    } else {
        for (size_t p = 0; p < kc; ++p) {
            for (size_t r = 0; r < mr; ++r) {
                dst[r] = a[r * lda + p];
            }
            for (size_t r = mr; r < MR; ++r) {
                dst[r] = 0.0f;
            }
            dst += MR;
        }
    }
}

static inline void pack_b_strip(size_t rows, size_t nr,
                                const float * restrict b, size_t ldb,
                                float * restrict dst) {
    if (nr == NR) {
        for (size_t p = 0; p < rows; ++p) {
            const float *row = b + p * ldb;
            _mm256_store_ps(dst + 0, _mm256_loadu_ps(row + 0));
            _mm256_store_ps(dst + 8, _mm256_loadu_ps(row + 8));
            dst += NR;
        }
    } else {
        for (size_t p = 0; p < rows; ++p) {
            const float *row = b + p * ldb;
            for (size_t j = 0; j < nr; ++j) {
                dst[j] = row[j];
            }
            for (size_t j = nr; j < NR; ++j) {
                dst[j] = 0.0f;
            }
            dst += NR;
        }
    }
}

static inline void microkernel_6x16(size_t kc,
                                    const float * restrict ap,
                                    const float * restrict bp,
                                    float * restrict c, size_t ldc,
                                    size_t mr, size_t nr, int first_k) {
    __m256 c00, c01, c10, c11, c20, c21;
    __m256 c30, c31, c40, c41, c50, c51;
    alignas(64) float tmp[MR * NR];

    int full = (mr == MR && nr == NR);

    if (first_k) {
        c00 = _mm256_setzero_ps(); c01 = _mm256_setzero_ps();
        c10 = _mm256_setzero_ps(); c11 = _mm256_setzero_ps();
        c20 = _mm256_setzero_ps(); c21 = _mm256_setzero_ps();
        c30 = _mm256_setzero_ps(); c31 = _mm256_setzero_ps();
        c40 = _mm256_setzero_ps(); c41 = _mm256_setzero_ps();
        c50 = _mm256_setzero_ps(); c51 = _mm256_setzero_ps();
    } else if (full) {
        c00 = _mm256_loadu_ps(c + 0 * ldc + 0); c01 = _mm256_loadu_ps(c + 0 * ldc + 8);
        c10 = _mm256_loadu_ps(c + 1 * ldc + 0); c11 = _mm256_loadu_ps(c + 1 * ldc + 8);
        c20 = _mm256_loadu_ps(c + 2 * ldc + 0); c21 = _mm256_loadu_ps(c + 2 * ldc + 8);
        c30 = _mm256_loadu_ps(c + 3 * ldc + 0); c31 = _mm256_loadu_ps(c + 3 * ldc + 8);
        c40 = _mm256_loadu_ps(c + 4 * ldc + 0); c41 = _mm256_loadu_ps(c + 4 * ldc + 8);
        c50 = _mm256_loadu_ps(c + 5 * ldc + 0); c51 = _mm256_loadu_ps(c + 5 * ldc + 8);
    } else {
        memset(tmp, 0, sizeof(tmp));
        for (size_t r = 0; r < mr; ++r) {
            memcpy(tmp + r * NR, c + r * ldc, nr * sizeof(float));
        }
        c00 = _mm256_load_ps(tmp + 0 * NR + 0); c01 = _mm256_load_ps(tmp + 0 * NR + 8);
        c10 = _mm256_load_ps(tmp + 1 * NR + 0); c11 = _mm256_load_ps(tmp + 1 * NR + 8);
        c20 = _mm256_load_ps(tmp + 2 * NR + 0); c21 = _mm256_load_ps(tmp + 2 * NR + 8);
        c30 = _mm256_load_ps(tmp + 3 * NR + 0); c31 = _mm256_load_ps(tmp + 3 * NR + 8);
        c40 = _mm256_load_ps(tmp + 4 * NR + 0); c41 = _mm256_load_ps(tmp + 4 * NR + 8);
        c50 = _mm256_load_ps(tmp + 5 * NR + 0); c51 = _mm256_load_ps(tmp + 5 * NR + 8);
    }

    for (size_t p = 0; p < kc; ++p) {
        __m256 b0 = _mm256_load_ps(bp + 0);
        __m256 b1 = _mm256_load_ps(bp + 8);
        __m256 a_val;

        a_val = _mm256_broadcast_ss(ap + 0);
        c00 = _mm256_fmadd_ps(a_val, b0, c00);
        c01 = _mm256_fmadd_ps(a_val, b1, c01);

        a_val = _mm256_broadcast_ss(ap + 1);
        c10 = _mm256_fmadd_ps(a_val, b0, c10);
        c11 = _mm256_fmadd_ps(a_val, b1, c11);

        a_val = _mm256_broadcast_ss(ap + 2);
        c20 = _mm256_fmadd_ps(a_val, b0, c20);
        c21 = _mm256_fmadd_ps(a_val, b1, c21);

        a_val = _mm256_broadcast_ss(ap + 3);
        c30 = _mm256_fmadd_ps(a_val, b0, c30);
        c31 = _mm256_fmadd_ps(a_val, b1, c31);

        a_val = _mm256_broadcast_ss(ap + 4);
        c40 = _mm256_fmadd_ps(a_val, b0, c40);
        c41 = _mm256_fmadd_ps(a_val, b1, c41);

        a_val = _mm256_broadcast_ss(ap + 5);
        c50 = _mm256_fmadd_ps(a_val, b0, c50);
        c51 = _mm256_fmadd_ps(a_val, b1, c51);

        ap += MR;
        bp += NR;
    }

    if (full) {
        _mm256_storeu_ps(c + 0 * ldc + 0, c00); _mm256_storeu_ps(c + 0 * ldc + 8, c01);
        _mm256_storeu_ps(c + 1 * ldc + 0, c10); _mm256_storeu_ps(c + 1 * ldc + 8, c11);
        _mm256_storeu_ps(c + 2 * ldc + 0, c20); _mm256_storeu_ps(c + 2 * ldc + 8, c21);
        _mm256_storeu_ps(c + 3 * ldc + 0, c30); _mm256_storeu_ps(c + 3 * ldc + 8, c31);
        _mm256_storeu_ps(c + 4 * ldc + 0, c40); _mm256_storeu_ps(c + 4 * ldc + 8, c41);
        _mm256_storeu_ps(c + 5 * ldc + 0, c50); _mm256_storeu_ps(c + 5 * ldc + 8, c51);
    } else {
        _mm256_store_ps(tmp + 0 * NR + 0, c00); _mm256_store_ps(tmp + 0 * NR + 8, c01);
        _mm256_store_ps(tmp + 1 * NR + 0, c10); _mm256_store_ps(tmp + 1 * NR + 8, c11);
        _mm256_store_ps(tmp + 2 * NR + 0, c20); _mm256_store_ps(tmp + 2 * NR + 8, c21);
        _mm256_store_ps(tmp + 3 * NR + 0, c30); _mm256_store_ps(tmp + 3 * NR + 8, c31);
        _mm256_store_ps(tmp + 4 * NR + 0, c40); _mm256_store_ps(tmp + 4 * NR + 8, c41);
        _mm256_store_ps(tmp + 5 * NR + 0, c50); _mm256_store_ps(tmp + 5 * NR + 8, c51);
        for (size_t r = 0; r < mr; ++r) {
            memcpy(c + r * ldc, tmp + r * NR, nr * sizeof(float));
        }
    }
}

void sgemm(size_t n, const float * restrict a, const float * restrict b, float * restrict c) {
    size_t n_nr = (n + NR - 1u) / NR;
    size_t pack_b_bytes = n_nr * n * NR * sizeof(float);
    float *pack_b = (float *)aligned_alloc(64u, pack_b_bytes);
    if (pack_b == NULL) {
        memset(c, 0, n * n * sizeof(float));
        for (size_t i = 0; i < n; ++i) {
            for (size_t k = 0; k < n; ++k) {
                float aik = a[i * n + k];
                for (size_t j = 0; j < n; ++j) {
                    c[i * n + j] += aik * b[k * n + j];
                }
            }
        }
        return;
    }

    size_t n_mc = (n + MC - 1u) / MC;
    size_t n_nc = (n + NC - 1u) / NC;
    size_t total_tiles = n_mc * n_nc;

    #pragma omp parallel if(n >= OMP_MIN_N)
    {
        alignas(64) float pack_a[MR * KC];

        #pragma omp for schedule(static)
        for (size_t jb = 0; jb < n_nr; ++jb) {
            size_t j0 = jb * NR;
            size_t nr = min_sz(NR, n - j0);
            pack_b_strip(n, nr, b + j0, n, pack_b + jb * n * NR);
        }

        #pragma omp for schedule(dynamic, 1)
        for (size_t t = 0; t < total_tiles; ++t) {
            size_t ic = (t / n_nc) * MC;
            size_t jc = (t % n_nc) * NC;
            size_t ic_end = min_sz(ic + MC, n);
            size_t jc_end = min_sz(jc + NC, n);

            for (size_t pc = 0; pc < n; pc += KC) {
                size_t kc = min_sz(KC, n - pc);
                int first_k = (pc == 0);

                for (size_t ir = ic; ir < ic_end; ir += MR) {
                    size_t mr = min_sz(MR, ic_end - ir);
                    pack_a_micro(mr, kc, a + ir * n + pc, n, pack_a);

                    for (size_t jr = jc; jr < jc_end; jr += NR) {
                        size_t nr = min_sz(NR, jc_end - jr);
                        size_t jb = jr / NR;
                        microkernel_6x16(kc, pack_a,
                                         pack_b + (jb * n + pc) * NR,
                                         c + ir * n + jr, n,
                                         mr, nr, first_k);
                    }
                }
            }
        }
    }

    free(pack_b);
}
