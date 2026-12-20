int main(int argc, char **argv) {
    (void)argv;
    int local[100];
    local[0] = 0;
    return local[argc + 100];
}
