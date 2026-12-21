#define _POSIX_C_SOURCE 200112L
#include "vec.h"
#include "list.h"
#include "hmap.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static uint64_t rng_state = 0x123456789abcdef0ULL;

static uint64_t xorshift64(void) {
    uint64_t x = rng_state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    rng_state = x;
    return x;
}

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

__attribute__((noipa))
static int64_t sum_vec(const vec *v) {
    int64_t s = 0;
    const int *d = v->data;
    size_t n = v->size;
    for (size_t i = 0; i < n; i++) {
        s += d[i];
    }
    return s;
}

__attribute__((noipa))
static int64_t sum_list(const list *l) {
    int64_t s = 0;
    for (const node *cur = l->head; cur; cur = cur->next) {
        s += cur->value;
    }
    return s;
}

static int vec_push_front(vec *v, int x) {
    if (v->size == v->capacity) {
        size_t new_cap = v->capacity ? v->capacity * 2 : 8;
        int *new_data = realloc(v->data, new_cap * sizeof(int));
        if (!new_data) return -1;
        v->data = new_data;
        v->capacity = new_cap;
    }
    if (v->size > 0) {
        memmove(v->data + 1, v->data, v->size * sizeof(int));
    }
    v->data[0] = x;
    v->size++;
    return 0;
}

static void bench_sum_million(void) {
    const size_t N = 1000000;
    vec v;
    list l_seq, l_shuf;
    vec_init(&v);
    list_init(&l_seq);
    list_init(&l_shuf);

    for (size_t i = 0; i < N; i++) {
        int val = (int)(i & 1023u);
        vec_push(&v, val);
        list_push_front(&l_seq, val);
    }

    node **nodes = malloc(N * sizeof(node *));
    for (size_t i = 0; i < N; i++) {
        nodes[i] = malloc(sizeof(node));
        nodes[i]->value = (int)(i & 1023u);
        nodes[i]->next = NULL;
    }
    for (size_t i = N - 1; i > 0; i--) {
        size_t j = (size_t)(xorshift64() % (i + 1));
        node *tmp = nodes[i];
        nodes[i] = nodes[j];
        nodes[j] = tmp;
    }
    for (size_t i = 0; i + 1 < N; i++) {
        nodes[i]->next = nodes[i + 1];
    }
    nodes[N - 1]->next = NULL;
    l_shuf.head = nodes[0];
    l_shuf.size = N;
    free(nodes);

    volatile int64_t sink = 0;
    double best_v = 1e30, best_ls = 1e30, best_lr = 1e30;
    int64_t sv = 0, sls = 0, slr = 0;

    for (int r = 0; r < 20; r++) {
        double t0 = now();
        sv = sum_vec(&v);
        double dt = now() - t0;
        if (dt < best_v) best_v = dt;
        sink ^= sv;
    }
    for (int r = 0; r < 20; r++) {
        double t0 = now();
        sls = sum_list(&l_seq);
        double dt = now() - t0;
        if (dt < best_ls) best_ls = dt;
        sink ^= sls;
    }
    for (int r = 0; r < 10; r++) {
        double t0 = now();
        slr = sum_list(&l_shuf);
        double dt = now() - t0;
        if (dt < best_lr) best_lr = dt;
        sink ^= slr;
    }

    printf("Сумма 10^6 элементов\n");
    printf("vec           : %7.3f ms (1.00x) | sum=%lld\n", best_v * 1e3, (long long)sv);
    printf("list_seq      : %7.3f ms (%5.2fx) | sum=%lld\n", best_ls * 1e3, best_ls / best_v, (long long)sls);
    printf("list_shuffled : %7.3f ms (%5.2fx) | sum=%lld\n", best_lr * 1e3, best_lr / best_v, (long long)slr);

    FILE *csv = fopen("bench_sum.csv", "w");
    fprintf(csv, "# mode ms ratio\n");
    fprintf(csv, "vec %.3f 1.00\n", best_v * 1e3);
    fprintf(csv, "list_seq %.3f %.2f\n", best_ls * 1e3, best_ls / best_v);
    fprintf(csv, "list_shuffled %.3f %.2f\n", best_lr * 1e3, best_lr / best_v);
    fclose(csv);

    (void)sink;
    vec_free(&v);
    list_free(&l_seq);
    list_free(&l_shuf);
}

