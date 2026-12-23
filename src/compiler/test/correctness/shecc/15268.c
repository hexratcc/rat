// expect: 88
typedef int *int_ptr;
int global_value = 88;
int_ptr global_ptr;
int main() {
    global_ptr = &global_value;
    return *global_ptr;  /* Global typedef pointer - WORKING */
}
