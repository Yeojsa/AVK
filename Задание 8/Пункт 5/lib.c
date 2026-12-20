#include <stdlib.h>

int bad_lib_read(void) {
    char *p = malloc(16);
    if (!p) return 0;
    p[0] = 7;
    volatile int v = p[24];
    free(p);
    return v;
}
