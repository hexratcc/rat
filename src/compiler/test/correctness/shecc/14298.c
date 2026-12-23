// expect: 5
int wide_nullable_increment(int value) { return value + 1; }
int main(void) {
    return (1 ? wide_nullable_increment : (int)4294967296LL)(4);
}
