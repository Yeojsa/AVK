#include <iostream>

__attribute__((noinline))
int half_plain(int x) {
    return x / 2;
}

__attribute__((noinline))
int half_assume(int x) {
    [[assume(x >= 0)]];
    return x / 2;
}

int main() {
    volatile int v = -1;
    std::cout << "half_plain(-1)  = " << half_plain(v) << "\n";
    std::cout << "half_assume(-1) = " << half_assume(v) << "\n";
    return 0;
}
