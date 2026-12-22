// expect: 23
struct P { int x, y; };
int main(void)
{
    int j, k, n = 0;
    for (int i = j = 2; i < 4; i++)
        n += i + j;
    for (int a = 1, b = k = 3, c = a ? b : 0; a < 2; a++)
        n += a + b + c + k;
    for (unsigned u = 0, v = 0; u < 1; u++)
        v = -1, n += v > 0;
    for (struct P p = { 1, 2 }, q = p; p.x < 2; p.x++)
        n += q.y;
    for (int m = 0, *pm = &m; m < 1; m++)
        n += *pm + 1;
    return n;
}
