// expect: 7
struct flags { unsigned int value : 3; };
int main(void) {
    struct flags flags = {1};
    struct flags *pointer = &flags;
    return (*pointer).value += 6;
}
