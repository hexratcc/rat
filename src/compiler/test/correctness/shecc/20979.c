// expect: 42
union number { int integer; char character; };
int main(void) {
    const union number value = {42};
    return value.integer;
}
