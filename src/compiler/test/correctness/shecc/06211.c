// expect: 0
struct P { int x; };
typedef struct P *pp;
typedef pp (*prow_t)[2];
struct P p1 = {5}, p2 = {6};
struct P *parr[2] = {&p1, &p2};
int main(void)
{
    prow_t r = &parr;
    return (*r)[1]->x != 6 || r[0][0]->x != 5 || sizeof(*r) != 2 * sizeof(pp);
}
