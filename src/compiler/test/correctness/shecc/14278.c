// expect: 5
int direct_nullable_increment(int value) { return value + 1; }
int main(void) { return (1 ? direct_nullable_increment : 0)(4); }
