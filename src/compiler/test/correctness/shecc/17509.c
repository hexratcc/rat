// expect: 4
static int global_sizeof_prefix_object;
static int global_sizeof_prefix = sizeof(++global_sizeof_prefix_object);
int main(void) {
    return global_sizeof_prefix + global_sizeof_prefix_object;
}
