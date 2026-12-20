#include <stdio.h>

int bad_lib_read(void);

int main(void) {
    printf("lib returned: %d\n", bad_lib_read());
    return 0;
}
