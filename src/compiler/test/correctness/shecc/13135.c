// expect: 40
struct point { int x; int y; };
int main() {
    /* Verify that regular int arrays still work correctly */
    int arr[3] = {10, 15, 10};

    /* Verify that individual struct initialization still works */
    struct point p = {5, 0};

    return arr[0] + arr[1] + arr[2] + p.x;  /* 10 + 15 + 10 + 5 = 40 */
}
