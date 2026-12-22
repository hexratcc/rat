// expect: 0
enum { MINUS_ONE = -1 };
int main(int argc, char **argv) {
    if (argc == 99)
        return (int) (((-9223372036854775807LL - 1) / -1LL) +
                      ((-9223372036854775807LL - 1) % -1LL) +
                      ((-9223372036854775807LL - 1) / MINUS_ONE));
    return 0;
}
