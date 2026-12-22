// expect: 12
void set(int *p) { *p = 9; }
int f(int a, int b)
{
    int x = a - b;
    set(&b);
    return x + b;
}
int main() { return f(5, 2); }
