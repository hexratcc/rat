// expect: 6
struct flags { unsigned int value : 3; };
int main(void) {
    struct flags flags = {2};
    return (flags.value += 9) + flags.value;
}
