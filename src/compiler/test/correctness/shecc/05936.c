// expect: 0
int a[2];
const int *p = a;
const int **pp = &p;
struct S { int *p; };
struct S s = {a};
int main(void)
{
    struct S *ps = &s;
    (*pp)++;
    (*ps).p++;
    return p != a + 1 || s.p != a + 1;
}
