// expect: 5
union number { int integer; char character; };
int main(void) {
    union number value = {.character = 5};
    return value.character;
}
