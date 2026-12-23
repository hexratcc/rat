// expect: 40
union number { int value; char bytes[4]; };
union number make_number(int value) {
    union number result;
    result.value = value;
    return result;
}
int take_number(union number value) { return value.value; }
int main(void) {
    union number (*callback)(int) = make_number;
    union number indirect = callback(17);
    return indirect.value + take_number(make_number(23));
}
