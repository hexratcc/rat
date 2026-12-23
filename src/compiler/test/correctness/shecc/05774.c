// expect: 0
struct S { int arr[2]; }; struct S s = {{3, 4}}; int main(void) { const struct S *p = &s; const int *q = p->arr; struct S *m = &s; *(m->arr) = 5; *((*m).arr + 1) = 6; return *q + *(p->arr + 1) + (*p).arr[1] - 17; }
