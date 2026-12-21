#ifndef VEC_H
#define VEC_H

#include <stddef.h>

typedef struct {
    int *data;
    size_t size, capacity;
} vec;

void vec_init(vec *v);
void vec_free(vec *v);
int  vec_push(vec *v, int x);
int  vec_pop(vec *v, int *x);
int  vec_get(const vec *v, size_t i, int *x);

#endif
