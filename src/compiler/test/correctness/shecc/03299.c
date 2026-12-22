// expect: 0
int negate_argument(int value) { return value; }
int main(void)
{
    int x = 5;
    char c = 2;

    if (-(x) != -5) return 1;
    if (-(x + 1) != -6) return 2;
    if (negate_argument(-(x)) != -5) return 3;
    if (-(int) c != -2) return 4;
    if (1 + -(x) != -4) return 5;
    return 0;
}
