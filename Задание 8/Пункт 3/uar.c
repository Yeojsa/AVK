#include <stdio.h>

int *make_local(void) {
    int x = 42;
    int *p = &x;
    return p;
}

int main(void) {
    int *p = make_local();
    printf("%d\n", *p);
    return 0;
}
