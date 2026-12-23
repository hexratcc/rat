// expect: 0
struct P { int x; int m; };
int *id(int *p) { return p; }
int main(void) {
    int arr[4] = {1, 2, 3, 4}, i = 2, *p = arr, **pp = &p, *q;
    struct P pt = {5, 6}, *sp = &pt, *r;
    if (&*p != p || &*arr != arr || *&*id(p + 1) != 2 || (&*p)[3] != 4)
        return 1;
    if (*(&*p + 1) != 2 || &*arr + 1 != arr + 1 || **&*pp != 1) return 2;
    q = &2[arr];
    if (*q != 3 || *&2[arr] != 3 || &i[arr] != arr + 2) return 3;
    q = &(arr[1]);
    if (*q != 2 || &(i) != &i || *&i != 2) return 4;
    q = &(*sp).m;
    r = &(*sp);
    if (*q != 6 || &(sp)->m != q || r != sp || *&pt.m + (*&pt).x != 11)
        return 5;
    *&i = 5;
    return i != 5 || *(int *) &(int){7} != 7;
}
