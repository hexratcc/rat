// expect: 30
int main() {
    const int arr[] = {10, 20, 30, 40};
    const int *ptr = arr;
    ptr = ptr + 2;
    return *ptr;
}
