#include <stdio.h>
#include <stdlib.h>
#include <xmmintrin.h>

#ifdef _WIN32
#include <windows.h>
static double now_sec(void) {
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)f.QuadPart;
}
#else
#include <time.h>
static double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}
#endif

__attribute__((noinline))
float mul_loop(const volatile float *p, float a, float b, int n) {
    float x = *p;
    for (int i = 0; i < n; i++) {
        x = x * a;
        x = x * b;
    }
    return x;
}

static int cmp_d(const void *p1, const void *p2) {
    double d1 = *(const double *)p1;
    double d2 = *(const double *)p2;
    return (d1 > d2) - (d1 < d2);
}

static double get_med(const double t[5]) {
    double s[5];
    for (int i = 0; i < 5; i++) {
        s[i] = t[i];
    }
    qsort(s, 5, sizeof(double), cmp_d);
    return s[2];
}

static void show_stat(const char *name, const double t[5], float r) {
    double s[5];
    double sum = 0.0;
    for (int i = 0; i < 5; i++) {
        s[i] = t[i];
        sum += t[i];
    }
    qsort(s, 5, sizeof(double), cmp_d);
    printf("%-10s | med=%.6f s | avg=%.6f s | min=%.6f s | max=%.6f s | res=%g\n",
           name, s[2], sum / 5.0, s[0], s[4], r);
}

int main(void) {
    int n = 10000000;
    volatile float x1 = 1.0f;
    volatile float x2 = 1e-38f;
    float a = 0.5f;
    float b = 2.0f;

    double t1[5], t2[5], t3[5];
    float r1 = 0.0f, r2 = 0.0f, r3 = 0.0f;

    for (int k = 0; k < 5; k++) {
        double s = now_sec();
        r1 = mul_loop(&x1, a, b, n);
        t1[k] = now_sec() - s;
    }

    for (int k = 0; k < 5; k++) {
        double s = now_sec();
        r2 = mul_loop(&x2, a, b, n);
        t2[k] = now_sec() - s;
    }

    unsigned int csr = _mm_getcsr();
    _mm_setcsr(csr | 0x8040u);

    for (int k = 0; k < 5; k++) {
        double s = now_sec();
        r3 = mul_loop(&x2, a, b, n);
        t3[k] = now_sec() - s;
    }

    _mm_setcsr(csr);

    printf("Run |   normal (s) |  subnorm (s) |  FTZ/DAZ (s)\n");
    for (int k = 0; k < 5; k++) {
        printf(" %d  |   %.6f   |   %.6f   |   %.6f\n", k + 1, t1[k], t2[k], t3[k]);
    }
    printf("\n");
    show_stat("normal",  t1, r1);
    show_stat("subnorm", t2, r2);
    show_stat("ftz_daz", t3, r3);
    printf("\nSlowdown (subnorm / normal): %.2fx\n", get_med(t2) / get_med(t1));
    printf("Speedup  (subnorm / ftz):    %.2fx\n", get_med(t2) / get_med(t3));

    return 0;
}