static void bench_push_front(void) {
    const size_t ns[] = {10000, 25000, 50000, 100000};
    const int cnt = (int)(sizeof(ns) / sizeof(ns[0]));

    FILE *csv = fopen("bench_front.csv", "w");
    fprintf(csv, "# n vec_ms list_ms speedup\n");

    printf("\n2. Вставка в начало \n");
    for (int i = 0; i < cnt; i++) {
        size_t N = ns[i];
        double best_v = 1e30, best_l = 1e30;

        for (int r = 0; r < 3; r++) {
            vec v;
            vec_init(&v);
            double t0 = now();
            for (size_t k = 0; k < N; k++) vec_push_front(&v, (int)k);
            double dt = now() - t0;
            if (dt < best_v) best_v = dt;
            vec_free(&v);
        }
        for (int r = 0; r < 3; r++) {
            list l;
            list_init(&l);
            double t0 = now();
            for (size_t k = 0; k < N; k++) list_push_front(&l, (int)k);
            double dt = now() - t0;
            if (dt < best_l) best_l = dt;
            list_free(&l);
        }

        printf("N=%6zu : vec=%8.3f ms | list=%6.3f ms | list быстрее в %6.1fx\n",
               N, best_v * 1e3, best_l * 1e3, best_v / best_l);
        fprintf(csv, "%zu %.3f %.3f %.1f\n", N, best_v * 1e3, best_l * 1e3, best_v / best_l);
    }
    fclose(csv);
}

static void bench_hmap_100k(void) {
    const size_t N = 100000;
    uint64_t *keys = malloc(N * sizeof(uint64_t));
    uint64_t *lookup = malloc(N * sizeof(uint64_t));

    for (size_t i = 0; i < N; i++) {
        keys[i] = (uint64_t)i * 0x9e3779b97f4a7c15ULL + 17ULL;
        lookup[i] = keys[i];
    }
    for (size_t i = N - 1; i > 0; i--) {
        size_t j = (size_t)(xorshift64() % (i + 1));
        uint64_t tmp = lookup[i];
        lookup[i] = lookup[j];
        lookup[j] = tmp;
    }

    const size_t configs[] = {4096, 16384, 65536, 111111, 131072, 262144, 524288, 0};
    const int ncfg = (int)(sizeof(configs) / sizeof(configs[0]));

    FILE *csv = fopen("bench_hmap.csv", "w");
    fprintf(csv, "# label nbuckets load put_ms get_ms collisions avg_chain max_chain rehashes\n");

    printf("\n Хеш-таблица\n");
    printf("%-12s %8s %6s %8s %8s %10s %9s %9s %8s\n",
           "mode", "buckets", "load", "put_ms", "get_ms", "collisions", "avg_chain", "max_chain", "rehashes");

    volatile int64_t sink = 0;

    for (int c = 0; c < ncfg; c++) {
        size_t cfg = configs[c];
        char label[32];
        if (cfg == 0) snprintf(label, sizeof(label), "auto(0.7)");
        else snprintf(label, sizeof(label), "%zu", cfg);

        double best_put = 1e30;
        hmap *m = NULL;
        for (int r = 0; r < 3; r++) {
            if (m) hmap_free(m);
            m = (cfg == 0) ? hmap_new() : hmap_new_fixed(cfg);
            double t0 = now();
            for (size_t i = 0; i < N; i++) {
                hmap_put(m, keys[i], (int)i);
            }
            double dt = now() - t0;
            if (dt < best_put) best_put = dt;
        }

        double best_get = 1e30;
        for (int r = 0; r < 5; r++) {
            int64_t acc = 0;
            int val = 0;
            double t0 = now();
            for (size_t i = 0; i < N; i++) {
                if (hmap_get(m, lookup[i], &val) == 0) acc += val;
            }
            double dt = now() - t0;
            if (dt < best_get) best_get = dt;
            sink ^= acc;
        }

        hmap_stats st;
        hmap_get_stats(m, &st);
        double load = (double)st.size / (double)st.nbuckets;
        double avg_chain = st.non_empty_buckets ? (double)st.size / (double)st.non_empty_buckets : 0.0;

        printf("%-12s %8zu %6.2f %8.3f %8.3f %10zu %9.2f %9zu %8zu\n",
               label, st.nbuckets, load, best_put * 1e3, best_get * 1e3,
               st.collisions, avg_chain, st.max_chain, st.rehashes);
        fprintf(csv, "%s %zu %.2f %.3f %.3f %zu %.2f %zu %zu\n",
                label, st.nbuckets, load, best_put * 1e3, best_get * 1e3,
                st.collisions, avg_chain, st.max_chain, st.rehashes);

        hmap_free(m);
    }

    fclose(csv);
    (void)sink;
    free(keys);
    free(lookup);
}

int main(void) {
    bench_sum_million();
    bench_push_front();
    bench_hmap_100k();
    return 0;
}
