#include <stdio.h>

__attribute__((noinline))
int deref_check(int *p) {
    int v = *p;
    if (p == NULL) {
        return -1;
    }
    return v;
}

int main(void) {
    printf("deref_check(NULL) = %d\n", deref_check(NULL));
    return 0;
}
