#include <stdio.h>
#include <math.h>

float sum_fwd(int n) {
    float s = 0.0f;
    for (int i = 1; i <= n; i++) {
        s += 1.0f / (float)i;
    }
    return s;
}

float sum_bwd(int n) {
    float s = 0.0f;
    for (int i = n; i >= 1; i--) {
        s += 1.0f / (float)i;
    }
    return s;
}

float sum_pair(int l, int r) {
    if (l == r) {
        return 1.0f / (float)l;
    }
    int m = l + (r - l) / 2;
    return sum_pair(l, m) + sum_pair(m + 1, r);
}

float sum_kahan(int n) {
    float s = 0.0f;
    float c = 0.0f;
    for (int i = 1; i <= n; i++) {
        float y = 1.0f / (float)i - c;
        float t = s + y;
        c = (t - s) - y;
        s = t;
    }
    return s;
}

long double sum_ref(int n) {
    long double s = 0.0L;
    for (int i = n; i >= 1; i--) {
        s += 1.0L / (long double)i;
    }
    return s;
}

int main(void) {
    int n = 10000000;

    long double ref = sum_ref(n);
    float s1 = sum_fwd(n);
    float s2 = sum_bwd(n);
    float s3 = sum_pair(1, n);
    float s4 = sum_kahan(n);

    printf("ref (long double): %.15f\n\n", (double)ref);
    printf("%-12s %-14.8f rel_err = %.3e\n", "forward",  s1, (double)(fabsl((long double)s1 - ref) / ref));
    printf("%-12s %-14.8f rel_err = %.3e\n", "backward", s2, (double)(fabsl((long double)s2 - ref) / ref));
    printf("%-12s %-14.8f rel_err = %.3e\n", "pairwise", s3, (double)(fabsl((long double)s3 - ref) / ref));
    printf("%-12s %-14.8f rel_err = %.3e\n", "kahan",    s4, (double)(fabsl((long double)s4 - ref) / ref));

    return 0;
}