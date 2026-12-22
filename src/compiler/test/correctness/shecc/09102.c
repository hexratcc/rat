// expect: 0
int plus1(int v) { return v + 1; }
int twice(int v) { return v * 2; }
int main(void)
{
    int (*a)(int) = twice, (*b)(int) = plus1;
    if (a != twice || b != plus1) return 1;
    if (!(a == twice && plus1 == b)) return 2;
    if ((a == plus1 | b == twice) != 0) return 3;
    return a == twice ? 0 : 4;
}
