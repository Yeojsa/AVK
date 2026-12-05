#include <stddef.h>
#include <stdint.h>

typedef struct { int type; int qty; int price; } Order;

size_t count_lower_cmp(const unsigned char *s, size_t n) {
    size_t c = 0;
    for (size_t i = 0; i < n; i++)
        if (s[i] >= 'a' && s[i] <= 'z') c++;
    return c;
}

int64_t process_orders_if(const Order *ord, size_t n) {
    int64_t total = 0;
    for (size_t i = 0; i < n; i++) {
        if (ord[i].type == 0) total += (int64_t)ord[i].qty * ord[i].price;
        else                  total -= (int64_t)ord[i].qty * ord[i].price;
    }
    return total;
}

int64_t cond_inc_if(const int *a, const unsigned char *flag, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int x = a[i];
        if (flag[i]) x++;
        s += x;
    }
    return s;
}

int64_t cond_zero_if(const int *a, const unsigned char *flag, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int x = a[i];
        if (flag[i]) x = 0;
        s += x;
    }
    return s;
}
