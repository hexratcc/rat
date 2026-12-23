// expect: 0
int main(void) {
    int *arr = (int[]){1, 2, 3, 4, 5};
    return arr[0] != 1 || arr[4] != 5;
}
