// expect: 0
struct flags { int signed_value : 3; unsigned int adjacent : 3; };
int main(void) {
    struct flags value = {0};
    struct flags *pointer = &value;
    return (pointer->signed_value = 7) + pointer->signed_value +
           (pointer->adjacent = 9) + pointer->adjacent;
}
