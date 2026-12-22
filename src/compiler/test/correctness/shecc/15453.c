// expect: 5
int main() {
    char arr[10];
    char *p = arr;
    char *q = arr + 5;
    int diff = q - p;  /* Should return 5 (5 elements) */
    return diff;
}
