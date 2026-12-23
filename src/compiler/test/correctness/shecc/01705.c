// expect: 0
typedef int abstract_triple[3];
int global_pointer_array_size = sizeof(int *[2]);
int global_array_of_array_pointers_size = sizeof(int (*[2])[3]);
int global_typedef_array_size = sizeof(abstract_triple[2]);
int pointer_array_bound[sizeof(char *const[3])];
enum { array_of_array_pointers_size = sizeof(int (*[4])[3]) };
int main(void)
{
    int local_bound[sizeof(int *[2][2])];
    switch (2 * sizeof(int *)) {
    case sizeof(int *[2]):
        break;
    default:
        return 1;
    }
    return global_pointer_array_size != 2 * sizeof(int *) ||
           global_array_of_array_pointers_size != 2 * sizeof(int *) ||
           global_typedef_array_size != 6 * sizeof(int) ||
           sizeof(pointer_array_bound) != 3 * sizeof(char *) * sizeof(int) ||
           array_of_array_pointers_size != 4 * sizeof(int *) ||
           sizeof(local_bound) != 4 * sizeof(int *) * sizeof(int) ||
           sizeof(int *[2]) != 2 * sizeof(int *) ||
           sizeof(int (*[2])[3]) != 2 * sizeof(int *) ||
           sizeof(char ([2])[3]) != 6 ||
           sizeof(abstract_triple[2]) != 6 * sizeof(int);
}
