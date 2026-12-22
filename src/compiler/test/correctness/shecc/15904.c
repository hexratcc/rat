// expect: 3
int f(char a, short b)
{
    int x = a - b;
    short *p = &b;
    return x;
}
int main() { return f(5, 2); }
