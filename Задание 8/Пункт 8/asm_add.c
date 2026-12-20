#include <stdio.h>
#include <x86intrin.h>

__attribute__((noinline))
long add_asm(long a, long b) {
    asm("addq %1, %0" : "+r"(a) : "r"(b) : "cc");
    return a;
}

__attribute__((noinline))
long add_plain(long a, long b) {
    return a + b;
}

__attribute__((noinline))
long add_intrin(long a, long b) {
    __m128i va = _mm_cvtsi64_si128(a);
    __m128i vb = _mm_cvtsi64_si128(b);
    return _mm_cvtsi128_si64(_mm_add_epi64(va, vb));
}

__attribute__((noinline))
long const_plain(void) {
    long a = 10, b = 20;
    return a + b;
}

__attribute__((noinline))
long const_intrin(void) {
    __m128i va = _mm_cvtsi64_si128(10);
    __m128i vb = _mm_cvtsi64_si128(20);
    return _mm_cvtsi128_si64(_mm_add_epi64(va, vb));
}

__attribute__((noinline))
long const_asm(void) {
    long a = 10, b = 20;
    asm("addq %1, %0" : "+r"(a) : "r"(b) : "cc");
    return a;
}

int main(void) {
    long pairs[][2] = {
        {10, 20},
        {-5, 3},
        {-100, -250},
        {1000000000000L, -999999999999L}
    };
    for (size_t i = 0; i < 4; ++i) {
        long a = pairs[i][0], b = pairs[i][1];
        printf("(%ld) + (%ld): asm=%ld, plain=%ld, intrin=%ld\n",
               a, b, add_asm(a, b), add_plain(a, b), add_intrin(a, b));
    }
    printf("const: plain=%ld, intrin=%ld, asm=%ld\n",
           const_plain(), const_intrin(), const_asm());
    return 0;
}
