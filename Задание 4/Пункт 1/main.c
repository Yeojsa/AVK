#include <stdio.h>
#include <stdint.h>
#include <string.h>

void print_float(float f) {
    uint32_t u;
    memcpy(&u, &f, sizeof u);
    uint32_t s = (u >> 31) & 1u;
    uint32_t e = (u >> 23) & 0xFFu;
    uint32_t m = u & 0x7FFFFFu;
    printf("%-14g s=%u e=%3u (2^%4d) m=0x%06x\n",
           f, s, e, (int)e - 127, m);
}

int main(void) {
    float a[] = {
        1.0f,
        -6.25f,
        0.1f,
        1e-40f,
        1.0f / 0.0f,
        0.0f / 0.0f
    };
    int n = sizeof(a) / sizeof(a[0]);

    for (int i = 0; i < n; i++) {
        print_float(a[i]);
    }

    return 0;
}