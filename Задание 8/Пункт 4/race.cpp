#include <iostream>
#include <thread>

volatile bool ready = false;
volatile bool done = false;

int main() {
    std::thread t1([] {
        while (!ready) {
        }
        done = true;
    });

    std::thread t2([] {
        ready = true;
        while (!done) {
        }
    });

    t1.join();
    t2.join();
    std::cout << "finished: " << ready << " " << done << "\n";
    return 0;
}
