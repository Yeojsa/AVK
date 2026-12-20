#include <stdio.h>

__attribute__((noinline))
void init_first(int *a) {
    a[0] = 0;
}

int main(int argc, char **argv) {
    (void)argv;
    int a[2];
    init_first(a);
    if (a[argc != 1]) {
        puts("nonzero");
    }
    return 0;
}
