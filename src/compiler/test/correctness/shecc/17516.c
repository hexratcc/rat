// expect: 4
static int global_sizeof_postfix_object;
static int global_sizeof_postfix = sizeof(global_sizeof_postfix_object++);
int main(void) {
    return global_sizeof_postfix + global_sizeof_postfix_object;
}
