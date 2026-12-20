#include <stdio.h>

int elements[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

__attribute__((noinline))
int contains(int x) {
    for (int i = 0; i <= 10; ++i) {
        if (elements[i] == x) {
            return 1;
        }
    }
    return 0;
}

int main(void) {
    printf("contains(42) = %d\n", contains(42));
    return 0;
}
