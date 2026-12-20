#include <stdio.h>

__attribute__((noinline))
int map_safe(int x) {
    switch (x) {
        case 0: return 10;
        case 1: return 42;
        case 2: return 7;
        case 3: return 99;
        case 4: return 13;
        default: return -1;
    }
}

__attribute__((noinline))
int map_unreach(int x) {
    switch (x) {
        case 0: return 10;
        case 1: return 42;
        case 2: return 7;
        case 3: return 99;
        case 4: return 13;
        default: __builtin_unreachable();
    }
}

int main(void) {
    volatile int bad = 10;
    printf("map_safe(10)    = %d\n", map_safe(bad));
    printf("map_unreach(10) = %d\n", map_unreach(bad));
    return 0;
}
