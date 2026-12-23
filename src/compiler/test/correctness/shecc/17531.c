// expect: 5
static int global_sizeof_bare_unary_object;
static int global_sizeof_bare_unary = sizeof -global_sizeof_bare_unary_object + 1;
int main(void) { return global_sizeof_bare_unary + global_sizeof_bare_unary_object; }
