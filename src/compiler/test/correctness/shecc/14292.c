// expect: 5
int narrow_nullable_increment(int value) { return value + 1; }
int main(void) {
    return (1 ? narrow_nullable_increment : (unsigned char)256)(4);
}
