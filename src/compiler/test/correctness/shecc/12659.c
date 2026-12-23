// expect: 22
struct values { int a; int b; int c; int d; int e; };
struct values source = {1, 2, 3, 4, 5};
struct values read_through(const struct values *p) { return *p; }
int main(void) {
    struct values arr[2] = {{0}};
    struct values *p = arr;
    struct values q = {6, 7, 8, 9, 10};
    struct values r;
    int first;
    *p = source;
    *(p + 1) = q;
    r = q = *p;
    first = (*p).e + p[1].a;
    r = read_through(&arr[1]);
    return first + r.e - q.a - p->c + source.e;
}
