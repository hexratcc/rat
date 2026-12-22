// expect: 4
static int global_sizeof_scalar;
static int global_sizeof_expression = sizeof(global_sizeof_scalar + 1);
int main(void) { return global_sizeof_expression; }
