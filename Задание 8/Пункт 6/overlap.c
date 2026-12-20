#include <stddef.h>
#include <stdio.h>

#ifdef USE_RESTRICT
void scale_copy(int *restrict dst, const int *restrict src, size_t n) {
#else
void scale_copy(int *dst, const int *src, size_t n) {
#endif
    for (size_t i = 0; i < n; ++i) {
        dst[i] = src[i] * 2;
    }
}

int main(int argc, char **argv) {
    (void)argv;
    int a[16] = {0};
    a[0] = argc;
    scale_copy(a + 1, a, 15);
    for (int i = 0; i < 16; ++i) {
        printf("%d%s", a[i], i == 15 ? "\n" : " ");
    }
    return 0;
}
