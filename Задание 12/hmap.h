#ifndef HMAP_H
#define HMAP_H

#include <stddef.h>
#include <stdint.h>

typedef struct hmap hmap;

typedef struct {
    size_t size;
    size_t nbuckets;
    size_t non_empty_buckets;
    size_t collisions;
    size_t max_chain;
    size_t rehashes;
} hmap_stats;

hmap *hmap_new(void);
hmap *hmap_new_fixed(size_t nbuckets);
void  hmap_free(hmap *m);
int   hmap_put(hmap *m, uint64_t key, int value);
int   hmap_get(const hmap *m, uint64_t key, int *value);
int   hmap_remove(hmap *m, uint64_t key);
void  hmap_get_stats(const hmap *m, hmap_stats *st);

#endif
