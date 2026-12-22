// expect: 0
int f(int x, int y)
{
    return (x + 8 - 3 != x + 5) + (x - 3 + 8 != x + 5) +
           (!!(x < y) != (x < y)) + (!(x != y) != (x == y)) +
           ((x - 2 - 3) != x - 5);
}
int main(void) { return f(10, 20) + f(20, 10) + f(7, 7); }
