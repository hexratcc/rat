// expect: 5
int cast_nullable_increment(int value) { return value + 1; }
int main(void) { return (1 ? cast_nullable_increment : (int)0)(4); }
