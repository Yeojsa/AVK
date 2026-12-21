#include "hmap.h"
#include <stdlib.h>

typedef struct hnode {
    uint64_t key;
    int value;
    struct hnode *next;
} hnode;

struct hmap {
    hnode **buckets;
    size_t nbuckets;
    size_t size;
    size_t rehashes;
    int auto_rehash;
    int is_pow2;
};

static inline uint64_t hash_u64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static inline size_t bucket_index(const hmap *m, uint64_t key) {
    uint64_t h = hash_u64(key);
    return m->is_pow2 ? (size_t)(h & (m->nbuckets - 1)) : (size_t)(h % m->nbuckets);
}

static hmap *hmap_alloc(size_t nbuckets, int auto_rehash) {
    if (nbuckets == 0) return NULL;
    hmap *m = malloc(sizeof(hmap));
    if (!m) return NULL;
    m->buckets = calloc(nbuckets, sizeof(hnode *));
    if (!m->buckets) {
        free(m);
        return NULL;
    }
    m->nbuckets = nbuckets;
    m->size = 0;
    m->rehashes = 0;
    m->auto_rehash = auto_rehash;
    m->is_pow2 = (nbuckets & (nbuckets - 1)) == 0;
    return m;
}

hmap *hmap_new(void) {
    return hmap_alloc(16, 1);
}

hmap *hmap_new_fixed(size_t nbuckets) {
    return hmap_alloc(nbuckets, 0);
}

void hmap_free(hmap *m) {
    if (!m) return;
    for (size_t i = 0; i < m->nbuckets; i++) {
        hnode *cur = m->buckets[i];
        while (cur) {
            hnode *nxt = cur->next;
            free(cur);
            cur = nxt;
        }
    }
    free(m->buckets);
    free(m);
}

static int hmap_rehash(hmap *m, size_t new_nbuckets) {
    hnode **new_buckets = calloc(new_nbuckets, sizeof(hnode *));
    if (!new_buckets) return -1;

    int new_pow2 = (new_nbuckets & (new_nbuckets - 1)) == 0;
    for (size_t i = 0; i < m->nbuckets; i++) {
        hnode *cur = m->buckets[i];
        while (cur) {
            hnode *nxt = cur->next;
            uint64_t h = hash_u64(cur->key);
            size_t idx = new_pow2 ? (size_t)(h & (new_nbuckets - 1))
                                  : (size_t)(h % new_nbuckets);
            cur->next = new_buckets[idx];
            new_buckets[idx] = cur;
            cur = nxt;
        }
    }

    free(m->buckets);
    m->buckets = new_buckets;
    m->nbuckets = new_nbuckets;
    m->is_pow2 = new_pow2;
    m->rehashes++;
    return 0;
}

int hmap_put(hmap *m, uint64_t key, int value) {
    if (!m) return -1;

    size_t idx = bucket_index(m, key);
    for (hnode *cur = m->buckets[idx]; cur; cur = cur->next) {
        if (cur->key == key) {
            cur->value = value;
            return 0;
        }
    }

    if (m->auto_rehash && (m->size + 1) * 10 > m->nbuckets * 7) {
        if (hmap_rehash(m, m->nbuckets * 2) != 0) return -1;
        idx = bucket_index(m, key);
    }

    hnode *n = malloc(sizeof(hnode));
    if (!n) return -1;
    n->key = key;
    n->value = value;
    n->next = m->buckets[idx];
    m->buckets[idx] = n;
    m->size++;
    return 0;
}

int hmap_get(const hmap *m, uint64_t key, int *value) {
    if (!m) return -1;
    size_t idx = bucket_index(m, key);
    for (const hnode *cur = m->buckets[idx]; cur; cur = cur->next) {
        if (cur->key == key) {
            if (value) *value = cur->value;
            return 0;
        }
    }
    return -1;
}

int hmap_remove(hmap *m, uint64_t key) {
    if (!m) return -1;
    size_t idx = bucket_index(m, key);
    hnode **pp = &m->buckets[idx];
    while (*pp) {
        hnode *cur = *pp;
        if (cur->key == key) {
            *pp = cur->next;
            free(cur);
            m->size--;
            return 0;
        }
        pp = &cur->next;
    }
    return -1;
}

void hmap_get_stats(const hmap *m, hmap_stats *st) {
    if (!m || !st) return;
    st->size = m->size;
    st->nbuckets = m->nbuckets;
    st->non_empty_buckets = 0;
    st->collisions = 0;
    st->max_chain = 0;
    st->rehashes = m->rehashes;

    for (size_t i = 0; i < m->nbuckets; i++) {
        size_t len = 0;
        for (const hnode *cur = m->buckets[i]; cur; cur = cur->next) {
            len++;
        }
        if (len > 0) {
            st->non_empty_buckets++;
            if (len > 1) st->collisions += (len - 1);
            if (len > st->max_chain) st->max_chain = len;
        }
    }
}
