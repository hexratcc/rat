// expect: 0
enum { A = 1 || (1 / 0), B = 0 && (1 << 40), C = 1 + (0 && 1 / 0) + 2,
       D = (0 && 1 / 0) || 5, E = 1 && 2 };
int a[1 || (1 / 0)];
int main(void)
{
    return (A + B + C + D + E != 6) + (sizeof(a) / sizeof(a[0]) != 1);
}
