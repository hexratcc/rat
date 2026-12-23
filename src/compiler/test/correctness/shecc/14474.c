// expect: 19
struct I { int b; };
struct S { int a; struct I in; int arr[2]; int *ptr; const int *view; struct S *next; };
typedef struct S *s_ptr;
int read_back(const struct S *p) { return p->a + p->next->in.b; }
int main(void) {
    struct S s = {0};
    struct S *p = &s;
    struct S *const fixed = &s;
    const struct S *cp = &s;
    s_ptr alias = &s;
    s.next = &s;
    s.ptr = &s.arr[1];
    p->a = 1;
    p->in.b += 2;
    ++p->a;
    fixed->arr[0] = 3;
    fixed->a++;
    cp->next->in.b++;
    cp->next->arr[1] = 4;
    *cp->ptr += 1;
    p->view = &s.a;
    alias->a += 1;
    return read_back(cp) + *cp->view + alias->arr[0] + cp->arr[1];
}
