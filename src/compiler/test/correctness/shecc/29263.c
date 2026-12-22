// expect: 90
struct flags { int signed_value : 4; unsigned int adjacent : 4; };
int main(void) {
    struct flags value = {-3, 5};
    struct flags *pointer = &value;
    int old = pointer->signed_value++;
    pointer->adjacent += 5;
    return (old + 4) * 64 + (pointer->signed_value + 4) * 8 +
           pointer->adjacent;
}
