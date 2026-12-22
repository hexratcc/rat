// expect: 50
int main() {
    int arr[3];
    int *ptr;
    arr[0] = 10; arr[1] = 20; arr[2] = 30;
    ptr = arr;
    ptr[0] = 50;  /* should modify arr[0] */
    return arr[0];
}
