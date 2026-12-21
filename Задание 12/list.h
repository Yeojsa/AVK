#ifndef LIST_H
#define LIST_H

#include <stddef.h>

typedef struct node {
    int value;
    struct node *next;
} node;

typedef struct {
    node *head;
    size_t size;
} list;

void list_init(list *l);
int  list_push_front(list *l, int x);
int  list_pop_front(list *l, int *x);
void list_free(list *l);
void list_reverse(list *l);

#endif
