// expect: 18
int g;
int main(void)
{
    int a = 3;
    int *p = &a;
    int *q = &g;
    g = 4;
    int x = a * g;
    *p = 5;
    *q = 6;
    int y = a * g;
    return y - x;
}
