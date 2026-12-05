#include "../common.h"
#include <stdio.h>

typedef struct { int type; int qty; int price; } Order;

void init_lut(void);
size_t count_lower_cmp(const unsigned char *s, size_t n);
size_t count_lower_cmp_o2(const unsigned char *s, size_t n);
size_t count_lower_lut(const unsigned char *s, size_t n);
int64_t process_orders_if(const Order *ord, size_t n);
int64_t process_orders_split(const Order *ord, size_t n, Order *buys, Order *sells);
int64_t cond_inc_if(const int *a, const unsigned char *flag, size_t n);
int64_t cond_inc_arith(const int *a, const unsigned char *flag, size_t n);
int64_t cond_zero_if(const int *a, const unsigned char *flag, size_t n);
int64_t cond_zero_arith(const int *a, const unsigned char *flag, size_t n);
int64_t cond_zero_cmov(const int *a, const unsigned char *flag, size_t n);

#define BENCH(label, N, call) do { \
    double _t[7]; \
    sink += (int64_t)(call); \
    for (int _i = 0; _i < 7; _i++) { \
        uint64_t _t0 = now_ns(); \
        sink += (int64_t)(call); \
        uint64_t _t1 = now_ns(); \
        _t[_i] = (double)(_t1 - _t0) / (double)(N); \
    } \
    printf("%s,%.4f\n", label, median(_t, 7)); \
} while (0)

int main(void) {
    const size_t N = 1000000;
    init_lut();

    unsigned char *str = malloc(N);
    Order *ord   = malloc(N * sizeof(Order));
    Order *buys  = malloc(N * sizeof(Order));
    Order *sells = malloc(N * sizeof(Order));
    int *arr     = malloc(N * sizeof(int));
    unsigned char *flag = malloc(N);

    srand(42);
    for (size_t i = 0; i < N; i++) {
        str[i] = (unsigned char)(32 + rand() % 95);
        ord[i].type  = rand() & 1;
        ord[i].qty   = 1 + rand() % 100;
        ord[i].price = 1 + rand() % 500;
        arr[i]  = rand() % 1000;
        flag[i] = (unsigned char)(rand() & 1);
    }

    if (count_lower_cmp(str, N) != count_lower_lut(str, N) ||
        count_lower_cmp(str, N) != count_lower_cmp_o2(str, N) ||
        process_orders_if(ord, N) != process_orders_split(ord, N, buys, sells) ||
        cond_inc_if(arr, flag, N) != cond_inc_arith(arr, flag, N) ||
        cond_zero_if(arr, flag, N) != cond_zero_arith(arr, flag, N) ||
        cond_zero_if(arr, flag, N) != cond_zero_cmov(arr, flag, N)) {
        fprintf(stderr, "Mismatch!\n");
        return 1;
    }

    printf("test,ns_per_elem\n");
    BENCH("ascii_cmp_branchy", N, count_lower_cmp(str, N));
    BENCH("ascii_cmp_branchless", N, count_lower_cmp_o2(str, N));
    BENCH("ascii_lut_256", N, count_lower_lut(str, N));
    BENCH("orders_single_if", N, process_orders_if(ord, N));
    BENCH("orders_split_2pass", N, process_orders_split(ord, N, buys, sells));
    BENCH("flag_inc_if", N, cond_inc_if(arr, flag, N));
    BENCH("flag_inc_arith", N, cond_inc_arith(arr, flag, N));
    BENCH("flag_zero_if", N, cond_zero_if(arr, flag, N));
    BENCH("flag_zero_arith", N, cond_zero_arith(arr, flag, N));
    BENCH("flag_zero_cmov", N, cond_zero_cmov(arr, flag, N));

    free(str); free(ord); free(buys); free(sells); free(arr); free(flag);
    return 0;
}
