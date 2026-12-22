// expect: 4
static int global_sizeof_grouped_scalar;
static int global_sizeof_nested_group = sizeof(((global_sizeof_grouped_scalar)));
int main(void) { return global_sizeof_nested_group; }
