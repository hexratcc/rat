// expect: 16
static int global_sizeof_unary_object;
static int global_sizeof_unary = sizeof(+global_sizeof_unary_object) +
                                 sizeof(-global_sizeof_unary_object) +
                                 sizeof(~global_sizeof_unary_object) +
                                 sizeof(!global_sizeof_unary_object);
int main(void) { return global_sizeof_unary + global_sizeof_unary_object; }
