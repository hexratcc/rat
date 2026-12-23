// expect: 1
struct flags { unsigned int value : 3; };
int main(void) {
    struct flags flags = {0};
    return flags.value = 9;
}
