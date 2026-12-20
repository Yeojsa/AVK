#include <stdio.h>

__attribute__((noinline))
int read_uninit(void) {
    int x;
    return x;
}

int main(void) {
    printf("read_uninit() = %d\n", read_uninit());
    return 0;
}
