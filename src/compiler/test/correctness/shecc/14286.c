// expect: 5
int sizeof_nullable_increment(int value) { return value + 1; }
int main(void) {
    return (1 ? sizeof_nullable_increment : sizeof(int) - 4)(4);
}
