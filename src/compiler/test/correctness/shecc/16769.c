// expect: 5
int values[2] = {5, 6};
int first(int a[2]) { a = values; return *a; }
struct S { int arr[2]; };
int main(void) {
    int v[2] = {1, 2}, *ip;
    struct S s;
    s.arr[1] = 3;
    ip = (s.arr);
    ip = v;
    return first(v) + ip[0] - 1;
}
