// expect: 0
struct P { int x; int m; };
int main(void) {
    int arr[4] = {1, 2, 3, 4}, i = 2, *p = arr, v;
    struct P ps[2] = {{1, 2}, {3, 4}};
    char *s = "hello";
    if (2[arr] != 3 || i[arr] != 3 || 1[p] + 3[p] != 6) return 1;
    if (-2[arr] + 5 != 2 || (i)[arr] + (1)[p] != 5 || 1[ps].m != 4) return 2;
    if (1["hello"] != 'e' || 4[s] != 'o') return 3;
    2[arr] = 9;
    i[p] += 5;
    if (arr[2] != 14) return 4;
    v = (3[arr] = 7);
    if (v + arr[3] != 14 || 2[arr]++ != 14 || ++1[arr] != 3) return 5;
    1[ps].m = 8;
    return arr[2] != 15 || ps[1].m != 8;
}
