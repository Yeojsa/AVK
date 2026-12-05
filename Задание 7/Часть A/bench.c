#include "../common.h"
#include <stdio.h>
#include <string.h>

int64_t sum_if(const int *a, size_t n, int p);
int64_t sum_ternary(const int *a, size_t n, int p);
int64_t sum_mul(const int *a, size_t n, int p);
int64_t sum_all(const int *a, size_t n, int p);

typedef int64_t (*sum_fn)(const int *, size_t, int);

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static double measure(sum_fn fn, const int *a, size_t n, int p, int reps) {
    double t[7];
    for (int r = 0; r < reps; r++) sink += fn(a, n, p);

    for (int i = 0; i < 7; i++) {
        uint64_t t0 = now_ns();
        for (int r = 0; r < reps; r++) sink += fn(a, n, p);
        uint64_t t1 = now_ns();
        t[i] = (double)(t1 - t0) / ((double)n * reps);
    }
    return median(t, 7);
}

int main(int argc, char **argv) {
    size_t n = (argc > 1) ? (size_t)atol(argv[1]) : 1000000;
    int reps = (n < 100000) ? 1000 : 5;

    int *a_rand = malloc(n * sizeof(int));
    int *a_sort = malloc(n * sizeof(int));

    srand(42);
    for (size_t i = 0; i < n; i++) a_rand[i] = rand() % 100;
    memcpy(a_sort, a_rand, n * sizeof(int));
    qsort(a_sort, n, sizeof(int), cmp_int);

    int64_t ref = sum_if(a_rand, n, 50);
    if (sum_ternary(a_rand, n, 50) != ref || sum_mul(a_rand, n, 50) != ref) {
        fprintf(stderr, "Промах\n");
        return 1;
    }

    const char *names[4]  = {"if", "ternary", "mul", "all"};
    sum_fn fns[4]         = {sum_if, sum_ternary, sum_mul, sum_all};
    const int *data[2]    = {a_rand, a_sort};
    const char *orders[2] = {"random", "sorted"};

    printf("order,version,P,ns_per_elem\n");
    for (int o = 0; o < 2; o++) {
        for (int p = 0; p <= 100; p += 5) {
            for (int v = 0; v < 4; v++) {
                double ns = measure(fns[v], data[o], n, p, reps);
                printf("%s,%s,%d,%.4f\n", orders[o], names[v], p, ns);
            }
        }
    }

    free(a_rand);
    free(a_sort);
    return 0;
}
