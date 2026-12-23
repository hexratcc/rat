// expect: 0
int f(int n, int i)
{
    int s = 0;
    for (int k = 0; k < n; k++)
        s += i;
    return s;
}
int main() { return f(5, 3) != 15; }
