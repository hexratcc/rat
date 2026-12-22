// expect: 4
int get_value() { return 42; }
int main() {
    return sizeof(get_value());
}
