// expect: 10
struct flags { unsigned int value : 3; unsigned int adjacent : 3; };
int main(void) {
    struct flags flags = {2, 4};
    struct flags *pointer = &flags;
    return (pointer->value += 9) + pointer->value + pointer->adjacent;
}
