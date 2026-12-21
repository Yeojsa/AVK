#include "vec.h"
#include "list.h"
#include "ring.h"
#include "hmap.h"

#include <assert.h>
#include <stdio.h>

static void test_vec(void) {
    vec v;
    vec_init(&v);
    int x = 0;

    assert(v.size == 0 && v.capacity == 0);
    assert(vec_pop(&v, &x) == -1);
    assert(vec_get(&v, 0, &x) == -1);

    assert(vec_push(&v, 42) == 0);
    assert(v.size == 1 && v.capacity == 8);
    assert(vec_get(&v, 0, &x) == 0 && x == 42);
    assert(vec_get(&v, 1, &x) == -1);
    assert(vec_pop(&v, &x) == 0 && x == 42);
    assert(v.size == 0);
    assert(vec_pop(&v, &x) == -1);

    size_t prev_cap = v.capacity;
    int doublings = 0;
    for (int i = 0; i < 100000; i++) {
        assert(vec_push(&v, i * 3 - 7) == 0);
        if (v.capacity != prev_cap) {
            assert(v.capacity == prev_cap * 2);
            prev_cap = v.capacity;
            doublings++;
        }
    }
    assert(doublings > 10);
    assert(v.size == 100000);
    assert(vec_get(&v, 100000, &x) == -1);

    for (size_t i = 0; i < 100000; i++) {
        assert(vec_get(&v, i, &x) == 0 && x == (int)i * 3 - 7);
    }
    for (int i = 99999; i >= 0; i--) {
        assert(vec_pop(&v, &x) == 0 && x == i * 3 - 7);
    }
    assert(v.size == 0);

    vec_free(&v);
    vec_free(&v);
    printf("[OK] vec\n");
}

static void test_list(void) {
    list l;
    list_init(&l);
    int x = 0;

    assert(list_pop_front(&l, &x) == -1);
    list_reverse(&l);
    assert(l.head == NULL && l.size == 0);

    assert(list_push_front(&l, 77) == 0);
    list_reverse(&l);
    assert(l.size == 1);
    assert(list_pop_front(&l, &x) == 0 && x == 77);
    assert(l.size == 0 && l.head == NULL);

    for (int i = 0; i < 10000; i++) {
        assert(list_push_front(&l, i) == 0);
    }
    node *old_head = l.head;
    list_reverse(&l);
    assert(old_head->next == NULL && old_head->value == 9999);
    assert(l.size == 10000);

    for (int i = 0; i < 5000; i++) {
        assert(list_pop_front(&l, &x) == 0 && x == i);
    }
    assert(l.size == 5000);

    list_free(&l);
    assert(l.head == NULL && l.size == 0);
    list_free(&l);
    printf("[OK] list\n");
}

static void test_ring(void) {
    ring q;
    int x = 0;

    assert(ring_init(&q, 0) == -1);
    assert(ring_init(&q, 3) == -1);
    assert(ring_init(&q, 10) == -1);

    assert(ring_init(&q, 16) == 0);
    assert(ring_pop(&q, &x) == -1);

    for (int i = 0; i < 16; i++) {
        assert(ring_push(&q, i) == 0);
    }
    assert(q.size == 16);
    assert(ring_push(&q, 999) == -1);
    for (int i = 0; i < 16; i++) {
        assert(ring_pop(&q, &x) == 0 && x == i);
    }
    assert(q.size == 0);
    assert(ring_pop(&q, &x) == -1);

    int next_push = 0, next_pop = 0;
    for (int i = 0; i < 8; i++) {
        assert(ring_push(&q, next_push++) == 0);
    }
    for (int step = 0; step < 1000000; step++) {
        assert(ring_pop(&q, &x) == 0 && x == next_pop++);
        assert(ring_push(&q, next_push++) == 0);
        assert(q.capacity == 16 && q.size == 8);
    }
    for (int i = 0; i < 8; i++) {
        assert(ring_pop(&q, &x) == 0 && x == next_pop++);
    }
    assert(q.size == 0 && next_pop == next_push);

    ring_free(&q);
    ring_free(&q);
    printf("OK\n");
}

static void test_hmap(void) {
    hmap *m = hmap_new();
    assert(m != NULL);
    int v = 0;

    assert(hmap_get(m, 123, &v) == -1);
    assert(hmap_remove(m, 123) == -1);

    assert(hmap_put(m, 42, 100) == 0);
    assert(hmap_get(m, 42, &v) == 0 && v == 100);
    assert(hmap_put(m, 42, 200) == 0);
    assert(hmap_get(m, 42, &v) == 0 && v == 200);

    hmap_stats st;
    hmap_get_stats(m, &st);
    assert(st.size == 1);

    assert(hmap_remove(m, 42) == 0);
    assert(hmap_get(m, 42, &v) == -1);
    assert(hmap_remove(m, 42) == -1);

    const uint64_t N = 50000;
    for (uint64_t k = 0; k < N; k++) {
        assert(hmap_put(m, k * 7 + 1, (int)(k * 2)) == 0);
    }
    for (uint64_t k = 0; k < 1000; k++) {
        assert(hmap_put(m, k * 7 + 1, (int)(k * 2 + 1)) == 0);
    }
    hmap_get_stats(m, &st);
    assert(st.size == N);
    assert(st.rehashes > 5);
    assert((double)st.size / (double)st.nbuckets <= 0.700001);

    for (uint64_t k = 0; k < N; k++) {
        int expected = (k < 1000) ? (int)(k * 2 + 1) : (int)(k * 2);
        assert(hmap_get(m, k * 7 + 1, &v) == 0 && v == expected);
    }

    for (uint64_t k = 0; k < N; k += 2) {
        assert(hmap_remove(m, k * 7 + 1) == 0);
    }
    hmap_get_stats(m, &st);
    assert(st.size == N / 2);

    for (uint64_t k = 0; k < N; k++) {
        if (k % 2 == 0) {
            assert(hmap_get(m, k * 7 + 1, &v) == -1);
        } else {
            int expected = (k < 1000) ? (int)(k * 2 + 1) : (int)(k * 2);
            assert(hmap_get(m, k * 7 + 1, &v) == 0 && v == expected);
        }
    }

    hmap_free(m);
    hmap_free(NULL);
    printf("OK\n", st.rehashes, st.nbuckets);
}

int main(void) {
    test_vec();
    test_list();
    test_ring();
    test_hmap();
    printf("Все тесты пройдены\n");
    return 0;
}
