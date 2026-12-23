// expect: 0
struct In { int x; };
struct S { struct In *q; const struct In *cq; int a; struct In in; };
struct In i1 = {1}, i2 = {2};
struct S s = {&i1, &i2, 3, {4}};
int take(struct In in) { return in.x; }
int main(void)
{
    const struct S *ps = &s;
    struct S *m = &s;
    (*ps).q->x = 5;
    ps[0].q->x += 1;
    (*m).cq = &i1;
    (*m).in.x = 8;
    return i1.x != 6 || (*ps).cq->x != 6 || take((*ps).in) != 8 ||
           (ps[0]).a != 3;
}
