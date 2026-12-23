// expect: 8
static int global_sizeof_array_compound = sizeof((int[2]){1, 2});
int main(void) { return global_sizeof_array_compound; }
