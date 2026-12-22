// expect: 123
int get_char() {
    int x = 123;
    return (char)x;
}

int main() {
    return get_char();  /* Returns 123 */
}
