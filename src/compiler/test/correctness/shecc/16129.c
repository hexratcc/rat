// expect: 21
int main()
{
    int x = 1, y = 2;
    int *q = &x;
    int **pp = &q;
    q = &y;
    int r = **pp;
    *pp = &x;
    return r * 10 + *q;
}
