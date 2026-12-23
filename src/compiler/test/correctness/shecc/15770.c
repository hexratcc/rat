// expect: -5
int main() {
    int arr[10];
    int *p = arr + 8;
    int *q = arr + 3;
    return q - p;  /* 3 - 8 = -5, wraps to 251 in exit code */
}
