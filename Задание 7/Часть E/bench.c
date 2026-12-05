#include "../common.h"
#include <stdio.h>

typedef uint32_t (*run_fn)(const uint8_t *, size_t);

uint32_t run_switch(const uint8_t *seq, size_t n);
uint32_t run_fptr(const uint8_t *seq, size_t n);
uint32_t run_direct_noinline(const uint8_t *seq, size_t n);
uint32_t run_direct_inline(const uint8_t *seq, size_t n);

static double measure(run_fn fn, const uint8_t *seq, size_t n) {
    double t[7];
    sink += fn(seq, n);
    for (int i = 0; i < 7; i++) {
        uint64_t t0 = now_ns();
        sink += fn(seq, n);
        uint64_t t1 = now_ns();
        t[i] = (double)(t1 - t0) / (double)n;
    }
    return median(t, 7);
}

int main(void) {
    const size_t N = 1000000;
    uint8_t *s_const = malloc(N);
    uint8_t *s_cycle = malloc(N);
    uint8_t *s_rand  = malloc(N);

    srand(42);
    for (size_t i = 0; i < N; i++) {
        s_const[i] = 0;
        s_cycle[i] = (uint8_t)(i & 7);
        s_rand[i]  = (uint8_t)(rand() & 7);
    }

    if (run_switch(s_rand, N) != run_fptr(s_rand, N)) {
        fprintf(stderr, "Mismatch!\n");
        return 1;
    }

    uint8_t *seqs[3]      = {s_const, s_cycle, s_rand};
    const char *snames[3] = {"const", "cycle", "random"};

    printf("seq,version,ns_per_op\n");
    for (int s = 0; s < 3; s++) {
        printf("%s,switch,%.4f\n", snames[s], measure(run_switch, seqs[s], N));
        printf("%s,fptr,%.4f\n",   snames[s], measure(run_fptr, seqs[s], N));
    }
    printf("const,direct_noinline,%.4f\n", measure(run_direct_noinline, s_const, N));
    printf("const,direct_inline,%.4f\n",   measure(run_direct_inline, s_const, N));

    free(s_const); free(s_cycle); free(s_rand);
    return 0;
}
