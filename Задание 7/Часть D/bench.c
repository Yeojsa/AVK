#include "../common.h"
#include <stdio.h>

typedef size_t (*search_fn)(const int32_t *, size_t, int32_t);

size_t lb_branchy(const int32_t *a, size_t n, int32_t key);
size_t lb_branchless(const int32_t *a, size_t n, int32_t key);
size_t lb_prefetch(const int32_t *a, size_t n, int32_t key);

static int64_t run_queries(search_fn fn, const int32_t *a, size_t n, const int32_t *q, size_t qn) {
    int64_t s = 0;
    for (size_t i = 0; i < qn; i++) s += (int64_t)fn(a, n, q[i]);
    return s;
}

static double measure(search_fn fn, const int32_t *a, size_t n, const int32_t *q, size_t qn) {
    double t[5];
    sink += run_queries(fn, a, n, q, qn);
    for (int i = 0; i < 5; i++) {
        uint64_t t0 = now_ns();
        sink += run_queries(fn, a, n, q, qn);
        uint64_t t1 = now_ns();
        t[i] = (double)(t1 - t0) / (double)qn;
    }
    return median(t, 5);
}

int main(void) {
    const size_t MAX_N = 1ULL << 24;
    const size_t Q = 1000000;

    int32_t *a = malloc(MAX_N * sizeof(int32_t));
    int32_t *q = malloc(Q * sizeof(int32_t));
    for (size_t i = 0; i < MAX_N; i++) a[i] = (int32_t)(i * 2);

    const char *names[3] = {"branchy", "branchless", "prefetch"};
    search_fn fns[3]     = {lb_branchy, lb_branchless, lb_prefetch};

    printf("log2_n,n,version,ns_per_query\n");
    for (int k = 10; k <= 24; k++) {
        size_t n = 1ULL << k;
        srand(42);
        for (size_t i = 0; i < Q; i++) {
            uint32_t r = ((uint32_t)rand() << 15) ^ (uint32_t)rand();
            q[i] = (int32_t)(r % (uint32_t)(2 * n + 1));
        }

        int64_t ref = run_queries(lb_branchy, a, n, q, 10000);
        for (int v = 1; v < 3; v++) {
            if (run_queries(fns[v], a, n, q, 10000) != ref) {
                fprintf(stderr, "Mismatch at 2^%d ver=%s\n", k, names[v]);
                return 1;
            }
        }

        for (int v = 0; v < 3; v++) {
            double ns = measure(fns[v], a, n, q, Q);
            printf("%d,%zu,%s,%.4f\n", k, n, names[v], ns);
            fflush(stdout);
        }
    }

    free(a); free(q);
    return 0;
}
