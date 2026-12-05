#include "../common.h"
#include <stdio.h>
#include <string.h>

__attribute__((noinline))
int64_t filter_sum(const int *a, size_t n, int p) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        if (a[i] < p) s += a[i];
    }
    return s;
}

__attribute__((noinline))
uint32_t dispatch(const uint8_t *ops, size_t n) {
    uint32_t acc = 1;
    for (size_t i = 0; i < n; i++) {
        switch (ops[i]) {
            case 0: acc = acc * 3u + 1u; break;
            case 1: acc = acc ^ 0x5a5a5a5au; break;
            case 2: acc = (acc << 2) - 7u; break;
            case 3: acc = acc + 13u; break;
            case 4: acc = (acc >> 1) ^ acc; break;
            case 5: acc = acc * 5u - 3u; break;
            case 6: acc = ~(acc + 11u); break;
            default: acc = (acc * 7u) ^ 19u; break;
        }
    }
    return acc;
}

static void fill_data(int biased, int *a, uint8_t *ops, size_t n, int *p_out) {
    srand(42);
    *p_out = biased ? 2 : 50;
    for (size_t i = 0; i < n; i++) {
        a[i] = rand() % 100;
        ops[i] = biased ? ((rand() % 100 < 95) ? 0 : (uint8_t)(1 + rand() % 7))
                        : (uint8_t)(rand() & 7);
    }
}

int main(int argc, char **argv) {
    const size_t N = 1000000;
    int mode_biased = (argc > 1 && strcmp(argv[1], "biased") == 0);
    int train_only  = (argc > 2 && strcmp(argv[2], "train") == 0);

    int *a = malloc(N * sizeof(int));
    uint8_t *ops = malloc(N);
    int p = 0;
    fill_data(mode_biased, a, ops, N, &p);

    if (train_only) {
        for (int i = 0; i < 5; i++) {
            sink += filter_sum(a, N, p);
            sink += dispatch(ops, N);
        }
        free(a); free(ops);
        return 0;
    }

    double tf[7], td[7];
    sink += filter_sum(a, N, p) + dispatch(ops, N);
    for (int i = 0; i < 7; i++) {
        uint64_t t0 = now_ns();
        sink += filter_sum(a, N, p);
        uint64_t t1 = now_ns();
        tf[i] = (double)(t1 - t0) / (double)N;

        uint64_t t2 = now_ns();
        sink += dispatch(ops, N);
        uint64_t t3 = now_ns();
        td[i] = (double)(t3 - t2) / (double)N;
    }

    const char *w = mode_biased ? "biased" : "random";
    printf("%s,filter_sum,%.4f\n", w, median(tf, 7));
    printf("%s,dispatch,%.4f\n",   w, median(td, 7));

    free(a); free(ops);
    return 0;
}
