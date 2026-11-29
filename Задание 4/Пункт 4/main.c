#include <stdio.h>
#include <stdint.h>
#include <string.h>

__attribute__((noinline))
float calc(float a, float b, float c) {
    return a * b + c;
}

int main(void) {
    volatile float a = 1.0f + 0x1p-23f;
    volatile float b = 1.0f - 0x1p-23f;
    volatile float c = -1.0f;

    float r = calc(a, b, c);
    uint32_t u;
    memcpy(&u, &r, sizeof u);

    printf("a = %.9g\n", a);
    printf("b = %.9g\n", b);
    printf("c = %.9g\n", c);
    printf("r = %.9g (hex = 0x%08x)\n", r, u);

    return 0;
}