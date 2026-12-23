// expect: 10
int f(int n)
{
    int *p = &n;
    int s = 0;
    while (n > 0) {
        s += *p;
        n--;
    }
    return s;
}
int main() { return f(4); }
