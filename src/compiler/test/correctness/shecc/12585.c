// expect: 42
union number { int integer; char character; };
int main(void) {
    union number value = (union number){42};
    return value.integer;
}
