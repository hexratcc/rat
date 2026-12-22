// expect: 11
int f(int a, int b)
{
    int x = a - b;
    for (int i = 0; i < 3; i++) {
        int *p = &b;
        *p += x;
    }
    return b;
}
int main() { return f(5, 2); }
