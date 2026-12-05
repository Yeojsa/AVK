#include "../common.h"
#include <stdio.h>

typedef int64_t (*op_fn)(const int32_t *, const int32_t *, size_t);

int64_t absdiff_if(const int32_t *, const int32_t *, size_t);
int64_t absdiff_ternary(const int32_t *, const int32_t *, size_t);
int64_t absdiff_mask(const int32_t *, const int32_t *, size_t);

int64_t relu_if(const int32_t *, const int32_t *, size_t);
int64_t relu_ternary(const int32_t *, const int32_t *, size_t);
int64_t relu_mask(const int32_t *, const int32_t *, size_t);

int64_t max_if(const int32_t *, const int32_t *, size_t);
int64_t max_ternary(const int32_t *, const int32_t *, size_t);
int64_t max_mask(const int32_t *, const int32_t *, size_t);

void add_branchy(int *p, int a);
void add_goto(int *p, int a);
void add_branchless(int *p, int a);

static double measure(op_fn fn, const int32_t *x, const int32_t *y, size_t n) {
    double t[7];
    sink += fn(x, y, n);
    for (int i = 0; i < 7; i++) {
        uint64_t t0 = now_ns();
        sink += fn(x, y, n);
        uint64_t t1 = now_ns();
        t[i] = (double)(t1 - t0) / (double)n;
    }
    return median(t, 7);
}

static void fill_data(int func_id, int ds, int32_t *x, int32_t *y, size_t n) {
    srand(42);
    for (size_t i = 0; i < n; i++) {
        int32_t a = (rand() % 20001) - 10000;
        int32_t b = (rand() % 20001) - 10000;
        int32_t lo = a < b ? a : b;
        int32_t hi = a < b ? b : a;
        if (lo == hi) hi++;

        if (ds == 0) {
            x[i] = a; y[i] = b;
        } else if (ds == 1) {
            if (func_id == 0)      { x[i] = lo; y[i] = hi; }
            else if (func_id == 1) { x[i] = (a < 0 ? -a : a); y[i] = 0; }
            else                   { x[i] = hi; y[i] = lo; }
        } else {
            int even = (i % 2 == 0);
            if (func_id == 1) {
                int32_t m = (a < 0 ? -a : a) + 1;
                x[i] = even ? m : -m; y[i] = 0;
            } else {
                x[i] = even ? hi : lo;
                y[i] = even ? lo : hi;
            }
        }
    }
}

int main(void) {
    const size_t N = 1000000;
    int32_t *x = malloc(N * sizeof(int32_t));
    int32_t *y = malloc(N * sizeof(int32_t));

    const char *fnames[3] = {"absdiff", "relu", "max"};
    const char *dnames[3] = {"random", "const", "alt"};
    const char *vnames[3] = {"if", "ternary", "mask"};
    op_fn fns[3][3] = {
        {absdiff_if, absdiff_ternary, absdiff_mask},
        {relu_if,    relu_ternary,    relu_mask},
        {max_if,     max_ternary,     max_mask},
    };

    printf("func,dataset,version,ns_per_call\n");
    for (int f = 0; f < 3; f++) {
        for (int d = 0; d < 3; d++) {
            fill_data(f, d, x, y, N);
            int64_t ref = fns[f][0](x, y, N);
            for (int v = 0; v < 3; v++) {
                if (fns[f][v](x, y, N) != ref) {
                    fprintf(stderr, "Промах %s %s %s\n", fnames[f], dnames[d], vnames[v]);
                    return 1;
                }
                double ns = measure(fns[f][v], x, y, N);
                printf("%s,%s,%s,%.4f\n", fnames[f], dnames[d], vnames[v], ns);
            }
        }
    }

    int a = 0, b = 0, c = 0;
    add_branchy(NULL, 5);    add_branchy(&a, -3);    add_branchy(&a, 7);
    add_goto(NULL, 5);       add_goto(&b, -3);       add_goto(&b, 7);
    add_branchless(NULL, 5); add_branchless(&c, -3); add_branchless(&c, 7);
    fprintf(stderr, "ok: %d %d %d\n", a, b, c);

    free(x); free(y);
    return 0;
}
