// expect: 5
int direct_increment(int value) { return value + 1; }
int direct_decrement(int value) { return value - 1; }
int main(void) { return (1 ? direct_increment : direct_decrement)(4); }
