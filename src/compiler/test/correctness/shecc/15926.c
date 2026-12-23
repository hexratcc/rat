// expect: 45
int f(int a, int b, int c, int d, int e, int g, int h, int i)
{
    int x = d - c;
    int y = i - h;
    int *p = &d;
    int *q = &i;
    *q = 1;
    return x * 10 + y + i + a + b + e + g + *p - 7;
}
int main() { return f(0, 0, 3, 7, 0, 0, 2, 6); }
