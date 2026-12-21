#include "list.h"
#include <stdlib.h>

void list_init(list *l) {
    if (!l) return;
    l->head = NULL;
    l->size = 0;
}

int list_push_front(list *l, int x) {
    if (!l) return -1;
    node *n = malloc(sizeof(node));
    if (!n) return -1;
    n->value = x;
    n->next = l->head;
    l->head = n;
    l->size++;
    return 0;
}

int list_pop_front(list *l, int *x) {
    if (!l || !l->head) return -1;
    node *n = l->head;
    if (x) *x = n->value;
    l->head = n->next;
    free(n);
    l->size--;
    return 0;
}

void list_free(list *l) {
    if (!l) return;
    node *cur = l->head;
    while (cur) {
        node *nxt = cur->next;
        free(cur);
        cur = nxt;
    }
    l->head = NULL;
    l->size = 0;
}

void list_reverse(list *l) {
    if (!l) return;
    node *prev = NULL;
    node *cur = l->head;
    while (cur) {
        node *nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    l->head = prev;
}
