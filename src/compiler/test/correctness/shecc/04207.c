// expect: 0
int id(int value) { return value; }
int main(void) {
    int arr[4] = {1, 2, 3, 4}, *p = arr, *q = arr, x = 3;
    char c = 100, *cp = (char *) p + 1;
    if (cp - (char *) p != 1 || (char *) p + 1 - (char *) p != 1) return 1;
    if (id((char *) arr + 3 - (char *) arr) != 3) return 2;
    if ((char *) (int *) p + 2 != (char *) arr + 2) return 3;
    if ((int) (char *) p + 1 - (int) (char *) p != 1) return 4;
    if (!p + 1 != 1 || ~x + 5 != 1 || +x + 1 != 4) return 5;
    if ((long) x * 2 != 6 || ((unsigned char) c << 1) != 200) return 6;
    if ((int *) (p + 2) - q != 2 || (int) arr[1] + 2 != 4) return 7;
    return *(char *) p + 1 != 2;
}
