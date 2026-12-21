#ifndef RING_H
#define RING_H

#include <stddef.h>

typedef struct {
    int *data;
    size_t capacity, head, size;
} ring;

int  ring_init(ring *q, size_t capacity);
int  ring_push(ring *q, int x);
int  ring_pop(ring *q, int *x);
void ring_free(ring *q);

#endif
