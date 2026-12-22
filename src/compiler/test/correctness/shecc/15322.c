// expect: 90
typedef int *int_ptr;
int main() {
    int arr[5] = {10, 20, 30, 40, 50};
    int_ptr p = arr;
    return p[0] + p[2] + p[4];  /* Multiple array accesses */
}
