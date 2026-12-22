// expect: 4
static int global_sizeof_assignment_object;
static int global_sizeof_assignment = sizeof(global_sizeof_assignment_object = 1);
int main(void) {
    return global_sizeof_assignment + global_sizeof_assignment_object;
}
