#include "ring.h"
#include <stdlib.h>

int ring_init(ring *q, size_t capacity) {
    if (!q) return -1;
    q->data = NULL;
    q->capacity = 0;
    q->head = 0;
    q->size = 0;

    if (capacity == 0 || (capacity & (capacity - 1)) != 0) {
        return -1;
    }
    if (capacity > (size_t)-1 / sizeof(int)) {
        return -1;
    }
    q->data = malloc(capacity * sizeof(int));
    if (!q->data) return -1;
    q->capacity = capacity;
    return 0;
}

int ring_push(ring *q, int x) {
    if (!q || !q->data || q->size == q->capacity) return -1;
    size_t tail = (q->head + q->size) & (q->capacity - 1);
    q->data[tail] = x;
    q->size++;
    return 0;
}

int ring_pop(ring *q, int *x) {
    if (!q || !q->data || q->size == 0) return -1;
    int val = q->data[q->head];
    q->head = (q->head + 1) & (q->capacity - 1);
    q->size--;
    if (x) *x = val;
    return 0;
}

void ring_free(ring *q) {
    if (!q) return;
    free(q->data);
    q->data = NULL;
    q->capacity = 0;
    q->head = 0;
    q->size = 0;
}
