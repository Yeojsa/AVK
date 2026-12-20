#include <stddef.h>
#include <stdio.h>

__attribute__((noinline))
int load_ints(const int *q) {
    return q[0] + q[1];
}

__attribute__((noinline))
int read_aligned(const void *p) {
    const int *q = (const int *)__builtin_assume_aligned(p, 32);
    return load_ints(q);
}

int main(void) {
    _Alignas(32) unsigned char buf[64];
    for (size_t i = 0; i < sizeof(buf); ++i) {
        buf[i] = (unsigned char)i;
    }
    int res = read_aligned(buf + 1);
    printf("read_aligned(buf + 1) = %d\n", res);
    return 0;
}
