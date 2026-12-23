// expect: 7
int main() {
    int arr[10];
    int *p = arr;
    int *q = arr + 7;
    return q - p;
}
