// expect: 67
int f(int a, int b, int c, int d, int e, int g, int h, int i)
{
    int *p = &i;
    int *r = &b;
    i = 5 + a;
    b = i + 1;
    return *p * 10 + *r + c + d + e + g + h;
}
int main() { return f(1, 0, 0, 0, 0, 0, 0, 9); }
