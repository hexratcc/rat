// expect: 10
struct value { int first; };
int first(struct value input) {
    return input.first;
}
int main(void) {
    struct value input = {10};
    return first(input);
}
