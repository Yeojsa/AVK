#include <stddef.h>
#include <stdio.h>

__attribute__((noinline))
void add_arrays(int *restrict dst, const int *restrict a, const int *restrict b, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        dst[i] = a[i] + b[i];
    }
}

int main(void) {
    int a[16], b[16], dst[16];
    for (int i = 0; i < 16; ++i) {
        a[i] = i;
        b[i] = i * 2;
    }
    add_arrays(dst, a, b, 16);
    printf("%d\n", dst[15]);
    return 0;
}
