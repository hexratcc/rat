// expect: 18
int get_value(const int x) {
    const int multiplier = 2;
    return x * multiplier;
}
int main() {
    const int input = 9;
    return get_value(input);
}
