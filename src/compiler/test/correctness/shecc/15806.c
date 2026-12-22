// expect: 16
int main() {
    int arr[20];
    int *start = arr;
    int *mid = arr + 10;
    int *end = arr + 18;
    return (end - mid) + (mid - start) - 2;  /* (18-10) + (10-0) - 2 = 8 + 10 - 2 = 16 */
}
