// expect: 12
static int global_sizeof_inferred_array_compound = sizeof((int[]){1, 2, 3});
int main(void) { return global_sizeof_inferred_array_compound; }
