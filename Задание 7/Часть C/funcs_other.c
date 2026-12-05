#include <stddef.h>
#include <stdint.h>

typedef struct { int type; int qty; int price; } Order;

static unsigned char lower_lut[256];

void init_lut(void) {
    for (int i = 0; i < 256; i++)
        lower_lut[i] = (i >= 'a' && i <= 'z') ? 1 : 0;
}

size_t count_lower_cmp_o2(const unsigned char *s, size_t n) {
    size_t c = 0;
    for (size_t i = 0; i < n; i++)
        c += (unsigned char)(s[i] - 'a') <= ('z' - 'a');
    return c;
}

size_t count_lower_lut(const unsigned char *s, size_t n) {
    size_t c = 0;
    for (size_t i = 0; i < n; i++)
        c += lower_lut[s[i]];
    return c;
}

int64_t process_orders_split(const Order *ord, size_t n, Order *buys, Order *sells) {
    size_t nb = 0, ns = 0;
    for (size_t i = 0; i < n; i++) {
        if (ord[i].type == 0) buys[nb++] = ord[i];
        else                  sells[ns++] = ord[i];
    }
    int64_t total = 0;
    for (size_t i = 0; i < nb; i++) total += (int64_t)buys[i].qty * buys[i].price;
    for (size_t i = 0; i < ns; i++) total -= (int64_t)sells[i].qty * sells[i].price;
    return total;
}

int64_t cond_inc_arith(const int *a, const unsigned char *flag, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int f = flag[i] != 0;
        s += a[i] + f;
    }
    return s;
}

int64_t cond_zero_arith(const int *a, const unsigned char *flag, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int f = (flag[i] == 0);
        s += a[i] * f;
    }
    return s;
}

int64_t cond_zero_cmov(const int *a, const unsigned char *flag, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        s += flag[i] ? 0 : a[i];
    }
    return s;
}
