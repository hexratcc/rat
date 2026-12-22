// expect: 4
static int global_sizeof_compound = sizeof((int){1});
int main(void) { return global_sizeof_compound; }
