#include "vec.h"
#include <stdlib.h>

void vec_init(vec *v) {
    if (!v) return;
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

void vec_free(vec *v) {
    if (!v) return;
    free(v->data);
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

int vec_push(vec *v, int x) {
    if (!v) return -1;
    if (v->size == v->capacity) {
        size_t new_cap = v->capacity ? v->capacity * 2 : 8;
        if (new_cap < v->capacity || new_cap > (size_t)-1 / sizeof(int)) {
            return -1;
        }
        int *new_data = realloc(v->data, new_cap * sizeof(int));
        if (!new_data) return -1;
        v->data = new_data;
        v->capacity = new_cap;
    }
    v->data[v->size++] = x;
    return 0;
}

int vec_pop(vec *v, int *x) {
    if (!v || v->size == 0) return -1;
    int val = v->data[--v->size];
    if (x) *x = val;
    return 0;
}

int vec_get(const vec *v, size_t i, int *x) {
    if (!v || i >= v->size) return -1;
    if (x) *x = v->data[i];
    return 0;
}
