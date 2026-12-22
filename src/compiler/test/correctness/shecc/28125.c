// expect: 0
void fill_array(int *arr, int size) {
    int i;
    for (i = 0; i < size; i++) {
        *(arr + i) = i;  // Pointer arithmetic assignment
    }
}
int main() {
    // Test compilation of pointer arithmetic assignments
    return 0;
}
