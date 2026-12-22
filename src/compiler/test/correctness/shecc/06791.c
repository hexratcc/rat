// expect: 0
int main(int argc, char **argv) {
    if (argc == 99)
        return ((-2147483647 - 1) / -1) + ((-2147483647 - 1) % -1);
    return 0;
}
