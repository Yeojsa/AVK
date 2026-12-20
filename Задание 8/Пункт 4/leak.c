#include <stdio.h>
#include <stdlib.h>

__attribute__((noinline))
void make_leak(void) {
    char * volatile p = malloc(10);
    if (p) {
        p[0] = 'A';
        printf("%c\n", p[0]);
    }
}

int main(void) {
    make_leak();
    return 0;
}
