// expect: 4
static int global_sizeof_comma_object;
static int global_sizeof_comma = sizeof((global_sizeof_comma_object++, 1));
int main(void) { return global_sizeof_comma + global_sizeof_comma_object; }
