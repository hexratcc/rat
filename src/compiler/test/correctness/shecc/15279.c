// expect: 100
typedef int *int_ptr;
int main() {
    int val = 100;
    int_ptr p = &val;  /* Initialize at declaration */
    int result = *p;
    return result;  /* Indirect usage - WORKING */
}
