#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *p = malloc(4 * sizeof(int));
    p[0] = 42;
    free(p);
    printf("%d\n", p[0]);
    return 0;
}
