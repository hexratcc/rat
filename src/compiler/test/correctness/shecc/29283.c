// expect: 2
struct flags { unsigned int value : 3; };
int main(void) {
    struct flags flags = {1};
    return (flags.value - 8 < 0) + ((~flags.value) < 0);
}
